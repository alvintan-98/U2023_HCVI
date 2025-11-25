//
// Copyright (C) LTX Corporation 2013
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: ExprSource.cpp
// Created: Aug 22, 2013
// Description:
//

#include <Unison.h>
#include <TMFamily.h>

#include <iostream>

BoolS TryMultisiteFor149366(FloatM1D inArray)
{
  std::cout << "In TryMultisite array = " << inArray << std::endl;
  return true;
}


class TMFor149366 : public TMFamily {
public:
  TMFor149366();

  virtual TM_RETURN DoAction(TM_ACTION action);

private:

  FloatM1D inArray;

};

TMFAMILY_CLASS(TMFor149366);

TMFor149366::TMFor149366()
{
  AddInputParameter(inArray, "inArray");
}


TM_RETURN TMFor149366::DoAction(TM_ACTION action)
{
  TM_RETURN actionReturn = TM_NO_RETURN;

  static int callNum = 0;

  callNum++;

  switch (action) {
  case TM_PREPARE_ON_LOAD:
  {
    break;
  }
  case TM_PREPARE_ON_DEMAND:
  {
    break;
  }

  case TM_INITIALIZE:
  {
    actionReturn = TM_HAS_VALUE;
    SetValue(BoolM(true));
    break;
  }

  case TM_PARAMETER_CHANGE:
    actionReturn = TM_HAS_VALUE;
    SetValue(BoolM(true));
    break;

  case TM_RTV_CHANGE:
    actionReturn = TM_HAS_VALUE;
    SetValue(BoolM(true));
    break;

  case TM_EXECUTE:
    actionReturn = TM_HAS_RESULT;
    SetResult(TM_PASS);
    break;
  }

  return actionReturn;
}
