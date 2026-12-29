/**
 * Date   : 2026 - 12 - 27
 * Author : ohmycode-cn
 * E-Mail : ohcode@163.com
 * License: GPL3.0
 **/
#pragma once
#ifndef RBB_OUTPUT_HPP
#define RBB_OUTPUT_HPP

#include "rbb_logtype.hpp"

namespace rbb::output
{
    class Output
    {
      public:
        virtual auto output(const str &line) -> void = 0;
        virtual ~Output() = default;
    };
} // namespace rbb::output

#endif // RBB_OUTPUT_HPP
