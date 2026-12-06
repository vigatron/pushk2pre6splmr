/* ======================================================================================
 * Library       : pushk2pre6splmr
 * Description   : PUSHK Split and merge a binary file into/from parts
 * Revision      : 0.1.0
 * Source        : https://github.com/vigatron/pushk2pre6splmr
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/appargs/VHAppArgs.hpp
 * Content size  : 2310
 * Date / Time   : 06-12-2026 07:24:02
 * MD5           : f703e3b2eb036de70ba8c7e7b1591e03
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#pragma once

#include "vhplatform.hpp"
#include "argsparser.hpp"

#include <string>
#include <vector>

/**
 * @brief Compact wrapper around the vhlibargs command line parser.
 *
 * @details Registers every supported option of pushk2pre6splmr and exposes
 *          typed getters plus the selected mode command ("-split"/"-merge").
 */
class VHAppArgs
{
public:
    /**
     * @brief Constructor. Stores argc/argv and configures application metadata.
     * @param argc Argument count.
     * @param argv Argument vector.
     * @param version Application version string, e.g. "0.1.0".
     */
    VHAppArgs(int argc, char **argv, const std::string &version);

    /**
     * @brief Parses the command line.
     * @return vok (0) on success, non-zero error code otherwise.
     */
    verr Parse();

    /**
     * @brief Checks whether the version flag was requested.
     * @return true if -v/--version is present.
     */
    bool IsVersion() const;

    /**
     * @brief Checks whether the help flag was requested.
     * @return true if -h/--help is present.
     */
    bool IsHelp() const;

    /**
     * @brief Returns the activated mode command.
     * @return "-split", "-merge" or empty string.
     */
    std::string Command() const;

    /**
     * @brief Returns a validated file path argument.
     * @param key Argument name.
     * @return File path or empty string.
     */
    std::string GetFile(const std::string &key) const;

    /**
     * @brief Returns a string argument.
     * @param key Argument name.
     * @return String value or empty string.
     */
    std::string GetStr(const std::string &key) const;

    /**
     * @brief Returns an integer argument.
     * @param key Argument name.
     * @return Integer value or 0.
     */
    int GetInt(const std::string &key) const;

    /**
     * @brief Prints the usage/help text.
     */
    void ShowUsage();

private:
    /**
     * @brief Registers all supported command line arguments.
     */
    void RegisterKeys();

    VHArgsParser::VHCmdLineParser parser_;      ///< Underlying parser
    std::vector<VHArgsParser::VHArgTypeBase> keys_; ///< Registered argument descriptors
    int argc_;                                  ///< Argument count
    char **argv_;                               ///< Argument vector
};
/* ========================[  END FILE CONTENT  ]========================
 * Library          : pushk2pre6splmr
 * File             : src/mods/appargs/VHAppArgs.hpp
 * Revision         : 0.1.0
 * Content size     : 2310
 * Date / Time      : 06-12-2026 07:24:02
 * MD5              : f703e3b2eb036de70ba8c7e7b1591e03
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */