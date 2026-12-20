#include "kernel/runtime/kernel.hpp"
namespace milx {
Kernel::~Kernel(){shutdown();}
bool Kernel::addSubsystem(ISubsystem& system){
 if(running_)return false;
 for(auto* existing:systems_)if(existing==&system)return false;
 systems_.push_back(&system);return true;
}
bool Kernel::startup(){
 if(running_)return true;
 started_=0;
 for(auto* system:systems_){
  if(!system->startup()){shutdown();return false;}
  ++started_;
 }
 clock_.reset();running_=true;return true;
}
void Kernel::frame(double elapsed){
 if(!running_)return;
 last_=clock_.advance(elapsed);
 for(std::size_t i=0;i<last_.steps;++i)for(auto* system:systems_)system->fixedUpdate(last_.fixed);
 for(auto* system:systems_)system->update(last_.delta);
}
void Kernel::shutdown()noexcept{
 while(started_){--started_;systems_[started_]->shutdown();}
 running_=false;
}
}
