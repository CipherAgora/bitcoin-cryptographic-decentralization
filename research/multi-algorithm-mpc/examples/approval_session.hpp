#pragma once
// Local gate only; not authenticated distributed MPC or durable nonce storage.
#include "cah2.hpp"
#include <openssl/rand.h>
#include <mutex>
namespace cah2 {
class ApprovalSession{
 B ids_,sid_; W messages_;std::vector<bool> used_;bool aborted_=false;std::mutex lock_;
public:
 ApprovalSession(const B& ids,const W& keys,const B& tx):ids_(ids),sid_(32),used_(ids.size(),false){if(RAND_bytes(sid_.data(),sid_.size())!=1)throw std::runtime_error("session randomness");auto d=context(policy(0,ids,keys),tx);for(size_t j=0;j<ids.size();++j)messages_.push_back(message(d,j,ids[j]));}
 const B& sid()const{return sid_;}
 void take(const B& sid,size_t j,unsigned i,const B& m){std::lock_guard<std::mutex> g(lock_);if(aborted_||sid!=sid_||j>=ids_.size()||ids_[j]!=i||m!=messages_[j]||used_[j]){aborted_=true;throw std::invalid_argument("unauthorized or repeated signing request; abort");}used_[j]=true;}
 void abort(){std::lock_guard<std::mutex> g(lock_);aborted_=true;}
};
}
