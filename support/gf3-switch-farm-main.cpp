#include <switch.h>

#include "gf3_pack_reader.hpp"
#include "gf3_bsprite.hpp"

#include <cstdio>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#ifndef GF3_ASSET_ROOT
#define GF3_ASSET_ROOT "romfs:/assets/800x480"
#endif

namespace {
struct ScanStats {
    uint32_t resources = 0;
    uint32_t spriteResources = 0;
    uint32_t metadataParsed = 0;
    uint32_t imageSectionsDecoded = 0;
    uint32_t atlases = 0;
    uint32_t localePacks = 0;
    uint32_t numberedPacks = 0;
};

std::optional<std::vector<uint8_t>> openAsset(const std::string& path) {
    FILE* file = std::fopen(path.c_str(), "rb");
    if (!file) return std::nullopt;
    if (std::fseek(file, 0, SEEK_END) != 0) {
        std::fclose(file);
        return std::nullopt;
    }
    const long length = std::ftell(file);
    if (length < 0 || std::fseek(file, 0, SEEK_SET) != 0) {
        std::fclose(file);
        return std::nullopt;
    }
    std::vector<uint8_t> bytes(static_cast<size_t>(length));
    const size_t read = bytes.empty() ? 0 : std::fread(bytes.data(), 1, bytes.size(), file);
    const bool ok = read == bytes.size() && std::ferror(file) == 0;
    std::fclose(file);
    if (!ok) return std::nullopt;
    return bytes;
}

bool scanPack(gf3::PackReader& reader, const std::string& path, bool decodeSprites,
              ScanStats& stats, std::string& error) {
    if (!reader.open(path, error)) return false;
    for (uint32_t index = 0; index < reader.entryCount(); ++index) {
        gf3::PackResource resource;
        if (!reader.read(index, resource, error)) return false;
        ++stats.resources;
        if (!decodeSprites || resource.type != 2 || resource.payload.size() < 2 ||
            resource.payload[0] != 0xdf || resource.payload[1] != 0x05) {
            continue;
        }

        ++stats.spriteResources;
        std::vector<uint8_t> wrapped;
        wrapped.reserve(resource.payload.size() + 1);
        wrapped.push_back(resource.type);
        wrapped.insert(wrapped.end(), resource.payload.begin(), resource.payload.end());

        gf3::SpriteMeta metadata;
        if (!gf3::parse_metadata(wrapped, metadata, error)) {
            error = path + " entry " + std::to_string(index) + " metadata: " + error;
            return false;
        }
        ++stats.metadataParsed;

        std::vector<gf3::Atlas> atlases;
        if (!gf3::decode_atlases(wrapped, metadata, atlases, error)) {
            error = path + " entry " + std::to_string(index) + " image: " + error;
            return false;
        }
        ++stats.imageSectionsDecoded;
        stats.atlases += static_cast<uint32_t>(atlases.size());
    }
    return true;
}

bool runAssetValidation(ScanStats& stats, std::string& error) {
    gf3::PackReader reader(openAsset);
    const std::string root = GF3_ASSET_ROOT;
    for (int pack = 1; pack <= 15; ++pack) {
        const std::string path = root + "/" + std::to_string(pack);
        if (!scanPack(reader, path, true, stats, error)) return false;
        ++stats.numberedPacks;
    }

    static constexpr const char* locales[] = {
        "BR", "DE", "EN", "ES", "FR", "IT", "JP", "KR",
        "LATAM", "PL", "RU", "TH", "TR", "VI"
    };
    for (const char* locale : locales) {
        if (!scanPack(reader, root + "/" + locale, false, stats, error)) return false;
        ++stats.localePacks;
    }
    return true;
}

void printStats(const ScanStats& stats) {
    std::printf("Numbered packs: %u/15\n", stats.numberedPacks);
    std::printf("Locale packs:   %u/14\n", stats.localePacks);
    std::printf("Resources:      %u (reference: 752)\n", stats.resources);
    std::printf("BSprite records: %u (reference: 352)\n", stats.spriteResources);
    std::printf("Decoded records: %u\n", stats.imageSectionsDecoded);
    std::printf("Decoded atlases: %u (reference: 393)\n", stats.atlases);
}
} // namespace

int main(int argc, char** argv) {
    (void)argc;
    (void)argv;
    consoleInit(nullptr);
    std::printf("Green Farm 3 - Native Port Diagnostics\n");
    std::printf("Switch / libnx startup check\n\n");

    const Result mountResult = romfsInit();
    if (R_FAILED(mountResult)) {
        std::printf("FAIL: romfsInit: 0x%08X\n", static_cast<unsigned>(mountResult));
    } else {
        ScanStats stats;
        std::string error;
        std::printf("Reading embedded original resource packs...\n");
        const bool ok = runAssetValidation(stats, error);
        printStats(stats);
        if (ok && stats.resources == 752 && stats.spriteResources == 352 &&
            stats.metadataParsed == 352 && stats.imageSectionsDecoded == 352 &&
            stats.atlases == 393) {
            std::printf("\nPASS: resource and atlas validation\n");
        } else {
            std::printf("\nFAIL: %s\n", ok ? "count differs from reference" : error.c_str());
        }
        romfsExit();
    }

    std::printf("\nThis is a port diagnostic build, not the playable game yet.\n");
    std::printf("Press + to return to Homebrew Menu.\n");
    PadState pad{};
    padConfigureInput(1, HidNpadStyleSet_NpadStandard);
    padInitializeDefault(&pad);
    while (appletMainLoop()) {
        padUpdate(&pad);
        if (padGetButtonsDown(&pad) & HidNpadButton_Plus) break;
        consoleUpdate(nullptr);
    }
    consoleExit(nullptr);
    return 0;
}
