#pragma once
#include "kernel/types.hpp"
#include <cstdint>
#include <memory>
#include <stdexcept>
#include <typeindex>
#include <unordered_map>
#include <utility>
#include <vector>
namespace milx {
class World {
 struct PoolBase { virtual ~PoolBase()=default; virtual void erase(std::uint32_t)=0; };
 template<class T> struct Pool final:PoolBase { std::unordered_map<std::uint32_t,T> values; void erase(std::uint32_t id)override{values.erase(id);} };
 struct Slot { std::uint32_t generation=1; bool alive=false; };
public:
 Entity create(){
  std::uint32_t id;
  if(free_.empty()){id=static_cast<std::uint32_t>(slots_.size());slots_.push_back({});}
  else{id=free_.back();free_.pop_back();}
  slots_[id].alive=true;
  ++count_;
  return{id,slots_[id].generation};
 }
 bool valid(Entity e)const noexcept{return e.index<slots_.size()&&slots_[e.index].alive&&slots_[e.index].generation==e.generation;}
 bool destroy(Entity e){
  if(!valid(e))return false;
  for(auto& pair:pools_)pair.second->erase(e.index);
  auto& slot=slots_[e.index];slot.alive=false;
  if(++slot.generation==0)++slot.generation;
  free_.push_back(e.index);--count_;return true;
 }
 template<class T,class... A>T& add(Entity e,A&&... args){
  require(e);auto& p=pool<T>();auto result=p.values.try_emplace(e.index,std::forward<A>(args)...);
  if(!result.second)throw std::logic_error("Component already exists");
  return result.first->second;
 }
 template<class T>T* get(Entity e){
  if(!valid(e))return nullptr;auto* p=find<T>();if(!p)return nullptr;
  auto it=p->values.find(e.index);return it==p->values.end()?nullptr:&it->second;
 }
 template<class T>bool remove(Entity e){if(!valid(e))return false;auto* p=find<T>();return p&&p->values.erase(e.index)>0;}
 [[nodiscard]] std::size_t count()const noexcept{return count_;}
private:
 void require(Entity e)const{if(!valid(e))throw std::invalid_argument("Invalid entity");}
 template<class T>Pool<T>& pool(){
  auto key=std::type_index(typeid(T));auto it=pools_.find(key);
  if(it==pools_.end()){auto p=std::make_unique<Pool<T>>();auto* raw=p.get();pools_.emplace(key,std::move(p));return *raw;}
  return static_cast<Pool<T>&>(*it->second);
 }
 template<class T>Pool<T>* find(){auto it=pools_.find(std::type_index(typeid(T)));return it==pools_.end()?nullptr:static_cast<Pool<T>*>(it->second.get());}
 std::vector<Slot> slots_;
 std::vector<std::uint32_t> free_;
 std::unordered_map<std::type_index,std::unique_ptr<PoolBase>> pools_;
 std::size_t count_=0;
};
}
