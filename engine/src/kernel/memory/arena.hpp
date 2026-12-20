#pragma once
#include <cstddef>
#include <cstdint>
#include <memory>
#include <new>
#include <utility>
namespace milx {
class Arena {
public:
 explicit Arena(std::size_t size):data_(size?std::make_unique<std::byte[]>(size):nullptr),capacity_(size){}
 Arena(const Arena&)=delete;
 Arena& operator=(const Arena&)=delete;
 [[nodiscard]] void* allocate(std::size_t size,std::size_t alignment=alignof(std::max_align_t)){
  if(!alignment||(alignment&(alignment-1)))throw std::bad_alloc();
  auto base=reinterpret_cast<std::uintptr_t>(data_.get());
  auto current=base+offset_;
  if(current<base)throw std::bad_alloc();
  auto aligned=(current+alignment-1)&~(static_cast<std::uintptr_t>(alignment)-1);
  if(aligned<current)throw std::bad_alloc();
  auto padding=static_cast<std::size_t>(aligned-current);
  if(padding>capacity_-offset_||size>capacity_-offset_-padding)throw std::bad_alloc();
  offset_+=padding+size;
  return reinterpret_cast<void*>(aligned);
 }
 template<class T,class... A> T* create(A&&... args){return ::new(allocate(sizeof(T),alignof(T)))T(std::forward<A>(args)...);}
 void reset() noexcept{offset_=0;}
 [[nodiscard]] std::size_t used()const noexcept{return offset_;}
 [[nodiscard]] std::size_t capacity()const noexcept{return capacity_;}
private:
 std::unique_ptr<std::byte[]> data_;
 std::size_t capacity_=0;
 std::size_t offset_=0;
};
}
