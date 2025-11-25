  /******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveCommonTypes.h
\par        Project:
               Multiwave
\brief      ...
\author     Marten Wobst
\par        $Date: 2007-07-11 15:00:03 +0200 (Wed, 11 Jul 2007) $
\version    1.0
\par        $Revision: 2269 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/
#pragma once
#include "CSCBasicTypes.h"

namespace multiwave
{
	typedef struct
	{
		csc::UINT32	revision;
		csc::UINT32	version;
		csc::UINT32	build;
		csc::UINT32	svnVersion;
		csc::UINT32	svnVersionYear;
		csc::UINT32	svnVersionDate;
		csc::UINT32	svnVersionTime;
		csc::UINT32	buildVersionYear;
		csc::UINT32	buildVersionDate;
		csc::UINT32	buildVersionTime;
		
	} interfaceInformations_t;
}


