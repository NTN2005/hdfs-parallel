from pathlib import Path
import filecmp, subprocess as sp, os, tempfile, sys
os.chdir(Path(__file__).resolve().parents[1])
exe=Path('build')/('log_stats.exe' if os.name=='nt' else 'log_stats')
dest=Path(sys.argv[1])
with tempfile.TemporaryDirectory() as d:
    for mode in ('seq','static','dynamic'):
        target=dest if mode=='seq' else Path(d)/mode
        args=[] if mode=='seq' else ['--mode','par','--threads','4','--variant',mode]
        sp.run([exe,'--input','data/raw/HDFS.log','--out',target,*args],check=True)
        if mode!='seq':
            for file in ('levels','windows','events','blocks','top'):
                name=file+'.csv'
                if not filecmp.cmp(dest/name,target/name,shallow=False): raise RuntimeError(mode+' '+file)
            print('PASS',mode,'all five tables')
