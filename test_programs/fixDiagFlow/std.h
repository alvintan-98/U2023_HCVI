// Standard Definitions
// rrvt 8/25/91

// Copyright (C) 1991 by Software Design & Engineering, All rights reserved.


#ifndef std_h
#define std_h


#include "std.h"
#include <sys/types.h>


typedef enum {false, true} bool;

typedef unsigned char  Byte;
//typedef unsigned short ushort;
//typedef unsigned long  ulong;

#define loop for (;;)


#define pathSepChar '/'
#define pathSepStg  "/"

// Environment varible PATH has multiple paths separated by one of the following characters

#define envPathSepStg  ": "


/*      Macros for memory allocation    */

#define alloc_struct(type)          (type *) malloc(sizeof(type))
#define alloc_array(type, count)    (type *) malloc((count) * sizeof(type))
#define alloc_bytes(length)         (char *) malloc(length)

#define no_elements(array)	    (sizeof(array) / sizeof(array[0]))

#endif

