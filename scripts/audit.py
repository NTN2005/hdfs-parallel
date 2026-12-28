"""Compare results with supplied per-block annotations. No raw data is published."""
from pathlib import Path
import csv,sys,zipfile,io
root=Path(sys.argv[2])
def load(name):
    with (root/name).open() as f:
        rows=csv.reader(f);next(rows)
        return {k:int(v) for k,v in rows}
blocks=load('blocks.csv')
events=load('events.csv')
freq=[0]*29
with zipfile.ZipFile(sys.argv[1]) as z:
    with z.open('preprocessed/Event_occurrence_matrix.csv') as f:
        rows=csv.reader(io.TextIOWrapper(f))
        names=next(rows)[3:]
        bad=extra=n=0
        for row in rows:
            n+=1
            vals=list(map(int,row[3:]))
            for i,x in enumerate(vals): freq[i]+=x
            if row[0] not in blocks: extra+=1
            elif blocks[row[0]]!=sum(vals): bad+=1
            blocks.pop(row[0],None)
print('matrix_rows',n,'missing_from_log',extra,'missing_from_matrix',len(blocks),'different_block_counts',bad)
print('raw_events',sum(events.values()),'matrix_assignments',sum(freq))
with (root/'audit.csv').open('w',newline='') as f:
    w=csv.writer(f);w.writerow(['event','raw_lines','matrix_assignments','difference'])
    for k,x in zip(names,freq):
        w.writerow([k,events.get(k,0),x,events.get(k,0)-x])
if (bad or extra or blocks or len(names)!=29 or len(set(names))!=29
        or events != dict(zip(names,freq))):
    raise SystemExit("FAIL matrix comparison. See audit.csv")
print("PASS event frequencies and per-block totals")
