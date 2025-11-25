//---------*---------*---------*---------*---------*---------*---------*-----
//
// MODULE:		SRFormulaScanner.h
//
// PROJECT:		SRGrid
//
// AUTHOR:		Ricky Pearson
//
// CREATED:		May 18, 2000
//
// MODIFIED:	
//
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
//              All rights reserved.
//
//				No part of this source code may be copied, modified or 
//				reproduced in any form without retaining the above copy-
//				right notice.  This source code, or source code derived 
//				from it, may not be redistributed without express written 
//				permission of Stingray Software.
//
// PURPOSE:		Formula scanner (lexer)
//
// COMMENTS:	
//
// UPDATE LOG:
//
//		XXX00	MM.DD.YY	<BUG#> - Description.
//
//				10.10.00	appropriated for generic formula engine by jimp
//---------*---------*---------*---------*---------*---------*---------*-----

#ifndef __SRFormulaScanner_h__
#define __SRFormulaScanner_h__

#include "SROpStack.h"
#include "SROperator.h"
#include <wchar.h>


//---------*---------*---------*---------*---------*---------*---------*-----
//
// Operator precedence
//
//---------*---------*---------*---------*---------*---------*---------*-----

#define SR_OP_PRECEDENCE_ARRAY					210	// []
#define SR_OP_PRECEDENCE_LOGICALNOT				200	// !
#define SR_OP_PRECEDENCE_BITWISENOT				190	// ~
#define SR_OP_PRECEDENCE_MULTIPLY				180	// *
#define SR_OP_PRECEDENCE_DIVIDE					170	// /
#define SR_OP_PRECEDENCE_MODULO					160	// %
#define SR_OP_PRECEDENCE_ADD					150	// +
#define SR_OP_PRECEDENCE_SUBTRACT				140	// - 
#define SR_OP_PRECEDENCE_LEFTSHIFT				130	// <<
#define SR_OP_PRECEDENCE_RIGHTSHIFT				120	// >>
#define SR_OP_PRECEDENCE_LESSTHAN				110	// <
#define SR_OP_PRECEDENCE_LESSTHANOREQUAL		100	// <=
#define SR_OP_PRECEDENCE_GREATERTHAN			90	// >
#define SR_OP_PRECEDENCE_GREATERTHANOREQUAL		80	// >=
#define SR_OP_PRECEDENCE_EQUAL					70	// ==
#define SR_OP_PRECEDENCE_NOTEQUAL				60	// != or <>
#define SR_OP_PRECEDENCE_BITWISEAND				50	// &
#define SR_OP_PRECEDENCE_BITWISEXOR				40	// ^  
#define SR_OP_PRECEDENCE_BITWISEOR				30	// |
#define SR_OP_PRECEDENCE_LOGICALAND				20	// &&
#define SR_OP_PRECEDENCE_LOGICALOR				10	// ||


//---------*---------*---------*---------*---------*---------*---------*-----
//
// SRFormulaScanner
//
//---------*---------*---------*---------*---------*---------*---------*-----

class SRFormulaScanner
{
	// Construction / destruction
public:
	SRFormulaScanner();
	~SRFormulaScanner();

	// Operations
public:
	bool PushOperator(char * lpszToken, int ot, int cnt);
	bool PushOperator(SROperatorStackItem* pItem);
	bool PushOperand(char * lpszToken, int ot);
	bool PushOperand(SROperandStackItem* pItem);
	bool Reduce(SROperatorStackItem* pItem);
	void Reset();

	// Return value
public:
	bool IsValid();
	int  lex(_TCHAR *formula);
	bool GetResult(_TCHAR ** lpsz);
	char *input_buffer;
	char *lbuf;
//#ifdef _UNICODE
	wchar_t *formula;
//#else
//	char *formula;
//#endif
	// Error handling
public:
	void GetErrDescription(_TCHAR **);
	UINT GetError();
	void ClearError();
	void SetError(UINT nErr);


	// Helpers
protected:
	bool IsValidDoubleOperator(int nFirst, int nSecond);
	int GetOperatorPrecedence(char * lpsz);
	bool EvalOperator(SROperatorStackItem* pOpItem);
	bool ReduceAll();
	bool ReduceOperators(SROperatorStackItem* pItem = NULL);
	bool ReduceFunction();

	// Data members
protected:
	SROpStack m_operators;
	SROpStack m_operands;
	SROperatorFactory m_OpFactory;
	UINT m_nError;

	enum
	{
		push_start,
		push_operator,
		push_operand
	} m_nLastPush;

	bool m_bReducing;
	int m_nLastOperator;
};


#endif //__SRFormulaScanner_h__
