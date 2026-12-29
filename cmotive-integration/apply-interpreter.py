#!/usr/bin/env python3
"""Apply the exact, reviewable Neutrino extension to a fresh P2-129 source tree."""
import argparse,subprocess,shutil,hashlib
from pathlib import Path
p=argparse.ArgumentParser();p.add_argument('source',type=Path);a=p.parse_args();kit=Path(__file__).resolve().parent
if (a.source/'src/neutrino_host.c').exists():raise SystemExit('Already patched; use a fresh P2-129 source tree.')
subprocess.run(['patch','--dry-run','-p1','-i',str(kit/'interpreter-neutrino.patch')],cwd=a.source,check=True)
subprocess.run(['patch','-p1','-i',str(kit/'interpreter-neutrino.patch')],cwd=a.source,check=True)
shutil.copy2(kit/'neutrino_host.c',a.source/'src/neutrino_host.c')
print('Applied Neutrino extension. Configure with NEUTRINO_SOURCE_DIR pointing to the independent GUI source.')
