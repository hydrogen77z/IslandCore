param(
    [string]$BasePath = "$PSScriptRoot\..\",
    [string]$Nuspec = $BasePath + "IslandCore\IslandCore.nuspec",
    [string]$OutDir = $BasePath + "LocalNugetPackages"
)

nuget pack $Nuspec -BasePath $BasePath -OutputDirectory $OutDir
