/* ======================================================================================
 * Library       : pushk2pre6splmr
 * Description   : PUSHK Split and merge a binary file into/from parts
 * Revision      : 0.1.0
 * Source        : https://github.com/vigatron/pushk2pre6splmr
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/appargs/VHAppArgs.cpp
 * Content size  : 3304
 * Date / Time   : 06-12-2026 07:24:02
 * MD5           : 5a3a1a8776c2a90a76da55d3b1f64ddc
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#include "VHAppArgs.hpp"

#include <climits>

using namespace VHArgsParser;

/**
 * @brief Constructor. Stores argc/argv and configures application metadata.
 * @param argc Argument count.
 * @param argv Argument vector.
 * @param version Application version string, e.g. "0.1.0".
 */
VHAppArgs::VHAppArgs(int argc, char **argv, const std::string &version)
    : argc_(argc), argv_(argv)
{
    parser_.setAppName("pushk2pre6splmr");
    parser_.setAppDesc("split/merge a binary file into/from parts. V" + version);

    RegisterKeys();
}

/**
 * @brief Registers all supported command line arguments.
 */
void VHAppArgs::RegisterKeys()
{
    // Mutually exclusive modes
    keys_.push_back(VHCLIArgCmd("-split", "split mode"));
    keys_.push_back(VHCLIArgCmd("-merge", "merge mode"));

    // Split parameters
    keys_.push_back(VHCLIArgFile("-splitfile", "", "input file for split (required in split)"));
    keys_.push_back(VHCLIArgStr("-splitfolder", "", "output folder for split (required in split)"));
    keys_.push_back(VHCLIArgStr("-splitarr", "", "dot-separated part sizes in bytes (required in split)"));

    // Merge parameters
    keys_.push_back(VHCLIArgFile("-mergefile", "", "output file for merge (required in merge)"));
    keys_.push_back(VHCLIArgStr("-mergefolder", "", "folder with parts for merge (required in merge)"));
    keys_.push_back(VHCLIArgInt("-mergecount", 0, 1, INT_MAX, "number of parts to merge (required in merge)"));

    // Meta flags
    keys_.push_back(VHCLIArgOpt("-v", false, "print version and exit"));
    keys_.push_back(VHCLIArgOpt("--version", false, "print version and exit"));
    keys_.push_back(VHCLIArgOpt("-h", false, "print help and exit"));
    keys_.push_back(VHCLIArgOpt("--help", false, "print help and exit"));
}

/**
 * @brief Parses the command line.
 * @return vok (0) on success, non-zero error code otherwise.
 */
verr VHAppArgs::Parse()
{
    return parser_.ParseCommandLine(keys_, argc_, argv_);
}

/**
 * @brief Checks whether the version flag was requested.
 * @return true if -v/--version is present.
 */
bool VHAppArgs::IsVersion() const
{
    return parser_.GetOpt("-v") || parser_.GetOpt("--version");
}

/**
 * @brief Checks whether the help flag was requested.
 * @return true if -h/--help is present.
 */
bool VHAppArgs::IsHelp() const
{
    return parser_.GetOpt("-h") || parser_.GetOpt("--help");
}

/**
 * @brief Returns the activated mode command.
 * @return "-split", "-merge" or empty string.
 */
std::string VHAppArgs::Command() const
{
    return parser_.GetCommand();
}

/**
 * @brief Returns a validated file path argument.
 * @param key Argument name.
 * @return File path or empty string.
 */
std::string VHAppArgs::GetFile(const std::string &key) const
{
    return parser_.GetFileName(key);
}

/**
 * @brief Returns a string argument.
 * @param key Argument name.
 * @return String value or empty string.
 */
std::string VHAppArgs::GetStr(const std::string &key) const
{
    return parser_.GetString(key);
}

/**
 * @brief Returns an integer argument.
 * @param key Argument name.
 * @return Integer value or 0.
 */
int VHAppArgs::GetInt(const std::string &key) const
{
    return parser_.GetInt(key);
}

/**
 * @brief Prints the usage/help text.
 */
void VHAppArgs::ShowUsage()
{
    parser_.ShowUsage(keys_);
}
/* ========================[  END FILE CONTENT  ]========================
 * Library          : pushk2pre6splmr
 * File             : src/mods/appargs/VHAppArgs.cpp
 * Revision         : 0.1.0
 * Content size     : 3304
 * Date / Time      : 06-12-2026 07:24:02
 * MD5              : 5a3a1a8776c2a90a76da55d3b1f64ddc
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */