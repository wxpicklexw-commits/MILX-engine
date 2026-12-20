#include "kernel/ecs/world.hpp"
#include "kernel/events/event_bus.hpp"
#include "kernel/memory/arena.hpp"
#include "kernel/runtime/frame_clock.hpp"
#include "kernel/runtime/kernel.hpp"
#include <cassert>
#include <cstdint>
#include <iostream>
#include <new>
#include <vector>
struct Position { float x=0.0f; };
struct Ping { int value=0; };
struct Probe final:milx::ISubsystem {
 std::vector<int>& order;int id;bool success;int fixed=0,updates=0;
 Probe(std::vector<int>& o,int n,bool ok=true):order(o),id(n),success(ok){}
 bool startup()override{order.push_back(id);return success;}
 void fixedUpdate(double)override{++fixed;}
 void update(double)override{++updates;}
 void shutdown()noexcept override{order.push_back(-id);}
};
int main(){
 {milx::Arena arena(256);(void)arena.allocate(7,1);auto* p=arena.allocate(32,32);assert(reinterpret_cast<std::uintptr_t>(p)%32==0);arena.reset();assert(arena.used()==0);bool failed=false;try{(void)arena.allocate(512);}catch(const std::bad_alloc&){failed=true;}assert(failed);}
 {milx::World world;auto e=world.create();world.add<Position>(e,Position{8.0f});assert(world.get<Position>(e)->x==8.0f);assert(world.destroy(e));assert(!world.valid(e));auto replacement=world.create();assert(replacement.index==e.index&&replacement.generation!=e.generation);assert(world.get<Position>(replacement)==nullptr);}
 {milx::EventBus<Ping> events;int total=0;milx::EventBus<Ping>::Token second=0;events.subscribe([&](const Ping& p){total+=p.value;events.unsubscribe(second);});second=events.subscribe([&](const Ping& p){total+=p.value*10;});events.publish(Ping{3});assert(total==3&&events.size()==1);}
 {milx::FrameClock clock;auto step=clock.advance(1.0/30.0);assert(step.steps==2);auto stalled=clock.advance(2.0);assert(stalled.delta<=0.25&&stalled.dropped>1.0&&stalled.steps<=8);}
 {std::vector<int> order;Probe a(order,1),b(order,2,false);milx::Kernel kernel;assert(kernel.addSubsystem(a)&&kernel.addSubsystem(b));assert(!kernel.startup()&&!kernel.running());assert((order==std::vector<int>{1,2,-1}));}
 {std::vector<int> order;Probe a(order,1),b(order,2);milx::Kernel kernel;assert(kernel.addSubsystem(a)&&kernel.addSubsystem(b));assert(kernel.startup());kernel.frame(1.0/30.0);assert(a.fixed==2&&b.fixed==2&&a.updates==1&&b.updates==1);kernel.shutdown();assert((order==std::vector<int>{1,2,-2,-1}));}
 std::cout<<"MILX kernel tests passed\n";
}
