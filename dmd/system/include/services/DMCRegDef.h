//
//*******************************************************************
//
//	$Workfile: DMCRegDef.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2008 Credence Systems Corporation
//
// Version: 1.0.0
// 
// Date: 03/07/2008
//
// Author: Cheng-Wei Lee
//          
//-------------------------------------------------------------------


#if !defined ( __DMC_REGDEF_H__ )
#define __DMC_REGDEF_H__ 

namespace CSC 
{
    namespace Services 
    {
        namespace DMC
        {
           //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
           //    DMC address values from sierra
           //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

           const unsigned int c_DmcResetAdrs   = 0x004;
           const unsigned int c_DmcJtagIfAdrs  = 0x780;

        } // namespace DMC
    } // namespace Services
} // namespace CSC

#endif // __DMC_REGDEF_H__
