#pragma once
/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/

// NightHawk RF Physical driver

#include "include/dev/UTLDriverCommon.h"
#include "include/dev/UTLDriver.h"
#include "../diag/UTLRFCommon.h"
#include "../diag/RFDiag.h"
#include "include/dev/UTLRFSupport.h"

namespace UTL
{

  class RFNH_DRIVER : public UTL_DRIVER
  {
  public:
    // hardware type
    int HWTypeRFNH;
  
    // constructor creates single object 
    RFNH_DRIVER();
  
    // destructor
    ~RFNH_DRIVER();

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
  
    // register diagproperties
    void RegisterDiagProperties(int maxChannels);
  
  private:
  
    // driver pointer
    static RFNH_DRIVER* RFNHDriver;
	bool RFNH_DEBUG_PWRUP;
    
    // board infor for SGMAs
    UTL_BOARD_ENTRY SGMAs[5];
  };



  class RFNM_GDT_Instrument : public UTL_RF_GDT_Instrument
  {
    
  public:
  
    RFNM_GDT_Instrument( int hw_type )  : UTL_RF_GDT_Instrument( hw_type )
    { 
    }
    
    ~RFNM_GDT_Instrument()
    {
    }
    
    virtual	void 	InitializeSpecific( void );
    //	get generator settings
    //	
    virtual	void	GetGeneratorSettings( const RF_GENERATOR genNum, double &frequency, double &level );
    
    //	get msr ports plus modes
    //	
    void 	GetPortModuleSource(  const RF_PORT portNum, 
				      RF_PORT &srcPort, RF_PORT_SRC_MODE &srcMode, RF_PORT_SRC_GAIN &srcGain );
    
    void 	GetPortModuleMeasure( const RF_PORT portNum, 
				      RF_PORT &msrPort, RF_PORT_RCV_MODE &msrMode, RF_PORT_GAIN &msrGain );
    
    void 	GetPortModuleNoiseOn( const RF_PORT portNum, bool  &noiseOn );
    
    void 	GetPortModuleDiscriminator( const RF_PORT portNum, RF_PORT_DISCRIMINATOR  &discriminator );
    
    void 	GetPortModuleDiplexer( const RF_PORT portNum, RF_PORT_DIPLEXER  &diplexer );
    
    void 	GetPortModuleIFFilter( const RF_PORT portNum, RF_PORT_FILTER  &ifFilter );
  };

    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // class UTL_RFNH_GDT_Instrument
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class UTL_RFNH_GDT_Instrument : public UTL_RF_GDT_Instrument
  {
  
    public:
  
		UTL_RFNH_GDT_Instrument( int hw_type )  : UTL_RF_GDT_Instrument( hw_type )
		{ 
		}
  
		~UTL_RFNH_GDT_Instrument()
		{
		}
  
		int     Initialize      ( void );
		virtual	void 	InitializeSpecific( void );
		virtual	void    GetProperties   ( const PinML& pins );
		virtual	void    CheckProperties ( const PinM&  pin );
		virtual	void    ApplyProperties	( const PinM&  pin );
		virtual	void    DoOperation     ( const PinML& pins, int operation );

		//	get generator settings
		//	
		virtual	void	GetGeneratorSettings( const RF_GENERATOR genNum, double &frequency, double &level );

		//	get msr ports plus modes
		//	
		void 	GetPortModuleSource(  const RF_PORT portNum, 
						RF_PORT &srcPort, RF_PORT_SRC_MODE &srcMode, RF_PORT_SRC_GAIN &srcGain );

		void 	GetPortModuleMeasure( const RF_PORT portNum, 
						RF_PORT &msrPort, RF_PORT_RCV_MODE &msrMode, RF_PORT_GAIN &msrGain );

		void 	GetPortModuleNoiseOn( const RF_PORT portNum, bool  &noiseOn );

		void 	GetPortModuleDiscriminator( const RF_PORT portNum, RF_PORT_DISCRIMINATOR  &discriminator );

		void 	GetPortModuleDiplexer( const RF_PORT portNum, RF_PORT_DIPLEXER  &diplexer );

		void 	GetPortModuleIFFilter( const RF_PORT portNum, RF_PORT_FILTER  &ifFilter );

  };
} // namespace
