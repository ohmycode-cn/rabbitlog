/**
 * Date   : 2026 - 12 - 27
 * Author : ohmycode-cn
 * E-Mail : ohcode@163.com
 * License: GPL3.0
 **/
#pragma once
#ifndef RBB_FORMAT_TEXT_HPP
#define RBB_FORMAT_TEXT_HPP

#include <sstream>
#include "rbb_format.hpp"
#include "rbb_logtype.hpp"

namespace rbb::format
{
    class FormatText : public Format
    {
      private:
        auto single_line_style(const FormatParams &params) -> std::stringstream;
        auto default_style(const FormatParams &params) -> std::stringstream;

      public:
        auto format(const FormatParams &params) -> str override;
        FormatText() = default;
        ~FormatText() override = default;
    };
} // namespace rbb::format

#endif // RBB_FORMAT_TEXT_HPP
