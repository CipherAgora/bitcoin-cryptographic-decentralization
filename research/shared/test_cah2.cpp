// Real PQ fixture harness for the shared codec, no ECC/MPC security claim.
#include "cah2.hpp"
#include <openssl/x509.h>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
namespace fs=std::filesystem;
using cah2::B;using cah2::W;
using Key=std::unique_ptr<EVP_PKEY,decltype(&EVP_PKEY_free)>;
using Md=std::unique_ptr<EVP_MD_CTX,decltype(&EVP_MD_CTX_free)>;
void require(bool ok){if(!ok)throw std::runtime_error("test failed");}
B hex(const std::string& s){B b;for(size_t j=0;j<s.size();j+=2)b.push_back(std::stoul(s.substr(j,2),nullptr,16));return b;}
B prefix(unsigned i){switch(i){case 2:return hex("308207b2300b0609608648016503040312038207a100");case 3:return hex("3030300b0609608648016503040314032100");case 4:return hex("3030300b0609608648016503040315032100");default:throw std::invalid_argument("PQ only");}}
B raw(EVP_PKEY* k,unsigned i){auto n=i2d_PUBKEY(k,nullptr);require(n>0);B p(n);auto q=p.data();require(i2d_PUBKEY(k,&q)==n);auto h=prefix(i);require(p.size()==h.size()+cah2::alg(i).key&&std::equal(h.begin(),h.end(),p.begin()));return B(p.begin()+h.size(),p.end());}
B pqsign(EVP_PKEY* k,const B& m){Md d(EVP_MD_CTX_new(),EVP_MD_CTX_free);require(d&&EVP_DigestSignInit_ex(d.get(),nullptr,nullptr,nullptr,nullptr,k,nullptr));size_t n=0;require(EVP_DigestSign(d.get(),nullptr,&n,m.data(),m.size()));B s(n);require(EVP_DigestSign(d.get(),s.data(),&n,m.data(),m.size()));s.resize(n);return s;}
bool pqverify(unsigned i,const B& k,const B& m,const B& s){auto der=prefix(i);cah2::append(der,k);const auto* p=der.data();Key pk(d2i_PUBKEY(nullptr,&p,der.size()),EVP_PKEY_free);Md d(EVP_MD_CTX_new(),EVP_MD_CTX_free);return pk&&p==der.data()+der.size()&&EVP_PKEY_is_a(pk.get(),cah2::alg(i).name)&&d&&EVP_DigestVerifyInit_ex(d.get(),nullptr,nullptr,nullptr,nullptr,pk.get(),nullptr)&&EVP_DigestVerify(d.get(),s.data(),s.size(),m.data(),m.size())==1;}
void write(const fs::path& p,const B& b){std::ofstream f(p,std::ios::binary);f.write(reinterpret_cast<const char*>(b.data()),b.size());require(bool(f));}
B read(const fs::path& p,size_t max){std::ifstream f(p,std::ios::binary|std::ios::ate);require(bool(f));auto n=f.tellg();require(n>=0&&size_t(n)<=max);B b(static_cast<size_t>(n));f.seekg(0);if(!b.empty())f.read(reinterpret_cast<char*>(b.data()),b.size());require(bool(f));return b;}
int main(int argc,char** argv){try{require(argc==3);fs::path root=argv[2];if(std::string(argv[1])=="verify")return cah2::verify(read(root/"tx",cah2::MAX_TX),read(root/"w",cah2::MAX_W),read(root/"c",32),pqverify)?0:1;
require(std::string(argv[1])=="generate");for(unsigned v:{3,4}){Key a(EVP_PKEY_Q_keygen(nullptr,nullptr,cah2::alg(2).name),EVP_PKEY_free),b(EVP_PKEY_Q_keygen(nullptr,nullptr,cah2::alg(v).name),EVP_PKEY_free);require(a&&b);for(unsigned mode:{0,1}){B ids{2,(unsigned char)v};W keys{raw(a.get(),2),raw(b.get(),v)};if(mode==1){std::reverse(ids.begin(),ids.end());std::reverse(keys.begin(),keys.end());}auto tx=cah2::str("CAH2 actual PQ fixture");auto w=cah2::sign(mode,ids,keys,tx,[&](size_t,unsigned i,const B& m){return pqsign(i==2?a.get():b.get(),m);});auto c=cah2::commitment(cah2::policy(mode,ids,keys));require(cah2::verify(tx,w,c,pqverify));auto dir=root/(std::to_string(v)+"-"+std::to_string(mode));fs::create_directories(dir);write(dir/"tx",tx);write(dir/"w",w);write(dir/"c",c);}}return 0;}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
