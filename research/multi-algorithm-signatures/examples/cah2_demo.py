"""CAH2 research adapter; uses the existing real signature backends."""
from pathlib import Path
import sys
import tempfile
import argparse
sys.path.insert(0,str(Path(__file__).resolve().parents[2]/'shared'))
import cah2
import multi_signature as legacy

def raw(i,s):
    name=cah2.REG[i][3]
    if not legacy.valid_pub(name,s.pub): raise ValueError('actual key type')
    return s.pub if i==1 else s.pub[len(bytes.fromhex(legacy.PROFILE[name][0])):]
def verify(i,k,m,s):
    name=cah2.REG[i][3]
    pub=k if i==1 else bytes.fromhex(legacy.PROFILE[name][0])+k
    return legacy.verify_component(name,pub,m,s)

def run(ids,mode):
    cah2.plan(mode,ids)
    with tempfile.TemporaryDirectory() as td:
        signers={i:legacy.LocalSigner(cah2.REG[i][3],td) for i in ids}
        keys=[raw(i,signers[i]) for i in ids]
        tx=b'CAH2 synthetic authorization context'
        expected=cah2.commitment(cah2.policy(mode,ids,keys))
        def callback(j,i,m):return signers[i].sign(m)
        w=cah2.sign(mode,ids,keys,tx,callback)
        if not cah2.verify(tx,w,expected,verify):raise RuntimeError('valid witness rejected')
        if cah2.verify(tx+b'!',w,expected,verify):raise RuntimeError('modified context accepted')
        print('CAH2',ids,'mode',mode,'witness bytes',len(w),'PASS')
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--ids',nargs='+',type=int,default=[1,2,3])
    p.add_argument('--mode',type=int,choices=[0,1],default=0)
    a=p.parse_args();run(tuple(a.ids),a.mode)
