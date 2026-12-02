#include <iostream>
#include <cstdint>
#include <cstddef>

struct LayoutA
{
    std::uint8_t a;
    double b;
    std::uint32_t c;
};

struct LayoutB
{
    double b;
    std::uint32_t c;
    std::uint8_t a;
};


int main()
{
    std::cout << "----- Basic Types -----\n";

    std::cout << "uint32_t size: "
              << sizeof(std::uint32_t) << '\n';

    std::cout << "uint32_t alignment: "
              << alignof(std::uint32_t) << '\n';

    std::cout << "double size: "
              << sizeof(double) << '\n';

    std::cout << "double alignment: "
              << alignof(double) << '\n';

    std::cout << "\n----- LayoutA -----\n";

    std::cout << "size: "
              << sizeof(LayoutA) << '\n';

    std::cout << "alignment: "
              << alignof(LayoutA) << '\n';

    std::cout << "a offset: "
              << offsetof(LayoutA, a) << '\n';

    std::cout << "b offset: "
              << offsetof(LayoutA, b) << '\n';
    
    std::cout << "c offset: "
              << offsetof(LayoutA, c) << '\n';



    
    std::cout << "\n----- LayoutB -----\n";

    std::cout << "size: "
              << sizeof(LayoutB) << '\n';

    std::cout << "alignment: "
              << alignof(LayoutB) << '\n';

    std::cout << "a offset: "
              << offsetof(LayoutB, a) << '\n';
    
    std::cout << "b offset: "
              << offsetof(LayoutB, b) << '\n';
    
    std::cout << "c offset: "
              << offsetof(LayoutB, c) << '\n';

    return 0;
}