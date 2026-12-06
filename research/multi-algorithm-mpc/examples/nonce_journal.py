"""Crash-persistent, public nonce commitment journal model. Not rollback-proof."""
import hashlib
import os
from pathlib import Path
import sqlite3
import subprocess
import sys
import tempfile

class Journal:
    def __init__(self,path):
        self.db=sqlite3.connect(path,isolation_level=None,timeout=5)
        self.db.execute('PRAGMA journal_mode=WAL')
        self.db.execute('PRAGMA synchronous=FULL')
        self.db.execute('CREATE TABLE IF NOT EXISTS nonce (id BLOB PRIMARY KEY, session BLOB NOT NULL, epoch INTEGER NOT NULL, state INTEGER NOT NULL CHECK(state IN (0,1)))')
    def close(self): self.db.close()
    @staticmethod
    def identity(family,key_id,participant,canonical_commitment):
        fields=(b'CA-MPC/nonce/v1',family,key_id,participant,canonical_commitment)
        return hashlib.sha256(b''.join(len(v).to_bytes(4,'big')+v for v in fields)).digest()
    def reserve(self,nid,session,epoch):
        if len(nid)!=32 or len(session)!=32 or not 0<=epoch<2**63: raise ValueError('identifier/epoch')
        try:
            self.db.execute('INSERT INTO nonce VALUES (?,?,?,0)',(nid,session,epoch))
        except sqlite3.IntegrityError as e: raise ValueError('already reserved or burned') from e
    def consume(self,nid,session,epoch):
        cur=self.db.execute('UPDATE nonce SET state=1 WHERE id=? AND session=? AND epoch=? AND state=0',(nid,session,epoch))
        if cur.rowcount!=1: raise ValueError('unknown, mismatched, or consumed')
    def burn_on_recovery(self):
        # Must run exclusively before any signer becomes active after restart.
        return self.db.execute('UPDATE nonce SET state=1 WHERE state=0').rowcount

def reject(fn):
    try: fn()
    except ValueError: return
    raise AssertionError('unexpected acceptance')

def main():
    with tempfile.TemporaryDirectory() as td:
        p=Path(td)/'journal.sqlite'; j=Journal(p)
        ident=lambda c:j.identity(b'Schnorr',b'key1',b'party1',c)
        a,b=ident(b'commitment-a'),ident(b'commitment-b'); sid=b'S'*32
        j.reserve(a,sid,1); reject(lambda:j.reserve(a,b'T'*32,2))
        reject(lambda:j.consume(a,sid,2)); j.consume(a,sid,1)
        reject(lambda:j.consume(a,sid,1)); j.close()
        # Abrupt child exit after the reserve transaction commits.
        subprocess.run([sys.executable,__file__,'reserve-crash',str(p),b.hex()],check=True)
        j=Journal(p); assert j.burn_on_recovery()==1
        reject(lambda:j.consume(b,sid,1)); reject(lambda:j.reserve(b,sid,2)); j.close()
        print('Persistent reserve/consume, cross-epoch duplicate, crash recovery burn PASS')
        # Explicit limit: restoring an older empty DB defeats purely local state.
        old=Journal(Path(td)/'older.sqlite');old.reserve(a,sid,1);old.close()
        print('Rollback limitation reproduced: older state accepted old ID; independent anchor required')
if __name__=='__main__':
    if not __debug__: raise RuntimeError('run without -O')
    if len(sys.argv)==4 and sys.argv[1]=='reserve-crash':
        j=Journal(sys.argv[2]);j.reserve(bytes.fromhex(sys.argv[3]),b'S'*32,1);os._exit(0)
    main()
