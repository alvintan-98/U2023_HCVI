//**************************************************************************
//
//             Copyright (C) LTX Corp. 1998.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: Routines for basic manipulations and functionality.
//  History:     
//    11/25/98 EvB Created
//
//**************************************************************************


unsigned int make_mask(int high_bit, int low_bit) {
	unsigned int val;
	int iter;
	
	if( high_bit < 0 && low_bit < 0 )
		return 0;

	if( high_bit < 0 )
		high_bit = ( sizeof(unsigned int) * 8 ) - 1;
	if( low_bit < 0 )
		low_bit = 0;

	for(iter = high_bit, val = 0; iter >= low_bit; iter--)
		val |= (1 << iter);
	return val;
}

