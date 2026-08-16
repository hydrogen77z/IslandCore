param(
    [string]$BasePath = "$PSScriptRoot\..\",
    [string]$Nuspec = $BasePath + "IslandCore\IslandCore.nuspec",
    [string]$OutDir = $BasePath + "localsource"
)

nuget pack $Nuspec -BasePath $BasePath -OutputDirectory $OutDir
