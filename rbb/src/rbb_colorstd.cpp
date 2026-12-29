/**
 * Date   : 2026 - 12 - 28
 * Author : ohmycode-cn
 * E-Mail : ohcode@163.com
 * License: GPL3.0
 **/
#include "rbb_colorstd.hpp"

namespace rbb::colorstd
{

    auto Color::build(const ColorParams params) -> bool
    {

        auto t{&params};

        i32 SIZE{9};
        str LIST[9]{"0", "30", "31", "32", "33", "34", "35", "36", "37"};
        str CHAR;
        str ANSI;
        str FONT;

        if (t->highlight)
        {
            ANSI = t->compatible ? "\033" : "\x1b";
            FONT = t->bold_font ? "[1;" : "[0;";
            CHAR = "m";
        }
        else
        {
            for (i32 i{0}; i < SIZE; i++)
                LIST[i] = "";
            ANSI = "";
            FONT = "";
            CHAR = "";
        }

        reset = ANSI + FONT + LIST[0] + CHAR;
        dark = ANSI + FONT + LIST[1] + CHAR;
        red = ANSI + FONT + LIST[2] + CHAR;
        green = ANSI + FONT + LIST[3] + CHAR;
        yellow = ANSI + FONT + LIST[4] + CHAR;
        blue = ANSI + FONT + LIST[5] + CHAR;
        purple = ANSI + FONT + LIST[6] + CHAR;
        cyan = ANSI + FONT + LIST[7] + CHAR;
        white = ANSI + FONT + LIST[8] + CHAR;

        return true;
    }

    auto Color::dString(const str &target) -> str
    {
        return dark + target + reset;
    }

    auto Color::rString(const str &target) -> str
    {
        return red + target + reset;
    }

    auto Color::gString(const str &target) -> str
    {
        return green + target + reset;
    }

    auto Color::yString(const str &target) -> str
    {
        return yellow + target + reset;
    }

    auto Color::bString(const str &target) -> str
    {
        return blue + target + reset;
    }

    auto Color::pString(const str &target) -> str
    {
        return purple + target + reset;
    }

    auto Color::cString(const str &target) -> str
    {
        return cyan + target + reset;
    }

    auto Color::wString(const str &target) -> str
    {
        return white + target + reset;
    }

} // namespace rbb::colorstd
