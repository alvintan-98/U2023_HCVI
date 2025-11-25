//---------------------------------------------------------------------------------------------------------------------------------------------------
// AwgHrGDT.cpp
//---------------------------------------------------------------------------------------------------------------------------------------------------


// AWGHR gdt interface to the GDT GUI

#include <time.h>


#ifndef TESTER_RESOURCE_H
//	#include <evx_include/tester_resource.h>
#endif
#include "AwgHrGDT.h"
#include "AwgHrIDriver.h"

XAwgHrInstrument::XAwgHrInstrument() : XInstrument () 
{
    for (int i = 0 ; i < MAX_AWGHR_CHANNELS ; i++) 
    {
        m_diagrams[i] = NULL;
    }
}

XAwgHrInstrument::~XAwgHrInstrument()
{
    ClearAndDestroy();
}

void XAwgHrInstrument::ClearAndDestroy ()
{
    for (int i = 0 ; i < MAX_AWGHR_CHANNELS ; i++) 
    {
        if (m_diagrams[i])
        {
            delete m_diagrams[i];
            m_diagrams[i] = NULL;
        }
    }
    m_lastDiagram = 0;
}

int XAwgHrInstrument::OnLoad ()
{
    ClearAndDestroy();
    return TRUE;
}

int XAwgHrInstrument::OnUnload ()
{
    ClearAndDestroy();
    return TRUE;
}

int XAwgHrInstrument::GetEnumerationSet (CXPropertySet& xSet, UINT slot, UINT channel)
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

CXPropertySet* XAwgHrInstrument::GetDiagramPropertySet (UINT slot, UINT channel, int site)
{
    int i;
    for (i = 0 ; i < m_lastDiagram ; i++)
    {
        if (m_diagrams[i])
            if (m_diagrams[i]->slot == slot && m_diagrams[i]->channel == channel)
                return &m_diagrams[i]->xSet;
    }
    AwgHrDiagramReference* newDiagram = new AwgHrDiagramReference;
    AwgHrPropertySet* newSet = &newDiagram->xSet;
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

UINT XAwgHrInstrument::CreateChannelList (const EVD_GDTPinIdArray &pins)
{
    int pinIndex = 0, pinmax = pins.get_num(); 
    int slot, channel;
    const EVD_GDTPinId *pinx = NULL;
    int awghr_chan;
    m_channelCount = 0;
    AwgHR* awghr = (AwgHR*) GetIDriverPointer(TH_SLOT_AWGHR);
    for ( pinIndex = 0; pinIndex < pinmax; pinIndex++ )   // iterate thru all the per-pin data 
    {
        pinx = pins.get_pin(pinIndex);  // read a pin object 
        if (pinx)   // report the pin name od this index
        {
            awghr_chan = pinx->get_resource() - AWGHR1 + 1;
            slot    = awghr->GetSlotFromPin (awghr_chan, TH_SLOT_AWGHR);
            channel = awghr->GetChanFromPin (awghr_chan, TH_SLOT_AWGHR);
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

void XAwgHrInstrument::UpdateSharedResource(int pinIndex, const char* xname, const char* valueString, UINT sharedResource)
{
	CXPropertySet 	*ps    = NULL;

	if ( ( strcmp( xname, "DUTClock" ) == 0 ) || ( strcmp( xname, "DUTRate" ) == 0 ) )
	{
		EVD_GDTProperty *propx = NULL;
		ps = GetDiagramPropertySet(m_slots[ pinIndex ], 1, m_site[ pinIndex ]);
		if(ps)
		{
			( *ps ).GetProperty( xname ).SetValue( valueString );
            int enumIndex = GetEnumerationSet( *ps, 1, m_channels[ pinIndex ] );
			propx = get_property( xname );
			if ( propx != NULL )
			{
				propx->set_state ( PROPERTY_STATE_CHECKED ); 
				propx->set_apply ( 1 ); 
			}
            GetPropertiesForChannel(*ps, pinIndex, enumIndex );
		}

		ps = GetDiagramPropertySet(m_slots[ pinIndex ], 2, m_site[ pinIndex ]);
		if(ps)
		{
			( *ps ).GetProperty( xname ).SetValue( valueString );
            int enumIndex = GetEnumerationSet( *ps, 2, m_channels[ pinIndex ] );
			propx = get_property( xname );
			if ( propx != NULL )
			{
				propx->set_state ( PROPERTY_STATE_CHECKED ); 
				propx->set_apply ( 1 ); 
			}
            GetPropertiesForChannel( *ps, pinIndex, enumIndex );
		}
	}

	if ( ( strcmp( xname, "IntClock" ) == 0 ) || ( strcmp( xname, "SampleRate" ) == 0 ) )
	{
		DSPHR_GDT_CLOCK_SELECT	mode1 = DSPHR_GDT_INTERNAL_CLOCK;
		DSPHR_GDT_CLOCK_SELECT	mode2 = DSPHR_GDT_INTERNAL_CLOCK;

		ps = GetDiagramPropertySet( m_slots[ pinIndex ], m_channels[ pinIndex ], m_site[ pinIndex ] );
		if(ps)
		{
			( *ps ).GetProperty( xname ).SetValue( valueString );
            int enumIndex = GetEnumerationSet( *ps, m_slots[ pinIndex ], m_channels[ pinIndex ] );
            GetPropertiesForChannel(*ps, pinIndex, enumIndex );
			mode1 = (DSPHR_GDT_CLOCK_SELECT)(( *ps ).GetProperty( "IntClock" ).GetIntValue());
		}
		UINT secondChan = ( m_channels[ pinIndex ] == 1 ) ? 2 : 1;

		//	if not using the internal clock on the channel that changed, no need to look at companion (sync lines)
		//
		//	if changing channel 2, no need to bother with channel 1 
		//		- even if using internal clock, channel 1 always uses DDS_A whereas channel 2 could be DDS_A or DDS_B
		//
		if ( (mode1 == DSPHR_GDT_INTERNAL_CLOCK) && (secondChan == 2 ) )
		{
			ps = GetDiagramPropertySet(m_slots[ pinIndex ], secondChan, m_site[ pinIndex ]);
			if(ps)
			{
				StiAwgHRBoard *pAwgHR = AwgHrBoard( m_slots[ pinIndex ] );
				int  clkAB = pAwgHR->GetDDSClock( m_channels[ pinIndex ] );
				int  clkAB2 = pAwgHR->GetDDSClock( secondChan );
					 mode2 = (DSPHR_GDT_CLOCK_SELECT)(( *ps ).GetProperty( "IntClock" ).GetIntValue());

				//	if channel 2 is using DDS_A which channel 1 does always
				//	if this command was to change channel 1; channel 2 along for the ride
				//
				//	if channel 2 is using DDS_B and user changes channel 2, don't touch channel 1
				//
				//	if channel 2 using sync line and not internal clock, ignore
				//
				if ( (mode2 == DSPHR_GDT_INTERNAL_CLOCK) && (clkAB == clkAB2) )
				{												
					( *ps ).GetProperty( xname ).SetValue( valueString );
					int enumIndex = GetEnumerationSet( *ps, m_slots[ pinIndex ], secondChan );
					GetPropertiesForChannel( *ps, pinIndex, enumIndex );
				}
			}
		}
	}
}

// Properties have been updated with new data, do required actions
int XAwgHrInstrument::ApplyProperties(const EVD_GDTPinIdArray &pins) 
{
	//	report_changes(pins, "\nXAwgHrInstrument ApplyProperties() changes\n");  

    CreateChannelList(pins);

    for ( int idx = 0 ; idx < m_lastDiagram; idx++) 
    {
        CXPropertySet *psp = &(m_diagrams[ idx ]->xSet);
        if (psp)
        {
            CXPropertySet& xSet = *psp;
            xSet.GotoEditState();
			set_status( GDT_DIRTY_GET );
        }
    }
    return 0;
}

int XAwgHrInstrument::Initialize() 
{   
    AwgHrPropertySet xSet;  // For property information only.

    // properties
    LoadAllProperties(xSet);
    
    // operations
    LoadAllOperations (xSet);
  
    // links     
    insert_link ( 0, new EVD_GDTLink( "GDT_AWGHR_LINK1", "AwgHr.xml", "AWGHR") );

    // initialize enumerations
    LoadAllEnumStrings (xSet);

    return 1;
}

void XAwgHrInstrument::RefreshFromDriver (CXPropertySet& xSet)
{
	//	xSet.DoOperation (AWGHR_OPER_ALARMS, NULL, 0);
}

 C_DRIVER_API IDRIVERS_API EVD_GDTInstrument* awghr_gdt_instance()
{
    EVD_GDTInstrument* propertySet = new XAwgHrInstrument;
    return propertySet;
}
















