#include <iostream>
#include <cstdint>
#include <iomanip>
#include <array>

std::array<uint8_t,4> encodeUint32LE(std::uint32_t value){
    std::array<std::uint8_t,4> bytes{};
    for(std::size_t i=0;i<bytes.size();++i){
        bytes[i]=static_cast<std::uint8_t>(
            (value>>(i*8)) & 0xFF
        );
    }
    return bytes;
}
int main()
{
    std::cout << "----- Type size -----\n";

    std::cout << "uint8_t: "
              << sizeof(std::uint8_t) << '\n';

    std::cout << "uint16_t: "
              << sizeof(std::uint16_t) << '\n';

    std::cout << "uint32_t: "
              << sizeof(std::uint32_t) << '\n';

    std::cout << "uint64_t: "
              << sizeof(std::uint64_t) << '\n';

    std::array<std::uint8_t,4> bytes=encodeUint32LE(0xFFFFFFFF);

    
    std::cout << "----- Little Endian -----\n";

    for (auto byte : bytes)
    {
        std::cout << std::hex
                  << std::setw(2)
                  << std::setfill('0')
                  << static_cast<unsigned int>(byte)
                  << ' ';
    }

    std::cout << '\n';

    return 0;
}