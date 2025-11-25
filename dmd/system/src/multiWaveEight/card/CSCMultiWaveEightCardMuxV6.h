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
\par        $Date: 2007-12-06 08:56:49 +0100 (Thu, 06 Dec 2007) $
\version    1.0
\par        $Revision: 3239 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/

#ifndef MULTIWAVE_CARD_8_MUX_V6_IMP_H
#define MULTIWAVE_CARD_8_MUX_V6_IMP_H

// mw

#include "CSCMultiWaveEightCardMuxV5.h"

//

class CSCMultiWaveEightCardMuxV6 : public  CSCMultiWaveEightCardMuxV5
{
	public:
				CSCMultiWaveEightCardMuxV6(multiwave::CSCMultiWaveCardPartsParamter_t *);
				virtual ~CSCMultiWaveEightCardMuxV6();
				

				virtual void initRegister();
				virtual void initRelaySetups();
				std::string className() { return "CSCMultiWaveEightCardMuxV6"; }	
};


#endif


