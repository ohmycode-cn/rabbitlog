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

/**
 * @brief Prints the default main message.
 *
 * @return 0 on success.
 *
 * @details Writes "This is main" followed by a newline to standard output.
 */
static int runc()
{
    std::println("This is main");
    return 0;
}

/**
 * @brief Runs the program entry point.
 *
 * @return Status code returned by the selected entry path.
 *
 * @details In UNIT_TEST_MODE, prints the unit-test-mode notice and delegates
 * to the test interface main function; otherwise delegates to runc().
 */
int main()
{
#ifdef UNIT_TEST_MODE
    std::println("ATTENTION: CURRENT MODE IS UNIT TEST MODE");
    return rbb::test::ife::Interface::get().main();
#else
    return runc();
#endif
}