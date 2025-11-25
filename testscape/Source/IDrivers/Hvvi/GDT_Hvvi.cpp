// HVVI gdt interface to the GDT GUI

#include <time.h>

#include "IDrivers.h"
#include "InitTester.h"

#ifndef TESTER_RESOURCE_H
#include <evx_include/tester_resource.h>
#endif
#ifndef GDT_HVVI_H
#include "GDT_Hvvi.h"
#endif

XHvviInstrument::XHvviInstrument() : XInstrument () 
{
    for (int i = 0 ; i < MAX_HVVI_CHANNELS ; i++) 
    {
        m_diagrams[i] = NULL;
    }
}

XHvviInstrument::~XHvviInstrument()
{
    ClearAndDestroy();
}

void XHvviInstrument::ClearAndDestroy ()
{
    for (int i = 0 ; i < MAX_HVVI_CHANNELS ; i++) 
    {
        if (m_diagrams[i])
        {
            delete m_diagrams[i];
            m_diagrams[i] = NULL;
        }
    }
    m_lastDiagram = 0;
}

int XHvviInstrument::OnLoad ()
{
    ClearAndDestroy();
    return TRUE;
}

int XHvviInstrument::OnUnload ()
{
    ClearAndDestroy();
    return TRUE;
}

int XHvviInstrument::GetEnumerationSet (CXPropertySet& xSet, UINT slot, UINT channel)
{
    int i;
    for (i = 0 ; i < m_lastDiagram ; i++)
    {
        if (m_diagrams[i])
            if (m_diagrams[i]->slot == slot && m_diagrams[i]->channel == channel)
                return m_diagrams[i]->enumSet;
    }
    return 0;
}

CXPropertySet* XHvviInstrument::GetDiagramPropertySet (UINT slot, UINT channel, int site)
{
    int i;
    for (i = 0 ; i < m_lastDiagram ; i++)
    {
        if (m_diagrams[i])
            if (m_diagrams[i]->slot == slot && m_diagrams[i]->channel == channel)
                return &m_diagrams[i]->xSet;
    }
    HvviDiagramReference* newDiagram = new HvviDiagramReference;
    HvviPropertySet* newSet = &newDiagram->xSet;
    if (newSet->CreateSet (&slot, &channel, 1))
    {
        m_diagrams[m_lastDiagram] = newDiagram;
        m_diagrams[m_lastDiagram]->slot = slot;
        m_diagrams[m_lastDiagram]->channel = channel;
        m_diagrams[m_lastDiagram]->site = site;
        m_diagrams[m_lastDiagram]->enumSet = m_lastDiagram;
        if (m_lastDiagram)
            CreateEnumerationSets (*newSet, m_lastDiagram);
        m_lastDiagram++;
        return newSet;
    }
    else
    {
        delete newDiagram;
    }
    return NULL;
}

UINT XHvviInstrument::CreateChannelList (const EVD_GDTPinIdArray &pins)
{   // Translate pins into a list of physical slot/channel pairs, keep the site for FYI.
    int pinIndex = 0, pinmax = pins.get_num(); 
    int slot, channel;
    const EVD_GDTPinId *pinx = NULL;
    int vi_chan;
    m_channelCount = 0;
    StiHvvi* vi = (StiHvvi*) GetIDriverPointer(TH_SLOT_HVVI);

    for ( pinIndex = 0; pinIndex < pinmax; pinIndex++ )   // iterate thru all the per-pin data 
    {
        pinx = pins.get_pin(pinIndex);  // read a pin object 
        if (pinx)   // report the pin name od this index
        {
            vi_chan = pinx->get_resource() - CXHVVI1 + 1;
            slot    = vi->GetSlotFromPin (vi_chan, TH_SLOT_HVVI);
            channel = vi->GetChanFromPin (vi_chan, TH_SLOT_HVVI);
            if (slot > 0 && channel > 0) 
            {
                m_slots   [m_channelCount] = slot;
                m_channels[m_channelCount] = channel;
                m_site    [m_channelCount] = pinx->get_site();
                m_channelCount++;
//                fprintf( stderr, "ch = %d(%d, %d), ", vi_chan, slot, channel );
            }
        }
    }
//    fprintf( stderr, "total = %d\n", m_channelCount);
    
    return m_channelCount;
}

int XHvviInstrument::Initialize() 
{   
//    fprintf( stderr, "HVVI Instrument::initialize()\n" );
    HvviPropertySet xSet;

	// properties
    LoadAllProperties(xSet);
    
	// operations
    LoadAllOperations (xSet);
  
	// links     
    insert_link ( 0, new EVD_GDTLink( "GDT_HVVI_LINK1", "HvviChannel.xml", "HVVI") );

    // initial enumerations
    LoadAllEnumStrings(xSet);
    return 1;
}

void XHvviInstrument::RefreshFromDriver (CXPropertySet& xSet)
{
	xSet.DoOperation (HVVI_OPER_ALARMS, NULL, 0);
}

C_DRIVER_API IDRIVERS_API EVD_GDTInstrument* hvvi_gdt_instance()
{
    EVD_GDTInstrument* propertySet = new XHvviInstrument;
    return propertySet;
}


