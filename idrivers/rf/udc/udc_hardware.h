#pragma once
/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "udc_brick.h"
#include "support_lib/rf_config/RFConfigManager.h"

namespace mmWave_UpDownConverter
{

	class UDC_HARDWARE : public LTXC::RFSystem::AreaHardware {
		UDC_HARDWARE();
		~UDC_HARDWARE();

	public:
		static UDC_HARDWARE &get(); // Auto constructs on first access.

		virtual UDC_BRICK* getBrick(int) const; // Polymorphic with RFSystem::AreaHardware
		
		virtual void initialize(LTXC::Core::HWContext&); // For program startup.
		virtual void shutdown(LTXC::Core::HWContext&); // For program shutdown.

		UDC_HARDWARE(const UDC_HARDWARE&) = delete; // No copies
		UDC_HARDWARE &operator=(const UDC_HARDWARE&) = delete; // No copies
	};
}

#ifdef skipit
    // constructor
    REDDRAGON_HARDWARE(bool PhxTester);

    void FindDIGResources();

    // add hardware to list

    // initialize hardware
    void Initialize(bool full = true);

    // probe test module and returns brick # (RF_BRICK_3..RF_BRICK_4)
    RF_BRICK ProbeTestModule();

    // build dig indexes and options tables
    void BuildDIGTables(bool check_licenses = true);

    // setups LO generator based on offset
    RFS::LO_DATA SetupLOGenerator(double offset, double frequency, bool fast_sync = true);

    int GetAWGSlot(const RF_GENERATOR generator)
    {
        return (1<=generator and generator <=8) ? _awg_slot[generator-RF_GENERATOR_1]: -1;
    }

    // returns the awg resource based on generator # and modulation mode
    int GetAWGResource(RF_GENERATOR generator, RF_MODULATION_MODE modulation);

    // returns the swghsb index (1-4) from dig resourceId or 0 if not valid
    unsigned short GetAWGIndexR(int utlRsrcNum);

    // returns the digitizer index (1-2) from instance or 0 if instance not valid
    unsigned short GetDIGIndex(int instance);

    // returns actual digitizer index # (1-16, 0 if out of options and -1 if not available) based on brick # (RF_BRICK_1..RF_BRICK_2), port module # (RF_MODULE_1..RF_MODULE_4) and option # (1-8)
    // digitizer index refers to the relative channel number
    unsigned short GetDIGIndex(RF_BRICK brick, RF_MODULE module, unsigned short option)  { return DIGIndex[brick-RF_BRICK_1][module-RF_MODULE_1][option-1]; }

    // returns dig option from rf port and dig instance
    int GetDIGOption(int port, int instance);

    // returns the digitizer resource # based on port combination
    int GetDIGResourceForPort(int ports[], int port, int option, bool* sys_path);
    //int GetDIGResourceCombined(int ports[], int port, int option = 1);

    //get dig index based on port number and option number
    unsigned short GetDIGIndexFromDIGOption(RF_PORT port, int option);
    // dump
    void Dump();

    // returns generator # (RF_GENERATOR_1..RF_GENERATOR_5) based on brick # (RF_BRICK_1..RF_BRICK_2), mux # (RF_MODULE_1..RF_MODULE_3) and mux input (RF_MUX_MODE)
    RF_GENERATOR GetGeneratorMux(RF_BRICK brick, RF_MODULE mux, RF_MUX_MODE mode = RF_MUX_INPUT_A);

    // returns pointer to LO generator object
    RFS::GENERATOR *GetLOGenerator() { return GetGenerator(RF_GENERATOR_5); }

    // returns a pointer to the brick object by brick # (RF_BRICK_1..RF_BRICK_2)
    REDDRAGON_BRICK *GetBrick(RF_BRICK brick) { return (brick <= RF_BRICK_NONE || brick >= RF_BRICK_ALL) ? NULL : (REDDRAGON_BRICK*)(RFS::HARDWARE::GetBrick(brick)); }

    // returns a pointer to the mux module object by brick # (RF_BRICK_1..RF_BRICK_2) and module # (RF_MODULE_1..RF_MODULE_3)
    REDDRAGON_MUX_MODULE *GetMuxModule(RF_BRICK brick, RF_MODULE module) { return (module == RF_MODULE_3) ? GetLOMuxModule(brick) : (GetBrick(brick)) ? GetBrick(brick)->GetMuxModule(module) : NULL; }

    // returns a pointer to the mux module object by brick # (RF_BRICK_1..RF_BRICK_2)
    REDDRAGON_MUX_MODULE *GetLOMuxModule(RF_BRICK brick) { return GetBrick(brick) ? GetBrick(brick)->GetLOMuxModule() : NULL; }

    // returns a pointer to the port module object by brick # (RF_BRICK_1..RF_BRICK_2) and module # (RF_MODULE_1..RF_MODULE_4)
    REDDRAGON_PORT_MODULE *GetPortModule(RF_BRICK brick, RF_MODULE module) { return GetBrick(brick) ? GetBrick(brick)->GetPortModule(module) : NULL; }

    // returns a pointer to the port module object by port # (RF_PORT_1..RF_PORT_32)
    REDDRAGON_PORT_MODULE *GetPortModule(RF_PORT port) { return GetBrick(REDDRAGON_BRICK_PORT(port)) ? GetBrick(REDDRAGON_BRICK_PORT(port))->GetPortModule(REDDRAGON_PORT_MOD(port)) : NULL; }

    //sets all port input DSAs at the same time
    void SetAllPortInputDSAs(RF_BRICK brick, double dsaVal);

  private:
    // digitizer channel index per brick, port module and option
    short DIGIndex[REDDRAGON_SYSTEM_BRICKS][REDDRAGON_PORT_MODULES][REDDRAGON_DIG_OPTIONS];

    // # of options per port module
    unsigned short DIGOptions[REDDRAGON_PORT_MODULES];

    // total # of digs available in the tester
    unsigned short NumDIGChannels = 16;            //needs to be modified

    int _awg_slot[8];
  };
}
#endif
