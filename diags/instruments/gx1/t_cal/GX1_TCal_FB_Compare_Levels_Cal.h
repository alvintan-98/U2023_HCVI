#pragma once
/*************************************************************************\
* (c) Copyright 2013-2014 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: GX1_TCal_FB_Comparator_Levels_Cal.h
//
// Purpose: Primarily a Levels Search function for use by GX1 Drive Alignment
// 		Calibration for calibrating the Comparator levels on the FB only "on the fly."
// 		for a given DAC level that is common to all FB nodes.
// 		(There is only one DAC on the FB.  However, each of the 12 nodes on the FB 
// 		has it's own Comparator.
// 		By doing this levels cal only "on the fly," 
// 		 - No cal levels are stored in a cal file nor in the FB's EEPROM. 
// 		 - We get the most accurate levels cal.
//
// History:
//	20131112 Sam Kirk   Created
//	Based on:
//   	/vobs/diags/instruments/gx1/t_cal/GX1_TCal_CompareBurstTimingSearch.h
//   	/vobs/diags/instruments/gx1/t_cal/GX1_TCal_DriveBurstTimingSearch.h
//   		for the fail counters code
//   as the levels search equivalent of that timing search.
//
//////////////////////////////////////////////////////////////////////////

//#include "utl_PinML.h"                            // for utl_IPinML
//#include "user/FloatVars.h"                       // for UTL::FloatS1D

//#define VTT_LSB_EXACT		(double) 112.9e-6	// Volts; Do *not* use the XDB file.
//#define VTT_OFFSET_EXACT	(double) 1.4		// Volts; must be added to the search results before returning

//*************************************************************************
// GX1_TCal_FB_Compare_Levels_Search()
//	Finds the hotzone per board using binary search across all comparators.
//	Then gets the per-node values using linear search.
//	The stimulus is a (calibrated) Vtt setting of the 16 instrument's channels
//	on each FB node.
//	The response is the resulting fail counter value on each node. 
//	The search is done across the Vtt 2 different ranges with 2 different
//	power modes for a total of 4 cases.
//
//	No pattern is required.  The DDSCLK alone (running at 12.5 MHz)
//	is used to trigger the FB's fail counters 4095 times.
//
// Parameters
//   - iPins     : in : pins to be searched
//   The hotzone is per board.
//   However, for levels, we could one for the entire test head, yes? TODO
//   I believe the drawback to this is if there's an error on one board in which case
//   we can skip that board but still do the others in the same run.
//
//   - FBC_Values :out: per-node Finger Board Comparator Levels,
//   				  4 for each of 12 FB nodes on each slot:
//   				[0] - High Speed, 1.5V swing 
//   				[1] - High Speed, 3.0V swing (used for phase adjustment) 
//   				[2] - High Voltage, 1.5V swing 
//   				[3] - High Voltage, 3.0V swing 
//   	The size of this S2D is [12 x nBoards] x [4].
//   	Every 16 channels gets the same set of 4 FBC levels offsets.
//   	Note: the range of the swing is always done starting at 0.0V.
//  
// 		- numOfPinsToGrpForParallel. This is the number of pins in a group that will run in parallel.
//           Valid numbers are: 192, 64, 48, 32, 16
//

