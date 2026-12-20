using System.Diagnostics;
using System.IO.Compression;
using System.Text;
using System.Xml.Linq;

namespace TestTask;

enum MessageImportance
{
    High,
    Normal,
    Low,
}

internal class Log
{
    public static void LogMessage(MessageImportance importance, string message)
    {

    }
}

internal class Task
{
    public string WinUIReferencePath
    {
        get; set;
    }

    public string IntDir
    {
        get; set;
    }

    public string Platform
    {
        get; set;
    }

    public string WinUIDllPath
    {
        get; set;
    }

    public string WinUIPriPath
    {
        get; set;
    }

    public bool Execute()
    {
        var referencePath = Path.GetFullPath(WinUIReferencePath);
        var libIndex = referencePath.LastIndexOf(@"\lib\", StringComparison.OrdinalIgnoreCase);

        if (libIndex < 0)
        {
            throw new ArgumentException($"Unexpected WinUI reference path: {WinUIReferencePath}");
        }

        var winuiPkgDir = referencePath.Substring(0, libIndex);
        var winuiPkgId = winuiPkgDir.Substring(winuiPkgDir.LastIndexOf('\\') + 1);

        var isPrerelease = winuiPkgId.Contains("prerelease");

        var extractedDir = Path.GetFullPath($"{IntDir}Extracted\\");

        Directory.CreateDirectory(extractedDir);
        Directory.SetCurrentDirectory(extractedDir);

        WinUIDllPath = extractedDir + "Microsoft.UI.Xaml.dll";
        WinUIPriPath = extractedDir + "Microsoft.UI.Xaml.pri";

        var packageIdFile = "packageid.txt";
        bool needExtract()
        {
            if (!File.Exists(packageIdFile))
            {
                return true;
            }

            if (File.ReadAllText(packageIdFile) != winuiPkgId)
            {
                return true;
            }

            foreach (string path in new string[] { "Microsoft.UI.Xaml.dll", "Microsoft.UI.Xaml.pri" })
            {
                if (!File.Exists(path))
                {
                    return true;
                }
            }

            return false;
        }

        if (!needExtract())
        {
            Log.LogMessage(MessageImportance.High, $"Microsoft.UI.Xaml runtime component already extracted, skip.");
            return true;
        }

        if (isPrerelease)
        {
            File.Copy($"{winuiPkgDir}\\runtimes\\win-{Platform}\\native\\Microsoft.UI.Xaml.dll", WinUIDllPath, true);
            File.Copy($"{winuiPkgDir}\\runtimes\\win-{Platform}\\native\\Microsoft.UI.Xaml.pri", WinUIPriPath, true);
        }
        else
        {
            string appxPath = Directory.GetFiles($"{winuiPkgDir}\\tools\\AppX\\{Platform}\\Release\\", "*.appx")[0];
            using (var appx = ZipFile.OpenRead(appxPath))
            {
                appx.GetEntry("Microsoft.UI.Xaml.dll").ExtractToFile("Microsoft.UI.Xaml.dll", true);
                Log.LogMessage(MessageImportance.Normal, $"Extracted File: appxPath -> {WinUIDllPath}");

                appx.GetEntry("resources.pri").ExtractToFile("Microsoft.UI.Xaml.pri", true);
                Log.LogMessage(MessageImportance.Normal, $"Extracted File: appxPath -> {WinUIPriPath}");
            }
        }

        File.WriteAllText(packageIdFile, winuiPkgId);

        // Find makepri.exe
        string makepriPath = null;
        var programFilesX86Path = Environment.GetFolderPath(Environment.SpecialFolder.ProgramFilesX86);

        foreach (string sdkDir in Directory.GetDirectories(Path.Combine(programFilesX86Path, "Windows Kits\\10\\bin")).OrderByDescending(p => p).Where(p => p.Contains("10.")))
        {
            string priExe = Path.Combine(sdkDir, $"{Platform}\\makepri.exe");
            if (File.Exists(priExe))
            {
                makepriPath = priExe;
                break;
            }
        }

        if (makepriPath == null)
        {
            throw new FileNotFoundException("Not found makepri.exe");
        }

        Log.LogMessage(MessageImportance.Normal, $"Pri Path: {makepriPath}");

        void RunProcess(string arguments, string errorMsg)
        {
            Process process = Process.Start(new ProcessStartInfo
            {
                FileName = makepriPath,
                Arguments = arguments,
                WorkingDirectory = extractedDir,
                UseShellExecute = false
            });
            process.WaitForExit();

            if (process.ExitCode != 0)
            {
                throw new Exception(errorMsg);
            }
        }

        var info = new FileInfo(WinUIPriPath);
        var oldSize = info.Length;

        // Dump PRI to XML
        RunProcess("dump /if Microsoft.UI.Xaml.pri /dt detailed /o", "Dump pri Failed.");

        // Parse XML
        var dumpFileName = "resources.pri.xml";
        var xmlDocument = XDocument.Load(dumpFileName);

        foreach (var resourceNode in xmlDocument.Descendants("NamedResource"))
        {
            var name = resourceNode.Attribute("name")?.Value;
            if (name == null || !name.EndsWith(".xbf"))
            {
                continue;
            }

            // Only reverse 19h1 21h1
            // "compact only exists in prerelease"
            foreach (var key in new[] { "compact", "Compact", "v1", "rs2", "rs3", "rs4", "rs5" })
            {
                if (name.Contains(key))
                {
                    var base64Value = resourceNode.Descendants("Base64Value").FirstOrDefault();
                    if (base64Value != null)
                    {
                        // Replace the content to Space (IA==)
                        base64Value.Value = "IA==";
                    }
                    break;
                }
            }
        }

        xmlDocument.Save(dumpFileName);

        var configFileName = "priconfig.xml";
        var priconfigContent = @"<?xml version=""1.0"" encoding=""UTF-8"" standalone=""yes""?>
<resources targetOsVersion=""10.0.0"" majorVersion=""1"">
  <packaging>
    <autoResourcePackage qualifier=""Scale"" />
    <autoResourcePackage qualifier=""DXFeatureLevel"" />
  </packaging>
  <index startIndexAt=""" + dumpFileName + @""" root="""">
    <default>
      <qualifier name=""Language"" value=""en-US"" />
      <qualifier name=""Contrast"" value=""standard"" />
      <qualifier name=""Scale"" value=""200"" />
      <qualifier name=""HomeRegion"" value=""001"" />
      <qualifier name=""TargetSize"" value=""256"" />
      <qualifier name=""LayoutDirection"" value=""LTR"" />
      <qualifier name=""DXFeatureLevel"" value=""DX9"" />
      <qualifier name=""Configuration"" value="""" />
      <qualifier name=""AlternateForm"" value="""" />
      <qualifier name=""Platform"" value=""UAP"" />
    </default>
    <indexer-config type=""priinfo"" emitStrings=""true"" emitPaths=""true"" emitEmbeddedData=""true"" />
  </index>
</resources>";
        File.WriteAllText(configFileName, priconfigContent, Encoding.UTF8);

        RunProcess("new /pr . /of Microsoft.UI.Xaml.pri /cf " + configFileName + " /in Microsoft.UI.Xaml /o", "Pack pri failed.");

        var newInfo = new FileInfo(WinUIPriPath);
        var newSize = newInfo.Length;

        Log.LogMessage(MessageImportance.High, $"Trim resources {newInfo.Name}: {oldSize / 1024} KB -> {newSize / 1024} KB.");

        File.Delete(dumpFileName);
        File.Delete(configFileName);
        return true;
    }
}

internal class Program
{
    static void Main(string[] args)
    {
        Task a = new();

        a.Execute();

    }
}
