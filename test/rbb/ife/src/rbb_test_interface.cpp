/**
 * Date   : 2026 - 12 - 29
 * Author : ohmycode-cn
 * E-Mail : ohcode@163.com
 * License: GPL3.0
 **/
#include <stdio.h>
#include <ctime> // IWYU pragma: keep it
#include "rbb_test_alias.hpp"
#include "rbb_test_ttype.hpp"
#include "rbb_test_interface.hpp"
#include "rbb_test_colorstd.hpp"
#include "rbb_test_format_json.hpp"
#include "rbb_test_format_text.hpp"
#include "rbb_test_format_xml.hpp"
#include "rbb_test_output_file.hpp"
#include "rbb_test_time.hpp"

namespace rbb::test::ife::lim
{
    using rbb::test::alias::S;
    using rbb::test::alias::T;
    struct ModeParams
    {
        T only_print{T::OLHY_PRINT};
        T only_gtest{T::OLHY_GTEST};
        T both_print{T::BOTH_PRINT};
    };

    const struct ModeParams MP;

    struct RuncParams
    {
        T mode;
        int (*func)(const T mode);
        int *flag;
    };

    /**
     * @brief Runs a test function and propagates its failure status.
     *
     * @param params Test dispatch parameters containing mode, function
     * pointer, and shared failure flag.
     *
     * @return S.ok when the function succeeds, or S.no on invalid input or
     * failure.
     *
     * @details Returns S.no immediately if func or flag is null, or if the
     * shared flag already indicates failure. Calls func(params.mode); on
     * failure sets *params.flag to S.no and returns S.no.
     */
    static auto runc(const RuncParams &params) -> int
    {
        if (nullptr == params.func || nullptr == params.flag || S.no == *params.flag)
            return S.no;
        if (S.no == params.func(params.mode))
        {
            *params.flag = S.no;
            return S.no;
        }
        return S.ok;
    }
} // namespace rbb::test::ife::lim

namespace rbb::test::ife
{
    using rbb::test::alias::S;
    using rbb::test::alias::T;

    /**
     * @brief Returns the process-wide interface singleton.
     *
     * @return Reference to the single Interface instance.
     *
     * @details Constructs the instance on first use with function-local
     * static storage.
     */
    auto Interface::get() -> Interface &
    {
        static Interface instance;
        return instance;
    }

    /**
     * @brief Runs the configured format and output sink tests.
     *
     * @return S.ok if all dispatched tests succeed; otherwise S.no.
     *
     * @details Executes colorstdTestMain, testFormatTextMain,
     * testFormatJsonMain, testFormatXmlMain, and testOutputFileMain in the
     * configured mode through lim::runc(), sharing one failure flag so earlier
     * failures are preserved.
     */
    auto Interface::main() -> int
    {
        namespace l = rbb::test::ife::lim;
        namespace m = rbb::test::lib;

        auto mode{l::MP.only_gtest};
        int flag = S.ok;
        auto start_time{START_TIME};
        {
            flag = l::runc({.mode = mode, .func = m::colorstdTestMain, .flag = &flag});
            flag = l::runc({.mode = mode, .func = m::testFormatTextMain, .flag = &flag});
            flag = l::runc({.mode = mode, .func = m::testFormatJsonMain, .flag = &flag});
            flag = l::runc({.mode = mode, .func = m::testFormatXmlMain, .flag = &flag});
            flag = l::runc({.mode = mode, .func = m::testOutputFileMain, .flag = &flag});
        }
        auto endof_time{ENDOF_TIME};
        const double diff{DIFFS_TIME(endof_time, start_time)};
        printf("Total execution time difference: %.5f\n", diff);
        return flag;
    }
} // namespace rbb::test::ife
