// OVI/VI16/VI16B gdt interface to the GDT GUI

#include <time.h>

#include "IDrivers.h"
#include "InitTester.h"

#ifndef TESTER_RESOURCE_H
#include <evx_include/tester_resource.h>
#endif
#ifndef GDT_VI_H
#include "GDT_Vi.h"
#endif

XViInstrument::XViInstrument() : XInstrument () 
{
    for (int i = 0 ; i < MAX_VI_CHANNELS ; i++) 
    {
        m_diagrams[i] = NULL;
    }
    m_isVi16 = FALSE;
}

XViInstrument::~XViInstrument()
{
    ClearAndDestroy();
}

void XViInstrument::ClearAndDestroy ()
{
    for (int i = 0 ; i < MAX_VI_CHANNELS ; i++) 
    {
        if (m_diagrams[i])
        {
            delete m_diagrams[i];
            m_diagrams[i] = NULL;
        }
    }
    m_lastDiagram = 0;
}

int XViInstrument::OnLoad ()
{
    ClearAndDestroy();
    return TRUE;
}

int XViInstrument::OnUnload ()
{
    ClearAndDestroy();
    return TRUE;
}

int XViInstrument::GetEnumerationSet (CXPropertySet& xSet, UINT slot, UINT channel)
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

CXPropertySet* XViInstrument::GetDiagramPropertySet (UINT slot, UINT channel, int site)
{
    int i;
    for (i = 0 ; i < m_lastDiagram ; i++)
    {
        if (m_diagrams[i])
            if (m_diagrams[i]->slot == slot && m_diagrams[i]->channel == channel && m_diagrams[i]->site == site)
                return &m_diagrams[i]->xSet;
    }
    ViDiagramReference* newDiagram = new ViDiagramReference;
    ViPropertySet* newSet = &newDiagram->xSet;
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

UINT XViInstrument::CreateChannelList (const EVD_GDTPinIdArray &pins)
{   // Make a list of slot/channel pairs from the pins array
    int pinIndex = 0, pinmax = pins.get_num(); 
    int slot, channel;
    const EVD_GDTPinId *pinx = NULL;
    int vi_chan;
    TESTHEAD_SLOT_TYPE slotType;
    m_channelCount = 0;
    StiVi* vi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);

    for ( pinIndex = 0; pinIndex < pinmax; pinIndex++ )   // iterate thru all the per-pin data 
    {
        pinx = pins.get_pin(pinIndex);  // read a pin object 
        if (pinx)   // tranlate this pin into physical slot/channel pair.
        {
            vi_chan = IDViPinType (pinx->get_resource(), &slotType);
            slot    = vi->GetSlotFromPin (vi_chan, slotType);
            channel = vi->GetChanFromPin (vi_chan, slotType);
            if (slot > 0 && channel > 0) 
            {
                m_slots   [m_channelCount] = slot;
                m_channels[m_channelCount] = channel;
                m_site    [m_channelCount] = pinx->get_site();
                m_channelCount++;
 //               fprintf( stderr, "(%d, %d), ", slot, channel );
            }
        }
    }
 //   fprintf( stderr, "total = %d\n", m_channelCount);

    return m_channelCount;   
}

BOOL XViInstrument::TypeMatch(UINT slot)
{
    StiVi* vi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);
    if (m_isVi16 && vi->IsVi16(slot))
        return TRUE;
    else if (! m_isVi16 && vi->IsOvi(slot))
        return TRUE;
    return FALSE;
}

int XViInstrument::IDViPinType (int resource, TESTHEAD_SLOT_TYPE* slotType)
{
    int vi_chan = 0;
    *slotType = TH_SLOT_EMPTY;
    if (resource >= OVI1 && resource <= OVI640)
    {
        *slotType = TH_SLOT_OVI;
        vi_chan = resource - OVI1 + 1;
    }
    if (resource >= VI16_1 && resource <= VI16_1216)
    {
        *slotType = TH_SLOT_VI16;
        vi_chan = resource - VI16_1 + 1;
    }
    if (resource >= VI16B1 && resource <= VI16B1216)
    {
        *slotType = TH_SLOT_VI16;
        vi_chan = resource - VI16B1 + 1;
    }
    return vi_chan;
}

void XViInstrument::LoadAllProperties (CXPropertySet& set)
{
    int i, count = 0, numberOfProperties = set.NumProperties();
    BOOL editable;
    if (! IsVi16())   // Remove VI16B properties for OVI.
        numberOfProperties-=2;
    for (i = 0 ; i < numberOfProperties ; i++)
    {
        CXProperty property = set.GetProperty(i);
        if (property.GetClassification() == 1)
        {
            editable = property.IsEditable();
            if (property.GetType() == CX_PROPERTY_TYPE_ENUM  ||
                property.GetType() == CX_PROPERTY_TYPE_INT32 ||
                property.GetType() == CX_PROPERTY_TYPE_DOUBLE)
                editable = TRUE;    // Keeps labels from being greyed.
            insert_property (count, new EVD_GDTProperty (property.GetName(), CXToGdtType (property), NULL, editable, NULL , 1));
            count++;
        }
    }
}

int XViInstrument::Initialize() 
{   
//    fprintf( stderr, "VI Instrument::initialize()\n" );
    ViPropertySet xSet;

	// properties
    LoadAllProperties(xSet);
    
	// operations
    LoadAllOperations (xSet);
  
	// links 
    if (IsVi16())
      insert_link ( 0, new EVD_GDTLink( "GDT_VI16_LINK1", "Vi16Channel.xml", "VI16" ) );
    else
      insert_link ( 0, new EVD_GDTLink( "GDT_OVI_LINK1",  "OviChannel.xml", "OVI") );

    // Initial enumerations
    LoadAllEnumStrings(xSet);
    return 1;
}

int XViInstrument::PropertyCheck ( const EVD_GDTPinIdArray &pins) // to evaluate apply settings are correct 
{
//    report_changes(pins, "\nXViInstrument PropertieChecks() changes\n");
    CreateChannelList(pins);

	int propertyIndex = 0, props = num_properties(); 
	int pinIndex = 0; 
    const char *xname = NULL;
    const char* valueString = NULL;
    EVD_GDTProperty *propx = NULL;

    for ( pinIndex = 0 ; pinIndex < m_channelCount ; pinIndex++) 
    {
        CXPropertySet* psp = GetDiagramPropertySet(m_slots[pinIndex], m_channels[pinIndex], m_site[pinIndex]);
        if (psp && TypeMatch (m_slots[pinIndex]))
        {
            CXPropertySet& xSet = *psp;
            int enumIndex = GetEnumerationSet (xSet, m_slots[pinIndex], m_channels[pinIndex]);
            for ( propertyIndex = 0; propertyIndex < props; propertyIndex++ ) 
            {   // Update CXPropertySet edit buffer
                propx = get_property (propertyIndex);
                if (propx)
                {
                    if ( propx->has_new_values(pinIndex) )  
                    {
                        xname = propx->get_name(); 
                        valueString = propx->get_any_string(pinIndex);
                        psp->GetProperty(xname).SetValue(valueString);
                        CXPropertyInfo* info = psp->LookupInfo(xname);
                        if(info->sharedResource)
                            UpdateSharedResource(pinIndex, xname, valueString, info->sharedResource);
                    }
                }
            }
            GetPropertiesForChannel(xSet, pinIndex, enumIndex);
        }
    }
    return 0;
}

// Properties have been updated with new data, do required actions
int XViInstrument::ApplyProperties(const EVD_GDTPinIdArray &pins) 
{
//    report_changes(pins, "\nXViInstrument ApplyProperties() changes\n");
    CreateChannelList(pins);

	int pinIndex = 0;

    for ( pinIndex = 0 ; pinIndex < m_channelCount ; pinIndex++) 
    {
        CXPropertySet* psp = GetDiagramPropertySet(m_slots[pinIndex], m_channels[pinIndex], m_site[pinIndex]);
        if (psp && TypeMatch (m_slots[pinIndex]))
        {
            CXPropertySet& xSet = *psp;
            xSet.GotoEditState();
        }
    }
    return 0;
}

// method to capture the current state of the instrument
int XViInstrument::GetProperties(const EVD_GDTPinIdArray &pins)  
{
    CreateChannelList(pins);

	int pinIndex = 0; 

    for ( pinIndex = 0 ; pinIndex < m_channelCount ; pinIndex++) 
    {
        CXPropertySet* psp = GetDiagramPropertySet(m_slots[pinIndex], m_channels[pinIndex], m_site[pinIndex]);
        if (psp && TypeMatch (m_slots[pinIndex]))
        {
            CXPropertySet& xSet = *psp;
            RefreshFromDriver (xSet);
            xSet.EditHardwareState();
            int enumIndex = GetEnumerationSet (xSet, m_slots[pinIndex], m_channels[pinIndex]);
            GetPropertiesForChannel(xSet, pinIndex, enumIndex);
        }
    }
//    op_dump_values(pins, "\nXViInstrument dump of GetProperties() call\n");
    return 0;
}

 // perform requested operation
int XViInstrument::DoOperation( int operationIndex, const EVD_GDTPinIdArray &pins ) 
{
 //   fprintf( stderr, "XViInstrument DoOperation(%d) called \n", operationIndex );
    char* data = NULL;
    int sampleCount, dataSize;

    CreateChannelList (pins);
    if (m_channelCount == 1)
    {
        CXPropertySet* psp = GetDiagramPropertySet(m_slots[0], m_channels[0], m_site[0]);
        if (psp && TypeMatch (m_slots[0]))
        {
            CXPropertySet& xSet = *psp;
            sampleCount = xSet.GetOperationSampleCount (operationIndex);
            dataSize    = xSet.GetOperationDataSize    (operationIndex);
            if (dataSize)
                if (xSet.IsOperationArrayData(operationIndex))
                    data = new char [xSet.ChannelCount() * sampleCount * dataSize];
                else
                    data = new char [xSet.ChannelCount() * dataSize];
            
            xSet.DoOperation ((unsigned int) operationIndex, data, sampleCount);
            if (dataSize)
            {
            // do something with operations data.
                //double lastMeasure;
                //lastMeasure = *((double*) data);
            // do something with operations data.
                delete [] data;
            }
        }
    }
    else
        fprintf( stderr, "XInstrument DoOperation pin list length must equal 1, (%d) was passed \n", m_channelCount );
    return 0;
 } 
 
void XViInstrument::RefreshFromDriver (CXPropertySet& xSet)
{
    xSet.DoOperation (VI_OPER_ALARMS, NULL, 0);
}


