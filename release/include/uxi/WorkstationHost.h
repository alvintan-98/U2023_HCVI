#pragma once

#include <vector>
#include <string>
#include <iostream>
#include <map>
#include "idl/UxiIf.h"

namespace LTXC {
namespace Uxi {
    /**
        Return from GetLotInfoConfig

        This info is parsed from NewLotUnison.xml either in the test program directory or in
        /ltx/sys/NewLotUnison.xml
        */

    struct LotInfoConfigEntry
    {
        LotInfoConfigEntry() : optional(false), readOnly(false) {}
        LotInfoConfigEntry(LTXC::Uxi::LotInfoType label, std::string const& type, std::vector<std::string> const& values, std::string const& defaultValue, bool optional, bool readOnly)
        : label(label), type(type), values(values), defaultValue(defaultValue), optional(optional), readOnly(readOnly) {}

        LTXC::Uxi::LotInfoType   label;
        std::string              type;
        std::vector<std::string> values;
        std::string              defaultValue;
        bool                     optional;
        bool                     readOnly;

        bool operator== (LotInfoConfigEntry const& other) const
        {
            return (label == other.label &&
                    type == other.type &&
                    values == other.values &&
                    defaultValue == other.defaultValue &&
                    optional == other.optional &&
                    readOnly == other.readOnly);
        }
        std::string getLabelString() const;
        friend std::ostream& operator<< (std::ostream& out, LotInfoConfigEntry const& data)
        {
            out << "{" << data.getLabelString() << ", " << data.type << ", " << data.values.size() << ", " << data.defaultValue << ", " << data.optional << ", " << data.readOnly << "}";
            return out;
        }
    };

    struct LotInfoConfig
    {
        LotInfoConfig() : valid(false) {}
        bool valid;
        std::vector<LotInfoConfigEntry> entries;
        std::vector<std::string> errors;
    };
    
    /**
        Return from GetTpraInfo
        */
    struct TpraInfo
    {
        bool                     Valid;
        std::string              Release;
        std::string              BuildNumber;
        std::vector<std::string> Errors;
        bool                     IsUxiNative;
    };

    /**
        Return from CheckRelease
        */
    struct CheckReleaseResults
    {
        bool                     Valid;
        std::vector<std::string> Errors;
    };

    struct ProgramInstances
    {
        std::string                    DefaultAdapterBoard;
        std::map<std::string, int32_t> AdapterBoardInstance; ///< AdapterBoard name and instances defined
    };

    class WorkstationHost
    {
    public:
        WorkstationHost() { }
        ~WorkstationHost() { }

        static std::vector<std::string>       GetRunningSessions();
        static std::vector<std::string>       GetNativeSessions(); // get running sessions that are running uxiNative releases
        static std::string                    GetSelectedRelease();
        static std::vector<std::string>       GetNativeReleases();
        static std::vector<std::string>       GetReleases();
        static std::string                    GetTpraFile(std::string const& Release, std::string const& BuildNumber);
        static std::string                    ChooseTpra(std::string const& /* ProgramToLoad*/, std::string const& /* ReleaseOrTpraFile*/, bool /* Tpra*/);
        static LTXC::Uxi::TpraInfo            GetTpraInfo(std::string const& /* TpraFile*/);
        static std::vector<std::string>       GetTpraFileList(std::string const& /* ProgramToLoad*/, std::string const& /* Release*/);
        static std::vector<std::string>       GetSimulators();
        static std::string                    GetHardwareName();
        static LTXC::Uxi::CheckReleaseResults CheckRelease(std::string const& /* ReleaseOrTpraFile*/);
        static LTXC::Uxi::LotInfoConfig       GetLotInfoConfig(std::string const& /* ProgramToLoad */);
        static LTXC::Uxi::ProgramInstances    GetProgramInstances(std::string const& /* ProgramFile*/);
        // Use the mksim utility to create a new simulator. Simulator will be deleted automatically when the parent process exits.
        static std::string                    MakeUnitTestSimulator(std::string const& /* unison_config*/, std::string const& /* directory*/, std::string const& /* name*/, std::string const& /* params*/);
        // Get the list of available default simulators, if ReleaseOrTpraFile is blank, use the currently selected OS
        // Returns a vector of pairs in which the first value is the name of the default sim and the second is the path to the unison_config file
        static std::vector<std::pair<std::string,std::string>> GetDefaultSimulatorList(std::string const& /* ReleaseOrTpraFile*/);
        // Create a new simulator in the user's synchro_sim directory, returns the full path to the new simulator
        static std::string                    MakeUserSimulator(std::string const& /* simulator name */, std::string const& /* unison_config */);
    };
}
}
