//---------*---------*---------*---------*---------*---------*---------*-----
//
// MODULE:		SROpStack.h
//
// PROJECT:		SRGrid
//
// AUTHOR:		Ricky Pearson
//
// CREATED:		May 17, 2000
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
// PURPOSE:		Class definitions for stacks and stack items used in 
//				formula evaluation/reduction.
//
// COMMENTS:	
//
// UPDATE LOG:
//
//		XXX00	MM.DD.YY	<BUG#> - Description
//
//				10.10.00	appropriated for generic formula engine by jimp
//---------*---------*---------*---------*---------*---------*---------*-----

#ifndef __Stacks_H__
#define __Stacks_H__

#include "SRFormuladefines.h"

//---------*---------*---------*---------*---------*---------*---------*-----
//
// SRAbstractStackItem
//
//---------*---------*---------*---------*---------*---------*---------*-----
class SRAbstractStackItem
{
	// Construction / Destruction
public:
	SRAbstractStackItem(char * lpszToken);
	virtual ~SRAbstractStackItem();

	// Accessors
public:
	virtual char * GetToken();
protected:
	void SetToken(char * lpszToken);

	// Data members
public:
	SRAbstractStackItem* m_pNext;
protected:
	char * m_lpszToken;
};


//---------*---------*---------*---------*---------*---------*---------*-----
//
// SROperatorStackItem
//
//---------*---------*---------*---------*---------*---------*---------*-----

#define OPER_UNKNOWN	-1
#define OPER_MIN		 0
#define OPER_FUNCTION	 1
#define OPER_OPERATOR	 2
#define OPER_NOTOPERATOR 3
#define OPER_OPENPAREN	 4
#define OPER_CLOSEPAREN	 5
#define OPER_COMMA		 6
#define OPER_EOF		 7
#define OPER_MAX		 8

class SROperatorStackItem : public SRAbstractStackItem
{
	// Construcion / Destruction
public:
	SROperatorStackItem(char * lpszToken, int ot, int nOpCnt = 0);
	virtual ~SROperatorStackItem();

	// Operations
public:
	int GetOperationType();
	int	GetOperandCount();
	void SetOperandCount(int nCount);
	void IncrementOperandCount();
	void DecrementOperandCount();
protected:
	void SetOperationType(int ot);

	// Data members
protected:
	int m_nType;
	int	m_nOpCount;
};


//---------*---------*---------*---------*---------*---------*---------*-----
//
// SROperandStackItem
//
//---------*---------*---------*---------*---------*---------*---------*-----

// Operand types
#define OPAND_UNKNOWN		-1		// Indicates unknown/uninitialized operand type
#define OPAND_MIN			 0		// Used to verify operand type range
#define OPAND_A1_CELL		 1
#define OPAND_RC_CELL		 2
#define OPAND_A1_CELL_RANGE	 3
#define OPAND_RC_CELL_RANGE	 4
#define OPAND_NAMED_RANGE	 5
#define OPAND_INTEGER		 6
#define OPAND_FLOAT			 7
#define OPAND_EXPONENTIAL	 8
#define OPAND_HEXADECIMAL	 9
#define OPAND_STRING		10
#define OPAND_BOOLEAN		11
#define OPAND_MAX			12		// Used to verify operand type range

class SROperandStackItem : public SRAbstractStackItem
{
	// Construcion / Destruction
public:
	SROperandStackItem(char * lpszToken, int ot);
	virtual ~SROperandStackItem();

	// Operations
public:
	bool GetTokenAsBoolean(bool* p);
	bool GetTokenAsDouble(double* p);
	bool GetTokenAsInteger(int* p);
	bool GetLengthOfTokenAsString(int* p);
	bool GetTokenAsString(char * lpsz, int nSize);

	// Accessors
public:
	int GetOperandType();
protected:
	void SetOperandType(int ot);

	// Helpers
protected:
	double ExpToDouble(char * lpsz);
	int HexToInt(char * lpsz);
	int GetHexDigit(char c);

	// Data members
protected:
	int m_nOpType;
};


//---------*---------*---------*---------*---------*---------*---------*-----
//
// SROpStack
//
//---------*---------*---------*---------*---------*---------*---------*-----
class SROpStack
{
	// Construcion / Destruction
public:
	SROpStack();
	~SROpStack();

	// Operations
public:
	void Push(SRAbstractStackItem* pItem);
	SRAbstractStackItem* Pop();
	SRAbstractStackItem* Peek();

	int GetStackLength();

	// Data members
protected:
	SRAbstractStackItem* m_pTop;
};


#endif //__Stacks_H__
