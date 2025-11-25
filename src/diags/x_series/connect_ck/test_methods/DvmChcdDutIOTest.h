//***************************************************************
//
//  Module : DvmChcdDutIoTest.h
//  Purpose: Header file for DvmChcdDutIoTest.cpp
//
//  This file is used in both dctm_ck and connect_ck,
//  any changes need to be tested in both.
//
//***************************************************************

#ifndef   INCLUDED_DVMCHCDDUTIOTEST_H
#define   INCLUDED_DVMCHCDDUTIOTEST_H


/////////////////////////////////////////////////////////////////
// Don't know equvalents for these in Cadence (for Connect_ck)
// ... defined using ">" to avoid compiler "always true" messages 

#ifndef     EVt_CONNECTED_TO_TESTER
#define     EVt_CONNECTED_TO_TESTER  (tester->IsEmulating())
#endif /* ! EVt_CONNECTED_TO_TESTER */

#undef  AUTONUM
#define AUTONUM (-1000)



#endif /* INCLUDED_DVMCHCDDUTIOTEST_H */

