//
// Copyright (C) LTX Corporation 2008
//               ALL RIGHTS RESERVED
//
// Author: Harrison Chu
// Module: Source_DC_Tests.hxx
// Created: May 14, 2008
// Description:
//

#ifndef SOURCE_DC_CONNECT_TESTS_HXX
#define SOURCE_DC_CONNECT_TESTS_HXX
#include "dctm_lib.hxx"

struct DC_DUT_struct
{
      boolean enable_DC_DUT_connect;
      boolean enable_DC_DUT_disconnect;
      boolean enable_DC_DUT_HS;
      boolean enable_DC_DUT_HF;
      boolean enable_DC_DUT_LS;
      boolean enable_DC_DUT_LF;
};



void DC_Source_Connect_Test(Opvar_struct opvar, local_struct local, int &noTests, int &noFails);


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif

