#include "gateway/protocol.hpp"

#include <iostream>
#include <iomanip>
#include <limits>
#include <stdexcept>

template <std::size_t N>
void printFrame(
    const std::array<std::uint8_t, N>& frame
)
{
    std::cout << "Frame size: "
              << frame.size() << '\n';

    for (auto byte : frame)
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
    using namespace gateway::protocol;

    auto bytes=encodeSimpleCommand(
        0xFFFFFFFF,
        0x12345678
    );

    printFrame(bytes);

    std::cout<<"---------------velocity-------------\n";

    constexpr uint32_t testCode=0xFFFFFFFF;

    printFrame(encodeVelocityCommand(testCode, -1.0));

    printFrame(encodeVelocityCommand(testCode, 0.0));


    try{
        auto invalidFrame=encodeVelocityCommand(
        testCode,
        std::numeric_limits<double>::quiet_NaN()
    );

        printFrame(invalidFrame);
        
        return 1;
    }
    catch(const std::invalid_argument& e){
        std::cout<<"Rejective:"<<e.what()<<'\n';
    }
    

    return 0;
}