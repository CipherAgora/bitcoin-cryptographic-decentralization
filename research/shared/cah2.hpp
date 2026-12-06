#pragma once
// CAH2 experimental codec; callbacks supply cryptographic backends.
#include <openssl/evp.h>
#include <algorithm>
#include <array>
#include <cstdint>
#include <future>
#include <stdexcept>
#include <string>
#include <vector>
namespace cah2 {
using B=std::vector<unsigned char>; using W=std::vector<B>;
struct Alg {unsigned family,key,sig;const char* name;};
inline Alg alg(unsigned i){switch(i){case 1:return {1,32,64,"BIP340"};case 2:return {2,1952,3309,"ML-DSA-65"};case 3:return {3,32,7856,"SLH-DSA-SHA2-128s"};case 4:return {3,32,17088,"SLH-DSA-SHA2-128f"};default:throw std::invalid_argument("algorithm");}}
constexpr size_t MAX_TX=1048576,MAX_W=22486;
inline B str(const std::string& s){return B(s.begin(),s.end());}
inline void append(B& o,const B& v){o.insert(o.end(),v.begin(),v.end());}
inline B frame(std::initializer_list<B> fields){B o;for(const auto& v:fields){if(v.size()>UINT32_MAX)throw std::invalid_argument("field bound");uint32_t n=v.size();for(int j=24;j>=0;j-=8)o.push_back((n>>j)&255);append(o,v);}return o;}
inline B digest(const B& b,const EVP_MD* md,size_t n){B out(n);unsigned len=0;if(!EVP_Digest(b.data(),b.size(),out.data(),&len,md,nullptr)||len!=n)throw std::runtime_error("digest");return out;}
struct Plan{size_t policy,witness;};
inline Plan plan(unsigned mode,const B& ids){if(mode>1||(ids.size()!=2&&ids.size()!=3))throw std::invalid_argument("mode/count");std::array<bool,4> seen{};size_t p=6+ids.size(),s=0;for(auto i:ids){auto a=alg(i);if(seen[a.family])throw std::invalid_argument("duplicate family");seen[a.family]=true;p+=a.key;s+=a.sig;}return {p,p+s};}
inline B policy(unsigned mode,const B& ids,const W& keys){auto q=plan(mode,ids);if(keys.size()!=ids.size())throw std::invalid_argument("key count");B p=str("CAH2");p.push_back(mode);p.push_back(ids.size());append(p,ids);p.reserve(q.policy);for(size_t j=0;j<ids.size();++j){if(keys[j].size()!=alg(ids[j]).key)throw std::invalid_argument("key length");append(p,keys[j]);}return p;}
inline B commitment(const B& p){return digest(frame({str("CAH2/policy"),p}),EVP_sha256(),32);}
inline B context(const B& p,const B& tx){if(tx.size()>MAX_TX)throw std::invalid_argument("context bound");return digest(frame({str("CAH2/context"),p,tx}),EVP_sha512(),64);}
inline B message(const B& d,unsigned j,unsigned i){return frame({str("CAH2/component"),B{(unsigned char)j,(unsigned char)i},d});}
inline B advance(const B& d,unsigned j,unsigned i,const B& s){return digest(frame({str("CAH2/step"),d,B{(unsigned char)j,(unsigned char)i},s}),EVP_sha512(),64);}
struct Parsed{unsigned mode;B ids,p;W keys,sigs;};
inline Parsed parse(const B& w){if(w.size()<8||w.size()>MAX_W||w[0]!='C'||w[1]!='A'||w[2]!='H'||w[3]!='2'||(w[5]!=2&&w[5]!=3)||w.size()<size_t(6+w[5]))throw std::invalid_argument("header/length");Parsed x{};x.mode=w[4];x.ids=B(w.begin()+6,w.begin()+6+w[5]);auto q=plan(x.mode,x.ids);if(w.size()!=q.witness)throw std::invalid_argument("exact witness length");size_t pos=6+x.ids.size();for(auto i:x.ids){auto n=alg(i).key;x.keys.emplace_back(w.begin()+pos,w.begin()+pos+n);pos+=n;}x.p=B(w.begin(),w.begin()+pos);for(auto i:x.ids){auto n=alg(i).sig;x.sigs.emplace_back(w.begin()+pos,w.begin()+pos+n);pos+=n;}return x;}
template<class Sign> B sign(unsigned mode,const B& ids,const W& keys,const B& tx,Sign signer){auto p=policy(mode,ids,keys),d=context(p,tx);auto one=[&](size_t j,const B& t){auto i=ids[j];auto s=signer(j,i,message(t,j,i));if(s.size()!=alg(i).sig)throw std::invalid_argument("backend signature length");return s;};W sigs;if(mode==0){std::vector<std::future<B>> jobs;for(size_t j=0;j<ids.size();++j)jobs.push_back(std::async(std::launch::async,[&,j]{return one(j,d);}));for(auto& job:jobs)sigs.push_back(job.get());}else{for(size_t j=0;j<ids.size();++j){sigs.push_back(one(j,d));if(j+1<ids.size())d=advance(d,j,ids[j],sigs.back());}}for(const auto& s:sigs)append(p,s);return p;}
template<class Verify> bool verify(const B& tx,const B& w,const B& expected,Verify backend){if(tx.size()>MAX_TX||expected.size()!=32)return false;try{auto x=parse(w);if(commitment(x.p)!=expected)return false;auto d=context(x.p,tx);for(size_t j=0;j<x.ids.size();++j){auto i=x.ids[j];if(!backend(i,x.keys[j],message(d,j,i),x.sigs[j]))return false;if(x.mode==1&&j+1<x.ids.size())d=advance(d,j,i,x.sigs[j]);}return true;}catch(const std::exception&){return false;}}
}
