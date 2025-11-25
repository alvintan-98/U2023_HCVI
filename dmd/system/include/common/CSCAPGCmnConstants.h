#ifndef CSCAPGCMNCONSTANTS_H_HEADER_INCLUDED
#define CSCAPGCMNCONSTANTS_H_HEADER_INCLUDED

//**************************************************************
//
//  File: CSCAPGCmnConstants.h
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2006
//
//  Version:     1.1
//
//  Date:        04/08/2006
//
//  Author:      Monte Waite
//
//  Description: Various common compile-time constants used in the
//               APG Modules.
//
//--------------------------------------------------------------

struct CSCAPGCmnConstants
{
	enum
	{
		SymbolLen = 32,

		// APGSteering resource type base values - see "enum Res"
		// in CSCApgResLinkBase.h.
		//
		DataPinsBase  =  64,
		OutputPinsBase = 128,
		IOPinsBase    = 256,

		DGInMuxInJ      =  1,
		DGInMuxInK      =  2,
		DGInMuxCoinX    =  4,
		DGInMuxCoinY    =  8,
		DGInMuxFlexGate = 16,

		AddrGenM = 1,
		AddrGenN = 2,

		DataGenM = 1,
		DataGenN = 2,

		RT_SCR_M = 1,
		RT_SCR_N = 2,

		// These are bit settings that denote the three scramble RAMS.
		//
		ScrambleRamA = 0x1,
		ScrambleRamB = 0x2,
		ScrambleRamC = 0x4,

		// These are bit settings for "resource" in PG_SCRAM_TOPO_INMUX_SET.
		//
		TopoM     = 0x01,
		TopoN     = 0x02,
		Ag1ScramA = 0x04,
		Ag1ScramB = 0x08,
		Ag1ScramC = 0x10,
		Ag2ScramA = 0x20,
		Ag2ScramB = 0x40,
		Ag2ScramC = 0x80,

		// These are the bit settings for "resource" in PG_SCRAM_TOPO_OUTPUT_MUX_SET.
		// They are used in CSCAPGOutMuxTuple
		//
		OutMuxScramM = 0x01,
		OutMuxScramN = 0x02,
		OutMuxTopoM  = 0x04,
		OutMuxTopoN  = 0x08,
		OutMuxTopoO  = 0x10,
		OutMuxTopoP  = 0x20,

		// These are the two signal types represented by the "columns" in
		// the APGSteering block.  NOTE: these two values are used as
		// indexes in other parts of the code, DO NOT CHANGE THEIR VALUES!
		//
		MainSignalType = 0,
		AltSignalType  = 1
	};
};


#endif // CSCAPGCMNCONSTANTS_H_HEADER_INCLUDED
