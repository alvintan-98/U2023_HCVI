//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 19 $
//   $Date: 2/25/03 3:29p $
//   $Author: Dhoskin $
//
//****************************************************************************
//
//   $Workfile: CTestExecutive.cpp $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2003
//
//   Version:        1.0
//
//   Date:           3/18/03
//
//   Author:         don hoskin
//
//   Description: Test.exe main controller
//
//-----------------------------------------------------------------------------
#ifndef _H_TT_TEST
#define _H_TT_TEST

#include "TF_Test.h"
#include "DS_Data.h"

//##ModelId=3EA9AFB50274
class TT_Test : public TF_Test
{
public:
    //##ModelId=3EA9AFB70280
    TT_Test();
    //##ModelId=3EA9AFB70281
    ~TT_Test();

    //##ModelId=3EA9AFB70282
    static bool unitTestTemplate( DS_Data * data );
    //##ModelId=3EA9AFB70285
    static bool benchmarkTestTemplate( DS_Data *data );
    //##ModelId=3EB6E2670030
    static bool functionalExecutableTestTemplate( DS_Data *data );

private:
};


#endif
