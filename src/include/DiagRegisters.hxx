/*
 Copyright (C) Trillium A Division of LTX 2000
               ALL RIGHTS RESERVED

 Author: Initially RR Van Tuyl
 Module: DiagRegisters.hxx
 Created: Feb 2000
 Description: Contains symbolic representations of register fields for use by diagnostics.
 History:
 02/00 rrvt  Separate file for module created
*/

#ifndef DiagRegisters_hxx
#define DiagRegisters_hxx


#include "register_names.h"
#include "rtts_stubs.h"


// Simulation of hardware may include error generation to allow testing of error response
// paths by defining the symbol SimulateHardwareErrors.  This feature is incompletely
// implemented

#if 0
  
#define SimulateHardwareErrors

#endif


// Enable/Disable All Pin Write in BIALL -- also updates software cache memory, updates TPA 
// server and causes a stored state exception to be used by the stored states software.

#define  EnableAllPinWrt        0x00000009
#define DisableAllPinWrt        0x00000008


// Enable/Disable Ignore All Fail in TSSMODE

#define  EnableIgnoreAllFail    0x000000C0
#define DisableIgnoreAllFail    0x00000080

// Enable/Disable the increment of the address pointer on the memory boards.

#define        AddrIncrBit      0x00010000
#define  EnableAddrIncrBit      0x00030000
#define DisableAddrIncrBit      0x00020000


inline void  enableAddrIncr() {
#if 0 || 0
  tr_write_int(TTMODE, 0,  EnableAddrIncrBit, 0);
#endif
}

inline void disableAddrIncr() {
#if 0 || 0
  tr_write_int(TTMODE, 0, DisableAddrIncrBit, 0);
#endif
}


#define FascperMinUnit      31.2500e-12

#if 0

#define FatgnMinUnit      15.625e-12

#elif defined (VX500)
  
#define FatgnMinUnit       7.8125e-12

#endif  

#if 0
  
#define HFSyncClkPerUnit  31.250e-12
#define HFSyncClkPerW     0x00008000

#endif



#define SyncClockPeriodMsk  0x00007fff
#define SyncClockPeriodW    0x00008000

#define TimeSetPtrW         0x00000040


#if 0
  
  // Apply to Fatg34ev

#define MaskSyncClkW     0x80000000
#define MaskSyncClkM     0x40000000

enum {EnableExtPSW     = 0x00000080,
      EnableExtPSM     = 0x00000040
};
        
#define MskSyncEnaExtPSW   (MaskSyncClkW | EnableExtPSW)


#elif defined (VX500)

  // Apply to Fatg12ev

#define SyncClockW        0x00008000
#define SyncClockM        0x00004000

#endif  
  
// Apply to Fatg34ev

#if 0

#define EnableExtdPS      0x000000C0      // Enable  Extended PS for participating TGs
#define DisableExtdPS     0x00000080      // Disable Extended PS for participating TGs
  
#elif defined (VX500)

#define  EnableExtdRange3 0x0000C000      // Enable  Extended Marker Range for TG3
#define DisableExtdRange3 0x00008000      // Disable Extended Marker Range for TG3
#define  EnableExtdRange4 0x00C00000      // Enable  Extended Marker Range for TG4
#define DisableExtdRange4 0x00800000      // Disable Extended Marker Range for TG4
  
#define ExtensionPeriodPerUnit 7.8125e-12 // Scale factor of TG3 register

#define ExtdMrkE34WrtEnable 0x00808000

#endif



#if defined (VX500)

#define CpmaSelW                   8
#define NoTSCPMAddressBits        14
#define NoFACPMAddressBits        14

#endif



#if 0

  // TSPMOD & FAPMOD registers

#define SWCModeOn  0x03000000           // Enable  SWC Mode when PATI is used for LTSA
#define SWCModeOff 0x02000000           // Disable SWC Mode when PATI is used for LTSA
#define PatiSTOn   0x00140000           // Enable  Pati Self Test
#define PatiSTOff  0x00100000           // Disable Pati Self Test

#elif defined (VX500)
  
  // TSPMD0 and TSPMD1 registers

#define SWCModeOn  0x03000              // Enable  SWC Mode when PATI is used for LTSA
#define SWCModeOff 0x02000              // Disable SWC Mode when PATI is used for LTSA

  // TSPMDG & FAPMDG registers

#define PatiSTOn   0x300000             // Enable  Pati Self Test
#define PatiSTOff  0x200000             // Disable Pati Self Test

#endif


// Definition of LOGSEl for the Vx250 and Vx3

#if 0

  // LSEL field in the FAPMOD register

#define LogSelW   0x8000                // Write protect bit
#define LogSelS       13                // Shift from right edge

#elif defined(VX500)

  // LOGSEL field in the FAPMDG register

#define LogSelW   0x1000                // Write protect bit
#define LogSelS        8                // Shift from right edge

#endif


#if 0
  
  // FAFMTMD register

#define ForceNorm 0x10
#define ForceOff  0x1a

#elif defined (VX500)
  
  // FAFMTMD register

#define ForceNorm 0x20
#define ForceOff  0x2a

#endif



// number of elements of a compile time array (does not work on dynamically defined arrays)

//#define no_elements(array)	    (sizeof(array) / sizeof(array[0]))



#endif

