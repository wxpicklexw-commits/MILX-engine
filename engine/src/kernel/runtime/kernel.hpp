#pragma once
#include "kernel/runtime/frame_clock.hpp"
#include "kernel/runtime/subsystem.hpp"
#include <cstddef>
#include <vector>
namespace milx {
class Kernel {
public:
 Kernel()=default;
 ~Kernel();
 Kernel(const Kernel&)=delete;
 Kernel& operator=(const Kernel&)=delete;
 bool addSubsystem(ISubsystem&);
 bool startup();
 void frame(double);
 void shutdown()noexcept;
 [[nodiscard]] bool running()const noexcept{return running_;}
 [[nodiscard]] const FrameStep& lastStep()const noexcept{return last_;}
private:
 std::vector<ISubsystem*> systems_;
 std::size_t started_=0;
 FrameClock clock_;
 FrameStep last_{};
 bool running_=false;
};
}
