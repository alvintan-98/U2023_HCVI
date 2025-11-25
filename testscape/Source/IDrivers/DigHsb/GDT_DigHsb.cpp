 
#include <time.h>

#include "IDrivers.h"
#include "InitTester.h"
#include <evx_include/tester_resource.h>
#include "GDT_DigHsb.h"
#include "DigHsbIDriver.h"
DigHsbInstrument::DigHsbInstrument():XInstrument () 
{
    for (int i = 0 ; i < MAX_DIGHSB_CHANNELS ; i++) 
        m_diagrams[i] = NULL;
}

DigHsbInstrument::~DigHsbInstrument()
{
    ClearAndDestroy();
}

void DigHsbInstrument::ClearAndDestroy ()
{
    for (int i = 0 ; i < MAX_DIGHSB_CHANNELS ; i++) 
    {
        if (m_diagrams[i])
        {
            delete m_diagrams[i];
            m_diagrams[i] = NULL;
        }
    }
    m_lastDiagram = 0;
}

int DigHsbInstrument::OnLoad ()
{
    ClearAndDestroy();
    return TRUE;
}

int DigHsbInstrument::OnUnload ()
{
    ClearAndDestroy();
    return TRUE;
}

int DigHsbInstrument::GetEnumerationSet (CXPropertySet& xSet, UINT slot, UINT channel)
{
    
    for (int i = 0 ; i < m_lastDiagram ; i++)
    {
        if (m_diagrams[i])
            if (m_diagrams[i]->slot == slot && m_diagrams[i]->channel == channel)
                return m_diagrams[i]->enumSet;
    }
    return 0;
}
CXPropertySet* DigHsbInstrument::GetDiagramPropertySet (UINT slot, UINT channel, int site)
{
    int i;
    for (i = 0 ; i < m_lastDiagram ; i++)
    {
        if (m_diagrams[i])
            if (m_diagrams[i]->slot == slot && m_diagrams[i]->channel == channel)
                return &m_diagrams[i]->xSet;
    }
    DigHsbDiagramReference* newDiagram = new DigHsbDiagramReference;
    DigHsbPropertySet* newSet = &newDiagram->xSet;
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
UINT DigHsbInstrument::CreateChannelList (const EVD_GDTPinIdArray &pins)
{
    int pinIndex = 0, pinmax = pins.get_num(); 
    int slot, channel;
    //GDT_PROPERTY_TYPE xtype = GDT_PROPERTY_TYPE_NULL; 
    const EVD_GDTPinId *pinx = NULL;
    int dighsb_chan;
    m_channelCount = 0;
    StiDigHsb* dighsb = (StiDigHsb*) GetIDriverPointer(TH_SLOT_DIGHSB);
    for ( pinIndex = 0; pinIndex < pinmax; pinIndex++ )   // iterate thru all the per-pin data 
    {
        pinx = pins.get_pin(pinIndex);  // read a pin object 
        if (pinx)   // report the pin name od this index
        {
            dighsb_chan = pinx->get_resource() - DIGHSB1 + 1;
            slot    = dighsb->GetSlotFromPin (dighsb_chan, TH_SLOT_DIGHSB);
            channel = dighsb->GetChanFromPin (dighsb_chan, TH_SLOT_DIGHSB);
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
int DigHsbInstrument::Initialize() 
{   
    DigHsbPropertySet xSet;  // For property information only.

    // properties
    LoadAllProperties(xSet);
    
    // operations
    LoadAllOperations (xSet);
  
    // links     
    insert_link ( 0, new EVD_GDTLink( "GDT_DIGHSB_LINK1", "DigHsbChannel.xml", "DIGHSB") );

    // initialize enumerations
    LoadAllEnumStrings (xSet);
    return 1;
}

void DigHsbInstrument::RefreshFromDriver (CXPropertySet& xSet)
{
	//xSet.DoOperation (DIGHSB_OPER_ALARMS, NULL, 0);
}

C_DRIVER_API IDRIVERS_API EVD_GDTInstrument* dighsb_gdt_instance()
{
    EVD_GDTInstrument* propertySet = new DigHsbInstrument;
    return propertySet;
}
#if 0
int DigHsbInstrument::PropertyCheck ( const EVD_GDTPinIdArray &pins) // to evaluate apply settings are correct 
{
//    report_changes(pins, "\nXViInstrument PropertieChecks() called\n");
    CreateChannelList(pins);
    BOOL connect_dut = FALSE;
    int propertyIndex = 0, props = num_properties(); 
    int pinIndex = 0, pinmax = pins.get_num(); 
    const char *xname = NULL;
    const char* valueString = NULL;
    EVD_GDTProperty *propx = NULL; 

    for ( pinIndex = 0 ; pinIndex < m_channelCount ; pinIndex++) 
    {
        CXPropertySet* psp = GetDiagramPropertySet(m_slots[pinIndex], m_channels[pinIndex], m_site[pinIndex]);
        if (psp)
        {
            CXPropertySet& xSet = *psp;
            int enumIndex = GetEnumerationSet (xSet, m_slots[pinIndex], m_channels[pinIndex]);
            for ( propertyIndex = 0; propertyIndex < props; propertyIndex++ ) 
            {   // Update CXPropertySet edit buffer
                propx = get_property (propertyIndex);
                if (propx)
                {
                    if ( propx->has_checked_values() )  
                    {
                        xname = propx->get_name(); 
                        valueString = propx->get_any_string(pinIndex);
                        /*
                        if(strcmp(xname,"Coax Connection") == 0||strcmp(xname,"Dut Connection") == 0)
                        {
                            propx = get_property ("Dut Coax");
                            const char* tmpStr = propx->get_any_string(pinIndex);
                            if((strcmp(tmpStr,"OPENED") == 0 && strcmp(xname,"Dut Connection") == 0)||
                               (strcmp(tmpStr,"CLOSED") == 0 && strcmp(xname,"Coax Connection") == 0))
                                continue;
                        }
                        */
                        xSet.GetProperty(xname).SetValue(valueString);
                        /*
                        if(strcmp(xname,"Dut Coax") == 0)
                        {
                            if(strcmp(valueString,"OPENED") == 0)
                            {
                                propx = get_property ("Coax Connection");
                                valueString = propx->get_any_string(pinIndex);
                                xSet.GetProperty("Coax Connection").SetValue(valueString);   
                            }
                            else
                            {
                                propx = get_property ("Dut Connection");
                                valueString = propx->get_any_string(pinIndex);
                                xSet.GetProperty("Dut Connection").SetValue(valueString); 
                            }
                        }
                        */
                    }
                }
            }
            GetPropertiesForChannel(xSet, pinIndex, enumIndex);
        }
    }
    return 0;
}
#endif
int DigHsbInstrument::GetPropertiesForChannel(CXPropertySet& xSet, int pinIndex, int enumIndex)  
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
            if(strcmp(xname,"Digital Filter") == 0||strcmp(xname,"Lo Freq") == 0||strcmp(xname,"Decimation") == 0||strcmp(xname,"Utp Average") == 0)
                propx->set_state((PROPERTY_STATE_FLAGS)1);
            if(DigHsbGetVerNum(m_slots[pinIndex]) <= 2)
            {
                if(strcmp(xname,"Digital Filter") == 0||strcmp(xname,"Lo Freq") == 0||strcmp(xname,"Decimation") == 0||strcmp(xname,"Utp Average") == 0)
                    propx->reset_state((PROPERTY_STATE_FLAGS)1);
            }
            switch (xtype)
            {
            case GDT_PROPERTY_TYPE_STRING:
               {
                   if(strcmp(xname,"Digital Filter") == 0)
                   {
                       CXProperty tmpProp = xSet.GetProperty ("Decimation");
                       unsigned short dec = tmpProp.GetRegValue();
                       double val = property.GetDoubleValue();
                       if(dec != 0)
                       {
                           val = val*0.44/dec;
                           property.MakeFloatString(text, val, U_Hz, TRUE, TRUE);
                       }
                       else
                           strcpy(text,"N/A");
                       
                   }
                   if(strcmp(xname,"Decimation") == 0)
                   {
                       property.GetStringValue(text, TRUE, TRUE);
                       if(strcmp(text,"0") == 0)
                           strcpy(text,"N/A");
                   }
                   else
                       property.GetStringValue(text, TRUE, TRUE);
                   propx->change_property_string(pinIndex, text);
               }
                break;
            case GDT_PROPERTY_TYPE_ENUM:
                if (property.GetType() == CX_PROPERTY_TYPE_ENUM)
                {
                    propx->change_pin_enumeration (pinIndex, enumIndex);
                    LoadEnumStrings (property, propx, enumIndex);
                }
                property.GetStringValue(text);
                //if(strcmp(xname,"Selected Waveform") == 0 && strcmp(text,"") != 0)
                //    DigHsbGdtUpdateWaveformInfo(m_slots[pinIndex], m_channels[pinIndex], text);
                //if(strcmp(xname, "Dut Coax") == 0 && (strcmp(text,"CLOSED")==0))
                //    updateDutCon = TRUE;

                if(strcmp(xname,"Dut Connection") == 0)
                {
                    if(strcmp(text,"System Coax") == 0||strcmp(text,"User Coax") == 0||strcmp(text,"Cal Coax") == 0)
                        strcpy(text,"None");
                }
                else if(strcmp(xname,"Coax Connection") == 0)
                {
                    if(!(strcmp(text,"System Coax") == 0||strcmp(text,"User Coax") == 0||strcmp(text,"Cal Coax") == 0))
                        strcpy(text,"None");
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
int DigHsbInstrument::GetProperties(const EVD_GDTPinIdArray &pins)  
{
    CreateChannelList(pins);
    //BOOL bl2 = FALSE;
    BOOL bl3 = FALSE;
    for(int chan = 0; chan < m_channelCount; chan++)
    {
        if(DigHsbGetVerNum(m_slots[chan]) <= 2)
            /*bl2 = TRUE*/;
        else 
            bl3 = TRUE;
    }
    EVD_GDTLink *link = get_link(0);
    if(link)
    {
        if(bl3)
            link->set_link("DigHsbChannelBl3.xml");
        else
            link->set_link("DigHsbChannelBl2.xml");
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
        DigHsbSyncShadow(m_slots[pinIndex]);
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
