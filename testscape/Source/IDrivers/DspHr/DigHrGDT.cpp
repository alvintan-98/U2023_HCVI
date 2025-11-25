//---------------------------------------------------------------------------------------------------------------------------------------------------
// XDigHrInstrument.cpp
//---------------------------------------------------------------------------------------------------------------------------------------------------

#include <time.h> 

#include "../IDrivers.h"
#include "../InitTester.h"

#ifndef TESTER_RESOURCE_H
#include "tester_resource.h"
#endif

#ifndef DIGHR_GDT_H
#include "DigHrGDT.h"
#endif


//---------------------------------------------------------------------------------------------------------------------------------------------------
// XDigHrInstrument Class
//---------------------------------------------------------------------------------------------------------------------------------------------------

XDigHrInstrument::XDigHrInstrument() : XInstrument () 
{
    for (int i = 0 ; i < MAX_DIGHR_CHANNELS ; i++)  
    {
        m_diagrams[i] = NULL;
    }
}

XDigHrInstrument::~XDigHrInstrument()
{
    ClearAndDestroy();
}

void XDigHrInstrument::ClearAndDestroy ()
{
    for (int i = 0 ; i < MAX_DIGHR_CHANNELS ; i++) 
    {
        if (m_diagrams[i])
        {
            delete m_diagrams[i];
            m_diagrams[i] = NULL;
        }
    }
    m_lastDiagram = 0;
}

int XDigHrInstrument::OnLoad ()
{
    ClearAndDestroy();
    return TRUE;
}

int XDigHrInstrument::OnUnload ()
{
    ClearAndDestroy();
    return TRUE;
}

int XDigHrInstrument::GetEnumerationSet (CXPropertySet& xSet, UINT slot, UINT channel)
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

CXPropertySet* XDigHrInstrument::GetDiagramPropertySet (UINT slot, UINT channel, int site)
{
    int i;
    for (i = 0 ; i < m_lastDiagram ; i++)
    {
        if (m_diagrams[i])
            if (m_diagrams[i]->slot == slot && m_diagrams[i]->channel == channel)
                return &m_diagrams[i]->xSet;
    }
    DigHrDiagramReference* newDiagram = new DigHrDiagramReference;
    DigHrPropertySet* newSet = &newDiagram->xSet;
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

UINT XDigHrInstrument::CreateChannelList (const EVD_GDTPinIdArray &pins)
{
    int pinIndex = 0, pinmax = pins.get_num(); 
    int slot, channel;
    const EVD_GDTPinId *pinx = NULL;
    int vi_chan;
    m_channelCount = 0;
    DigHR* vi = (DigHR*) GetIDriverPointer(TH_SLOT_DIGHR);
//    fprintf (stderr, "DigHr ");
    for ( pinIndex = 0; pinIndex < pinmax; pinIndex++ )   // iterate thru all the per-pin data 
    {
        pinx = pins.get_pin(pinIndex);  // read a pin object 
        if (pinx)   // report the pin name od this index
        {
            vi_chan = pinx->get_resource() - DIGHR1 + 1;
            slot    = vi->GetSlotFromPin (vi_chan, TH_SLOT_DIGHR);
            channel = vi->GetChanFromPin (vi_chan, TH_SLOT_DIGHR);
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

int XDigHrInstrument::Initialize() 
{   
//    fprintf( stderr, "DIGHR Instrument::initialize()\n" );
    DigHrPropertySet xSet;  // For property information only.

    // properties
    LoadAllProperties(xSet);
    
    // operations
    LoadAllOperations (xSet);
  
    // links     
    insert_link ( 0, new EVD_GDTLink( "GDT_DIGHR_LINK1", "DigHr.xml", "DIGHR") );

    // initialize enumerations
    LoadAllEnumStrings (xSet);
    return 1;
}

void XDigHrInstrument::RefreshFromDriver (CXPropertySet& xSet)
{
	xSet.DoOperation (DIGHR_OPER_ALARMS, NULL, 0);
}



C_DRIVER_API IDRIVERS_API EVD_GDTInstrument* dighr_gdt_instance()
{
    EVD_GDTInstrument* propertySet = new XDigHrInstrument;
    return propertySet;
}



