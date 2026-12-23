#pragma once
#include <cstdint>
#include <functional>
#include <optional>
#include <string>
#include <vector>

namespace gf3 {
struct PackResource {
    uint8_t type = 0;
    bool compressed = false;
    uint32_t packOffset = 0;
    std::vector<uint8_t> payload;
};
using PackOpen = std::function<std::optional<std::vector<uint8_t>>(const std::string& path)>;

class PackReader {
public:
    explicit PackReader(PackOpen open);
    bool open(const std::string& basePath, std::string& error);
    bool read(uint32_t index, PackResource& out, std::string& error);
    void close();
    uint32_t entryCount() const { return entryCount_; }
    uint16_t partCount() const { return partCount_; }
    uint32_t firstEntryInPart(uint16_t part) const {
        return part < partStarts_.size() ? partStarts_[part] : entryCount_;
    }
    const std::string& basePath() const { return basePath_; }
private:
    bool loadPart(uint16_t part, std::string& error);
    bool parseOffsetTable(size_t start, uint32_t count, std::string& error);
    PackOpen open_;
    std::string basePath_;
    std::vector<uint8_t> currentBytes_;
    std::vector<uint16_t> partStarts_;
    std::vector<uint32_t> offsets_;
    uint32_t entryCount_ = 0;
    uint16_t partCount_ = 0;
    uint16_t currentPart_ = 0xffff;
};
}
