/**
 * Date   : 2026 - 12 - 31
 * Author : ohmycode-cn
 * E-Mail : ohcode@163.com
 * License: GPL3.0
 **/
#pragma once
#ifndef RBB_TEST_TTYPE_HPP
#define RBB_TEST_TTYPE_HPP

namespace rbb::test::lib
{
    enum class Ttype
    {
        OLHY_PRINT = 0,
        OLHY_GTEST = 1,
        BOTH_PRINT = 2
    };

    struct StatusCode
    {
        int ok{0};
        int no{1};
    };
    const struct StatusCode STATUS_CODE;
} // namespace rbb::test::lib

#endif // RBB_TEST_TTYPE_HPP
