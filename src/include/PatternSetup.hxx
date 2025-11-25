#ifndef PATTERN_SETUP_HXX
#define PATTERN_SETUP_HXX

#ifndef USER_CONFIG_H
#include <user_config.h>
#endif
#ifndef RTUS_BIT_CODES_H
#include <rtus_bit_codes.h>
#endif

#ifndef TPA_H
#include <tpa.h>
#endif
#ifndef RTUS_STUBS_H
#include <rtus_stubs.h>
#endif

#ifndef TESTER_STRUCT_H
#include <tester_struct.h>
#endif

#include "MemorySet.hxx"

/*****************************************************************************************

  Module : PatternSetup.hxx
  Purpose: Functions to execute simple patterns in Test Methods

 *****************************************************************************************/

//  5/18/94          Added GetUserBdStatus( )
//  5/27             Removed GetUserBdStatus( )
//  04/28/95  -jmd-  Added SetupFixedTimeSetMap( ), StartPattern( )
//  08/25/97  -jmd-  Ported SetupPeriod( ) to DNT, added dcv_TPeriodSetup class
//  10/15/97  -jmd-  Added HFM flag to SetupPeriod( )


enum DriverMode {
	Std = 0,
	Wvfm_Smpl = 1,
	Mux_Std = 2,
	Wvfm_Smpl_Mux = 3,
	Std_MS = 4,
	Mux_MS = 5,
	Vern_Test = 6,
	FR_Test = 7,
	EFM = 8,
	EFM_Mux = 9,
	EFM_Wvfm_Std = 10,
	EFM_Wvfm_Mux = 11,
	EFM_MS = 12,
	EFM_Mux_MS = 13,
	Capt_Man = 14,
	Capt_Auto = 15
};

enum DataFormat {
	RZ = 0,
	NRZ = 1,
	RO = 2,
	SBC = 3,
	RTC = 7
};

enum IOFormat {
	DROFF = 0,
	ARZ = 1,
	FRZ = 2,
	ANRZ = 3
};

enum RespFormat {
	VWS = 0,
	evd_AWS = 16,
	FWS = 32,
	VEWS = 1,
	AEWS = 17,
	FEWS = 33,
	ESA1F2 = 2,
	ESA1 = 18,
	ESF2 = 34,
	ESF1A2 = 3,
	ESA2 = 19,
	ESF1 = 35
};



/* *******************************************************************************
   Routine: InitTSEQ()
   Purpose: Sets the TSEQ board period to 40ns
   Parameters
       system: D100, D50
       inputs: 
      outputs: 

******************************************************************************* */

void InitTSEQ();        

/* *******************************************************************************
   Routine: SetupPeriod()
   Purpose: Sets the TSEQ board period
   Parameters
       system: D100, D50
       inputs: Period value (float) Debug (boolean) for debugging purposes,
               for DeltaNT an HFM mode enable flag
      outputs: True if inputed period value is in range

******************************************************************************* */
int SetupPeriod_256( float Period,
                 boolean Debug         = FALSE,
                 const boolean  useHFM = FALSE, const int32 instanceIn = 0 );  // HFM for DNT





int SetupPeriod( float Period,
                 boolean Debug         = FALSE,
                 const boolean  useHFM = FALSE );  // HFM for DNT

int SetupPeriod( float Period[32],
                 boolean Debug         = FALSE,
                 const boolean  useHFM = FALSE );  // HFM for DNT
    
/* *******************************************************************************
   Routine: ClearLTSMem() 
   Purpose: Sets the TSEQ Period LTSA pointers to one-to-one mapping to TGEN LTSM
   Parameters:
        

******************************************************************************* */

// The DeltaNT version maps the LTSA addresses to the Period timesets
void InitOneToOneMap_256( const int32  startingAddressIn = 0,
                      const int32  endingAddressIn = EV_MAX_CPM_SIZE - 1,
                      const boolean cpmSource      = TRUE, const int32 instanceIn = 0 );     

// The DeltaNT version maps the LTSA addresses to the Period timesets
void InitOneToOneMap( const int32  startingAddressIn = 0,
                      const int32  endingAddressIn = EV_MAX_CPM_SIZE - 1,
                      const boolean cpmSource      = TRUE );     // sets the TSEQ Period LTSA pointers to one to one mapping to TGEN LTSM

/* *******************************************************************************
   Routine: IsTesterBusy() 
   Purpose: Checks the BUSY bit and returns TRUE if set
   Parameters:
        

******************************************************************************* */

int IsTesterBusy();



/* *******************************************************************************
   Routine: SetupWTMOnetoOne( void )
   Purpose: Initializes the FARM WTM memory to point directly to the CTGEN LTSA
   Parameters: 
        

******************************************************************************* */
 
void SetupWTMOnetoOne( boolean Debug = FALSE );

// map all period and local timeset addresses to a fixed timeset
/* *******************************************************************************
   Routine: SetupFixedTimeSetMap( int TimeSet = 1 )
   Purpose: Initializes the FARM WTM  and Period TSMAP memory to point to the
            same given period and local timeset
   Parameters: TimeSet.  This TimeSet input is the period and local timeset that
	                 all locations of WTMA memory point to.
        

******************************************************************************* */

void
SetupFixedTimeSetMap( int TimeSet = 1 );

/* *******************************************************************************
   Routine: SetupFarmLTSA( )
   Purpose: 
   Parameters: 
        

******************************************************************************* */
 
void SetupFarmLTSA( const float,       // edges inputed in nano-seconds
		    const float,
		    const float,
		    const float,
		    const float,
		    const float,
		    DataFormat,
		    IOFormat,
		    RespFormat,
		    const float,
		    const int32,
		    boolean );




/* *******************************************************************************
   Routine: SetupFarmLTSA( )
   Purpose: 
   Parameters: 
        

   ******************************************************************************* */

void SetupFarmLTSA( void );



/* *******************************************************************************
   Routine: SetupFarmLTSA( )
   Purpose: 
   Parameters: 
        

   ******************************************************************************* */

void SetupFarmLTSA( float Period );



/* *******************************************************************************
   Routine: InitFarm( )
   Purpose: Initializes all FARM50 board gate arrays 
   Parameters: 
        

   ******************************************************************************* */

void InitFarm(int32 mux_mod, int32 Dmd, boolean thi, boolean Debug);

// non-muxmod, no test head invert call of InitFarm( )
void InitFarm( boolean Debug );


/* *******************************************************************************
   Routine: SetPinCPMData( )
   Purpose: On a pin-by-pin basis the CPM vector data is initialized.
   Parameters: 
        

   ******************************************************************************* */

void SetPinCPMData( int32 Pin, int32 Data, int32 StartAddress, int32 EndAddress, int32 Debug );



/* *******************************************************************************
   Routine: SetPinCPMData( )
   Purpose: On a pin-by-pin basis the CPM vector data is initialized.
   Parameters: 
        

   ******************************************************************************* */

void SetPinCPMData( int32 Pin, int32 Data, int32 Address, int32 Debug );



/* *******************************************************************************
   Routine: SetPinFailMask( Pin )
   Purpose: On a pin-by-pin basis sets the fail mask.
   Parameters: pin number to mask.  Mask Data: Data = 3 -> mask pin ( default )
                                               Data = 2 -> enable pin fails
        

   ******************************************************************************* */

void SetPinFailMask( int Pin, int Data = 0x3 );



/* *******************************************************************************
   Routine: GetPinFailMask( Pin )
   Purpose: On a pin-by-pin basis reads whether the fail mask is set or not.
   Parameters: pin number to mask.  Returns TRUE if the inputted pin's mask is set
        

   ******************************************************************************* */

boolean GetPinFailMask( int Pin );

/* *******************************************************************************
   Routine: SetPinDPMMData( )
   Purpose: On a pin-by-pin basis sets the Data Pattern Memory
   Parameters: Pin number to set.
        

   ******************************************************************************* */

void SetPinDPMData( const int32 Pin, const int32 Data, const int32 StartAddress, const int32 EndAddress, boolean Debug );



/* *******************************************************************************
   Routine: SetPinDPMMData( )
   Purpose: On a pin-by-pin basis sets the Data Pattern Memory
   Parameters: Pin number to set.
        

   ******************************************************************************* */

void SetPinDPMData( const int32 Pin, const int32 Data, const int32 Address, boolean Debug );


/* *******************************************************************************
   Routine: SetPinWTMData( )
   Purpose: On a pin-by-pin basis sets the D100 Waveform Timing Memory
   Parameters: Pin number to set.
        

   ******************************************************************************* */

void SetPinWTMData( const int32 Pin,
		    const int32 LTSAData,
		    const int32 MaskInvData,      // Mask T1, Mask T2, Invert Response Data
		    const int32 StartAddress,
		    const int32 EndAddress,
		    boolean Debug );



/* *******************************************************************************
   Routine: SetPinWTMData( )
   Purpose: On a pin-by-pin basis sets the D100 Waveform Timing Memory
   Parameters: Pin number to set.
        

   ******************************************************************************* */

void SetPinWTMData( const int32 Pin,
		    const int32 LTSAData,
		    const int32 MaskInvData,
		    const int32 Address,
		    boolean Debug );

/* *******************************************************************************
   Routine: SetupPWTPatterns( )
   Purpose: 
   Parameters: 
        

   ******************************************************************************* */

//boolean SetupPWTPatterns (int thread_index);


/* *******************************************************************************
   Routine: SetQuadIgnoreFails( )
   Purpose: Sets the TSEQ to ignore fails by quadrant
   Parameters: If Pin = ~0 fails for all quadrants will be ignored
        

   ******************************************************************************* */
void
SetQuadIgnoreFails( int32 Pin );



/* *******************************************************************************
   Routine: SetQuadEnableFails( )
   Purpose: Sets the TSEQ to enable fails by quadrant
   Parameters: If Pin = ~0 fails for all quadrants will be enabled
        

   ******************************************************************************* */
void
SetQuadEnableFails( int32 Pin );


/* *******************************************************************************
   Routine: StartPattern( int32 TimeOutCount )
   Purpose: Executes a pattern.
   Parameters: TimeOutCount.  StartPattern( ) polls the TSSMODE register's BUSY bit
                              TimeOutCount-number of times before it assumes that the
                              patterns is locked up.
        

   ******************************************************************************* */

boolean
StartPattern( boolean RestartMode = FALSE, int32 TimeOutCount = 10000000 );

class dcv_TPeriodSetup {
   public:
      dcv_TPeriodSetup( const TTester& );
      ~dcv_TPeriodSetup( );

      void WritePeriodToAllTimesets( const float periodIn = 100E-09 ); // default 10MHz
   protected:
   private:
      TRegisterDgo            *hwReset0;
      TRegisterDgo            *hwReset256;
      dcv_TActualPeriodMemory *periodMemory;

      void GetHwResetRegister( dcv_TTsintSetIterator& );
      void CreatePeriodMemory( const TTester& );
      
//      dcv_TExtendedPeriodMemoryA  *extendedPeriodMemoryA;
//      dcv_TExtendedPeriodMemoryB  *extendedPeriodMemoryB;
      
};


#endif  // PatternSetup.hxx

