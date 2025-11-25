// X series drivers base class gdt interface to the GDT GUI

#include <time.h>

#include "IDrivers.h"
#include "GDTXInstrument.h"

#ifndef TESTER_RESOURCE_H
#endif

XInstrument::XInstrument()
  :EVD_GDTInstrument () 
{
    for (int i = 0 ; i < MAX_CHANNELS_PER_API ; i++) 
    {
        m_slots[i] = 0;
        m_channels[i] = 0;
        m_site[i] = 0;
    }
    m_channelCount = 0;
    m_lastDiagram = 0;
}

XInstrument::~XInstrument()
{
}

void XInstrument::CreateEnumerationSets (CXPropertySet& xSet, int enumIndex)
{
    int i;

    EVD_GDTProperty* epropx;
    for (i = 0 ; i < xSet.NumProperties() ; i++)
    {
        CXProperty property = xSet.GetProperty(i);
        if (property.GetClassification() == 1)
        {
            EVD_GDTProperty* epropx = get_property (property.GetName());
            if (epropx)
                if (property.GetType() == CX_PROPERTY_TYPE_ENUM)
                {
                    epropx->obtain_enumeration ();
                }
        }
    }
}

void XInstrument::LoadEnumStrings (CXProperty& property, EVD_GDTProperty* epropx, int enumIndex)
{   // Dynamically change enumeration drop lists.
    char text[64];
    char allText[2048];
    int count = property.GetText(allText);
    if (epropx)
    {
        if (property.GetType() == CX_PROPERTY_TYPE_ENUM)
        {
            EVD_GDTEnumeration* enumeration = epropx->get_enumeration(enumIndex);
            if(enumeration)
            {
                enumeration->Zap();
				
				if ( count == 0 )	//	if no enum strings then do the following to clear things out
				{
                    enumeration->set_element_int ( 0, "  ", 0 );
				}
				else for (int i = 0 ; i < count ; i++)
				{
                    enumeration->set_element_int ( i, CXProperty::ExtractSingle (text, allText, i), i );
				}

            }
        }
    }
}

void XInstrument::LoadEnumStrings (const char* property, CXPropertySet& xSet)
{   // Initialization or when the enumeration list never changes.
    char text[64];
    char allText[2048];
    EVD_GDTProperty* epropx = get_property (property);
    int count = xSet.GetProperty(property).GetText(allText);
    if (epropx)
        if (epropx->get_type() == GDT_PROPERTY_TYPE_ENUM)
        {
            epropx->enum_zap();
            for (int i = 0 ; i < count ; i++)
                epropx->change_enum_int ( i, CXProperty::ExtractSingle (text, allText, i), i );
        }
}

void XInstrument::LoadAllEnumStrings (CXPropertySet& xSet)
{   // Initialization or when it enumeration list never changes.
    int i;
    EVD_GDTProperty* epropx;
    for (i = 0 ; i < xSet.NumProperties() ; i++)
    {
        CXProperty property = xSet.GetProperty(i);
        if (property.GetClassification() == 1)
            if (property.GetType() == CX_PROPERTY_TYPE_ENUM     || 
                property.GetType() == CX_PROPERTY_TYPE_RELAY_OC ||
                property.GetType() == CX_PROPERTY_TYPE_RELAY_CO)
                LoadEnumStrings (property.GetName(), xSet);
    }
}

GDT_PROPERTY_TYPE XInstrument::CXToGdtType(const CXProperty& property)
{
    GDT_PROPERTY_TYPE gdtType = GDT_PROPERTY_TYPE_NULL;
    CX_PROPERTY_TYPE cxType = property.GetType();
    switch (cxType)
    {
    case CX_PROPERTY_TYPE_RELAY_OC:
    case CX_PROPERTY_TYPE_RELAY_CO:
    case CX_PROPERTY_TYPE_ENUM:
        gdtType = GDT_PROPERTY_TYPE_ENUM;
        break;
    case CX_PROPERTY_TYPE_BOOL:
        gdtType = GDT_PROPERTY_TYPE_BOOLEAN;
        break;
    case CX_PROPERTY_TYPE_INT16:
    case CX_PROPERTY_TYPE_INT32:
    case CX_PROPERTY_TYPE_FLOAT:
    case CX_PROPERTY_TYPE_STRING:
    case CX_PROPERTY_TYPE_DOUBLE:
        gdtType = GDT_PROPERTY_TYPE_STRING;
        break;
    }
    if (cxType == CX_PROPERTY_TYPE_ENUM && ! property.IsEditable())
        gdtType = GDT_PROPERTY_TYPE_STRING;
    return gdtType;
}

void XInstrument::LoadAllProperties (CXPropertySet& xSet)
{
    int i, count = 0;
    BOOL editable;
    EVD_GDTProperty* epropx;
    for (i = 0 ; i < xSet.NumProperties() ; i++)
    {
        CXProperty property = xSet.GetProperty(i);
        if (property.GetClassification() == 1)
        {
            editable = property.IsEditable();
            if (property.GetType() == CX_PROPERTY_TYPE_ENUM  ||
                property.GetType() == CX_PROPERTY_TYPE_INT32 ||
                property.GetType() == CX_PROPERTY_TYPE_DOUBLE)
                editable = TRUE;
            insert_property (count, new EVD_GDTProperty (property.GetName(), CXToGdtType (property), NULL, editable, NULL, 1) );
            count++;
        }
    }
}

void XInstrument::LoadAllOperations (CXPropertySet& xSet)
{
    int i;
    const char* name;
    for (i = 0 ; i < xSet.NumOperations() ; i++)
    {
        name = xSet.GetOperationName(i);
        insert_operation( i, new EVD_GDTOperation (name) );
    }
}

int XInstrument::GetPropertiesForChannel(CXPropertySet& xSet, int pinIndex, int enumIndex)  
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
                    LoadEnumStrings (property, propx, enumIndex);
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
                    propx->change_property_applied (pinIndex, 1); 
                else
                    propx->change_property_applied (pinIndex, 0); 
            }
        }
    }
    return 0;
}

int XInstrument::PropertyCheck ( const EVD_GDTPinIdArray &pins) // to evaluate apply settings are correct 
{
#if 0
   //	report_changes(pins, "\nXInstrument PropertyChecks() called\n");
    //=====================================================================
  // val debug code
  //=====================================================================
   
    int pri = 0, prnum = num_properties();
    int pni = 0, pnum = pins.get_num();
    GDT_PROPERTY_TYPE xtype = GDT_PROPERTY_TYPE_NULL;
    const EVD_GDTPropertyData *datan = NULL;
    const EVD_GDTProperty *propn = NULL;
    const EVD_GDTPinId *pinn = NULL;
   
    fprintf ( stderr, "XInstrument::PropertyCheck() property_check_index = %d \n", get_property_check_index() );
    for ( pni = 0; pni<pnum; pni++ ) // walk pins
      {
        pinn = pins.get_pin(pni);  // get pin structure
         if (pinn)
          {
            fprintf ( stderr, "pin[%d] { %s %d %d %d }\n",
                      pni,
                      pinn->get_name()? pinn->get_name():"???",
                      pinn->get_pgid(), //  returns pgid value
                      pinn->get_site(), // returns site value
                      pinn->get_resource() ); //  returns adapterboard resource value
           
            for ( pri = 0; pri<prnum; pri++ ) // iterate thru properties
              {
                datan = read_property_data ( pri, pni );
                propn = read_property (pri); // get property
                if ( propn && datan )
                  {
                    fprintf ( stderr, "\tproperty[%2d] nv[%d] chk[%d] pinnv[%d] pinchk[%d] pinapp[%d] stat[0x%X] %s(%s) %s\n",
                              pri, // prop index
                               propn->has_new_values(),         // prop has new values
                              propn->has_checked_values(),     // prop has checked values
                              propn->has_new_values(pni),      // pin property has new valies
                              propn->has_checked_values(pni),  // pin has checked values
                              propn->get_property_applied(pni), // pin has applied value
                              datan->get_status(),    // pin data status
                              propn->get_name()? propn->get_name():"XXX", // prop name
                              GDTPropertyTypeName( propn->get_type()),    // prop type name
                              propn->get_any_string(pni)?propn->get_any_string(pni) : "..."  ); // pin prop value
                  }
              }
          }
        else
          fprintf ( stderr, "pin[%d] ERROR, defined but is NULL ", pni);
       }
    fprintf ( stderr, "XInstrument::PropertyCheck() eval done\n" );

  //=====================================================================
  // val debug code
  //===================================================================== 
#endif
    CreateChannelList(pins);
    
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
                    if ( propx->has_new_values(pinIndex) )  
                    {
                        xname = propx->get_name(); 
                        valueString = propx->get_any_string(pinIndex);
                        xSet.GetProperty(xname).SetValue(valueString); 

                        CXPropertyInfo* info = xSet.LookupInfo(xname);
                        if(info->sharedResource)
                            UpdateSharedResource(pinIndex, xname, valueString, info->sharedResource);
                    }
                }
            }
            //GetPropertiesForChannel(xSet, pinIndex, enumIndex);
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
void XInstrument::UpdateSharedResource(int pinIndex, const char* xname, const char* valueString, UINT sharedResource)
{
     UINT chan = 1;
     UINT mask = 0x1;
     while(sharedResource & mask)
     {
         for(int i = 0; i < m_channelCount; i++)
         { 
             if(m_slots[pinIndex] == m_slots[i] && chan == m_channels[i])
             {
                 CXPropertySet* ps = GetDiagramPropertySet(m_slots[pinIndex], m_channels[i], m_site[pinIndex]);
                 if(ps)
                 {
                     (*ps).GetProperty(xname).SetValue(valueString);
                     break;
                 }
             }
         }
         mask <<= chan++;
     }   
}
int XInstrument::IsPinIdValid ( int pinid )  // report if PinId resolves to a usable instrument
{
//    fprintf( stderr, "XInstrument IsPinIdValid(%d) called\n", pinid );
    return 1;
}

// Properties have been updated with new data, do required actions
int XInstrument::ApplyProperties(const EVD_GDTPinIdArray &pins) 
{
	//	report_changes(pins, "\nXInstrument ApplyProperties() changes\n");  

    CreateChannelList(pins);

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
            xSet.GotoEditState();
        }
    }
    return 0;
}

// method to capture the current state of the instrument
int XInstrument::GetProperties(const EVD_GDTPinIdArray &pins)  
{
    CreateChannelList(pins);

    int propertyIndex = 0, props = num_properties(); 
    int pinIndex = 0, pinmax = pins.get_num(); 
    const char *xname = NULL;
    GDT_PROPERTY_TYPE xtype = GDT_PROPERTY_TYPE_NULL; 
    EVD_GDTProperty *propx = NULL; 
    char text[128];

    for ( pinIndex = 0 ; pinIndex < m_channelCount ; pinIndex++) 
    {
        CXPropertySet* psp = GetDiagramPropertySet(m_slots[pinIndex], m_channels[pinIndex], m_site[pinIndex]);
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

 // perform requested operation
int XInstrument::DoOperation( int operationIndex, const EVD_GDTPinIdArray &pins ) 
{
//    fprintf( stderr, "XInstrument DoOperation(%d) called \n", operationIndex );
    char* data = NULL;
    int sampleCount, dataSize;

    CreateChannelList (pins);
    if (m_channelCount == 1)
    {
        CXPropertySet* psp = GetDiagramPropertySet(m_slots[0], m_channels[0], m_site[0]);
        if (psp)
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
//            int enumIndex = GetEnumerationSet (xSet, m_slots[0], m_channels[0]);
//            GetPropertiesForChannel (xSet, 0, enumIndex);
            if (dataSize)
            {
    // do something with operations data.
                /*double lastMeasure;
                lastMeasure = *((double*) data);*/
    // do something with operations data.
                delete [] data;
            }
        }
    }
    else
        fprintf( stderr, "XInstrument DoOperation pin list length must equal 1, (%d) was passed \n", m_channelCount );

    return 0;
}

