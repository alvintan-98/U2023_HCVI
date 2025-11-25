////////////////////////////////////////////////////////////////////////////////
//                                                                            //
//        Confidential and Proprietary.  Copyright 2007 by LTX,               //
//                       San Jose, California.                                //
//Unpublished -- All Rights Reserved Under Copyright Laws Of The United States//
//                       All Rights Reserved.                                 //
//                                                                            //
//LTX reserves all rights, title and interest with respect to copying,        //
//modification or the distribution of such software programs and associated   //
//documentation.                                                              //
//                                                                            //
////////////////////////////////////////////////////////////////////////////////
//
// Author: Ben White
// Module: myassert.h
// Created: June 15, 2007
// Description:
//     Alternative to 'assert' that prints a warning, but does not exit
//
// History:
//     070615 bjw Created
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(_MYASSERT_H_)
#define _MYASSERT_H_


// The '#' sign puts string quotes around expr, and works with both the
// Solaris and Linux c++ compilers.
#define MYASSERT(expr)  \
    { if (! (expr) ) { \
       printf("\nERROR:  assert '%s' failed at %s line %d\n",  \
          #expr, __FILE__, __LINE__); \
      } \
    }

#define myassert MYASSERT

#endif // if !defined(_MYASSERT_H_)
