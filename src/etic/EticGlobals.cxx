//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: Globals.cxx
// Created: Jan 16, 1995
// Description:
//
// HISTORY:
// 07-07-95 JWY static variable for EVe_BaseEtic
// 08-29-97 Niro Initialization of the static variables of EVe_BaseEtic class
//

#include <etic/BaseEtic.hxx>

EVe_BaseEtic* EVe_BaseEtic::LastTest          = NULL ;

#if !TPA
EVe_BaseEtic::EticMode EVe_BaseEtic::Mode = EVe_BaseEtic::NORMAL;
// The following global variable is set to TRUE, when the callers(clients) of
// etic request a parameter-checking, by default, it is TRUE 
boolean EVe_BaseEtic::ParamCheckFlag          = TRUE;
boolean EVe_BaseEtic::ParamCheckFail          = FALSE; 
EVe_BaseEtic* EVe_BaseEtic::LastDlogTest      = NULL ;

// 082997, Niro : Initialization of the static variables of BaseEtic class

tr_float_t EVe_BaseEtic::MinParamCheckLimit = 0;
tr_float_t EVe_BaseEtic::MaxParamCheckLimit = 0;
reg_names  EVe_BaseEtic::ParamCheckRegister = (reg_names)FIRST_REG;
// OR
// reg_names loc_reg_name = (reg_names)FIRST_REG;
// EVe_BaseEtic::SetParamCheckLimit(0, 0, (reg_names *) &loc_reg_name);
#endif

