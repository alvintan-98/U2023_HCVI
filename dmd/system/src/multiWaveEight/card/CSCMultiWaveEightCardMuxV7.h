/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       MultiWaveEightCardMuxv7.h
\par        Project:
               Multiwave
\brief      mux
\author     Marten Wobst
\par        $Date: 2008-04-30 08:28:51 +0200 (Wed, 30 Apr 2008) $
\version    1.0
\par        $Revision: 3627 $
\par        $Source:   $
\par        $Header:   $


Detailed file description

******************************************************************************
*/

#ifndef MULTIWAVE_CARD_8_MUX_V7_IMP_H
#define MULTIWAVE_CARD_8_MUX_V7_IMP_H

#include "CSCMultiWaveEightCardMuxV6.h"

// class
class CSCMultiWaveEightCardMuxV7 : public CSCMultiWaveEightCardMuxV6
{
public:
	CSCMultiWaveEightCardMuxV7(multiwave::CSCMultiWaveCardPartsParamter_t *);
	virtual ~CSCMultiWaveEightCardMuxV7();

	void initRelaySetups();
	std::string className() { return "CSCMultiWaveEightCardMuxV7"; }
};
#endif
