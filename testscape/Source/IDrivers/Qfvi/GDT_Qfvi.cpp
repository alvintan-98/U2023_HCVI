// QFVI gdt interface to the GDT GUI
#include <time.h>

#include "IDrivers.h"
#include "InitTester.h"

#ifndef TESTER_RESOURCE_H
#include <evx_include/tester_resource.h>
#endif
#ifndef GDT_QFVI_H
#include "GDT_Qfvi.h"
#endif

XQfviInstrument::XQfviInstrument() : XInstrument () 
{
    for (int i = 0 ; i < MAX_QFVI_CHANNELS ; i++) 
    {
        m_diagrams[i] = NULL;
    }
}

XQfviInstrument::~XQfviInstrument()
{
    ClearAndDestroy();
}

void XQfviInstrument::ClearAndDestroy ()
{
    for (int i = 0 ; i < MAX_QFVI_CHANNELS ; i++) 
    {
        if (m_diagrams[i])
        {
            delete m_diagrams[i];
            m_diagrams[i] = NULL;
        }
    }
    m_lastDiagram = 0;
}

int XQfviInstrument::OnLoad ()
{
    ClearAndDestroy();
    return TRUE;
}

int XQfviInstrument::OnUnload ()
{
    ClearAndDestroy();
    return TRUE;
}

int XQfviInstrument::GetEnumerationSet (CXPropertySet& xSet, UINT slot, UINT channel)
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

CXPropertySet* XQfviInstrument::GetDiagramPropertySet (UINT slot, UINT channel, int site)
{
    int i;
    for (i = 0 ; i < m_lastDiagram ; i++)
    {
        if (m_diagrams[i])
            if (m_diagrams[i]->slot == slot && m_diagrams[i]->channel == channel)
                return &m_diagrams[i]->xSet;
    }
    QfviDiagramReference* newDiagram = new QfviDiagramReference;
    QfviPropertySet* newSet = &newDiagram->xSet;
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

UINT XQfviInstrument::CreateChannelList (const EVD_GDTPinIdArray &pins)
{
    int pinIndex = 0, pinmax = pins.get_num(); 
    int slot, channel;
    const EVD_GDTPinId *pinx = NULL;
    int vi_chan;
    m_channelCount = 0;
    StiQfvi* vi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);

    for ( pinIndex = 0; pinIndex < pinmax; pinIndex++ )   // iterate thru all the per-pin data 
    {
        pinx = pins.get_pin(pinIndex);  // read a pin object 
        if (pinx)   // report the pin name od this index
        {
            vi_chan = pinx->get_resource() - QFVI1 + 1;
            slot    = vi->GetSlotFromPin (vi_chan, TH_SLOT_QFVI);
            channel = vi->GetChanFromPin (vi_chan, TH_SLOT_QFVI);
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

int XQfviInstrument::Initialize() 
{   
    QfviPropertySet xSet;  // For property information only.

    // properties
    LoadAllProperties(xSet);
    
    // operations
    LoadAllOperations (xSet);
  
    // links     
    insert_link ( 0, new EVD_GDTLink( "GDT_QFVI_LINK1", "QfviChannel.xml", "QFVI") );

    // initialize enumerations
    LoadAllEnumStrings (xSet);
    return 1;
}

void XQfviInstrument::RefreshFromDriver (CXPropertySet& xSet)
{
	xSet.DoOperation (QFVI_OPER_ALARMS, NULL, 0);
}

 C_DRIVER_API IDRIVERS_API EVD_GDTInstrument* qfvi_gdt_instance()
{
    EVD_GDTInstrument* propertySet = new XQfviInstrument;
    return propertySet;
}


