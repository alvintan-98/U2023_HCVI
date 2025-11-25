// This is a part of the Objective Grid C++ Library.
// Copyright (C) 1999, 2002 Rogue Wave Software Inc.
// All rights reserved.
//
// This source code is only intended as a supplement to
// the Objective Grid Classes Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding
// the Objective Grid product.
//
// Author: Haijing Ma
//

#ifndef _GXDEF_H_
#define _GXDEF_H_
 
//Uncomment the following line if you want the grid to re-throw the exceptions that it catches.
//#define _GX_THROW_LAST_EXCEPTION 

#ifdef _GX_THROW_LAST_EXCEPTION
#define GX_THROW_LAST throw;
#else
#define GX_THROW_LAST ;
#endif 

#endif // _GXDEF_H_
