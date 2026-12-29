/**
 * Date   : 2026 - 12 - 28
 * Author : ohmycode-cn
 * E-Mail : ohcode@163.com
 * License: GPL3.0
 **/
#pragma once
#ifndef RBB_COLORSTD_HPP
#define RBB_COLORSTD_HPP

#include "rbb_logtype.hpp"

namespace rbb::colorstd
{
    struct ColorParams
    {
        bool highlight{false};
        bool compatible{false};
        bool bold_font{false};
    };

    class Color
    {
      private:
        str reset;
        str dark;
        str red;
        str green;
        str yellow;
        str blue;
        str purple;
        str cyan;
        str white;

      public:
        Color() = default;
        ~Color() = default;

      public:
        auto build(const ColorParams params = {}) -> bool;

      public:
        auto dString(const str &target) -> str;
        auto rString(const str &target) -> str;
        auto gString(const str &target) -> str;
        auto yString(const str &target) -> str;
        auto bString(const str &target) -> str;
        auto pString(const str &target) -> str;
        auto cString(const str &target) -> str;
        auto wString(const str &target) -> str;
    };
} // namespace rbb::colorstd

#endif // RBB_COLORSTD_HPP
