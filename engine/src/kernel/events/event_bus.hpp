#pragma once
#include <algorithm>
#include <cstdint>
#include <functional>
#include <utility>
#include <vector>
namespace milx {
template<class E> class EventBus {
 struct Entry { std::uint64_t id; std::function<void(const E&)> callback; };
public:
 using Token=std::uint64_t;
 Token subscribe(std::function<void(const E&)> callback){auto id=next_++;entries_.push_back({id,std::move(callback)});return id;}
 bool unsubscribe(Token id){auto n=entries_.size();std::erase_if(entries_,[id](const Entry& e){return e.id==id;});return n!=entries_.size();}
 void publish(const E& event)const{
  auto copy=entries_;
  for(const auto& entry:copy){
   auto it=std::find_if(entries_.begin(),entries_.end(),[&](const Entry& e){return e.id==entry.id;});
   if(it!=entries_.end()&&entry.callback)entry.callback(event);
  }
 }
 [[nodiscard]] std::size_t size()const noexcept{return entries_.size();}
private:
 std::vector<Entry> entries_;
 Token next_=1;
};
}
