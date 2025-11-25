////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1999
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      get_execfp.cxx
// Created:     Aug 23, 1999
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              08/23/99  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <stdio.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <mtplib/evxio_types.h>

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// found in /vobs/ltx_mtp/mtplib/evxio_types.h
FILE *exec_fp[IO_ARRAY_SIZE] = { 0, // IO_UPDATE
                                 0, // IO_FLUSH
                                 0, // IO_TMSTDOUT
                                 0, // IO_TMSTDERR
                                 0, // IO_SUM
                                 0, // IO_WMAP
                                 0, // IO_CHAR
                                 0, // IO_EXTVALIDATION
                                 0, // IO_HWT
                                 0, // IO_DD
                                 0, // IO_D0
                                 // for EV_MAX_DLOG_FUNC
                                 0, 0, 0, 0, 0, 0, 0, 0, 0
                               };
	
// CLASS IMPLEMENTATION ********************************************************

FILE* get_execfp( int the_io, FILE* the_default )
{
   if(( 0 <= the_io ) && ( the_io < IO_ARRAY_SIZE ))
      return( exec_fp[the_io] ? exec_fp[the_io] : the_default );
   return the_default;
} // get_execfp */

//==============================================================================
