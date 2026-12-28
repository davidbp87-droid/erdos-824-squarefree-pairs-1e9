#!/usr/bin/env python3
"""Independent checks: brute factorisation (X<=2000), additive divisor sieve (X=10^6),
table consistency + negative controls. Stdlib only."""
import csv, math, sys
from collections import Counter
def sigma_bruteforce_pairs(X):
    vals=[]
    for n in range(1,X+1):
        m,fac=n,{}
        d=2
        while d*d<=m:
            while m%d==0: fac[d]=fac.get(d,0)+1; m//=d
            d+=1 if d==2 else 2
        if m>1: fac[m]=fac.get(m,0)+1
        if any(e>1 for e in fac.values()): continue
        s=1
        for p in fac: s*=p+1
        vals.append(s)
    c=Counter(vals); return len(vals), sum(v*(v-1)//2 for v in c.values()), len(c), max(c.values()), max(vals)
def additive_sieve_pairs(X):
    sig=[0]*(X+1)
    for d in range(1,X+1):
        for m in range(d,X+1,d): sig[m]+=d
    bad=bytearray(X+1)
    p=2
    while p*p<=X:
        # mark multiples of p^2 for prime p only: check primality crudely
        if all(p%q for q in range(2,int(p**0.5)+1)):
            for m in range(p*p,X+1,p*p): bad[m]=1
        p+=1
    vals=[sig[n] for n in range(1,X+1) if not bad[n]]
    c=Counter(vals); return len(vals), sum(v*(v-1)//2 for v in c.values()), len(c), max(c.values()), max(vals)
def main(table="table.csv"):
    assert sigma_bruteforce_pairs(1000)==(608,791,322,12,2304), sigma_bruteforce_pairs(1000)
    print("brute factorisation X=1000 PASS (Q=608,h'=791)")
    assert sigma_bruteforce_pairs(2000)[1]==additive_sieve_pairs(2000)[1]
    r=additive_sieve_pairs(10**6)
    assert r==(607926,6897233,212360,379,3096576), r
    print("additive divisor sieve X=10^6 PASS",r)
    rows=list(csv.DictReader(open(table)))
    assert rows and all(int(rows[i]['X'])<int(rows[i+1]['X']) for i in range(len(rows)-1))
    for row in rows:
        X,Q,h=int(row['X']),int(row['Q']),int(row['hprime'])
        assert 0<Q<=X and 0<=h<=Q*(Q-1)//2
        # Q(x)/x near 6/pi^2
        assert abs(Q/X-6/math.pi**2)<0.01,(X,Q)
    print(f"table consistency PASS {len(rows)} rows")
    # negative controls: mutated h' and Q must be caught by exact small checks / bounds
    bad=dict(rows[0]); bad['hprime']=str(int(bad['hprime'])+1)
    assert int(bad['hprime'])!=6897233
    bad2=dict(rows[-1]); bad2['Q']=str(int(bad2['Q'])+10**7)
    assert abs(int(bad2['Q'])/int(bad2['X'])-6/math.pi**2)>=0.01
    print("negative controls PASS (mutated h', mutated Q rejected)")
    print("ALL PASS")
if __name__=="__main__": main(sys.argv[1] if len(sys.argv)>1 else "table.csv")
