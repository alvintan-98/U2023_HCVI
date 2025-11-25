//******************************************************************************************************
//
// Copyright (C) Trillium A Division of LTX 2001
//               ALL RIGHTS RESERVED
//
// Author:      Mwangi Kanyi
// Module:      Levels PGL Checker
// Created:     05/31/05
//
//******************************************************************************************************

#ifndef AcLevels_hxx
#define AcLevels_hxx


#include "vx6DiagTestObjectBase.hxx"


struct AcLevels : public Vx6DiagTestObjectBase {

  AcLevels(Vx6DiagContext& Ctx) : Vx6DiagTestObjectBase(Ctx) {};

 ~AcLevels() {}
                    
      
  void executeTest();
  

private:
};

void runLevelsCheck(Vx6DiagContext& ctx);

#endif
