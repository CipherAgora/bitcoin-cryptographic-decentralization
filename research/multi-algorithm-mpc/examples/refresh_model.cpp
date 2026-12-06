// Local 2-of-3 secp256k1 refresh arithmetic only; not distributed MPC.
#include <openssl/bn.h>
#include <openssl/ec.h>
#include <openssl/obj_mac.h>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <vector>
using B=std::unique_ptr<BIGNUM,decltype(&BN_clear_free)>;
using Q=std::unique_ptr<EC_POINT,decltype(&EC_POINT_free)>;
using BS=std::vector<B>;using QS=std::vector<Q>;
void check(bool ok){if(!ok)throw std::runtime_error("operation or test failed");}
struct Curve{
 std::unique_ptr<EC_GROUP,decltype(&EC_GROUP_free)> g{EC_GROUP_new_by_curve_name(NID_secp256k1),EC_GROUP_free};
 std::unique_ptr<BN_CTX,decltype(&BN_CTX_free)> ctx{BN_CTX_new(),BN_CTX_free};
 B n{BN_new(),BN_clear_free};
 Curve(){check(g&&ctx&&n&&EC_GROUP_get_order(g.get(),n.get(),ctx.get()));}
 B num(unsigned i=0){B a(BN_new(),BN_clear_free);check(a&&BN_set_word(a.get(),i));return a;}
 B rand(){auto r=num();do{check(BN_priv_rand_range(r.get(),n.get()));}while(BN_is_zero(r.get()));return r;}
 B add(const B& a,const B& b){auto r=num();check(BN_mod_add(r.get(),a.get(),b.get(),n.get(),ctx.get()));return r;}
 B sub(const B& a,const B& b){auto r=num();check(BN_mod_sub(r.get(),a.get(),b.get(),n.get(),ctx.get()));return r;}
 B mul(const B& a,const B& b){auto r=num();check(BN_mod_mul(r.get(),a.get(),b.get(),n.get(),ctx.get()));return r;}
 B inv(const B& a){B r(BN_mod_inverse(nullptr,a.get(),n.get(),ctx.get()),BN_clear_free);check(bool(r));return r;}
 Q point(){Q p(EC_POINT_new(g.get()),EC_POINT_free);check(bool(p));return p;}
 Q gen(const B& a){auto r=point();check(EC_POINT_mul(g.get(),r.get(),a.get(),nullptr,nullptr,ctx.get()));return r;}
 Q scale(const Q& a,const B& b){auto r=point();check(EC_POINT_mul(g.get(),r.get(),nullptr,a.get(),b.get(),ctx.get()));return r;}
 Q sum(const Q& a,const Q& b){auto r=point();check(EC_POINT_add(g.get(),r.get(),a.get(),b.get(),ctx.get()));return r;}
 bool eq(const Q& a,const Q& b){return EC_POINT_cmp(g.get(),a.get(),b.get(),ctx.get())==0;}
 Q copy(const Q& a){Q r(EC_POINT_dup(a.get(),g.get()),EC_POINT_free);check(bool(r));return r;}
 Q pair(const QS& pub,unsigned i,unsigned j,unsigned ei,unsigned ej){
  if(i==j||ei!=ej)throw std::invalid_argument("mixed epoch or duplicate");
  auto a=num(i),b=num(j);return sum(scale(pub[i-1],mul(b,inv(sub(b,a)))),scale(pub[j-1],mul(a,inv(sub(a,b)))));
 }
 bool valid(const std::vector<BS>& ds,const QS& cs){for(unsigned j=0;j<3;j++)for(unsigned i=1;i<=3;i++)if(!eq(gen(ds[j][i-1]),scale(cs[j],num(i))))return false;return true;}
};
int main(){try{
 Curve c;auto d=c.rand(),a=c.rand();auto group=c.gen(d);BS shares;QS pub;
 for(unsigned i=1;i<=3;i++){shares.push_back(c.add(d,c.mul(a,c.num(i))));check(!BN_is_zero(shares.back().get()));pub.push_back(c.gen(shares.back()));}d.reset();a.reset();
 unsigned checks=0,mixed=0,tamper=0;
 for(unsigned epoch=1;epoch<=5;epoch++){
  std::vector<BS> ds;QS cs;for(unsigned j=0;j<3;j++){auto k=c.rand();cs.push_back(c.gen(k));BS row;for(unsigned i=1;i<=3;i++)row.push_back(c.mul(k,c.num(i)));ds.push_back(std::move(row));}
  auto original=c.add(ds[0][1],c.num());ds[0][1]=c.add(ds[0][1],c.num(1));check(!c.valid(ds,cs));tamper++;ds[0][1]=std::move(original);check(c.valid(ds,cs));
  QS previous;for(auto& p:pub)previous.push_back(c.copy(p));
  bool changed=false;for(unsigned i=1;i<=3;i++){auto expected=c.copy(pub[i-1]);for(unsigned j=0;j<3;j++){shares[i-1]=c.add(shares[i-1],ds[j][i-1]);expected=c.sum(expected,c.scale(cs[j],c.num(i)));}check(!BN_is_zero(shares[i-1].get()));pub[i-1]=c.gen(shares[i-1]);check(c.eq(pub[i-1],expected));changed|=!c.eq(pub[i-1],previous[i-1]);}check(changed);
  for(unsigned i=1;i<=3;i++)for(unsigned j=i+1;j<=3;j++){check(c.eq(c.pair(pub,i,j,epoch,epoch),group));checks++;try{c.pair(pub,i,j,epoch-1,epoch);throw std::runtime_error("mixed accepted");}catch(const std::invalid_argument&){mixed++;}}
 }
 std::cout<<"5 refresh epochs; "<<checks<<" public-key checks; "<<mixed<<" mixed-epoch rejects; "<<tamper<<" tamper rejects PASS\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
