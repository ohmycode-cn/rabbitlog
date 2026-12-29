/**
 * Date   : 2026 - 12 - 27
 * Author : ohmycode-cn
 * E-Mail : ohcode@163.com
 * License: GPL3.0
 **/
#include "rbb_logtype.hpp"
#include "rbb_timestd.hpp"
#include <chrono>
#include <format>

namespace rbb::timestd
{
    auto time_string() -> str
    {
        auto now = std::chrono::floor<std::chrono::seconds>(
            std::chrono::system_clock::now());
        auto ltm = std::chrono::current_zone()->to_local(now);
        return std::format("{:%Y-%m-%d-%H-%M-%S}", ltm);
    }
} // namespace rbb::timestd
