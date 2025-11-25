#pragma once

/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.


#include "UTL_UnitTestUtilities.h"
#include <stdlib.h>


//
// Various "main" macros for the HUT unit tests to use.
//


#define LOAD_RUN_APPLICATION( applicationFilename ) \
   int main( int argc, char** argv ) \
   { return UTHardwareMainBody( argc, argv, applicationFilename, static_cast<const char *>(NULL)); }

#define LOAD_RUN_APPLICATION_WITH_UTSO( applicationFilename, utsoFilename ) \
   int main( int argc, char** argv ) \
   { return UTHardwareMainBody( argc, argv, applicationFilename, utsoFilename); }


#define LOAD_RUN_APPLICATION_WITH_PRE_SETUP( applicationFilename, prefunc ) \
   int main( int argc, char** argv ) \
   { return UTHardwareMainBody( argc, argv, applicationFilename, static_cast<const char *>(NULL), prefunc ); }

#define LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( applicationFilename, utsoFilename, prefunc ) \
   int main( int argc, char** argv ) \
   { return UTHardwareMainBody( argc, argv, applicationFilename, utsoFilename, prefunc ); }


#define LOAD_RUN_APPLICATION_WITH_POST_SETUP( applicationFilename, postfunc ) \
   int main( int argc, char** argv ) \
   { return UTHardwareMainBody( argc, argv, applicationFilename, static_cast<const char *>(NULL), NULL, postfunc ); }

#define LOAD_RUN_APPLICATION_WITH_UTSO_WITH_POST_SETUP( applicationFilename, utsoFilename, postfunc ) \
   int main( int argc, char** argv ) \
   { return UTHardwareMainBody( argc, argv, applicationFilename, utsoFilename, NULL, postfunc ); }


#define LOAD_RUN_APPLICATION_WITH_PRE_AND_POST_SETUP( applicationFilename, prefunc, postfunc ) \
   int main( int argc, char** argv ) \
   { return UTHardwareMainBody( argc, argv, applicationFilename, static_cast<const char *>(NULL), prefunc, postfunc ); }

#define LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_AND_POST_SETUP( applicationFilename, utsoFilename, prefunc, postfunc ) \
   int main( int argc, char** argv ) \
   { return UTHardwareMainBody( argc, argv, applicationFilename, utsoFilename, prefunc, postfunc ); }


