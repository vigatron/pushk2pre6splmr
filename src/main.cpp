/* ======================================================================================
 * Library       : pushk2pre6splmr
 * Description   : PUSHK Split and merge a binary file into/from parts
 * Revision      : 0.1.0
 * Source        : https://github.com/vigatron/pushk2pre6splmr
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/main.cpp
 * Content size  : 3002
 * Date / Time   : 06-12-2026 07:24:02
 * MD5           : 6fbde4bbcc60f43e34d38e7a5d976f9c
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#include "VHAppArgs.hpp"
#include "VHMerger.hpp"
#include "VHSplitArr.hpp"
#include "VHSplitter.hpp"

#include "version_pushk2pre6splmr.h"

#include <iostream>
#include <string>

namespace
{
    /**
     * @brief Handles the -split mode.
     * @param args Parsed command line arguments.
     * @return Process exit code (0 on success, non-zero on error).
     */
    int HandleSplit(VHAppArgs &args)
    {
        const std::string splitfile = args.GetFile("-splitfile");
        const std::string splitfolder = args.GetStr("-splitfolder");
        const std::string splitarr = args.GetStr("-splitarr");

        if (splitfile.empty())
            return verrmsg(1, "error: -splitfile is required in split mode");
        if (splitfolder.empty())
            return verrmsg(1, "error: -splitfolder is required in split mode");
        if (splitarr.empty())
            return verrmsg(1, "error: -splitarr is required in split mode");

        VHSplitArr plan;
        verr status = plan.Parse(splitarr);
        if (status != vok)
            return status;

        VHSplitter splitter;
        return splitter.Run(splitfile, splitfolder, plan.Sizes());
    }

    /**
     * @brief Handles the -merge mode.
     * @param args Parsed command line arguments.
     * @return Process exit code (0 on success, non-zero on error).
     */
    int HandleMerge(VHAppArgs &args)
    {
        const std::string mergefile = args.GetFile("-mergefile");
        const std::string mergefolder = args.GetStr("-mergefolder");
        const int mergecount = args.GetInt("-mergecount");

        if (mergefile.empty())
            return verrmsg(1, "error: -mergefile is required in merge mode");
        if (mergefolder.empty())
            return verrmsg(1, "error: -mergefolder is required in merge mode");
        if (mergecount < 1)
            return verrmsg(1, "error: -mergecount is required in merge mode");

        VHMerger merger;
        return merger.Run(mergefile, mergefolder, mergecount);
    }
} // namespace

/**
 * @brief Program entry point.
 * @param argc Argument count.
 * @param argv Argument vector.
 * @return Process exit code (0 on success, non-zero on error).
 */
int main(int argc, char **argv)
{
    VHAppArgs args(argc, argv, PUSHK_VERSION);

    verr status = args.Parse();
    if (status != vok)
    {
        std::cerr << "error: failed to parse command line. Use -h for help." << std::endl;
        return 1;
    }

    // No arguments: the parser already printed usage.
    if (argc < 2)
        return 0;

    if (args.IsVersion())
    {
        std::cout << "pushk2pre6splmr V" << PUSHK_VERSION << std::endl;
        return 0;
    }

    if (args.IsHelp())
    {
        args.ShowUsage();
        return 0;
    }

    const std::string cmd = args.Command();

    if (cmd == "-split")
        return HandleSplit(args);

    if (cmd == "-merge")
        return HandleMerge(args);

    args.ShowUsage();
    return verrmsg(1, "error: mode not specified, use -split or -merge");
}
/* ========================[  END FILE CONTENT  ]========================
 * Library          : pushk2pre6splmr
 * File             : src/main.cpp
 * Revision         : 0.1.0
 * Content size     : 3002
 * Date / Time      : 06-12-2026 07:24:02
 * MD5              : 6fbde4bbcc60f43e34d38e7a5d976f9c
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */