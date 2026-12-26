param(
    [string]$OutputPath = (Join-Path $PSScriptRoot '../docs/api-inventory.md')
)

$ErrorActionPreference = 'Stop'
$headerPath = Join-Path $PSScriptRoot '../include/rp_3d_plugin_interface.h'
$lines = Get-Content -LiteralPath $headerPath
$entries = @()
for ($index = 0; $index -lt $lines.Count; $index++) {
    if ($lines[$index] -match '^\s*(?:void|int|OBJ_ID|Rp3dHandle|float|bool)\s*\*?\s*(rpEngine\w+)\s*\(') {
        $name = $Matches[1]
        $group = switch -Regex ($name) {
            '^rpEngine(?:Init|CreateWindow|AttachWindow|GetWindow|ReleaseResource|Exit|GetThread)' { '生命周期'; break }
            '^rpEngine(?:Add|Load)' { '创建与加载'; break }
            '^rpEngine(?:Move|Rotate|ObjectScale|SetObjectMatrix|SetParent|Bind|Unbind|AppendBind|RemoveBind)' { '变换与绑定'; break }
            '^rpEngine(?:Get|Set|Update|ObjectDelete)' { '查询与设置'; break }
            default { '交互与其他' }
        }
        $entries += [pscustomobject]@{ Name = $name; Line = $index + 1; Group = $group }
    }
}

$content = @('# 插件接口清单', '', '由 `tools/Generate-ApiInventory.ps1` 根据公开头文件生成。分组仅按名称归类，调用语义见 `architecture-baseline.md`。', '', "声明数量 $($entries.Count)。行号对应 `include/rp_3d_plugin_interface.h`。", '')
foreach ($group in @('生命周期', '创建与加载', '变换与绑定', '查询与设置', '交互与其他')) {
    $content += "## $group", '', '| 接口 | 头文件行号 |', '|---|---|'
    foreach ($entry in ($entries | Where-Object Group -eq $group | Sort-Object Name)) {
        $content += "| ``$($entry.Name)`` | $($entry.Line) |"
    }
    $content += ''
}
$directory = Split-Path -Parent $OutputPath
if (!(Test-Path -LiteralPath $directory)) { New-Item -ItemType Directory -Path $directory | Out-Null }
Set-Content -LiteralPath $OutputPath -Value $content -Encoding UTF8
