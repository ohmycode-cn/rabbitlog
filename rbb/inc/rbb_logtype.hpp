/**
 * Date   : 2026 - 12 - 28
 * Author : ohmycode-cn
 * E-Mail : ohcode@163.com
 * License: GPL3.0
 **/
#pragma once
#ifndef RBB_LOGTYPE_HPP
#define RBB_LOGTYPE_HPP

#include <unordered_map>
#include <string_view>
#include <string>

namespace rbb
{
    using stv = std::string_view;
    using str = std::string;
    using u32 = unsigned int;
    using i32 = int;
    using smp = std::unordered_map<str, str>;
} // namespace rbb

#endif // RBB_LOGTYPE_HPP
