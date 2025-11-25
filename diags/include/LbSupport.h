/*
 * Copyright (c) 2002 StepTech Inc.
 * All Rights Reserved
 */

#ifndef   LB_SUPPORT_H
#define   LB_SUPPORT_H

#include <set>
#include <map>
#include <list>

using std::set;
using std::map;
using std::list;

#include "Chicklet.h"          // for IO_BIT


#define LB_SUPPORT_HS_REV	0x03
// Rev 3 is the minimum LB_CX_ILB hardware revision to support high speed DSP,
// but also affected the following:
//
//           Description                   Rev 2           Rev 3+
// --------------------------------     ------------    ------------
// Slot 2 Cbit Register Size            6 bits          5 bits
// Slot 2 resistor stacks               2 (Ch 7&8)      3 (Ch 6,7 & 8)
// Slot 21                              Not Wired       Wired for VI
// VI used for DSP Marker bit tests     Ch 2,3 & 5,6    Ch 2 & 3 only



#define	LB_SUPPORT_HS_SLOT_SEL	0x0B
#define LB_SUPPORT_DIG_UCLK		0x0C
#define LB_SUPPORT_SLOT_SEL		0x0D
#define LB_SUPPORT_TP_REG		0x0E


enum HVLB_SWITCHES
{
  HVLB_CHIP_SELA     =   0,
  HVLB_CHIP_SELB,
  HVLB_EXT_TRIG_J1B,
  HVLB_EXT_TRIG_J4B,
  HVLB_SEL_S5,
  HVLB_SEL_S6,
  HVLB_SEL_S7,
  HVLB_SEL_S8,
  HVLB_SEL_DQ1,
  HVLB_SEL_DQ2,
  HVLB_SEL_DQ3,
  HVLB_SEL_DQ4,
  HVLB_RES1,
  HVLB_RES2,
  HVLB_RES3,
  HVLB_RES4,
  HVLB_SEL_AQ1,
  HVLB_SEL_AQ2,
  HVLB_SEL_AQ3,
  HVLB_SEL_AQ4,
  HVLB_RES5,
  HVLB_RES6,
  HVLB_RES7,
  HVLB_RES8,
  HVLB_SEL_S1,
  HVLB_SEL_S2,
  HVLB_SEL_S3,
  HVLB_SEL_S4,
  HVLB_RES9,
  HVLB_RES10,
  HVLB_RES11,
  HVLB_RES12,
  HVLB_SEL_AS1,
  HVLB_SEL_AS2,
  HVLB_SEL_AS3,
  HVLB_SEL_AS4,
  HVLB_RES13,
  HVLB_RES14,
  HVLB_RES15,
  HVLB_RES16,
  HVLB_SEL_RB1,
  HVLB_RES18,
  HVLB_RES19,
  HVLB_RES20,
  HVLB_RES21,
  HVLB_RES22,
  HVLB_RES23,
  HVLB_RES24,
  HVLB_SEL_DZ1,
  HVLB_SEL_DZ2,
  HVLB_SEL_DZ3,
  HVLB_SEL_DZ4,
  HVLB_SEL_DZJ1,
  HVLB_SEL_DZJ2,
  HVLB_SEL_DZJ3,
  HVLB_SEL_DZJ4,
  HVLB_RES25,
  HVLB_RES26,
  HVLB_RES27,
  HVLB_RES28,
  HVLB_RES29,
  HVLB_RES30,
  HVLB_RES31,
  HVLB_RES32,
  HVLB_SEL_12DM1A,
  HVLB_SEL_34DM1A,
  HVLB_SEL_56DM1A,
  HVLB_SEL_78DM1A,
  HVLB_SEL_12DL1A,
  HVLB_SEL_34DL1A,
  HVLB_SEL_56DL1A,
  HVLB_SEL_78DL1A,
  HVLB_SEL_12DM2A,
  HVLB_SEL_34DM2A,
  HVLB_SEL_56DM2A,
  HVLB_SEL_78DM2A,
  HVLB_SEL_12DL2A,
  HVLB_SEL_34DL2A,
  HVLB_SEL_56DL2A,
  HVLB_SEL_78DL2A,
  HVLB_SEL_12DM3A,
  HVLB_SEL_34DM3A,
  HVLB_SEL_56DM3A,
  HVLB_SEL_78DM3A,
  HVLB_SEL_12DL3A,
  HVLB_SEL_34DL3A,
  HVLB_SEL_56DL3A,
  HVLB_SEL_78DL3A,
  HVLB_SEL_12DM4A,
  HVLB_SEL_34DM4A,
  HVLB_SEL_56DM4A,
  HVLB_SEL_78DM4A,
  HVLB_SEL_12DL4A,
  HVLB_SEL_34DL4A,
  HVLB_SEL_56DL4A,
  HVLB_SEL_78DL4A,
  HVLB_SEL_12AM1A,
  HVLB_SEL_34AM1A,
  HVLB_SEL_56AM1A,
  HVLB_SEL_78AM1A,
  HVLB_SEL_12AL1A,
  HVLB_SEL_34AL1A,
  HVLB_SEL_56AL1A,
  HVLB_SEL_78AL1A,
  HVLB_SEL_12AM2A,
  HVLB_SEL_34AM2A,
  HVLB_SEL_56AM2A,
  HVLB_SEL_78AM2A,
  HVLB_SEL_12AL2A,
  HVLB_SEL_34AL2A,
  HVLB_SEL_56AL2A,
  HVLB_SEL_78AL2A,
  HVLB_SEL_12AM3A,
  HVLB_SEL_34AM3A,
  HVLB_SEL_56AM3A,
  HVLB_SEL_78AM3A,
  HVLB_SEL_12AL3A,
  HVLB_SEL_34AL3A,
  HVLB_SEL_56AL3A,
  HVLB_SEL_78AL3A,
  HVLB_SEL_12AM4A,
  HVLB_SEL_34AM4A,
  HVLB_SEL_56AM4A,
  HVLB_SEL_78AM4A,
  HVLB_SEL_12AL4A,
  HVLB_SEL_34AL4A,
  HVLB_SEL_56AL4A,
  HVLB_SEL_78AL4A,
  HVLB_SEL_12DM1B,
  HVLB_SEL_34DM1B,
  HVLB_SEL_56DM1B,
  HVLB_SEL_78DM1B,
  HVLB_SEL_12DL1B,
  HVLB_SEL_34DL1B,
  HVLB_SEL_56DL1B,
  HVLB_SEL_78DL1B,
  HVLB_SEL_12DM2B,
  HVLB_SEL_34DM2B,
  HVLB_SEL_56DM2B,
  HVLB_SEL_78DM2B,
  HVLB_SEL_12DL2B,
  HVLB_SEL_34DL2B,
  HVLB_SEL_56DL2B,
  HVLB_SEL_78DL2B,
  HVLB_SEL_12DM3B,
  HVLB_SEL_34DM3B,
  HVLB_SEL_56DM3B,
  HVLB_SEL_78DM3B,
  HVLB_SEL_12DL3B,
  HVLB_SEL_34DL3B,
  HVLB_SEL_56DL3B,
  HVLB_SEL_78DL3B,
  HVLB_SEL_12DM4B,
  HVLB_SEL_34DM4B,
  HVLB_SEL_56DM4B,
  HVLB_SEL_78DM4B,
  HVLB_SEL_12DL4B,
  HVLB_SEL_34DL4B,
  HVLB_SEL_56DL4B,
  HVLB_SEL_78DL4B,
  HVLB_SEL_12AM1B,
  HVLB_SEL_34AM1B,
  HVLB_SEL_56AM1B,
  HVLB_SEL_78AM1B,
  HVLB_SEL_12AL1B,
  HVLB_SEL_34AL1B,
  HVLB_SEL_56AL1B,
  HVLB_SEL_78AL1B,
  HVLB_SEL_12AM2B,
  HVLB_SEL_34AM2B,
  HVLB_SEL_56AM2B,
  HVLB_SEL_78AM2B,
  HVLB_SEL_12AL2B,
  HVLB_SEL_34AL2B,
  HVLB_SEL_56AL2B,
  HVLB_SEL_78AL2B,
  HVLB_SEL_12AM3B,
  HVLB_SEL_34AM3B,
  HVLB_SEL_56AM3B,
  HVLB_SEL_78AM3B,
  HVLB_SEL_12AL3B,
  HVLB_SEL_34AL3B,
  HVLB_SEL_56AL3B,
  HVLB_SEL_78AL3B,
  HVLB_SEL_12AM4B,
  HVLB_SEL_34AM4B,
  HVLB_SEL_56AM4B,
  HVLB_SEL_78AM4B,
  HVLB_SEL_12AL4B,
  HVLB_SEL_34AL4B,
  HVLB_SEL_56AL4B,
  HVLB_SEL_78AL4B,
  HVLB_SWITCHES_END
};

//////////////////////////////////////////////////////////////////////

enum HCLB_SWITCHES
{
  HCLB_CHIP_SEL_A = 0,
  HCLB_SEL_CM,
  HCLB_SEL_CRB1,
  HCLB_SEL_V5,
  HCLB_SEL_V6,
  HCLB_SEL_V7,
  HCLB_SEL_V8,
  HCLB_RESERVE1,
  HCLB_SEL_D1,
  HCLB_SEL_D2,
  HCLB_SEL_D3,
  HCLB_SEL_DZA,
  HCLB_SEL_A1,
  HCLB_SEL_A2,
  HCLB_SEL_A3,
  HCLB_RESERVE2,
  HCLB_SEL_BDMA,
  HCLB_SEL_BDMB,
  HCLB_SEL_BDMC,
  HCLB_SEL_BDMD,
  HCLB_SEL_BDME,
  HCLB_SEL_BDMF,
  HCLB_SEL_BDMG,
  HCLB_SEL_BDMH,
  HCLB_SEL_BDLA,
  HCLB_SEL_BDLB,
  HCLB_SEL_BDLC,
  HCLB_SEL_BDLD,
  HCLB_SEL_BDLE,
  HCLB_SEL_BDLF,
  HCLB_SEL_BDLG,
  HCLB_SEL_BDLH,
  HCLB_SEL_BAMA,
  HCLB_SEL_BAMB,
  HCLB_SEL_BAMC,
  HCLB_SEL_BAMD,
  HCLB_SEL_BAME,
  HCLB_SEL_BAMF,
  HCLB_SEL_BAMG,
  HCLB_SEL_BAMH,
  HCLB_SEL_BALA,
  HCLB_SEL_BALB,
  HCLB_SEL_BALC,
  HCLB_SEL_BALD,
  HCLB_SEL_BALE,
  HCLB_SEL_BALF,
  HCLB_SEL_BALG,
  HCLB_SEL_BALH,
  HCLB_FRC_DZA_5_6,
  HCLB_FRC_DZA_9_10,
  HCLB_FRC_DZA_37_38,
  HCLB_FRC_DZA_41_42,
  HCLB_FRC_DZB_5_6,
  HCLB_FRC_DZB_9_10,
  HCLB_FRC_DZB_37_38,
  HCLB_FRC_DZB_41_42,
  HCLB_MEAS_DZA_5_6,
  HCLB_MEAS_DZA_9_10,
  HCLB_MEAS_DZA_37_38,
  HCLB_MEAS_DZA_41_42,
  HCLB_MEAS_DZB_5_6,
  HCLB_MEAS_DZB_9_10,
  HCLB_MEAS_DZB_37_38,
  HCLB_MEAS_DZB_41_42,
  HCLB_SEL_BP_5_6,
  HCLB_SEL_BP_9_10,
  HCLB_SEL_BP_37_38,
  HCLB_SEL_BP_41_42,
  HCLB_SEL_GND_5_6,
  HCLB_SEL_GND_9_10,
  HCLB_SEL_GND_37_38,
  HCLB_SEL_GND_41_42,
  HCLB_RESERVE3,
  HCLB_RESERVE4,
  HCLB_RESERVE5,
  HCLB_RESERVE6,
  HCLB_RESERVE7,
  HCLB_RESERVE8,
  HCLB_RESERVE9,
  HCLB_RESERVE10,
  HCLB_RESERVE11,
  HCLB_RESERVE12,
  HCLB_RESERVE13,
  HCLB_RESERVE14,
  HCLB_RESERVE15,
  HCLB_RESERVE16,
  HCLB_RESERVE17,
  HCLB_RESERVE18,
  HCLB_RESERVE19,
  HCLB_RESERVE20,
  HCLB_RESERVE21,
  HCLB_RESERVE22,
  HCLB_RESERVE23,
  HCLB_RESERVE24,
  HCLB_RESERVE25,
  HCLB_RESERVE26,
  HCLB_RESERVE27,
  HCLB_RESERVE28,
  HCLB_RESERVE29,
  HCLB_RESERVE30,
  HCLB_RESERVE31,
  HCLB_RESERVE32,
  HCLB_RESERVE33,
  HCLB_RESERVE34,
  HCLB_RESERVE35,
  HCLB_RESERVE36,
  HCLB_RESERVE37,
  HCLB_RESERVE38,
  HCLB_RESERVE39,
  HCLB_RESERVE40,
  HCLB_RESERVE41,
  HCLB_RESERVE42,
  HCLB_RESERVE43,
  HCLB_RESERVE44,
  HCLB_RESERVE45,
  HCLB_RESERVE46,
  HCLB_RESERVE47,
  HCLB_RESERVE48,
  HCLB_RESERVE49,
  HCLB_RESERVE50,
  HCLB_RESERVE51,
  HCLB_RESERVE52,
  HCLB_RESERVE53,
  HCLB_RESERVE54,
  HCLB_RESERVE55,
  HCLB_RESERVE56,
  HCLB_RESERVE57,
  HCLB_RESERVE58,
  HCLB_SWITCHES_END
};

//////////////////////////////////////////////////////////////////////
// Iterators for the HVLB_SWITCHES and HCLB_SWITCHES enum types

inline HVLB_SWITCHES &operator++(HVLB_SWITCHES &val, int) { return val = HVLB_SWITCHES(val+1); };
inline HCLB_SWITCHES &operator++(HCLB_SWITCHES &val, int) { return val = HCLB_SWITCHES(val+1); };

//////////////////////////////////////////////////////////////////////
// See LbSupport.cpp for loadboard part numbers and descriptions
//
// Each enum is assigned a value so that the old enum values do not change
// even if a new enum is inserted in the middle.
// These values match the 4-digit field of the part number for debugging.
// (e.g. 76 = "974-0076")
// Sorted by enum value (attempt to fix the totalview "out of range" message)

//////////////////////////////////////////////////////////////////////
// X-series digital DUT IO Tests: (DDP, PECFX, PECHV, PECHS, PECFX2).
//
// All X-series digital boards have 16 pins each, except PECFX2 (32 pins).
// The LB_EX_TPCAL3 loadboard and all UILB loadboards support PECFX2.
//
// All UILB loadboards, and all of the digital CAL or TPCAL loadboards
// hard-wire digital pins together in groups of 16 pins.
//
// The LB_DX_AC_CAL, LB_CX_HVDP, LB_EX_AC_CAL loadboard, and all UILB loadboards
// (via their chicklets), have isolated groups of 16,
// with no additional switches or relays to connect them.
//
// The LB_EX_TPCAL2 and LB_EX_TPCAL3 loadboards
// have relay trees to route each group of 16
// into a common measurement circuit.
// 
// The LB_EX_TPCAL3 loadboard has 2 separate groups of 16 per slot
// plus 1 additional group of 16 for each PECHS specialty connector.
// PECFX2 uses both groups of 16 (2 * 16 * 32 slots = 1024 channels).
// PECFX/PECHV use only the first group of 16 (1 * 16 * 32 = 512 channels).
// PECHS uses the specialty connectors (1 * 16 * 16 connectors = 256 channels).
// The relay tree is larger but similar in function to LB_EX_TPCAL2.
//
// The LB_DPC_AC_CAL loadboard has switches which
// are always (supposed to be) set to connect all groups together,
// plus a relay to short the combined signal to ground.
//
// The LB_CX_TPCAL2 loadboard is used only on Mx20c with PECFX/PECHV.
// It has relays to route each group of 16 to a common measurement circuit. 
//
// There is NO CX_TPCAL loadboard for 32-channel PECFX2 on Mx20c
//
// ??
// Connect_ck does not use the relay trees.
// The relay tree is kept open to prevent measurement interference.
//
// ??
// Connect_ck tests connectivity using the hard-wired groups of 16,
// testing 1 channel at a time while holding the other 15 channels constant.
//
// ??
// A similar measurement technique is used for all PEC types,
// and they have the same values, limits, and test ID's.
// This allows examinator to combine statistics for all digital pins.
// ??
//
// ??
// See functions XXX, and YYY for details.
//
// ??
// The Instrument-to-Loadboard path (and relay) resistance is measured
// on some PEC types, but the path resistances differ based on head type
// (DX/CX/LX/MX/EX), and cannot be combined statistically.
// Path resistance testID's are intentionally changed based on head type,
// to avoid analysis headaches.
// ??
// Should we do path resistance checks on all PEC types?
// ??
// Should we move, delete or keep the existing path resistance checks?
// ??
////////////////////////////////////////////////////////////////////////////
// X-Series Power and DC DUT IO Tests: (PPVI, FCS, OVI, VI16, VI16B, HCOVI, QFVI, HVVI).
//
// All UILB boards support OVI, VI16, VI16B, HCOVI, HVVI, QFVI, PPVI instrument DUT IO Tests
//
// LB_CX_PPVI supports PPVI instruments DUT IO test only since it is missing the specialty
// FCS connectors used in LB_CX_FCSPPVI and LB_EX_FCS.
//
// LB_CX_FCSPPVI, supports both PPVI and FCS with two 5x14 specialty connectors for FCS DUT IO.
// See sheet 9 of schematic 912-1021.  
// To enable FCS: MUX_D0 must be set 'high' and set to 'low' to disable FCS.  
// To enable PPVI: MUX_D0* must be set 'high' and set to 'low' do diable PPVI.
//
// LB_EX_FCS, supports FCS with four 5x14 specialty connectors.  See sheet 11 & 13
// of schematic 912-1043.  Does not support PPVI DUT IO, this is done with the PPVI  
// chicklet (956-0289) and the square LB_EX_UILB or LB_EX_UILBII
// 
//////////////////////////////////////////////////////////////////////
// X-Series RF DUT IO Test
//
// The RF DUT IO test requires either the RF Auto Cal Loadboard or the RFMSP loadboard.
//
// For EX/MX systems compatible loadboards are:
//	RF Auto Calibration loadboard (974-1173) which requires a USB cable between the loadboard
//		and the workstation as well as running CentOS 4.6.
//	RFMSP loadboard (974-1035)
//
// For the CX (MX20c?) systems compatible loadboards are:
//	RFMSP loadboard (974-0210)	
// There is no Auto Cal Loadboard for the CX system.
//
// DUT IO Test is done by sourcing from one RF port while measuring from another.  This is done in
// sequence and in groups of two; Port 1 to Port 2, Port 3 to Port 4, and so on.  It should be noted that
// the RF ports are shorted together on the loadboard (port 1 to port2, 3 to 4 etc.).  
//
//////////////////////////////////////////////////////////////////////
//
// RF loadboards:
//   The RF loadboards each have an enum, but
//   RF (Rf16Lib) does not use DcvLoadboardClass::AskForLoadboard().
//   Rf16Lib does use the descriptions in LbSupport.cpp.
//
//////////////////////////////////////////////////////////////////////
// There is no code which depends on the actual enum value,
// however they need to be unique,
// for DcvLoadboardFeatures::getDescription(enum)
//
// Unless otherwise noted, eeprom part numbers are as "974-%04d",
// e.g. for LB_DX_DC_UILB (enum 76), part number is 974-0076
//
enum LB_TYPE {
  LB_NONE             =     0,
  LB_DX_DC_UILB       =    76,
  LB_DX_AC_CAL        =    85,
  LB_DPC_AC_CAL       =   219,
  LB_CX_ILB           =   223,
  LB_DPC_CHAN_JMP     =   246,
  LB_CX_PPVI          =   247,
  LB_CX_HVDP          =   248,
  LB_DPC_DRIVE_PV     =   272,
  LB_AMX_DC_ILB       =   282,
  LB_EX_AC_CAL        =   295,
  LB_EX_UILB          =   296,
  TB_CENTAUR_ADAPT1   =  1013, // Original adapter (no eeprom)
  LB_CENTAUR_CAGE0    =  1015,
  LB_CENTAUR_CAGE1    =  1016,
  LB_EX_TPCAL2        =  1017,
  LB_EX_FVLB          =  1018,
  LB_CX_FCSPPVI       =  1021,
  LB_EX_TPCAL         =  1029,
  LB_EX_FCS           =  1043,
  LB_CX_TPCAL2        =  1058,
  LB_CX_UILB          =  1064,
  LB_EX_TPCAL3        =  1071,
  LB_EX_FVLB2         =  1075, // like FVLB (1018), but also supports FX2 & HS pins
  TB_CENTAUR_ADAPT2   =  1112, // 2008 redesign (eprom has main/aux switch)
  LB_DCTM_HVLB        =  1155,
  LB_DCTM_HCLB        =  1197,
  LB_EX_UILBII        =  1164,
  LB_ASLX_UILB        =  1275,
  LB_ASLX_UCLB        =  1276,
  LB_ASLX_AC_CAL      =  1284,
  LB_UILB_DI          =  1822,

  // MBI (what is MBI?) transition board 
  // also uses part number 974-1147 as a subassembly
  TB_MBI              = 8580606, // schematic is 912-1147

  // PPI (what is PPI?) transition board 
  TB_PPI              = 8581137, // schematic is 810-3046

  TB_EXHF             = 3230, // EX-HF Adapter
  TB_EX2RASP          = 1047, // EX2RASP Adapter
  TB_EX2BAPS          = 1048, // EX2BAPS Adapter
  TB_USR1             = 1049, // USR1 Adapter
  TB_USR2             = 1050, // USR2 Adapter
  TB_USR3             = 1051, // USR3 Adapter
  TB_USR4             = 1052, // USR4 Adapter
  TB_USR5             = 1053, // USR5 Adapter
  TB_USR6             = 1054, // USR6 Adapter
  TB_USR7             = 1055, // USR7 Adapter
  TB_USR8             = 1056, // USR8 Adapter

  // RF Loadboards for the CX

  LB_CX_RF_SRC        = 974020900, // Part number 974-0209-00
  LB_CX_RF_SRCNF      = 974020901, // Part number 974-0209-01
  LB_CX_RF_THRU       = 9740210,
  LB_CX_RF_10DB       = 9741007,
  LB_CX_RF_AUXMSR     = 9740211,
  LB_CX_RF_CPLR       = 9740212,
  LB_CX_RF_OPEN       = 9740213,
  LB_CX_RF_SHORT      = 9740214,
  LB_CX_RF_LOAD       = 9740215,

  // RF Loadboards for the EX

  LB_EX_RF_SRCNF      = 9741034, // Requires TB_CENTAUR_ADAPT2?
  LB_EX_RF_THRU       = 9741035,
  LB_EX_RF_10DB       = 9741039, // Requires TB_CENTAUR_ADAPT2?
  LB_EX_RF_OPEN       = 9741036,
  LB_EX_RF_SHORT      = 9741037,
  LB_EX_RF_LOAD       = 9741038,
  LB_EX_RF_AUTO       = 9741173,
  LB_DMD_NIGHTHAWK    = 9741553,
  LB_DMDX_NIGHTHAWK   = 9741554,
  LB_EX_DRAGONRF_AUTOCAL   = 9791311,
  LB_EX_DRAGONRF_HMMCAL    = 9791629,
  LB_DMDX_DRAGONRF_AUTOCAL = 9791365,
  LB_EX_PORTEXP_AUTOCAL    = 9792030,

	LB_DMDX_CARDINAL_SRC_AND_NOISE_CAL  = 974172300,
	LB_DMDX_CARDINAL_THRU_1_0DB         = 974172310,
	LB_DMDX_CARDINAL_RFSTD_A_OPEN       = 974172320,
	LB_DMDX_CARDINAL_RFSTD_B_SHORT      = 974172330,
	LB_DMDX_CARDINAL_RFSTD_C_50OHM      = 974172340,
	LB_DMDX_CARDINAL_RFSTD_D_75OHM      = 974172350,
	LB_DMDX_CARDINAL_THRU_ATTEN_1_10DB  = 974172360,
	LB_DMDX_CARDINAL_THRU_2_0DB         = 974172370,
	LB_DMDX_CARDINAL_THRU_ATTEN_2_10DB  = 974172380,

  // RF loadboards used with the MBI transistion board
  // The enum (8581253) is the part number (858-1253) without the "-"
  // The remaining enum's should be changed if we find out the real part numbers
  // I think one of these should be 8581280 ("858-1280")
  LB_MBI_RF_SRCNF     =   20002,
  LB_MBI_RF_THRU      =   20003,
  LB_MBI_RF_10DB      =   20004,
  LB_MBI_RF_OPEN      = 8581253,
  LB_MBI_RF_SHORT     = 8581252,
  LB_MBI_RF_LOAD      =   20009,

  // These loadboards are used with the PPI transistion board
  LB_PPI_RF_SRCNF     = 8653047,
  LB_PPI_RF_THRU      = 8653048,
  // If the LB exists, this enum should be changed to match the part number
  LB_PPI_RF_10DB      =   30004,
  LB_PPI_RF_OPEN      = 8653049,
  LB_PPI_RF_SHORT     = 8653050,
  LB_PPI_RF_LOAD      = 8653051,


  // RF Loadboards for the RX
  // (is it possible to put RF on a DX?)
  // The enum's should be changed if the loadboards actually exist
  LB_DX_RF_SRC        =   40001,
  LB_DX_RF_THRU       =   40003,
  LB_DX_RF_OPEN       =   40007,
  LB_DX_RF_SHORT      =   40008,
  LB_DX_RF_LOAD       =   40009,

  // These loadboards are used with the Centaur transistion board
  // The enum (9741130) is the part number (974-1130) without the "-"
  LB_CENTAUR_RF_SRCNF = 9741130,
  LB_CENTAUR_RF_THRU  = 9741131,
  LB_CENTAUR_RF_10DB  = 9741135,

  // RF Loadboards for the RX
  // The enum (9740276) is the part number (974-0276) without the "-"
  LB_RX_RF_SRCNF      = 9740276,
  LB_RX_RF_THRU       = 9740277,
  LB_RX_RF_OPEN       = 9740278,
  LB_RX_RF_SHORT      = 9740279,
  LB_RX_RF_LOAD       = 9740280,

  LB_FOREIGN          = 99999
};

#define TB_UNKNOWN     LB_FOREIGN

typedef enum LB_TYPE TB_TYPE;

//////////////////////////////////////////////////////////////////////
// See LbSupport.cpp for full chicklet part numbers and descriptions
//
// Values match the 4-digit field of the part number for debugging.
// (e.g. 123 = "956-0123")

enum CHICKLET_TYPE {
  CHICKLET_SBA       =   290,
  CHICKLET_OVI       =   284,
  CHICKLET_DSP       =   287,
  CHICKLET_PPVI      =   289,
  CHICKLET_DSQ       =   291,
  CHICKLET_PEC       = 29200, // 956-0292-00 : 16 pins
  CHICKLET_PECHD     = 29201, // 956-0292-01 : 32 pins
  CHICKLET_QTMU      =  1067,
  CHICKLET_QFVI      =  1105,
  CHICKLET_DCTM      =  1174,
  CHICKLET_TMBD1     =  1022,
  CHICKLET_TMBD3     =  1122,
  CHICKLET_ASLMUX    =  1338, // 974-1338 (ASLX)
  CHICKLET_PRO_DIG   =  1343,
  CHICKLET_XVI_OVI   =  1344,
  CHICKLET_DVI       =  1345,  
  CHICKLET_TMU       =  1347,
  CHICKLET_PVI       =  1348,
  CHICKLET_DOAL      =  1349,
  CHICKLET_ACS       =  1350,
  CHICKLET_DDD       =  1351,
  CHICKLET_DCC       =  1352,
  CHICKLET_CPRB      =  1358,
  CHICKLET_PADPS1    =  1657,

  CHICKLET_NONE      =     0,
  CHICKLET_UNKNOWN   = 10000
};

//////////////////////////////////////////////////////////////////////
// DSP-related
enum LB_POLE {LB_POLE_POS, LB_POLE_NEG};

bool isFingerBoardOK(int slot, const char* fingerBoardName);

void LbSupportDspSlotEnable(UINT slot);

void LbSupportDspSlotDisable(void);


//////////////////////////////////////////////////////////////////////

// Mx20c-specific functions to convert slot numbers CX <-> Mx20c
int MX20CSlotToCXSlot(int backplane_slot);
int CXSlotToMX20CSlot(int loadboard_slot);

// Generic function to lookup the Loadboard slot number (any x-series)
int instrumentSlotToLbSlot(UINT backplane_slot);

// Generic function to compute Standard Devision, aka STDEV or sigma.
void ComputeMeanAndStddev(double *samples, signed int numSamples, double *mean, double *stdDev);

// Generic function for Simple linear regression.
// Commonly used to compute gain and offset
void ComputeLinearRegression(const double *x_array, const double *y_array, const int num_xy, double *slope, double *offset);

// Generic function to print EEprom information to the DataViewer.
// Prints in consistent format for all diags, including SysInventory
// Used for Instruments only (not loadboards).
// Use LogLoadboardEEprom() to print loadboard eeprom's.
// Note: Slot -1 does not print the slot number
void LbLogHeader(signed int slot, const char *name, const StiFlashHeader &eeprom);

// Overload: Typical prefix is "Loadboard", "Adapter", or "Detected"
void LogLoadboardEEprom(const char *prefix, LB_TYPE whichLb, const StiFlashHeader *eeprom);


#ifdef WIN32
// Similar to printSlotSet() but adds a prefix "J" on each number,
// e.g. "J1-J5,J7-J9"
void printJSlotSet( set<int> &theSet);
#endif /* WIN32 */

//////////////////////////////////////////////////////////////////////
// class DcvLoadboardList
// Generic (ordered) list of LB_TYPE

class DcvLoadboardList : public list<LB_TYPE>
{
public:
	// DcvLoadboardList::isOnList();
	// Is the loadboard on the list?
	bool  isOnList(LB_TYPE lbType);

	// Is it the first loadboard on the list?
	bool  isFirst(LB_TYPE lbType);

public:
	// DcvLoadboardList::AddLoadboard();
	// Add one loadboard to the list, avoiding duplication
	void  AddLoadboard(LB_TYPE lbType);
};


////////////////////////////////////////////////////////////
//  DcvLoadboardFeatures Class
//
//  Provides system, instrument, and chicklet compatibility information about any loadboard
//  as well as initialization information such as if the loadboard has power monitors,
//  if the loadboard is a chicklet-style board, the bit pattern to control the power
//  monitor using LUTs, and setting the correct ovi channels according to what loadboard is on.  
//  The class DcvLoadboardInterface, uses this initialization information to
//  initialize the current loadboard installed and connect check and checkers use the
//  compatibility information. 

class DcvLoadboardFeatures
{
private:
	// Static pointer to one and only one instance of this object(=singleton)

	static DcvLoadboardFeatures* m_singleton;

private:
	// Lookup tables (empty except in the singleton).
	map<LB_TYPE, string>         m_TypeToPartNum;      // for getPartNum()
	map<LB_TYPE, string>         m_TypeToDescription;  // for getDescription()
	map<string, LB_TYPE>         m_PartNumToType;      // for getType()
	map<LB_TYPE, unsigned int>   m_MinimumRev;         // for GetMinimumRev()
	map<LB_TYPE, list<IO_BIT> >  m_PowerMonitorIoBits; // for GetPowerMonitorControls()
	map<std::string, set<LB_TYPE> > m_SysTypeToLbType; // for IsSystemCompatible()
	set<LB_TYPE>                 m_ChickletStyle;      // for IsChickletStyle()
	map<LB_TYPE, int>            m_ChickletSlotsPerCage; // for GetChickletSlotsPerCage()
	map<LB_TYPE, SINGLE_CAGE>    m_SingleCage;         // for GetCages()

private:
	// Adds the basic information (part number, description) about one LB_TYPE
	void AddLoadboard    (LB_TYPE type, string partnum, string descr, const std::string sysTypeName);

	// Each of these methods add one piece of information about a LB_TYPE
	void SetPartNumber   (LB_TYPE type, string partnum);
	void SetDescription  (LB_TYPE type, string descr);
	void SetMinRevision  (LB_TYPE type, unsigned int  minRevision);
	void SetSysCompatible(LB_TYPE type, const std::string sysTypeName);
	void SetCage         (LB_TYPE type, SINGLE_CAGE cage);
	void SetChickletSlotsPerCage(LB_TYPE lbType, int slotCount);

	// Create an entry in the lookup table
	// with the IO_BITs in "chicklet zero" 
	// needed to control the power multiplexer.
	void SetPowerMonitorControls(LB_TYPE type, IO_BIT dat, IO_BIT clk, IO_BIT sel);

	// Create the lookup tables in the singleton.
	void CreateLookupTables();

public:
	// The call to create() allocates and initializes the singleton.
	// Subsequent calls return a pointer to the singleton.

	static DcvLoadboardFeatures* create();

	// Lookup the description of the specified LB_TYPE enum value
	static string getDescription(LB_TYPE lbType);

	// Lookup the part number of the specified LB_TYPE enum value
	static string getPartNum    (LB_TYPE lbType);

	// Lookup the LB_TYPE enum value of the specified part number
	// and version.  First checks both (974-0999-01)
	// then tries just the partNum (974-0999).
	static LB_TYPE       getLbType     (string partNum, string version);

	// Lookup the minimum usable loadboard revision
	// Loadboards below this revision are completely unusable to any diag
	static unsigned int  getMinRevision (LB_TYPE lbType);


	// Query to check if the given loadboard is compatible with the given system.
	// Used in Connect Check to decide whether it needs that loadboard.

	static bool IsSystemCompatible(LB_TYPE lbType, const std::string sysTypeName);

	// Returns a pointer to an ordered list of DutIoloadboards
	// which are compatible with the specified system type.
	// The list is allocated and must be deleted by the caller
	static DcvLoadboardList *getSystemDutIoLoadboards(const std::string sysTypeName);

	// Check compatibility between an instrument slot and a loadboard
	// Used in Connect Check to decide whether it needs that loadboard.
	// Other checkers should query the currently-installed loadboard, instead:
	//   DcvLoadboardInterface::IsInstrumentCompatible(InstType, InstSlot);
	static bool IsInstrumentSlotCompatible(LB_TYPE lbType, TESTHEAD_SLOT_TYPE InstType, int InstSlot);

	// Query if the specified loadboard is a chicklet-style loadboard. 
	static bool IsChickletStyle(LB_TYPE lbType);

	// Query if the specified loadboard (or adapter) is Centaur-compatible
	static bool IsCentaur(LB_TYPE type);

	// Query the specified loadboard v.s. cage restrictions
	static void GetCages(LB_TYPE lbType, SINGLE_CAGE &firstCage, SINGLE_CAGE &lastCage);

	// Query the specified loadboard v.s. slots per cage
	static unsigned int GetChickletSlotsPerCage(LB_TYPE lbType);

	// Query if the specified loadboard has Power Monitors.
	bool HasPowerMonitors(LB_TYPE lbType);

	// Query which IO_BITs control the Power Monitor.
	// returns false if there are no IO_BITs
	bool GetPowerMonitorControls(LB_TYPE lbType, IO_BIT &dat, IO_BIT &clk, IO_BIT &sel);
	
}; // end DcvLoadboardFeatures Class


////////////////////////////////////////////////////////////
// DcvLoadboardInterface Class
//
// Interface to the loadboard (hardware) currently installed
// (singleton)

class DcvLoadboardInterface 
{
private:
	// singleton only:
	// Store the type of loadboard, and the type of the (Centaur) adapter
	// The CX_ILB loadboard has numeric revisions, such as 974-1064-06-01
	bool                 m_initialized;
	LB_TYPE              m_loadbrdType;
    int                  m_loadbrdRevision;
	StiFlashHeader       m_loadbrdEEprom;

	LB_TYPE              m_adapterType;
	StiFlashHeader       m_adapterEEprom;

	Chicklet             m_ChickletZero;
	Chicklet             m_Chicklet32;   // for Centaur Cage 1 loadboard, 974-1016

public:
	// The first time create is called, create a DcvLoadboardInterface object.
	// Thereafter, simply return a pointer to the already created object.

	static DcvLoadboardInterface* create(void);

	// Constructor
	DcvLoadboardInterface(); 

	// Destructor (empty to prevent erasing the singleton)
	~DcvLoadboardInterface();

	// DcvLoadboardInterface::Initialize()
	// Function to Initialize the loadboard.
	// Should be called every time new loadboard is installed.
	//   - reads the Loadboard eeprom,
	//   - reads the Centaur adapter eeprom (if any)
	//   - Turns off all loadboard circuits (see HvInactivate())
	//   - sets m_loadbrdType in the singleton
	//   - sets m_adapterType in the singleton
	static void Initialize(void);

	// Query if the loadboard (or adapter) is a Centaur
	static bool IsCentaur(void);

	// DcvLoadboardInterface::GetLoadboardType()
	// Returns the type of loadboard currently installed.
	// or the type of adapter (aka Transition Board = TB) currently installed.
	// The return is an enum value corresponding to a specific board.
	static LB_TYPE GetLoadboardType(void);
	static TB_TYPE GetAdapterType(void);

	// Get a pointer to the saved eeprom contents
	// (or in some cases, fake contents)
	static StiFlashHeader *GetLoadboardEEprom();
	static StiFlashHeader *GetAdapterEEprom();

	// Get a pointer to the loadboard-control "chicklet zero"
	static Chicklet       *GetChickletZero();

	// DcvLoadboardInterface::IsChickletStyle()
	// Query if the currently-installed loadboard is chicklet-style
	static bool IsChickletStyle(void);

#ifdef WIN32
	//Prints out all the chicklets available on the loadBoard.
	static void PrintChicklets(void);
#endif /* WIN32 */

    //Query to gain access to the member variable of the 
    //DcvLoadboardInterface class m_loadbrdRev
    static int GetRevision(void);

	// DcvLoadboardInterface::IsInstrumentCompatible(InstSlot)
	// Query used during checker Initialization
	// to determine if currently-installed loadboard is compatible 
	// with the specified instrument type.
	// (The currently-installed chicklet is not checked).
	//
	// Checkers call this before calling IsChickletCompatible().
	// If this methods returns false, the checker should skip the DutIO test.
	static bool IsInstrumentCompatible(int InstSlot);

	// DcvLoadboardInterface::IsChickletCompatible(InstSlot)
	// Query used by checker DutIO tests
	// to determine if currently-installed loadboard and chicklet
	// are compatible with the instrument in the specified slot.
	// If this function returns false, the DutIO test should fail
	// and skip the rest of the DutIO test.
	static bool IsChickletCompatible(int InstSlot);
#ifdef WIN32
	static bool IsHVChickletCompatible(int InstSlot); //VKamenet
#endif /* WIN32 */

	// DcvLoadboardInterface::CheckLoadboardCompatibility(&DcvLoadboardList)
	// Returns true if the installed loadboard is on the acceptableList
    static bool CheckLoadboardCompatibility(DcvLoadboardList &acceptableList);

	// DcvLoadboardInterface::AskForLoadboard(&DcvLoadboardList, bool, &bool)
	// Overload:
	// Interactively request orderly (v.s. random order) loadboard installation,
	// depending on the "orderedRequest" parameter.
	// (specifies the order but intentionally does not enforce it).
	static bool AskForLoadboard(DcvLoadboardList &acceptableList, bool orderedRequest, bool &isFirst);

	// DcvLoadboardInterface::AskForLoadboard(&DcvLoadboardList)
	// Overload:
	// Interactively request installation of any one of a list of loadboards.
	// Does not mention installation order in the prompt.
	static bool AskForLoadboard(DcvLoadboardList &acceptableList);

	// DcvLoadboardInterface::AskForLoadboard(LB_TYPE)
	// Overload:
	// Interactively request installation of a specific loadboard (or LB_NONE).
	static bool AskForLoadboard(LB_TYPE lbType);

private:
	// Called on the singleton only
	// Keeping this method private assures the loadboard
	// will be re-initialized after power is restored.

	// DcvLoadboardInterface::AskForDutSitePower()
	// Interactive request for Dut Site Power to be turned on.
	// return false if the operator fails to do so.
	//
	// Return values:
	//   false = Dut Site Power is off (or bus fault).
	//   true  = Dut Site Power is on
	//
	// The return value does not distinguish between 
	//   (a) No interruption in power, v.s.
	//   (b) the power was off but has been restored.
	//
	// However, case (b) has intentional side effects,
	// The side effects (if the power has been off) are:
	//   (1) calls the driver function which restores the hardware state
	//       of all instruments after a power cycle.
	//   (2) Clears the loadboard "m_initialized" member to false.
	//       so that the loadboard eeprom will be re-read,
	//       and the loadboard (relays, etc) will be re-initialized.
	bool AskForDutSitePower(void);

public:
	// Returns a pointer to an ordered list of DutIoloadboards
	// which are compatible with the specified system type,
	// and the installed Centaur Transition Board (if any).
	// The list is allocated and must be deleted by the caller
	static DcvLoadboardList *getSystemDutIoLoadboards();

	// Returns a pointer to an ordered list of DutIoloadboards
	// which are compatible with both the current system type
	// and the instrument in the specified slot.
	// The list is allocated and must be deleted by the caller
	static DcvLoadboardList *getDutIoLoadboards(int InstSlot);

	// DcvLoadboardInterface::HwInactivate()
	// Establish a known (inactive) loadboard hardware state.
	// This function is intended to be called at the start of each diag,
	// and again at the start of the DutIo test for each slot.
	static bool HwInactivate();

	// Connect the Force and Sense lines for channels 1 and 2
	// of OVI slot 2, 34, 66, or 98 to its chicklet.
	// Chicklet loadboards only.
	// Silently does nothing on non-chicklet loadboards.

	static void ConnectOviChicklet(int InstSlot, bool closed = true);
	static void DisconnectOviChicklet(void);

	// Close the relay (or FET) on the loadboard which connects the chicklet
	// Analog 3 and 4 signals to the backplane Analog 3 and 4 (via Ssba).
	// Silently does nothing on non-chicklet loadboards
	// Note the register bits and value to be writeen are loadboard-dependent.

	//Function to set what channels the calling instrument should use for 
	//Positive/Negative Markers Tests, Reference Tests, and PCLK Tests since each
	//loadboard may not have the same number of channel paths available.
	//For this function to work, each of the parameters must be delcared before 
	//calling even if the instrument does not use every channel.
	static void SetOVIchannels(	UINT* masterVIDut, 
					UINT* masterVIp, 
	 				UINT* masterVIn, 
					UINT* masterVIref, 
					UINT* PCLKchan);

	// These open/close overloads are loadboard-specific.
	// This avoids the complexity (= bugs) of class inheritance.
	// The functions print error messages and do nothing
	// if the enum type is inappropriate for the installed loadboard.
	static void close_switch(HVLB_SWITCHES switch_num);
	static void open_switch (HVLB_SWITCHES switch_num);
	static void close_switch(HCLB_SWITCHES switch_num);
	static void open_switch (HCLB_SWITCHES switch_num);


	// Select one of the Power Mux inputs
	static void SelectPowerMux(STEPREG inputNum);

	// Enable/Disable the High Voltage interlock (+-50V, +-65V)
	// (First introduced on ASLX)
	// true = HV on, false = off
	static void SetHvInterlock(bool enable);

	// Enable/Disable the Global Analog Ground offset.
	// Note: Global Ground offset is an ASL1000 concept, which also applies
	// to the ASLx. It is a single ground, shared by all ASL1000 instruments.
	// Compare this to the X-Series, which has individual offsets per slot.
	static void SetGroundOffsetEnable(bool enable);

private:

	// Static pointer to one and only instance of this object (=singleton)
	static DcvLoadboardInterface* m_currentLoadboard;

	// Initialize Power Mux (if any) to the disconnected state
	// and set the HV Interlock (ASLX only) to High Voltage "off"
	static void initializePowerControls();

	// Initialize Chicklets (if any) to the disconnected (inactive) state
	static void initializeChicklets();
		
}; // end class DcvLoadboardInterface 


////////////////////////////////////////////////////////////
//  DcvChickletFeatures Class
//
//  Provides chicklet v.s. instrument compatibility information
//
//  This class centralizes the instrument-specific information
//  which was formerly implemented in connect_ck,
//  so that the compatibility logic does not need to be copied
//  into every checker.

class DcvChickletFeatures
{
private:
	// Static pointer to one and only one instance of this object(=singleton)

	static DcvChickletFeatures* m_chickletFeatures;

private:
	// Lookup tables (empty except in the singleton).
	map<CHICKLET_TYPE, string>                   m_TypeToPartNum;      // for getPartNum()
	map<CHICKLET_TYPE, string>                   m_TypeToDescription;  // for getDescription()
	map<string, CHICKLET_TYPE>                   m_PartNumToType;      // for getType()
	map<TESTHEAD_SLOT_TYPE, set<CHICKLET_TYPE> > m_DutIoCompatible;    // for IsDutIOCompatible()
	map<TESTHEAD_SLOT_TYPE, set<CHICKLET_TYPE> > m_CalibCompatible;    // for IsCalibCompatible()

private:

	// Adds the basic information (part number, description) about one chicklet
	void AddChicklet     (CHICKLET_TYPE type, string partnum, string descr);

	// Each of these methods add one piece of information about a chicklet
	void SetPartNumber   (CHICKLET_TYPE type, string partnum);
	void SetDescription  (CHICKLET_TYPE type, string descr);

	// Singleton only: Mark the chicklet compatible
	// with the DutIO test (and connect_ck) for the specified instrument
	void SetDutIOCompatible(CHICKLET_TYPE type, TESTHEAD_SLOT_TYPE InstType);


	// Create the lookup tables in the singleton.
	void CreateLookupTables();

public:
	// The call to create() allocates and initializes the singleton.
	// Subsequent calls return a pointer to the singleton.

	static DcvChickletFeatures* create();

	// Lookup the description of the specified CHICKLET_TYPE enum value
	static string getDescription(CHICKLET_TYPE chickletType);

	// Lookup the part number of the specified CHICKLET_TYPE enum value
	static string getPartNum    (CHICKLET_TYPE chickletType);

	// Lookup the CHICKLET_TYPE enum value of the specified part number 
	// Used to identify a chicklet after reading the chicklet's eeprom
	static CHICKLET_TYPE getChickletType (StiFlashHeader &chickletEEprom);

	// Checks to see if the specified chicklet and instrument are compatible
	// Called by connect check (in asking for loadboard function).
	// Also used indirectly by checkers as part of IsSlotCompatible(int InstSlot);
	bool IsDutIOCompatible(TESTHEAD_SLOT_TYPE InstType, CHICKLET_TYPE chickletType);

	// Get the set of chicklets which are compatible with the specified instrument type
	set<CHICKLET_TYPE> &GetCompatibleChicklets(TESTHEAD_SLOT_TYPE InstType);

}; // end DcvChickletFeatures Class

#endif /* LB_SUPPORT_H */
