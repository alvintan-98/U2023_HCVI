#pragma once
#include <string>
#include <array>

#pragma GCC visibility push(default)
namespace stgcore { namespace TestProgram {

    union CRC32ToBytes {
        std::array<char, sizeof(int32_t)> bytes;
        int32_t value;
    };

    class WatermarkFile 
    {
    private:
        CRC32ToBytes crc;
        bool exists;
        // On ID generation, shouldExist is set by checking if the directory contains
        // the file...so only SetDirectory if the file is to be exported.
        bool shouldExist;
        bool crcCalculated;
        std::string directory;
        void CalculateCRC();

    public:
        // Constructing a watermark file will initialize elements such that you cannot get a
        // full path to the file even if it exists. (shouldExist will be false). THis is because
        // until we verify that the (encrypted) watermark id matches, we don't know if the file 
        // should actually be there.
        WatermarkFile();
        WatermarkFile(const std::string& unaDirectory);
        ~WatermarkFile() {}
        // SetDirectory re-initializes everything. shouldExist will equal false.
        void SetDirectory(const std::string& unaDirectory);
        inline static std::string GetFilename() { return "Watermark.txt"; }
        // GetFullpath will only return a good path after the directory has been set and the Id has been matched.
        inline std::string GetFullpath() { return (shouldExist && !directory.empty()) ? directory + "/" + GetFilename() : ""; }

        std::string GetWatermarkIdText(bool exportFile);
        bool WatermarkIdMatches(const std::string& watermarkId);
    };
}
}