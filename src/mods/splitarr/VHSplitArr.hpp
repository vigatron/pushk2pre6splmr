/* ======================================================================================
 * Library       : pushk2pre6splmr
 * Description   : PUSHK Split and merge a binary file into/from parts
 * Revision      : 0.1.0
 * Source        : https://github.com/vigatron/pushk2pre6splmr
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/splitarr/VHSplitArr.hpp
 * Content size  : 1675
 * Date / Time   : 06-12-2026 07:24:02
 * MD5           : d206c77e9459444e8581574fcce8cd3f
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
 * @brief Parses a dot-separated list of part sizes in bytes.
 *
 * @details The input is a string like "2048.2048.768". Each token must be a
 *          non-empty sequence of decimal digits. The class keeps the parsed
 *          sizes and their total. It performs strict validation: an empty
 *          string, an empty token, a non-numeric token or an overflow is an
 *          error.
 */
class VHSplitArr
{
public:
    /**
     * @brief Parses the dot-separated sizes string.
     * @param str Dot-separated sizes, e.g. "500.300.224".
     * @return vok (0) on success, non-zero error code otherwise.
     */
    verr Parse(const std::string &str);

    /**
     * @brief Returns the parsed sizes.
     * @return Const reference to the vector of sizes in bytes.
     */
    const std::vector<std::uint64_t> &Sizes() const;

    /**
     * @brief Returns the sum of all parsed sizes.
     * @return Total size in bytes.
     */
    std::uint64_t Total() const;

    /**
     * @brief Checks whether any size was parsed.
     * @return true if at least one size is present.
     */
    bool IsEmpty() const;

private:
    /**
     * @brief Parses a single dot-separated segment into a size value.
     * @param token Non-empty segment string.
     * @param out Receives the parsed value on success.
     * @return vok (0) on success, non-zero error code otherwise.
     */
    verr ParseSegment(const std::string &token, std::uint64_t &out) const;

    std::vector<std::uint64_t> sizes_; ///< Parsed part sizes
    std::uint64_t total_;              ///< Sum of sizes
};
/* ========================[  END FILE CONTENT  ]========================
 * Library          : pushk2pre6splmr
 * File             : src/mods/splitarr/VHSplitArr.hpp
 * Revision         : 0.1.0
 * Content size     : 1675
 * Date / Time      : 06-12-2026 07:24:02
 * MD5              : d206c77e9459444e8581574fcce8cd3f
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */