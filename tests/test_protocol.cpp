#include<gtest/gtest.h>

#include "gateway/protocol.hpp"

#include<array>
#include<cstdint>
#include<limits>
#include<stdexcept>

using namespace gateway::protocol;

TEST(PrimitiveEncodingTest,Uint32LittleEndian)
{
    const std::array<std::uint8_t,4> expect{
        0x78,0x56,0x34,0x12
    };

    auto actual=encodeUint32LE(0x12345678);

    EXPECT_EQ(actual,expect);
}

TEST(PrimitiveEncodingTest,Uint32Zero)
{
    const std::array<std::uint8_t,4> expect{
        0x00,0x00,0x00,0x00
    };

    auto actual=encodeUint32LE(0);

    EXPECT_EQ(actual,expect);
}

TEST(PrimitiveEncodingTest,Uint32Max)
{
    const std::array<std::uint8_t,4> expect{
        0xFF,0xFF,0xFF,0xFF
    };

    auto actual=encodeUint32LE(
        std::numeric_limits<std::uint32_t>::max()
    );

    EXPECT_EQ(actual,expect);
}

TEST(PrimitiveEncodingTest,Uint64LittleEndian)
{
    const std::array<std::uint8_t,8> expect{
        0xF0,0xDE,0xBC,0x9A,
        0x78,0x56,0x34,0x12
    };

    auto actual=encodeUint64LE(0x123456789ABCDEF0ULL);

    EXPECT_EQ(actual,expect);
}

TEST(PrimitiveEncodingTest,DoublePositive)
{
    const std::array<std::uint8_t,8> expect{
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0xE0, 0x3F
    };

    EXPECT_EQ(encodeDoubleLE(0.5),expect);
}

TEST(CommandEncodingTest,SimpleCommand)
{
    const SimpleFrame expect{
        0x78, 0x56, 0x34, 0x12,
        0x2A, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00
    };

    auto actual=encodeSimpleCommand(
        0x12345678,42
    );

    EXPECT_EQ(actual.size(),12U);

    EXPECT_EQ(actual,expect);
}

TEST(CommandEncodingTest,VelocityCommand)
{
    const VelocityFrame expect{
        0x78,0x56,0x34,0x12,
        0x08,0x00,0x00,0x00,
        0x01,0x00,0x00,0x00,
        0x00,0x00,0x00,0x00,0x00,0x00,0xE0,0x3F
    };

    auto actual=encodeVelocityCommand(
        0x12345678,0.5
    );

    EXPECT_EQ(actual.size(),20U);

    EXPECT_EQ(actual,expect);
}
TEST(CommandEncodingTest,RejectNaN)
{
    EXPECT_THROW(
        encodeVelocityCommand(
            0x12345678,
            std::numeric_limits<double>::quiet_NaN()
        ),
        std::invalid_argument
    );


}

TEST(CommandEncodingTest,SimpleCommandBoundary)
{   
    std::array<std::uint8_t,12> expect={
        0xFF,0xFF,0xFF,0xFF,
        0x78,0x56,0x34,0x12,
        0x00,0x00,0x00,0x00
    };

    auto actual=encodeSimpleCommand(0xFFFFFFFF,0x12345678);

    EXPECT_EQ(actual,expect);

}

TEST(CommandEncodingTest,VelocityCommandNegative){
    const VelocityFrame expect{
        0x78,0x56,0x34,0x12,
        0x08,0x00,0x00,0x00,
        0x01,0x00,0x00,0x00,
        0x00,0x00,0x00,0x00,0x00,0x00,0xF0,0xBF
    };

    auto actual=encodeVelocityCommand(0x12345678,-1.0);

    EXPECT_EQ(actual,expect);
}

TEST(CommandEncodingTest,VelocityCommandZero){
    const VelocityFrame expect{
        0x78,0x56,0x34,0x12,
        0x08,0x00,0x00,0x00,
        0x01,0x00,0x00,0x00,
        0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00
    };

    auto actual=encodeVelocityCommand(0x12345678,0.0);

    EXPECT_EQ(actual,expect);
}

TEST(CommandEncodingTest,DoubleNegative)
{
    std::array<std::uint8_t,8> expect{
        0x00,0x00,0x00,0x00,
        0x00,0x00,0xE0,0xBF
    };
    auto actual = encodeDoubleLE(-0.5);

    EXPECT_EQ(actual,expect);
}

TEST(CommandEncodingTest,DoubleNegativeZero)
{
    std::array<std::uint8_t,8> expect{
        0x00,0x00,0x00,0x00,
        0x00,0x00,0x00,0x80
    };
    auto actual = encodeDoubleLE(-0.0);

    EXPECT_EQ(actual,expect);
}

TEST(CommandEncodingTest,RejectPositiveInfinity)
{
    EXPECT_THROW(
        encodeVelocityCommand(
            0x12345678,
            std::numeric_limits<double>::infinity()
        ),
        std::invalid_argument
    );
}

TEST(CommandEncodingTest,RejectNegativeInfinity)
{
    EXPECT_THROW(
        encodeVelocityCommand(
            0x12345678,
            -std::numeric_limits<double>::infinity()
        ),
        std::invalid_argument
    );
}

