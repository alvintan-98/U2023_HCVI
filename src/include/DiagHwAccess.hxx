/*
 Copyright (C) Trillium A Division of LTX 2000
               ALL RIGHTS RESERVED

 Author: Initially RR Van Tuyl
 Module: DiagHwAccess.hxx
 Created: Feb 2000
 Description: Contains symbolic representations of register fields for use by diagnostics.
 History:
 02/00 rrvt  Separate file for module created
*/

#ifndef DiagHwAccess_hxx
#define DiagHwAccess_hxx


#include "rtts_stubs.h"
#include "tester_struct.h"


#define Undefined 0                              // Be aware, this field value is undefined!


// Simulation of hardware may include error generation to allow testing of error response
// paths by defining the symbol SimulateHardwareErrors.  This feature is incompletely
// implemented

#if 0
  
  #define SimulateHardwareErrors

#endif


enum {NoHeads              = 1,
      PinsPerHead          = MAX_TESTER_PINS_ARRAYSIZE,
      PinsPerPex           = PINS_PER_PE,
      PinsPerBuf           = 256,
      PinsPerTmbd          = 128,
      NoPexBoardsPerHead   = PinsPerHead / PinsPerPex,
      NoBufBoardsPerHead   = PinsPerHead / PinsPerBuf,
      NoTmbdBoardsPerHead  = PinsPerHead / PinsPerTmbd,

      NoLogEntries         = 1024,                        // Number of Response Log entries

      dcv_gate_min         = 0x800,                       // Vx4 minimum time is 6.4us
      dcv_gate_min_10_1    = 0x900,                       // minimum * 10^1 
      dcv_gate_min_10_2    = 0xa00,                       // minimum * 10^2
      dcv_gate_min_10_3    = 0xb00,                       //    etc.
      dcv_gate_min_10_4    = 0xc00,
      dcv_gate_min_10_5    = 0xd00,
      dcv_gate_INFINITE    = 0xF00
      };


#if defined(PHASE_EXEC_TOOLS) || defined(PHASE_EXEC_LIB)

inline int32   noPins(int32 Head) {return ev_ts->UserConfig.head[Head].max_pin;}


// Translate between head index and TPA number for tr_read/tr_write calls

extern const ev_tpa_num tpaFromIndex[2];                // Not intended to be used directly

inline ev_tpa_num tpa(int head) {return tpaFromIndex[head];}

#endif

// System Clear Reset - PAR Unused
inline void systemClearReset() {tr_write_int(RESET, ~0, 3, 0);} // Perhaps incorrectly def?

// All Pin Write

inline void allPinWrite()    {tr_write_int(CBALL, ~0, 3, 0);}
inline void allPinWriteOff() {tr_write_int(CBALL, ~0, 2, 0);}



// forceSigLowDriveOff -- Force Hilo signal to zero and Driver to off

inline void forceSigLowDriveOff() {tr_write_int(FAFMTMD, ~0, 0x2a, 0);}
inline void forcingOff()          {tr_write_int(FAFMTMD, ~0, 0x20, 0);}

// PATI self test mode on & off
inline void PatiSelfTestOn()  {tr_write_int(PMDG, ~0, 0xC, 0);}
inline void PatiSelfTestOff() {tr_write_int(PMDG, ~0, 0x8, 0);}

// Set Period memory location for all pins

inline void setPeriodMemory(int address, int period) 
               {tr_write_int(TSPLTSA, ~0, address, 0); tr_write_float(TSPER, ~0, period, 0);}

inline void  enableAddrIncr() {tr_write_int(CBALL, ~0, 0x0c, 0);}
inline void disableAddrIncr() {tr_write_int(CBALL, ~0, 0x08, 0);}


// The following declarations are only valid in the Tpa Server

#if TPA

inline void setAutoIncInTpa() {evReg.Write(CBALL, 0, 0x0c);}
inline void clrAutoIncInTpa() {evReg.Write(CBALL, 0, 0x08);}

#endif


// Fields in the Global DPACM Register

enum {  LoadDspaInstruction = 0x40000000,
        StepDpmInstruction  = 0x20000000,
        LoadDpmaInstruction = 0x10000000
        };
        

// Fields in PEX FAFMTMD register

enum {  ForceNorm = 0x10,
        ForceOff  = 0x1a
        };


#if 0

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
}

inline void disableAddrIncr() {
}


#define FascperMinUnit      31.2500e-12

  #define FatgnMinUnit       7.8125e-12

  #define HFSyncClkPerUnit  31.250e-12
  #define HFSyncClkPerW     0x00008000

#define SyncClockPeriodMsk  0x00007fff
#define SyncClockPeriodW    0x00008000

#define TimeSetPtrW         0x00000040


  // Apply to Fatg12ev

  #define SyncClockW        0x00008000
  #define SyncClockM        0x00004000
  
// Apply to Fatg34ev

  #define  EnableExtdRange3 0x0000C000      // Enable  Extended Marker Range for TG3
  #define DisableExtdRange3 0x00008000      // Disable Extended Marker Range for TG3
  #define  EnableExtdRange4 0x00C00000      // Enable  Extended Marker Range for TG4
  #define DisableExtdRange4 0x00800000      // Disable Extended Marker Range for TG4
  
  #define ExtensionPeriodPerUnit 7.8125e-12 // Scale factor of TG3 register
  
  #define ExtdMrkE34WrtEnable 0x00808000

  #define CpmaSelW                   8
  #define NoTSCPMAddressBits        14
  #define NoFACPMAddressBits        14

  // TSPMD0 and TSPMD1 registers

  #define SWCModeOn  0x03000              // Enable  SWC Mode when PATI is used for LTSA
  #define SWCModeOff 0x02000              // Disable SWC Mode when PATI is used for LTSA

  // TSPMDG & FAPMDG registers

  #define PatiSTOn   0x300000             // Enable  Pati Self Test
  #define PatiSTOff  0x200000             // Disable Pati Self Test

// Definition of LOGSEl for the Vx250 and Vx3

  // LOGSEL field in the FAPMDG register

  #define LogSelW   0x1000                // Write protect bit
  #define LogSelS        8       
  
  // FAFMTMD register

  #define ForceNorm 0x20
  #define ForceOff  0x2a


// number of elements of a compile time array (does not work on dynamically defined arrays)

//#define no_elements(array)	    (sizeof(array) / sizeof(array[0]))



// Template



#endif
#endif
