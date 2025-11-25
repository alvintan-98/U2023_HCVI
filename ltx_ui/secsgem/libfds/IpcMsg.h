/** \file
 **************************************************************************************************
 *
 * ABSTRACT:		
 *
 * FILE NAME:		$Workfile: log.h $
 *
 * FILE VERSION:	$Revision: 1.1 $  $Date: 2004/08/23 09:04:04 $
 *
 * PROJECT:			P030620 - LTX SECS GEM Integration
 *
 * REFERENCES:		
 *
 * NOTES:			None.
 *
 * MODIFICATION RECORD:
 *
 * $History: log.h $
 * 
 **************************************************************************************************
 */

#if !defined(AFX_IPCMSG_H__2AC418A8_3273_413C_ABCA_582E6490C77E__INCLUDED_)
#define AFX_IPCMSG_H__2AC418A8_3273_413C_ABCA_582E6490C77E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

// Library includes
#include <stdio.h>
#include <stdlib.h>
#include <string>

// Program includes
#include "fdstypes.h"

class IpcMsg  
{
public:
	void
	erase
	(
		void
	);

	int 
	getLen
	(
		void
	);

	int 
	getDataLen
	(
		void
	);

	char  
	getTag
	(
		void
	);

	const char * 
	getPtr
	(
		void
	);

	const char * 
	getDataPtr
	(
		void
	);

	void 
	append
	(
		const char *	pcText,
		unsigned		uLen
	);

	IpcMsg
	(
		void
	);

	IpcMsg
	(
		char			u8Tag
	);

	IpcMsg
	(
		char			u8Tag,
		char *			pcText,
		unsigned		uLen
	);
	virtual ~IpcMsg();

private:
	std::string			m_strBuffer;
};

#endif // !defined(AFX_IPCMSG_H__2AC418A8_3273_413C_ABCA_582E6490C77E__INCLUDED_)

/**************************************************************************************************
 *
 *			T H E   E N D
 *
 **************************************************************************************************
 */
