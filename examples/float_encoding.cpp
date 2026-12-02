#include <iostream>
#include <iomanip>
#include <array>
#include <cstdint>
#include <cstddef>
#include <cstring>
#include <limits>
#include<cmath>

static_assert(
    sizeof(double) == sizeof(std::uint64_t),
    "double must be 64 bits"
);

static_assert(
    std::numeric_limits<double>::is_iec559,
    "IEEE 754 floating point required"
);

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
    // Preserve the IEEE 754 bit representation.
    std::memcpy(&bits, &value, sizeof(value));

    return encodeUint64LE(bits);
}

void printBytes(
    const std::array<std::uint8_t, 8>& bytes
)
{
    for (auto byte : bytes)
    {
        std::cout << std::hex
                  << std::setw(2)
                  << std::setfill('0')
                  << static_cast<unsigned int>(byte)
                  << ' ';
    }

    std::cout << std::dec << '\n';
}

int main()
{   

    std::array<double, 5> values{
    0.0,
    -0.0,
    0.5,
    1.0,
    -1.0
};  

    std::cout << "----- Double Encoding -----\n";

    for(double value:values){
        auto bytes=encodeDoubleLE(value);
        printBytes(bytes);

    }

    std::cout << "\n----- Finite Value Check -----\n";

    double a = 0.5;

    double b =
        std::numeric_limits<double>::infinity();

    double c =
        std::numeric_limits<double>::quiet_NaN();

    if(!std::isfinite(a)){
        std::cout<<"a\n";
    }

    if(!std::isfinite(b)){
        std::cout << "Infinity is not finite\n";
    }
    if(!std::isfinite(c)){
        std::cout << "NaN is not finite\n";
    }

    return 0;
}
