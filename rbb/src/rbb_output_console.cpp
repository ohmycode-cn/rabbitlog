/**
 * Date   : 2026 - 12 - 27
 * Author : ohmycode-cn
 * E-Mail : ohcode@163.com
 * License: GPL3.0
 **/
#include <syncstream>
#include <iostream>
#include "rbb_logtype.hpp"
#include "rbb_output_console.hpp"

namespace rbb::output
{
    /**
     * @brief Writes one log line to standard output.
     *
     * @param line Formatted log line to write.
     *
     * @return None.
     *
     * @details Uses a synchronized output stream so concurrent writers do
     * not interleave with this line, then appends a newline.
     */
    auto OutputConsole::output(const str &line) -> void
    {
        std::osyncstream(std::cout) << line << std::endl;
    }

} // namespace rbb::output
