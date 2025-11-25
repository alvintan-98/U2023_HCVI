/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       MultiWaveType.h
\par        Project:
               Multiwave
\brief      Type
\author     Marten Wobst
\par        $Date: 2007-06-29 11:41:14 +0200 (Fri, 29 Jun 2007) $
\version    1.0
\par        $Revision: 2224 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/

#ifndef CSC_MULTIWAVE_MULTIWAVE_8_TYPE_H
#define CSC_MULTIWAVE_MULTIWAVE_8_TYPE_H

// mw

#include "CSCMultiWaveTypeGenerator.h"

class CSCMultiWaveType : public CSCMultiWaveTypeGenerator 
{
	public:	CSCMultiWaveType( CSCRM_ResMapInterface *rsMap );
			~CSCMultiWaveType();
                        
		// help for appl (obsolete)
		
		CSCMultiWaveType *awg() 		{ return this; }
		CSCMultiWaveType *acp() 		{ return this; }
};

#endif 


