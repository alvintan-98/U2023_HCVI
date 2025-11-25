// Tester gdt interface to GDT GUI

#include <time.h>

#include "IDrivers.h"
#include "InitTester.h"

#ifndef TESTER_RESOURCE_H
#endif
#ifndef GDT_TESTER_H
#include "GDT_Tester.h"
#endif

XTesterInstrument::XTesterInstrument() : XInstrument()
{
}

XTesterInstrument::~XTesterInstrument()
{
}

void XTesterInstrument::ClearAndDestroy ()
{
    UINT zero = 0;
    m_xSet.CreateSet (&zero, &zero, 1);
}

int XTesterInstrument::OnLoad ()
{
    ClearAndDestroy();
    return TRUE;
}

int XTesterInstrument::OnUnload ()
{
    ClearAndDestroy();
    return TRUE;
}

UINT XTesterInstrument::CreateChannelList  (const EVD_GDTPinIdArray &pins)
{
    m_channelCount = 1;
    return 1;
}

int XTesterInstrument::Initialize() 
{   
//    fprintf( stderr, "X Series Tester::initialize()\n" );
    UINT zero = 0;
    m_xSet.CreateSet (&zero, &zero, 1);
 
  // properties
    LoadAllProperties(m_xSet);
    
  // operations
    LoadAllOperations (m_xSet);
  
  // links     
    StiSba* sba = (StiSba*) GetIDriverPointer(TH_SLOT_SBA);
    const char *xmlFile = "AnalogBus.xml";
    if (sba->IsSsba(SBASLOT))
        xmlFile = "InterCageAnalogBus.xml";
    insert_link ( 0, new EVD_GDTLink( "DVM",        "DVM.xml", "DVM") );
    insert_link ( 1, new EVD_GDTLink( "Sync Bus",   "InterCageSyncBus.xml", "Sync Bus") );
    insert_link ( 2, new EVD_GDTLink( "Analog Bus", xmlFile, "Analog Bus") );
    insert_link ( 3, new EVD_GDTLink( "Sequencer",  "Sequencer.xml", "Sequencer") );

    // enumerations
    LoadAllEnumStrings(m_xSet);
    return 1;
}

int XTesterInstrument::GetPropertiesForChannel(CXPropertySet& xSet, int pinIndex, int enumIndex)  
{   // Used by both GetProperties and PropertyCheck to update an individual channel.
    int propertyIndex = 0, numProperties = num_properties(); 
    const char *xname = NULL;
    GDT_PROPERTY_TYPE xtype = GDT_PROPERTY_TYPE_NULL; 
    EVD_GDTProperty *propx = NULL; 
    char text[128];

    for ( propertyIndex = 0; propertyIndex < numProperties ; propertyIndex++ ) // iterate thru all properties 
    {
        propx = get_property (propertyIndex); // get property object
        if ( propx )
        {
            xname = propx->get_name();  // get the name of the property 
            xtype = propx->get_type();  // get the data type of the property
            CXProperty property = xSet.GetProperty (xname);
            switch (xtype)
            {
            case GDT_PROPERTY_TYPE_STRING:
                propx->change_property_string(pinIndex, property.GetStringValue(text, TRUE, TRUE));
                break;
            case GDT_PROPERTY_TYPE_ENUM:
                if (property.GetType() == CX_PROPERTY_TYPE_ENUM)
                {
                    propx->change_pin_enumeration (pinIndex, enumIndex);
                    LoadEnumStrings (xname, xSet);
                }
                propx->change_property_enum(pinIndex, property.GetStringValue(text));
                break;
            case GDT_PROPERTY_TYPE_BOOLEAN:
                propx->change_property_boolean(pinIndex, property.GetIntValue());
                break;
            }
            if (is_property_checked())
            {
                if (! property.IsApplied())
                {
                    propx->change_property_applied (pinIndex, 1);
                    if (propertyIndex >= 13 && propertyIndex <= 28) // Indexes from TesterPropertSet.  Makes list dirty as well as relays.
                    {
                        EVD_GDTProperty *propxx = get_property (propertyIndex + 16); 
                        propxx->change_property_applied (pinIndex, 1); 
                    }
                }
                else if (propertyIndex < 29 && propertyIndex > 45)
                    propx->change_property_applied (pinIndex, 0); 
            }
        }
    }
    return 0;
}

C_DRIVER_API IDRIVERS_API EVD_GDTInstrument* cx_gdt_instance()
{
    EVD_GDTInstrument* propertySet = new XTesterInstrument;
    return propertySet;
}


