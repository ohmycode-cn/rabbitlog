/**
 * Date   : 2026 - 12 - 27
 * Author : ohmycode-cn
 * E-Mail : ohcode@163.com
 * License: GPL3.0
 **/
#pragma once
#ifndef RBB_FORMAT_HPP
#define RBB_FORMAT_HPP

#include "rbb_logtype.hpp"

namespace rbb::format
{

    enum class FormatStyles
    {
        DEFAULT_STYLE = 0,
        SINGLE_LINE_STYLE
    };

    struct FormatParams
    {
        FormatStyles style{FormatStyles::DEFAULT_STYLE};
        stv time;
        str level;
        stv message;
        smp token;
        stv file;
        i32 line;
    };

    class Format
    {
      public:
        virtual auto format(const FormatParams &params) -> str = 0;
        virtual ~Format() = default;
    };
} // namespace rbb::format

#endif // RBB_FORMAT_HPP
