/* ======================================================================================
 * Library       : pushk2pre6splmr
 * Description   : PUSHK Split and merge a binary file into/from parts
 * Revision      : 0.1.0
 * Source        : https://github.com/vigatron/pushk2pre6splmr
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/splitarr/VHSplitArr.cpp
 * Content size  : 2591
 * Date / Time   : 06-12-2026 07:24:02
 * MD5           : ed6421974a30dd2b1a436c6cadee1766
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#include "VHSplitArr.hpp"

#include <limits>

/**
 * @brief Parses the dot-separated sizes string.
 * @param str Dot-separated sizes, e.g. "500.300.224".
 * @return vok (0) on success, non-zero error code otherwise.
 */
verr VHSplitArr::Parse(const std::string &str)
{
    sizes_.clear();
    total_ = 0;

    if (str.empty())
        return verrmsg(1, "error: -splitarr is empty");

    std::size_t start = 0;
    while (true)
    {
        std::size_t dot = str.find('.', start);
        std::string token = (dot == std::string::npos)
                                ? str.substr(start)
                                : str.substr(start, dot - start);

        std::uint64_t value = 0;
        verr status = ParseSegment(token, value);
        if (status != vok)
            return status;

        if (total_ > std::numeric_limits<std::uint64_t>::max() - value)
            return verrmsg(1, "error: -splitarr total overflow");

        sizes_.push_back(value);
        total_ += value;

        if (dot == std::string::npos)
            break;
        start = dot + 1;
    }

    return vok;
}

/**
 * @brief Parses a single dot-separated segment into a size value.
 * @param token Non-empty segment string.
 * @param out Receives the parsed value on success.
 * @return vok (0) on success, non-zero error code otherwise.
 */
verr VHSplitArr::ParseSegment(const std::string &token, std::uint64_t &out) const
{
    if (token.empty())
        return verrmsg(1, "error: -splitarr has an empty segment");

    std::uint64_t value = 0;
    for (char c : token)
    {
        if (c < '0' || c > '9')
            return verrmsg(1, "error: -splitarr segment is not a number: " + token);

        std::uint64_t digit = static_cast<std::uint64_t>(c - '0');
        if (value > (std::numeric_limits<std::uint64_t>::max() - digit) / 10)
            return verrmsg(1, "error: -splitarr segment overflow: " + token);

        value = value * 10 + digit;
    }

    if (value == 0)
        return verrmsg(1, "error: -splitarr segment must be > 0: " + token);

    out = value;
    return vok;
}

/**
 * @brief Returns the parsed sizes.
 * @return Const reference to the vector of sizes in bytes.
 */
const std::vector<std::uint64_t> &VHSplitArr::Sizes() const
{
    return sizes_;
}

/**
 * @brief Returns the sum of all parsed sizes.
 * @return Total size in bytes.
 */
std::uint64_t VHSplitArr::Total() const
{
    return total_;
}

/**
 * @brief Checks whether any size was parsed.
 * @return true if at least one size is present.
 */
bool VHSplitArr::IsEmpty() const
{
    return sizes_.empty();
}
/* ========================[  END FILE CONTENT  ]========================
 * Library          : pushk2pre6splmr
 * File             : src/mods/splitarr/VHSplitArr.cpp
 * Revision         : 0.1.0
 * Content size     : 2591
 * Date / Time      : 06-12-2026 07:24:02
 * MD5              : ed6421974a30dd2b1a436c6cadee1766
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */