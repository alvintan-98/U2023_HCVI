#pragma once
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf32_hardware.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2010-06-22 jfulco 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "support_lib/rf_config/RFConfigManager.h"
#include "UTLWaveformManager.h"
#include "rf32_brick.h"
#include "rf32_generator.h"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace UTL
{

	//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// STRUCTURES
	//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// lo generator info
	struct RF32_LO_DATA
	{
		double if_frequency;
		double offset;
		double frequency;
		double level;
	};


	//	hardware structure
	//	
	struct  BoardPartInfo
	{
		unsigned  short pfx;
		unsigned  short id;
		unsigned  short var;
		unsigned  short rev;
		unsigned int  serNum;
	};


	//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// class RF32_HARDWARE
	//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Subclass from RFSystem::AreaHardware to provide python debug support structures / help displays.
    //  Done as part of the MIU power-up cleanup where RF32 powerup is handled in the config driver.
    //  No other changes are being applied.  Full conversion would follow RedDragon usage model.
    //   If this is to be performed, follow reddragon usage of RFSystem objects.
	class RF32_HARDWARE : public LTXC::RFSystem::AreaHardware
	{
        ~RF32_HARDWARE(); // Cannot be deleted. Once created, lives until process dies.
        RF32_HARDWARE();  // Private constructor.  Only constructed via get interface.
	
		public:
            static RF32_HARDWARE *get();

			//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
			// POWER UP
			//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
			// add hardware to list
            void AddHardware(LTXC::RFSystem::RfResourceType, const LTXC::Core::InstrumentInfo&, const LTXC::RFSystem::RfConnection*);
	
			// initialize hardware
			void Initialize(bool full = true);
	
			// probe test module and returns brick # (RF_BRICK_3..RF_BRICK_4)
			RF_BRICK ProbeTestModule();
	
			// build dig indexes and options tables
			void BuildDIGTables(bool check_licenses = true);

	
			//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
			// CONFIGURATION
			//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
			// returns true if mux input is valid
			bool GetMuxInputValid(const RF_BRICK brick, const RF_MODULE module, const RF_MUX_MODE input);

			// returns # of system bricks (1-2)
			unsigned short GetNumBricks() { return NumBricks; }
	

			// whether or not this is a Phoenix tester
			bool IsaPhxTester( void ) { return PhxTester; }

	
			//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
			// SYSTEM
			//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
			// turns SBC clock on
			void EnableSBCClock(const bool keep_enabled = false);
	
			// turns SBC clock off
			void DisableSBCClock(const bool keep_enabled = true);
	
	
			//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
			// GENERATOR
			//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
			// check generators command completion
			void WaitForGenerators ();
	
			// returns generator # (RF_GEN_1..RF_GEN_4) based on brick # (RF_BRICK_1..RF_BRICK_2) and mux module # (RF_MODULE_1..RF_MODULE_2)
			RF_GENERATOR GetGeneratorMux(const RF_BRICK brick, const RF_MODULE mux, const RF_MUX_MODE mode = RF_MUX_INPUT_A);
	
			// setups LO generator based on offset
			RF32_LO_DATA SetupLOGenerator (const double offset, const double frequency, const bool fast_sync = true);

	
			// returns pointer to generator object by generator # (RF_GENERATOR_1 to RF_GENERATOR_5)
			// Returns 0 (null ptr) for out of range generator index numbers.
			RF32_GEN* GetGenerator(const RF_GENERATOR g);

			// returns # of source generators
			unsigned short GetNumGenerators() 																																													{ return NumGenerators;}

			// sets pointer to generator object by generator # (RF_GENERATOR_1 to RF_GENERATOR_5)
			// Silently ignores out of range generator index numbers.
			void SetGenerator(const RF_GENERATOR g, RF32_GEN* object);
	
			// returns pointer to LO generator object
			RF32_GEN* GetLOGenerator()  { return GetGenerator(RF_GENERATOR_5);}
	
	
			//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
			// AWG
			//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
			// returns # of awgs (1-4)
			unsigned short GetNumAWGs() { return NumAWGs; }

			// return AWG presence
			bool GetAWG(const RF_GENERATOR generator) { return AWG[generator-RF_GENERATOR_1]; }

			// returns the slot for an awg
			int GetAWGSlot( unsigned short  awgNum ) { return ( awgNum >= RF32_AWG_BOARDS ? -1 : AWGSlots[ awgNum ] ); }


			//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
			// DIG
			//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
			// returns the digitizer index (1-8) from resource or 0 if resource not valid
			unsigned short GetDIGIndexR(int resource);

			//	returns actual digitizer index # (1-8, 0 if out of options and -1 if not available) based on brick # (RF_BRICK_1..RF_BRICK_2), port module # (RF_MODULE_1..RF_MODULE_4) and option # (1-6)
			//	digitizer index refers to the relative channel number
			unsigned short GetDIGIndex(const RF_BRICK brick, const RF_MODULE module, unsigned short option)	
			{ 
                    if (((brick-RF_BRICK_1) < RF32_SYSTEM_BRICKS) && ((brick-RF_BRICK_1) > -1) &&
                        ((module-RF_MODULE_1) < RF32_PORT_MODULES) && ((module-RF_MODULE_1) > -1) &&
                        ((option-1) < RF32_DIG_OPTIONS) && (option > 0))
                        return DIGIndex[brick-RF_BRICK_1][module-RF_MODULE_1][option-1];
                    else 
                        return 0; 
            }
	
			//	returns actual # of non-zero value options (1-6) based on port module # (RF_MODULE_1..RF_MODULE_4)
			unsigned short GetDIGOptions(const RF_MODULE module) { return DIGOptions[module-RF_MODULE_1];}
	
			// returns digitizer resource based on index (1-8)
			int GetDIGResource(unsigned short index);
    
			// returns digitizer path based on index (1-8) and port (HMM: C=false, D=true)
			bool GetDIGPath(unsigned short port, unsigned short index);
    
			// returns # of digitizers (1-4)
			unsigned short GetNumDIGs() { return NumDIGs; }

			// returns # of digitizer channels in the tester
			unsigned short GetNumDIGChannels() { return NumDIGChannels; }

			// returns the slot for a digitizer
			int GetDIGSlot( unsigned short  digNum ) { return ( digNum >= RF32_DIG_BOARDS ? -1 : DIGSlots[ digNum ] ); }

			// returns true if DIGHSB, false if DIGHB
			bool IsDIGHSB()	{ return DIGHSB; }

			//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
			// OBJECTS
			//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
			// returns a pointer to the brick object by brick # (RF_BRICK_1..RF_BRICK_4)
			RF32_BRICK* GetBrick(const RF_BRICK brick) { return static_cast<RF32_BRICK*>(getBrick(brick)); }
	
			// returns a pointer to the module object by brick # (RF_BRICK_1..RF_BRICK_4) and module # (RF_MODULE_1..RF_MODULE_8)
			RF32_MODULE* GetModule(const RF_BRICK, const RF_MODULE module);
	
			// returns a pointer to the mux module object by brick # (RF_BRICK_1..RF_BRICK_4) and module # (RF_MODULE_1..RF_MODULE_3)
			RF32_MUX_MODULE* GetMuxModule(const RF_BRICK brick, const RF_MODULE module);
	
			// returns a pointer to the port module object by brick # (RF_BRICK_1..RF_BRICK_4) and module # (RF_MODULE_1..RF_MODULE_4)
			RF32_PORT_MODULE* GetPortModule(const RF_BRICK brick, const RF_MODULE module);
	
			// returns a pointer to the port module object by port # (RF_PORT_1..RF_PORT_32)
			RF32_PORT_MODULE* GetPortModule(const RF_PORT port);
	
	
    		//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
			// SUPPORT
			//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
			// dump
			void Dump();

    private:

			//	is tester a Phoenix
			bool  PhxTester;
	
			//	does rf32 hardware exist
			bool  BricksExist;
	
			// # of source generators
			unsigned short NumGenerators;
	
			// pointer to generator objects
			RF32_GEN* Generators[RF32_GENERATORS];  // size 11
	
			// # of system bricks
			unsigned short NumBricks;
	
			// # of test bricks
			unsigned short NumTestBricks;
	
			// awg presence
			bool AWG[RF32_SOURCE_GENERATORS];
	
			// # of awgs
			unsigned short NumAWGs;
	
			// # of digs
			unsigned short NumDIGs;
	
			// total # of digs available in the tester
			unsigned short NumDIGChannels;
			
			// slots for awgs
			int AWGSlots[ RF32_AWG_BOARDS ];
	
			// slots for digs
			int DIGSlots[ RF32_DIG_BOARDS ];
	
			// DIGHSB or DIGHB
			bool DIGHSB;
	
			// digitizer channel index per brick, port module and option
			short DIGIndex[RF32_SYSTEM_BRICKS][RF32_PORT_MODULES][RF32_DIG_OPTIONS];
	
			// # of options per port module
			unsigned short DIGOptions[RF32_PORT_MODULES];
	
			// digitizer resource per channel index
			signed int DIGResource[RF32_DIG_CHANNELS];

			// digitizer coax (user/sys) per channel index
			bool DIGCoax[RF32_DIG_CHANNELS];

			// current waveform
			UTL_DSP_WAVEFORM* Waveform;

			// keep clocks enabled
			bool KeepEnabled;

			// SBC clock enabled
			bool SBCClockEnabled;
  };

}
