/**
 * Date   : 2026 - 12 - 27
 * Author : ohmycode-cn
 * E-Mail : ohcode@163.com
 * License: GPL3.0
 **/
#ifdef UNIT_TEST_MODE
#include "rbb_test_interface.hpp"
#endif

#include <print>

static int runc()
{
    std::println("This is main");
    return 0;
}

int main()
{
#ifdef UNIT_TEST_MODE
    std::println("ATTENTION: CURRENT MODE IS UNIT TEST MODE");
    return rbb::test::ife::Interface::get().main();
#else
    return runc();
#endif
}