"""Benchmark both tasks with fixed inputs, random ordering within each round.

Running again updates runs.csv, summary.csv and host.txt in the output folder.
Previous versions are kept in its history/ subfolder.
"""
from pathlib import Path
import os, subprocess as sp, sys, statistics as st, random, csv, math, platform, argparse, shutil, time
from collections import defaultdict
os.chdir(Path(__file__).resolve().parents[1])
p=argparse.ArgumentParser()
p.add_argument('--task',choices=['log','dot'],default='log')
p.add_argument('--sizes',type=int,nargs='+')
p.add_argument('--threads',type=int,nargs='+',default=[1,2,4,8,12,16],help='default: the thread counts used in the report')
p.add_argument('--repeats',type=int,default=5)
p.add_argument('--out',type=Path)
p.add_argument('--full',action='store_true',help='extra HDFS_v1 run on full file')
a=p.parse_args()
dot=a.task=='dot'
sizes=a.sizes or ([100000,1000000,10000000] if dot else [10000,100000,1000000])
if a.full:
    if dot: p.error('full mode is HDFS only')
    sizes=[11175629]
if a.repeats<5 or (not a.full and len(set(sizes))<3) or min(sizes)<1 or len(set(sizes))!=len(sizes) or len(set(a.threads))!=len(a.threads):
    p.error('Use >=5 repeats, >=3 distinct positive sizes and distinct thread counts')
exe=Path('build')/(('dot_product' if dot else 'log_stats')+('.exe' if os.name=='nt' else ''))
folder=a.out or Path('results')/('full' if a.full else a.task)
folder.mkdir(parents=True,exist_ok=True)
def draft(name): return folder/(name+'.new')  # becomes the real file only after a complete run
variants=['reduction','local'] if dot else ['static','dynamic']
configs=[('seq',1)]+[(v,t) for v in variants for t in a.threads]
rng=random.Random(42)
times=['total_ms','init_ms','io_ms','compute_ms','merge_ms','top_ms']
groups=defaultdict(list)
def measure(n,v,t):
    args=['--size',str(n),'--seed','42'] if dot else ['--input',('data/raw/HDFS.log' if a.full else f'data/generated/hdfs_{n}.log'),'--window','300','--top-k','10']
    if v!='seq': args+=['--mode','par','--threads',str(t),'--variant',v]
    result=sp.check_output([exe,*args],text=True).splitlines()
    data=dict(w.split('=',1) for line in result[:2] for w in line.split())
    if int(data['workers'])!=t or int(data['total'])!=n: raise RuntimeError(data)
    signature=[data.get(k,'') for k in ('valid','invalid','unknown','blocks','windows')]+result[2:]
    return data,signature

draft('host.txt').write_text(platform.platform()+'\n'+platform.processor()+'\nlogical CPUs '+str(os.cpu_count())+'\nPython '+sys.version+'\n'+sp.check_output(['g++','--version'],text=True),encoding='utf8')
print(len(sizes)*len(configs)*(a.repeats+1),'runs, threads',*a.threads,flush=True)
with draft('runs.csv').open('w',newline='') as f:
    writer=csv.DictWriter(f,['size','variant','threads','repeat','openmp','check']+times)
    writer.writeheader()
    for n in sizes:
        for v,t in configs:
            data,sig=measure(n,v,t)
            if v=='seq': ref,sign=data,sig
        for rep in range(1,a.repeats+1):
            order=configs.copy()
            rng.shuffle(order)
            for v,t in order:
                data,sig=measure(n,v,t)
                ok=math.isclose(float(data['value']),float(ref['value']),rel_tol=1e-9,abs_tol=1e-7) if dot else sig==sign
                if not ok: raise ValueError((n,v,t,data))
                row={k:float(data[k]) for k in times}
                groups[n,v,t].append(row)
                writer.writerow(dict(size=n,variant=v,threads=t,repeat=rep,openmp=data['openmp'],check='ok',**row))
                f.flush()
            print(n,rep,flush=True)
def median(key,col): return st.median(r[col] for r in groups[key])
with draft('summary.csv').open('w',newline='') as f:
    w=csv.writer(f)
    w.writerow(['size','variant','threads','repeats','min_ms','max_ms','speedup','efficiency_pct','kernel_speedup']+times)
    for n in sizes:
        for v,t in configs:
            key=n,v,t
            vals=[r['total_ms'] for r in groups[key]]
            speed=median((n,'seq',1),'total_ms')/st.median(vals)
            ks=median((n,'seq',1),'compute_ms')/median(key,'compute_ms')
            w.writerow([n,v,t,len(vals),min(vals),max(vals),speed,100*speed/t,ks]+[median(key,k) for k in times])

names=['runs.csv','summary.csv','host.txt']
old=[folder/name for name in names if (folder/name).exists()]
if old:
    backup=folder/'history'/time.strftime('%Y%m%d_%H%M%S')
    backup.mkdir(parents=True)
    for f in old: shutil.copy2(f,backup)
    print('Previous results kept in',backup)
for name in names:
    while True:
        try: draft(name).replace(folder/name); break
        except PermissionError: input(f'{folder/name} is locked. Close it in Excel, then press Enter ')
    print('Updated',folder/name)
