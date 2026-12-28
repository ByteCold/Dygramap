import math
import random


def road(rng,arcs,a,b,w,oneway=0.0):
    if rng.random() < oneway:
        if rng.random() < 0.5:
            a,b=b,a
        arcs[a,b]=w
    else:
        arcs[a,b] = arcs[b,a] = w


def grid_city(rows, cols, seed, oneway=0.15, closed=0.05):
    rng, arcs = random.Random(seed), {}
    for r in range(rows):
        for c in range(cols):
            u = r* cols+c
            for v, ok in ((u+1,c+1 < cols),(u+cols,r+1<rows)):
                if ok and rng.random() >= closed:
                    road(rng, arcs, u,v,rng.randint(50,150), oneway)
    return rows*cols, arcs


def arterial_city(size, seed):
    n, arcs = grid_city(size, size,seed)
    for  (u,v), w in arcs.items():
        (r1,c1), (r2,c2) = divmod(u, size), divmod(v, size)
        if (r1==r2 and r1%5 == 0) or (c1 == c2 and c1%5 == 0):
            arcs[u,v] = max(1, w//4)
    return n, arcs

def river_city(size, seed, bridges=2):
    n, arcs = grid_city(size, size, seed, oneway=0.0, closed = 0.0)
    rng = random.Random(seed+1)
    mid = size//2
    open_cols = set(rng.sample(range(size), bridges))

    for u, v in list(arcs):
        r1, r2 = u//size, v//size
        if {r1,r2} == {mid -1, mid } and u % size not in open_cols:
            del arcs[u,v]
    return n, arcs

def radial_city(rings, spokes, seed):
    rng, arcs = random.Random(seed), {}
    node = lambda r, s : 1+r*spokes - s%spokes
    for r in range(rings):
        for s in range(spokes):
            inner = node(r-1, s) if r else 0
            road(rng, arcs, inner, node(r,s), rng.randint(80, 120))
            arc = max(1, int(2*math.pi*(r+1) * 100 /spokes))
            road(rng, arcs, node(r,s), node(r, s+1), arc, 0.2)

    return 1+rings* spokes, arcs

def random_digraph(n, m, seed, max_w=100):
    rng, arcs = random.Random(seed), {}
    for _ in range(m):
        arcs[rng.randrange(n), rng.randrange(n)] = rng.randint(0, max_w)
    return n, arcs
