#pragma once
/*************************************************************************\
* (c) Copyright 2019-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// reddragon_hardware.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2016-08-10 jfulco 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "support_lib/rf_config/RFConfigManager.h"
#include "reddragon_brick.h"
#include "reddragon_config.h"
#include "support_lib/rf/rf_generator.h" 

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACE REDDRAGON
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace REDDRAGON
{
	class RFGenWrapper : public LTXC::RFSystem::Generator {
		RFS::SGS *_rfsGen; // Use existing RFS gen until new mechanism is in place.
        BasicLimits _limits;
		virtual ~RFGenWrapper();
	public:
        RFGenWrapper(const LTXC::Core::InstrumentInfo &iInfo, int genId, RFS::SGS*);

		RFS::SGS             *rfsGen() const;
        const BasicLimits &getLimits() const { return _limits; }

		void sendCommand(LTXC::Core::HWContext&, int cmd, double d1=-1e-20, double d2=-1e-20);
		void sendCommand(LTXC::Core::HWContext&, const std::string&);
		std::string readResponse(LTXC::Core::HWContext&);
        bool readData(LTXC::Core::HWContext&, int, std::vector<double>&);

		void initialize(LTXC::Core::HWContext&);
		void shutdown(LTXC::Core::HWContext&);
		void reset(LTXC::Core::HWContext&, bool full);

		void dump(LTXC::Core::HWContext&, std::ostream&, const std::string &offs="");

		RFGenWrapper(const RFGenWrapper&) = delete; // No copies
		RFGenWrapper &operator=(const RFGenWrapper&) = delete; // No copies
	};

    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // CLASS REDDRAGON_HARDWARE
    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    class REDDRAGON_HARDWARE : public LTXC::RFSystem::AreaHardware { // RFS::HARDWARE
    public:
        struct LO_DATA {
            double if_frequency;
            double offset;
            double frequency;
            double level;
        };

        // constructor
        REDDRAGON_HARDWARE(bool PhxTester);

        void FindDIGResources();

        // add hardware to list
        void AddHardware(LTXC::RFSystem::RfResourceType, const LTXC::Core::InstrumentInfo&, const LTXC::RFSystem::RfConnection*);

        // initialize hardware
        void Initialize(bool full = true);

        // probe test module and returns brick # (RF_BRICK_3..RF_BRICK_4)
        UTL::RF_BRICK ProbeTestModule();

        // setups LO generator based on offset
        LO_DATA SetupLOGenerator(double offset, double frequency, bool update_lo_level, bool fast_sync = true);

        int GetAWGSlot(UTL::RF_GENERATOR);
        int GetDIGSlot(int digId);

        // returns the awg resource based on generator # and modulation mode
        int GetAWGResource(UTL::RF_GENERATOR, UTL::RF_MODULATION_MODE);

        // returns the swghsb index (1-4) from dig resourceId or 0 if not valid
        unsigned short GetAWGIndexR(int utlRsrcNum);

        // returns digitizer resource # based on channel # 1 - 4 odd brick, 5 - 8 even brick
        int GetDIGResource(int index);

        // returns the digitizer index (1-2) from resource or 0 if resource not valid
        unsigned short GetDIGIndexR(int utlRsrcNum);

        // returns the digitizer resource # based on port combination
        int GetDIGResourceForPort(int ports[], int port, int option, bool* sys_path);

        // dump
        void Dump();

        // returns generator # (RF_GENERATOR_1..RF_GENERATOR_5) based on brick # (RF_BRICK_1..RF_BRICK_2), mux # (RF_MODULE_1..RF_MODULE_3) and mux input (RF_MUX_MODE)
        UTL::RF_GENERATOR GetGeneratorMux(UTL::RF_BRICK, UTL::RF_MODULE, UTL::RF_MUX_MODE mode = UTL::RF_MUX_INPUT_A);

        // returns pointer to LO generator object
        RFGenWrapper *GetLOGenerator() const;

        REDDRAGON_MODULE *GetModule(UTL::RF_BRICK, UTL::RF_MODULE);

        // returns a pointer to the mux module object by brick # (RF_BRICK_1..RF_BRICK_2) and module # (RF_MODULE_1..RF_MODULE_3)
        REDDRAGON_MUX_MODULE *GetMuxModule(UTL::RF_BRICK, UTL::RF_MODULE);

        // returns a pointer to the mux module object by brick # (RF_BRICK_1..RF_BRICK_2)
        REDDRAGON_MUX_MODULE *GetLOMuxModule(UTL::RF_BRICK);

        // returns a pointer to the port module object by brick # (RF_BRICK_1..RF_BRICK_2) and module # (RF_MODULE_1..RF_MODULE_4)
        REDDRAGON_PORT_MODULE *GetPortModule(UTL::RF_BRICK, UTL::RF_MODULE);

        // returns a pointer to the port module object by port # (RF_PORT_1..RF_PORT_32)
        REDDRAGON_PORT_MODULE *GetPortModule(UTL::RF_PORT);

        double GetMaxGenFrequency ()     const { return _maxGenFrequency; }
        double GetMaxMeasureFrequency () const { return _maxMeasureFrequency; }

        // Apis need for legacy RFS interface.
        RFGenWrapper *GetGenerator(UTL::RF_GENERATOR) const;
        REDDRAGON_RFBRICK *GetBrick(UTL::RF_BRICK) const;
        int GetNumBricks()     const;
        int GetNumGenerators() const;
        int GetNumAWGs() const;
        int GetNumDIGs() const;
        bool IsDigWDSP() const;
        bool IsDMDx() const;

        // Apis needed to fill in to replace RFCommonBrick noop defaults
        int  getNumAWGs()              const;
        int  getNumDIGs()              const;
        int  getAWGSlot    (int genId) const;
        int  getDIGResource(int digId) const;
        bool getDIGUserCoax(int digId) const;
        int  getDIGSlot    (int digId) const;
        // void dump(LTXC::Core::HWContext&, std::ostream&, const std::string &offs=""); // Use baseclass method.
        
    private:
        int _num_bricks;
        int _num_awgs;
        bool _isWdsp;
        bool _isDMDx;
        std::vector<int>  _awgSlots;
        std::vector<int>  _digSlots;
        int  _digResource[REDDRAGON_DIG_CHANNELS];
        bool _digCoax    [REDDRAGON_DIG_CHANNELS];
        
        //max frequency supported by the source generators (can be capped to 6GHz if using old RF32 generators)
        double _maxGenFrequency;
        double _maxMeasureFrequency;
    };
}
