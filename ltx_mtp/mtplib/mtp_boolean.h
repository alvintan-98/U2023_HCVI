/*******************************************************************************
 *             Copyright 1997, LTX Corporation, Westwood, MA
 *
 * Author: Mike Carney
 * mtp_boolean.h  --
 *
 * Description:
 *   This file gives one definition for a boolean type to be used throughout the
 *   mtp product, along with definitions to provide compatibility with existing
 *   code.
 *
 *******************************************************************************
 */

#ifndef MTP_BOOLEAN_H
#define MTP_BOOLEAN_H


typedef int ev_boolean;
#ifndef   WIN32
typedef int boolean;
#else  /* WIN32 */
typedef unsigned char boolean; // Copied from vc\platformsdk\include\rpcndr.h
#endif /* WIN32 */

#ifndef __INCvxTypesOldh
typedef unsigned char TBOOL;
#endif  /* __INCvxTypesOldh */

#ifndef __INCvxTypesOldh
#ifndef XMD_H
typedef int BOOL;
typedef int OLD_BOOL;
#endif
#endif  /* __INCvxTypesOldh */

#undef FALSE
#define FALSE 0

#undef TRUE
#define TRUE 1

#undef YES
#define YES TRUE

#undef NO
#define NO FALSE

#undef ev_True
#define ev_True TRUE

#undef ev_False
#define ev_False FALSE


/*
 * Local Variables:
 * c-file-style: "envision"
 * End:
 *
 */
#endif

