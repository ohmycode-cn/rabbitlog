/**
 * Date   : 2026 - 12 - 27
 * Author : ohmycode-cn
 * E-Mail : ohcode@163.com
 * License: GPL3.0
 **/
#include <filesystem>
#include <fstream>
#include <memory>
#include "rbb_logtype.hpp"
#include "rbb_output_file.hpp"

namespace rbb::output
{

    /**
     * @brief Closes the output file when the object is destroyed.
     *
     * @return None.
     *
     * @details Calls cfile() so any open stream is released before the
     * object's members are destroyed.
     */
    OutputFile::~OutputFile()
    {
        cfile();
    }

    /**
     * @brief Runs one validation or setup step while preserving prior failure.
     *
     * @param func Member function to invoke.
     * @param flag Shared success flag from earlier steps.
     *
     * @return Result of func(), or false when func is null or flag is already
     * false.
     *
     * @details Returns false without calling func when func is null or the
     * chain has already failed; otherwise invokes func and stores its result
     * in flag.
     */
    auto OutputFile::guard(bool (OutputFile::*func)(), bool &flag) -> bool
    {
        if (nullptr == func)
        {
            return false;
        }

        if (!flag)
        {
            return false;
        }

        flag = (this->*func)();
        return flag;
    }

    /**
     * @brief Validates the configured file name and directory.
     *
     * @return True when the file name and path are non-empty and the path is
     * an existing directory; otherwise false.
     *
     * @details Checks the stored OutputFileParams fields without touching the
     * filesystem entry for the target file itself.
     */
    auto OutputFile::check() -> bool
    {
        if (ofp.fname.empty())
        {
            return false;
        }

        if (ofp.fpath.empty())
        {
            return false;
        }

        if (!std::filesystem::is_directory(ofp.fpath))
        {
            return false;
        }

        return true;
    }

    /**
     * @brief Opens the configured output file for writing.
     *
     * @return True when the stream opened successfully; otherwise false.
     *
     * @details Builds the full path from the stored path and file name,
     * creates a new std::ofstream, and stores it in ofs.
     */
    auto OutputFile::openf() -> bool
    {
        auto full_path{std::filesystem::path(ofp.fpath) / ofp.fname};
        ofs = std::make_unique<std::ofstream>(full_path);
        if (!ofs->is_open())
        {
            return false;
        }
        return true;
    }

    /**
     * @brief Closes the output file stream if it exists.
     *
     * @return None.
     *
     * @details Calls close() on ofs when a stream has been created.
     */
    auto OutputFile::cfile() -> void
    {
        if (nullptr != ofs)
            ofs->close();
    }

    /**
     * @brief Writes one log line to the open output file.
     *
     * @param line Formatted log line to write.
     *
     * @return True when the stream exists, is open, and accepts the write;
     * otherwise false.
     *
     * @details Appends line to the ofstream and returns its stream state.
     */
    auto OutputFile::write(const str &line) -> bool
    {
        if (nullptr == ofs || !ofs->is_open())
            return false;
        *ofs << line;
        return ofs->good();
    }

    /**
     * @brief Outputs one log line through the Output interface.
     *
     * @param line Formatted log line to write.
     *
     * @return None.
     *
     * @details Delegates to write() and flushes the stream after a successful
     * write so the line reaches the file promptly.
     */
    auto OutputFile::output(const str &line) -> void
    {
        if (write(line))
            ofs->flush();
    }

    /**
     * @brief Validates parameters and opens the output file.
     *
     * @param params File name and directory configuration.
     *
     * @return True when validation and opening both succeed; otherwise false.
     *
     * @details Copies params into ofp, then chains check() and openf() through
     * guard() so later steps are skipped after an earlier failure.
     */
    auto OutputFile::init(const struct OutputFileParams &params) -> bool
    {
        ofp = params;
        bool flag{true};
        flag = guard(&OutputFile::check, flag);
        flag = guard(&OutputFile::openf, flag);
        return flag;
    }

} // namespace rbb::output
