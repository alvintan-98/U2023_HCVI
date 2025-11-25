/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       MultiWaveEightCardMux.h
\par        Project:
               Multiwave
\brief      mux
\author     Marten Wobst
\par        $Date: 2007-09-25 16:01:55 +0200 (Tue, 25 Sep 2007) $
\version    1.0
\par        $Revision: 2614 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/

#ifndef MULTIWAVE_CARD_8_MUX_V5_IMP_H
#define MULTIWAVE_CARD_8_MUX_V5_IMP_H

// mw

#include "CSCMultiWaveEightCardMux.h"

//

class CSCMultiWaveEightCardMuxV5 : public  CSCMultiWaveEightCardMux
{
	public:
				CSCMultiWaveEightCardMuxV5(multiwave::CSCMultiWaveCardPartsParamter_t *);
				virtual ~CSCMultiWaveEightCardMuxV5();
				

				virtual void initRegister();
				virtual void initRelaySetups();
				std::string className() { return "CSCMultiWaveEightCardMuxV5"; }	
};


#endif


