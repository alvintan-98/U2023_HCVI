#pragma once

#include <string>

namespace LTXC {
    namespace HPRF_HWSUPPORT {
        class HPRF_HWSupport {
        public:
            static const int MAX_RACKS = 2;                   // Rack #1..2
            static const int MAX_ENCLOSURES_PER_RACK = 4;     // Enclosure #1..4
            static const int MAX_SOURCES_PER_ENCLOSURE = 4;   // HPRF #1..4

            // Intput: rackNum = 1..2, enclosureNum = 1..4
            // Return: true if enclosure for given rackNum, enclosureNum isAlive, false otherwise
            static bool IsEnclosureAlive(int rackNum /* 1-2 */, int enclosureNum /* 1-4 */);

            // Debug APIs for driver, dcv for adding trace merker in register sim trace
            static void TraceMarker(std::string const &traceMarker);
        }; // class HPRF_HWSupport
    } // namespace HPRF_HWSUPPORT
} // namespace LTXC
