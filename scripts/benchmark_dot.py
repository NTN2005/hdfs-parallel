import runpy,sys
from pathlib import Path
sys.argv.extend(['--task','dot'])
runpy.run_path(str(Path(__file__).with_name('benchmark_log.py')),run_name='__main__')
