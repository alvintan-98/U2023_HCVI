/*
** align.cxx - implementation of module 'align'
************************************************************************
** Revision History
**
** 02-03-08   phud  ALIGNMENT project:  this module is currently making
**                  use of unaligned pointer access, which will be no 
**                  longer provided.   Use memcpy to perform
**                  the work instead.  We could have got rid of old code.
**                  Alternatively, use #ifdef statement to tell the
**                  compiler to ignore the old code.
** 95-05-01 jfs     Fixed bug in AlignGetDouble from Purify UMR spr6375
** 08-23-94 Ken     Added alignAssign_Float
** Aug-15-1994 jfs  Added alignGetFLoat
** 08-15-94 Ken     Added alignCopyStruct to perform struct assignments
** Jul-27-1994 jfs   Changed macros in header to functions here: 
**                       functions copy by WORD for speed.
**
** ?????-199? alski  Created.
*/
   
#include <string.h>













