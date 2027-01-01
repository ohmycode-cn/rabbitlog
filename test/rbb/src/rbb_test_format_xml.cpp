/**
 * Date   : 2027 - 01 - 01
 * Author : ohmycode-cn
 * E-Mail : ohcode@163.com
 * License: GPL3.0
 **/
#include "rbb_format.hpp"
#include "rbb_format_xml.hpp"
#include "rbb_logtype.hpp"
#include "rbb_strmap.hpp"
#include "rbb_test_format_xml.hpp"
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
         * @brief Builds deterministic XML format parameters for tests.
         *
         * @param style Format style selected for the parameters.
         * @param level Log level written to the level field.
         *
         * @return Format parameters populated with fixed sample values.
         *
         * @details Uses the project token map and fixed string fields so XML
         * assertions do not depend on wall-clock time or source locations.
         */
        auto makeXmlParams(const rbb::format::FormatStyles style, const stv level) -> rbb::format::FormatParams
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
         * @brief Prints sample XML output for every log level and style.
         *
         * @return None.
         *
         * @details Formats the fixed sample parameters in default and
         * single-line styles for each log level and writes the results to
         * standard output.
         */
        auto formatXmlSampleOutput() -> void
        {
            namespace f = rbb::format;
            f::FormatXML xml;

            for (const stv level : LEVELS)
            {
                std::println("{}", xml.format(makeXmlParams(f::FormatStyles::DEFAULT_STYLE, level)));
                std::println("{}", xml.format(makeXmlParams(f::FormatStyles::SINGLE_LINE_STYLE, level)));
            }
        }

        /**
         * @brief Builds the expected single-line XML output for a level.
         *
         * @param level Log level inserted into the level field.
         *
         * @return Expected single-line XML string including the newline.
         *
         * @details Keeps the fixed sample fields and element tags in one place
         * so level coverage tests remain concise.
         */
        auto expectedSingleLine(const stv level) -> str
        {
            return str{"<record><time>2026-12-31-09-42-18</time><level>"} + str{level} +
                   "</level><message>boot sequence complete</message>"
                   "<file>src/main.cpp</file><line>42</line></record>\n";
        }

        /**
         * @brief Builds the expected default-style XML output for a level.
         *
         * @param level Log level inserted into the level field.
         *
         * @return Expected indented XML string including the newline.
         *
         * @details Keeps the fixed sample fields, indentation, and element
         * tags in one place so level coverage tests remain concise.
         */
        auto expectedDefault(const stv level) -> str
        {
            return str{"<record>\n"
                       "    <time>2026-12-31-09-42-18</time>\n"
                       "    <level>"} +
                   str{level} +
                   "</level>\n"
                   "    <message>boot sequence complete</message>\n"
                   "    <file>src/main.cpp</file>\n"
                   "    <line>42</line>\n"
                   "</record>\n";
        }

        // Here Write Google Test Source Code.
        /**
         * @brief Verifies single-line XML formatting for every log level.
         *
         * @return None.
         *
         * @details Formats fixed sample parameters in single-line style for
         * each level and checks the record element, child elements, and
         * newline.
         */
        TEST(FormatXmlTest, SingleLineStyle)
        {
            namespace f = rbb::format;
            f::FormatXML xml;

            for (const stv level : LEVELS)
            {
                EXPECT_EQ(
                    xml.format(makeXmlParams(f::FormatStyles::SINGLE_LINE_STYLE, level)),
                    expectedSingleLine(level));
            }
        }

        /**
         * @brief Verifies default indented XML formatting for every log level.
         *
         * @return None.
         *
         * @details Formats fixed sample parameters in default style for each
         * level and checks the indented child elements and closing newline.
         */
        TEST(FormatXmlTest, DefaultStyle)
        {
            namespace f = rbb::format;
            f::FormatXML xml;

            for (const stv level : LEVELS)
            {
                EXPECT_EQ(
                    xml.format(makeXmlParams(f::FormatStyles::DEFAULT_STYLE, level)),
                    expectedDefault(level));
            }
        }
    } // namespace

    /**
     * @brief Runs the XML-format print and/or GoogleTest entry points.
     *
     * @param mode Selected test mode controlling printing and GoogleTest
     * execution.
     *
     * @return S.ok when only printing is selected; otherwise the result of
     * RUN_ALL_TESTS().
     *
     * @details Prints sample XML when mode is OLHY_PRINT or BOTH_PRINT,
     * returning S.ok for OLHY_PRINT. For OLHY_GTEST or BOTH_PRINT, initializes
     * GoogleTest; other modes print an unknown-mode message. Returns the
     * result of RUN_ALL_TESTS().
     */
    auto testFormatXmlMain(const T mode) -> int
    {
        if (T::OLHY_PRINT == mode || T::BOTH_PRINT == mode)
        {
            formatXmlSampleOutput();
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
