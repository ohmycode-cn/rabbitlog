/**
 * Date   : 2026 - 12 - 28
 * Author : ohmycode-cn
 * E-Mail : ohcode@163.com
 * License: GPL3.0
 **/
#include "rbb_colorstd.hpp"

namespace rbb::colorstd
{

    /**
     * @brief Builds the ANSI reset and color sequences stored by the object.
     *
     * @param params Color options controlling highlighting, escape-prefix
     * selection, and bold font.
     *
     * @return Always returns true.
     *
     * @details When highlighting is enabled, selects the escape prefix and
     * font code from params and combines them with the fixed color codes; when
     * highlighting is disabled, clears the generated sequences. The resulting
     * reset and color strings are assigned to the object's member fields.
     */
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

    /**
     * @brief Wraps text with the built dark color sequence.
     *
     * @param target Text to wrap.
     *
     * @return target surrounded by the dark-color sequence and reset sequence.
     *
     * @details Concatenates the stored dark and reset sequences around target.
     */
    auto Color::dString(const str &target) -> str
    {
        return dark + target + reset;
    }

    /**
     * @brief Wraps text with the built red color sequence.
     *
     * @param target Text to wrap.
     *
     * @return target surrounded by the red-color sequence and reset sequence.
     *
     * @details Concatenates the stored red and reset sequences around target.
     */
    auto Color::rString(const str &target) -> str
    {
        return red + target + reset;
    }

    /**
     * @brief Wraps text with the built green color sequence.
     *
     * @param target Text to wrap.
     *
     * @return target surrounded by the green-color sequence and reset sequence.
     *
     * @details Concatenates the stored green and reset sequences around target.
     */
    auto Color::gString(const str &target) -> str
    {
        return green + target + reset;
    }

    /**
     * @brief Wraps text with the built yellow color sequence.
     *
     * @param target Text to wrap.
     *
     * @return target surrounded by the yellow-color sequence and reset sequence.
     *
     * @details Concatenates the stored yellow and reset sequences around target.
     */
    auto Color::yString(const str &target) -> str
    {
        return yellow + target + reset;
    }

    /**
     * @brief Wraps text with the built blue color sequence.
     *
     * @param target Text to wrap.
     *
     * @return target surrounded by the blue-color sequence and reset sequence.
     *
     * @details Concatenates the stored blue and reset sequences around target.
     */
    auto Color::bString(const str &target) -> str
    {
        return blue + target + reset;
    }

    /**
     * @brief Wraps text with the built purple color sequence.
     *
     * @param target Text to wrap.
     *
     * @return target surrounded by the purple-color sequence and reset sequence.
     *
     * @details Concatenates the stored purple and reset sequences around target.
     */
    auto Color::pString(const str &target) -> str
    {
        return purple + target + reset;
    }

    /**
     * @brief Wraps text with the built cyan color sequence.
     *
     * @param target Text to wrap.
     *
     * @return target surrounded by the cyan-color sequence and reset sequence.
     *
     * @details Concatenates the stored cyan and reset sequences around target.
     */
    auto Color::cString(const str &target) -> str
    {
        return cyan + target + reset;
    }

    /**
     * @brief Wraps text with the built white color sequence.
     *
     * @param target Text to wrap.
     *
     * @return target surrounded by the white-color sequence and reset sequence.
     *
     * @details Concatenates the stored white and reset sequences around target.
     */
    auto Color::wString(const str &target) -> str
    {
        return white + target + reset;
    }

} // namespace rbb::colorstd
