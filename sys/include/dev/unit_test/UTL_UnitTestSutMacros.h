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
// Various "main" macros for the SUT unit tests to use.
//
#define SIMPLE_RUN_ALL() \
int main(int argc, char **argv) \
{ \
    char *nullFile = NULL; \
    return UTSoftwareMainBody(argc, argv, nullFile); \
}
 

#define SIMPLE_RUN_ALL_WITH_SETUP(func) \
int main(int argc, char **argv) \
{ \
    char *nullFile = NULL; \
    return UTSoftwareMainBody(argc, argv, nullFile, NULL, func); \
}

#define SIMPLE_RUN_ALL_WITH_PRE_SETUP(func) \
int main(int argc, char **argv) \
{ \
    char *nullFile = NULL; \
    return UTSoftwareMainBody(argc, argv, nullFile, func, nullptr); \
}

#define SIMPLE_RUN_ALL_WITH_PRE_AND_POST_SETUP(prefunc, postfunc) \
int main(int argc, char **argv) \
{ \
    char *nullFile = NULL; \
    return UTSoftwareMainBody(argc, argv, nullFile, prefunc, postfunc); \
}

#define LOAD_OBJECTS_RUN_ALL(filename) \
int main(int argc, char **argv) \
{ \
    return UTSoftwareMainBody(argc, argv, filename); \
}


#define LOAD_OBJECTS_RUN_ALL_WITH_PRE_LOAD(filename, func)      \
int main(int argc, char **argv) \
{ \
  return UTSoftwareMainBody(argc, argv, filename, NULL, NULL, func); \
}

#define LOAD_OBJECTS_RUN_ALL_WITH_PRE_SETUP(filename, func)      \
int main(int argc, char **argv) \
{ \
    return UTSoftwareMainBody(argc, argv, filename, func, NULL); \
}

#define LOAD_OBJECTS_RUN_ALL_WITH_PRE_SETUP_AND_PRE_LOAD(filename, presetup, preload) \
int main(int argc, char **argv) \
{ \
  return UTSoftwareMainBody(argc, argv, filename, presetup, NULL, preload);     \
}


#define LOAD_OBJECTS_RUN_ALL_WITH_POST_SETUP(filename, func)      \
int main(int argc, char **argv) \
{ \
    return UTSoftwareMainBody(argc, argv, filename, NULL, func); \
}

#define LOAD_OBJECTS_RUN_ALL_WITH_SETUP(filename, func) \
        LOAD_OBJECTS_RUN_ALL_WITH_POST_SETUP(filename, func)


#define LOAD_OBJECTS_RUN_ALL_WITH_PRE_LOAD_AND_POST_SETUP(filename, preload, postsetup) \
int main(int argc, char **argv) \
{ \
  return UTSoftwareMainBody(argc, argv, filename, NULL, postsetup, preload);    \
}


#define LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP(filename, prefunc, postfunc)  \
int main(int argc, char **argv) \
{ \
    return UTSoftwareMainBody(argc, argv, filename, prefunc, postfunc); \
}

#define LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP_AND_PRE_LOAD(filename, prefunc, postfunc, preload) \
int main(int argc, char **argv) \
{ \
  return UTSoftwareMainBody(argc, argv, filename, prefunc, postfunc, preload);  \
}


