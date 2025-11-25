#pragma once

#include <string>
#include <map>

#pragma GCC visibility push(default)

namespace stgcore {
namespace AsciiIO {

    struct Instrument
    {
        std::string vendor;       // vendor
        std::string boardname;    // board name
        std::string variation;    // variation
        std::string revision;     // revision
        std::string serialNumber; // serial number
        std::string partNumber;   // part number
        std::string swDriver;     // software driver
        std::string comment;      // Misc comment, comment, description.

        bool operator==(Instrument const& other)
        {
            return (other.vendor == vendor && other.boardname == boardname && other.variation == variation && other.revision == revision && other.serialNumber == serialNumber && other.partNumber == partNumber && other.swDriver == swDriver && other.comment == comment);
        }
    };

    struct TesterConfig
    {
        std::map<int, Instrument> testheadInventory;
        std::map<int, Instrument> rackInventory;
        std::map<int, Instrument> pxiInventory;
        std::string               infrastructureType;
        std::string               infrastructureVariation;
        std::string               digitalBaseline;
    };
    TesterConfig ParseUnisonConfigFile(const std::string& configFilename);
    void WriteUnisonConfigFile(const std::string& configFilename, TesterConfig const& config);
}
}

std::ostream& operator<<(std::ostream& out, stgcore::AsciiIO::Instrument const& data);
std::ostream& operator<<(std::ostream& out, stgcore::AsciiIO::TesterConfig const& data);

#pragma GCC visibility pop
