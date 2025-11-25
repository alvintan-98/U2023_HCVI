// PPVI gdt interface to the GDT GUI

#include <time.h>

#include "StdAfx.h"
#include "IDrivers.h"
#include "InitTester.h"

#ifndef TESTER_RESOURCE_H
#include <evx_include/tester_resource.h>
#endif
#ifndef GDT_PPVI_H
#include "GDT_Ppvi.h"
#endif

XPpviInstrument::XPpviInstrument() : XInstrument () 
{
    for (int i = 0 ; i < MAX_PPVI_CHANNELS ; i++) 
    {
        m_diagrams[i] = NULL;
    }
}

XPpviInstrument::~XPpviInstrument()
{
    ClearAndDestroy();
}

void XPpviInstrument::ClearAndDestroy ()
{
    for (int i = 0 ; i < MAX_PPVI_CHANNELS ; i++) 
    {
        if (m_diagrams[i])
        {
            delete m_diagrams[i];
            m_diagrams[i] = NULL;
        }
    }
    m_lastDiagram = 0;
}

int XPpviInstrument::OnLoad ()
{
    ClearAndDestroy();
    return TRUE;
}

int XPpviInstrument::OnUnload ()
{
    ClearAndDestroy();
    return TRUE;
}

int XPpviInstrument::GetEnumerationSet (CXPropertySet& xSet, UINT slot, UINT channel)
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

CXPropertySet* XPpviInstrument::GetDiagramPropertySet (UINT slot, UINT channel, int site)
{
    int i;
    for (i = 0 ; i < m_lastDiagram ; i++)
    {
        if (m_diagrams[i])
            if (m_diagrams[i]->slot == slot && m_diagrams[i]->channel == channel)
                return &m_diagrams[i]->xSet;
    }
    PpviDiagramReference* newDiagram = new PpviDiagramReference;
    PpviPropertySet* newSet = &newDiagram->xSet;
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

UINT XPpviInstrument::CreateChannelList (const EVD_GDTPinIdArray &pins)
{   // Translate pins into a list of physical slot/channel pairs, keep the site for FYI.
    int pinIndex = 0, pinmax = pins.get_num(); 
    int slot, channel;
    const EVD_GDTPinId *pinx = NULL;
    int vi_chan;
    m_channelCount = 0;
    StiPpvi* vi = (StiPpvi*) GetIDriverPointer(TH_SLOT_PPVI);

    for ( pinIndex = 0; pinIndex < pinmax; pinIndex++ )   // iterate thru all the per-pin data 
    {
        pinx = pins.get_pin(pinIndex);  // read a pin object 
        if (pinx)   // report the pin name od this index
        {
            vi_chan = pinx->get_resource() - PPVI1 + 1;
            slot    = vi->GetSlotFromPin (vi_chan, TH_SLOT_PPVI);
            channel = vi->GetChanFromPin (vi_chan, TH_SLOT_PPVI);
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

int XPpviInstrument::Initialize() 
{   
//    fprintf( stderr, "PPVI Instrument::initialize()\n" );
    PpviPropertySet xSet;

	// properties
    LoadAllProperties(xSet);
    
	// operations
    LoadAllOperations (xSet);
  
	// links     
    insert_link ( 0, new EVD_GDTLink( "GDT_PPVI_LINK1", "PpviChannel.xml", "PPVI") );

    // initial enumerations
    LoadAllEnumStrings(xSet);
    return 1;
}

void XPpviInstrument::RefreshFromDriver (CXPropertySet& xSet)
{
	xSet.DoOperation (PPVI_OPER_ALARMS, NULL, 0);
}

C_DRIVER_API IDRIVERS_API EVD_GDTInstrument* ppvi_gdt_instance()
{
    EVD_GDTInstrument* propertySet = new XPpviInstrument;
    return propertySet;
}


