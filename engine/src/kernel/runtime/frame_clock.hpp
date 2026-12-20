#pragma once
#include <algorithm>
#include <cmath>
#include <cstddef>
namespace milx {
struct FrameStep { double delta=0.0; double fixed=1.0/60.0; double alpha=0.0; double dropped=0.0; std::size_t steps=0; };
class FrameClock {
public:
 explicit FrameClock(double fixed=1.0/60.0,double maximum=0.25,std::size_t maxSteps=8):fixed_(fixed),maximum_(maximum),maxSteps_(maxSteps){}
 FrameStep advance(double elapsed)noexcept{
  FrameStep out;out.fixed=fixed_;
  auto safe=std::max(0.0,elapsed);out.delta=std::min(safe,maximum_);out.dropped=safe-out.delta;accumulator_+=out.delta;
  while(fixed_>0.0&&accumulator_>=fixed_&&out.steps<maxSteps_){accumulator_-=fixed_;++out.steps;}
  if(fixed_>0.0&&accumulator_>=fixed_){auto remainder=std::fmod(accumulator_,fixed_);out.dropped+=accumulator_-remainder;accumulator_=remainder;}
  out.alpha=fixed_>0.0?std::clamp(accumulator_/fixed_,0.0,1.0):0.0;
  return out;
 }
 void reset()noexcept{accumulator_=0.0;}
private:
 double fixed_,maximum_,accumulator_=0.0;
 std::size_t maxSteps_;
};
}
