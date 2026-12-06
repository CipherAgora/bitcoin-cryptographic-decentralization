// Research only. Not Bitcoin wire/sighash code, not constant-time or audited.
// 2-of-3 Schnorr uses a trusted dealer and simulated honest-party sessions.
// ML-DSA and SLH-DSA use local complete keys, NOT threshold/MPC backends.
#include <openssl/bn.h>
#include <openssl/ec.h>
#include <openssl/evp.h>
#include <openssl/x509.h>
#include <openssl/crypto.h>
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <utility>
#include <future>
#include <iomanip>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
using V=std::vector<unsigned char>;
using B=std::unique_ptr<BIGNUM,decltype(&BN_clear_free)>;
using P=std::unique_ptr<EC_POINT,decltype(&EC_POINT_free)>;
using K=std::unique_ptr<EVP_PKEY,decltype(&EVP_PKEY_free)>;
using MD=std::unique_ptr<EVP_MD_CTX,decltype(&EVP_MD_CTX_free)>;
void check(bool ok,const char* why){if(!ok)throw std::runtime_error(why);}
B bn(){B b(BN_new(),BN_clear_free);check(bool(b),"BN_new");return b;}
B num(unsigned v){auto b=bn();check(BN_set_word(b.get(),v),"BN_set_word");return b;}
B from(const V& v){B b(BN_bin2bn(v.data(),int(v.size()),nullptr),BN_clear_free);check(bool(b),"BN_bin2bn");return b;}
V bytes(const BIGNUM* b){V r(32);check(BN_bn2binpad(b,r.data(),32)==32,"BN_bn2binpad");return r;}
V str(const std::string& s){return V(s.begin(),s.end());}
V join(const V& a,const V& b){V x=a;x.insert(x.end(),b.begin(),b.end());return x;}
V enc(std::initializer_list<V> fields){V out;for(const auto& x:fields){check(x.size()<=0xffffffffULL,"field length");auto n=uint32_t(x.size());for(int j=24;j>=0;j-=8)out.push_back((n>>j)&255);out.insert(out.end(),x.begin(),x.end());}return out;}
V hash(const V& v){V h(32);unsigned n=0;check(EVP_Digest(v.data(),v.size(),h.data(),&n,EVP_sha256(),nullptr)&&n==32,"SHA256");return h;}
V tagged(const std::string& tag,const V& m){auto h=hash(str(tag));return hash(join(join(h,h),m));}
V hex(const std::string& s){V v;for(size_t i=0;i<s.size();i+=2)v.push_back(std::stoul(s.substr(i,2),nullptr,16));return v;}
struct Curve{
 std::unique_ptr<EC_GROUP,decltype(&EC_GROUP_free)> g{EC_GROUP_new_by_curve_name(NID_secp256k1),EC_GROUP_free};
 std::unique_ptr<BN_CTX,decltype(&BN_CTX_free)> ctx{BN_CTX_new(),BN_CTX_free};
 B n=bn();
 Curve(){check(g&&ctx&&EC_GROUP_get_order(g.get(),n.get(),ctx.get()),"curve init");}
 P point(){P p(EC_POINT_new(g.get()),EC_POINT_free);check(bool(p),"point");return p;}
 B random(){auto a=bn();do{check(BN_priv_rand_range(a.get(),n.get()),"random");}while(BN_is_zero(a.get()));return a;}
 B reduce(const BIGNUM* a){auto r=bn();check(BN_nnmod(r.get(),a,n.get(),ctx.get()),"reduce");return r;}
 B add(const BIGNUM* a,const BIGNUM* b){auto r=bn();check(BN_mod_add(r.get(),a,b,n.get(),ctx.get()),"add");return r;}
 B sub(const BIGNUM* a,const BIGNUM* b){auto r=bn();check(BN_mod_sub(r.get(),a,b,n.get(),ctx.get()),"sub");return r;}
 B neg(const BIGNUM* a){return sub(num(0).get(),a);}
 B mul(const BIGNUM* a,const BIGNUM* b){auto r=bn();check(BN_mod_mul(r.get(),a,b,n.get(),ctx.get()),"mul");return r;}
 B inv(const BIGNUM* a){B r(BN_mod_inverse(nullptr,a,n.get(),ctx.get()),BN_clear_free);check(bool(r),"inverse");return r;}
 P gen(const BIGNUM* k){auto r=point();check(EC_POINT_mul(g.get(),r.get(),k,nullptr,nullptr,ctx.get()),"gen");return r;}
 P scale(const EC_POINT* p,const BIGNUM* k){auto r=point();check(EC_POINT_mul(g.get(),r.get(),nullptr,p,k,ctx.get()),"scale");return r;}
 P sum(const EC_POINT* a,const EC_POINT* b){auto r=point();check(EC_POINT_add(g.get(),r.get(),a,b,ctx.get()),"point add");return r;}
 P minus(const EC_POINT* a){P r(EC_POINT_dup(a,g.get()),EC_POINT_free);check(r&&EC_POINT_invert(g.get(),r.get(),ctx.get()),"point negate");return r;}
 bool equal(const EC_POINT* a,const EC_POINT* b){return EC_POINT_cmp(g.get(),a,b,ctx.get())==0;}
 bool infinity(const EC_POINT* a){return EC_POINT_is_at_infinity(g.get(),a)==1;}
 std::pair<V,bool> xy(const EC_POINT* p){auto x=bn(),y=bn();check(!infinity(p)&&EC_POINT_get_affine_coordinates(g.get(),p,x.get(),y.get(),ctx.get()),"xy");return {bytes(x.get()),bool(BN_is_odd(y.get()))};}
 V compressed(const EC_POINT* p){V v(33);check(EC_POINT_point2oct(g.get(),p,POINT_CONVERSION_COMPRESSED,v.data(),v.size(),ctx.get())==33,"compressed point");return v;}
 B challenge(const V& r,const V& pk,const V& m){return reduce(from(tagged("BIP0340/challenge",join(join(r,pk),m))).get());}
};
V msg32(const V& m){return tagged("BTC-hybrid-demo/BIP340",m);}
bool verify_schnorr(const V& pk,const V& m,const V& sig){
 if(pk.size()!=32||m.size()!=32||sig.size()!=64)return false;
 Curve c; auto q=c.point();auto x=from(pk);if(!EC_POINT_set_compressed_coordinates(c.g.get(),q.get(),x.get(),0,c.ctx.get()))return false;
 if(c.infinity(q.get())||c.xy(q.get()).first!=pk)return false;
 V r(sig.begin(),sig.begin()+32);auto s=from(V(sig.begin()+32,sig.end()));if(BN_cmp(s.get(),c.n.get())>=0)return false;
 auto e=c.challenge(r,pk,m);auto sg=c.gen(s.get());auto eq=c.scale(q.get(),c.neg(e.get()).get());auto R=c.sum(sg.get(),eq.get());
 if(c.infinity(R.get()))return false;auto p=c.xy(R.get());return !p.second&&p.first==r;
}
struct Single{
 B d=bn(); V pk;
 Single(){Curve c;d=c.random();auto p=c.xy(c.gen(d.get()).get());pk=p.first;if(p.second)d=c.neg(d.get());}
 V sign(const V& m)const{Curve c;auto k=c.random();auto r=c.xy(c.gen(k.get()).get());if(r.second)k=c.neg(k.get());auto e=c.challenge(r.first,pk,msg32(m));return join(r.first,bytes(c.add(k.get(),c.mul(e.get(),d.get()).get()).get()));}
};
struct Threshold{
 // Trusted dealer transiently knows the key at setup; only shares retained.
 std::array<B,3> shares{bn(),bn(),bn()};V pk;
 Threshold(){Curve c;auto d=c.random(),a=c.random();auto p=c.xy(c.gen(d.get()).get());pk=p.first;if(p.second)d=c.neg(d.get());for(unsigned i=1;i<=3;i++)shares[i-1]=c.add(d.get(),c.mul(a.get(),num(i).get()).get());}
 // Two nonce commitments, session binding, Lagrange weights and share checks.
 // All parties live in one process. No transport/DKG/adversarial-security claim.
 V sign(const V& m,std::vector<unsigned> ids={1,2})const{
  check(ids.size()==2&&ids[0]>=1&&ids[0]<ids[1]&&ids[1]<=3,"need two distinct ordered parties");
  Curve c;auto M=msg32(m);V transcript=enc({str("threshold-demo/v1"),pk,M});
  std::array<B,2> d{c.random(),c.random()},e{c.random(),c.random()};
  std::array<P,2> D{c.gen(d[0].get()),c.gen(d[1].get())},E{c.gen(e[0].get()),c.gen(e[1].get())};
  for(int i=0;i<2;i++)transcript=enc({transcript,bytes(num(ids[i]).get()),c.compressed(D[i].get()),c.compressed(E[i].get())});
  std::array<B,2> rho{bn(),bn()};std::array<P,2> R{c.point(),c.point()};
  for(int i=0;i<2;i++){rho[i]=c.reduce(from(tagged("threshold-demo/rho",enc({transcript,bytes(num(ids[i]).get())}))).get());R[i]=c.sum(D[i].get(),c.scale(E[i].get(),rho[i].get()).get());}
  auto aggregate=c.sum(R[0].get(),R[1].get());auto r=c.xy(aggregate.get());auto challenge=c.challenge(r.first,pk,M);auto z=bn();BN_zero(z.get());
  for(int i=0;i<2;i++){
   auto j=num(ids[1-i]),ii=num(ids[i]);auto l=c.mul(j.get(),c.inv(c.sub(j.get(),ii.get()).get()).get());
   auto nonce=c.add(d[i].get(),c.mul(rho[i].get(),e[i].get()).get());if(r.second)nonce=c.neg(nonce.get());
   auto factor=c.mul(challenge.get(),l.get());auto zi=c.add(nonce.get(),c.mul(factor.get(),shares[ids[i]-1].get()).get());
   auto Ri=r.second?c.minus(R[i].get()):std::move(R[i]);auto Xi=c.gen(shares[ids[i]-1].get());
   auto rhs=c.sum(Ri.get(),c.scale(Xi.get(),factor.get()).get());check(c.equal(c.gen(zi.get()).get(),rhs.get()),"partial signature verification");z=c.add(z.get(),zi.get());
  }
  auto sig=join(r.first,bytes(z.get()));check(verify_schnorr(pk,M,sig),"threshold self check");return sig;
 }
};
bool allowed_slh(const std::string& a){return a=="SLH-DSA-SHA2-128f"||a=="SLH-DSA-SHA2-128s";}
size_t sig_size(const std::string& a){if(a=="BIP340")return 64;if(a=="ML-DSA-65")return 3309;if(a=="SLH-DSA-SHA2-128f")return 17088;if(a=="SLH-DSA-SHA2-128s")return 7856;return 0;}
bool valid_pq_pub(const std::string& a,const V& p){
 V h;size_t n;
 if(a=="ML-DSA-65"){h=hex("308207b2300b0609608648016503040312038207a100");n=1952;}
 else if(a=="SLH-DSA-SHA2-128f"){h=hex("3030300b0609608648016503040315032100");n=32;}
 else if(a=="SLH-DSA-SHA2-128s"){h=hex("3030300b0609608648016503040314032100");n=32;}
 else return false;
 return p.size()==h.size()+n&&std::equal(h.begin(),h.end(),p.begin());
}
struct PQ{
 K key{nullptr,EVP_PKEY_free};V pub;
 PQ(const char* name){key.reset(EVP_PKEY_Q_keygen(nullptr,nullptr,name));check(bool(key),"PQ keygen: OpenSSL 3.5+ required");int n=i2d_PUBKEY(key.get(),nullptr);check(n>0,"DER length");pub.resize(n);auto p=pub.data();check(i2d_PUBKEY(key.get(),&p)==n,"DER key");}
 V sign(const V& m)const{MD c(EVP_MD_CTX_new(),EVP_MD_CTX_free);check(c&&EVP_DigestSignInit_ex(c.get(),nullptr,nullptr,nullptr,nullptr,key.get(),nullptr),"sign init");size_t n=0;check(EVP_DigestSign(c.get(),nullptr,&n,m.data(),m.size()),"sig size");V s(n);check(EVP_DigestSign(c.get(),s.data(),&n,m.data(),m.size()),"PQ sign");s.resize(n);return s;}
 static bool verify(const char* alg,const V& pub,const V& m,const V& s){if(!valid_pq_pub(alg,pub)||s.size()!=sig_size(alg))return false;auto p=pub.data();K k(d2i_PUBKEY(nullptr,&p,pub.size()),EVP_PKEY_free);MD c(EVP_MD_CTX_new(),EVP_MD_CTX_free);return k&&EVP_PKEY_is_a(k.get(),alg)&&p==pub.data()+pub.size()&&c&&EVP_DigestVerifyInit_ex(c.get(),nullptr,nullptr,nullptr,nullptr,k.get(),nullptr)&&EVP_DigestVerify(c.get(),s.data(),s.size(),m.data(),m.size())==1;}
};
using W=std::vector<V>;
V policy(const std::string& mode,const std::string& variant,const W& keys){return enc({str("hybrid-demo/v1"),str(mode),str("BIP340"),keys[0],str("ML-DSA-65"),keys[1],str(variant),keys[2]});}
V component(const V& t,unsigned i){return enc({str("hybrid-component/v1"),V{static_cast<unsigned char>(i)},t});}
V context(const V& tx,const V& pol){return enc({str("SYNTHETIC-NOT-BTC-SIGHASH"),tx,pol});}
W sign_hybrid(bool cascade,const V& tx,const V& pol,const Single& single,const Threshold& threshold,const PQ& b,const PQ& c){
 auto t=context(tx,pol);
 if(cascade){auto a=single.sign(component(t,0));t=enc({t,a});auto sb=b.sign(component(t,1));t=enc({t,sb});return {a,sb,c.sign(component(t,2))};}
 auto a=std::async(std::launch::async,[&]{return threshold.sign(component(t,0));});auto bb=std::async(std::launch::async,[&]{return b.sign(component(t,1));});auto cc=std::async(std::launch::async,[&]{return c.sign(component(t,2));});return {a.get(),bb.get(),cc.get()};
}
bool verify_hybrid(const std::string& mode,const std::string& variant,const V& tx,const W& keys,const W& sigs,const V& expected){
 if((mode!="cascade"&&mode!="joint-threshold-schnorr")||!allowed_slh(variant)||keys.size()!=3||sigs.size()!=3||expected.size()!=32||tx.size()>1048576)return false;
 if(keys[0].size()!=32||!valid_pq_pub("ML-DSA-65",keys[1])||!valid_pq_pub(variant,keys[2]))return false;
 auto pol=policy(mode,variant,keys);if(hash(pol)!=expected)return false;auto t=context(tx,pol);
 for(unsigned i=0;i<3;i++){auto m=component(t,i);bool ok=i==0?verify_schnorr(keys[i],msg32(m),sigs[i]):PQ::verify(i==1?"ML-DSA-65":variant.c_str(),keys[i],m,sigs[i]);if(!ok)return false;if(mode=="cascade")t=enc({t,sigs[i]});}return true;
}
template<class F> double timed(F fn){auto a=std::chrono::steady_clock::now();fn();return std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-a).count();}
double median(std::vector<double> v){std::sort(v.begin(),v.end());return v[v.size()/2];}
int main(int argc,char** argv){try{
 int count=argc>1?std::stoi(argv[1]):11;check(count>0&&count%2==1,"positive odd iteration count");std::cout<<OpenSSL_version(OPENSSL_VERSION)<<"\niterations="<<count<<"\n"<<std::fixed<<std::setprecision(3);
 check(verify_schnorr(hex("f9308a019258c31049344f85f89d5229b531c845836f99b08601f113bce036f9"),V(32),hex("e907831f80848d1069a5371b402410364bdf1c5f8307b0084c55f1ce2dca821525f66a4a85ea8b71e482a74f382d2ce5ebeee8fdb2172f477df4900d310536c0")),"BIP340 vector 0");
 Single a;Threshold th;PQ b("ML-DSA-65");V tx=str("synthetic prevout/amount/recipient A"),m=str("test message");
 for(auto ids:{std::vector<unsigned>{1,2},std::vector<unsigned>{1,3},std::vector<unsigned>{2,3}}){auto s=th.sign(m,ids);check(verify_schnorr(th.pk,msg32(m),s),"threshold subset");check(!verify_schnorr(th.pk,msg32(str("modified")),s),"threshold altered message");}
 bool rejected=false;try{th.sign(m,{1});}catch(const std::runtime_error&){rejected=true;}check(rejected,"one share must fail");std::cout<<"BIP340 vector 0, all 2-of-3 subsets, one-share rejection, threshold altered-message: PASS\n";
 auto measure=[&](const std::string& name,auto sign,auto verify){std::vector<double> x,y;V s;for(int i=0;i<count;i++){x.push_back(timed([&]{s=sign();}));y.push_back(timed([&]{check(verify(s),"component verify");}));}std::cout<<name<<" sign="<<median(x)<<" ms verify="<<median(y)<<" ms bytes="<<s.size()<<"\n";};
 measure("Schnorr-local",[&]{return a.sign(m);},[&](const V& s){return verify_schnorr(a.pk,msg32(m),s);});
 measure("Schnorr-2of3-local-session",[&]{return th.sign(m);},[&](const V& s){return verify_schnorr(th.pk,msg32(m),s);});
 measure("ML-DSA-65-local",[&]{return b.sign(m);},[&](const V& s){return PQ::verify("ML-DSA-65",b.pub,m,s);});
 for(const char* variant:{"SLH-DSA-SHA2-128f","SLH-DSA-SHA2-128s"}){PQ c(variant);measure(variant,[&]{return c.sign(m);},[&](const V& s){return PQ::verify(variant,c.pub,m,s);});
 for(bool chain:{true,false}){std::string mode=chain?"cascade":"joint-threshold-schnorr";W keys{chain?a.pk:th.pk,b.pub,c.pub};auto pol=policy(mode,variant,keys),commit=hash(pol);W sigs;std::vector<double>x,y;
  for(int i=0;i<count;i++){x.push_back(timed([&]{sigs=sign_hybrid(chain,tx,pol,a,th,b,c);}));y.push_back(timed([&]{check(verify_hybrid(mode,variant,tx,keys,sigs,commit),"hybrid verify");}));}
  auto modified=sigs;modified[1][0]^=1;check(!verify_hybrid(mode,variant,tx,keys,modified,commit),"modified signature");modified=sigs;modified.pop_back();check(!verify_hybrid(mode,variant,tx,keys,modified,commit),"missing signature");modified=sigs;std::swap(modified[0],modified[1]);check(!verify_hybrid(mode,variant,tx,keys,modified,commit),"reordered signature");check(!verify_hybrid(mode,variant,join(tx,str("changed")),keys,sigs,commit),"modified transaction");check(!verify_hybrid(mode,variant,tx,keys,sigs,V(32)),"wrong policy");
  W mislabeled{keys[0],keys[1],keys[1]};auto bad=hash(policy(mode,variant,mislabeled));
  check(!verify_hybrid(mode,variant,tx,mislabeled,sigs,bad),"mislabeled key");
  check(!PQ::verify(variant,b.pub,m,b.sign(m)),"algorithm mismatch");
  check(!verify_hybrid(mode,"ML-DSA-65",tx,mislabeled,sigs,hash(policy(mode,"ML-DSA-65",mislabeled))),"duplicate family");
  modified=sigs;modified.push_back(sigs[0]);check(!verify_hybrid(mode,variant,tx,keys,modified,commit),"extra signature");
  modified=sigs;modified[0].pop_back();check(!verify_hybrid(mode,variant,tx,keys,modified,commit),"signature length");
  size_t size=0;for(const auto& s:sigs)size+=s.size();std::cout<<mode<<" "<<variant<<" sign="<<median(x)<<" ms verify="<<median(y)<<" ms signature_bytes="<<size<<" tamper tests PASS\n";
 }}std::cout<<"No network, no threshold ML-DSA/SLH-DSA, no production-security claim.\n";
 }catch(const std::exception& e){std::cerr<<e.what()<<"\n";return 1;} }
