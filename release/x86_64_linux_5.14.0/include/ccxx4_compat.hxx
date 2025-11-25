/*
//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney
// Module: ccxx4_compat.hxx
// Created: May 09, 1996
// Description:
//
*/
#ifndef CCXX4_COMPAT_HXX
#define CCXX4_COMPAT_HXX

/* If we're a vxWorks application, these will get defined */
#ifndef __INCvxWorksh

#ifndef NAME_MAX
#define	NAME_MAX 64
#endif

#ifndef PATH_MAX
#define PATH_MAX 1024
#endif

#endif

#ifndef   WIN32
// Windows value is 1.7976931348623158e+308 (off by one)
#ifndef DBL_MAX
#define	DBL_MAX		1.7976931348623157E+308  /* max decimal value of a "double"*/
#endif
#endif /* WIN32 */

#ifndef EXTERN_CXX_FUNCTION
#define EXTERN_CXX_FUNCTION( rtn, args )  rtn args
#endif

#if !(defined(__cplusplus) || defined(c_plusplus))
#define EXTERN_FUNCTION(rnt,args) rtn()
#endif

/*
// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
*/
#endif

