"""Real BIP340 signing after local refresh; no proactive/distributed security claim."""
from concurrent.futures import ThreadPoolExecutor
import hashlib
from itertools import combinations
from pathlib import Path
import secrets
import sys
import tempfile
from refresh_model import P, N, IDS, add, mul, scalar, refresh, contributions
from nonce_journal import Journal


def b32(i): return i.to_bytes(32, 'big')
def frame(*parts): return b''.join(len(x).to_bytes(4, 'big') + x for x in parts)
def tag(t, m):
    h = hashlib.sha256(t).digest()
    return hashlib.sha256(h+h+m).digest()
def compressed(p): return bytes([2+(p[1]&1)])+b32(p[0])
def verify(pk, m, sig):
    if len(pk)!=32 or len(m)!=32 or len(sig)!=64: return False
    x=int.from_bytes(pk,'big'); r=int.from_bytes(sig[:32],'big'); s=int.from_bytes(sig[32:],'big')
    if x>=P or r>=P or s>=N: return False
    y=pow((x*x*x+7)%P,(P+1)//4,P)
    if y*y%P!=(x*x*x+7)%P: return False
    q=(x,y if y%2==0 else P-y)
    c=int.from_bytes(tag(b'BIP0340/challenge',sig[:32]+pk+m),'big')%N
    R=add(mul(s),mul(-c,q))
    return R is not None and R[0]==r and not R[1]&1

class LocalThreshold:
    def __init__(self):
        d=scalar(); q=mul(d); d=d if not q[1]&1 else N-d
        a=scalar(); self.pk=b32(q[0]); self.shares={i:(d+a*i)%N for i in IDS}
        if not all(self.shares.values()): raise ValueError('retry setup')
        self.public={i:mul(s) for i,s in self.shares.items()}; self.epoch=0
    def refresh(self):
        self.shares,self.public,self.epoch=refresh(self.shares,self.public,self.epoch,*contributions())
    def sign(self,m,ids,journal):
        if len(m)!=32 or tuple(ids) not in tuple(combinations(IDS,2)): raise ValueError('invalid message/quorum')
        sid=secrets.token_bytes(32); t=frame(b'CA-MPC/refresh-test/v1',self.pk,m,b32(self.epoch),sid)
        nonces=[(scalar(),scalar()) for _ in ids]; commits=[(mul(d),mul(e)) for d,e in nonces]
        records=[]
        try:
            for i,(D,E) in zip(ids,commits):
                # Reserve each public nonce point separately, not only the tuple.
                for point in (D,E):
                    nid=journal.identity(b'Schnorr',self.pk,b32(i),b32(point[0]))
                    journal.reserve(nid,sid,self.epoch); records.append(nid)
                t=frame(t,b32(i),compressed(D),compressed(E))
            rho=[int.from_bytes(tag(b'CA-MPC/refresh-test/rho',frame(t,b32(i))),'big')%N for i in ids]
            R=[add(D,mul(r,E)) for (D,E),r in zip(commits,rho)]; agg=add(*R)
            if agg is None: raise ValueError('infinite commitment')
            rx,ry=agg; parity=-1 if ry&1 else 1
            c=int.from_bytes(tag(b'BIP0340/challenge',b32(rx)+self.pk+m),'big')%N; z=0
            # All commitment records are consumed before producing any response.
            for nid in records: journal.consume(nid,sid,self.epoch)
            for j,i in enumerate(ids):
                other=ids[1-j]; weight=other*pow((other-i)%N,-1,N)%N
                d,e=nonces[j]; factor=c*weight%N; zi=(parity*(d+rho[j]*e)+factor*self.shares[i])%N
                Ri=R[j] if parity==1 or R[j] is None else (R[j][0],-R[j][1]%P)
                if mul(zi)!=add(Ri,mul(factor,self.public[i])): raise ValueError('partial check')
                z=(z+zi)%N
            sig=b32(rx)+b32(z)
            if not verify(self.pk,m,sig): raise ValueError('final check')
            return sig
        finally:
            # Burn only this session's recorded reservations; do not affect peers.
            for nid in records:
                journal.db.execute('UPDATE nonce SET state=1 WHERE id=? AND session=? AND epoch=? AND state=0',(nid,sid,self.epoch))

def race(path,nid,sid,consume):
    def worker(_):
        j=Journal(path)
        try:
            (j.consume if consume else j.reserve)(nid,sid,9)
            return True
        except ValueError: return False
        finally: j.close()
    with ThreadPoolExecutor(max_workers=8) as pool: return sum(pool.map(worker,range(8)))

def main():
    assert verify(bytes.fromhex('f9308a019258c31049344f85f89d5229b531c845836f99b08601f113bce036f9'),bytes(32),bytes.fromhex('e907831f80848d1069a5371b402410364bdf1c5f8307b0084c55f1ce2dca821525f66a4a85ea8b71e482a74f382d2ce5ebeee8fdb2172f477df4900d310536c0'))
    with tempfile.TemporaryDirectory() as td:
        path=Path(td)/'nonce.sqlite'; j=Journal(path); th=LocalThreshold(); pk=th.pk; count=0
        for _ in range(5):
            th.refresh(); assert th.pk==pk
            for ids in combinations(IDS,2):
                m=hashlib.sha256(frame(b'approved',b32(th.epoch),bytes(ids))).digest()
                sig=th.sign(m,ids,j); assert verify(pk,m,sig)
                assert not verify(pk,hashlib.sha256(m).digest(),sig)
                count+=1
        assert j.db.execute('SELECT COUNT(*) FROM nonce WHERE state=1').fetchone()[0]==60
        nid=j.identity(b'Schnorr',pk,b'party',b'race-commitment'); sid=bytes(32); j.close()
        assert race(path,nid,sid,False)==1; assert race(path,nid,sid,True)==1
        print(f'{count} post-refresh BIP340 signatures verified; 15 wrong messages rejected; 60 individual nonce records consumed; reserve and consume races: 1/8 each PASS')
        # Verify independent fresh policy rotation with real PQ signatures and the CAH2 codec.
        sys.path.insert(0,str(Path(__file__).resolve().parents[2]/'shared'))
        import cah2
        from test_cah2 import make,sign as pqsign,verify as pqverify
        witnesses=[]; tx=b'synthetic rotation authorization'
        for label in ('old','new'):
            folder=Path(td)/label; folder.mkdir(); ecc=LocalThreshold(); ecc.refresh()
            pq={i:make(i,folder) for i in (2,3)}; ids=(1,2,3); keys=[ecc.pk,pq[2][1],pq[3][1]]
            def signer(slot,i,m):
                if i!=1: return pqsign(pq[i][0],m)
                # SQLite connections belong to their worker threads.
                worker_journal=Journal(path)
                try: return ecc.sign(tag(b'BTC-hybrid-demo/BIP340',m),(1,3),worker_journal)
                finally: worker_journal.close()
            def backend(i,k,m,s): return verify(k,tag(b'BTC-hybrid-demo/BIP340',m),s) if i==1 else pqverify(i,k,m,s)
            w=cah2.sign(0,ids,keys,tx,signer); c=cah2.commitment(cah2.policy(0,ids,keys))
            assert cah2.verify(tx,w,c,backend); witnesses.append((w,c,keys))
        old,new=witnesses; assert all(a!=b for a,b in zip(old[2],new[2])); assert old[1]!=new[1]
        assert not cah2.verify(tx,old[0],new[1],backend) and not cah2.verify(tx,new[0],old[1],backend)
        print('2 real three-family CAH2 witnesses verified; 2 cross-policy rejections PASS (PQ full keys; no real UTXO migration)')
if __name__=='__main__':
    if not __debug__: raise RuntimeError('run without -O')
    main()
