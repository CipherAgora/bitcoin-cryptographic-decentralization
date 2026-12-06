"""Local parallel signing gate; not authenticated MPC or persistent nonce storage."""
import secrets
import threading
import cah2

class ApprovalSession:
    def __init__(self, ids, keys, approved_tx):
        self.ids=tuple(ids)
        self.sid=secrets.token_bytes(32)
        self.p=cah2.policy(0,self.ids,keys)
        d=cah2.context(self.p,approved_tx)
        self.messages=tuple(cah2.message(d,j,i) for j,i in enumerate(self.ids))
        self.used=set();self.aborted=False;self.lock=threading.Lock()
    def take(self,sid,j,i,m):
        with self.lock:
            if self.aborted or sid!=self.sid or not 0<=j<len(self.ids) or self.ids[j]!=i or m!=self.messages[j] or j in self.used:
                self.aborted=True
                raise ValueError('unauthorized or repeated signing request; abort')
            self.used.add(j) # burn before invoking the backend, even if signing fails
    def abort(self):
        with self.lock:self.aborted=True
