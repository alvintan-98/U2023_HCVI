//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: AdaptorBoardTest.cpp
// Created: Jul 16, 2007
// Description:
//  We had a problem where some stuff needed by AdapterBoards (the ev_ts) was not
//  being initialized by the test framework.  I added this test as part of the fix so
//  that I would know for sure it worked. The AdapterBoard.evo file is the Pins and
//  all the AdapterBoards from C8086.
//

// header file for the unit test framework
#include <unit_test/LtxSutMacros.h>

#include <UTLErrorHandlerSA.hxx>

#include "BaseSharedObject.hxx"
#include "symtab.hxx"
#include "array_typedefs.hxx"
#include "Chrptr1dArray.hxx"
#include "SiteSegmentMap.hxx"
#include "set"
#include "iosfwd"
#include "PinType.hxx"


TEST(Blank_Adapter_Board) {
  START_ERROR_SEGMENT("Blank_Adapter_Board_Gold");
  Loadboard *ab = (Loadboard *)TR_FindSymbol("Blank_Adapter_Board", EV_LOADBOARD);
  UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Sample error.");
  CHECK(ab != NULL);
  END_ERROR_SEGMENT;
}

TEST(HF_Site_1_CPS) {  
  Loadboard *ab = (Loadboard *)TR_FindSymbol("HF_Site_1_CPS", EV_LOADBOARD);
  UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Another Sample error.");
  CHECK(ab != NULL);
}

TEST(HF_Site_1_DPS) {  
  Loadboard *ab = (Loadboard *)TR_FindSymbol("HF_Site_1_DPS", EV_LOADBOARD);
  CHECK(ab != NULL);
}

TEST(HF_Site_2_CPS) {  
  Loadboard *ab = (Loadboard *)TR_FindSymbol("HF_Site_2_CPS", EV_LOADBOARD);
  CHECK(ab != NULL);
}

TEST(HF_Site_2_DPS) {  
  Loadboard *ab = (Loadboard *)TR_FindSymbol("HF_Site_2_DPS", EV_LOADBOARD);
  CHECK(ab != NULL);
}

TEST(HF_Site_3_CPS) {  
  Loadboard *ab = (Loadboard *)TR_FindSymbol("HF_Site_3_CPS", EV_LOADBOARD);
  CHECK(ab != NULL);
}

TEST(HF_Site_3_DPS) {  
  Loadboard *ab = (Loadboard *)TR_FindSymbol("HF_Site_3_DPS", EV_LOADBOARD);
  CHECK(ab != NULL);
}

TEST(HF_Site_4_CPS) {  
  Loadboard *ab = (Loadboard *)TR_FindSymbol("HF_Site_4_CPS", EV_LOADBOARD);
  CHECK(ab != NULL);
}

TEST(HF_Site_4_DPS) {  
  Loadboard *ab = (Loadboard *)TR_FindSymbol("HF_Site_4_DPS", EV_LOADBOARD);
  CHECK(ab != NULL);
}

TEST(HF_Site_5_CPS) {  
  Loadboard *ab = (Loadboard *)TR_FindSymbol("HF_Site_5_CPS", EV_LOADBOARD);
  CHECK(ab != NULL);
}

TEST(HF_Site_5_DPS) {  
  Loadboard *ab = (Loadboard *)TR_FindSymbol("HF_Site_5_DPS", EV_LOADBOARD);
  CHECK(ab != NULL);
}

TEST(HF_parallel_CPS) {  
  Loadboard *ab = (Loadboard *)TR_FindSymbol("HF_parallel_CPS", EV_LOADBOARD);
  CHECK(ab != NULL);
}

TEST(HF_parallel_DPS) {  
  Loadboard *ab = (Loadboard *)TR_FindSymbol("HF_parallel_DPS", EV_LOADBOARD);
  CHECK(ab != NULL);
}

TEST(EX_parallel_OVI) {  
  Loadboard *ab = (Loadboard *)TR_FindSymbol("EX_parallel_OVI", EV_LOADBOARD);
  CHECK(ab != NULL);
}

TEST(EX_parallel_HCOVI) {  
  Loadboard *ab = (Loadboard *)TR_FindSymbol("EX_parallel_HCOVI", EV_LOADBOARD);
  CHECK(ab != NULL);
}

TEST(EX_HCOVI_EXHFAdapter) {  
  Loadboard *ab = (Loadboard *)TR_FindSymbol("EX_HCOVI_EXHFAdapter", EV_LOADBOARD);
  CHECK(ab != NULL);
}

TEST(MX20c_HCOVI_CX_RAPTOR_JIG) {  
  Loadboard *ab = (Loadboard *)TR_FindSymbol("MX20c_HCOVI_CX_RAPTOR_JIG", EV_LOADBOARD);
  CHECK(ab != NULL);
}

TEST(Probe_card) {  
  Loadboard *ab = (Loadboard *)TR_FindSymbol("Probe_card", EV_LOADBOARD);
  CHECK(ab != NULL);
}

LOAD_OBJECTS_RUN_ALL("AdapterBoard.uno");
