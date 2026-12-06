// Local BIP340 signing after refresh. Educational arithmetic, not distributed FROST.
#define main refresh_model_main
#include "refresh_model.cpp"
#undef main
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <array>
#include <initializer_list>
#include <string>
using V=std::vector<unsigned char>;
V str(const std::string& s){return V(s.begin(),s.end());}
void append(V& a,const V& b){a.insert(a.end(),b.begin(),b.end());}
V bytes(const B& b){V v(32);check(BN_bn2binpad(b.get(),v.data(),32)==32);return v;}
B integer(const V& v){B b(BN_bin2bn(v.data(),v.size(),nullptr),BN_clear_free);check(bool(b));return b;}
V frame(std::initializer_list<V> fields){V v;for(const auto& b:fields){auto n=uint32_t(b.size());for(int j=24;j>=0;j-=8)v.push_back((n>>j)&255);append(v,b);}return v;}
V sha(const V& v){V h(32);unsigned n=0;check(EVP_Digest(v.data(),v.size(),h.data(),&n,EVP_sha256(),nullptr)&&n==32);return h;}
V tag(const std::string& t,const V& v){auto h=sha(str(t));V b=h;append(b,h);append(b,v);return sha(b);}
V hex(const std::string& s){V b;for(size_t i=0;i<s.size();i+=2)b.push_back(std::stoul(s.substr(i,2),nullptr,16));return b;}
std::pair<V,bool> xy(Curve& c,const Q& p){auto x=c.num(),y=c.num();check(EC_POINT_is_at_infinity(c.g.get(),p.get())==0&&EC_POINT_get_affine_coordinates(c.g.get(),p.get(),x.get(),y.get(),c.ctx.get()));return {bytes(x),bool(BN_is_odd(y.get()))};}
V compressed(Curve& c,const Q& q){V v(33);check(EC_POINT_point2oct(c.g.get(),q.get(),POINT_CONVERSION_COMPRESSED,v.data(),v.size(),c.ctx.get())==33);return v;}
B challenge(Curve& c,const V& r,const V& pk,const V& m){V v=r;append(v,pk);append(v,m);return c.add(integer(tag("BIP0340/challenge",v)),c.num());}
bool verify(Curve& c,const V& pk,const V& m,const V& sig){
 if(pk.size()!=32||m.size()!=32||sig.size()!=64)return false;
 auto q=c.point();auto x=integer(pk);if(!EC_POINT_set_compressed_coordinates(c.g.get(),q.get(),x.get(),0,c.ctx.get())||xy(c,q).first!=pk)return false;
 V r(sig.begin(),sig.begin()+32);auto s=integer(V(sig.begin()+32,sig.end()));if(BN_cmp(s.get(),c.n.get())>=0)return false;
 auto e=challenge(c,r,pk,m);auto R=c.sum(c.gen(s),c.scale(q,c.sub(c.num(),e)));if(EC_POINT_is_at_infinity(c.g.get(),R.get()))return false;auto p=xy(c,R);return p.first==r&&!p.second;
}
V sign(Curve& c,const BS& shares,const QS& pub,const V& pk,const V& m,unsigned epoch,unsigned i,unsigned j){
 check(m.size()==32&&i>=1&&i<j&&j<=3);std::array<unsigned,2> ids{i,j};V sid(32);check(RAND_bytes(sid.data(),sid.size()));
 auto t=frame({str("CA-MPC/refresh-test/v1"),pk,m,bytes(c.num(epoch)),sid});
 std::array<B,2>d{c.rand(),c.rand()},e{c.rand(),c.rand()};std::array<Q,2>D{c.gen(d[0]),c.gen(d[1])},E{c.gen(e[0]),c.gen(e[1])};
 for(unsigned k=0;k<2;k++)t=frame({t,bytes(c.num(ids[k])),compressed(c,D[k]),compressed(c,E[k])});
 BS rho;QS R;for(unsigned k=0;k<2;k++){rho.push_back(c.add(integer(tag("CA-MPC/refresh-test/rho",frame({t,bytes(c.num(ids[k]))}))),c.num()));R.push_back(c.sum(D[k],c.scale(E[k],rho[k])));}
 auto r=xy(c,c.sum(R[0],R[1]));auto ch=challenge(c,r.first,pk,m);auto z=c.num();
 for(unsigned k=0;k<2;k++){auto a=c.num(ids[k]),b=c.num(ids[1-k]);auto l=c.mul(b,c.inv(c.sub(b,a)));auto f=c.mul(ch,l);auto nonce=c.add(d[k],c.mul(rho[k],e[k]));if(r.second)nonce=c.sub(c.num(),nonce);auto zi=c.add(nonce,c.mul(f,shares[ids[k]-1]));auto Ri=r.second?c.scale(R[k],c.sub(c.num(),c.num(1))):c.copy(R[k]);check(c.eq(c.gen(zi),c.sum(Ri,c.scale(pub[ids[k]-1],f))));z=c.add(z,zi);}
 V sig=r.first;append(sig,bytes(z));check(verify(c,pk,m,sig));return sig;
}
int main(){try{
 Curve c;check(verify(c,hex("f9308a019258c31049344f85f89d5229b531c845836f99b08601f113bce036f9"),V(32),hex("e907831f80848d1069a5371b402410364bdf1c5f8307b0084c55f1ce2dca821525f66a4a85ea8b71e482a74f382d2ce5ebeee8fdb2172f477df4900d310536c0")));
 auto d=c.rand(),a=c.rand();auto group=c.gen(d);auto p=xy(c,group);auto pk=p.first;if(p.second)d=c.sub(c.num(),d);group=c.gen(d);BS shares;QS pub;
 for(unsigned i=1;i<=3;i++){shares.push_back(c.add(d,c.mul(a,c.num(i))));check(!BN_is_zero(shares.back().get()));pub.push_back(c.gen(shares.back()));}d.reset();a.reset();unsigned count=0;
 for(unsigned epoch=1;epoch<=5;epoch++){
  std::vector<BS> ds;QS cs;for(unsigned j=0;j<3;j++){auto k=c.rand();cs.push_back(c.gen(k));BS row;for(unsigned i=1;i<=3;i++)row.push_back(c.mul(k,c.num(i)));ds.push_back(std::move(row));}check(c.valid(ds,cs));
  for(unsigned i=1;i<=3;i++){auto expected=c.copy(pub[i-1]);for(unsigned j=0;j<3;j++){shares[i-1]=c.add(shares[i-1],ds[j][i-1]);expected=c.sum(expected,c.scale(cs[j],c.num(i)));}check(!BN_is_zero(shares[i-1].get()));pub[i-1]=c.gen(shares[i-1]);check(c.eq(pub[i-1],expected));}
  for(unsigned i=1;i<=3;i++)for(unsigned j=i+1;j<=3;j++){check(c.eq(c.pair(pub,i,j,epoch,epoch),group));auto m=sha(frame({str("approved"),bytes(c.num(epoch)),V{(unsigned char)i,(unsigned char)j}}));auto sig=sign(c,shares,pub,pk,m,epoch,i,j);check(verify(c,pk,m,sig)&&!verify(c,pk,sha(m),sig));count++;}
 }
 std::cout<<count<<" post-refresh BIP340 signatures verified; 15 wrong messages rejected PASS (no C++ durable journal)\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
