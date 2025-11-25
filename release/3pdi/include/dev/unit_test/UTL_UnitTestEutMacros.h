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
// Various "main" macros for the EUT unit tests to use.
//


#define RUN_UTSO( utso ) \
   int main( int argc, char** argv ) \
   { \
     char *nullEvoFile = NULL; \
     return UTExternalMainBody( argc, argv, utso, nullEvoFile );  \
  }

#define RUN_UTSO_WITH_SETUP( utso, func ) \
   int main( int argc, char** argv ) \
   { \
     char *nullEvoFile = NULL; \
     return UTExternalMainBody( argc, argv, utso, nullEvoFile, func ); \
   }
      
#define LOAD_OBJECT_RUN_UTSO( utso, evo ) \
   int main( int argc, char** argv ) \
   { return UTExternalMainBody( argc, argv, utso, evo ); }

      
#define LOAD_OBJECT_RUN_UTSO_WITH_PRE_LOAD( utso, evo, func )        \
   int main( int argc, char** argv ) \
   { return UTExternalMainBody( argc, argv, utso, evo, NULL, NULL, func ); }

      
#define LOAD_OBJECT_RUN_UTSO_WITH_PRE_SETUP( utso, evo, func )   \
   int main( int argc, char** argv ) \
   { return UTExternalMainBody( argc, argv, utso, evo, func, NULL ); }

      
#define LOAD_OBJECT_RUN_UTSO_WITH_PRE_SETUP_AND_PRE_LOAD( utso, evo, func, preload ) \
   int main( int argc, char** argv ) \
   { return UTExternalMainBody( argc, argv, utso, evo, func, NULL, preload ); }

      
#define LOAD_OBJECT_RUN_UTSO_WITH_POST_SETUP( utso, evo, func )   \
   int main( int argc, char** argv ) \
   { return UTExternalMainBody( argc, argv, utso, evo, NULL, func ); }


#define LOAD_OBJECT_RUN_UTSO_WITH_PRE_LOAD_AND_POST_SETUP( utso, evo, preload, func ) \
   int main( int argc, char** argv ) \
   { return UTExternalMainBody( argc, argv, utso, evo, NULL, func, preload ); }


#define LOAD_OBJECT_RUN_UTSO_WITH_SETUP( utso, evo, func )   \
        LOAD_OBJECT_RUN_UTSO_WITH_POST_SETUP( utso, evo, func )


#define LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP( utso, evo, prefunc, postfunc )  \
   int main( int argc, char** argv ) \
   { return UTExternalMainBody( argc, argv, utso, evo, prefunc, postfunc ); }

#define LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP_AND_PRE_LOAD( utso, evo, prefunc, postfunc, preload ) \
   int main( int argc, char** argv ) \
   { return UTExternalMainBody( argc, argv, utso, evo, prefunc, postfunc, preload ); }

