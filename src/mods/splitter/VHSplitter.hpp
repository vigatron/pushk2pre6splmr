/* ======================================================================================
 * Library       : pushk2pre6splmr
 * Description   : PUSHK Split and merge a binary file into/from parts
 * Revision      : 0.1.0
 * Source        : https://github.com/vigatron/pushk2pre6splmr
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/splitter/VHSplitter.hpp
 * Content size  : 856
 * Date / Time   : 06-12-2026 07:24:02
 * MD5           : 0e25378791b6c3acf10affed2d373705
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#pragma once

#include "vhplatform.hpp"

#include <cstdint>
#include <string>
#include <vector>

/**
 * @brief Splits a binary file into consecutive parts of given sizes.
 *
 * @details Reads the source with 64-bit VHFile I/O and writes parts named
 *          "<source filename>.vhpart0" .. ".vhpart<n-1>" into the target
 *          folder. The sum of sizes must equal the source file size.
 */
class VHSplitter
{
public:
    /**
     * @brief Performs the split operation.
     * @param srcfile Path to the input file.
     * @param folder Target folder for the parts (created if missing).
     * @param sizes Part sizes in bytes, in order.
     * @return vok (0) on success, non-zero error code otherwise.
     */
    verr Run(const std::string &srcfile,
             const std::string &folder,
             const std::vector<std::uint64_t> &sizes);
};
/* ========================[  END FILE CONTENT  ]========================
 * Library          : pushk2pre6splmr
 * File             : src/mods/splitter/VHSplitter.hpp
 * Revision         : 0.1.0
 * Content size     : 856
 * Date / Time      : 06-12-2026 07:24:02
 * MD5              : 0e25378791b6c3acf10affed2d373705
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */