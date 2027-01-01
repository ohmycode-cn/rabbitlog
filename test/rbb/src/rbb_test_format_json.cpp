/**
 * Date   : 2027 - 01 - 01
 * Author : ohmycode-cn
 * E-Mail : ohcode@163.com
 * License: GPL3.0
 **/
#include "rbb_format.hpp"
#include "rbb_format_json.hpp"
#include "rbb_logtype.hpp"
#include "rbb_strmap.hpp"
#include "rbb_test_format_json.hpp"
#include "rbb_test_ttype.hpp"
#include <gtest/gtest.h>
#include <print>

namespace rbb::test::lib
{
    namespace
    {
        inline constexpr stv LEVELS[]{
            "DEBUG",
            "WARNING",
            "INFO",
            "ERROR",
            "FATAL",
            "PANIC",
        };

        /**
         * @brief Builds deterministic JSON format parameters for tests.
         *
         * @param style Format style selected for the parameters.
         * @param level Log level written to the level field.
         *
         * @return Format parameters populated with fixed sample values.
         *
         * @details Uses the project token map and fixed string fields so JSON
         * assertions do not depend on wall-clock time or source locations.
         */
        auto makeJsonParams(const rbb::format::FormatStyles style, const stv level) -> rbb::format::FormatParams
        {
            return rbb::format::FormatParams{
                .style = style,
                .time = "2026-12-31-09-42-18",
                .level = str{level},
                .message = "boot sequence complete",
                .token = rbb::smps::token_map(),
                .file = "src/main.cpp",
                .line = 42,
            };
        }

        /**
         * @brief Prints sample JSON output for every log level and style.
         *
         * @return None.
         *
         * @details Formats the fixed sample parameters in default and
         * single-line styles for each log level and writes the results to
         * standard output.
         */
        auto formatJsonSampleOutput() -> void
        {
            namespace f = rbb::format;
            f::FormatJson json;

            for (const stv level : LEVELS)
            {
                std::println("{}", json.format(makeJsonParams(f::FormatStyles::DEFAULT_STYLE, level)));
                std::println("{}", json.format(makeJsonParams(f::FormatStyles::SINGLE_LINE_STYLE, level)));
            }
        }

        /**
         * @brief Builds the expected single-line JSON output for a level.
         *
         * @param level Log level inserted into the level field.
         *
         * @return Expected single-line JSON string including the newline.
         *
         * @details Keeps the fixed sample fields and punctuation in one place
         * so level coverage tests remain concise.
         */
        auto expectedSingleLine(const stv level) -> str
        {
            return str{"{ \"time\": \"2026-12-31-09-42-18\", \"level\": \""} + str{level} +
                   "\", \"message\": \"boot sequence complete\", \"file\": \"src/main.cpp\", \"line\": 42 }\n";
        }

        /**
         * @brief Builds the expected default-style JSON output for a level.
         *
         * @param level Log level inserted into the level field.
         *
         * @return Expected indented JSON string including the newline.
         *
         * @details Keeps the fixed sample fields, indentation, and punctuation
         * in one place so level coverage tests remain concise.
         */
        auto expectedDefault(const stv level) -> str
        {
            return str{"{\n"
                       "    \"time\": \"2026-12-31-09-42-18\",\n"
                       "    \"level\": \""} +
                   str{level} +
                   "\",\n"
                   "    \"message\": \"boot sequence complete\",\n"
                   "    \"file\": \"src/main.cpp\",\n"
                   "    \"line\": 42\n"
                   "}\n";
        }

        // Here Write Google Test Source Code.
        /**
         * @brief Verifies single-line JSON formatting for every log level.
         *
         * @return None.
         *
         * @details Formats fixed sample parameters in single-line style for
         * each level and checks the quoted members, spacing, separators, and
         * newline.
         */
        TEST(FormatJsonTest, SingleLineStyle)
        {
            namespace f = rbb::format;
            f::FormatJson json;

            for (const stv level : LEVELS)
            {
                EXPECT_EQ(
                    json.format(makeJsonParams(f::FormatStyles::SINGLE_LINE_STYLE, level)),
                    expectedSingleLine(level));
            }
        }

        /**
         * @brief Verifies default indented JSON formatting for every log level.
         *
         * @return None.
         *
         * @details Formats fixed sample parameters in default style for each
         * level and checks the indented members, separators, and closing
         * newline.
         */
        TEST(FormatJsonTest, DefaultStyle)
        {
            namespace f = rbb::format;
            f::FormatJson json;

            for (const stv level : LEVELS)
            {
                EXPECT_EQ(
                    json.format(makeJsonParams(f::FormatStyles::DEFAULT_STYLE, level)),
                    expectedDefault(level));
            }
        }
    } // namespace

    /**
     * @brief Runs the JSON-format print and/or GoogleTest entry points.
     *
     * @param mode Selected test mode controlling printing and GoogleTest
     * execution.
     *
     * @return S.ok when only printing is selected; otherwise the result of
     * RUN_ALL_TESTS().
     *
     * @details Prints sample JSON when mode is OLHY_PRINT or BOTH_PRINT,
     * returning S.ok for OLHY_PRINT. For OLHY_GTEST or BOTH_PRINT, initializes
     * GoogleTest; other modes print an unknown-mode message. Returns the
     * result of RUN_ALL_TESTS().
     */
    auto testFormatJsonMain(const T mode) -> int
    {
        if (T::OLHY_PRINT == mode || T::BOTH_PRINT == mode)
        {
            formatJsonSampleOutput();
            if (T::BOTH_PRINT != mode)
                return S.ok;
        }
        if (T::OLHY_GTEST == mode || T::BOTH_PRINT == mode)
            testing::InitGoogleTest();
        else
            std::println("Unknown mode :(");
        return RUN_ALL_TESTS();
    }
} // namespace rbb::test::lib
