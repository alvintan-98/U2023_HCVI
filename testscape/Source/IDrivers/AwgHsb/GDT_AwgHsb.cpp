 
#include <time.h>

#include "IDrivers.h"
#include "InitTester.h"
#include <evx_include/tester_resource.h>
#include "GDT_AwgHsb.h"
#include "AwgHsbIDriver.h"

AwgHsbInstrument::AwgHsbInstrument():XInstrument () 
{
    for (int i = 0 ; i < MAX_AWGHSB_CHANNELS ; i++) 
        m_diagrams[i] = NULL;
}

AwgHsbInstrument::~AwgHsbInstrument()
{
    ClearAndDestroy();
}

void AwgHsbInstrument::ClearAndDestroy ()
{
    for (int i = 0 ; i < MAX_AWGHSB_CHANNELS ; i++) 
    {
        if (m_diagrams[i])
        {
            delete m_diagrams[i];
            m_diagrams[i] = NULL;
        }
    }
    m_lastDiagram = 0;
}

int AwgHsbInstrument::OnLoad ()
{
    ClearAndDestroy();
    return TRUE;
}

int AwgHsbInstrument::OnUnload ()
{
    ClearAndDestroy();
    return TRUE;
}

int AwgHsbInstrument::GetEnumerationSet (CXPropertySet& xSet, UINT slot, UINT channel)
{
    
    for (int i = 0 ; i < m_lastDiagram ; i++)
    {
        if (m_diagrams[i])
            if (m_diagrams[i]->slot == slot && m_diagrams[i]->channel == channel)
                return m_diagrams[i]->enumSet;
    }
    return 0;
}
CXPropertySet* AwgHsbInstrument::GetDiagramPropertySet (UINT slot, UINT channel, int site)
{
    int i;
    for (i = 0 ; i < m_lastDiagram ; i++)
    {
        if (m_diagrams[i])
            if (m_diagrams[i]->slot == slot && m_diagrams[i]->channel == channel)
                return &m_diagrams[i]->xSet;
    }
    AwgHsbDiagramReference* newDiagram = new AwgHsbDiagramReference;
    AwgHsbPropertySet* newSet = &newDiagram->xSet;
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
UINT AwgHsbInstrument::CreateChannelList (const EVD_GDTPinIdArray &pins)
{
    int pinIndex = 0, pinmax = pins.get_num(); 
    int slot, channel;
    //GDT_PROPERTY_TYPE xtype = GDT_PROPERTY_TYPE_NULL; 
    const EVD_GDTPinId *pinx = NULL;
    int awghsb_chan = 0;
    m_channelCount = 0;
    StiAwgHsb* awghsb = (StiAwgHsb*) GetIDriverPointer(TH_SLOT_AWGHSB);
    for ( pinIndex = 0; pinIndex < pinmax; pinIndex++ )   // iterate thru all the per-pin data 
    {
        pinx = pins.get_pin(pinIndex);  // read a pin object 
        if (pinx)   // report the pin name od this index
        {
            int resource = pinx->get_resource();
            if(resource >= AWGHSB1 && resource <= AWGHSB48)
                awghsb_chan = resource - AWGHSB1 + 1;
            else if(resource >= SWGHSB1 && resource <= SWGHSB48)
                awghsb_chan = resource - SWGHSB1 + 1;
            slot    = awghsb->GetSlotFromPin (awghsb_chan, TH_SLOT_AWGHSB);
            channel = awghsb->GetChanFromPin (awghsb_chan, TH_SLOT_AWGHSB);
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
int AwgHsbInstrument::Initialize() 
{   
    AwgHsbPropertySet xSet;  // For property information only.

    // properties
    LoadAllProperties(xSet);
    
    // operations
    LoadAllOperations (xSet);
  
    // links       
    insert_link ( 0, new EVD_GDTLink( "GDT_AWGHSB_LINK1", "SwgHsbChannel.xml", "AWGHSB") );
    // initialize enumerations
    LoadAllEnumStrings (xSet);
    return 1;
}

void AwgHsbInstrument::RefreshFromDriver (CXPropertySet& xSet)
{
	//xSet.DoOperation (AWGHSB_OPER_ALARMS, NULL, 0);
}

C_DRIVER_API IDRIVERS_API EVD_GDTInstrument* awghsb_gdt_instance()
{
    EVD_GDTInstrument* propertySet = new AwgHsbInstrument;
    return propertySet;
}
/*
void AwgHsbInstrument::UpdateSharedResource (UINT slot, UINT chans, const char *xname, const char valueString)
{
    for (int i = 0 ; i < m_lastDiagram ; i++)
    {
        if (m_diagrams[i])
            if (m_diagrams[i]->slot == slot && m_diagrams[i]->channel == channel)
                return &m_diagrams[i]->xSet;
    }
}
*/
int AwgHsbInstrument::PropertyCheck ( const EVD_GDTPinIdArray &pins) // to evaluate apply settings are correct 
{
//    report_changes(pins, "\nXViInstrument PropertieChecks() called\n");
    CreateChannelList(pins);
    
    //BOOL connect_dut = FALSE;
    int propertyIndex = 0, props = num_properties(); 
    int pinIndex = 0/*, pinmax = pins.get_num()*/; 
    const char *xname = NULL;
    const char* valueString = NULL;
    EVD_GDTProperty *propx = NULL; 

    for ( pinIndex = 0 ; pinIndex < m_channelCount ; pinIndex++) 
    {
        CXPropertySet* psp = GetDiagramPropertySet(m_slots[pinIndex], m_channels[pinIndex], m_site[pinIndex]);
        if (psp)
        {
            CXPropertySet& xSet = *psp;
            //int enumIndex = GetEnumerationSet (xSet, m_slots[pinIndex], m_channels[pinIndex]);
            for ( propertyIndex = 0; propertyIndex < props; propertyIndex++ ) 
            {   // Update CXPropertySet edit buffer
                propx = get_property (propertyIndex);
                if (propx)
                {
                    if ( propx->has_new_values(pinIndex) )  
                    {
                        xname = propx->get_name(); 
                        valueString = propx->get_any_string(pinIndex);
                        if(strcmp(xname,"Out of AC Spec") == 0)
                        {
                            if(strcmp(valueString,"Extended") == 0)
                            {
                               // xSet.GetProperty("Extended").SetValue("Enable");  
                               // xSet.GetProperty(xname).SetValue("Disable");  
                                UpdateSharedResource(pinIndex, xname,"Disable", 0x3);
                                UpdateSharedResource(pinIndex, "Extended","Enable", 0x3);
                                continue;
                            }
                            else
                            {
                               // xSet.GetProperty("Extended").SetValue("Disable"); 
                                UpdateSharedResource(pinIndex, "Extended","Disable", 0x3);
                            }
                        }
                        else if(strcmp(xname,"Waveform Loops") == 0)
                        {
                            if(strcmp(valueString,"Continuous") == 0)
                            {
                               xSet.GetProperty(xname).SetValue("0"); 
                               continue;
                            }
                        }
                        xSet.GetProperty(xname).SetValue(valueString);
                        CXPropertyInfo* info = xSet.LookupInfo(xname);
                        if(info->sharedResource)
                            UpdateSharedResource(pinIndex, xname, valueString, info->sharedResource);    
                        
                    }
                }
            }
           // GetPropertiesForChannel(xSet, pinIndex, enumIndex);
        }
    }
    //Need to do this outside of the upper for loop because some later pinIndexes may change GDT pannels for previous pinIndexes
    for ( pinIndex = 0 ; pinIndex < m_channelCount ; pinIndex++) 
    {
        CXPropertySet* psp = GetDiagramPropertySet(m_slots[pinIndex], m_channels[pinIndex], m_site[pinIndex]);
        if (psp)
        {
            CXPropertySet& xSet = *psp;
            int enumIndex = GetEnumerationSet (xSet, m_slots[pinIndex], m_channels[pinIndex]);
            GetPropertiesForChannel(xSet, pinIndex, enumIndex);
        }
    }

    return 0;
}
int AwgHsbInstrument::GetPropertiesForChannel(CXPropertySet& xSet, int pinIndex, int enumIndex)  
{   // Used by both GetProperties and PropertyCheck to update an individual channel.
    int propertyIndex = 0, numProperties = num_properties(); 
    const char *xname = NULL;
    GDT_PROPERTY_TYPE xtype = GDT_PROPERTY_TYPE_NULL; 
    EVD_GDTProperty *propx = NULL; 
    char text[128];
    //BOOL updateDutCon = FALSE;
    for ( propertyIndex = 0; propertyIndex < numProperties ; propertyIndex++ ) // iterate thru all properties 
    {
        propx = get_property (propertyIndex); // get property object
        if ( propx )
        {
            xname = propx->get_name();  // get the name of the property 
            xtype = propx->get_type();  // get the data type of the property
            CXProperty property = xSet.GetProperty (xname);
            //put back the default state
            if(strcmp(xname,"Clear Marker") == 0||strcmp(xname,"Clear Marker Name")==0||strcmp(xname,"Jump Pattern")==0||
               strcmp(xname,"Jump Pattern Name")==0||strcmp(xname,"Lo Freq")==0||strcmp(xname,"Interpolation")==0||
               strcmp(xname,"Sine Frequency")==0||strcmp(xname,"Sine Phase")==0||strcmp(xname,"Next Syncline")==0||
               strcmp(xname,"Marker Syncline")==0||strcmp(xname,"Hold Last Value")==0||strcmp(xname,"DC On Stop")==0||
               strcmp(xname,"Flags")==0||strcmp(xname,"Sample Rate Mode")==0||strcmp(xname,"Extended")==0||
               strcmp(xname,"Pattern Gain")==0||strcmp(xname,"Invert Q")==0)
                propx->set_state((PROPERTY_STATE_FLAGS)1);
            if(!AwgHsbIsSwgHsb(m_slots[pinIndex]))
            {
                if(AwgHsbGetVerNum(m_slots[pinIndex]) <= 2)
                {
                    if(strcmp(xname,"Clear Marker") == 0||strcmp(xname,"Clear Marker Name")==0||strcmp(xname,"Jump Pattern")==0||
                       strcmp(xname,"Jump Pattern Name")==0||strcmp(xname,"Lo Freq")==0||strcmp(xname,"Interpolation")==0||
                       strcmp(xname,"Sine Frequency")==0||strcmp(xname,"Sine Phase")==0||strcmp(xname,"Next Syncline")==0||
                       strcmp(xname,"Marker Syncline")==0||strcmp(xname,"Hold Last Value")==0||strcmp(xname,"DC On Stop")==0||
                       strcmp(xname,"Flags")==0||strcmp(xname,"Sample Rate Mode")==0||strcmp(xname,"Extended")==0||
                       strcmp(xname,"Pattern Gain")==0||strcmp(xname,"Invert Q")==0)
                        propx->reset_state((PROPERTY_STATE_FLAGS)1);
                }
                else
                {
                    if(strcmp(xname,"Jump Pattern")==0||strcmp(xname,"Jump Pattern Name")==0||strcmp(xname,"Lo Freq")==0||
                       strcmp(xname,"Sine Frequency")==0||strcmp(xname,"Sine Phase")==0||strcmp(xname,"Next Syncline")==0||
                       strcmp(xname,"Flags")==0||strcmp(xname,"Sample Rate Mode")==0||strcmp(xname,"Extended")==0||
                       strcmp(xname,"Invert Q")==0)
                        propx->reset_state((PROPERTY_STATE_FLAGS)1);
                }
            }
            switch (xtype)
            {
            case GDT_PROPERTY_TYPE_STRING:
                property.GetStringValue(text, TRUE, TRUE);
                if(strcmp(xname, "Range") == 0)
                {
                    if(strcmp(text, "-99.99 V") == 0)
                        strcpy(text, "0.0 V");
                }
               else if(strcmp(xname,"Interpolation") == 0)
               {
                   if(strcmp(text,"0") == 0)
                       strcpy(text,"N/A");
               } 
               else if(strcmp(xname,"Waveform Loops") == 0)
               {
                   if(strcmp(text,"0") == 0)
                       strcpy(text, "Continuous");
               }
               propx->change_property_string(pinIndex, text);
               break;
            case GDT_PROPERTY_TYPE_ENUM:
                if (property.GetType() == CX_PROPERTY_TYPE_ENUM)
                {
                    propx->change_pin_enumeration (pinIndex, enumIndex);
                    LoadEnumStrings (property, propx, enumIndex);
                }
                property.GetStringValue(text);
                if(strcmp(xname, "Out of AC Spec") == 0)
                {
                    if(xSet.GetProperty ("Extended").GetIntValue() != 0)
                    {
                        //strcpy(text,"extended");
                        propx->change_property_enum(pinIndex, "Extended");
                        continue;
                    }
                }
                else if(strcmp(xname, "Filter") == 0)
                {
                    if(AwgHsbIsSwgHsb(m_slots[pinIndex]) && strcmp(text, "70 MHz") == 0)
                        continue;
                    else if(!AwgHsbIsSwgHsb(m_slots[pinIndex]) && strcmp(text, "10 MHz") == 0)
                        continue;
                }
                else if(strcmp(xname,"Clear Marker") == 0)
                    xSet.GetProperty("Clear Marker Name").SetValue(text);
                else if(strcmp(xname,"Dut Connection") == 0)
                {
                    if(strcmp(text, "System Coax") == 0||strcmp(text, "User Coax") == 0||strcmp(text, "Cal Coax") == 0)
                        continue;
                }
                propx->change_property_enum(pinIndex, text);
                break;
            case GDT_PROPERTY_TYPE_BOOLEAN:
                propx->change_property_boolean(pinIndex, property.GetIntValue());
                break;
            }
            if (is_property_checked())
            {
                if (! property.IsApplied())
                    propx->change_property_applied (pinIndex, 1); 
                else
                    propx->change_property_applied (pinIndex, 0); 
            }
        }
    }
    return 0;
}
// method to capture the current state of the instrument
int AwgHsbInstrument::GetProperties(const EVD_GDTPinIdArray &pins)  
{
    CreateChannelList(pins);
    //BOOL bl2 = FALSE;
    BOOL bl3 = FALSE;
    BOOL swg = FALSE;
    for(int chan = 0; chan < m_channelCount; chan++)
    {
        if(AwgHsbIsSwgHsb(m_slots[chan]))
            swg = TRUE;
        else if(AwgHsbGetVerNum(m_slots[chan]) <= 2)
            /*bl2 = TRUE*/;
        else 
            bl3 = TRUE;
    }
    EVD_GDTLink *link = get_link(0);
    if(link)
    {
        if(swg)
            link->set_link("SwgHsbChannel.xml" );
        else if(bl3)
            link->set_link("AwgHsbChannelBl3.xml");
        else
            link->set_link("AwgHsbChannelBl2.xml");
    }
    //int propertyIndex = 0, props = num_properties(); 
    int pinIndex = 0/*, pinmax = pins.get_num()*/;
    //const char *xname = NULL;
    //GDT_PROPERTY_TYPE xtype = GDT_PROPERTY_TYPE_NULL; 
    //EVD_GDTProperty *propx = NULL; 
    //char text[128];

    for ( pinIndex = 0 ; pinIndex < m_channelCount ; pinIndex++) 
    {
        CXPropertySet* psp = GetDiagramPropertySet(m_slots[pinIndex], m_channels[pinIndex], m_site[pinIndex]);
        AwgHsbSyncShadow(m_slots[pinIndex]);
        if (psp)
        {
            CXPropertySet& xSet = *psp;
            RefreshFromDriver (xSet);
            xSet.EditHardwareState();
            int enumIndex = GetEnumerationSet (xSet, m_slots[pinIndex], m_channels[pinIndex]);
            GetPropertiesForChannel(xSet, pinIndex, enumIndex);
        }
    }
//    op_dump_values(pins, "\nXInstrument dump of GetProperties() call\n");
    return 0;
}
