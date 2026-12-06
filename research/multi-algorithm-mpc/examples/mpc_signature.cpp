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
#include <filesystem>
#include <fstream>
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
struct Threshold{
 // Trusted dealer transiently knows the key at setup; only shares retained.
 std::array<B,3> shares{bn(),bn(),bn()};V pk;
 std::array<V,3> verification_keys;std::array<std::array<V,2>,3> weights;
 Threshold(){Curve c;auto d=c.random(),a=c.random();auto p=c.xy(c.gen(d.get()).get());pk=p.first;if(p.second)d=c.neg(d.get());for(unsigned i=1;i<=3;i++){shares[i-1]=c.add(d.get(),c.mul(a.get(),num(i).get()).get());check(!BN_is_zero(shares[i-1].get()),"zero share; retry setup");verification_keys[i-1]=c.compressed(c.gen(shares[i-1].get()).get());}
  const unsigned subsets[3][2]={{1,2},{1,3},{2,3}};
  for(unsigned k=0;k<3;k++)for(unsigned i=0;i<2;i++){auto j=num(subsets[k][1-i]),ii=num(subsets[k][i]);auto l=c.mul(j.get(),c.inv(c.sub(j.get(),ii.get()).get()).get());weights[k][i]=bytes(l.get());}
 }
 // Two nonce commitments, session binding, Lagrange weights and share checks.
 // All parties live in one process. No transport/DKG/adversarial-security claim.
 V sign(const V& m,std::vector<unsigned> ids={1,2},const V& session_id={})const{
  check(session_id.empty()||session_id.size()==32,"session id length");
  check(ids.size()==2&&ids[0]>=1&&ids[0]<ids[1]&&ids[1]<=3,"need two distinct ordered parties");
  Curve c;auto M=msg32(m);V transcript=session_id.empty()?enc({str("threshold-demo/v1"),pk,M}):enc({str("threshold-demo/session/v2"),pk,M,session_id});
  std::array<B,2> d{c.random(),c.random()},e{c.random(),c.random()};
  std::array<P,2> D{c.gen(d[0].get()),c.gen(d[1].get())},E{c.gen(e[0].get()),c.gen(e[1].get())};
  for(int i=0;i<2;i++)transcript=enc({transcript,bytes(num(ids[i]).get()),c.compressed(D[i].get()),c.compressed(E[i].get())});
  std::array<B,2> rho{bn(),bn()};std::array<P,2> R{c.point(),c.point()};
  for(int i=0;i<2;i++){rho[i]=c.reduce(from(tagged("threshold-demo/rho",enc({transcript,bytes(num(ids[i]).get())}))).get());R[i]=c.sum(D[i].get(),c.scale(E[i].get(),rho[i].get()).get());}
  auto aggregate=c.sum(R[0].get(),R[1].get());auto r=c.xy(aggregate.get());auto challenge=c.challenge(r.first,pk,M);auto z=bn();BN_zero(z.get());
  for(int i=0;i<2;i++){
   auto subset=ids[0]==2?2:(ids[1]==3?1:0);auto l=from(weights[subset][i]);
   auto nonce=c.add(d[i].get(),c.mul(rho[i].get(),e[i].get()).get());if(r.second)nonce=c.neg(nonce.get());
   auto factor=c.mul(challenge.get(),l.get());auto zi=c.add(nonce.get(),c.mul(factor.get(),shares[ids[i]-1].get()).get());
   auto Ri=r.second?c.minus(R[i].get()):std::move(R[i]);auto Xi=c.point();const auto& xp=verification_keys[ids[i]-1];check(EC_POINT_oct2point(c.g.get(),Xi.get(),xp.data(),xp.size(),c.ctx.get()),"cached public share");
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
constexpr size_t POLICY_BYTES=2022,MAX_WITNESS=22483,MAX_TX=1048576;
V prefix(const std::string& a){
 if(a=="ML-DSA-65")return hex("308207b2300b0609608648016503040312038207a100");
 if(a=="SLH-DSA-SHA2-128f")return hex("3030300b0609608648016503040315032100");
 if(a=="SLH-DSA-SHA2-128s")return hex("3030300b0609608648016503040314032100");
 return {};
}
V sha512(const V& v){V h(64);unsigned n=0;check(EVP_Digest(v.data(),v.size(),h.data(),&n,EVP_sha512(),nullptr)&&n==64,"SHA512");return h;}
bool valid_xonly(const V& pk){
 if(pk.size()!=32)return false;
 Curve c;auto q=c.point();auto x=from(pk);
 return EC_POINT_set_compressed_coordinates(c.g.get(),q.get(),x.get(),0,c.ctx.get())==1&&!c.infinity(q.get())&&c.xy(q.get()).first==pk;
}
V policy(const std::string& mode,const std::string& variant,const W& keys){
 if((mode!="parallel"&&mode!="cascade")||!allowed_slh(variant)||keys.size()!=3||!valid_xonly(keys[0])||!valid_pq_pub("ML-DSA-65",keys[1])||!valid_pq_pub(variant,keys[2]))return {};
 V p=str("CAH1");p.push_back(mode=="cascade"?1:0);p.push_back(variant=="SLH-DSA-SHA2-128s"?1:0);
 p.reserve(POLICY_BYTES);p.insert(p.end(),keys[0].begin(),keys[0].end());p.insert(p.end(),keys[1].begin()+prefix("ML-DSA-65").size(),keys[1].end());p.insert(p.end(),keys[2].begin()+prefix(variant).size(),keys[2].end());return p;
}
V component(const V& t,unsigned i){return enc({str("CAH1/component"),V{static_cast<unsigned char>(i)},t});}
V context(const V& tx,const V& pol){check(tx.size()<=MAX_TX&&pol.size()==POLICY_BYTES,"context bounds");return sha512(enc({str("CAH1/context"),pol,tx}));}
V advance(const V& t,unsigned i,const V& s){return sha512(enc({str("CAH1/step"),t,V{static_cast<unsigned char>(i)},s}));}
bool sig_lengths(const std::string& variant,const W& sigs){return allowed_slh(variant)&&sigs.size()==3&&sigs[0].size()==64&&sigs[1].size()==3309&&sigs[2].size()==sig_size(variant);}
V pack_witness(const std::string& mode,const std::string& variant,const W& keys,const W& sigs){
 auto w=policy(mode,variant,keys);check(w.size()==POLICY_BYTES&&sig_lengths(variant,sigs),"bad witness");
 w.reserve(POLICY_BYTES+64+3309+sig_size(variant));for(const auto& s:sigs)w.insert(w.end(),s.begin(),s.end());return w;
}
struct Parsed{std::string mode,variant;W keys,sigs;};
bool unpack_witness(const V& w,Parsed& out){
 if(w.size()<POLICY_BYTES||w.size()>MAX_WITNESS||!std::equal(w.begin(),w.begin()+4,str("CAH1").begin())||w[4]>1||w[5]>1)return false;
 out.mode=w[4]?"cascade":"parallel";out.variant=w[5]?"SLH-DSA-SHA2-128s":"SLH-DSA-SHA2-128f";
 if(w.size()!=POLICY_BYTES+64+3309+sig_size(out.variant))return false;
 out.keys={V(w.begin()+6,w.begin()+38),join(prefix("ML-DSA-65"),V(w.begin()+38,w.begin()+1990)),join(prefix(out.variant),V(w.begin()+1990,w.begin()+2022))};
 out.sigs={V(w.begin()+2022,w.begin()+2086),V(w.begin()+2086,w.begin()+5395),V(w.begin()+5395,w.end())};return true;
}
void wire_kat(){
 W keys{hex("79be667ef9dcbbac55a06295ce870b07029bfcdb2dce28d959f2815b16f81798"),join(prefix("ML-DSA-65"),V(1952)),join(prefix("SLH-DSA-SHA2-128s"),V(32))};
 auto p=policy("cascade","SLH-DSA-SHA2-128s",keys),t=context(str("wire-kat"),p);
 check(hash(p)==hex("53e5745c68f8ba32434b102fc1efd2f2c54b7af318039b2a8e22ba74271c6feb"),"CAH1 commitment KAT");
 check(t==hex("ae786159c9a69693dd4f6a349a66876bc50e7d2244d9861afabbb041451eb3fc00731e3a69e4f981732f423eb26310e4d17b18afafafc2e430d644884521a826")&&component(t,0).size()==91,"CAH1 context KAT");
 check(advance(t,0,V(64))==hex("19a5588dae15bb03bf843b1364bcb04afebe231a11b9cd0e83ea381b4c372e7afcedf16ee1bfac02d0054a89fde00caa4f8690a41707a118bbb8eec34c8b710d"),"CAH1 transcript KAT");
 auto w=pack_witness("cascade","SLH-DSA-SHA2-128s",keys,W{V(64),V(3309),V(7856)});Parsed x;
 check(w.size()==13251&&unpack_witness(w,x)&&x.keys==keys,"CAH1 parser KAT");
 std::cout<<"CAH1 structural/hash KAT PASS (dummy PQ keys/signatures; no crypto claim)\n";
}
W sign_hybrid(const V& tx,const V& pol,const Threshold& threshold,const PQ& b,const PQ& c){
 auto t=context(tx,pol);
 auto a=std::async(std::launch::async,[&]{return threshold.sign(component(t,0));});auto bb=std::async(std::launch::async,[&]{return b.sign(component(t,1));});auto cc=std::async(std::launch::async,[&]{return c.sign(component(t,2));});return {a.get(),bb.get(),cc.get()};
}
bool verify_hybrid(const std::string& mode,const std::string& variant,const V& tx,const W& keys,const W& sigs,const V& expected){
 if((mode!="parallel"&&mode!="cascade")||!sig_lengths(variant,sigs)||keys.size()!=3||expected.size()!=32||tx.size()>MAX_TX)return false;
 if(keys[0].size()!=32||!valid_pq_pub("ML-DSA-65",keys[1])||!valid_pq_pub(variant,keys[2]))return false;
 auto pol=policy(mode,variant,keys);if(pol.size()!=POLICY_BYTES||hash(pol)!=expected)return false;auto t=context(tx,pol);
 for(unsigned i=0;i<3;i++){auto m=component(t,i);bool ok=i==0?verify_schnorr(keys[i],msg32(m),sigs[i]):PQ::verify(i==1?"ML-DSA-65":variant.c_str(),keys[i],m,sigs[i]);if(!ok)return false;if(mode=="cascade"&&i<2)t=advance(t,i,sigs[i]);}return true;
}
bool verify_wire(const V& tx,const V& w,const V& expected){Parsed p;return unpack_witness(w,p)&&verify_hybrid(p.mode,p.variant,tx,p.keys,p.sigs,expected);}
V read_blob(const std::filesystem::path& p,size_t max){
 std::ifstream in(p,std::ios::binary|std::ios::ate);check(bool(in),"open fixture");auto size=in.tellg();check(size>=0&&static_cast<size_t>(size)<=max,"fixture length");
 V v(static_cast<size_t>(size));in.seekg(0);if(!v.empty())in.read(reinterpret_cast<char*>(v.data()),v.size());check(bool(in)&&in.peek()==std::char_traits<char>::eof(),"fixture read");return v;
}
void write_blob(const std::filesystem::path& p,const V& v){std::ofstream out(p,std::ios::binary|std::ios::trunc);check(bool(out),"open export");out.write(reinterpret_cast<const char*>(v.data()),v.size());check(bool(out),"write fixture");}
void export_fixture(const std::filesystem::path& p,const V& tx,const V& w,const V& expected){std::filesystem::create_directories(p);write_blob(p/"tx.bin",tx);write_blob(p/"witness.bin",w);write_blob(p/"commitment.bin",expected);}
bool check_fixture(const std::filesystem::path& p){return verify_wire(read_blob(p/"tx.bin",MAX_TX),read_blob(p/"witness.bin",MAX_WITNESS),read_blob(p/"commitment.bin",32));}
template<class F> double timed(F fn){auto a=std::chrono::steady_clock::now();fn();return std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-a).count();}
double median(std::vector<double> v){std::sort(v.begin(),v.end());return v[v.size()/2];}
#ifndef CAH2_BACKEND_ONLY
int main(int argc,char** argv){try{
 if(argc==3&&std::string(argv[1])=="--verify-dir"){check(check_fixture(argv[2]),"fixture rejected");std::cout<<"CAH1 fixture verification PASS\n";return 0;}
 wire_kat();const std::string export_dir=argc>2?argv[2]:"";
 int count=argc>1?std::stoi(argv[1]):11;check(count>0&&count%2==1,"positive odd iteration count");std::cout<<OpenSSL_version(OPENSSL_VERSION)<<"\niterations="<<count<<"\n"<<std::fixed<<std::setprecision(3);
 check(verify_schnorr(hex("f9308a019258c31049344f85f89d5229b531c845836f99b08601f113bce036f9"),V(32),hex("e907831f80848d1069a5371b402410364bdf1c5f8307b0084c55f1ce2dca821525f66a4a85ea8b71e482a74f382d2ce5ebeee8fdb2172f477df4900d310536c0")),"BIP340 vector 0");
 Threshold th;PQ b("ML-DSA-65");V tx=str("synthetic prevout/amount/recipient A"),m=str("test message");
 for(auto ids:{std::vector<unsigned>{1,2},std::vector<unsigned>{1,3},std::vector<unsigned>{2,3}}){auto s=th.sign(m,ids);check(verify_schnorr(th.pk,msg32(m),s),"threshold subset");check(!verify_schnorr(th.pk,msg32(str("modified")),s),"threshold altered message");}
 bool rejected=false;try{th.sign(m,{1});}catch(const std::runtime_error&){rejected=true;}check(rejected,"one share must fail");std::cout<<"BIP340 vector 0, all 2-of-3 subsets, one-share rejection, threshold altered-message: PASS\n";
 auto measure=[&](const std::string& name,auto sign,auto verify){std::vector<double> x,y;V s;for(int i=0;i<count;i++){x.push_back(timed([&]{s=sign();}));y.push_back(timed([&]{check(verify(s),"component verify");}));}std::cout<<name<<" sign="<<median(x)<<" ms verify="<<median(y)<<" ms bytes="<<s.size()<<"\n";};
 measure("Schnorr-2of3-local-session",[&]{return th.sign(m);},[&](const V& s){return verify_schnorr(th.pk,msg32(m),s);});
 measure("ML-DSA-65-local",[&]{return b.sign(m);},[&](const V& s){return PQ::verify("ML-DSA-65",b.pub,m,s);});
 for(const char* variant:{"SLH-DSA-SHA2-128f","SLH-DSA-SHA2-128s"}){PQ c(variant);measure(variant,[&]{return c.sign(m);},[&](const V& s){return PQ::verify(variant,c.pub,m,s);});
 {std::string mode="parallel";W keys{th.pk,b.pub,c.pub};auto pol=policy(mode,variant,keys),commit=hash(pol);W sigs;std::vector<double>x,y;
  V witness;for(int i=0;i<count;i++){x.push_back(timed([&]{sigs=sign_hybrid(tx,pol,th,b,c);}));witness=pack_witness(mode,variant,keys,sigs);y.push_back(timed([&]{check(verify_wire(tx,witness,commit),"hybrid wire verify");}));}
  auto modified=sigs;modified[1][0]^=1;check(!verify_hybrid(mode,variant,tx,keys,modified,commit),"modified signature");modified=sigs;modified.pop_back();check(!verify_hybrid(mode,variant,tx,keys,modified,commit),"missing signature");modified=sigs;std::swap(modified[0],modified[1]);check(!verify_hybrid(mode,variant,tx,keys,modified,commit),"reordered signature");check(!verify_hybrid(mode,variant,join(tx,str("changed")),keys,sigs,commit),"modified transaction");check(!verify_hybrid(mode,variant,tx,keys,sigs,V(32)),"wrong policy");
  W mislabeled{keys[0],keys[1],keys[1]};auto bad=hash(policy(mode,variant,mislabeled));
  check(!verify_hybrid(mode,variant,tx,mislabeled,sigs,bad),"mislabeled key");
  check(!PQ::verify(variant,b.pub,m,b.sign(m)),"algorithm mismatch");
  check(!verify_hybrid(mode,"ML-DSA-65",tx,mislabeled,sigs,hash(policy(mode,"ML-DSA-65",mislabeled))),"duplicate family");
  modified=sigs;modified.push_back(sigs[0]);check(!verify_hybrid(mode,variant,tx,keys,modified,commit),"extra signature");
  modified=sigs;modified[0].pop_back();check(!verify_hybrid(mode,variant,tx,keys,modified,commit),"signature length");
  auto truncated=witness;truncated.pop_back();check(!verify_wire(tx,truncated,commit),"truncated witness");
  auto extra=witness;extra.push_back(0);check(!verify_wire(tx,extra,commit),"extra byte");
  auto wrong_mode=witness;wrong_mode[4]^=1;check(!verify_wire(tx,wrong_mode,commit),"mode substitution");
  auto wrong_header=witness;wrong_header[0]^=1;check(!verify_wire(tx,wrong_header,commit),"wrong magic");
  check(!verify_wire(join(tx,str("changed")),witness,commit),"wire modified context");
  check(!verify_wire(tx,witness,V(32)),"wire wrong commitment");
  if(!export_dir.empty())export_fixture(std::filesystem::path(export_dir)/(mode+"-"+std::string(variant).substr(std::string(variant).size()-4)),tx,witness,commit);
  size_t size=0;for(const auto& s:sigs)size+=s.size();std::cout<<mode<<" "<<variant<<" sign="<<median(x)<<" ms verify="<<median(y)<<" ms signature_bytes="<<size<<" witness_bytes="<<witness.size()<<" tamper tests PASS\n";
 }}std::cout<<"No network, no threshold ML-DSA/SLH-DSA, no production-security claim.\n";
 }catch(const std::exception& e){std::cerr<<e.what()<<"\n";return 1;} }

#endif // CAH2_BACKEND_ONLY
