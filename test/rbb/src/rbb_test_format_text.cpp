/**
 * Date   : 2026 - 12 - 31
 * Author : ohmycode-cn
 * E-Mail : ohcode@163.com
 * License: GPL3.0
 **/
#include <stdio.h>
#include <sstream>
#include <print>
// #include <ctime>
#include "rbb_test_format_text.hpp"
#include "rbb_format.hpp"
#include "rbb_format_text.hpp"
#include "rbb_test_ttype.hpp"
#include "rbb_timestd.hpp"
#include "rbb_strmap.hpp"
#include "rbb_test_time.hpp"

namespace rbb::test::lib
{
    namespace
    {
        /**
         * @brief Formats and prints sample log entries in all text styles.
         *
         * @return None.
         *
         * @details Builds format parameters with the current time, token map,
         * source file, and line, then formats DEBUG, WARNING, INFO, ERROR,
         * FATAL, and PANIC sample messages in default style followed by
         * single-line style. The combined output is printed to standard output.
         */
        auto testFormatTextOutput() -> void
        {
            namespace f = rbb::format;
            f::FormatText text;
            auto map{rbb::smps::token_map()};

            auto start_time{START_TIME};
            std::stringstream buf;
            {
                auto style = f::FormatStyles::DEFAULT_STYLE;
                auto var{text.format((f::FormatParams){
                    .style = style,
                    .time = rbb::timestd::timeString(),
                    .level = "DEBUG",
                    .message = "This is test message for debug",
                    .token = map,
                    .file = __FILE__,
                    .line = __LINE__,
                })};
                buf << var;
                var = text.format((f::FormatParams){
                    .style = style,
                    .time = rbb::timestd::timeString(),
                    .level = "WARNING",
                    .message = "This is test message for warning",
                    .token = map,
                    .file = __FILE__,
                    .line = __LINE__,
                });
                buf << var;
                var = text.format((f::FormatParams){
                    .style = style,
                    .time = rbb::timestd::timeString(),
                    .level = "INFO",
                    .message = "This is test message for info",
                    .token = map,
                    .file = __FILE__,
                    .line = __LINE__,
                });
                buf << var;
                var = text.format((f::FormatParams){
                    .style = style,
                    .time = rbb::timestd::timeString(),
                    .level = "ERROR",
                    .message = "This is test message for error",
                    .token = map,
                    .file = __FILE__,
                    .line = __LINE__,
                });
                buf << var;
                var = text.format((f::FormatParams){
                    .style = style,
                    .time = rbb::timestd::timeString(),
                    .level = "FATAL",
                    .message = "This is test message for fatal",
                    .token = map,
                    .file = __FILE__,
                    .line = __LINE__,
                });
                buf << var;
                var = text.format((f::FormatParams){
                    .style = style,
                    .time = rbb::timestd::timeString(),
                    .level = "PANIC",
                    .message = "This is test message for panic",
                    .token = map,
                    .file = __FILE__,
                    .line = __LINE__,
                });
                buf << var;
            }
            {
                auto style = f::FormatStyles::SINGLE_LINE_STYLE;
                auto var{text.format((f::FormatParams){
                    .style = style,
                    .time = rbb::timestd::timeString(),
                    .level = "DEBUG",
                    .message = "This is test message for debug",
                    .token = map,
                    .file = __FILE__,
                    .line = __LINE__,
                })};
                buf << var;
                var = text.format((f::FormatParams){
                    .style = style,
                    .time = rbb::timestd::timeString(),
                    .level = "WARNING",
                    .message = "This is test message for warning",
                    .token = map,
                    .file = __FILE__,
                    .line = __LINE__,
                });
                buf << var;
                var = text.format((f::FormatParams){
                    .style = style,
                    .time = rbb::timestd::timeString(),
                    .level = "INFO",
                    .message = "This is test message for info",
                    .token = map,
                    .file = __FILE__,
                    .line = __LINE__,
                });
                buf << var;
                var = text.format((f::FormatParams){
                    .style = style,
                    .time = rbb::timestd::timeString(),
                    .level = "ERROR",
                    .message = "This is test message for error",
                    .token = map,
                    .file = __FILE__,
                    .line = __LINE__,
                });
                buf << var;
                var = text.format((f::FormatParams){
                    .style = style,
                    .time = rbb::timestd::timeString(),
                    .level = "FATAL",
                    .message = "This is test message for fatal",
                    .token = map,
                    .file = __FILE__,
                    .line = __LINE__,
                });
                buf << var;
                var = text.format((f::FormatParams){
                    .style = style,
                    .time = rbb::timestd::timeString(),
                    .level = "PANIC",
                    .message = "This is test message for panic",
                    .token = map,
                    .file = __FILE__,
                    .line = __LINE__,
                });
                buf << var;
            }
            auto endof_time{ENDOF_TIME};
            const double diff{DIFFS_TIME(endof_time, start_time)};
            std::println("{}", buf.str());
            printf("(DIFFS TIME): %.5f\n", diff);
        }
    } // namespace

    /**
     * @brief Runs the text-format test entry point.
     *
     * @param mode Selected test mode controlling printed output.
     *
     * @return S.ok.
     *
     * @details Prints sample formatted text when mode is OLHY_PRINT or
     * BOTH_PRINT, then returns success.
     */
    auto testFormatTextMain(const T mode) -> int
    {
        if (T::OLHY_PRINT == mode || T::BOTH_PRINT == mode)
        {
            testFormatTextOutput();
            if (T::BOTH_PRINT != mode)
                return S.ok;
        }
        return S.ok;
    }

} // namespace rbb::test::lib
