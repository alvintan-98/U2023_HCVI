#include "CSCMultiWaveEightDMM.h"
#include "CSCMultiWaveEightCard.h"

#include "CSCMultiWaveDLog.h"

using namespace multiwave;
using namespace multiwave::dmm;
using namespace multiwave::extended;
using namespace multiwave::memorysimulation;

/**
******************************************************************************

@brief CSCMultiWaveEightCardDMM

@param CSCMultiWaveEightCard *card

@return 

*****************************************************************************/

CSCMultiWaveEightCardDMM::CSCMultiWaveEightCardDMM(CSCMultiWaveCardPartsParamter_t *p) : CSCMultiWaveCardParts(p)
{
	MW_LOG << "CSCMultiWaveEightCardDMM::CSCMultiWaveEightCardDMM" << (void*) p << MW_LOG_END;
}

/**
******************************************************************************

@brief ~CSCMultiWaveEightCardDMM

@param 

@return 

*****************************************************************************/

CSCMultiWaveEightCardDMM::~CSCMultiWaveEightCardDMM()
{
	MW_LOG << "CSCMultiWaveEightCardDMM::~CSCMultiWaveEightCardDMM" << MW_LOG_END;
}

/**
******************************************************************************

@brief initRegister

@param 

@return 

*****************************************************************************/

void CSCMultiWaveEightCardDMM::initRegister()
{
	m_register->CALS_TO_DMM_REL				= 0x9d0;
	
	m_register->CALS_TO_DMM_REL_BITS.REL_CAL_HI_GUARD	= 1<<0;
	m_register->CALS_TO_DMM_REL_BITS.REL_CAL_LO_GUARD	= 1<<1;
	m_register->CALS_TO_DMM_REL_BITS.REL_CAL_FH			= 1<<2;
	m_register->CALS_TO_DMM_REL_BITS.REL_CAL_FL			= 1<<3;
	m_register->CALS_TO_DMM_REL_BITS.REL_CAL_SL			= 1<<4;
	m_register->CALS_TO_DMM_REL_BITS.REL_CAL_SH			= 1<<5;
	m_register->CALS_TO_DMM_REL_BITS.CAL_LO_F_AGND		= 1<<6;
	m_register->CALS_TO_DMM_REL_BITS.REL_CAL_N			= 1<<7;
}

/**
******************************************************************************

@brief init

@param 

@return 

*****************************************************************************/

void CSCMultiWaveEightCardDMM::init()
{
	if(m_card->isOnline() == false)
	{
		normalMemoryLogic<csc::UINT32> 		*normalLogic = m_card->getLogic()->getNormal();
	
		((validRegister*)m_register->CALS_TO_DMM_REL)->setMemoryLogic(normalLogic);
	}
}

/**
******************************************************************************

@brief connect

@param connection_t c

@return 

*****************************************************************************/


void CSCMultiWaveEightCardDMM::connect(connection_t c)
{
	csc::UINT32 rData,wData;  
   
	
    m_card->readReg(m_register->CALS_TO_DMM_REL,rData,0.0);
    rData = rData & m_register->CALS_TO_DMM_REL_BITS.CAL_LO_F_AGND;   // restore K1      
	
	switch( c )
	{
		case OPEN:			wData = 0;
							break;
										
		case VMEAS_CALP:  	wData = m_register->CALS_TO_DMM_REL_BITS.REL_CAL_SH | m_register->CALS_TO_DMM_REL_BITS.REL_CAL_HI_GUARD;	// 0x0021;
							break;
										
		case VMEAS_RSENSE: 	wData = m_register->CALS_TO_DMM_REL_BITS.REL_CAL_SL | m_register->CALS_TO_DMM_REL_BITS.REL_CAL_SH; 		// 0x0030;
							break;
										
		case IMEAS_CALP: 	wData = m_register->CALS_TO_DMM_REL_BITS.REL_CAL_SH | m_register->CALS_TO_DMM_REL_BITS.REL_CAL_HI_GUARD; // 0x0021; 
							break;
										
		case RMEAS_KELVIN: 	wData = m_register->CALS_TO_DMM_REL_BITS.REL_CAL_SH | m_register->CALS_TO_DMM_REL_BITS.REL_CAL_FL | m_register->CALS_TO_DMM_REL_BITS.REL_CAL_LO_GUARD | m_register->CALS_TO_DMM_REL_BITS.REL_CAL_HI_GUARD; // 0x002b;
							break;
										
		case MEAS_DIFF:		wData = m_register->CALS_TO_DMM_REL_BITS.REL_CAL_FH | m_register->CALS_TO_DMM_REL_BITS.REL_CAL_HI_GUARD; // 0x0005; 
							break;
		
		default :  return;
	}
 
	wData |= rData ; 
	wData |= (~wData)<< 16 ; 
	
	m_card->writeReg(m_register->CALS_TO_DMM_REL,wData,0.0);  
}
