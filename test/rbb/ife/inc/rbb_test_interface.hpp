/**
 * Date   : 2026 - 12 - 29
 * Author : ohmycode-cn
 * E-Mail : ohcode@163.com
 * License: GPL3.0
 **/
#pragma once
#ifndef RBB_TEST_INTERFACE_HPP
#define RBB_TEST_INTERFACE_HPP

namespace rbb::test::ife
{
    class Interface
    {
      private:
        Interface() = default;
        ~Interface() = default;
        Interface(const Interface &) = delete;
        Interface &operator=(const Interface &) = delete;

      public:
        static auto get() -> Interface &;
        auto main() -> int;
    };
} // namespace rbb::test::ife

#endif // RBB_TEST_INTERFACE_HPP
