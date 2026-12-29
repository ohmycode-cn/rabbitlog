/**
 * Date   : 2026 - 12 - 29
 * Author : ohmycode-cn
 * E-Mail : ohcode@163.com
 * License: GPL3.0
 **/
#include "rbb_test_colorstd.hpp"
#include "rbb_colorstd.hpp"
#include <print>
#include <string>
#include <syncstream>
#include <iostream>
#include <sstream>
#include <gtest/gtest.h>

namespace rbb::test::lib
{
    namespace
    {
        struct StringList
        {
            const int size{8};
            const std::string list[8]{
                "This is test String 1\n",
                "This is test String 2\n",
                "This is test String 3\n",
                "This is test String 4\n",
                "This is test String 5\n",
                "This is test String 6\n",
                "This is test String 7\n",
                "This is test String 8\n"};
        };

        auto fmtPrintColorstdString() -> void
        {
            const char next{'\n'};
            std::stringstream ss;
            const StringList l;
            using r = rbb::colorstd::Color;
            r t;
            {
                t.build({.highlight = true, .compatible = false, .bold_font = false});
                ss << t.bString(l.list[0])
                   << t.rString(l.list[1])
                   << t.gString(l.list[2])
                   << t.yString(l.list[3])
                   << t.bString(l.list[4])
                   << t.pString(l.list[5])
                   << t.cString(l.list[6])
                   << t.wString(l.list[7])
                   << next;
            }
            {
                t.build({.highlight = true, .compatible = false, .bold_font = true});
                ss << t.bString(l.list[0])
                   << t.rString(l.list[1])
                   << t.gString(l.list[2])
                   << t.yString(l.list[3])
                   << t.bString(l.list[4])
                   << t.pString(l.list[5])
                   << t.cString(l.list[6])
                   << t.wString(l.list[7])
                   << next;
            }
            {
                t.build({.highlight = true, .compatible = true, .bold_font = true});
                ss << t.bString(l.list[0])
                   << t.rString(l.list[1])
                   << t.gString(l.list[2])
                   << t.yString(l.list[3])
                   << t.bString(l.list[4])
                   << t.pString(l.list[5])
                   << t.cString(l.list[6])
                   << t.wString(l.list[7])
                   << next;
            }
            {
                t.build({.highlight = false, .compatible = true, .bold_font = true});
                ss << t.bString(l.list[0])
                   << t.rString(l.list[1])
                   << t.gString(l.list[2])
                   << t.yString(l.list[3])
                   << t.bString(l.list[4])
                   << t.pString(l.list[5])
                   << t.cString(l.list[6])
                   << t.wString(l.list[7])
                   << next;
            }
            {
                t.build({.highlight = false, .compatible = false, .bold_font = true});
                ss << t.bString(l.list[0])
                   << t.rString(l.list[1])
                   << t.gString(l.list[2])
                   << t.yString(l.list[3])
                   << t.bString(l.list[4])
                   << t.pString(l.list[5])
                   << t.cString(l.list[6])
                   << t.wString(l.list[7])
                   << next;
            }
            {
                t.build({.highlight = false, .compatible = true, .bold_font = false});
                ss << t.bString(l.list[0])
                   << t.rString(l.list[1])
                   << t.gString(l.list[2])
                   << t.yString(l.list[3])
                   << t.bString(l.list[4])
                   << t.pString(l.list[5])
                   << t.cString(l.list[6])
                   << t.wString(l.list[7])
                   << next;
            }
            {
                t.build({.highlight = true, .compatible = true, .bold_font = false});
                ss << t.bString(l.list[0])
                   << t.rString(l.list[1])
                   << t.gString(l.list[2])
                   << t.yString(l.list[3])
                   << t.bString(l.list[4])
                   << t.pString(l.list[5])
                   << t.cString(l.list[6])
                   << t.wString(l.list[7])
                   << next;
            }
            {
                t.build({.highlight = false, .compatible = false, .bold_font = false});
                ss << t.bString(l.list[0])
                   << t.rString(l.list[1])
                   << t.gString(l.list[2])
                   << t.yString(l.list[3])
                   << t.bString(l.list[4])
                   << t.pString(l.list[5])
                   << t.cString(l.list[6])
                   << t.wString(l.list[7])
                   << next;
            }
            std::osyncstream(std::cout) << ss.str() << std::endl;
        }

        // Here Write Google Test Source Code.
        TEST(ColorBuildTest, DefaultsDisableHighlight)
        {
            using r = rbb::colorstd::Color;
            r t;
            EXPECT_TRUE(t.build());
            EXPECT_EQ(t.dString("x"), "x");
            EXPECT_EQ(t.rString("x"), "x");
            EXPECT_EQ(t.gString("x"), "x");
            EXPECT_EQ(t.yString("x"), "x");
            EXPECT_EQ(t.bString("x"), "x");
            EXPECT_EQ(t.pString("x"), "x");
            EXPECT_EQ(t.cString("x"), "x");
            EXPECT_EQ(t.wString("x"), "x");
        }

        TEST(ColorBuildTest, HighlightWithoutBold)
        {
            using r = rbb::colorstd::Color;
            r t;
            EXPECT_TRUE(t.build({.highlight = true, .compatible = false, .bold_font = false}));
            EXPECT_EQ(t.dString("t"), "\x1b[0;30mt\x1b[0;0m");
            EXPECT_EQ(t.rString("t"), "\x1b[0;31mt\x1b[0;0m");
            EXPECT_EQ(t.gString("t"), "\x1b[0;32mt\x1b[0;0m");
            EXPECT_EQ(t.yString("t"), "\x1b[0;33mt\x1b[0;0m");
            EXPECT_EQ(t.bString("t"), "\x1b[0;34mt\x1b[0;0m");
            EXPECT_EQ(t.pString("t"), "\x1b[0;35mt\x1b[0;0m");
            EXPECT_EQ(t.cString("t"), "\x1b[0;36mt\x1b[0;0m");
            EXPECT_EQ(t.wString("t"), "\x1b[0;37mt\x1b[0;0m");
        }

        TEST(ColorBuildTest, HighlightWithBold)
        {
            using r = rbb::colorstd::Color;
            r t;
            EXPECT_TRUE(t.build({.highlight = true, .compatible = false, .bold_font = true}));
            EXPECT_EQ(t.dString("t"), "\x1b[1;30mt\x1b[1;0m");
            EXPECT_EQ(t.rString("t"), "\x1b[1;31mt\x1b[1;0m");
            EXPECT_EQ(t.gString("t"), "\x1b[1;32mt\x1b[1;0m");
            EXPECT_EQ(t.yString("t"), "\x1b[1;33mt\x1b[1;0m");
            EXPECT_EQ(t.bString("t"), "\x1b[1;34mt\x1b[1;0m");
            EXPECT_EQ(t.pString("t"), "\x1b[1;35mt\x1b[1;0m");
            EXPECT_EQ(t.cString("t"), "\x1b[1;36mt\x1b[1;0m");
            EXPECT_EQ(t.wString("t"), "\x1b[1;37mt\x1b[1;0m");
        }

        TEST(ColorBuildTest, CompatibleUsesSameEscapeByte)
        {
            using r = rbb::colorstd::Color;
            r t;
            EXPECT_TRUE(t.build({.highlight = true, .compatible = true, .bold_font = false}));
            EXPECT_EQ(t.rString("t"), "\x1b[0;31mt\x1b[0;0m");
        }

        TEST(ColorBuildTest, DisabledHighlightEmitsPlainText)
        {
            using r = rbb::colorstd::Color;
            r t;
            EXPECT_TRUE(t.build({.highlight = false, .compatible = true, .bold_font = true}));
            EXPECT_EQ(t.dString("t"), "t");
            EXPECT_EQ(t.rString("t"), "t");
            EXPECT_EQ(t.gString("t"), "t");
            EXPECT_EQ(t.yString("t"), "t");
            EXPECT_EQ(t.bString("t"), "t");
            EXPECT_EQ(t.pString("t"), "t");
            EXPECT_EQ(t.cString("t"), "t");
            EXPECT_EQ(t.wString("t"), "t");
        }

    } // namespace

    auto colorstdTestMain(const int mode) -> int
    {
        if (0 == mode || 2 == mode)
        {
            fmtPrintColorstdString();
            if (2 != mode)
                return 0;
        }
        if (1 == mode || 2 == mode)
            testing::InitGoogleTest();
        else
            std::println("Unknown mode :(");
        return RUN_ALL_TESTS();
    }
} // namespace rbb::test::lib
