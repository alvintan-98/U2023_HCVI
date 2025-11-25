// an example an gdt instrument

#include <time.h>

#include "IDrivers.h"
#include "InitTester.h"

#ifndef TESTER_RESOURCE_H
#endif
#ifndef GDT_SBA_H
#include "GDT_Sba.h"
#endif

XSbaInstrument::XSbaInstrument() : XInstrument () 
{
	for (int i = 0 ; i < OEM_HSS_CAGES ; i++) 
	{
		m_diagrams[i] = NULL;
	}
}

XSbaInstrument::~XSbaInstrument()
{
    ClearAndDestroy();
}

void XSbaInstrument::ClearAndDestroy ()
{
    for (int i = 0 ; i < OEM_HSS_CAGES ; i++) 
        if (m_diagrams[i])
        {
            delete m_diagrams[i];
            m_diagrams[i] = NULL;
        }
}

int XSbaInstrument::OnLoad ()
{
    ClearAndDestroy();
    return TRUE;
}

int XSbaInstrument::OnUnload ()
{
    ClearAndDestroy();
    return TRUE;
}

int XSbaInstrument::GetEnumerationSet (CXPropertySet& xSet, UINT slot, UINT channel)
{
    int i;
    for (i = 0 ; i < m_lastDiagram ; i++)
    {
        if (m_diagrams[i])
            if (m_diagrams[i]->slot == slot)
                return m_diagrams[i]->enumSet;
    }
    return 0;
}

CXPropertySet* XSbaInstrument::GetDiagramPropertySet (UINT slot, UINT channel, int site)
{
    int i;
    for (i = 0 ; i < m_lastDiagram ; i++)
    {
        if (m_diagrams[i])
            if (m_diagrams[i]->slot == slot)
                return m_diagrams[i]->xSet;
    }
    StiSba* sba = (StiSba*) GetIDriverPointer(TH_SLOT_SBA);
    CXPropertySet* newSet;
    if (sba->IsSsba(SBASLOT))
        newSet = new SsbaPropertySet();
    else 
        newSet = new SbaPropertySet();
    SbaDiagramReference* newDiagram = new SbaDiagramReference;
    newDiagram->xSet = newSet;
    UINT chan = 0;  
    if (newSet->CreateSet (&slot, &chan, 1))
    {
        m_diagrams[m_lastDiagram] = newDiagram;
        m_diagrams[m_lastDiagram]->slot = slot;
        m_diagrams[m_lastDiagram]->enumSet = m_lastDiagram;
//        if (m_lastDiagram)
            CreateEnumerationSets (*newSet, m_lastDiagram);
        m_lastDiagram++;
        return newSet;
    }
    else
    {
        delete newSet;
        delete newDiagram;
    }
    return NULL;
}

UINT XSbaInstrument::CreateChannelList (const EVD_GDTPinIdArray &pins)
{
    int pi = 0, pinmax = pins.get_num(); 
    int slot;
    const EVD_GDTPinId *pinx = NULL;
    m_channelCount = 0;

    for ( pi = 0; pi < pinmax; pi++ )   // iterate thru all the per-pin data 
    {
        pinx = pins.get_pin(pi);  // read a pin object 
        if (pinx)   // tranlate this pin into physical slot/channel pair.
        {
            slot = SbaSlotFromCage ((SINGLE_CAGE) (pinx->get_resource() + 1));
            m_slots   [m_channelCount] = slot;
            m_channelCount++;
        }
    }
 //   fprintf( stderr, "total = %d\n", m_channelCount);

    return m_channelCount;
}

int XSbaInstrument::Initialize() 
{   
    int nn = 0, num = 0, pen = 0;
//    fprintf( stderr, "X Series Cage::initialize()\n" );
 //   CreateChannelList(pins);
    StiSba* sba = (StiSba*) GetIDriverPointer(TH_SLOT_SBA);
    const char* xmlFile = "SbaBoard.xml";
    CXPropertySet* pps;
    SbaPropertySet sbaPs;
    SsbaPropertySet ssbaPs;
    pps = &sbaPs;
    if (sba->IsSsba(SBASLOT))
    {
        pps = &ssbaPs;
        xmlFile = "SsbaBoard.xml";
    }
    CXPropertySet& ps = *pps;

  // properties
    LoadAllProperties(ps);
    
  // operations
    LoadAllOperations (ps);
  
  // links     
    insert_link ( 0, new EVD_GDTLink( "Diagram",    xmlFile, "Diagram") );
    insert_link ( 1, new EVD_GDTLink( "SyncBus",    "SyncBus.xml", "Sync Bus") );

    // enumerations
    LoadAllEnumStrings(ps);
    return 1;
}

int XSbaInstrument::IsPinIdValid ( int pinid )  // report if PinId resolves to a usable instrument
{
//  fprintf( stderr, "XSbaInstrument IsPinIdValid(%d) called\n", pinid );
  
    StiSba* sba = (StiSba*) GetIDriverPointer(TH_SLOT_SBA);
    BOOL cagePresent = sba->IsSba(SbaSlotFromCage ((SINGLE_CAGE) (pinid + 1)));
    return (cagePresent);
}

C_DRIVER_API IDRIVERS_API EVD_GDTInstrument* sba_gdt_instance()
{
    EVD_GDTInstrument* propertySet = new XSbaInstrument;
    return propertySet;
}

