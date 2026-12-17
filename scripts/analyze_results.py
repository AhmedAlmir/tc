#!/usr/bin/env python3
"""Create scaling plots and paired tests from per-instance benchmark CSVs."""
import csv, glob, os, re
from collections import defaultdict
try:
 import matplotlib.pyplot as plt
except ImportError: plt=None
try:
 from scipy.stats import wilcoxon
except ImportError: wilcoxon=None
files=glob.glob('results/*.csv'); rows=[]
for fn in files:
 name=os.path.basename(fn).replace('.csv','')
 with open(fn) as f:
  for r in csv.DictReader(f): r['instance']=name; rows.append(r)
if not rows: raise SystemExit('No results/*.csv found; run scripts/run_all.sh first')
os.makedirs('results/analysis',exist_ok=True)
# Log-log scaling for counting time, separately for each generated family and kernel.
if plt:
 for fam in ('er','ba','grid','rmat'):
  for alg in ('merge','bitmap'):
   pts=[]
   for r in rows:
    if r['algorithm']==alg and r['instance'].startswith(fam+'_'):
     pts.append((int(r['m']),float(r['count_median_ms'])))
   if len(pts)>=3:
    pts.sort(); x=[p[0] for p in pts]; y=[p[1] for p in pts]
    plt.figure();plt.loglog(x,y,'o-');plt.xlabel('Edges m');plt.ylabel('Median counting time (ms)');plt.title(f'{fam.upper()} — forward {alg}');plt.grid(True,which='both',alpha=.25);plt.tight_layout();plt.savefig(f'results/analysis/scaling_{fam}_{alg}.png',dpi=160);plt.close()
# Pairwise Wilcoxon across graph instances; Holm correction within the listed family.
configs=defaultdict(dict)
for r in rows:
 if r['algorithm'] in ('merge','gallop','bitmap','hybrid','kcore_bucket','kcore_heap'):
  key=(r['algorithm'],r['ordering']); configs[key][r['instance']]=float(r['total_median_ms'])
pairs=[(('bitmap','id'),('merge','id')), (('kcore_bucket','id'),('kcore_heap','id'))]
out=[]
for a,b in pairs:
 common=sorted(set(configs[a])&set(configs[b])); x=[configs[a][k] for k in common];y=[configs[b][k] for k in common]
 if len(common)>=3 and wilcoxon:
  stat,p=wilcoxon(x,y,alternative='two-sided',zero_method='wilcox');out.append([str(a),str(b),len(common),p])
 else: out.append([str(a),str(b),len(common),'NA (need scipy and >=3 paired instances)'])
# Holm step-down adjusted p-values
valid=[(i,float(v[3])) for i,v in enumerate(out) if isinstance(v[3],float)]
valid.sort(key=lambda z:z[1]);running=0.0;m=len(valid)
for rank,(idx,p) in enumerate(valid):
 adj=min(1.0,(m-rank)*p);running=max(running,adj);out[idx][3]=running
with open('results/analysis/paired_tests_holm.csv','w',newline='') as f:
 w=csv.writer(f);w.writerow(['comparison_A','comparison_B','paired_instances','holm_adjusted_p']);w.writerows(out)
print('Wrote analysis artifacts to results/analysis/')
