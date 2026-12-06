// CAH2 research adapter. Reuse existing backend implementations, not their CLI.
#define CAH2_BACKEND_ONLY
#include "mpc_signature.cpp"
#include "../../shared/cah2.hpp"
#include "approval_session.hpp"

int main(int argc,char** argv){try{
 // CLI: mode (0 parallel / 1 cascade), then ordered algorithm IDs.
 unsigned mode=argc>1?std::stoul(argv[1]):0;
 V ids;if(argc<=2)ids={1,2,3};else for(int j=2;j<argc;j++){auto i=std::stoul(argv[j]);check(i<=255,"algorithm id");ids.push_back(i);}
 cah2::plan(mode,ids);
 check(mode==0&&std::find(ids.begin(),ids.end(),1)!=ids.end(),"MPC demo requires parallel Schnorr; PQ threshold absent");
 std::unique_ptr<Threshold> ecc;
 std::vector<std::unique_ptr<PQ>> pq;W keys;
 for(auto i:ids){if(i==1){ecc=std::make_unique<Threshold>();keys.push_back(ecc->pk);pq.push_back(nullptr);}else{auto a=cah2::alg(i);auto k=std::make_unique<PQ>(a.name);check(valid_pq_pub(a.name,k->pub),"actual key type");auto n=prefix(a.name).size();keys.emplace_back(k->pub.begin()+n,k->pub.end());pq.push_back(std::move(k));}}
 auto tx=str("CAH2 synthetic authorization context"),expected=cah2::commitment(cah2::policy(mode,ids,keys));
 cah2::ApprovalSession gate(ids,keys,tx);
 auto signer=[&](size_t j,unsigned i,const V& m){gate.take(gate.sid(),j,i,m);try{return i==1?ecc->sign(m,{1,2},gate.sid()):pq[j]->sign(m);}catch(...){gate.abort();throw;}};
 auto verify=[](unsigned i,const V& k,const V& m,const V& s){if(i==1)return verify_schnorr(k,msg32(m),s);auto a=cah2::alg(i);return PQ::verify(a.name,join(prefix(a.name),k),m,s);};
 auto w=cah2::sign(mode,ids,keys,tx,signer);check(cah2::verify(tx,w,expected,verify),"valid witness rejected");check(!cah2::verify(join(tx,str("!")),w,expected,verify),"modified context accepted");
 bool repeated=false;try{gate.take(gate.sid(),0,ids[0],cah2::message(cah2::context(cah2::policy(mode,ids,keys),tx),0,ids[0]));}catch(const std::invalid_argument&){repeated=true;}check(repeated,"repeat accepted");
 std::cout<<"Partial-threshold local model ONLY; PQ full local keys.\n";
 std::cout<<"CAH2 mode "<<mode<<" witness bytes "<<w.size()<<" PASS\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
