//
// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: func_decision_flag.hxx
// Created: Dec 29, 2006
// Description:
//  These functions were added as part of the ALMS project. These are the underlying
//  functions for the corresponding expression functions (see func_table.cxx) that
//  operate on or access the values of expressions of the enum type "rflag:" -- this
//  is the type of the expressions in the EVO_DecisionTable object that was also added
//  in that project. 
//
//  Note that some of these functions modify the expression that they receive as an
//  argument. This had never been done prior to the addition of these functions and
//  required adding a new token type to handle this. The "return_type_func" callback
//  that is in the function table entry, e.g. ev_SetDecisionFlag_TokenType is the
//  return_type_func for the "SetFlag" function, is used to manipulate the token type
//  of the argument so that the rpn node and ultimately the ExprValueType passed into
//  the function will contain the expression pointer.
//

#ifndef FUNC_DECISION_FLAG_HXX
#define FUNC_DECISION_FLAG_HXX

#include <expr_func.hxx>

struct token_type;
class ExprType;
class ExprValueType;

boolean ev_SetDecisionFlag_TokenType(ExprType& return_type, token_type** param_stack,
                                     int /*num_params*/);

ExprValueType ev_SetDecisionFlag(EXPR_FUNC_ARGS);

ExprValueType ev_DecisionFlagSet(EXPR_FUNC_ARGS);
ExprValueType ev_OneDecisionFlagSet(EXPR_FUNC_ARGS);
ExprValueType ev_AllDecisionFlagsSet(EXPR_FUNC_ARGS);
ExprValueType ev_NoDecisionFlagSet(EXPR_FUNC_ARGS);

boolean ev_ResetDecisionFlag_TokenType(ExprType& return_type, token_type** param_stack,
                                       int /*num_params*/);
ExprValueType ev_ResetDecisionFlag(EXPR_FUNC_ARGS);

ExprValueType ev_DecisionFlagReset(EXPR_FUNC_ARGS);
ExprValueType ev_OneDecisionFlagReset(EXPR_FUNC_ARGS);
ExprValueType ev_AllDecisionFlagsReset(EXPR_FUNC_ARGS);
ExprValueType ev_NoDecisionFlagReset(EXPR_FUNC_ARGS);

boolean ev_ChangeDecisionFlag_TokenType(ExprType& return_type, token_type** param_stack,
                                        int /*num_params*/);
ExprValueType ev_ChangeDecisionFlag(EXPR_FUNC_ARGS);

boolean ev_UndefDecisionFlag_TokenType(ExprType& return_type, token_type** param_stack,
                                       int /*num_params*/);
ExprValueType ev_UndefDecisionFlag(EXPR_FUNC_ARGS);

ExprValueType ev_DecisionFlagDef(EXPR_FUNC_ARGS);

#endif

