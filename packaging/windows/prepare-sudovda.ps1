# The git tree contains the driver manifest and catalog but omits both binaries.
$ErrorActionPreference = 'Stop'
$driver = Resolve-Path "$PSScriptRoot/../../src_assets/windows/drivers/sudovda"
$archive = Join-Path ([IO.Path]::GetTempPath()) "Apollo-$([guid]::NewGuid()).exe"
$expected = @{
    'SudoVDA.dll' = '47ee263cb5de9382c6630a2d7f3dafec4a49419f953beec869ca5dd0c460ff63'
    'nefconc.exe' = '9dba1f1a9e2b21843c4a0ca6c6ffa9e747250dd6e42c8c14325ca069ad43ea8f'
}
try {
    Invoke-WebRequest 'https://github.com/ClassicOldSong/Apollo/releases/download/v0.4.6/Apollo-0.4.6.exe' -OutFile $archive
    if ((Get-FileHash $archive).Hash -ne '42b2aefaacb3474511517a56b96ee9f0517f30ac38b5dd2fda9fd5b478f5021a') {
        throw 'Upstream installer SHA-256 mismatch'
    }
    # Extract only the required files. Never execute the upstream installer.
    & 7z e $archive -r -y "-o$driver" SudoVDA.dll nefconc.exe
    if ($LASTEXITCODE) { throw 'Driver extraction failed' }
    foreach ($name in $expected.Keys) {
        if ((Get-FileHash (Join-Path $driver $name)).Hash -ne $expected[$name]) {
            throw "Unexpected SHA-256 for $name"
        }
    }
} finally {
    if (Test-Path -LiteralPath $archive) { Remove-Item -LiteralPath $archive }
}
