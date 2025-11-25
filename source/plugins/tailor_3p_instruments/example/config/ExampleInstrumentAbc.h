#pragma once
/*! @file
 *
 *  DeveloperXyz::ExampleInstrAbc derived from a LTXC::Tailor::TailorInstrModule:
 *    This is a Tailor::BowTie slotinstrument.
 *
 *    This object is responsible to:
 *      Get the Instrument FPGA loaded.
 *      Register the HwResources (channels) provided.
*/

#include "instrument_generic/fpga/JTagFpga.h"
#include "tailor/config/infrastructure/TailorInstrModule.h"

namespace DeveloperXyz {

    //-------------------------------------------------------------------
    class ExampleInstrAbc : public LTXC::Tailor::TailorInstrModule {

        LTXC::Core::JTagFpga _fpga1; // Communication Fpga that contains SegBusIP module
        LTXC::Core::JTagFpga _fpga2; // Misc support FPGA.

    public:
        ExampleInstrAbc(const LTXC::Core::InstrumentId&, LTXC::Tailor::TailorHwInterface&);
        virtual ~ExampleInstrAbc();
            
        void finalizeConstruction();

        // Our required methods to implement.
        static void identifyUnisonIDrivers();
        void instantiateDrivers();
        const std::string &getInstallDir() const;
        const std::string &getFactoryName() const;

        
        int getResourceSpaceSize() const; // Number of Hw channels we implement.

        //  Defines Resource names that user puts in TestProgram AdapterBoard
        virtual void createSpecialGroups();
        
        // Called to see if Fpga can be loaded without affecting DUT.
        bool dutSafe(LTXC::Core::HWContext&);
        // Called after processFPGA is loaded.
        virtual void configFinalize(LTXC::Core::HWContext&, ConfigMode cmode);

        // Simple communication check all modules are requested to implement.
        bool isAlive(LTXC::Core::HWContext&, std::ostream *str=0) const;

        // NON test related: Check if Power/Temp/Communication errors detected.
        bool checkAndClearStatus(LTXC::Core::TesterBus::ErrorStatus&);

        // Fully initialize / reset module.
        virtual void selfReset(LTXC::Core::HWContext&);

    private: //< Disallowed copies of any type.
        ExampleInstrAbc(const ExampleInstrAbc&) = delete;
        ExampleInstrAbc &operator=(const ExampleInstrAbc&) = delete;
    };

    //-------------------------------------------------------------------
}
