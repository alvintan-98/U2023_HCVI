#pragma once
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// raven_hardware.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2016-08-10 jfulco 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include "support_lib/rf_config/RFConfigManager.h"
#include "support_lib/rf/rf_generator.h"
#include "raven_brick.h"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACE RAVEN
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace RAVEN
{
	//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// CLASS RAVEN_HARDWARE
	//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class RAVEN_HARDWARE : public LTXC::RFSystem::AreaHardware { 
        ~RAVEN_HARDWARE(); // Cannot be deleted. Once created, lives until process dies.
        RAVEN_HARDWARE();  // Private constructor.  Only constructed via get interface.
	
		public:
            static RAVEN_HARDWARE *get();

			//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
			// StartupConfig
			//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
			// add hardware to list
			void AddHardware(LTXC::RFSystem::RfResourceType, const LTXC::Core::InstrumentInfo&, const LTXC::RFSystem::RfConnection*);

			// initialize hardware
			void Initialize(bool full = true);

            // probe test module and returns brick # (RF_BRICK_3..RF_BRICK_4)
            UTL::RF_BRICK ProbeTestModule();
	
			// build dig indexes and options tables
			void BuildDIGTables(bool check_licenses = true);
            void FindDIGResources();

			//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
			// CONFIGURATION
			//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
			// returns # of system bricks (1-2)
			int GetNumBricks() { return getNumBricks(); }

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
			// returns generator # (RF_GEN_1..RF_GEN_4) based on brick # (RF_BRICK_1..RF_BRICK_2) and mux module # (RF_MODULE_1..RF_MODULE_2)
            UTL::RF_GENERATOR GetGeneratorMux(const UTL::RF_BRICK brick, const UTL::RF_MODULE mux);

			// setups LO generator based on offset
			RFS::LO_DATA SetupLOGenerator (const double offset, const double frequency, const bool fast_sync = true);

			// returns pointer to generator object by generator # (RF_GENERATOR_1 to RF_GENERATOR_5)
			// Returns 0 (null ptr) for out of range generator index numbers.
            RFS::GENERATOR* GetGenerator(const UTL::RF_GENERATOR generator);

			// returns pointer to LO generator object
			RFS::GENERATOR* GetLOGenerator();

			//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
			// AWG
			//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
			// returns # of awgs (1-4)
			int GetNumAWGs() const;
			int getNumAWGs() const { return GetNumAWGs(); }

			// returns the awg slot # based on generator # 
			int GetAWGSlot(const UTL::RF_GENERATOR generator) const;
			int getAWGSlot(int genId) const { return GetAWGSlot((UTL::RF_GENERATOR)genId); }

            // returns the awg resource based on generator # and modulation mode
            int GetAWGResource(const UTL::RF_GENERATOR generator, const UTL::RF_MODULATION_MODE modulation);

			// returns the swghsb index (1-4) from dig resourceId or 0 if not valid
			unsigned short GetAWGIndexR(int utlRsrcNum);

			//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
			// DIG
			//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
			// returns # of digitizers (1-4)
			int GetNumDIGs() const;
			int getNumDIGs() const { return GetNumDIGs(); }

			// returns digitizer resource based on index (1-8)
			int GetDIGResource(int index) const;
			int getDIGResource(int digId) const { return getDIGResource(digId); }

			// returns digitizer coax selection based on channel # 
			bool GetDIGUserCoax(int index) const;
			bool getDIGUserCoax(int digId) const { return getDIGUserCoax(digId); }

			// returns the slot for a digitizer ???
			int GetDIGSlot(int index) const;
			int getDIGSlot(int digId) const { return getDIGSlot(digId); }

			// returns the digitizer index (1-4) from dig resourceId or 0 if not valid
			unsigned short GetDIGIndexR(int utlRsrcNum);
			
			//returns the digitizer index based on dig resource instance
			//this function was added back to preserve backwards compability for Vector 2 Port. Please try to use GetDIGIndexR instead.
			unsigned short GetDIGIndex(const int instance);

            //get dig index based on port number and option number
            unsigned short GetDIGIndexFromDIGOption(const UTL::RF_PORT port, const int option);

            unsigned short GetNumDIGHBs();
            int GetDIGHBSlot(int index);
 	
			//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
			// OBJECTS
			//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
			// returns a pointer to the brick object by brick # (RF_BRICK_1..RF_BRICK_2)
			RAVEN_BRICK* GetBrick(const UTL::RF_BRICK brick) { return static_cast<RAVEN_BRICK*>(getBrick(brick)); }

			// returns a pointer to the brick object by brick # (RF_BRICK_1..RF_BRICK_2)
			RAVEN_MODULE* GetModule(const UTL::RF_BRICK brick, const UTL::RF_MODULE mod) { return GetBrick(brick) ? GetBrick(brick)->GetModule(mod) : NULL; }
	
			// returns a pointer to the mux module object by brick # (RF_BRICK_1..RF_BRICK_2)
			RAVEN_MUX_MODULE* GetMuxModule(const UTL::RF_BRICK brick) {	return GetBrick(brick) ? GetBrick(brick)->GetMuxModule() : NULL; }
	
			// returns a pointer to the mux module object by brick # (RF_BRICK_1..RF_BRICK_2)
			RAVEN_LO_MUX_MODULE* GetLOMuxModule(const UTL::RF_BRICK brick) { return GetBrick(brick) ? GetBrick(brick)->GetLOMuxModule() : NULL; }

			// returns a pointer to the port module object by brick # (RF_BRICK_1..RF_BRICK_2) and module # (RF_MODULE_1..RF_MODULE_4)
			RAVEN_PORT_MODULE* GetPortModule(const UTL::RF_BRICK brick, const UTL::RF_MODULE module) { return GetBrick(brick) ? GetBrick(brick)->GetPortModule(module) : NULL; }
	
			// returns a pointer to the port module object by port # (RF_PORT_1..RF_PORT_32)
			RAVEN_PORT_MODULE* GetPortModule(const UTL::RF_PORT port) { return GetBrick(RAVEN_BRICK_PORT(port)) ? GetBrick(RAVEN_BRICK_PORT(port))->GetPortModule(RAVEN_PORT_MOD(port)) : NULL; }
 
            //sets all port input DSAs at the same time
            void SetAllPortInputDSAs (UTL::RF_BRICK brick, const double dsaVal);
            
    		//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
			// SUPPORT
			//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
			void Dump();
    private:
    };

}
