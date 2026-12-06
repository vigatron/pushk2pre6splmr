/* ======================================================================================
 * Library       : pushk2pre6splmr
 * Description   : PUSHK Split and merge a binary file into/from parts
 * Revision      : 0.1.0
 * Source        : https://github.com/vigatron/pushk2pre6splmr
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/merger/VHMerger.cpp
 * Content size  : 4564
 * Date / Time   : 06-12-2026 07:24:02
 * MD5           : b1be8339dc50bf48c92a8e82aaf26409
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#include "VHMerger.hpp"

#include "vhfile.hpp"
#include "vhfsys.hpp"

#include <algorithm>
#include <filesystem>
#include <vector>

namespace
{
    /**
     * @brief Determines the part base name for the merge.
     * @details Normally the output file name. If no such part exists, the base
     *          is taken from the single "*.vhpart0" set found in the folder.
     * @param outfile Output file path.
     * @param folder Folder with parts.
     * @param base Receives the resolved base name on success.
     * @return vok (0) on success, non-zero error code otherwise.
     */
    verr ResolveBase(const std::string &outfile,
                     const std::string &folder,
                     std::string &base)
    {
        base = VHFSYS::ExtractFilename(outfile);

        const std::string part0 = folder + "/" + base + ".vhpart0";
        if (VHFSYS::FileExist(part0))
            return vok;

        if (!VHFSYS::DirExist(std::string(folder)))
            return verrmsg(1, "error: merge folder not found: " + folder);

        base.clear();
        const std::string suffix = ".vhpart0";
        for (const auto &entry : std::filesystem::directory_iterator(folder))
        {
            std::string fn = entry.path().filename().string();
            if (fn.size() < suffix.size() ||
                fn.compare(fn.size() - suffix.size(), suffix.size(), suffix) != 0)
                continue;

            std::string cand = fn.substr(0, fn.size() - suffix.size());
            if (base.empty())
                base = cand;
            else if (base != cand)
                return verrmsg(1, "error: multiple part sets found in folder: " + folder);
        }

        if (base.empty())
            return verrmsg(1, "error: no .vhpart0 file found in folder: " + folder);

        return vok;
    }

    /**
     * @brief Appends one part file to the open output file.
     * @param out Opened writable output file.
     * @param partname Part file path.
     * @return vok (0) on success, non-zero error code otherwise.
     */
    verr AppendPart(VHFile &out, const std::string &partname)
    {
        VHFile in(partname);

        std::uint64_t partsize = 0;
        if (!in.filesize(&partsize))
            return verrmsg(1, "error: cannot determine size of: " + partname);

        constexpr std::size_t chunkSize = 1 << 20; // 1 MiB
        std::vector<std::uint8_t> buffer(chunkSize);

        std::uint64_t remaining = partsize;
        while (remaining != 0)
        {
            const std::size_t chunk =
                static_cast<std::size_t>(std::min<std::uint64_t>(remaining, buffer.size()));

            if (!in.read(buffer.data(), chunk))
                return verrmsg(1, "error: failed reading part: " + partname);

            if (!out.write(buffer.data(), chunk))
                return verrmsg(1, "error: failed writing output: " + partname);

            remaining -= chunk;
        }

        return vok;
    }
} // namespace

/**
 * @brief Performs the merge operation.
 * @param outfile Path to the resulting file.
 * @param folder Folder containing the parts.
 * @param count Number of parts to merge.
 * @return vok (0) on success, non-zero error code otherwise.
 */
verr VHMerger::Run(const std::string &outfile,
                 const std::string &folder,
                 int count)
{
    if (count <= 0)
        return verrmsg(1, "error: -mergecount must be >= 1");

    std::string base;
    verr status = ResolveBase(outfile, folder, base);
    if (status != vok)
        return status;

    for (int i = 0; i < count; i++)
    {
        const std::string partname = folder + "/" + base + ".vhpart" + std::to_string(i);
        if (!VHFSYS::FileExist(partname))
            return verrmsg(1, "error: part file not found: " + partname);
    }

    const std::filesystem::path parent = std::filesystem::path(outfile).parent_path();
    if (!parent.empty())
    {
        if (VHFSYS::CreateNestedDir(parent.string()) != VHFSYS::vok)
            return verrmsg(1, "error: cannot create output folder: " + parent.string());
    }

    VHFile out(outfile);
    if (!out.createfile())
        return verrmsg(1, "error: cannot create output file: " + outfile);

    for (int i = 0; i < count; i++)
    {
        const std::string partname = folder + "/" + base + ".vhpart" + std::to_string(i);

        status = AppendPart(out, partname);
        if (status != vok)
            return status;
    }

    if (!out.closefile())
        return verrmsg(1, "error: failed closing output: " + outfile);

    return vok;
}
/* ========================[  END FILE CONTENT  ]========================
 * Library          : pushk2pre6splmr
 * File             : src/mods/merger/VHMerger.cpp
 * Revision         : 0.1.0
 * Content size     : 4564
 * Date / Time      : 06-12-2026 07:24:02
 * MD5              : b1be8339dc50bf48c92a8e82aaf26409
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */