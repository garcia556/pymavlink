/** @file
 *  @brief MAVLink C++11 helper tests.
 */

#pragma once

#include <array>
#include <cstdint>
#include <string>

#include <gtest/gtest.h>

#ifndef MAVLINK_STX
#define MAVLINK_STX 253
#endif

#include "../../../include_v2.0/common/common.hpp"

TEST(set_string, char_array_shorter_string_is_zero_padded)
{
    std::array<char, 8> value{};
    value.fill('x');

    mavlink::set_string(value, std::string("abc"));

    EXPECT_EQ('a', value[0]);
    EXPECT_EQ('b', value[1]);
    EXPECT_EQ('c', value[2]);
    EXPECT_EQ('\0', value[3]);
    EXPECT_EQ('\0', value[4]);
    EXPECT_EQ('\0', value[5]);
    EXPECT_EQ('\0', value[6]);
    EXPECT_EQ('\0', value[7]);
}

TEST(set_string, char_array_exact_size_string_is_not_zero_terminated)
{
    std::array<char, 4> value{};
    value.fill('x');

    mavlink::set_string(value, std::string("abcd"));

    EXPECT_EQ('a', value[0]);
    EXPECT_EQ('b', value[1]);
    EXPECT_EQ('c', value[2]);
    EXPECT_EQ('d', value[3]);
}

TEST(set_string, char_array_longer_string_is_truncated)
{
    std::array<char, 4> value{};
    value.fill('x');

    mavlink::set_string(value, std::string("abcdef"));

    EXPECT_EQ('a', value[0]);
    EXPECT_EQ('b', value[1]);
    EXPECT_EQ('c', value[2]);
    EXPECT_EQ('d', value[3]);
}

TEST(set_string_z, char_array_shorter_string_is_zero_padded)
{
    std::array<char, 8> value{};
    value.fill('x');

    mavlink::set_string_z(value, std::string("abc"));

    EXPECT_EQ('a', value[0]);
    EXPECT_EQ('b', value[1]);
    EXPECT_EQ('c', value[2]);
    EXPECT_EQ('\0', value[3]);
    EXPECT_EQ('\0', value[4]);
    EXPECT_EQ('\0', value[5]);
    EXPECT_EQ('\0', value[6]);
    EXPECT_EQ('\0', value[7]);
}

TEST(set_string_z, char_array_exact_size_string_is_truncated_and_zero_terminated)
{
    std::array<char, 4> value{};
    value.fill('x');

    mavlink::set_string_z(value, std::string("abcd"));

    EXPECT_EQ('a', value[0]);
    EXPECT_EQ('b', value[1]);
    EXPECT_EQ('c', value[2]);
    EXPECT_EQ('\0', value[3]);
}

TEST(set_string_z, char_array_longer_string_is_truncated_and_zero_terminated)
{
    std::array<char, 4> value{};
    value.fill('x');

    mavlink::set_string_z(value, std::string("abcdef"));

    EXPECT_EQ('a', value[0]);
    EXPECT_EQ('b', value[1]);
    EXPECT_EQ('c', value[2]);
    EXPECT_EQ('\0', value[3]);
}
