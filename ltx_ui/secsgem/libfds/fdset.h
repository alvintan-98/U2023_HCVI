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

#if !defined(AFX_CFdset_H__4BE0A652_22C8_4DF2_999D_0DCBA3F9834B__INCLUDED_)
#define AFX_CFdset_H__4BE0A652_22C8_4DF2_999D_0DCBA3F9834B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

// Library includes
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ctype.h>

// Program includes
#include "fdstypes.h"

#define	MAX_FILEDESC 20

class CFdset  
{
private:
	int				m_iMaxfd;
	fd_set			m_rfdsMaster;
	fd_set			m_rfdsCopy;

public:
	void 
	add
	(
		int				ifd
	);

	void 
	clear
	(
		void
	);

	fd_set * 
	getptr
	(
		void
	);

	int 
	getmax
	(
		void
	);

	bool
	isSet
	(
		int				ifd
	);

	void
	remove
	(
		int				ifd
	);

	void
	setmax
	(
		void
	);

	CFdset();
	virtual ~CFdset();

};

#endif // !defined(AFX_CFdset_H__4BE0A652_22C8_4DF2_999D_0DCBA3F9834B__INCLUDED_)
//////////////////////////////////////////////////////////////////////
//
//			T H E   E N D
//
//////////////////////////////////////////////////////////////////////
