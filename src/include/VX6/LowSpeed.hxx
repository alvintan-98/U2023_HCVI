//***************************************************************************************//
//                                                                                       //
// Copyright (C) Trillium A Division of LTX 2001                                         //
//               ALL RIGHTS RESERVED                                                     //
//                                                                                       //
// Author: Harrison Chu                                                                  //
// Module: LowSpeed.hxx                                                              //
// Created: Apr 10, 2001                                                                 //
// Description: DiagObject for lowsteed test                                             //
//
// 08/29/04 -htc- clone for VX6
//
//***************************************************************************************//


#ifndef LOWSPEED_HXX
#define LOWSPEED_HXX


#include "vx6DiagTestObjectBase.hxx"

// Create a PWT Low Speed Object and run it.

void runLowSpeed(Vx6DiagContext& pwtctx);


// PWT Low Speed Class


class LowSpeed : public Vx6DiagTestObjectBase
{
public:
Vx6DiagContext&   ctx;

DCV::DiagCriteriaInt   FL_criteria;    //for local use
DCV::DiagCriteriaInt   CVH_criteria;
DCV::DiagCriteriaInt   ONHI_criteria;
DCV::DiagCriteriaInt   ONLO_criteria;
DCV::DiagCriteriaInt   OFF_criteria;


      boolean LSTest(int32 TCNum);

      LowSpeed(Vx6DiagContext& pwtctx);
     ~LowSpeed();

      virtual void ExecuteTest( void ) {};
      void Execute();

      void preExecute();
      void postExecute();

      };

#endif

