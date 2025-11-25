//
// Copyright (C) LTX Corporation 2009
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: ExprEnumsU.cpp
// Created: Jul 09, 2009
// Description:
//   Test that the legacy expr enums are not loaded into a Unison session.
//


#include <unit_test/LtxSutMacros.h>
#include <expr.hxx>

TEST(UnisonExprEnums)
{
  // Make sure enums in ExprEnum and ExprEnum.0 are NOT loaded
  printf("\nExpect FAILURE -- Unknown enumeration 'ev_RTLS_check_mode:EVp_LESS_THAN':\n");
  Expr exprInExprEnums("ev_RTLS_check_mode:EVp_LESS_THAN");
  printf("End FAILURE\n\n");

  CHECK_EQUAL("???", exprInExprEnums.GetValue(NATURAL_FORMAT));

  printf("\nExpect FAILURE -- Unknown enumeration 'tm_rslt:PASS':\n");
  Expr exprInExprEnums0("tm_rslt:PASS");
  printf("End FAILURE\n\n");

  CHECK_EQUAL("???", exprInExprEnums0.GetValue(NATURAL_FORMAT));
  
  // ExprEnums.1, ExprEnums.2, ExprEnums.3 should be loaded for now
  // But note that most of what is in .1 and .2 will become legacy only at some point 
  // in the future.
  Expr exprInExprEnums1("dcv_ExecMode:dcv_Normal");
  CHECK_EQUAL("dcv_ExecMode:dcv_Normal", exprInExprEnums1.GetValue(NATURAL_FORMAT));

  Expr exprInExprEnums2("GenEnum:AllOnes");
  CHECK_EQUAL("GenEnum:AllOnes", exprInExprEnums2.GetValue(NATURAL_FORMAT));

  Expr exprInExprEnums3("TesterType:DNT");
  CHECK_EQUAL("TesterType:DNT", exprInExprEnums3.GetValue(NATURAL_FORMAT));
}


#include <dev/UTLDriverManager.h>
bool MyPreSetup()
{
#if 0
  // Got this code from Mark for faster startup

  UTL_DRIVER_MANAGER          *pDM = UTL_DRIVER_MANAGER::GetDriverManager();

  pDM->LoadDrivers( UTL_DRIVER_TYPE_GENERIC_APPS );
  //      these are the only physical drivers we need
  //
  //		dmd_system must be loaded first
  //
  pDM->LoadDriver("dmd_system");
  if (pDM->GetDriver("dmd_system") == NULL) 
        fprintf(stdout, "\n    Driver dmd_system failed to load\n");
  pDM->LoadDriver("global_dmd_digital");
  if (pDM->GetDriver("global_dmd_digital") == NULL)
    fprintf(stdout, "\n    Driver global_dmd_digital failed to load\n");
  pDM->LoadDriver("dpin96_digital");
  if (pDM->GetDriver("dpin96_digital") == NULL)
    fprintf(stdout, "\n    Driver dpin96_digital failed to load\n");

  pDM->Initialize();
#endif

  return true;
}

LOAD_OBJECTS_RUN_ALL_WITH_PRE_SETUP("AdapterBoard5Sites.uno", MyPreSetup)
