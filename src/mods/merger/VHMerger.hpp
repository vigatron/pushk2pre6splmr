/* ======================================================================================
 * Library       : pushk2pre6splmr
 * Description   : PUSHK Split and merge a binary file into/from parts
 * Revision      : 0.1.0
 * Source        : https://github.com/vigatron/pushk2pre6splmr
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/merger/VHMerger.hpp
 * Content size  : 694
 * Date / Time   : 06-12-2026 07:24:02
 * MD5           : 43fc1b00db74074cf5c18a922683345a
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#pragma once

#include "vhplatform.hpp"

#include <string>

/**
 * @brief Reassembles a binary file from consecutive parts.
 *
 * @details Reads parts named "<output filename>.vhpart0" .. ".vhpart<count-1>"
 *          from the given folder and concatenates them into the output file.
 */
class VHMerger
{
public:
    /**
     * @brief Performs the merge operation.
     * @param outfile Path to the resulting file.
     * @param folder Folder containing the parts.
     * @param count Number of parts to merge.
     * @return vok (0) on success, non-zero error code otherwise.
     */
    verr Run(const std::string &outfile,
             const std::string &folder,
             int count);
};
/* ========================[  END FILE CONTENT  ]========================
 * Library          : pushk2pre6splmr
 * File             : src/mods/merger/VHMerger.hpp
 * Revision         : 0.1.0
 * Content size     : 694
 * Date / Time      : 06-12-2026 07:24:02
 * MD5              : 43fc1b00db74074cf5c18a922683345a
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */