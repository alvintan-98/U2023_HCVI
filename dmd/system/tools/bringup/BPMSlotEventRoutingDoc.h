// BPMSlotEventRoutingDoc: interface for the CSCBPMSlotEventRoutingDoc class.
//
//////////////////////////////////////////////////////////////////////

#ifndef BPMSLOTEVENTROUTING_DOC
#define BPMSLOTEVENTROUTING_DOC


#include "InteractDoc.h"
#include "InstDIBU.h"
#include "core/testerbus/hwaccess/RegisterBus.h"
#include "system/include/common/CSCBasicTypes.h"
#include "system/include/services/DIBUCardImp.h"
#include "system/include/services/DIBURegDef.h"
#include "system/include/services/CardImpBase.h"
#include "system/include/services/BPMInterface.h"
#include "system/include/services/BPMSpiInterfaceImp.h"
#include "core/testerbus/instrument/InstrumentInfo.h"
#include "system/include/common/idTranslations.h"
#include "system/include/services/BPMI2cInterfaceImp.h"

#define BPM_TARGET_INSTRUMENTS 10

class CSCBPMSlotEventRoutingDoc:public CSCInteractDoc
{
    DECLARE_DYNAMIC_CLASS(CSCBPMSlotEventRoutingDoc);

  public:
    CSCBPMSlotEventRoutingDoc()
    {
    };
    CSCBPMSlotEventRoutingDoc(CSCInstDIBU* pInstDIBU);

    virtual ~ CSCBPMSlotEventRoutingDoc();

    virtual void DataFromHw();
    virtual void DataToHw();
    
    void Init();

	void setEventRouting( int          targetEvent,
			      unsigned int sourceInst,
			      unsigned int sourceEvent );

	void getEventRouting( int targetEvent,
			      unsigned int& sourceInst,
			      unsigned int& sourceEvent )
		{
			sourceInst = m_TargEvents[targetEvent].srcInst ;
			sourceEvent = m_TargEvents[targetEvent].srcEvnt ;
		}


	void setEventDelay( unsigned int uiEvent, unsigned int uiDelayCount );
	
	void getEventDelay( unsigned int uiEvent, unsigned int& uiDelayCount ) 
		{ 
			uiDelayCount = m_TargEvents[uiEvent].DelayCount; 
		}

	void setSyncMode( unsigned int uiEvent, bool  bSynch );
	void getSyncMode( unsigned int uiEvent, bool& bSynch ) { bSynch = m_TargEvents[uiEvent].Synch; }

	CSCInstDIBU::EventRouting m_TargEvents[BPM_TARGET_INSTRUMENTS];
};

#endif // BPMSLOTEVENTROUTING_DOC
