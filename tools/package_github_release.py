"""Bundle clean repository sources, release assets and upload instructions."""
from pathlib import Path
import hashlib
import json
import re
import zipfile
from package_source import main as package_source, ROOT, OUT


def main():
    version = re.search(r'0\.1\.0_\d{6}[a-z]', (ROOT/'platformio.local.ini').read_text()).group()
    release = ROOT/'release'
    prefix = f'MeshQuokka-{version}'
    items = {}
    for folder, suffix in [('', ''), ('gps9600', 'optional-gps9600/')]:
        images = []
        for original, kind in [('firmware.bin', 'update'), ('merged-firmware.bin', 'full')]:
            data = (release/folder/original).read_bytes()
            if version.encode() not in data:
                raise ValueError(f'Stale firmware: {folder}/{original}')
            extra = '-GPS9600' if folder else ''
            items[f'release-assets/{suffix}{prefix}-TDeck-Plus{extra}-{kind}.bin'] = data
            images.append(dict(file=f'{prefix}-TDeck-Plus{extra}-{kind}.bin',
                               offset='0x10000' if kind == 'update' else '0x0',
                               kind=kind, size=len(data), sha256=hashlib.sha256(data).hexdigest()))
        items[f'release-assets/{suffix}firmware-layout.json'] = json.dumps(
            dict(version=version, chip='esp32s3', images=images,
                 note='Choose ONE image. Merged full image can overwrite configuration; back up first.'), indent=2).encode()
    items['release-assets/MeshQuokka-User-Manual.pdf'] = (release/'MeshQuokka-User-Manual.pdf').read_bytes()
    items['release-assets/RELEASE-NOTES.md'] = (ROOT/f'docs/RELEASE-NOTES-{version}.md').read_bytes()
    items['release-assets/Adafruit-GFX-LICENSE.txt'] = (ROOT/'docs/Adafruit-GFX-LICENSE.txt').read_bytes()
    items['VALIDATION.md'] = (ROOT/f'docs/VALIDATION-{version}.md').read_bytes()
    # Make the current PDF available inside the repository source too.
    (ROOT/'docs/MeshQuokka-User-Manual.pdf').write_bytes(items['release-assets/MeshQuokka-User-Manual.pdf'])
    package_source()
    with zipfile.ZipFile(OUT) as source:
        for member in source.infolist():
            path = Path(member.filename)
            if path.is_absolute() or '..' in path.parts:
                raise ValueError('Unsafe source archive member')
            items['source/'+'/'.join(path.parts[1:])] = source.read(member)
    items['README-UPLOAD.md'] = f'''# MeshQuokka {version}

## Update your repository

Copy the CONTENTS of source/ into the root of your MeshQuokka repository.
Do not upload the outer folder as a nested source directory. Review and commit
the changes, then create a release using tag v{version} on that commit.
Use release-assets/RELEASE-NOTES.md as the release description and mark this
development build as a pre-release.

Attach the main update.bin and full.bin files, PDF manual and SHA256SUMS.txt
from release-assets/. The optional-gps9600 folder is a clearly labelled alternate
hardware configuration; use the main build unless your hardware needs the alternate.
GitHub automatically supplies source archives for the tagged commit.

## Firmware choice

Existing compatible MeshQuokka: application-only *-update.bin at 0x10000.
Do not erase flash. Check VALIDATION.md for device testing status.
First installation/recovery: merged *-full.bin at 0x0. Back up first; it
overwrites intervening configuration storage. Never use the merged image as
an application-only OTA file. See the manual for flashing details.

## Folder structure

- source/: complete repository sources and documentation
- release-assets/: current compiled firmware, manual, release notes and checksums
- VALIDATION.md: checks performed and remaining hardware verification
- FILE-LIST.txt: complete package file list
- SHA256SUMS.txt: checksums of package contents (excluding this checksum file)

Private device backups, credentials, serial logs and build caches are excluded.
Nothing has been published to GitHub by this packaging operation.
'''.encode()
    items['release-assets/SHA256SUMS.txt'] = ''.join(
        f'{hashlib.sha256(data).hexdigest()}  {name.removeprefix("release-assets/")}\n'
        for name, data in sorted(items.items()) if name.startswith('release-assets/')
    ).encode()
    items['FILE-LIST.txt'] = ('\n'.join(sorted([*items, 'FILE-LIST.txt', 'SHA256SUMS.txt']))+'\n').encode()
    items['SHA256SUMS.txt'] = ''.join(f'{hashlib.sha256(data).hexdigest()}  {name}\n' for name, data in sorted(items.items())).encode()
    target = release/f'{prefix}-GitHub-Package.zip'
    with zipfile.ZipFile(target, 'w', zipfile.ZIP_DEFLATED) as archive:
        for name, data in sorted(items.items()):
            archive.writestr(prefix+'/'+name, data)
    with zipfile.ZipFile(target) as archive:
        assert archive.testzip() is None
        for name, data in items.items():
            assert hashlib.sha256(archive.read(prefix+'/'+name)).digest() == hashlib.sha256(data).digest()
    target.with_suffix('.zip.sha256').write_text(f'{hashlib.sha256(target.read_bytes()).hexdigest()}  {target.name}\n')
    print(f'{target}\n{len(items)} files, {target.stat().st_size} bytes; ZIP and content hashes verified')


if __name__ == '__main__':
    main()
