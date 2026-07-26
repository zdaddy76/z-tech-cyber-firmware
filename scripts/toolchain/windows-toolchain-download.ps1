Set-StrictMode -Version 2.0
$ErrorActionPreference = "Stop"
[Net.ServicePointManager]::SecurityProtocol = "tls12, tls11, tls"

$toolchain_version = $args[0]
$toolchain_target_path = $args[1]
# Upstream extracts into the repository root, which exceeds MAX_PATH in deep
# Windows workspaces. Extract beside the configured short toolchain cache.
$download_dir = [IO.Path]::GetFullPath((Join-Path $toolchain_target_path '..\..'))
$toolchain_url = "https://update.flipperzero.one/builds/toolchain/gcc-arm-none-eabi-12.3-x86_64-windows-flipper-$toolchain_version.zip"
$toolchain_dist_folder = "gcc-arm-none-eabi-12.3-x86_64-windows-flipper"
$toolchain_zip = "$toolchain_dist_folder-$toolchain_version.zip"
$toolchain_zip_temp_path = Join-Path $download_dir $toolchain_zip
$toolchain_dist_temp_path = Join-Path $download_dir $toolchain_dist_folder

try {
    New-Item -ItemType Directory -Path $download_dir -Force | Out-Null
    if(Test-Path -LiteralPath $toolchain_target_path) {
        Write-Host -NoNewline "Removing old Windows toolchain.."
        Remove-Item -LiteralPath $toolchain_target_path -Force -Recurse
        Write-Host "done!"
    }
    if(Test-Path -LiteralPath "$toolchain_target_path\..\current") {
        Remove-Item -LiteralPath "$toolchain_target_path\..\current" -Force
    }
    if(!(Test-Path -LiteralPath $toolchain_zip_temp_path -PathType Leaf)) {
        Write-Host -NoNewline "Downloading Windows toolchain.."
        (New-Object net.webclient).DownloadFile($toolchain_url, $toolchain_zip_temp_path)
        Write-Host "done!"
    }
    if(Test-Path -LiteralPath $toolchain_dist_temp_path) {
        Remove-Item -LiteralPath $toolchain_dist_temp_path -Force -Recurse
    }
    Write-Host -NoNewline "Extracting Windows toolchain.."
    Add-Type -Assembly "System.IO.Compression.Filesystem"
    Add-Type -Assembly "System.Text.Encoding"
    [IO.Compression.ZipFile]::ExtractToDirectory($toolchain_zip_temp_path, $download_dir, [Text.Encoding]::UTF8)
    Write-Host -NoNewline "moving.."
    Move-Item -LiteralPath $toolchain_dist_temp_path -Destination $toolchain_target_path -Force
    Write-Host -NoNewline "linking.."
    cmd /c mklink /J "$toolchain_target_path\..\current" $toolchain_target_path | Out-Null
    Remove-Item -LiteralPath $toolchain_zip_temp_path -Force
    Write-Host "done!"
} catch {
    Write-Host "An error occurred"
    Write-Host $_
    Exit 1
}
