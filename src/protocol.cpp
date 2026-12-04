#include "gateway/protocol.hpp"

#include <algorithm>
#include <cstring>
#include <limits>
#include <cmath>
#include <stdexcept>

namespace gateway::protocol
{

static_assert(
    sizeof(double) == sizeof(std::uint64_t),
    "double must be 64 bits"
);

static_assert(
    std::numeric_limits<double>::is_iec559,
    "IEEE 754 floating point required"
);

std::array<std::uint8_t, 4>
encodeUint32LE(std::uint32_t value)
{
    std::array<std::uint8_t, 4> bytes{};

    for (std::size_t i = 0; i < bytes.size(); ++i)
    {
        bytes[i] = static_cast<std::uint8_t>(
            (value >> (i * 8)) & 0xFF
        );
    }

    return bytes;
}

std::array<std::uint8_t, 8>
encodeUint64LE(std::uint64_t value)
{
    std::array<std::uint8_t, 8> bytes{};

    for (std::size_t i = 0; i < bytes.size(); ++i)
    {
        bytes[i] = static_cast<std::uint8_t>(
            (value >> (i * 8)) & 0xFF
        );
    }

    return bytes;
}

std::array<std::uint8_t, 8>
encodeDoubleLE(double value)
{
    std::uint64_t bits = 0;

    // Preserve the floating-point bit representation.
    std::memcpy(&bits, &value, sizeof(value));

    return encodeUint64LE(bits);
}

SimpleFrame encodeSimpleCommand(
    std::uint32_t code,
    std::uint32_t parameter
)
{
    SimpleFrame frame{};

    auto codeBytes = encodeUint32LE(code);
    auto parameterBytes = encodeUint32LE(parameter);
    auto typeBytes = encodeUint32LE(kSimpleType);

    std::copy(
        codeBytes.begin(),
        codeBytes.end(),
        frame.begin()
    );

    std::copy(
        parameterBytes.begin(),
        parameterBytes.end(),
        frame.begin() + 4
    );

    std::copy(
        typeBytes.begin(),
        typeBytes.end(),
        frame.begin() + 8
    );

    return frame;
}

VelocityFrame encodeVelocityCommand(
    std::uint32_t code,
    double velocity
)
{
    if (!std::isfinite(velocity))
    {
        throw std::invalid_argument(
            "Velocity must be finite"
        );
    }

    VelocityFrame frame{};

    auto codeBytes = encodeUint32LE(code);
    auto sizeBytes = encodeUint32LE(kVelocityPayloadSize);
    auto typeBytes = encodeUint32LE(kComplexType);
    auto velocityBytes = encodeDoubleLE(velocity);

    std::copy(
        codeBytes.begin(),
        codeBytes.end(),
        frame.begin()
    );

    std::copy(
        sizeBytes.begin(),
        sizeBytes.end(),
        frame.begin() + 4
    );

    std::copy(
        typeBytes.begin(),
        typeBytes.end(),
        frame.begin() + 8
    );

    std::copy(
        velocityBytes.begin(),
        velocityBytes.end(),
        frame.begin() + 12
    );

    return frame;
}

} // namespace gateway::protocol