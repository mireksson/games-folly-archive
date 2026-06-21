param(
    [string]$Vcxproj,
    [string]$ProjectRoot
)

Write-Host "Starting project sync..."

if (-not $Vcxproj) {
    $projects = Get-ChildItem -Filter *.vcxproj -ErrorAction SilentlyContinue
    if ($projects.Count -eq 0) {
        Write-Host "ERROR: No .vcxproj found in this folder"
        exit 1
    } elseif ($projects.Count -gt 1) {
        Write-Host "Multiple .vcxproj files detected:"
        $projects | ForEach-Object { Write-Host " - $($_.Name)" }
        Write-Host "Specify with: -Vcxproj <project>"
        exit 1
    }
    $Vcxproj = $projects[0].FullName
}

if (!(Test-Path $Vcxproj)) {
    Write-Host "ERROR: Project not found: $Vcxproj"
    exit 1
}

$projPath = (Resolve-Path $Vcxproj).Path
$projDir  = Split-Path $projPath

if (-not $ProjectRoot) {
    $ProjectRoot = $projDir
}

$base = (Get-Item $ProjectRoot).FullName

Write-Host "Project: $projPath"
Write-Host "Root   : $base"

$excludeFolders = @("\bin\", "\intermediate\", "\.git\", "\.vs\", "\obj\", "\out\")

function Is-ExcludedPath($fullPath) {
    $lower = $fullPath.ToLower()
    foreach ($ex in $excludeFolders) {
        if ($lower.Contains($ex)) { return $true }
    }
    return $false
}

function Make-RelativePath($fullPath) {
    return $fullPath.Substring($base.Length).TrimStart("\")
}

[xml]$proj = Get-Content $Vcxproj
$nsUri = $proj.DocumentElement.NamespaceURI
$nsMgr = New-Object System.Xml.XmlNamespaceManager($proj.NameTable)
$nsMgr.AddNamespace("ns", $nsUri)

function GetGroup($name) {
    $node = $proj.SelectSingleNode("//ns:ItemGroup[ns:$name]", $nsMgr)
    if (-not $node) {
        $node = $proj.CreateElement("ItemGroup", $nsUri)
        $proj.DocumentElement.AppendChild($node) | Out-Null
    }
    return $node
}

$compileGroup = GetGroup "ClCompile"
$includeGroup = GetGroup "ClInclude"
$libGroup     = GetGroup "None"

# Remove existing file items we manage
$proj.SelectNodes("//ns:ClCompile", $nsMgr) | ForEach-Object { $_.ParentNode.RemoveChild($_) | Out-Null }
$proj.SelectNodes("//ns:ClInclude", $nsMgr) | ForEach-Object { $_.ParentNode.RemoveChild($_) | Out-Null }
$proj.SelectNodes("//ns:None", $nsMgr) |
    Where-Object { $_.Include -like "*.lib" } |
    ForEach-Object { $_.ParentNode.RemoveChild($_) | Out-Null }

# Scan filesystem
$cppFiles = Get-ChildItem $ProjectRoot -Recurse -Include *.cpp -File | Where-Object { -not (Is-ExcludedPath $_.FullName) }
$hFiles   = Get-ChildItem $ProjectRoot -Recurse -Include *.h   -File | Where-Object { -not (Is-ExcludedPath $_.FullName) }
$libFiles = Get-ChildItem $ProjectRoot -Recurse -Include *.lib -File | Where-Object { -not (Is-ExcludedPath $_.FullName) }

Write-Host ""
Write-Host "Added source/header files:"

foreach ($f in $cppFiles) {
    $rel = Make-RelativePath $f.FullName
    Write-Host "  [CPP] $rel"
    $node = $proj.CreateElement("ClCompile", $nsUri)
    $node.SetAttribute("Include", $rel)
    $compileGroup.AppendChild($node) | Out-Null
}

foreach ($f in $hFiles) {
    $rel = Make-RelativePath $f.FullName
    Write-Host "  [HDR] $rel"
    $node = $proj.CreateElement("ClInclude", $nsUri)
    $node.SetAttribute("Include", $rel)
    $includeGroup.AppendChild($node) | Out-Null
}

Write-Host ""
Write-Host "Added library files:"

foreach ($f in $libFiles) {
    $rel = Make-RelativePath $f.FullName
    Write-Host "  [LIB] $rel"
    $node = $proj.CreateElement("None", $nsUri)
    $node.SetAttribute("Include", $rel)
    $libGroup.AppendChild($node) | Out-Null
}

$proj.Save($Vcxproj)
Write-Host ""
Write-Host ".vcxproj updated."

# -----------------------------
# Config-specific tweaks
# -----------------------------
$configs  = $proj.SelectNodes("//ns:ItemDefinitionGroup", $nsMgr)
$libNames = $libFiles.Name | Sort-Object -Unique
$libDirs  = $libFiles.Directory.FullName | Sort-Object -Unique

foreach ($cfg in $configs) {

    $cond = $cfg.GetAttribute("Condition")
    $isDebug = $false
    if ($cond -and ($cond -match "(?i)debug")) { $isDebug = $true }

    $configFolder = if ($isDebug) { ".debug" } else { ".release" }

    # Ensure there is a PropertyGroup with the same Condition for IntDir
    if ($cond) {
        $pg = $proj.SelectSingleNode("//ns:PropertyGroup[@Condition=""$cond""]", $nsMgr)
        if (-not $pg) {
            $pg = $proj.CreateElement("PropertyGroup", $nsUri)
            $pg.SetAttribute("Condition", $cond)
            $proj.DocumentElement.AppendChild($pg) | Out-Null
        }

        $intProp = $pg.SelectSingleNode("ns:IntDir", $nsMgr)
        if (-not $intProp) {
            $intProp = $proj.CreateElement("IntDir", $nsUri)
            $pg.AppendChild($intProp) | Out-Null
        }

        # All .obj & intermediate junk here
        $intProp.InnerText = '$(ProjectDir)' + $configFolder + '\Intermediate\'
    }

    # Make sure Link node exists
    $link = $cfg.SelectSingleNode("ns:Link", $nsMgr)
    if (-not $link) {
        $link = $proj.CreateElement("Link", $nsUri)
        $cfg.AppendChild($link) | Out-Null
    }

    # Final PDB path (keep .exe path unchanged)
    $pdbNode = $link.SelectSingleNode("ns:ProgramDatabaseFile", $nsMgr)
    if (-not $pdbNode) {
        $pdbNode = $proj.CreateElement("ProgramDatabaseFile", $nsUri)
        $link.AppendChild($pdbNode) | Out-Null
    }
    $pdbNode.InnerText = '$(ProjectDir)' + $configFolder + '\FinalPDB\$(TargetName).pdb'

    # -------------------------
    # AdditionalDependencies (unchanged logic)
    # -------------------------
    $deps = $link.SelectSingleNode("ns:AdditionalDependencies", $nsMgr)
    if (-not $deps) {
        $deps = $proj.CreateElement("AdditionalDependencies", $nsUri)
        $link.AppendChild($deps) | Out-Null
        $deps.InnerText = "%(AdditionalDependencies)"
    }

    $curDeps = $deps.InnerText
    foreach ($lib in $libNames) {
        if ($curDeps -notmatch "(^|;)$lib(;|$)") {
            $curDeps = "$lib;$curDeps"
        }
    }
    if ($curDeps -notmatch "%\(AdditionalDependencies\)") {
        $curDeps = "$curDeps;%(AdditionalDependencies)"
    }
    $deps.InnerText = $curDeps

    # -------------------------
    # AdditionalLibraryDirectories (now relative)
    # -------------------------
    $dirs = $link.SelectSingleNode("ns:AdditionalLibraryDirectories", $nsMgr)
    if (-not $dirs) {
        $dirs = $proj.CreateElement("AdditionalLibraryDirectories", $nsUri)
        $link.AppendChild($dirs) | Out-Null
        $dirs.InnerText = "%(AdditionalLibraryDirectories)"
    }
    $curDirs = $dirs.InnerText

    foreach ($dir in $libDirs) {
        # libDirs are under ProjectRoot, so convert to $(ProjectDir)relative
        $relDir = Make-RelativePath $dir
        $msbuildDir = '$(ProjectDir)' + $relDir
        if ($curDirs -notmatch [regex]::Escape($msbuildDir)) {
            $curDirs = "$msbuildDir;$curDirs"
        }
    }

    if ($curDirs -notmatch "%\(AdditionalLibraryDirectories\)") {
        $curDirs = "$curDirs;%(AdditionalLibraryDirectories)"
    }
    $dirs.InnerText = $curDirs

    # -------------------------
    # AdditionalIncludeDirectories (now relative)
    # -------------------------
    $includeDirs = @()
    foreach ($lib in $libFiles) {
        $libDir = Split-Path $lib.FullName
        $parent = Split-Path $libDir
        $candidate = Join-Path $parent "include"
        if (Test-Path $candidate) {
            $includeDirs += $candidate
        }
    }
    $includeDirs = $includeDirs | Sort-Object -Unique

    $cl = $cfg.SelectSingleNode("ns:ClCompile", $nsMgr)
    if (-not $cl) {
        $cl = $proj.CreateElement("ClCompile", $nsUri)
        $cfg.AppendChild($cl) | Out-Null
    }

    $clDirs = $cl.SelectSingleNode("ns:AdditionalIncludeDirectories", $nsMgr)
    if (-not $clDirs) {
        $clDirs = $proj.CreateElement("AdditionalIncludeDirectories", $nsUri)
        $cl.AppendChild($clDirs) | Out-Null
        $clDirs.InnerText = "%(AdditionalIncludeDirectories)"
    }

    $origInc = $clDirs.InnerText
    $newInc  = $origInc
    foreach ($inc in $includeDirs) {
        $relInc = Make-RelativePath $inc
        $msbuildInc = '$(ProjectDir)' + $relInc
        if ($newInc -notmatch [regex]::Escape($msbuildInc)) {
            $newInc = "$msbuildInc;$newInc"
        }
    }
    if ($newInc -notmatch "%\(AdditionalIncludeDirectories\)") {
        $newInc = "$newInc;%(AdditionalIncludeDirectories)"
    }

    if ($newInc -ne $origInc) {
        Write-Host ""
        Write-Host "Updated include directories:"
        Write-Host "  Condition: $cond"
        foreach ($inc in $includeDirs) {
            $relInc = Make-RelativePath $inc
            Write-Host "    + `$(ProjectDir)$relInc"
        }
    }

    $clDirs.InnerText = $newInc
}

$proj.Save($Vcxproj)
Write-Host ""
Write-Host "Include and library directories, IntDir and PDB paths updated."

# -----------------------------
# .filters section (unchanged)
# -----------------------------
$filtersPath = $Vcxproj + ".filters"
if (Test-Path $filtersPath) {
    [xml]$filters = Get-Content $filtersPath
} else {
    $filters = New-Object System.Xml.XmlDocument
    $root = $filters.CreateElement("Project", $nsUri)
    $root.SetAttribute("ToolsVersion", "4.0")
    $filters.AppendChild($root) | Out-Null
}

$nsMgrF = New-Object System.Xml.XmlNamespaceManager($filters.NameTable)
$nsMgrF.AddNamespace("ns", $nsUri)
$rootF = $filters.DocumentElement

$filterGroup = $filters.SelectSingleNode("//ns:ItemGroup[ns:Filter]", $nsMgrF)
if (-not $filterGroup) {
    $filterGroup = $filters.CreateElement("ItemGroup", $nsUri)
    $rootF.AppendChild($filterGroup) | Out-Null
}

$fileGroup = $filters.SelectSingleNode("//ns:ItemGroup[ns:ClCompile or ns:ClInclude or ns:None]", $nsMgrF)
if (-not $fileGroup) {
    $fileGroup = $filters.CreateElement("ItemGroup", $nsUri)
    $rootF.AppendChild($fileGroup) | Out-Null
}

$filters.SelectNodes("//ns:ClCompile | //ns:ClInclude | //ns:None", $nsMgrF) |
    ForEach-Object { $_.ParentNode.RemoveChild($_) | Out-Null }

function EnsureFilter($name) {
    $node = $filters.SelectSingleNode("//ns:Filter[@Include='$name']", $nsMgrF)
    if ($node) { return }
    $node = $filters.CreateElement("Filter", $nsUri)
    $node.SetAttribute("Include", $name)
    $guid = $filters.CreateElement("UniqueIdentifier", $nsUri)
    $guid.InnerText = "{" + ([guid]::NewGuid().ToString().ToUpper()) + "}"
    $node.AppendChild($guid) | Out-Null
    $filterGroup.AppendChild($node) | Out-Null
}

EnsureFilter "Source Files"
EnsureFilter "Header Files"
EnsureFilter "Lib Files"

function AddToFilter($file, $root, $tag) {
    $rel = Make-RelativePath $file.FullName
    $dir = Split-Path $rel -Parent
    $filterName = if ($dir) { "$root\$dir" } else { $root }

    $parts = $filterName.Split("\")
    $p = ""
    foreach ($x in $parts) {
        $p = if ($p) { "$p\$x" } else { $x }
        EnsureFilter $p
    }

    $node = $filters.CreateElement($tag, $nsUri)
    $node.SetAttribute("Include", $rel)
    $filter = $filters.CreateElement("Filter", $nsUri)
    $filter.InnerText = $filterName
    $node.AppendChild($filter) | Out-Null
    $fileGroup.AppendChild($node) | Out-Null
}

foreach ($f in $cppFiles) { AddToFilter $f "Source Files" "ClCompile" }
foreach ($f in $hFiles)   { AddToFilter $f "Header Files" "ClInclude" }
foreach ($f in $libFiles) { AddToFilter $f "Lib Files"    "None" }

$filters.Save($filtersPath)

Write-Host ""
Write-Host ".vcxproj.filters updated."
Write-Host "Project sync complete."
