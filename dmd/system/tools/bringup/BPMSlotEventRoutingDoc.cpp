// BPMSlotEventRoutingDoc.cpp: implementation of the CSCBPMSlotEventRoutingDoc class.
//
//////////////////////////////////////////////////////////////////////

#include "BPMSlotEventRoutingDoc.h"
#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BPMSlotEventRoutingView.h"


using namespace std;

#define OUTPUT_EVENTS_NUM 10

IMPLEMENT_DYNAMIC_CLASS(CSCBPMSlotEventRoutingDoc, CSCInteractDoc)
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
    CSCBPMSlotEventRoutingDoc::CSCBPMSlotEventRoutingDoc(CSCInstDIBU * pInstDIBU):
CSCInteractDoc(pInstDIBU)
{

}

CSCBPMSlotEventRoutingDoc::~CSCBPMSlotEventRoutingDoc()
{

}

void
CSCBPMSlotEventRoutingDoc::Init()
{
	DataFromHw();
}


void CSCBPMSlotEventRoutingDoc::DataFromHw()
{
	for(unsigned int iEvent = 0; iEvent < OUTPUT_EVENTS_NUM; ++iEvent)
	{      
		DocInstDIBU()->getOneEventsRouting( iEvent, m_TargEvents[iEvent].srcInst,
						    m_TargEvents[iEvent].srcEvnt );
		((CSCBPMSlotEventRoutingView*)GetFirstView())->ShowState(iEvent, m_TargEvents[iEvent].srcInst,
									 m_TargEvents[iEvent].srcEvnt);

		DocInstDIBU()->getOneEventsDelay( iEvent, m_TargEvents[iEvent].DelayCount );
		DocInstDIBU()->getSyncModeOfAnEventGoingToAnInstruemnt( iEvent, m_TargEvents[iEvent].Synch );

		((CSCBPMSlotEventRoutingView*)GetFirstView())->ViewDelay(iEvent);
		((CSCBPMSlotEventRoutingView*)GetFirstView())->ViewSynch(iEvent);
    }
}

void CSCBPMSlotEventRoutingDoc::DataToHw()
{
	for(unsigned int iEvent = 0; iEvent < OUTPUT_EVENTS_NUM; ++iEvent)
	{      
		DocInstDIBU()->setOneEventsRouting( iEvent, m_TargEvents[iEvent].srcInst,
													m_TargEvents[iEvent].srcEvnt );

		DocInstDIBU()->setOneEventsDelay(iEvent, m_TargEvents[iEvent].DelayCount);
		DocInstDIBU()->setSyncModeOfAnEventGoingToAnInstruemnt(iEvent, m_TargEvents[iEvent].Synch);
    }
}
    
void CSCBPMSlotEventRoutingDoc::setEventRouting( int          targetEvent,
						 unsigned int sourceInst,
						 unsigned int sourceEvent )
{
	m_TargEvents[targetEvent].srcInst = sourceInst;
	m_TargEvents[targetEvent].srcEvnt = sourceEvent;
	DocInstDIBU()->setOneEventsRouting( targetEvent, sourceInst, sourceEvent );
}

void CSCBPMSlotEventRoutingDoc::setEventDelay( unsigned int uiEvent, unsigned int uiDelayCount )
{
	m_TargEvents[uiEvent].DelayCount = uiDelayCount;
	DocInstDIBU()->setOneEventsDelay(uiEvent, uiDelayCount);
}

void CSCBPMSlotEventRoutingDoc::setSyncMode( unsigned int uiEvent, bool  bSynch )
{
	m_TargEvents[uiEvent].Synch = bSynch;
	DocInstDIBU()->setSyncModeOfAnEventGoingToAnInstruemnt(uiEvent, bSynch);
}
