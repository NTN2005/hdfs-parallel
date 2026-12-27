"""Render figures from genuine summary tables. Usage: python scripts/plot_results.py [results_root]."""
import csv,sys
from pathlib import Path
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
root=Path(sys.argv[1]) if len(sys.argv)>1 else Path('results')
def load(p):
    with p.open() as f:return list(csv.DictReader(f))
for task in ['log','dot']:
    path=root/task
    if not (path/'summary.csv').exists():continue
    rows=load(path/'summary.csv')
    sizes=sorted(set(int(r['size']) for r in rows))
    variants=sorted(set(r['variant'] for r in rows)-{'seq'})
    for col,title,unit in [('total_ms','Thời gian toàn bộ','ms'),('speedup','Tăng tốc toàn bộ','lần'),('efficiency_pct','Hiệu suất toàn bộ','%'),('kernel_speedup','Tăng tốc pha tính toán','lần')]:
        fig,axes=plt.subplots(1,len(sizes),figsize=(12,3.9),squeeze=False)
        for ax,n in zip(axes[0],sizes):
            group=[r for r in rows if int(r['size'])==n]
            for v,color in zip(variants,['#00786c','#275aa5']):
                rr=sorted([r for r in group if r['variant']==v],key=lambda r:int(r['threads']))
                x=[int(r['threads']) for r in rr]; y=[float(r[col]) for r in rr]
                err=None
                if col=='total_ms':
                    err=[[a-float(r['min_ms']) for a,r in zip(y,rr)],[float(r['max_ms'])-a for a,r in zip(y,rr)]]
                ax.errorbar(x,y,yerr=err,label=v,color=color,marker='o',capsize=3)
            base=float(next(r for r in group if r['variant']=='seq')[col])
            ax.axhline(base,ls='--',color='#a65319',label='Tuần tự' if col=='total_ms' else 'Mốc tham chiếu')
            ax.set(xticks=x,xlabel='Số luồng',ylabel=unit,title=f'{n:,}'.replace(',','.')+(' phần tử' if task=='dot' else ' dòng'))
            ax.grid(alpha=.18);ax.spines[['top','right']].set_visible(False)
            ax.set_ylim(bottom=0)
        fig.legend(*axes[0,0].get_legend_handles_labels(),loc='lower center',ncol=3,frameon=False)
        fig.suptitle(title+(' (trung vị và min–max)' if col=='total_ms' else ''),weight='bold')
        fig.tight_layout(rect=(0,.10,1,.96))
        fig.savefig(path/(col+'.png'),dpi=160)
        plt.close(fig)
