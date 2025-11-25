/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveFilterTools.h
\par        Project:
               Multiwave
\brief      ...
\author     Marten Wobst
\par        $Date: 2006-02-21 13:26:17 +0100 (Tue, 21 Feb 2006) $
\version    1.0
\par        $Revision: 508 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/
      
#ifndef MULTIWAVE_FILTER_8_TOOLS_H
#define MULTIWAVE_FILTER_8_TOOLS_H

// diamond

#include <iostream>

// mw

#include "CSCMultiWaveSingletonManager.h"

// std


// class

class CSCMultiWaveEightFilterTools : public multiwave::extended::singeltonAbstract
{
	public:
	    ~CSCMultiWaveEightFilterTools();
	private:
	
			CSCMultiWaveEightFilterTools();
			static CSCMultiWaveEightFilterTools *m_instance;
};

#endif
