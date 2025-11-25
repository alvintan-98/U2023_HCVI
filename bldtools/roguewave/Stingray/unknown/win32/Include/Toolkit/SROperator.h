//---------*---------*---------*---------*---------*---------*---------*-----
//
// MODULE:		SROperator.h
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
// PURPOSE:		Class definitions for the operator objects used in formula
//				evaluation/reduction.
//
// COMMENTS:	
//
// UPDATE LOG:
//
//		XXX00	MM.DD.YY	<BUG#> - Description.
//
//				10.10.00	appropriated for generic formula engine by jimp
//---------*---------*---------*---------*---------*---------*---------*-----

#ifndef __SROperator_h__
#define __SROperator_h__

#include "SROpStack.h"

//---------*---------*---------*---------*---------*---------*---------*-----
//
// Mathematical constants
//
//---------*---------*---------*---------*---------*---------*---------*-----
#define SR_PI 3.14159265358979323846
#define SR_EULER 2.71828182845904523536


//---------*---------*---------*---------*---------*---------*---------*-----
//
// Formula type enums
//
//---------*---------*---------*---------*---------*---------*---------*-----
enum
{
	SR_FORMULATYPE_ABS = 1,
	SR_FORMULATYPE_ACOS,
	SR_FORMULATYPE_ACOSH,
	SR_FORMULATYPE_ADD,
	SR_FORMULATYPE_AND,
	SR_FORMULATYPE_ASIN,
	SR_FORMULATYPE_ASINH,
	SR_FORMULATYPE_ATAN,
	SR_FORMULATYPE_ATANH,
	SR_FORMULATYPE_BITWISEAND,
	SR_FORMULATYPE_BITWISENOT,
	SR_FORMULATYPE_BITWISEOR,
	SR_FORMULATYPE_BITWISEXOR,
	SR_FORMULATYPE_CEILING,
	SR_FORMULATYPE_CLEAN,
	SR_FORMULATYPE_COMBINATION,
	SR_FORMULATYPE_COS,
	SR_FORMULATYPE_COSH,
	SR_FORMULATYPE_COT,	  //co-tangent = 1/tan(x)
	SR_FORMULATYPE_CSC,   //co-secant = 1/sin(x)
	SR_FORMULATYPE_DEGREES,
	SR_FORMULATYPE_DIVIDE,
	SR_FORMULATYPE_EQUAL,
	SR_FORMULATYPE_EVEN,
	SR_FORMULATYPE_EXACT,
	SR_FORMULATYPE_EXP,
	SR_FORMULATYPE_FACTORIAL,
	SR_FORMULATYPE_FALSE,
	SR_FORMULATYPE_FLOOR,
	SR_FORMULATYPE_GREATERTHAN,
	SR_FORMULATYPE_IF,
	SR_FORMULATYPE_INT,
	SR_FORMULATYPE_LEFT,
	SR_FORMULATYPE_LEFTSHIFT,
	SR_FORMULATYPE_LESSTHAN,
	SR_FORMULATYPE_LN,
	SR_FORMULATYPE_LOG,
	SR_FORMULATYPE_LOWER,
	SR_FORMULATYPE_MID,
	SR_FORMULATYPE_MODULO,
	SR_FORMULATYPE_MULTIPLY,
	SR_FORMULATYPE_NEAREST,
	SR_FORMULATYPE_NOT,
	SR_FORMULATYPE_NOTEQUAL,
	SR_FORMULATYPE_ODD,
	SR_FORMULATYPE_OR,
	SR_FORMULATYPE_PERMUTATION,
	SR_FORMULATYPE_PI,
	SR_FORMULATYPE_POWER,
	SR_FORMULATYPE_PROPER,
	SR_FORMULATYPE_RADIANS,
	SR_FORMULATYPE_REPLACE,
	SR_FORMULATYPE_RIGHT,
	SR_FORMULATYPE_RIGHTSHIFT,
	SR_FORMULATYPE_ROOT,
	SR_FORMULATYPE_ROUND,
	SR_FORMULATYPE_ROUNDDOWN,
	SR_FORMULATYPE_ROUNDUP,
	SR_FORMULATYPE_SEC,          //SECANT
	SR_FORMULATYPE_SIGN,
	SR_FORMULATYPE_SIN,
	SR_FORMULATYPE_SINH,
	SR_FORMULATYPE_SQRT,
	SR_FORMULATYPE_SUBSTITUTE,
	SR_FORMULATYPE_SUBTRACT,
	SR_FORMULATYPE_TAN,
	SR_FORMULATYPE_TANH,
	SR_FORMULATYPE_TRIM,
	SR_FORMULATYPE_TRUE,
	SR_FORMULATYPE_UPPER,
	SR_FORMULATYPE_XOR
};


//---------*---------*---------*---------*---------*---------*---------*-----
//
// Abstract Operators
//
//---------*---------*---------*---------*---------*---------*---------*-----

//---------*---------*---------*---------*---------*---------*---------*-----
//
// SRAbstractOperator
//
//---------*---------*---------*---------*---------*---------*---------*-----

class SRAbstractOperator
{
	// Construction / destruction
public:
	SRAbstractOperator(int nType);
	virtual ~SRAbstractOperator();

	// Operations
public:
	virtual void PushOperand(SROperandStackItem* pItem);

	// Overrides
public:
	virtual bool Execute();
	virtual SROperandStackItem* GetResult();

	// Error checking
public:
	UINT GetError();
protected:
	void ClearError();
	void SetError(UINT nErr);

	// Operand retrieval
protected:
	bool PopAsBoolean(bool* p);
	bool PopAsDouble(double* p);
	bool PopAsInteger(int* p);
	bool PopAsString(char ** p, int* n);

	// Helpers
protected:
	bool VerifyOpCount();

	// Data members
protected:
	SROpStack	m_stack;
	UINT		m_nError;
	int			m_nType;
};


//---------*---------*---------*---------*---------*---------*---------*-----
//
// SRAbstractLogicalOperator
//
//---------*---------*---------*---------*---------*---------*---------*-----

class SRAbstractLogicalOperator : public SRAbstractOperator
{
	// Construction / destruction
public:
	SRAbstractLogicalOperator(int nType);
	virtual ~SRAbstractLogicalOperator();

	// Operations
public:
	virtual SROperandStackItem* GetResult();

	// Data members
protected:
	bool m_bValue;
};


//---------*---------*---------*---------*---------*---------*---------*-----
//
// SRAbstractNumericalOperator
//
//---------*---------*---------*---------*---------*---------*---------*-----

class SRAbstractNumericalOperator : public SRAbstractOperator
{
	// Construction / destruction
public:
	SRAbstractNumericalOperator(int nType);
	virtual ~SRAbstractNumericalOperator();

	// Operations
public:
	virtual SROperandStackItem* GetResult();

	// Data members
protected:
	double m_dValue;
};


//---------*---------*---------*---------*---------*---------*---------*-----
//
// SRAbstractTextOperator
//
//---------*---------*---------*---------*---------*---------*---------*-----

class SRAbstractTextOperator : public SRAbstractOperator
{
	// Construction / destruction
public:
	SRAbstractTextOperator(int nType);
	virtual ~SRAbstractTextOperator();

	// Operations
public:
	virtual SROperandStackItem* GetResult();

	// Data members
protected:
	char * m_lpszValue;
};


//---------*---------*---------*---------*---------*---------*---------*-----
//
// Bitwise Operators
//
//---------*---------*---------*---------*---------*---------*---------*-----

//---------*---------*---------*---------*---------*---------*---------*-----
//
// SRBitwiseOperator
//
//---------*---------*---------*---------*---------*---------*---------*-----

class SRBitwiseOperator : public SRAbstractNumericalOperator
{
	// Construction / destruction
public:
	SRBitwiseOperator(int nType);
	virtual ~SRBitwiseOperator();

	// Operations
public:
	virtual bool Execute();
};


//---------*---------*---------*---------*---------*---------*---------*-----
//
// SRShiftOperator
//
//---------*---------*---------*---------*---------*---------*---------*-----

class SRShiftOperator : public SRAbstractNumericalOperator
{
	// Construction / destruction
public:
	SRShiftOperator(int nType);
	virtual ~SRShiftOperator();

	// Operations
public:
	virtual bool Execute();
};


//---------*---------*---------*---------*---------*---------*---------*-----
//
// Logical Operators
//
//---------*---------*---------*---------*---------*---------*---------*-----

//---------*---------*---------*---------*---------*---------*---------*-----
//
// SRBooleanOperator
//
//---------*---------*---------*---------*---------*---------*---------*-----

class SRBooleanOperator : public SRAbstractLogicalOperator
{
	// Construction / destruction
public:
	SRBooleanOperator(int nType);
	virtual ~SRBooleanOperator();

	// Operations
public:
	virtual bool Execute();
};


//---------*---------*---------*---------*---------*---------*---------*-----
//
// SRComparisonOperator
//
//---------*---------*---------*---------*---------*---------*---------*-----

class SRComparisonOperator : public SRAbstractLogicalOperator
{
	// Construction / destruction
public:
	SRComparisonOperator(int nType);
	virtual ~SRComparisonOperator();

	// Operations
public:
	virtual bool Execute();
};


//---------*---------*---------*---------*---------*---------*---------*-----
//
// SRConditionalOperator
//
//---------*---------*---------*---------*---------*---------*---------*-----

class SRConditionalOperator : public SRAbstractOperator
{
	// Construction / destruction
public:
	SRConditionalOperator(int nType);
	virtual ~SRConditionalOperator();

	// Operations
public:
	virtual bool Execute();
	virtual SROperandStackItem* GetResult();
};


//---------*---------*---------*---------*---------*---------*---------*-----
//
// Math and Trigonometry Operators
//
//---------*---------*---------*---------*---------*---------*---------*-----

//---------*---------*---------*---------*---------*---------*---------*-----
//
// SRArithmeticOperator
//
//---------*---------*---------*---------*---------*---------*---------*-----

class SRArithmeticOperator : public SRAbstractNumericalOperator
{
	// Construction / destruction
public:
	SRArithmeticOperator(int nType);
	virtual ~SRArithmeticOperator();

	// Operations
public:
	virtual bool Execute();
};


//---------*---------*---------*---------*---------*---------*---------*-----
//
// SRLogOperator
//
//---------*---------*---------*---------*---------*---------*---------*-----

class SRLogOperator : public SRAbstractNumericalOperator
{
	// Construction / destruction
public:
	SRLogOperator(int nType);
	virtual ~SRLogOperator();

	// Operations
public:
	virtual bool Execute();

	// Helpers
protected:
	double Log(double num, double base);
};


//---------*---------*---------*---------*---------*---------*---------*-----
//
// SRMathOperator
//
//---------*---------*---------*---------*---------*---------*---------*-----

class SRMathOperator : public SRAbstractNumericalOperator
{
	// Construction / destruction
public:
	SRMathOperator(int nType);
	virtual ~SRMathOperator();

	// Operations
public:
	virtual bool Execute();

	// Helpers
protected:
	double Power(double dBase, double dPower);
};


//---------*---------*---------*---------*---------*---------*---------*-----
//
// SRModuloOperator
//
//---------*---------*---------*---------*---------*---------*---------*-----

class SRModuloOperator: public SRAbstractNumericalOperator
{
	// Construction / destruction
public:
	SRModuloOperator();
	virtual ~SRModuloOperator();

	// Operations
public:
	virtual bool Execute();
};


//---------*---------*---------*---------*---------*---------*---------*-----
//
// SRPiOperator
//
//---------*---------*---------*---------*---------*---------*---------*-----

class SRPiOperator : public SRAbstractNumericalOperator
{
	// Construction / destruction
public:
	SRPiOperator();
	virtual ~SRPiOperator();

	// Operations
public:
	virtual bool Execute();
};


//---------*---------*---------*---------*---------*---------*---------*-----
//
// SRProbabilityOperator
//
//---------*---------*---------*---------*---------*---------*---------*-----

class SRProbabilityOperator : public SRAbstractNumericalOperator
{
	// Construction / destruction
public:
	SRProbabilityOperator(int nType);
	virtual ~SRProbabilityOperator();

	// Operations
public:
	virtual bool Execute();

	// Helpers
protected:
	double Combination(long n, long k);
	double Factorial(long n);
	double Permutation(long n, long k);
};


//---------*---------*---------*---------*---------*---------*---------*-----
//
// SRRoundOperator
//
//---------*---------*---------*---------*---------*---------*---------*-----

class SRRoundOperator : public SRAbstractNumericalOperator
{
	// Construction / destruction
public:
	SRRoundOperator(int nType);
	virtual ~SRRoundOperator();

	// Operations
public:
	virtual bool Execute();

	// Helpers
protected:
	int Ceiling(double dValue, int nSig);
	int Floor(double dValue, int nSig);
	double Round(double dValue, int nSig);
	double RoundDown(double dValue, int nSig);
	double RoundUp(double dValue, int nSig);
};


//---------*---------*---------*---------*---------*---------*---------*-----
//
// SRTrigOperator
//
//---------*---------*---------*---------*---------*---------*---------*-----

class SRTrigOperator : public SRAbstractNumericalOperator
{
	// Construction / destruction
public:
	SRTrigOperator(int nType);
	virtual ~SRTrigOperator();

	// Operations
public:
	virtual bool Execute();

};


//---------*---------*---------*---------*---------*---------*---------*-----
//
// Text Operators
//
//---------*---------*---------*---------*---------*---------*---------*-----

//---------*---------*---------*---------*---------*---------*---------*-----
//
// SRStringCaseOperator
//
//---------*---------*---------*---------*---------*---------*---------*-----

class SRStringCaseOperator : public SRAbstractTextOperator
{
	// Construction / destruction
public:
	SRStringCaseOperator(int nType);
	virtual ~SRStringCaseOperator();

	// Operations
public:
	virtual bool Execute();
};


//---------*---------*---------*---------*---------*---------*---------*-----
//
// SRStringCompareOperator
//
//---------*---------*---------*---------*---------*---------*---------*-----

class SRStringCompareOperator : public SRAbstractLogicalOperator
{
	// Construction / destruction
public:
	SRStringCompareOperator();
	virtual ~SRStringCompareOperator();

	// Operations
public:
	virtual bool Execute();
};


//---------*---------*---------*---------*---------*---------*---------*-----
//
// SRStringManipOperator
//
//---------*---------*---------*---------*---------*---------*---------*-----

class SRStringManipOperator : public SRAbstractTextOperator
{
	// Construction / destruction
public:
	SRStringManipOperator(int nType);
	virtual ~SRStringManipOperator();

	// Operations
public:
	virtual bool Execute();

	// Helpers
protected:
	bool IsPrintable(char c);
	bool IsSpace(char c);
};


//---------*---------*---------*---------*---------*---------*---------*-----
//
// SRSubstringOperator
//
//---------*---------*---------*---------*---------*---------*---------*-----

class SRSubstringOperator : public SRAbstractTextOperator
{
	// Construction / destruction
public:
	SRSubstringOperator(int nType);
	virtual ~SRSubstringOperator();

	// Operations
public:
	virtual bool Execute();
};


//---------*---------*---------*---------*---------*---------*---------*-----
//
// Object Factory
//
//---------*---------*---------*---------*---------*---------*---------*-----

//---------*---------*---------*---------*---------*---------*---------*-----
//
// SROperatorFactory
//
//---------*---------*---------*---------*---------*---------*---------*-----

class SROperatorFactory
{
	// Operations
public:
	SRAbstractOperator* GetOperator(char * lpszToken);

	// Helpers
protected:
	int GetOperatorType(char * lpszToken);

};

#endif //__SROperator_h__
