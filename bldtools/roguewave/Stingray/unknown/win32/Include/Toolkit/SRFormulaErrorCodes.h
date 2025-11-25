//---------*---------*---------*---------*---------*---------*---------*-----
//
// MODULE:		ErrorCodes.h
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
// PURPOSE:		Error code definitions
//
// COMMENTS:	
//
// UPDATE LOG:
//
//		XXX00	MM.DD.YY	<BUG#> - Description.
//
//				10.10.00	appropriated for generic formula engine by jimp
//---------*---------*---------*---------*---------*---------*---------*-----

#ifndef __ErrorCodes_h__
#define __ErrorCodes_h__


//---------*---------*---------*---------*---------*---------*---------*-----
//
// Base errors
//
//---------*---------*---------*---------*---------*---------*---------*-----
#define SRERR_NONE					0x0000
#define SRERR_SCAN_BASE				0x0000
#define SRERR_OPER_BASE				0x1000

//---------*---------*---------*---------*---------*---------*---------*-----
//
// Scanner errors
//
//---------*---------*---------*---------*---------*---------*---------*-----
#define SRERR_SCAN_NONE				SRERR_NONE
#define SRERR_SCAN_INTERNAL			SRERR_SCAN_BASE + 0x01
#define SRERR_SCAN_INVALIDEXPR		SRERR_SCAN_BASE + 0x02
#define SRERR_SCAN_			SRERR_SCAN_BASE + 0x01
#define SRERR_SCAN_			SRERR_SCAN_BASE + 0x01
#define SRERR_SCAN_			SRERR_SCAN_BASE + 0x01

//---------*---------*---------*---------*---------*---------*---------*-----
//
// Operator errors
//
//---------*---------*---------*---------*---------*---------*---------*-----
#define SRERR_OPER_NONE				SRERR_NONE
#define SRERR_OPER_INTERNAL			SRERR_OPER_BASE + 0x01
#define SRERR_OPER_ARGCOUNT			SRERR_OPER_BASE + 0x02
#define SRERR_OPER_ARGTYPE			SRERR_OPER_BASE + 0x03
#define SRERR_OPER_ARGOUTOFRANGE	SRERR_OPER_BASE + 0x04
#define SRERR_OPER_DIVIDEBYZERO		SRERR_OPER_BASE + 0x05
#define SRERR_OPER_MISSING_OPER		SRERR_OPER_BASE + 0x06
#define SRERR_OPER_MISMATCH_PARENS  SRERR_OPER_BASE + 0x07
//#define SRERR_OPER_			SRERR_OPER_BASE + 0x01

//---------*---------*---------*---------*---------*---------*---------*-----
//
//Error Literal Descriptions
//
//---------*---------*---------*---------*---------*---------*---------*-----
#define SRERR_DESC_MISMATCH_PARENS		_T("Mismatched Parens.")
#define SRERR_DESC_DIV_BY_ZERO			_T("Divide By Zero.")
#define SRERR_DESC_INVALID_EXPRESSION	_T("Invalid Expression.")
#define SRERR_DESC_MISSING_OPER			_T("Missing Operator.")
#endif // __ErrorCodes_h__
