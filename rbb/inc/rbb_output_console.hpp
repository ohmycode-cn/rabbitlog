/**
 * Date   : 2026 - 12 - 27
 * Author : ohmycode-cn
 * E-Mail : ohcode@163.com
 * License: GPL3.0
 **/
#pragma once
#ifndef RBB_OUTPUT_CONSOLE_HPP
#define RBB_OUTPUT_CONSOLE_HPP

#include "rbb_logtype.hpp"
#include "rbb_output.hpp"

namespace rbb::output
{
    class OutputConsole : public Output
    {
      public:
        auto output(const str &line) -> void override;
        ~OutputConsole() override = default;
    };
} // namespace rbb::output

#endif // RBB_OUTPUT_CONSOLE_HPP
