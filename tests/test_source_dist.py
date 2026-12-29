#!/usr/bin/env python3
"""Distribution integrity and reproducibility regression tests."""
import gzip
import importlib.util
import io
import json
import os
from pathlib import Path
import subprocess
import sys
import tarfile
import tempfile
import unittest

sys.dont_write_bytecode = True

SPEC = importlib.util.spec_from_file_location('source_dist', Path(__file__).resolve().parents[1] / 'tools/source_dist.py')
dist = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(dist)

class SourceDistTest(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.base = Path(self.tmp.name)
        self.root = self.base / 'fixture'
        self.root.mkdir()
        (self.root / 'read me-λ.txt').write_text('license notice\n', encoding='utf-8')
        (self.root / 'run.sh').write_text('#!/bin/sh\nexit 0\n')
        (self.root / 'run.sh').chmod(0o755)
        (self.root / 'empty').mkdir()
        dist.manifest(self.root, 'test')

    def test_round_trip_and_modes(self):
        output = self.base / 'a.tar.gz'
        dist.pack(self.root, output, 123456)
        self.assertEqual(dist.verify(self.root), dist.verify_archive(output))
        with tarfile.open(output) as archive:
            self.assertEqual(archive.getmember('fixture/run.sh').mode, 0o755)
            self.assertEqual(archive.getmember('fixture/read me-λ.txt').mode, 0o644)
            self.assertTrue(all(m.uid == m.gid == 0 and m.mtime == 123456 for m in archive))

    def test_changed_file(self):
        (self.root / 'run.sh').write_text('changed')
        with self.assertRaisesRegex(ValueError, 'changed='):
            dist.verify(self.root)

    def test_missing_file(self):
        (self.root / 'run.sh').unlink()
        with self.assertRaisesRegex(ValueError, 'missing='):
            dist.verify(self.root)

    def test_extra_file(self):
        (self.root / 'unexpected').touch()
        with self.assertRaisesRegex(ValueError, 'extra='):
            dist.verify(self.root)

    def test_symlink_input_rejected(self):
        (self.root / 'link').symlink_to('run.sh')
        with self.assertRaisesRegex(ValueError, 'symlink'):
            dist.manifest(self.root, 'test')

    def test_binary_payload_rejected(self):
        (self.root / 'binary').mkdir()
        with self.assertRaisesRegex(ValueError, 'source-only'):
            dist.manifest(self.root, 'test')

    def test_output_inside_root_rejected(self):
        with self.assertRaisesRegex(ValueError, 'outside'):
            dist.pack(self.root, self.root / 'archive.tar.gz', 0)

    def test_epoch_limits(self):
        for epoch in (-1, 2**32):
            with self.assertRaisesRegex(ValueError, 'timestamp'):
                dist.pack(self.root, self.base / 'out', epoch)

    def test_epoch_required_by_cli(self):
        env = os.environ.copy()
        env.pop('SOURCE_DATE_EPOCH', None)
        result = subprocess.run([sys.executable, str(Path(dist.__file__)), 'pack', str(self.root), str(self.base / 'out')], env=env, capture_output=True)
        self.assertNotEqual(result.returncode, 0)
        self.assertIn(b'requires SOURCE_DATE_EPOCH', result.stderr)

    def test_reproducible_across_paths_and_mtimes(self):
        import shutil
        other = self.base / 'elsewhere' / 'fixture'
        shutil.copytree(self.root, other)
        for p in other.rglob('*'):
            os.utime(p, (987654321, 987654321))
        a, b = self.base / 'a.tar.gz', self.base / 'b.tar.gz'
        dist.pack(self.root, a, 123456)
        dist.pack(other, b, 123456)
        self.assertEqual(a.read_bytes(), b.read_bytes())
        self.assertEqual(gzip.decompress(a.read_bytes()), gzip.decompress(b.read_bytes()))

    def test_unsafe_names(self):
        for name in ('', '.', '/abs', '../escape', 'a/../b', 'a//b', './a', 'a\\b'):
            with self.subTest(name=name), self.assertRaises(ValueError):
                dist.safe_name(name)

    def malformed_archive(self, kind):
        output = self.base / 'bad.tar'
        with tarfile.open(output, 'w') as archive:
            for name in ({'duplicate':['fixture/a','fixture/a'], 'traversal':['fixture/../escape'], 'symlink':['fixture/link']}[kind]):
                m = tarfile.TarInfo(name)
                if kind == 'symlink':
                    m.type = tarfile.SYMTYPE
                    m.linkname = '/outside'
                    archive.addfile(m)
                else:
                    m.size = 1
                    archive.addfile(m, io.BytesIO(b'x'))
        return output

    def test_duplicate_archive_member(self):
        with self.assertRaisesRegex(ValueError, 'duplicate'):
            dist.verify_archive(self.malformed_archive('duplicate'))

    def test_traversal_archive_member(self):
        with self.assertRaisesRegex(ValueError, 'unsafe'):
            dist.verify_archive(self.malformed_archive('traversal'))

    def test_archive_symlink(self):
        with self.assertRaisesRegex(ValueError, 'unsupported'):
            dist.verify_archive(self.malformed_archive('symlink'))

    def namespace_archive(self, members, manifest_text=None):
        output = self.base / 'namespace.tar'
        entries = {name: __import__('hashlib').sha256(data).hexdigest()
                   for name, data in members if data is not None}
        document = {'release': 'test', 'profile': dist.PROFILE, 'sha256': entries}
        raw = (manifest_text if manifest_text is not None else json.dumps(document)).encode('utf-8')
        with tarfile.open(output, 'w') as archive:
            for name, data in members + [(dist.MANIFEST, raw)]:
                info = tarfile.TarInfo('fixture/' + name)
                if data is None:
                    info.type = tarfile.DIRTYPE
                    archive.addfile(info)
                else:
                    info.size = len(data)
                    archive.addfile(info, io.BytesIO(data))
        return output

    def test_file_parent_before_child_rejected(self):
        with self.assertRaises(ValueError):
            dist.verify_archive(self.namespace_archive([('a', b'x'), ('a/b', b'y')]))

    def test_file_parent_after_child_rejected(self):
        with self.assertRaises(ValueError):
            dist.verify_archive(self.namespace_archive([('a/b', b'y'), ('a', b'x')]))

    def test_file_conflicts_with_implicit_directory(self):
        with self.assertRaises(ValueError):
            dist.verify_archive(self.namespace_archive([('a/empty', None), ('a', b'x')]))

    def test_explicit_directories_after_children_allowed(self):
        document = dist.verify_archive(self.namespace_archive([('a/b', b'y'), ('a', None)]))
        self.assertEqual(list(document['sha256']), ['a/b'])

    def test_duplicate_manifest_field_rejected(self):
        import hashlib
        h = hashlib.sha256(b'x').hexdigest()
        raw = '{"profile":"windows-source","release":"old","release":"test","sha256":{"a":"' + h + '"}}'
        with self.assertRaisesRegex(ValueError, 'duplicate'):
            dist.verify_archive(self.namespace_archive([('a', b'x')], raw))

    def test_duplicate_manifest_entry_rejected(self):
        import hashlib
        h = hashlib.sha256(b'x').hexdigest()
        raw = '{"profile":"windows-source","release":"test","sha256":{"a":"' + h + '","a":"' + h + '"}}'
        with self.assertRaisesRegex(ValueError, 'duplicate'):
            dist.verify_archive(self.namespace_archive([('a', b'x')], raw))

    def test_tree_duplicate_manifest_field_rejected(self):
        path = self.root / dist.MANIFEST
        path.write_text(path.read_text().replace('"release": "test"', '"release": "old", "release": "test"'))
        with self.assertRaisesRegex(ValueError, 'duplicate'):
            dist.verify(self.root)

    def test_manifest_requires_object(self):
        (self.root / dist.MANIFEST).write_text('[]')
        with self.assertRaisesRegex(ValueError, 'manifest'):
            dist.verify(self.root)

if __name__ == '__main__':
    unittest.main(verbosity=2)
