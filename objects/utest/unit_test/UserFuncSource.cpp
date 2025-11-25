//
// Copyright (C) LTX Corporation 2011
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: UserFuncSource.cpp
// Created: Feb 07, 2011
// Description:
//

#include <Unison.h>
#include <iostream>

using namespace std;

// keep track of the number of times DianaFunc has been called
static int DianaBoolFuncCalls = 0;

// Use this one as the user function to call from the enable expr
BoolS DianaBoolFunc(BoolS a) 
{
 cout << "DianaBoolFunc Site = " << ActiveSites.GetExpressionSites() << endl;
 DianaBoolFuncCalls++;
  return a;
}

// Use this one to call as an arg cell
IntS DianaIntFunc(IntS)
{
  static int DianaIntFuncCalls = 0;
  DianaIntFuncCalls++;
  cout << "DianaIntFunc Site = " << ActiveSites.GetExpressionSites() 
    << ", calls = " << DianaIntFuncCalls << endl;
 
  return DianaIntFuncCalls;
}


// Use this one to as the exec object of a block
// Call DianaIntFunc for myInt, and then return that value -- it is the number of
// times the function was called. 
// Put DianaBoolFuncCalls in the output arg
IntM DianaFuncM(IntM myIntIn, IntS &dianaBoolFuncCalls)
{
  dianaBoolFuncCalls = DianaBoolFuncCalls;
  return myIntIn;
}

// this function is so I get TM_RESULT in the expr table
void TmResultFunction(EnumM<TM_RESULT>)
{

}
