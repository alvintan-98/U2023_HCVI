//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: Misc.hxx
// Created: Jul 12, 1994
// Description:
//

// 07/29/97 -jmd- Removed rtls_stubs include, added etic_block_write( )


#ifndef MISC_HXX
#define MISC_HXX


#ifndef TM_GLOBALS_HXX
#include <tm_globals.hxx>
#endif

#ifndef RTUS_BIT_CODES_H
#include <rtus_bit_codes.h>
#endif

#ifndef RTTS_STUBS_H
#include <rtts_stubs.h>
#endif

#include <stdarg.h>
#include <stdio.h>

const char * EvC_board_types_t_to_name( evC_board_types_t board_type );

int32  ev_tpa_num_to_int(  ev_tpa_num tpa );

evC_board_types_t name_to_evC_board_types_t( char *board );

char * strfmt( const char * input, ...);

boolean
IsBoardInstalled( reg_names BdId, int32 Tpa, int32 InstancePerTpa );


void
etic_block_write( ev_block_array buff, int size );


void
FillBuffer_int(reg_names reg_name, int pin_def, int32 i_value);

void
FillBuffer_float(reg_names reg_name, int pin_def, float f_value);

void
FlushBuffer();


//
//  AddEnVisionPathToPatternFileName( )
//
//  This will extend the given pattern file name to include the path.  The path
//  is based upon the values of one of two enviromental variables:
//  pat50/pat100 or ENVISION
//
//  If the test option "UsePatDir" is set then the value of pat50/pat100
//  is used, otherwise ENVISION is utilized.
//
//  The char *fullFileName is where the path and pattern file name is copied to.
//
const char *
AddEnVisionPathToPatternFileName( const char *fileName, char *fullFileName );


//
//  AddEnVisionPathToTimingFileName( )
//
//  This will extend the given timing file name to include the path.  The path
//  is based upon the values of one of two enviromental variables:
//  pat50/pat100 or ENVISION
//
//  If the test option "UsePatDir" is set then the value of pat50/pat100
//  is used, otherwise ENVISION is utilized.
//
//  The char *fullFileName is where the path and timing file name is copied to.
//
const char *
AddEnVisionPathToTimingFileName( const char *fileName, char *fullFileName );



#endif
