#!/usr/bin/env python3
"""Build the native CMotive demo against an already-built Neutrino package."""
import argparse,subprocess
from pathlib import Path
p=argparse.ArgumentParser();p.add_argument('--compiler',type=Path,required=True);p.add_argument('--source',type=Path,required=True);p.add_argument('--build',type=Path,required=True);p.add_argument('--sys',type=Path,required=True);p.add_argument('--output',type=Path,required=True);p.add_argument('--cc',default='gcc');p.add_argument('--cxx',default='g++');p.add_argument('--windows',action='store_true');a=p.parse_args()
a.output.mkdir(parents=True,exist_ok=True)
root=a.source.resolve();build=a.build.resolve();out=a.output.resolve();sys=a.sys.resolve()
def run(cmd):subprocess.run([str(x) for x in cmd],check=True)
run([a.compiler.resolve(),'--emit-c',root/'bindings/native-demo.CMOT','-I'+str(root/'bindings'),'-o',out/'demo.c'])
flags=['-DWIN32_LEAN_AND_MEAN','-DNOMINMAX'] if a.windows else []
run([a.cc,'-std=c11',*flags,'-I'+str(root/'bindings'),'-I'+str(sys),'-c',out/'demo.c','-o',out/'demo.o'])
libs=['-luser32','-lgdi32','-lcomctl32','-lws2_32','-lm'] if a.windows else subprocess.check_output(['pkg-config','--libs','x11','xft'],text=True).split()+['-ldl','-lm','-pthread']
run([a.cxx,out/'demo.o',build/'libNeutrinoCMotive.a',build/'libNeutrino.a',*libs,'-o',out/('neutrino-demo.exe' if a.windows else 'neutrino-demo')])
