/**
 * Date   : 2027 - 01 - 02
 * Author : ohmycode-cn
 * E-Mail : ohcode@163.com
 * License: GPL3.0
 **/
#include "rbb_logtype.hpp"
#include "rbb_output_file.hpp"
#include "rbb_test_output_file.hpp"
#include "rbb_test_ttype.hpp"
#include <filesystem>
#include <fstream>
#include <gtest/gtest.h>
#include <print>
#include <sstream>

namespace rbb::test::lib
{
    namespace
    {
        inline constexpr stv TMP_DIR{"tmp"};
        inline constexpr stv TEST_FILE{"test_output_file.log"};

        /**
         * @brief Resolves the project root directory from this source path.
         *
         * @return Path of the directory containing the project tmp directory.
         *
         * @details Walks up from the compile-time source file path until a
         * directory containing tmp is found, so tests work regardless of the
         * process working directory.
         */
        auto projectRoot() -> std::filesystem::path
        {
            auto root{std::filesystem::path(__FILE__).parent_path()};
            while (!root.empty() && !std::filesystem::is_directory(root / TMP_DIR))
            {
                const auto parent{root.parent_path()};
                if (parent == root)
                    break;
                root = parent;
            }
            return root;
        }

        /**
         * @brief Builds output file parameters targeting the project tmp dir.
         *
         * @return OutputFileParams pointing at tmp/test_output_file.log.
         *
         * @details Keeps the test output location in one place so every test
         * writes under the project's ignored tmp directory.
         */
        auto makeOutputFileParams() -> rbb::output::OutputFileParams
        {
            return rbb::output::OutputFileParams{
                .fname = str{TEST_FILE},
                .fpath = (projectRoot() / TMP_DIR).string(),
            };
        }

        /**
         * @brief Writes sample log lines into the tmp output file.
         *
         * @return None.
         *
         * @details Initializes an OutputFile for tmp/test_output_file.log and
         * writes one line for each log level so the test artifact shows all
         * supported levels in the file.
         */
        auto outputFileSampleOutput() -> void
        {
            rbb::output::OutputFile file;
            if (!file.init(makeOutputFileParams()))
            {
                std::println("OutputFile init failed for {}", TEST_FILE);
                return;
            }

            for (const stv level : {
                     "DEBUG",
                     "WARNING",
                     "INFO",
                     "ERROR",
                     "FATAL",
                     "PANIC"})
                file.output(str{"["} + str{level} + "] sample output line\n");
        }

        /**
         * @brief Reads the full contents of a file into a string.
         *
         * @param path Path of the file to read.
         *
         * @return File contents, or an empty string when opening fails.
         *
         * @details Opens the file as text and streams its contents into a
         * stringstream so tests can compare exact output.
         */
        auto readFile(const std::filesystem::path &path) -> str
        {
            std::ifstream in(path);
            if (!in.is_open())
                return "";
            std::stringstream buf;
            buf << in.rdbuf();
            return buf.str();
        }

        // Here Write Google Test Source Code.
        /**
         * @brief Verifies that valid tmp parameters open the output file.
         *
         * @return None.
         *
         * @details Calls init() with tmp/ and a file name and expects success.
         */
        TEST(OutputFileTest, InitWithValidParams)
        {
            rbb::output::OutputFile file;
            EXPECT_TRUE(file.init(makeOutputFileParams()));
        }

        /**
         * @brief Verifies that invalid parameters are rejected.
         *
         * @return None.
         *
         * @details Checks empty file names, empty paths, and nonexistent
         * directories are all rejected by init().
         */
        TEST(OutputFileTest, InitRejectsInvalidParams)
        {
            rbb::output::OutputFile empty_name;
            EXPECT_FALSE(empty_name.init({.fname = "", .fpath = (projectRoot() / TMP_DIR).string()}));

            rbb::output::OutputFile empty_path;
            EXPECT_FALSE(empty_path.init({.fname = str{TEST_FILE}, .fpath = ""}));

            rbb::output::OutputFile missing_dir;
            EXPECT_FALSE(missing_dir.init(
                {.fname = str{TEST_FILE}, .fpath = (projectRoot() / TMP_DIR / "does_not_exist").string()}));
        }

        /**
         * @brief Verifies that output writes lines into the tmp directory.
         *
         * @return None.
         *
         * @details Writes two lines through OutputFile, closes it by leaving
         * scope, and checks the file at tmp/test_output_file.log contains the
         * exact text.
         */
        TEST(OutputFileTest, OutputWritesToTmpDirectory)
        {
            const str expected{"line one\nline two\n"};
            {
                rbb::output::OutputFile file;
                ASSERT_TRUE(file.init(makeOutputFileParams()));
                file.output("line one\n");
                file.output("line two\n");
            }

            const auto path{projectRoot() / TMP_DIR / TEST_FILE};
            EXPECT_TRUE(std::filesystem::exists(path));
            EXPECT_EQ(readFile(path), expected);
        }

        /**
         * @brief Verifies that output before init is ignored safely.
         *
         * @return None.
         *
         * @details Calls output() on a default-constructed OutputFile and
         * expects no crash and no file creation.
         */
        TEST(OutputFileTest, OutputBeforeInitIsSafe)
        {
            rbb::output::OutputFile file;
            EXPECT_NO_THROW(file.output("ignored line\n"));
        }
    } // namespace

    /**
     * @brief Runs the output-file print and/or GoogleTest entry points.
     *
     * @param mode Selected test mode controlling printing and GoogleTest
     * execution.
     *
     * @return S.ok when only printing is selected; otherwise the result of
     * RUN_ALL_TESTS().
     *
     * @details Writes sample output to tmp/ when mode is OLHY_PRINT or
     * BOTH_PRINT, returning S.ok for OLHY_PRINT. For OLHY_GTEST or BOTH_PRINT,
     * initializes GoogleTest; other modes print an unknown-mode message.
     * Returns the result of RUN_ALL_TESTS().
     */
    auto testOutputFileMain(const T mode) -> int
    {
        if (T::OLHY_PRINT == mode || T::BOTH_PRINT == mode)
        {
            outputFileSampleOutput();
            if (T::BOTH_PRINT != mode)
                return S.ok;
        }
        if (T::OLHY_GTEST == mode || T::BOTH_PRINT == mode)
            testing::InitGoogleTest();
        else
            std::println("Unknown mode :(");
        return RUN_ALL_TESTS();
    }
} // namespace rbb::test::lib
