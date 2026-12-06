"""CAH2 experimental codec; callbacks supply cryptographic backends."""
import hashlib
from concurrent.futures import ThreadPoolExecutor

# id: (family, raw public key bytes, signature bytes, OpenSSL name)
REG = {1:(1,32,64,'BIP340'), 2:(2,1952,3309,'ML-DSA-65'),
       3:(3,32,7856,'SLH-DSA-SHA2-128s'), 4:(3,32,17088,'SLH-DSA-SHA2-128f')}
MAX_TX, MAX_W = 1048576, 22486

def frame(*parts):
    return b''.join(len(p).to_bytes(4,'big')+p for p in parts)

def plan(mode, ids):
    ids=tuple(ids)
    if mode not in (0,1) or len(ids) not in (2,3) or any(i not in REG for i in ids):
        raise ValueError('mode/count/algorithm')
    if len({REG[i][0] for i in ids})!=len(ids): raise ValueError('duplicate family')
    p=6+len(ids)+sum(REG[i][1] for i in ids)
    return p,p+sum(REG[i][2] for i in ids)

def policy(mode, ids, keys):
    ids=tuple(ids); p,_=plan(mode,ids)
    if len(keys)!=len(ids) or any(len(k)!=REG[i][1] for i,k in zip(ids,keys)):
        raise ValueError('public key lengths')
    out=b'CAH2'+bytes([mode,len(ids),*ids])+b''.join(keys)
    assert len(out)==p
    return out

def commitment(p): return hashlib.sha256(frame(b'CAH2/policy',p)).digest()
def context(p,tx):
    if len(tx)>MAX_TX: raise ValueError('context bound')
    return hashlib.sha512(frame(b'CAH2/context',p,tx)).digest()
def message(d,slot,aid): return frame(b'CAH2/component',bytes([slot,aid]),d)
def advance(d,slot,aid,s): return hashlib.sha512(frame(b'CAH2/step',d,bytes([slot,aid]),s)).digest()

def parse(w):
    if not 8<=len(w)<=MAX_W or w[:4]!=b'CAH2' or w[5] not in (2,3) or len(w)<6+w[5]:
        raise ValueError('header/length')
    mode=w[4]; ids=tuple(w[6:6+w[5]]); p,n=plan(mode,ids)
    if len(w)!=n: raise ValueError('exact witness length')
    pos=6+len(ids); keys=[]; sigs=[]
    for i in ids:
        size=REG[i][1]; keys.append(w[pos:pos+size]); pos+=size
    for i in ids:
        size=REG[i][2]; sigs.append(w[pos:pos+size]); pos+=size
    return mode,ids,keys,sigs,w[:p]

def sign(mode,ids,keys,tx,signer):
    ids=tuple(ids); p=policy(mode,ids,keys); d=context(p,tx)
    def one(j,i,t):
        s=signer(j,i,message(t,j,i))
        if len(s)!=REG[i][2]: raise ValueError('backend signature length')
        return s
    if mode==0:
        with ThreadPoolExecutor(max_workers=len(ids)) as pool:
            sigs=list(pool.map(lambda j:one(j,ids[j],d),range(len(ids))))
    else:
        sigs=[]
        for j,i in enumerate(ids):
            s=one(j,i,d); sigs.append(s)
            if j+1<len(ids): d=advance(d,j,i,s)
    return p+b''.join(sigs)

def verify(tx,w,expected,backend):
    # Never accept a commitment provided by the spender as authority.
    if len(tx)>MAX_TX or len(expected)!=32: return False
    try:
        mode,ids,keys,sigs,p=parse(w)
        if commitment(p)!=expected: return False
        d=context(p,tx)
        for j,i in enumerate(ids):
            if not backend(i,keys[j],message(d,j,i),sigs[j]): return False
            if mode==1 and j+1<len(ids): d=advance(d,j,i,sigs[j])
        return True
    except (ValueError,OSError): return False
