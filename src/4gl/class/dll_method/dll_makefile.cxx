////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      dll_makefile.cxx
// Created:     Sep 18, 1997
//
// Description: To modify the Makefile according to the Source_Selection object.
//
// History:     Date           Comments
//              --------  ---  -------------------------------------------------
//              09/18/97  rst  Initial implementation by rajanee
//              08/31/98  rst  Split the makefile_modification into another file
//              02/08/98  rst  Bug with listing of *.cxx includes Makefile
//                             back-ups files, such as A.cxx.bck.
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <sys/stat.h>
#include <dirent.h>
#include <limits.h>
#include <string.h>
#include <unistd.h>
#include <stdio.h>
#include <errno.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <dll_method.hxx>

// CONSTANT DECLARATION ********************************************************

const int   MAX_PATH        = PATH_MAX;  // use PATH_MAX from <limits.h>
const char* TGT_NAME_ENV    = "TARGET_NAME";

// GLOBAL VARIABLE DECLARATION *************************************************

int setting_save_of_dll( void );

// CLASS IMPLEMENTATION ********************************************************
