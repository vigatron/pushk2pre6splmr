/* ======================================================================================
 * Library       : pushk2pre6splmr
 * Description   : PUSHK Split and merge a binary file into/from parts
 * Revision      : 0.1.0
 * Source        : https://github.com/vigatron/pushk2pre6splmr
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/splitter/VHSplitter.cpp
 * Content size  : 3071
 * Date / Time   : 06-12-2026 07:24:02
 * MD5           : b75496125c161e3e483f6e74067c49ad
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#include "VHSplitter.hpp"

#include "vhfile.hpp"
#include "vhfsys.hpp"

#include <algorithm>
#include <vector>

namespace
{
    /**
     * @brief Writes one part of the given size from src into partname.
     * @param src Opened read-only source file.
     * @param partname Destination part path.
     * @param size Number of bytes to write.
     * @return vok (0) on success, non-zero error code otherwise.
     */
    verr WritePart(VHFile &src, const std::string &partname, std::uint64_t size)
    {
        VHFile out(partname);
        if (!out.createfile())
            return verrmsg(1, "error: cannot create part file: " + partname);

        constexpr std::size_t chunkSize = 1 << 20; // 1 MiB
        std::vector<std::uint8_t> buffer(chunkSize);

        std::uint64_t remaining = size;
        while (remaining != 0)
        {
            const std::size_t chunk =
                static_cast<std::size_t>(std::min<std::uint64_t>(remaining, buffer.size()));

            if (!src.read(buffer.data(), chunk))
                return verrmsg(1, "error: failed reading input for part: " + partname);

            if (!out.write(buffer.data(), chunk))
                return verrmsg(1, "error: failed writing part: " + partname);

            remaining -= chunk;
        }

        if (!out.closefile())
            return verrmsg(1, "error: failed closing part: " + partname);

        return vok;
    }
} // namespace

/**
 * @brief Performs the split operation.
 * @param srcfile Path to the input file.
 * @param folder Target folder for the parts (created if missing).
 * @param sizes Part sizes in bytes, in order.
 * @return vok (0) on success, non-zero error code otherwise.
 */
verr VHSplitter::Run(const std::string &srcfile,
                   const std::string &folder,
                   const std::vector<std::uint64_t> &sizes)
{
    if (!VHFSYS::FileExist(srcfile))
        return verrmsg(1, "error: input file not found: " + srcfile);

    if (sizes.empty())
        return verrmsg(1, "error: no part sizes provided");

    VHFile src(srcfile);

    std::uint64_t srcsize = 0;
    if (!src.filesize(&srcsize))
        return verrmsg(1, "error: cannot determine size of: " + srcfile);

    std::uint64_t total = 0;
    for (std::uint64_t s : sizes)
    {
        if (s == 0)
            return verrmsg(1, "error: part size must be > 0");
        total += s;
    }

    if (total != srcsize)
        return verrmsg(1, "error: sum of part sizes (" + std::to_string(total) +
                              ") does not match file size (" + std::to_string(srcsize) + ")");

    if (VHFSYS::CreateNestedDir(folder) != VHFSYS::vok)
        return verrmsg(1, "error: cannot create output folder: " + folder);

    const std::string base = VHFSYS::ExtractFilename(srcfile);

    for (std::size_t i = 0; i < sizes.size(); i++)
    {
        const std::string partname = folder + "/" + base + ".vhpart" + std::to_string(i);

        verr status = WritePart(src, partname, sizes[i]);
        if (status != vok)
            return status;
    }

    return vok;
}
/* ========================[  END FILE CONTENT  ]========================
 * Library          : pushk2pre6splmr
 * File             : src/mods/splitter/VHSplitter.cpp
 * Revision         : 0.1.0
 * Content size     : 3071
 * Date / Time      : 06-12-2026 07:24:02
 * MD5              : b75496125c161e3e483f6e74067c49ad
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */