////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2001
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Julie Techasaratoole (juliet)
// Module:      TestArgMidParamVptr.cxx
// Created:     Oct 01, 2001
//
// Description:
//
// History:     Date             Comments
//              --------  ---    ------------------------------------------------
//              10/01/01  JT.    Initial implementation by juliet
//              05/01/02  JT.    Redefinition of limit structur/e
//              02/15/03  Diana  Update for generations of vtbl symbols
//
////////////////////////////////////////////////////////////////////////////////


#include <TestArgMidParam.hxx>
#define VPTR_KLUDGE_CXX
#include <TAMidParam_VPtrKludge.hxx>


void EV_TAMidParam::SetVptr() const
{
   EV_ASSERT1(( my_ttype >= PARAMETRIC_TEST ) && 
	      ( my_ttype <= FUNCTIONAL_TEST ),
              "Illegal type for vtbl conversion %d", my_ttype );

   *(void **)((char *)this ) = TAMidParam_vtbl[my_ttype];
}
