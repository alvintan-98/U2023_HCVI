#include "PhxUtils.h"          // Phoenix adapter card registers
#include "CSCMultiWaveEightDMMV4.h"
#include "CSCMultiWaveEightCard.h"

#include "CSCMultiWaveDLog.h"

using namespace multiwave;
using namespace multiwave::dmm;
using namespace multiwave::extended;
using namespace multiwave::memorysimulation;

/**
******************************************************************************

@brief CSCMultiWaveEightCardDMMV4

@param CSCMultiWaveEightCard *card

@return 

*****************************************************************************/

CSCMultiWaveEightCardDMMV4::CSCMultiWaveEightCardDMMV4(CSCMultiWaveCardPartsParamter_t *p) : CSCMultiWaveEightCardDMMV3(p)
{
	MW_LOG << "CSCMultiWaveEightCardDMMV4::CSCMultiWaveEightCardDMMV4" << (void*) p << MW_LOG_END;
}

/**
******************************************************************************

@brief ~CSCMultiWaveEightCardDMMV4

@param 

@return 

*****************************************************************************/

CSCMultiWaveEightCardDMMV4::~CSCMultiWaveEightCardDMMV4()
{
	MW_LOG << "CSCMultiWaveEightCardDMMV4::~CSCMultiWaveEightCardDMMV4" << MW_LOG_END;
}

/**
******************************************************************************

@brief initRegister

@param 

@return 

*****************************************************************************/

void CSCMultiWaveEightCardDMMV4::initRegister()
{
	m_register->CALS_TO_DMM_REL							= 0x19d0;
	
	m_register->CALS_TO_DMM_REL_BITS.REL_CAL_HI_GUARD	= 1<<0;
	m_register->CALS_TO_DMM_REL_BITS.REL_CAL_LO_GUARD	= 1<<1;
	m_register->CALS_TO_DMM_REL_BITS.REL_CAL_FH		= 1<<2;
	m_register->CALS_TO_DMM_REL_BITS.REL_CAL_FL		= 1<<3;
	m_register->CALS_TO_DMM_REL_BITS.REL_CAL_SL		= 1<<4;
	m_register->CALS_TO_DMM_REL_BITS.REL_CAL_SH		= 1<<5;
	m_register->CALS_TO_DMM_REL_BITS.CAL_LO_F_AGND		= 1<<6;
	m_register->CALS_TO_DMM_REL_BITS.REL_CAL_N		= 1<<7;
}

/**
******************************************************************************

@brief connect

@param connection_t c

@return 

*****************************************************************************/


void CSCMultiWaveEightCardDMMV4::connect(connection_t c)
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
							
		case VMEAS_CALN:  	wData = m_register->CALS_TO_DMM_REL_BITS.REL_CAL_SH | m_register->CALS_TO_DMM_REL_BITS.REL_CAL_N;           
							break;
										
		case VMEAS_RSENSE: 	wData = m_register->CALS_TO_DMM_REL_BITS.REL_CAL_SL | m_register->CALS_TO_DMM_REL_BITS.REL_CAL_SH; 		// 0x0030;
							break;
										
		case IMEAS_CALP: 	wData = m_register->CALS_TO_DMM_REL_BITS.REL_CAL_SH | m_register->CALS_TO_DMM_REL_BITS.REL_CAL_HI_GUARD; // 0x0021; 
							break;
										
		case RMEAS_KELVIN: 	wData = m_register->CALS_TO_DMM_REL_BITS.REL_CAL_SH | m_register->CALS_TO_DMM_REL_BITS.REL_CAL_FL | m_register->CALS_TO_DMM_REL_BITS.REL_CAL_LO_GUARD | m_register->CALS_TO_DMM_REL_BITS.REL_CAL_HI_GUARD; // 0x002b;
							break;
										
		case MEAS_DIFF:		wData = m_register->CALS_TO_DMM_REL_BITS.REL_CAL_FH | m_register->CALS_TO_DMM_REL_BITS.REL_CAL_HI_GUARD; // 0x0005; 
							break;
		
		default			: 
							std::ostringstream message;
								
							message << "CSCMultiWaveEightDMMV4::connect: wrong connection!";
								
							CSCErrorMultiWaveException e(message.str());
							e.setFormattedMessage(e.getFormat(), message.str().c_str());
								
							throw e;
						  	break;
	}
 
	wData |= rData ; 
	wData |= (~wData)<< 16 ; 
	
	m_card->writeReg(m_register->CALS_TO_DMM_REL,wData,0.0);  

        // If running on a Phoenix tester with D-adapter card, also close (or open)
        // the adapter card relays, and the DMM relays on the THCTL.  While the
        // above connect code manipulates individual relays on the Mwave card, it
        // is sufficient to open or close all 5 adapter card relays at once.

        csc::UINT32 slot = 0;
        m_card->getSlot(slot);  
        switch( c )
        {
                case OPEN:
                     PhxUtils::controlPhoenixAdapterRelays(slot, false);
                     PhxUtils::controlDVMRelays(slot, false);
                     break;

                case VMEAS_CALP:   
                case VMEAS_CALN:  
                case VMEAS_RSENSE:
                case IMEAS_CALP:  
                case RMEAS_KELVIN:
                case MEAS_DIFF:
                     PhxUtils::controlPhoenixAdapterRelays(slot, true);
                     PhxUtils::controlDVMRelays(slot, true);
                     break;
                
      // The default case is handled in the previous switch statement, no need
      // to issue the same error message twice.
                // default                        : 

        }  // switch c

}

