/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWavePmuTools.h
\par        Project:
               Multiwave
\brief      pmu
\author     Marten Wobst
\par        $Date: 2007-08-06 14:54:36 +0200 (Mon, 06 Aug 2007) $
\version    1.0
\par        $Revision: 2369 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/
      
#ifndef MULTIWAVE_PMU_8_TOOLS_H
#define MULTIWAVE_PMU_8_TOOLS_H

// diamond

#include <iostream>

// mw

#include "CSCMultiWaveSingletonManager.h"

// std


// class

class CSCMultiWaveEightPmuTools : public multiwave::extended::singeltonAbstract
{
	public:
			~CSCMultiWaveEightPmuTools();

	private:
	
			CSCMultiWaveEightPmuTools();
			static CSCMultiWaveEightPmuTools *m_instance;
};

#endif
