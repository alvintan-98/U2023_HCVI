//**************************************************************************
//
//             Copyright (C) LTX Corp. 1998.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: Code for building generalized output.
//  History:     
//    11/25/98 EvB Created
//
//**************************************************************************

#include "Output.hxx"

old_bool Board::Output( OutputMode mode ) {
	
	switch( mode ) {
		case OM_CODE:
			return OutputCode();
		default:
			fprintf(stderr, "Error: Unknown output format!\n");
			return FALSE;
	}
}
