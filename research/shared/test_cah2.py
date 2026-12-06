"""Real two-PQ-family cross-language fixtures and parser/combiner regression tests."""
import hashlib
import os
from pathlib import Path
import subprocess
import tempfile
import shlex
import cah2

PREFIX={2:bytes.fromhex('308207b2300b0609608648016503040312038207a100'),
        3:bytes.fromhex('3030300b0609608648016503040314032100'),
        4:bytes.fromhex('3030300b0609608648016503040315032100')}
def ssl(*args,check=True):
    return subprocess.run(['openssl',*map(str,args)],check=check,capture_output=True)
def make(i,folder):
    p=folder/f'{i}.pem'; ssl('genpkey','-algorithm',cah2.REG[i][3],'-out',p)
    der=ssl('pkey','-in',p,'-pubout','-outform','DER').stdout
    assert der.startswith(PREFIX[i]) and len(der)==len(PREFIX[i])+cah2.REG[i][1]
    return p,der[len(PREFIX[i]):]
def sign(p,m):
    with tempfile.TemporaryDirectory() as td:
        t=Path(td)/'m';t.write_bytes(m)
        return ssl('pkeyutl','-sign','-rawin','-inkey',p,'-in',t).stdout
def verify(i,k,m,s):
    with tempfile.TemporaryDirectory() as td:
        d=Path(td);(d/'pk').write_bytes(PREFIX[i]+k);(d/'m').write_bytes(m);(d/'s').write_bytes(s)
        return ssl('pkeyutl','-verify','-rawin','-pubin','-keyform','DER','-inkey',d/'pk','-in',d/'m','-sigfile',d/'s',check=False).returncode==0
def save(d,tx,w,c):
    d.mkdir(parents=True);(d/'tx').write_bytes(tx);(d/'w').write_bytes(w);(d/'c').write_bytes(c)
def load(d):return tuple((d/f).read_bytes() for f in ('tx','w','c'))
def main():
    if not __debug__:raise RuntimeError('do not run with -O')
    assert cah2.plan(0,(1,2))==(1992,5365)
    assert cah2.plan(0,(2,3))==(1992,13157)
    assert cah2.plan(0,(1,2,3))==(2025,13254)
    assert cah2.plan(0,(1,2,4))==(2025,22486)
    for bad in ((1,), (2,2), (3,4), (1,99), (1,2,3,4)):
        try:cah2.plan(0,bad)
        except ValueError:pass
        else:raise AssertionError('invalid registry combination')
    with tempfile.TemporaryDirectory() as td:
        d=Path(td);exe=d/'cpp';src=Path(__file__).with_suffix('.cpp')
        flags=shlex.split(subprocess.check_output(['pkg-config','--cflags','--libs','openssl'],text=True))
        subprocess.run([os.environ.get('CXX','g++'),'-std=c++17','-O2','-pthread',str(src),'-o',str(exe),*flags],check=True)
        pairs={i:make(i,d) for i in PREFIX};tx=b'CAH2 actual PQ fixture'
        for v in (3,4):
            for mode in (0,1):
                ids=(2,v) if mode==0 else (v,2);keys=[pairs[i][1] for i in ids]
                w=cah2.sign(mode,ids,keys,tx,lambda j,i,m:sign(pairs[i][0],m));c=cah2.commitment(cah2.policy(mode,ids,keys))
                assert cah2.verify(tx,w,c,verify)
                save(d/'py'/f'{v}-{mode}',tx,w,c)
        subprocess.run([exe,'generate',d/'cpp-fixtures'],check=True)
        ok=reject=preflight=sim=0
        for origin in ('py','cpp-fixtures'):
            for fixture in sorted((d/origin).iterdir()):
                t,w,c=load(fixture);assert cah2.verify(t,w,c,verify)
                assert subprocess.run([exe,'verify',fixture]).returncode==0;ok+=1
                mode,ids,keys,sigs,p=cah2.parse(w)
                def flip(b,j):return b[:j]+bytes([b[j]^1])+b[j+1:]
                cases=[(t,w[:-1],c),(t,w+b'\x00',c),(t,flip(w,4),c),(t,flip(w,0),c),(t+b'!',w,c),(t,w,flip(c,0)),(t,flip(w,6),c),(t,flip(w,len(p)),c)]
                for j,(tt,ww,cc) in enumerate(cases):
                    assert not cah2.verify(tt,ww,cc,verify)
                    bad=d/'bad';bad.mkdir(exist_ok=True)
                    for n,b in zip(('tx','w','c'),(tt,ww,cc)):(bad/n).write_bytes(b)
                    assert subprocess.run([exe,'verify',bad]).returncode!=0;reject+=1
                # Bad length/commitment cannot invoke any cryptographic backend.
                def forbidden(*args):raise AssertionError('backend invoked before preflight')
                assert not cah2.verify(t,w[:-1],c,forbidden)
                assert not cah2.verify(t,w,flip(c,0),forbidden);preflight+=2
                # Simulated compromise: one required family accepts anything; other remains real.
                for broken in ids:
                    assert not cah2.verify(t+b'!',w,c,lambda i,k,m,s:i==broken or verify(i,k,m,s));sim+=1
                print(origin,fixture.name,len(w),'bytes PASS')
        print(f'Valid fixtures {ok}; dual-verifier mutation cases {reject}; early-reject checks {preflight}; single-family failure simulations {sim}')
if __name__=='__main__':main()
