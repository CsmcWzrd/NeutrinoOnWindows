#!/usr/bin/env python3
"""Private Neutrino source distribution tooling; original package notices apply."""
import argparse
import gzip
import hashlib
import json
import os
from pathlib import Path, PurePosixPath
import re
import tarfile
import tempfile

MANIFEST = "SOURCE_MANIFEST.json"
PROFILE = "windows-source"

def digest(stream):
    h = hashlib.sha256()
    for block in iter(lambda: stream.read(1024 * 1024), b""):
        h.update(block)
    return h.hexdigest()

def safe_name(name):
    p = PurePosixPath(name)
    if not name or name == "." or "\\" in name or p.is_absolute() or ".." in p.parts or p.as_posix() != name:
        raise ValueError("unsafe or noncanonical relative path: " + repr(name))
    return name

def files(root):
    result = {}
    for p in sorted(root.rglob("*")):
        name = p.relative_to(root).as_posix()
        safe_name(name)
        if p.is_symlink():
            raise ValueError("symlink not supported in source distribution: " + name)
        if p.is_dir():
            continue
        if not p.is_file():
            raise ValueError("unsupported file type: " + name)
        if name != MANIFEST:
            with p.open("rb") as stream:
                result[name] = digest(stream)
    return result

def validate(document):
    if not isinstance(document, dict):
        raise ValueError("manifest must be a JSON object")
    if document.get("profile") != PROFILE or not isinstance(document.get("release"), str):
        raise ValueError("unexpected manifest profile/release")
    entries = document.get("sha256")
    if not isinstance(entries, dict):
        raise ValueError("missing SHA-256 entries")
    for name, value in entries.items():
        safe_name(name)
        if name == MANIFEST or not isinstance(value, str) or not re.fullmatch("[0-9a-f]{64}", value):
            raise ValueError("invalid manifest entry: " + name)
    return entries

def compare(expected, actual):
    if expected != actual:
        missing = sorted(set(expected) - set(actual))
        extra = sorted(set(actual) - set(expected))
        changed = sorted(k for k in set(expected) & set(actual) if expected[k] != actual[k])
        raise ValueError("manifest mismatch: missing=%r extra=%r changed=%r" % (missing, extra, changed))

def manifest(root, release):
    root = Path(root)
    if (root / "binary").exists() or (root / "BINARY-MANIFEST.json").exists():
        raise ValueError("source-only distribution contains a binary install manifest/tree")
    document = {"release": release, "profile": PROFILE, "sha256": files(root)}
    data = (json.dumps(document, indent=2, ensure_ascii=False) + "\n").encode("utf-8")
    fd, name = tempfile.mkstemp(prefix=".manifest-", dir=root)
    try:
        with os.fdopen(fd, "wb") as stream:
            stream.write(data)
        os.chmod(name, 0o644)
        os.replace(name, root / MANIFEST)
    finally:
        if os.path.exists(name):
            os.unlink(name)
    verify(root)
    return document

def load_manifest(stream):
    # Refuse ambiguous JSON rather than silently accepting the last duplicate.
    def unique_object(pairs):
        result = {}
        for key, value in pairs:
            if key in result:
                raise ValueError("duplicate manifest key: " + key)
            result[key] = value
        return result
    data = stream.read(16 * 1024 * 1024 + 1)
    if len(data) > 16 * 1024 * 1024:
        raise ValueError("oversized manifest")
    return json.loads(data, object_pairs_hook=unique_object)


def register_archive_path(name, directory, regular_files, directories):
    # Track implied directories too: a/b followed by a must fail just as a
    # followed by a/b does. Explicit parent directories may follow their children.
    parents = {str(parent) for parent in PurePosixPath(name).parents
               if str(parent) != "."}
    if parents & regular_files:
        raise ValueError("archive file/directory conflict: " + name)
    directories.update(parents)
    if directory:
        if name in regular_files:
            raise ValueError("archive file/directory conflict: " + name)
        directories.add(name)
    else:
        if name in directories:
            raise ValueError("archive file/directory conflict: " + name)
        regular_files.add(name)


def verify(root):
    root = Path(root)
    with (root / MANIFEST).open("rb") as stream:
        document = load_manifest(stream)
    compare(validate(document), files(root))
    return document

def verify_archive(path):
    with tarfile.open(path, "r:*") as archive:
        seen, actual, document = set(), {}, None
        top = None
        regular_files, directories = set(), set()
        for member in archive:
            name = safe_name(member.name.rstrip("/") if member.isdir() else member.name)
            if name in seen:
                raise ValueError("duplicate archive member: " + name)
            seen.add(name)
            parts = PurePosixPath(name).parts
            if top is None:
                top = parts[0]
            if parts[0] != top:
                raise ValueError("multiple archive roots")
            register_archive_path(name, member.isdir(), regular_files, directories)
            if member.isdir():
                continue
            if not member.isfile() or len(parts) < 2:
                raise ValueError("unsupported archive member: " + name)
            relative = "/".join(parts[1:])
            with archive.extractfile(member) as stream:
                if relative == MANIFEST:
                    if member.size > 16 * 1024 * 1024:
                        raise ValueError("oversized manifest")
                    document = load_manifest(stream)
                else:
                    actual[relative] = digest(stream)
        if document is None:
            raise ValueError("archive has no source manifest")
        compare(validate(document), actual)
        return document

def pack(root, output, epoch):
    root, output = Path(root).resolve(), Path(output).resolve()
    if root == output or root in output.parents:
        raise ValueError("archive output must be outside the source root")
    if epoch < 0 or epoch > 0xffffffff:
        raise ValueError("SOURCE_DATE_EPOCH outside gzip timestamp range")
    verify(root)
    output.parent.mkdir(parents=True, exist_ok=True)
    fd, name = tempfile.mkstemp(prefix=".source-archive-", dir=output.parent)
    try:
        with os.fdopen(fd, "wb") as raw:
            with gzip.GzipFile(filename="", fileobj=raw, mode="wb", compresslevel=9, mtime=epoch) as compressed:
                with tarfile.open(fileobj=compressed, mode="w", format=tarfile.PAX_FORMAT) as archive:
                    for p in [root] + sorted(root.rglob("*")):
                        if p.is_symlink() or not (p.is_dir() or p.is_file()):
                            raise ValueError("unsupported archive input: " + str(p))
                        relative = p.relative_to(root).as_posix()
                        arcname = root.name if relative == "." else root.name + "/" + relative
                        safe_name(arcname)
                        info = tarfile.TarInfo(arcname)
                        info.uid = info.gid = 0
                        info.uname = info.gname = ""
                        info.mtime = epoch
                        info.mode = 0o755 if p.is_dir() or p.stat().st_mode & 0o111 else 0o644
                        if p.is_dir():
                            info.type = tarfile.DIRTYPE
                            archive.addfile(info)
                        else:
                            info.size = p.stat().st_size
                            with p.open("rb") as stream:
                                archive.addfile(info, stream)
        verify_archive(name)
        os.replace(name, output)
    finally:
        if os.path.exists(name):
            os.unlink(name)

def main():
    p = argparse.ArgumentParser(description=__doc__)
    sub = p.add_subparsers(dest="command", required=True)
    a = sub.add_parser("manifest"); a.add_argument("root"); a.add_argument("--release", required=True)
    a = sub.add_parser("verify"); a.add_argument("root")
    a = sub.add_parser("verify-archive"); a.add_argument("archive")
    a = sub.add_parser("pack"); a.add_argument("root"); a.add_argument("output")
    a.add_argument("--epoch", type=int, default=None)
    args = p.parse_args()
    if args.command == "manifest":
        d = manifest(args.root, args.release)
    elif args.command == "verify":
        d = verify(args.root)
    elif args.command == "verify-archive":
        d = verify_archive(args.archive)
    else:
        epoch = args.epoch
        if epoch is None:
            value = os.environ.get("SOURCE_DATE_EPOCH")
            if value is None:
                p.error("pack requires SOURCE_DATE_EPOCH or --epoch")
            epoch = int(value)
        pack(args.root, args.output, epoch)
        d = verify_archive(args.output)
    print(json.dumps({"status": "verified", "release": d["release"], "profile": d["profile"], "files": len(d["sha256"])}, sort_keys=True))

if __name__ == "__main__":
    main()
