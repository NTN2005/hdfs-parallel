"""Direct GCC build for Windows/MinGW-w64 and Linux. Run from any directory."""
from pathlib import Path
import os, subprocess as sp, sys
os.chdir(Path(__file__).resolve().parents[1])
b=Path("build")
b.mkdir(exist_ok=True)
ext=".exe" if os.name=="nt" else ""
cc=["g++","-std=c++17","-O3","-Wall","-Wextra","-fopenmp","-Iinclude"]
def compile_app(main, name, objects):
    target=b/(name+ext)
    sp.run([*cc, main,*objects,"-o",target],check=True)
    return target
objs=[]
for name in ["parser","stats","chunk_reader","log_seq","log_par"]:
    obj=b/(name+".o")
    sp.run([*cc,"-c","src/"+name+".cpp","-o",obj],check=True)
    objs.append(obj)
app=compile_app("src/log_main.cpp","log_stats",objs)
for t in ["parser","stats","day1","log_seq"]:
    exe=compile_app(f"tests/test_{t}.cpp","test_"+t,objs)
    sp.run([exe,"data/sample/demo.log"],check=True)
    print("PASS",t)
sp.run([sys.executable,"tests/test_cli.py",app],check=True)
dot=["src/dot_seq.cpp","src/dot_par.cpp"]
compile_app("src/dot_main.cpp","dot_product",dot)
sp.run([compile_app("tests/test_dot.cpp","test_dot",dot)],check=True)
print('PASS dot')
