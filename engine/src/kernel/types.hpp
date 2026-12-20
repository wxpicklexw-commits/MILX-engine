#pragma once
#include <cstdint>
#include <limits>
namespace milx {
struct Entity {
 static constexpr std::uint32_t invalid=std::numeric_limits<std::uint32_t>::max();
 std::uint32_t index=invalid;
 std::uint32_t generation=0;
 [[nodiscard]] constexpr bool validHandle() const noexcept { return index!=invalid; }
 friend constexpr bool operator==(Entity a,Entity b) noexcept { return a.index==b.index&&a.generation==b.generation; }
};
struct Vec3 { float x=0.0f,y=0.0f,z=0.0f; };
struct Transform { Vec3 position{},rotation{},scale{1.0f,1.0f,1.0f}; };
}
