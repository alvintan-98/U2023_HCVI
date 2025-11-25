#pragma once
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf32_driver.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2009-10-29 jfulco 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef RF32_DRIVER_H
#define RF32_DRIVER_H
//testing

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison

// rf32
#include "rf32_properties.h"

namespace UTL
{
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // class RF32_DRIVER 
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class RF32_DRIVER : public UTL_DRIVER
  {
    public:
  
      // hardware type
      int HWTypeRF32;
  
      // constructor creates single object 
      RF32_DRIVER();
  
      // destructor
      ~RF32_DRIVER();
  
      // create and register resource and properties
      void Initialize (UTL_DRIVER_MODE driver_mode);
  
      // handle each event accordingly
      void ProcessEvent (UTL_DRIVER_EVENT driver_event);
  
      // initialize properties cache
      void InitializeEntirePropertyCache ();
  
      // set board IDs
      void SetBoardIDs (UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
  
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
			bool IsDiag() { return Diag; }
			
			int HBFrequency() { return HB_Frequency; }
			int HBChannels() { return HB_Channels; }

    private:
  
      // driver pointer
      static RF32_DRIVER* RF32Driver;
  
      // board infor for SGMAs
      UTL_BOARD_ENTRY SGMAs[5];

			// apps or diag
			bool Diag;
			
			int HB_Frequency;
			int HB_Channels;
  };
  
  
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // class RF32_GDT_Instrument
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class RF32_GDT_Instrument : public UTL_RF_GDT_Instrument
  {
  
    public:
  
		RF32_GDT_Instrument( int hw_type )  : UTL_RF_GDT_Instrument( hw_type )
		{ 
		}
  
		~RF32_GDT_Instrument()
		{
		}
  
		virtual	void 	InitializeSpecific( void );

		//	get generator settings
		//	
		virtual	void	GetGeneratorSettings( const RF_GENERATOR genNum, double &frequency, double &level );

		//	get msr ports plus modes
		//	
		void 	GetSource  ( const RF_PORT portNum, RF_PORT &srcPort, RF_PORT_SRC_MODE &srcMode, RF_PORT_SRC_GAIN &srcGain );
		void 	GetMeasure ( const RF_PORT portNum, RF_PORT &msrPort, RF_PORT_RCV_MODE &msrMode, RF_PORT_GAIN &msrGain );
		void 	GetNoiseOn ( const RF_PORT portNum, bool  &noiseOn );
		void 	GetIFFilter( const RF_PORT portNum, FloatS  &ifFilter, UnsignedS &filterType );

		void 	GetPortModuleDiscriminator( const RF_PORT portNum, RF_PORT_DISCRIMINATOR  &discriminator );
		void 	GetPortModuleDiplexer( const RF_PORT portNum, RF_PORT_DIPLEXER  &diplexer );
        
		PinML	GetNoiseSourcePins	( void );

		double	GetDSA			 	( int port, const unsigned short index );
		bool	GetLOLowFrequency	( int port );
		bool	IsDigitizerHighGain ( int port );

		//	interrogate the IF output connections
		//	
		virtual	bool	DigitizerSet( int side ) 	{ return	true;	}
		virtual	bool	ExternalSet ( int side ) 	{ return	false;	}
		virtual	bool	MonitorSet  ( int side ) 	{ return	RF32IFOutputPath->MonitorSet( side ); }
  };
  
}

#endif
