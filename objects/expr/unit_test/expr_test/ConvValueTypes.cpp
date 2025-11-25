//
// Copyright (C) LTX Corporation 2010
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: ConvValueTypes.cpp
// Created: Jan 04, 2010
// Description:
//   Some expression types, e.g. dBV, store their values in a normalized form that
//   so they can be combined directly with other compatible types, e.g. dBV with Volts.
//   Before passing in/out of user code, these normalized values need to be converted
//   by getting the conversion function out of the ExprType. The unit tests below
//   make sure the addition of the conversion code in the translator is working.
//

#include <unit_test/LtxSutMacros.h>
#include <UnisonVars.h>
#include <BasicVarInterface.h>

using namespace UTL;

TEST(ExprValueConversionToBV)
{
  // 5% ==> FloatS
  Expr fivePercent("5%");
  FloatS floatS;
  ExprToBasicVar(fivePercent, floatS);
  CHECK_EQUAL("%", (const char*)floatS.GetUnits());
  CHECK_EQUAL(.05, (double)floatS);  // ratios pass their normalized values in

  // 4dBV ==> FloatS
  Expr fourDBV("4dBV");
  double internalDBV = fourDBV.GetValue();
  CHECK_CLOSE(pow(10,4.0/20), internalDBV, 1e-6); // verify expr value is normalized

  ExprToBasicVar(fourDBV, floatS);
  CHECK_EQUAL("dBV", (const char*)floatS.GetUnits());
  CHECK_CLOSE(4.0, (double)floatS, 1e-6);  // dBV convert their normalized value 

  // dbV ==> FloatM
  Expr multiDBV("Site(10dBV, 20dBV, 30dBV, 40dBV, 50dBV)");
  internalDBV = multiDBV.GetValue(1);
  CHECK_CLOSE(pow(10,10.0/20), internalDBV, 1e-6);
  internalDBV = multiDBV.GetValue(2);
  CHECK_CLOSE(pow(10,20.0/20), internalDBV, 1e-6);
  internalDBV = multiDBV.GetValue(3);
  CHECK_CLOSE(pow(10,30.0/20), internalDBV, 1e-6);
  internalDBV = multiDBV.GetValue(4);
  CHECK_CLOSE(pow(10,40.0/20), internalDBV, 1e-6);
  internalDBV = multiDBV.GetValue(5);
  CHECK_CLOSE(pow(10,50.0/20), internalDBV, 1e-6);

  FloatM floatM;
  ExprToBasicVar(multiDBV, floatM);
  CHECK_EQUAL("dBV", (const char*)floatM.GetUnits());
  CHECK_CLOSE(10, floatM[SITE_1], 1e-6);
  CHECK_CLOSE(20, floatM[SITE_2], 1e-6);
  CHECK_CLOSE(30, floatM[SITE_3], 1e-6);
  CHECK_CLOSE(40, floatM[SITE_4], 1e-6);
  CHECK_CLOSE(50, floatM[SITE_5], 1e-6);

  // 5% ==> BasicVar
  BasicVar bv1;
  ExprToBasicVar(fivePercent, bv1, NULL, false, true);
  FloatS bvFloatS = bv1.GetFloatS();
  CHECK_EQUAL("%", (const char*)bvFloatS.GetUnits());
  CHECK_EQUAL(.05, (double)bvFloatS); 

  // 4dBV ==> BasicVar
  BasicVar bv2;
  ExprToBasicVar(fourDBV, bv2, NULL, false, true);
  bvFloatS = bv2.GetFloatS();
  CHECK_EQUAL("dBV", (const char*)bvFloatS.GetUnits());
  CHECK_CLOSE(4.0, (double)bvFloatS, 1e-6);

}



TEST(BVToExprValueConversion)
{
  Expr expr;
  expr.SetOutputExpr();
  expr.Change("#");

  // FloatS % ==> expr
  FloatS floatS(0.05); // remember, ratios expect normalized values 
  floatS.SetUnits("%");
  BasicVarToOutputExpr(floatS, expr);
  CHECK_EQUAL("5%",expr.GetValue(NATURAL_FORMAT));

  // FloatS ppm ==> expr
  floatS = 0.001;
  floatS.SetUnits("ppm");
  BasicVar bv;
  bv = floatS;
  BasicVarToOutputExpr(bv, expr, true);
  CHECK_EQUAL("1000ppm",expr.GetValue(NATURAL_FORMAT));

  // FloatS dBV ==> expr
  floatS = 4;
  floatS.SetUnits("dBV");
  BasicVarToOutputExpr(floatS, expr);
  CHECK_EQUAL("4dBV",expr.GetValue(NATURAL_FORMAT));
  double internalDBV = expr.GetValue();
  CHECK_CLOSE(pow(10,4.0/20), internalDBV, 1e-6);


  // FloatM dBV ==> expr
  FloatM floatM;
  floatM.SetUnits("dBV");
  floatM[SITE_1] = 10.0;
  floatM[SITE_2] = 20.0;
  floatM[SITE_3] = 30.0;
  floatM[SITE_4] = 40.0;
  floatM[SITE_5] = 50.0;
  BasicVarToOutputExpr(floatM, expr);
  CHECK_EQUAL("10dBV,20dBV,30dBV,40dBV,50dBV", expr.DisplayCell(ev_ShowMultiValue));

  internalDBV = expr.GetValue(1);
  CHECK_CLOSE(pow(10,10.0/20), internalDBV, 1e-6);
  internalDBV = expr.GetValue(2);
  CHECK_CLOSE(pow(10,20.0/20), internalDBV, 1e-6);
  internalDBV = expr.GetValue(3);
  CHECK_CLOSE(pow(10,30.0/20), internalDBV, 1e-6);
  internalDBV = expr.GetValue(4);
  CHECK_CLOSE(pow(10,40.0/20), internalDBV, 1e-6);
  internalDBV = expr.GetValue(5);
  CHECK_CLOSE(pow(10,50.0/20), internalDBV, 1e-6);
}


TEST(ExprValueConversionToBVArrays)
{
  const int size = 4;
  float expectedDBV[size];
  for (int i = 0; i < size; i++) {
    expectedDBV[i] = (i+1) * 10;
  }

  Expr exprArr1("Array(10dBV,20dBV,30dBV,40dBV)");
  ev_ArrayId aid = exprArr1.GetArrayId();
  for (int i = 0; i < size; i++) {
    ev_ArrayFloat internalDBV = aid.GetFloatValue(i);
    CHECK_CLOSE(pow(10,expectedDBV[i]/20), internalDBV, 1e-6);
  }

  FloatS1D floatS1D;
  ExprToBasicVar(exprArr1, floatS1D, NULL);
  CHECK_EQUAL("dBV", (const char*)floatS1D.GetUnits());
  for (int i = 0; i < size; i++)
    CHECK_CLOSE(expectedDBV[i], floatS1D[i], 1e-6);
}


TEST(BVArraysToExprValueConversion)
{
  Expr expr;
  expr.SetOutputExpr();
  expr.Change("#");
  expr.JamType("SCALAR[INTEGER]");

  const int size = 4;
  float expectedDBV[size];
  FloatS1D floatS1D(size);
  floatS1D.SetUnits("dBV");
  for (int i = 0; i < size; i++) {
    expectedDBV[i] = (i+1) * 10;
    floatS1D[i] = expectedDBV[i];
  }

  BasicVarToOutputExpr(floatS1D, expr);
  CHECK_EQUAL("10.0dBV .. 40.0dBV[4]", expr.GetValue(NATURAL_FORMAT));

  ev_ArrayId aid = expr.GetArrayId();
  for (int i = 0; i < size; i++) {
    ev_ArrayFloat internalDBV = aid.GetFloatValue(i);
    CHECK_CLOSE(pow(10,expectedDBV[i]/20), internalDBV, 1e-6);
  }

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
