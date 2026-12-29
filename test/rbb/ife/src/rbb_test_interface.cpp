/**
 * Date   : 2026 - 12 - 29
 * Author : ohmycode-cn
 * E-Mail : ohcode@163.com
 * License: GPL3.0
 **/
#include "rbb_test_interface.hpp"
#include "rbb_test_colorstd.hpp"

namespace rbb::test::ife
{
    struct ModeParams
    {
        const int only_print{0};
        const int only_gtest{1};
        const int both_print{2};
    };
    const struct ModeParams MP;

    struct RuncParams
    {
        int mode;
        int (*func)(const int mode);
        int *flag;
    };

    static auto runc(const RuncParams &params) -> int
    {
        if (nullptr == params.func || nullptr == params.flag || 1 == *params.flag)
            return 1;
        if (1 == params.func(params.mode))
        {
            *params.flag = 1;
            return 1;
        }
        return 0;
    }
} // namespace rbb::test::ife

namespace rbb::test::ife
{
    auto Interface::get() -> Interface &
    {
        static Interface instance;
        return instance;
    }

    auto Interface::main() -> int
    {
        namespace m = rbb::test::lib;
        int flag = 0;
        flag = runc({.mode = MP.both_print, .func = m::colorstdTestMain, .flag = &flag});
        return flag;
    }
} // namespace rbb::test::ife
