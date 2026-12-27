import subprocess as sp, tempfile, sys
from pathlib import Path
with tempfile.TemporaryDirectory() as d:
    root=Path(d)
    f=root/'input.log'
    def run(*opts,ok=True):
        r=sp.run([sys.argv[1],"--input",f,*opts],capture_output=True,text=True)
        if (r.returncode==0)!=ok: raise RuntimeError((opts,r.stderr))
        return r.stdout
    run(ok=False)
    f.write_bytes(b"")
    if "total=0 " not in run("--mode","par","--threads","2"): raise ValueError()
    for option in ("--window","--threads","--batch"):
        run(option,"0",ok=False)
    run("--mode","bad",ok=False)
    run("--top-k","-1",ok=False)
    f.write_bytes(Path("data/sample/demo.log").read_bytes().replace(b"\n",b"\r\n")*250+b"081109 204001 13 INFO dfs.N: other blk_1")
    run("--out",root/"seq")
    for variant in ("static","dynamic"):
        run("--mode","par","--threads","4","--batch","257","--variant",variant,"--out",root/variant)
        for x in (root/"seq").glob("*.csv"):
            if x.read_bytes()!=(root/variant/x.name).read_bytes(): raise ValueError(x)
    run("--out",root/"seq",ok=False)
print("PASS CLI and all five output tables")
