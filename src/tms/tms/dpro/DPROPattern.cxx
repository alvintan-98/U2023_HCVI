//**************************************************************************
//
//             Copyright (C) LTX Corp. 1998.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: DPRO CPMEXT Pattern routines
//  History:     
//    12/3/98 EvB Created
//
//**************************************************************************

#include "DPROPattern.hxx"


// WriteCPM:
//   Routine for writing a single location of CPM memory.
//   (If control or data are -1, they will use the previous data for that part.)

void
WriteCPM(unsigned long addr, ev_DPRO_CPMControl control, int data) {
	// ** Warning: This function assumes a LOT of knowledge about CPM, if anything
	// **   changes it will doubtless need a major rewrite.
	
	// We don't need to write the upper CPM if control is undefined.
	if( control != NoChange ) {
		CPMEXT.Write(0, addr, LO_CPM( control, data ) );
	}

	if( control != NoChange && data != -1 ) {
		// Both are defined, set them
		CPMEXT.Write(1, addr, HI_CPM(control, data) );
	} else if( control == NoChange && data != -1 ) { 
		// Control is undefined and Data isn't... Or the data with the previous control
		CPMEXT.Write(1, addr, HI_CPM( CPM_CTRL( CPMEXT.Read(1, addr), 0 ), data ) );
	} else if( control != NoChange && data == -1 ) {
		// Control is defined and Data isn't... Or the control with the previous data
		CPMEXT.Write(1, addr, HI_CPM( control, CPM_DATA( CPMEXT.Read(1, addr), 0 ) ) );
	}
}

// MergeCPM:
//   Routine for merging a single location of CPM memory.
//   (If control or data are -1, they will use the previous data for that part.)

void
MergeCPM(unsigned long addr, ev_DPRO_CPMControl control, int data) {
	// Read the two halves
	unsigned long hi = CPMEXT.Read(1, addr);
	unsigned long lo = CPMEXT.Read(0, addr);

	// Extract the control and data
	int pdata = CPM_DATA(hi, lo);
	int pctrl = CPM_CTRL(hi, lo);

	// Merge if there's a change
	if( control != NoChange ) {
		pctrl |= control;
	}

	// Set the data if we have it
	if( data != NoChange ) {
		pdata = data;
	}

	// Re-write locations
	CPMEXT.Write(0, addr, LO_CPM( pctrl, pdata ) );
	CPMEXT.Write(1, addr, HI_CPM( pctrl, pdata ) );
}

void
FillPattern(unsigned long start, unsigned long len, ev_DPRO_CPMControl control, int data) {
	long unsigned end = start + len;

	if( end > CPMEXT.MemorySize() ) {
		// Make sure we don't run over our bounds
		len = CPMEXT.MemorySize() - start;
		end = start + len;
	}

	// Optimizations...
	if( control != NoChange && data != -1 ) {
		// Optimisation for fully defined data and control
		unsigned long upper = HI_CPM( control, data );
		unsigned long lower = LO_CPM( control, data );
		unsigned long *ptr = CPMEXT.Address(0, start), *end_ptr = ptr + end;
		
		while( ptr < end_ptr ) {
			*ptr++ = lower;
		}

		ptr = CPMEXT.Address(1, start);
		end_ptr = ptr + end;

		while( ptr < end_ptr ) {
			*ptr++ = upper;
		}
	} else if( control == NoChange && data == -1 ) {
		// Don't do anything, both portions are no change
	} else {
		// We have to do a write on each one since it's mix and match
		long unsigned iter;

		for(iter=start; iter < end; iter++) {
			WriteCPM(iter, control, data);
		}
	}
}

void
StuffPattern(unsigned long *locs, unsigned long len, ev_DPRO_CPMControl *control, int *data) {
	int size = CPMEXT.MemorySize();

	// Optimizations are neither worthwhile or possible
	while( len-- ) {
		if( *locs < size)
			WriteCPM( *locs++, *control++, *data++ );
	}
}

void
MergePattern(unsigned long *locs, unsigned long len, ev_DPRO_CPMControl *control, int *data) {
	int size = CPMEXT.MemorySize();

	// Optimizations are neither worthwhile or possible
	while( len-- ) {
		if( *locs < size)
			MergeCPM( *locs++, *control++, *data++ );
	}
}
 
int *
ReadPattern(int *block, unsigned long start, unsigned long len, boolean control) {
	int *ptr = block, *end_ptr = block + len;
	unsigned long addr = start;
	
	// Send back Control or Data based on the flag
	if( control == TRUE ) {
		while( ptr < end_ptr ) {
			*ptr++ = CPM_CTRL( CPMEXT.Read(1, addr), CPMEXT.Read(0, addr) );
			addr++;
		}
	} else {
		while( ptr < end_ptr ) {
			*ptr++ = CPM_DATA( CPMEXT.Read(1, addr), CPMEXT.Read(0, addr) );
			addr++;
		}
	}

	return block;
}
