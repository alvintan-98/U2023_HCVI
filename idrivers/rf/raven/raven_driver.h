//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// raven_driver.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2016-08-10 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef RAVEN_DRIVER_H
#define RAVEN_DRIVER_H


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include <UnisonDriverDiag.h>

#include "support_lib/rf/rf_descriptor.h"

// legacy
#include "SystemInit.h"


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
extern int ev_i_am_ghost;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACE RAVEN
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace RAVEN
{

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// class RAVEN_DRIVER
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class RAVEN_DRIVER : public UTL_DRIVER
	{
		public:

			// hardware type
			int HWTypeRAVEN;

			// constructor creates single object
			RAVEN_DRIVER();

			// destructor
			~RAVEN_DRIVER();

			// create and register resource and properties
			void Initialize(UTL_DRIVER_MODE driver_mode);

			// handle each event accordingly
			void ProcessEvent(UTL_DRIVER_EVENT driver_event);

			// initialize properties cache
			void InitializeEntirePropertyCache();

			// set board IDs
			void SetBoardIDs(UTL_BOARD_ENTRY_LIST& crate_board_info, bool& OkayToUnload);

			// register apps properties
			void RegisterAppsProperties(int maxChannels);

			// register autocal properties
			void RegisterAutoCalProperties(int maxChannels);

			// register read cal properties
			void RegisterReadCalProperties(int maxChannels);

			// register cal support properties
			void RegisterCalSupportProperties(int maxChannels);

			// register diagproperties
			void RegisterDiagProperties(int maxChannels);

			// returns true if diag program
			bool IsDiag() { return UTL_DRIVER_MANAGER::GetDriverManager()->GetDriverType(GetGenericName()) == UTL_DRIVER_TYPE_GENERIC_DIAG; }

			// license status
			int HBFrequency() { return HB_Frequency; };
			int HBChannels() { return HB_Channels; };

      // index for common properties
			int ID() { return _rfs_id; }
			
			//get a bool list of bricks (true = being used)
			bool * GetBrickList() { return _brick_list; }
            

		private:

			// driver pointer
			static RAVEN_DRIVER* RAVENDriver;

      // HB licenses
			int HB_Frequency;
			int HB_Channels;
			
			// index for comon properties
			int _rfs_id;
			
			
			bool _brick_list[4]; //simple array to determine whether we have brick1 and/or brick, brick 3 or 4 = test brick
	};


	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// class RAVEN_GDT_Instrument
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class RAVEN_GDT_Instrument : public UTL_RF_GDT_Instrument
	{
		public:

			RAVEN_GDT_Instrument(int hw_type) : UTL_RF_GDT_Instrument(hw_type) {}
			~RAVEN_GDT_Instrument() {}

			virtual void InitializeSpecific(void);
			virtual void GetGeneratorSettings(const RF_GENERATOR genNum, double& frequency, double& level);
			void GetSource(const RF_PORT portNum, RF_PORT& srcPort, RF_PORT_SRC_MODE& srcMode, RF_PORT_SRC_GAIN& srcGain);
			void GetMeasure(const RF_PORT portNum, RF_PORT& msrPort, RF_PORT_RCV_MODE& msrMode, RF_PORT_GAIN& msrGain);
			void GetNoiseOn(const RF_PORT portNum, bool& noiseOn);
			void GetIFFilter(const RF_PORT portNum, FloatS& ifFilter, UnsignedS& filterType);
			void GetPortModuleDiscriminator(const RF_PORT portNum, RF_PORT_DISCRIMINATOR& discriminator);
			void GetPortModuleDiplexer(const RF_PORT portNum, RF_PORT_DIPLEXER& diplexer);
			PinML GetNoiseSourcePins(void);
			double GetDSA(int port, const unsigned short index);
			bool IsDigitizerHighGain(int port);
			virtual bool DigitizerSet(int side) { return true; }
			virtual bool ExternalSet(int side) { return false; }
			// FIX virtual bool MonitorSet(int side) { return RAVENIFOutputPath->MonitorSet(side); }
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// class X_SYSTEM_WRAPPER
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class X_SYSTEM_WRAPPER
	{
		public:

			X_SYSTEM_WRAPPER(bool DMDxTester) : isSystemStarted(false), TesterIsDMDx(DMDxTester) {}

			~X_SYSTEM_WRAPPER()
			{
				if (isSystemStarted)
					::SystemShutdown();
			}

			bool SystemStartup()
			{
				isSystemStarted = true;
				if (TesterIsDMDx)
					return ::PHX_XSystemStartup(false, 0, NULL);
				else
					return ::SystemStartup();
			}

			int StartEmulation(int slots, void* param)
			{
				isSystemStarted = true;
				return ::StartEmulation(slots, param);
			}

		private:
			bool isSystemStarted;
			bool TesterIsDMDx;

	};
	
}

#endif
