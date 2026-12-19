"""Stream prefixes, refuse to overwrite existing data."""
import argparse, os, zipfile, shutil
from pathlib import Path
from contextlib import ExitStack
os.chdir(Path(__file__).resolve().parents[1])
p=argparse.ArgumentParser()
p.add_argument('source',type=Path,help='HDFS_v1.zip or HDFS.log')
p.add_argument('--sizes',type=int,nargs='+',default=[10000,100000,1000000])
p.add_argument('--out',type=Path,default=Path('data/generated'))
a=p.parse_args()
sizes=sorted(set(a.sizes))
if min(sizes)<1:p.error('positive sizes only')
source=a.source.resolve(strict=True)
if source.suffix.lower()=='.zip':
    dest=Path('data/raw/HDFS.log')
    dest.parent.mkdir(parents=True,exist_ok=True)
    if dest.exists(): p.error('HDFS.log exists. Use its path as source instead.')
    with zipfile.ZipFile(source) as archive:
        member=archive.getinfo('HDFS.log')
        if member.file_size>3000000000: p.error('unexpected archive size')
        with archive.open(member) as src, dest.open('xb') as out:
            shutil.copyfileobj(src,out,1024*1024)
    source=dest
a.out.mkdir(parents=True,exist_ok=True)
targets={n:a.out/f'hdfs_{n}.log' for n in sizes}
if any(f.exists() for f in targets.values()): p.error('output exists, choose --out NEW_DIR')
created=[]
try:
    with ExitStack() as stack:
        files={}
        for n,file in targets.items():
            files[n]=stack.enter_context(file.open('xb')); created.append(file)
        with source.open('rb') as src:
            for i,line in enumerate(src,1):
                for f in files.values():f.write(line)
                if i in files:
                    files.pop(i).close()
                    print(i,targets[i])
                    if not files:break
            if files:raise ValueError('not enough lines')
except BaseException:
    for file in created:file.unlink(missing_ok=True)
    raise
