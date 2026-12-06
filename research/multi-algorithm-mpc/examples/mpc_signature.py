#!/usr/bin/env python3
"""Research-only single-pass hybrid signatures (not Bitcoin consensus code).
Requires Python 3.9+ and OpenSSL 3.5+ on PATH. No real funds or keys.
The BIP340 code is an educational, non-constant-time implementation.
Only Schnorr uses local 2-of-3 arithmetic. PQ keys are complete local keys.
"""
import argparse
import hashlib
import secrets
import statistics
import subprocess
import tempfile
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

P = 0xFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFEFFFFFC2F
N = 0xFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFEBAAEDCE6AF48A03BBFD25E8CD0364141
G = (0x79BE667EF9DCBBAC55A06295CE870B07029BFCDB2DCE28D959F2815B16F81798,
     0x483ADA7726A3C4655DA4FBFC0E1108A8FD17B448A68554199C47D08FFB10D4B8)

def b32(i):
    return i.to_bytes(32, 'big')

def tagged(tag, message):
    h = hashlib.sha256(tag).digest()
    return hashlib.sha256(h + h + message).digest()

def add(a, b):
    if a is None: return b
    if b is None: return a
    x, y = a; u, v = b
    if x == u and (y + v) % P == 0: return None
    slope = ((3*x*x * pow(2*y, -1, P)) if a == b else
             ((v-y) * pow(u-x, -1, P))) % P
    z = (slope*slope-x-u) % P
    return z, (slope*(x-z)-y) % P

def mul(k, a=G):
    r = None
    while k:
        if k & 1: r = add(r, a)
        a = add(a, a)
        k >>= 1
    return r

def lift(x):
    if not 0 <= x < P: return None
    y2 = (x*x*x+7) % P
    y = pow(y2, (P+1)//4, P)
    if y*y % P != y2: return None
    return (x, y if y % 2 == 0 else P-y)

def schnorr_sign(d0, m, aux=None):
    # BIP340, for a 32-byte message. NON-constant-time demo only.
    assert 0 < d0 < N and len(m) == 32
    x, y = mul(d0)
    d = d0 if y % 2 == 0 else N-d0
    aux = secrets.token_bytes(32) if aux is None else aux
    t = bytes(a ^ b for a, b in zip(b32(d), tagged(b'BIP0340/aux', aux)))
    k0 = int.from_bytes(tagged(b'BIP0340/nonce', t+b32(x)+m), 'big') % N
    if k0 == 0: raise ValueError('invalid nonce')
    r, ry = mul(k0)
    k = k0 if ry % 2 == 0 else N-k0
    e = int.from_bytes(tagged(b'BIP0340/challenge', b32(r)+b32(x)+m), 'big') % N
    sig = b32(r)+b32((k+e*d) % N)
    if not schnorr_verify(b32(x), m, sig): raise ValueError('self-test failed')
    return sig

def schnorr_verify(pub, m, sig):
    if len(pub) != 32 or len(m) != 32 or len(sig) != 64: return False
    point = lift(int.from_bytes(pub, 'big'))
    r = int.from_bytes(sig[:32], 'big'); s = int.from_bytes(sig[32:], 'big')
    if point is None or r >= P or s >= N: return False
    e = int.from_bytes(tagged(b'BIP0340/challenge', sig[:32]+pub+m), 'big') % N
    R = add(mul(s), mul((N-e) % N, point))
    return R is not None and R[1] % 2 == 0 and R[0] == r

def enc(*parts):
    """Unambiguous length-prefixed encoding, not a proposed Bitcoin wire format."""
    return b''.join(len(p).to_bytes(4, 'big')+p for p in parts)

def openssl(*args, check=True):
    return subprocess.run(['openssl', *map(str,args)], check=check,
                          capture_output=True)

class LocalSigner:
    """Locally generated ephemeral key. Replace with audited threshold backend for MPC."""
    def __init__(self, alg, directory):
        self.alg = alg
        if alg == 'BIP340':
            self.secret = secrets.randbelow(N-1)+1
            self.pub = b32(mul(self.secret)[0])
        else:
            self.secret = Path(directory)/(alg+'.pem')
            openssl('genpkey', '-algorithm', alg, '-out', self.secret)
            self.pub = openssl('pkey', '-in', self.secret, '-pubout', '-outform', 'DER').stdout
    def sign(self, m):
        if self.alg == 'BIP340':
            return schnorr_sign(self.secret, tagged(b'BTC-hybrid-demo/BIP340', m))
        with tempfile.TemporaryDirectory() as td:
            msg = Path(td)/'message'; msg.write_bytes(m)
            return openssl('pkeyutl', '-sign', '-rawin', '-inkey', self.secret,
                           '-in', msg).stdout

# Canonical DER SPKI (fixed OID, absent parameters, exact raw key length).
PROFILE = {
    'ML-DSA-65': ('308207b2300b0609608648016503040312038207a100', 1952, 3309),
    'SLH-DSA-SHA2-128s': ('3030300b0609608648016503040314032100', 32, 7856),
    'SLH-DSA-SHA2-128f': ('3030300b0609608648016503040315032100', 32, 17088),
}
def valid_pub(alg, pub):
    if alg == 'BIP340':
        return len(pub)==32 and lift(int.from_bytes(pub,'big')) is not None
    if alg not in PROFILE: return False
    h,n,_ = PROFILE[alg]
    h = bytes.fromhex(h)
    return len(pub)==len(h)+n and pub.startswith(h)

class ThresholdSchnorr:
    """Local trusted-dealer 2-of-3 arithmetic. Not distributed or audited."""
    alg = 'BIP340'
    def __init__(self):
        d=secrets.randbelow(N-1)+1
        x,y=mul(d)
        d=d if y%2==0 else N-d
        a=secrets.randbelow(N-1)+1
        self.pub=b32(x)
        self.shares={i:(d+a*i)%N for i in (1,2,3)}
    def sign(self,m,ids=(1,2)):
        if tuple(ids) not in ((1,2),(1,3),(2,3)):
            raise ValueError('need two distinct ordered participants')
        M=tagged(b'BTC-hybrid-demo/BIP340',m)
        nonces=[(secrets.randbelow(N-1)+1,secrets.randbelow(N-1)+1) for _ in ids]
        commits=[(mul(d),mul(e)) for d,e in nonces]
        def compressed(p): return bytes([2+(p[1]&1)])+b32(p[0])
        T=enc(b'threshold-demo/v1',self.pub,M)
        for i,(D,E) in zip(ids,commits):
            T=enc(T,b32(i),compressed(D),compressed(E))
        rho=[int.from_bytes(tagged(b'threshold-demo/rho',enc(T,b32(i))),'big')%N for i in ids]
        R=[add(D,mul(r,E)) for (D,E),r in zip(commits,rho)]
        agg=add(*R)
        if agg is None: raise ValueError('infinite aggregate commitment')
        rx,ry=agg
        parity=-1 if ry&1 else 1
        c=int.from_bytes(tagged(b'BIP0340/challenge',b32(rx)+self.pub+M),'big')%N
        z=0
        for idx,i in enumerate(ids):
            j=ids[1-idx]
            weight=j*pow((j-i)%N,-1,N)%N
            d,e=nonces[idx]
            factor=c*weight%N
            zi=(parity*(d+rho[idx]*e)+factor*self.shares[i])%N
            Ri=R[idx] if parity==1 or R[idx] is None else (R[idx][0],(-R[idx][1])%P)
            if mul(zi)!=add(Ri,mul(factor,mul(self.shares[i]))):
                raise ValueError('partial signature check failed')
            z=(z+zi)%N
        sig=b32(rx)+b32(z)
        if not schnorr_verify(self.pub,M,sig): raise ValueError('final signature check failed')
        return sig

def verify_component(alg, pub, m, sig):
    if not valid_pub(alg,pub): return False
    if len(sig)!=(64 if alg=='BIP340' else PROFILE[alg][2]): return False
    if alg == 'BIP340':
        return schnorr_verify(pub, tagged(b'BTC-hybrid-demo/BIP340', m), sig)
    if alg not in ('ML-DSA-65','SLH-DSA-SHA2-128f','SLH-DSA-SHA2-128s'): return False
    with tempfile.TemporaryDirectory() as td:
        pubfile = Path(td)/'pub.der'; pubfile.write_bytes(pub)
        msg = Path(td)/'message'; msg.write_bytes(m)
        sf = Path(td)/'signature'; sf.write_bytes(sig)
        # Public key DER must be the committed key. Verify with public key only.
        return openssl('pkeyutl','-verify','-rawin','-pubin','-keyform','DER',
                       '-inkey',pubfile,'-in',msg,'-sigfile',sf,check=False).returncode == 0

def policy_for(mode, public):
    names = tuple(a for a, _ in public)
    if len(set(names)) != len(names) or len(names) != 3 or names[:2] != ('BIP340','ML-DSA-65') or names[2] not in ('SLH-DSA-SHA2-128f','SLH-DSA-SHA2-128s'):
        raise ValueError('unsupported or duplicated algorithms')
    if mode not in ('joint',) or not all(valid_pub(a,p) for a,p in public):
        raise ValueError('invalid mode or key type')
    return enc(b'BTC-multi-mpc/v0.3', mode.encode(), *(enc(a.encode(),pk) for a,pk in public))

def base_context(mode, tx, public):
    policy = policy_for(mode, public)
    return enc(b'RESEARCH-ONLY-NOT-A-BTC-SIGHASH', tx, policy)

def commitment(mode, public):
    return hashlib.sha256(policy_for(mode, public)).digest()

def message(i, alg, transcript):
    return enc(b'BTC-hybrid-component/v1', i.to_bytes(4,'big'), alg.encode(), transcript)

def joint_sign(tx, signers):
    """Real component signatures with local keys. NOT MPC. Backends may be replaced
    by audited threshold services producing standard component signatures."""
    public = [(s.alg,s.pub) for s in signers]
    transcript = base_context('joint',tx,public)
    with ThreadPoolExecutor(max_workers=len(signers)) as pool:
        jobs = [pool.submit(s.sign, message(i,s.alg,transcript)) for i,s in enumerate(signers)]
        return [j.result() for j in jobs]

def verify(mode, tx, public, signatures, expected_commitment):
    if mode not in ('joint',) or len(public)!=3 or len(signatures)!=3 or len(expected_commitment)!=32 or len(tx)>1048576: return False
    try:
        if commitment(mode,public) != expected_commitment: return False
        transcript = base_context(mode,tx,public)
        for i,((alg,pub),sig) in enumerate(zip(public,signatures)):
            if not verify_component(alg,pub,message(i,alg,transcript),sig): return False
        return True
    except (ValueError, OSError, subprocess.SubprocessError):
        return False

def timed(fn):
    t = time.perf_counter(); result = fn()
    return result, (time.perf_counter()-t)*1000

def run(variant, iterations):
    with tempfile.TemporaryDirectory() as td:
        signers = [ThresholdSchnorr(),LocalSigner('ML-DSA-65',td),LocalSigner('SLH-DSA-SHA2-'+variant,td)]
        for ids in ((1,2),(1,3),(2,3)):
            s=signers[0].sign(b'test',ids)
            assert verify_component('BIP340',signers[0].pub,b'test',s)
            assert not verify_component('BIP340',signers[0].pub,b'changed',s)
        try: signers[0].sign(b'test',(1,))
        except ValueError: pass
        else: raise AssertionError('one signer accepted')
        pub = [(s.alg,s.pub) for s in signers]
        # Synthetic transaction context; no actual BTC address/transaction.
        tx = enc(b'research-testnet',b'prevout-example:0',b'input:0',b'amount:100000',b'pay:90000:recipient-A')
        print('\nSLH variant:', variant)
        for mode,sign in [('joint',joint_sign)]:
            sign_times=[]; verify_times=[]; c=commitment(mode,pub)
            for _ in range(iterations):
                sigs, ms = timed(lambda:sign(tx,signers)); sign_times.append(ms)
                valid, ms = timed(lambda:verify(mode,tx,pub,sigs,c)); verify_times.append(ms)
                assert valid
            altered=list(sigs); altered[1]=bytes([altered[1][0]^1])+altered[1][1:]
            assert not verify(mode,tx+b'changed',pub,sigs,c)
            assert not verify(mode,tx,pub,altered,c)
            assert not verify(mode,tx,pub,sigs[:-1],c)
            assert not verify(mode,tx,pub,[sigs[1],sigs[0],sigs[2]],c)
            assert not verify(mode,tx,pub,sigs,b'\x00'*32)
            # Check actual key type, including a policy committed to a mislabeled key.
            assert not verify_component(pub[2][0],pub[1][1],b'test',signers[1].sign(b'test'))
            bad = [pub[0],pub[1],(pub[2][0],pub[1][1])]
            badpol = enc(b'BTC-multi-mpc/v0.3',mode.encode(),*(enc(a.encode(),p) for a,p in bad))
            assert not verify(mode,tx,bad,sigs,hashlib.sha256(badpol).digest())
            assert not verify(mode,tx,pub,sigs+[sigs[0]],c)
            assert not verify(mode,tx,pub,[sigs[0][:-1],*sigs[1:]],c)
            assert not verify('unknown',tx,pub,sigs,c)
            print(f'{mode:7s} sign median={statistics.median(sign_times):.2f} ms; verify median={statistics.median(verify_times):.2f} ms; signatures={[len(s) for s in sigs]} bytes; total={sum(map(len,sigs))} bytes; tamper tests PASS')
        print('local threshold Schnorr + full-key PQ; NOT full MPC')

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--iterations',type=int,default=5)
    p.add_argument('--variant',choices=['128f','128s','both'],default='both')
    args=p.parse_args()
    if args.iterations < 1: p.error('iterations must be positive')
    # BIP340 test vector 0 (public key, message and auxiliary randomness).
    pk = b32(mul(3)[0]); assert pk.hex() == 'f9308a019258c31049344f85f89d5229b531c845836f99b08601f113bce036f9'
    sig = schnorr_sign(3,bytes(32),bytes(32))
    assert sig.hex() == 'e907831f80848d1069a5371b402410364bdf1c5f8307b0084c55f1ce2dca821525f66a4a85ea8b71e482a74f382d2ce5ebeee8fdb2172f477df4900d310536c0'
    print('BIP340 test vector 0 PASS')
    print(openssl('version').stdout.decode().strip())
    for v in ('128f','128s') if args.variant=='both' else (args.variant,):
        run(v,args.iterations)
