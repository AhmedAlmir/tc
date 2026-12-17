#!/usr/bin/env python3
"""Deterministic undirected graph generators; writes whitespace edge lists."""
import argparse, random, pathlib

def write(path, edges):
    with open(path,'w') as f:
        for u,v in sorted({(min(u,v),max(u,v)) for u,v in edges if u!=v}): f.write(f'{u} {v}\n')

def er(n,m,seed):
    r=random.Random(seed); e=set()
    while len(e)<m:
        u=r.randrange(n);v=r.randrange(n)
        if u!=v:e.add((min(u,v),max(u,v)))
    return e

def grid(side,seed):
    r=random.Random(seed);e=[]
    for i in range(side):
      for j in range(side):
        u=i*side+j
        if j+1<side:e.append((u,u+1))
        if i+1<side:e.append((u,u+side))
        if i+1<side and j+1<side:e.append((u,u+side+1) if r.randrange(2) else (u+1,u+side))
    return e

def ba(n,k,seed):
    r=random.Random(seed);e=set(); bag=[]
    for u in range(k+1):
      for v in range(u):e.add((v,u));bag.extend((v,u))
    for v in range(k+1,n):
      targets=set()
      while len(targets)<k:targets.add(r.choice(bag))
      for u in targets:e.add((min(u,v),max(u,v)));bag.extend((u,v))
    return e

def rmat(scale,ef,seed):
    r=random.Random(seed);n=1<<scale;e=[]
    for _ in range(n*ef):
      a=b=0
      for _ in range(scale):
        x=r.random();y=r.random()
        a=(a<<1)|(x>=.76);b=(b<<1)|(.57<=y<.76 or y>=.95)
      e.append((a,b))
    return e

p=argparse.ArgumentParser();p.add_argument('--out',default='data/synthetic');p.add_argument('--seed',type=int,default=42);a=p.parse_args();d=pathlib.Path(a.out);d.mkdir(parents=True,exist_ok=True)
for n in (256,512,1024,2048):
    write(d/f'er_n{n}_m{8*n}.edges',er(n,8*n,a.seed+n))
    write(d/f'ba_n{n}_k8.edges',ba(n,8,a.seed+n))
for side in (8,16,32,64): write(d/f'grid_{side}.edges',grid(side,a.seed+side))
for scale in (8,9,10,11): write(d/f'rmat_scale{scale}_ef8.edges',rmat(scale,8,a.seed+scale))
print(f'Wrote 16 deterministic instances to {d}')
