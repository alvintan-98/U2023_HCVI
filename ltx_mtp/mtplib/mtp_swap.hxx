//////////////////////////////////////////////////////////////////////
//             Copyright 2005, LTX Corporation, Westwood, MA
//
// Author: David Phu
// swap.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
#ifndef SWAP_HXX
#define SWAP_HXX

#include "include/tp.h"


// Prototypes for overloaded functions.
// These functions are used to swap data of different
// structures that are shared between the hardware
// TMs and enVision tools that use different endian formats
// Prototypes for vti data proccessing functions
void swap_data(DREC_H *input);
void swap_data(R_DREC_H *input); 
bool swap_m_drec(WORD *&data, LWORD typ);
bool swap_r_drec(WORD *&data, LWORD typ);
bool swap_drec(WORD *&data, LWORD typ);

// I/O related DINIT data
//
// Local Variables:
// c-file-style: "ltx"
// End:
//
#endif

