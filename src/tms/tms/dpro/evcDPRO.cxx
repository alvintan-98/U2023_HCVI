#ifndef EVC_DPRO_CXX
#define EVC_DPRO_CXX
// The define EVC_DPRO_CXX must be present to inform the DPRO.cxx
// auto-generated code that we have been included

//**************************************************************************
//
//             Copyright (C) LTX Corp. 1998.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: Exception code for the DPRO board.
//  History:     
//    11/25/98 EvB Created
//
//**************************************************************************


// Address Controller Shift: 64k boundaries
#define ADDRCTRL_SHIFT 16
#define ADDRCTRL_HALFS  4
// Data Controller Shift: 64k boundaries
#define DATACTRL_SHIFT 16
// PATI Shift: 64k boundaries
#define PATI_SHIFT     16
 

unsigned long Instance = 0;
unsigned long DataControllerOffset = 0;
unsigned long AddressControllerOffset = 0;
unsigned long AddressControllerHalf = 0;

unsigned long *DPRODataCtrlAddress(int inst, unsigned long addr,
		unsigned long mask, int num, int shift) {
	return (unsigned long *)  ( (char*) addr + DataControllerOffset +
								( ( inst & mask ) << shift ) ); 		
}

const unsigned long CBANKSEL_Reg::Read(const evTestCh &inst) {
	return Instance;
}

unsigned long CBANKSEL_Reg::Write(const evTestCh &inst, const unsigned long data) {
	DataControllerOffset = data << DATACTRL_SHIFT;
	AddressControllerOffset = ( ( data >> 1 ) << ADDRCTRL_SHIFT );
	AddressControllerHalf = data & 0x00000001;
	return Instance = data;
}

#endif /* EVC_DPRO_CXX */
