#pragma once

#include <array>
#include <cstdint>
#include <cstddef>

namespace gateway::protocol
{

inline constexpr std::size_t kSimpleFrameSize = 12;
inline constexpr std::size_t kVelocityFrameSize = 20;

inline constexpr std::uint32_t kSimpleType = 0;
inline constexpr std::uint32_t kComplexType = 1;

inline constexpr std::uint32_t kVelocityPayloadSize = 8;

using SimpleFrame =
    std::array<std::uint8_t, kSimpleFrameSize>;

using VelocityFrame =
    std::array<std::uint8_t, kVelocityFrameSize>;

// Primitive encoding
std::array<std::uint8_t, 4>
encodeUint32LE(std::uint32_t value);

std::array<std::uint8_t, 8>
encodeUint64LE(std::uint64_t value);

std::array<std::uint8_t, 8>
encodeDoubleLE(double value);

// Command encoding
SimpleFrame encodeSimpleCommand(
    std::uint32_t code,
    std::uint32_t parameter
);

VelocityFrame encodeVelocityCommand(
    std::uint32_t code,
    double velocity
);

} // namespace gateway::protocol