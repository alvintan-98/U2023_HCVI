#include "CSCMultiWaveEightCard.h"
#include "CSCMultiWaveTypeMux.h"
#include "CSCMultiWaveDLog.h"
#include "CSCMultiWaveEightCardMux.h"
#include "CSCMultiWaveType.h"

//std

#include <algorithm>

using namespace multiwave;
using namespace multiwave::extended;
using namespace CSC::DMD;

/**
******************************************************************************

@brief CSCMultiWaveTypeMux

@param CSCMultiWaveType *type

@return

*****************************************************************************/

CSCMultiWaveTypeMux::CSCMultiWaveTypeMux(CSCMultiWaveType *type)
{
	MW_LOG << "CSCMultiWaveTypeMux::CSCMultiWaveTypeMux" << (void*)type << MW_LOG_END;
	
	m_type		= type;
}

/**
******************************************************************************

@brief ~CSCMultiWaveTypeMux

@param 

@return

*****************************************************************************/

CSCMultiWaveTypeMux::~CSCMultiWaveTypeMux()
{
	MW_LOG << "CSCMultiWaveTypeMux::~CSCMultiWaveTypeMux" << MW_LOG_END;
}

/**
******************************************************************************

@brief connect

@param csc::UINT32 signalId,multiwave::mux::linkPath_t path,multiwave::mux::path_t mode

chan_type =  0 : Both ADC and DAC channels
          =  1 : ADC channels only
          = -1 : DAC channels only

@return

*****************************************************************************/

void CSCMultiWaveTypeMux::connect(csc::UINT32 signalId,CSC::DMD::CSCLinkPath path,CSC::DMD::CSCMuxPath mode, int chan_type)
{
	MW_LOG << "CSCMultiWaveTypeMux::connect" <<  signalId << (unsigned int)path << (unsigned int)mode << MW_LOG_END;

	// check
	
	static rtyped_class<CSCLinkPath> linkPathMode[] = 
	{
		rtyped_class<CSCLinkPath>(SIGNAL_PATH_LF,"SIGNAL_PATH_LF"),
		rtyped_class<CSCLinkPath>(SIGNAL_PATH_HF,"SIGNAL_PATH_HF"),
		rtyped_class<CSCLinkPath>(PMU_PATH,"PMU_PATH"),
		rtyped_class<CSCLinkPath>(CAL_BUS,"CAL_BUS"),
		rtyped_class<CSCLinkPath>(GND_SENSE,"GND_SENSE"),
		rtyped_class<CSCLinkPath>()
	};
	
	if(checkEnumerations<CSCLinkPath>(linkPathMode,path) == false)
	{
		std::ostringstream message;
		message << "connect: Wrong LinkPath, valid values are ( " << getEnumerationNames(linkPathMode) << ")";
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}  
	
	// 
	
	// check
	
	static rtyped_class<CSCMuxPath> muxPathMode[] = 
	{
		rtyped_class<CSCMuxPath>(MUX_DIFFERENTIAL,"MUX_DIFFERENTIAL"),
		rtyped_class<CSCMuxPath>(MUX_SINGLE_P,"MUX_SINGLE_P"),
		rtyped_class<CSCMuxPath>(MUX_SINGLE_N,"MUX_SINGLE_N"),
		rtyped_class<CSCMuxPath>(MUX_LOOP_BACK,"MUX_LOOP_BACK"),
		rtyped_class<CSCMuxPath>(MUX_LOOP_BACK_P,"MUX_LOOP_BACK_P"),
		rtyped_class<CSCMuxPath>(MUX_LOOP_BACK_N,"MUX_LOOP_BACK_N"),
		rtyped_class<CSCMuxPath>(MUX_KELVIN_P,"MUX_KELVIN_P"),
		rtyped_class<CSCMuxPath>(MUX_KELVIN_N,"MUX_KELVIN_N"),
		rtyped_class<CSCMuxPath>(MUX_KELVIN_DIFF,"MUX_KELVIN_DIFF"),
		rtyped_class<CSCMuxPath>(MUX_EXTERN,"MUX_EXTERN"),
		rtyped_class<CSCMuxPath>(MUX_INTERN,"MUX_INTERN"),
		rtyped_class<CSCMuxPath>(MUX_DISCONNECT,"MUX_DISCONNECT"),
		rtyped_class<CSCMuxPath>(MUX_VCM_SENSE_INTERN,"MUX_VCM_SENSE_INTERN"),
		rtyped_class<CSCMuxPath>(MUX_VCM_SENSE_EXTERN,"MUX_VCM_SENSE_EXTERN"),
		rtyped_class<CSCMuxPath>()
	};
	
	if(checkEnumerations<CSCMuxPath>(muxPathMode,mode) == false)
	{
		std::ostringstream message;
		message << "connect: Wrong MuxPath, valid values are ( " << getEnumerationNames(muxPathMode) << ")";
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
	
	// 
	
	multiWaveCards_t	cards		= m_type->getCards();
	csc::UINT32		    cardCount	= m_type->getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->mux()->connect(signalId,path,mode, chan_type);
	}
}
