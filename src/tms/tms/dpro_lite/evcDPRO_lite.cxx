#ifndef EVC_DPRO_LITE_CXX
#define EVC_DPRO_LITE_CXX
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

// ****************** Addressing Scheme Registers and Code *****************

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

unsigned long *DPROAddrCtrlSingalAddress(int inst, unsigned long addr,
		unsigned long mask, int num, int shift) {
	num = num;          //added to remove compiler warning
	return (unsigned long *) ( (char*) addr + AddressControllerOffset +
		( ( inst & mask ) << shift ) );

}

unsigned long *DPROAddrCtrlDualAddress(int inst, unsigned long addr,
		unsigned long mask, int num, int shift) {
	num = num;          //added to remove compiler warning
	if( AddressControllerHalf )
		return (unsigned long *) ( (char*) addr + AddressControllerOffset +
			( ( ( inst & mask ) + num ) << shift ) );
	else
		return (unsigned long *) ( (char*) addr + AddressControllerOffset +
			( ( inst & mask ) << shift ) );

}

unsigned long *DPRODataCtrlAddress(int inst, unsigned long addr,
		unsigned long mask, int num, int shift) {
	num = num;          //added to remove compiler warning
	return (unsigned long *)  ( (char*) addr + DataControllerOffset +
								( ( inst & mask ) << shift ) ); 		
}

const unsigned long CBANKSEL_Reg::Read(const evTestCh &inst) {
	const evTestCh *tmp = &inst;
	return Instance;
}

unsigned long CBANKSEL_Reg::Write(const evTestCh &inst, const unsigned long data) {
	const evTestCh *tmp = &inst;   //added to remove compiler warning
	DataControllerOffset = data << DATACTRL_SHIFT;
	AddressControllerOffset = ( ( data >> 1 ) << ADDRCTRL_SHIFT );
	AddressControllerHalf = data & 0x00000001;
	return Instance = data;
}

// *********** Pseudo-registers to make banks work out intuitively ************

const unsigned long DMODESEL2_Reg::Read(const evTestCh &inst) {
	unsigned long val = AMODESEL.Read( 0 );

        const evTestCh *tmp = &inst;      //added to remove compiler warning
	// We can't use macros because they'd alter the protect bits etc.
	if( !AddressControllerHalf ) {
		// (MODE | NSITES) | DMAMM
		return ( val & 0x7F ) | ( ( val >> (20 - 10) ) & 0xC00 );
	} else {
		// MODE | (NSITES) | DMAMM
		return ( val & 0xF ) | ( ( val >> (10 - 4) ) & 0x70 ) |
			( ( val >> (22 - 10) ) & 0xC00 );
	}
}

unsigned long DMODESEL2_Reg::Write(const evTestCh &inst, const unsigned long data) {

        const evTestCh *tmp = &inst;      //added to remove compiler warning 

	// We can't use macros because they'd alter the protect bits etc.
	if( !AddressControllerHalf ) {
		// AMODESEL:  (MODE | NSITES) | DMAMM
		AMODESEL.Write( 0, ( data & 0x7F ) | ( ( data & 0xC00 ) << (20 - 10) ) );

		// DMODESEL1: (MODE | NSITES)
		DMODESEL1.Write( 0, data & 0x7F );
	} else {
		// AMODESEL:  MODE | NSITES | DMAMM
		AMODESEL.Write( 0, ( data & 0xF ) | ( ( data & 0x70 ) << (10 - 4) ) |
			( ( data & 0xC00 ) << (22 - 10) ) );

		// DMODESEL:  (MODE | NSITES)
		DMODESEL1.Write( 0, data & 0x7F );
	}
	return data;
}

const unsigned long DCAPWIDTH_Reg::Read(const evTestCh &inst) {
	const evTestCh *tmp = &inst;      //added to remove compiler warning
	return DCAPWIDTH.Read(0);
}

unsigned long DCAPWIDTH_Reg::Write(const evTestCh &inst, const unsigned long data) {
	const evTestCh *tmp = &inst;      //added to remove compiler warning
	ADEPEXPEN.Write( 0, ADEPEXPEN_DUTWIDTH_Set( data ) );
	DCAPWIDTHI.Write( 0, DCAPWIDTHI_WIDTH_Set( data ) );
	return data;
}

// ******************** Data Crosspoint Registers and Code ********************

// Using defines gives us a lot less overhead because they can be compile-time simplified
#define READ_XPT(NUM) \
	( ( ( DXPTP.Read( (NUM) / 2 ) >> ( ( (NUM) % 2 ) * 9 ) ) & 0x7F ) ^ 0x80 )

#define WRITE_XPT(NUM, DATA) \
	( DXPTP.Write( (NUM) / 2, ( ( (DATA) ^ 0x80 | 0x100 ) << ( ( (NUM) % 2 ) * 9 ) ) ) )

const unsigned long DXPT_Reg::Read(const evTestCh &inst) {
	switch(inst) {
		case 0:
			return READ_XPT(0);
		case 1:
			return READ_XPT(1);
		case 2:
			return READ_XPT(2);
		case 3:
			return READ_XPT(3);
		case 4:
			return READ_XPT(4);
		case 5:
			return READ_XPT(5);
		case 6:
			return READ_XPT(6);
		case 7:
			return READ_XPT(7);
		case 8:
			return READ_XPT(8);
		case 9:
			return READ_XPT(9);
		case 10:
			return READ_XPT(10);
		case 11:
			return READ_XPT(11);
		case 12:
			return READ_XPT(12);
		case 13:
			return READ_XPT(13);
		case 14:
			return READ_XPT(14);
		case 15:
			return READ_XPT(15);
		case 16:
			return READ_XPT(16);
 		case 17:
			return READ_XPT(17);
	}
    return 0;        //Added for Insure++
}

unsigned long DXPT_Reg::Write(const evTestCh &inst, const unsigned long data) {
	switch(inst) {
		case 0:
			WRITE_XPT(0,data);
			break;
		case 1:
			WRITE_XPT(1,data);
			break;
		case 2:
			WRITE_XPT(2,data);
			break;
		case 3:
			WRITE_XPT(3,data);
			break;
		case 4:
			WRITE_XPT(4,data);
			break;
		case 5:
			WRITE_XPT(5,data);
			break;
		case 6:
			WRITE_XPT(6,data);
			break;
		case 7:
			WRITE_XPT(7,data);
			break;
		case 8:
			WRITE_XPT(8,data);
			break;
		case 9:
			WRITE_XPT(9,data);
			break;
		case 10:
			WRITE_XPT(10,data);
			break;
		case 11:
			WRITE_XPT(11,data);
			break;
		case 12:
			WRITE_XPT(12,data);
			break;
		case 13:
			WRITE_XPT(13,data);
			break;
		case 14:
			WRITE_XPT(14,data);
			break;
		case 15:
			WRITE_XPT(15,data);
			break;
		case 16:
			WRITE_XPT(16,data);
			break;
		case 17:
			WRITE_XPT(17,data);
			break;
	}
	return data;
}

#endif /* EVC_DPRO_CXX */
