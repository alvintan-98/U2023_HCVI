#ifndef DPRO_PATTERN_HXX
#define DPRO_PATTERN_HXX

//**************************************************************************
//
//             Copyright (C) LTX Corp. 1998.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: DPRO Pattern routines for CPMEXT
//  History:     
//    12/4/98 EvB Created
//
//**************************************************************************

#include <tms/DPRO_FunctionPackets.hxx>
#include "DPRO.hxx"

// Define macros to set and extract various portions of CPM Memory.
#define CPM_DATA(hi,lo)      ( hi & 0x0001FFFF ) 
#define CPM_CTRL(hi,lo)      ( ( ( hi & 0x00020000 ) << 1 ) | ( lo & 0x0003FFFF ) )

#define HI_CPM(ctrl,data) 	 ( ( ( ctrl & 0x00040000 ) >> 1 ) | ( data & 0x0001FFFF ) )
#define LO_CPM(ctrl,data) 	 ( ctrl & 0x0003FFFF )

// ReadCPMData & ReadCPMControl:
//   Basic routines for reading CPM Control and Data

int ReadCPMData(unsigned long addr);
ev_DPRO_CPMControl ReadCPMControl(unsigned long addr);

// WriteCPM:
//   Routine for writing a single location of CPM memory.
//   (If control or data are -1, they will use the previous data for that part.)

void WriteCPM(unsigned long addr, ev_DPRO_CPMControl control, int data);

// MergeCPM:
//   Routine for merging a single location of CPM memory (only merges the control portion).
//   (If control or data are -1, they will use the previous data for that part.)

void MergeCPM(unsigned long addr, ev_DPRO_CPMControl control, int data);

// FillPattern:
//   Routine to fill a consecutive block of memory with given CPM Control and Data.
//   (If control or data are -1, they will use the previous data for that part.)

void FillPattern(unsigned long start, unsigned long len, ev_DPRO_CPMControl control, int data);

// StuffPattern:
//   Routine for stuffing CPM Control and Data into a designated array of locations.
//   (If control or data are -1, they will use the previous data for that part.)

void StuffPattern(unsigned long *locs, unsigned long len, ev_DPRO_CPMControl *control, int *data);

// MergePattern:
//   Routine for stuffing CPM Control and Data into a designated array of locations.
//   (only merges the control portion)
//   (If control or data are -1, they will use the previous data for that part.)

void MergePattern(unsigned long *locs, unsigned long len, ev_DPRO_CPMControl *control, int *data);

// ReadPattern:
//   Routine for reading a contiguous block of CPM Data or control back from CPM.
//   Block is the pointer to a block of memory, which you must allocate, to which
//   the Data or control are to be read.  (If is_control is TRUE, it will read CPM
//   Control, otherwise CPM Data.)

int* ReadPattern(int *block, unsigned long start, unsigned long len, boolean is_control);

#endif /* DPRO_PATTERN_HXX */
