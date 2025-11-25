#ifndef ASMsg_h_included
#define ASMsg_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       ASMsg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           4/6/2004
//
//  Author:         Armen Margaryan
//
//  Description:    Represents the user-level SECSII message
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           4/6/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "TypeDef.h"
#include "secsapi.h"

/**
* Represents the user-level SECSII message
*/
class ASMsg
{
public:	
	
	/**
	* SECS II message header
	*/
	struct Hdr
	{
		/**
		* Stream number
		*/
		SECS_BYTE S;
		
		/**
		* Function number
		*/
		SECS_BYTE F;

		/**
		* Reply W bit
		*/
		SECS_BIT  W;

		/**
		* Ticket number
		*/
		uint32	  T;
	}hdr;

	/**
	* SECS II message content
	*/
    CDataItem data;

	/**
	* Constructor
	*/
	ASMsg()
	{
		hdr.S = 0; 
		hdr.F = 0; 
		hdr.W = 0; 
		hdr.T = 0;
	}
};

#endif // #ifndef ASMsg_h_included

