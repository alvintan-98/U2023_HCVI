//---------------------------------------------------------------------------------------------------------------------------------------------------
// AwgHsGDT.cpp
//---------------------------------------------------------------------------------------------------------------------------------------------------

// AWGHS gdt interface to the GDT GUI

#include <time.h>

#include "StdAfx.h"
#include "IDrivers.h"
#include "InitTester.h"

#ifndef TESTER_RESOURCE_H
//	#include <evx_include/tester_resource.h>
#endif
#include "AwgHsGDT.h"

XAwgHsInstrument::XAwgHsInstrument() : XInstrument () 
{
    for (int i = 0 ; i < MAX_AWGHS_CHANNELS ; i++) 
    {
        m_diagrams[i] = NULL;
    }
}

XAwgHsInstrument::~XAwgHsInstrument()
{
    ClearAndDestroy();
}

void XAwgHsInstrument::ClearAndDestroy ()
{
    for (int i = 0 ; i < MAX_AWGHS_CHANNELS ; i++) 
    {
        if (m_diagrams[i])
        {
            delete m_diagrams[i];
            m_diagrams[i] = NULL;
        }
    }
    m_lastDiagram = 0;
}

int XAwgHsInstrument::OnLoad ()
{
    ClearAndDestroy();
    return TRUE;
}

int XAwgHsInstrument::OnUnload ()
{
    ClearAndDestroy();
    return TRUE;
}

int XAwgHsInstrument::GetEnumerationSet (CXPropertySet& xSet, UINT slot, UINT channel)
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

CXPropertySet* XAwgHsInstrument::GetDiagramPropertySet (UINT slot, UINT channel, int site)
{
    int i;
    for (i = 0 ; i < m_lastDiagram ; i++)
    {
        if (m_diagrams[i])
            if (m_diagrams[i]->slot == slot && m_diagrams[i]->channel == channel)
                return &m_diagrams[i]->xSet;
    }
    AwgHsDiagramReference* newDiagram = new AwgHsDiagramReference;
    AwgHsPropertySet* newSet = &newDiagram->xSet;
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

UINT XAwgHsInstrument::CreateChannelList (const EVD_GDTPinIdArray &pins)
{
    int pinIndex = 0, pinmax = pins.get_num(); 
    int slot, channel;
    const EVD_GDTPinId *pinx = NULL;
    int awghs_chan;
    m_channelCount = 0;
    AwgHs* awghs = (AwgHs*) GetIDriverPointer(TH_SLOT_AWGHS);
    for ( pinIndex = 0; pinIndex < pinmax; pinIndex++ )   // iterate thru all the per-pin data 
    {
        pinx = pins.get_pin(pinIndex);  // read a pin object 
        if (pinx)   // report the pin name od this index
        {
            awghs_chan = pinx->get_resource() - AWGHS1 + 1;
            slot    = awghs->GetSlotFromPin (awghs_chan, TH_SLOT_AWGHS);
            channel = awghs->GetChanFromPin (awghs_chan, TH_SLOT_AWGHS);
            if (slot > 0 && channel > 0) 
            {
                m_slots   [m_channelCount] = slot;
                m_channels[m_channelCount] = channel;
                m_site    [m_channelCount] = pinx->get_site();
                m_channelCount++;
            }
        }
    }
    return m_channelCount;
}

int XAwgHsInstrument::Initialize() 
{   
    AwgHsPropertySet xSet;  // For property information only.

    // properties
    LoadAllProperties(xSet);
    
    // operations
    LoadAllOperations (xSet);
  
    // links     
    insert_link ( 0, new EVD_GDTLink( "GDT_AWGHS_LINK1", "AwgHs.xml", "AWGHS") );

    // initialize enumerations
    LoadAllEnumStrings (xSet);

    return 1;
}

void XAwgHsInstrument::RefreshFromDriver (CXPropertySet& xSet)
{
	//	xSet.DoOperation (AWGHS_OPER_ALARMS, NULL, 0);
}

 C_DRIVER_API IDRIVERS_API EVD_GDTInstrument* awghs_gdt_instance()
{
    EVD_GDTInstrument* propertySet = new XAwgHsInstrument;
    return propertySet;
}
















