#pragma once
namespace milx {
class ISubsystem {
public:
 virtual ~ISubsystem()=default;
 virtual bool startup()=0;
 virtual void fixedUpdate(double)=0;
 virtual void update(double)=0;
 virtual void shutdown()noexcept=0;
};
}
