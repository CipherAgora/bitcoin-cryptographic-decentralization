"""Local 2-of-3 Schnorr share-refresh arithmetic; NOT proactive MPC or production code."""
import secrets
from itertools import combinations

P = 0xFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFEFFFFFC2F
N = 0xFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFEBAAEDCE6AF48A03BBFD25E8CD0364141
G = (0x79BE667EF9DCBBAC55A06295CE870B07029BFCDB2DCE28D959F2815B16F81798,
     0x483ADA7726A3C4655DA4FBFC0E1108A8FD17B448A68554199C47D08FFB10D4B8)
IDS = (1, 2, 3)

def add(a,b):
    if a is None: return b
    if b is None: return a
    x,y=a; u,v=b
    if x==u and (y+v)%P==0: return None
    m=((3*x*x*pow(2*y,-1,P)) if a==b else ((v-y)*pow(u-x,-1,P)))%P
    z=(m*m-x-u)%P
    return z,(m*(x-z)-y)%P

def mul(k,a=G):
    k%=N; r=None
    while k:
        if k&1: r=add(r,a)
        a=add(a,a); k>>=1
    return r

def scalar(): return secrets.randbelow(N-1)+1

def group_from_pair(public, epochs, i, j):
    if i==j or epochs[i]!=epochs[j]: raise ValueError('duplicate or mixed epoch')
    return add(mul(j*pow((j-i)%N,-1,N),public[i]),
               mul(i*pow((i-j)%N,-1,N),public[j]))

def refresh(shares, public, epoch, deltas, commitments):
    """All dealer contributions in one process; no network, DKG, or erasure."""
    if set(shares)!=set(IDS) or set(public)!=set(IDS) or set(deltas)!=set(IDS) or set(commitments)!=set(IDS):
        raise ValueError('participant set')
    for dealer in IDS:
        if set(deltas[dealer])!=set(IDS): raise ValueError('recipient set')
        for i in IDS:
            d=deltas[dealer][i]
            if not 0<=d<N or mul(d)!=mul(i,commitments[dealer]):
                raise ValueError('invalid zero-constant refresh contribution')
    new={i:(shares[i]+sum(deltas[j][i] for j in IDS))%N for i in IDS}
    if any(s==0 for s in new.values()): raise ValueError('zero share: abort and retry')
    pub={i:mul(new[i]) for i in IDS}
    for i in IDS:
        expected=public[i]
        for j in IDS: expected=add(expected,mul(i,commitments[j]))
        if pub[i]!=expected: raise ValueError('public share mismatch')
    return new,pub,epoch+1

def contributions():
    a={j:scalar() for j in IDS}
    return ({j:{i:a[j]*i%N for i in IDS} for j in IDS}, {j:mul(a[j]) for j in IDS})

def main():
    d,a=scalar(),scalar(); group=mul(d)
    shares={i:(d+a*i)%N for i in IDS}; del d,a
    if any(s==0 for s in shares.values()): raise RuntimeError('retry setup')
    public={i:mul(shares[i]) for i in IDS}; epoch=0
    checks=0
    for _ in range(5):
        ds,cs=contributions(); invalid={j:dict(v) for j,v in ds.items()};invalid[1][2]=(invalid[1][2]+1)%N
        try: refresh(shares,public,epoch,invalid,cs)
        except ValueError: pass
        else: raise AssertionError('tampered contribution accepted')
        previous=public; shares,public,epoch=refresh(shares,public,epoch,ds,cs)
        assert public!=previous
        for i,j in combinations(IDS,2):
            assert group_from_pair(public,{k:epoch for k in IDS},i,j)==group
            checks+=1
            try: group_from_pair({**public,i:previous[i]},{**{k:epoch for k in IDS},i:epoch-1},i,j)
            except ValueError: pass
            else: raise AssertionError('mixed epoch accepted')
    print(f'5 refresh epochs; {checks} public-key checks; 15 mixed-epoch rejects; 5 tamper rejects PASS')
if __name__=='__main__':
    if not __debug__: raise RuntimeError('run without -O')
    main()
