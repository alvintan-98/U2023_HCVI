// 
////////////////////////////////////////////////////////////////////////////////
//
//  UTL_GDT_Instrument.cpp
//
//  Created by William Fritzsche, June 2, 2009
//
//  Concept reference:: http://pdeng.ltx.com/projects/UTL/Worksheets/UTLGDTConcept.pdf
//
////////////////////////////////////////////////////////////////////////////////

#include "dev/UTLPropertyManager.h"

#include "utl_PinML.h"
#include <pthread.h>

using namespace UTL;
int UTL_GDT_INSTRUMENT::SaveOperationPin::_operationPinIdx = -1;
//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
UTL_GDT_INSTRUMENT::UTL_GDT_INSTRUMENT(const std::string &name, int hw_type ) :
_myInstrumentName(name), _hw_type( hw_type ),  _threadId( pthread_self()), _physicalHwType(-1),
    _site(NO_SITES), _physicalHwAttr (), idriver(NULL)
{
    //std::cout << "UTL_GDT_Instrument::"<<name<<" constructed with updated GDT"<<std::endl;
}

UTL_GDT_INSTRUMENT::~UTL_GDT_INSTRUMENT()
{
    //std::cout << "UTL_GDT_Instrument::"<<_myInstrumentName<<" destructed"<<std::endl;
}

void UTL_GDT_INSTRUMENT::ReportError (const char *function, EVD_GDTProperty *myProp)
{
    std::ostringstream failMsg;
    failMsg << "UTL_GDT_INSTRUMENT::" << function << " failed for property: " << ((myProp) ? myProp->get_name() : "unknown");
    UTL_ReportError (UTL_ERR_GENERIC_YES_NO_DIALOG, failMsg.str().c_str());
}

//--------------------------------------------
bool UTL_GDT_INSTRUMENT::PropertyExists(int propId) const
{
    UTL_GDT_INSTRUMENT *non_const_this = (UTL_GDT_INSTRUMENT *) this;
    EVD_GDTProperty *propx = non_const_this->get_property(propId);

    bool exists = false;
    if ( propx != NULL && _physicalHwType != -1 )
        exists = propx->get_property_exists (_physicalHwType);
    //std::cout << "UTL_GDT_Instrument::"<<_myInstrumentName<<" propertyExists("
    //<<propId<<") == "<<(exists?"True":"False")<<std::endl;
    return exists;
}


bool UTL_GDT_INSTRUMENT::PropertyHasNewValue (int propId, const PinM& pin)
{
    int pinIdx = GetPinIndex(pin);
    EVD_GDTProperty *myProp(stack_chkProp(propId, pinIdx, "PropertyHasNewValue()"));

    bool hasNew = false;
    if ( myProp )
        hasNew = myProp->has_new_values (pinIdx);

    //std::cout << "UTL_GDT_Instrument::"<<_myInstrumentName<<" propertyHasNewValue("
    //<<propId<<") == "<<(hasNew?"True":"False")<<std::endl;
    return hasNew;
}

//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
// Set interfaces which are used by the sub-classing instrument drivers to
//  set values in the GDT_Core data structure values / sites / pins specified.

//--------------------
// Set by PinList reference for the associated pin/site value type.
void UTL_GDT_INSTRUMENT::SetPropertyValueIntM(int propId, const PinML &pins, const IntM &val)
{
    int fail = 0;
	utl_IPinML ipins(UTL_GetInternalPinML(pins));
	ipins.SetFilter(_physicalHwAttr);
    utl_IPinMLIter pItr(ipins.Begin(_site));
    utl_IRIntMIter vItr(val, pItr);
    for ( ; !pItr.End(); ++pItr ) {
        PinM pin(utl_PinMCast((*pItr).GetPgid()));
        int pinIdx = GetPinIndex(pin);
        SetPropertyValueIntS(propId, pinIdx, 0, *vItr);
    }
}



void UTL_GDT_INSTRUMENT::SetPropertyValueUnsignedM(int propId, const PinML &pins, const UnsignedM &val)
{
    int fail = 0;
    EVD_GDTProperty *myProp(stack_chkProp(propId, pins, val, "SetPropertyValue(UnsignedM)"));

	utl_IPinML ipins(UTL_GetInternalPinML(pins));
	ipins.SetFilter(_physicalHwAttr);
    utl_IPinMLIter pItr(ipins.Begin(_site));
    utl_IRUnsignedMIter vItr(val, pItr);
    for ( ; !pItr.End(); ++pItr ) {
        PinM pin(utl_PinMCast((*pItr).GetPgid()));
        int pinIdx = GetPinIndex(pin);
        if ( myProp )
            fail |= myProp->change_property_uint(pinIdx, *vItr);
    }
    if (fail)
        ReportError ("SetPropertyValueUnsignedM", myProp);
}

void UTL_GDT_INSTRUMENT::SetPropertyValueFloatM(int propId, const PinML &pins, const FloatM &val)
{
    int fail = 0;
    EVD_GDTProperty *myProp(stack_chkProp(propId, pins, val, "SetPropertyValue(FloatM)"));

	utl_IPinML ipins(UTL_GetInternalPinML(pins));
	ipins.SetFilter(_physicalHwAttr);
    utl_IPinMLIter pItr(ipins.Begin(_site));
    utl_IRFloatMIter vItr(val, pItr);
    for ( ; !pItr.End(); ++pItr ) {
        PinM pin(utl_PinMCast((*pItr).GetPgid()));
        int pinIdx = GetPinIndex(pin);
        if ( myProp )
            fail |= myProp->change_property_float(pinIdx, *vItr);
    }
    if (fail)
        ReportError ("SetPropertyValueFloatM", myProp);
}

void UTL_GDT_INSTRUMENT::SetPropertyValueStringM(int propId, const PinML &pins, const StringM &val)
{
    EVD_GDTProperty *myProp(stack_chkProp(propId, pins, val, "SetPropertyValue(StringM)"));

	utl_IPinML ipins(UTL_GetInternalPinML(pins));
	ipins.SetFilter(_physicalHwAttr);
    utl_IPinMLIter pItr(ipins.Begin(_site));
    for ( ; !pItr.End(); ++pItr ) {
        const PinM pin(utl_PinMCast((*pItr).GetPgid()));
        int pinIdx = GetPinIndex(pin);
        SITE site = (*pItr).GetSite();
        SetPropertyValueStringS (propId, pinIdx, site, val[site]);
    }
}

void UTL_GDT_INSTRUMENT::SetPropertyValueBoolM(int propId, const PinML &pins, const BoolM &val)
{
    int fail = 0;
    EVD_GDTProperty *myProp(stack_chkProp(propId, pins, val, "SetPropertyValue(BoolM)"));

	utl_IPinML ipins(UTL_GetInternalPinML(pins));
	ipins.SetFilter(_physicalHwAttr);
    utl_IPinMLIter pItr(ipins.Begin(_site));
    utl_IRBoolMIter vItr(val, pItr);
    for ( ; !pItr.End(); ++pItr ) {
        PinM pin(utl_PinMCast((*pItr).GetPgid()));
        int pinIdx = GetPinIndex(pin);
        if ( myProp )
            fail |= myProp->change_property_boolean(pinIdx, *vItr);
    }
    if (fail)
         ReportError ("SetPropertyValueBoolM", myProp);
}

void UTL_GDT_INSTRUMENT::SetPropertyValueIntM1D(int propId, const PinML &pins, const IntM1D &val)
{
	utl_IPinML ipins(UTL_GetInternalPinML(pins));
	ipins.SetFilter(_physicalHwAttr);
    utl_IPinMLIter pItr(ipins.Begin(_site));
    utl_IRIntM1DIter vItr(val, pItr);
    for ( ; !pItr.End(); ++pItr )
    {
        PinM pin(utl_PinMCast((*pItr).GetPgid()));
        int pinIdx = GetPinIndex(pin);
        SetPropertyValueIntS(propId, pinIdx, (*pItr).GetSite(), *vItr);
    }
}



void UTL_GDT_INSTRUMENT::SetPropertyValueUnsignedM1D(int propId, const PinML &pins, const UnsignedM1D &val)
{
    int fail = 0;
    EVD_GDTProperty *myProp(stack_chkProp(propId, pins, val, "SetPropertyValue(UnsignedM1D)"));

	utl_IPinML ipins(UTL_GetInternalPinML(pins));
	ipins.SetFilter(_physicalHwAttr);
    utl_IPinMLIter pItr(ipins.Begin(_site));
    utl_IRUnsignedM1DIter vItr(val, pItr);
    for ( ; !pItr.End(); ++pItr )
    {
        PinM pin(utl_PinMCast((*pItr).GetPgid()));
        int pinIdx = GetPinIndex(pin);
        if ( myProp )
            fail |= myProp->change_property_uint(pinIdx, *vItr);
    }
    if (fail)
         ReportError ("SetPropertyValueUnsignedM1D", myProp);
}

void UTL_GDT_INSTRUMENT::SetPropertyValueFloatM1D(int propId, const PinML &pins, const FloatM1D &val)
{
	int fail = 0;
    EVD_GDTProperty *myProp(stack_chkProp(propId, pins, val, "SetPropertyValue(FloatM1D)"));

	utl_IPinML ipins(UTL_GetInternalPinML(pins));
	ipins.SetFilter(_physicalHwAttr);
    utl_IPinMLIter pItr(ipins.Begin(_site));
    utl_IRFloatM1DIter vItr (val, pItr);
    for ( ; !pItr.End(); ++pItr ) {
        PinM pin(utl_PinMCast((*pItr).GetPgid()));
        int pinIdx = GetPinIndex(pin);
        if ( myProp )
		{
	        if (myProp->get_type() == GDT_PROPERTY_TYPE_FLOAT) {
    	        fail |= myProp->change_property_float(pinIdx, *vItr);
			} else if(myProp->get_type() == GDT_PROPERTY_TYPE_DOUBLE) {
	            fail |= myProp->change_property_double(pinIdx, *vItr);
			}

		}

    }
    if (fail)
         ReportError ("SetPropertyValueFloatM1D", myProp);
}

void UTL_GDT_INSTRUMENT::SetPropertyValueStringM1D(int propId, const PinML &pins, const StringM1D &val)
{
	utl_IPinML ipins(UTL_GetInternalPinML(pins));
	ipins.SetFilter(_physicalHwAttr);
    utl_IPinMLIter pItr(ipins.Begin(_site));
    for ( ; !pItr.End(); ++pItr ) {
        int index = (*pItr).GetPinIndex();
        PinM pin(utl_PinMCast((*pItr).GetPgid()));
        int pinIdx = GetPinIndex(pin);
        SITE site = (*pItr).GetSite();
        SetPropertyValueStringS (propId, pinIdx, site, val[site][index]);
    }
}

void UTL_GDT_INSTRUMENT::SetPropertyValueBoolM1D(int propId, const PinML &pins, const BoolM1D &val)
{
    int fail = 0;
    EVD_GDTProperty *myProp(stack_chkProp(propId, pins, val, "SetPropertyValue(BoolM1D)"));

	utl_IPinML ipins(UTL_GetInternalPinML(pins));
	ipins.SetFilter(_physicalHwAttr);
    utl_IPinMLIter pItr(ipins.Begin(_site));
    utl_IRBoolM1DIter vItr (val, pItr);
    for ( ; !pItr.End(); ++pItr ) {
        PinM pin(utl_PinMCast((*pItr).GetPgid()));
        int pinIdx = GetPinIndex(pin);

        if ( myProp )
            fail |= myProp->change_property_boolean(pinIdx, *vItr);
    }
    if (fail)
         ReportError ("SetPropertyValueBoolM1D", myProp);
}

//--------------------
//--------------------
// Set by the direct pin / site index for the given hard-value.
void UTL_GDT_INSTRUMENT::SetPropertyValueIntS(int propId, int pinIdx, int siteNum, int val)
{
    int fail = 0;
    EVD_GDTProperty *myProp(stack_chkProp(propId, pinIdx, "SetPropertyValue(int)", siteNum));

    if ( myProp )
    {
        if ( myProp->get_type() == GDT_PROPERTY_TYPE_ENUM && myProp->get_enum_type() == GDT_PROPERTY_TYPE_INT )
        {
            bool found = false;
            for ( int ii = 0; ii < myProp->get_enum_num(); ii++ ) {
                if ( val == myProp->get_enum_int(ii) ) {
                    const char *name = myProp->get_enum_name(ii);
                    if ( name ) {
                        fail |= myProp->change_property_enum(pinIdx, name);
                        found = true;
                        break;
                    }
                }
            }
            if (!found)
            fail |= myProp->change_property_enum(pinIdx, "Unknown"); // didn't find value, clear the enum
        }
        else
            fail |= myProp->change_property_int(pinIdx, val);
    }
    if (fail)
         ReportError ("SetPropertyValueIntS", myProp);
}

void UTL_GDT_INSTRUMENT::SetPropertyValueIndexS(int propId, int pinIdx, int siteNum, int val)
{
    int fail = 0;
    EVD_GDTProperty *myProp(stack_chkProp(propId, pinIdx, "SetPropertyValue(int)", siteNum));

    if ( myProp->get_type() == GDT_PROPERTY_TYPE_ENUM )
    {
        const char *name = myProp->get_enum_name(val);
        if ( name ) {
            if ( myProp )
            {
                fail |= myProp->change_property_enum(pinIdx, name);
            }
        }
    }
    if (fail)
         ReportError ("SetPropertyValueIndexS", myProp);
}

void UTL_GDT_INSTRUMENT::SetPropertyValueUnsignedS(int propId, int pinIdx, int siteNum, unsigned val)
{
    int fail = 0;
    EVD_GDTProperty *myProp(stack_chkProp(propId, pinIdx, "SetPropertyValue(unsigned)", siteNum));
    if ( myProp )
    {
        fail |= myProp->change_property_uint(pinIdx, val);
    }
    if (fail)
         ReportError ("SetPropertyValueUnsignedS", myProp);
}

void UTL_GDT_INSTRUMENT::SetPropertyValueFloatS(int propId, int pinIdx, int siteNum, double val)
{
  int fail = 0;
    EVD_GDTProperty *myProp(stack_chkProp(propId, pinIdx, "SetPropertyValue(double)", siteNum));
    if ( myProp )
    {
		 if (myProp->get_type() == GDT_PROPERTY_TYPE_FLOAT) {
            fail |= myProp->change_property_float(pinIdx, val);
		} else if(myProp->get_type() == GDT_PROPERTY_TYPE_DOUBLE) {
            fail |= myProp->change_property_double(pinIdx, val);
		}
	}
    if (fail)
         ReportError ("SetPropertyValueFloatS", myProp);
}

void UTL_GDT_INSTRUMENT::SetPropertyValueStringS(int propId, int pinIdx, int siteNum, const StringS &val)
{
    int fail = 0;
    EVD_GDTProperty *myProp(stack_chkProp(propId, pinIdx, "SetPropertyValue(StringS)", siteNum));
    if ( myProp )
    {
        if ( myProp->get_type() == GDT_PROPERTY_TYPE_ENUM )
            fail |= myProp->change_property_enum(pinIdx, val);
        else
            fail |= myProp->change_property_string(pinIdx, val);
    }
    if (fail)
         ReportError ("SetPropertyValueStringS", myProp);
}

void UTL_GDT_INSTRUMENT::SetPropertyValueBoolS(int propId, int pinIdx, int siteNum, bool val)
{
    int fail = 0;
    EVD_GDTProperty *myProp(stack_chkProp(propId, pinIdx, "SetPropertyValue(bool)", siteNum));
    if ( myProp )
    {
        fail |= myProp->change_property_boolean(pinIdx, val);
    }
    if (fail)
         ReportError ("SetPropertyValueBoolS", myProp);
}

//--------------------
//--------------------
// load up the enum values
//
void UTL_GDT_INSTRUMENT::LoadEnum( int prop_id, int enum_value, const char *enum_text, int enum_code )
{
    EVD_GDTProperty *myProp( stack_chkProp( prop_id, "LoadEnum" ) );
    if ( myProp && (myProp->get_type() == GDT_PROPERTY_TYPE_ENUM) )
    {
        myProp->change_enum_int( enum_value, enum_text, enum_code );
    }
}


void UTL_GDT_INSTRUMENT::LoadEnums( int prop_id, const StringS1D  &enum_text )
{
    EVD_GDTProperty *myProp( stack_chkProp( prop_id, "LoadEnums" ) );
    if ( myProp && (myProp->get_type() == GDT_PROPERTY_TYPE_ENUM) )
    {
        myProp->enum_zap(); 
        if ( enum_text.GetSize() == 0 )  //	clear out old contents
        {
            myProp->change_enum_int( 0, "  ", 0 );
        }
        else
        {
            for ( int idx = 0; idx < enum_text.GetSize(); idx++ )
            {
                myProp->change_enum_int( idx, enum_text[ idx ], idx );
            }
        }
    }
}



void UTL_GDT_INSTRUMENT::SetPropertyEditable (int propId, bool val)
{
    EVD_GDTProperty *myProp(stack_chkProp(propId, "SetPropertyEditable(bool)"));
    if ( myProp )
        myProp->set_editable(val);
}

//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
// Get interfaces which are used by the sub-classing instrument drivers to
//  get values from the GDT_Core data structure for the pin specified.

int UTL_GDT_INSTRUMENT::GetPropertyValueIntS(int propId, const PinM &pin)
{
    int rval = -1;
    int pinIdx = GetPinIndex(pin);
    EVD_GDTProperty *myProp(stack_chkProp(propId, pinIdx, "GetPropertyIntS()"));

    if ( myProp )
    {
        if ( myProp->get_type() == GDT_PROPERTY_TYPE_ENUM && myProp->get_enum_type() == GDT_PROPERTY_TYPE_INT )
        {
            const char *enum_value = myProp->get_property_enum (pinIdx);
            const EVD_GDTEnumeration* enumeration = myProp->read_enumeration();
            if ( enumeration ) {
                int index = enumeration->element_to_index(enum_value);
                if ( index >= 0 ) {
                    rval = enumeration->get_element_int(index);
                }
            }
        }
        else
            rval = myProp->get_property_int(pinIdx);
    }
    return rval;
}

int UTL_GDT_INSTRUMENT::GetPropertyValueIndexS(int propId, const PinM &pin)
{
    int rval = -1;
    int pinIdx = GetPinIndex(pin);
    EVD_GDTProperty *myProp(stack_chkProp(propId, pinIdx, "GetPropertyIntS()"));

    if ( myProp )
    {
        if ( myProp->get_type() == GDT_PROPERTY_TYPE_ENUM && myProp->get_enum_type() == GDT_PROPERTY_TYPE_INT )
        {
            const char *enum_value = myProp->get_property_enum (pinIdx);
            const EVD_GDTEnumeration* enumeration = myProp->read_enumeration();
            if ( enumeration ) {
                rval = enumeration->element_to_index(enum_value);
            }
        }
    }
    return rval;
}

unsigned UTL_GDT_INSTRUMENT::GetPropertyValueUnsignedS(int propId, const PinM &pin)
{
    unsigned rval = 0xffffffff;
    int pinIdx = GetPinIndex(pin);
    EVD_GDTProperty *myProp(stack_chkProp(propId, pinIdx, "GetPropertyUnsignedS()"));
    if ( myProp )
        rval = myProp->get_property_uint(pinIdx);
    return rval;
}

double UTL_GDT_INSTRUMENT::GetPropertyValueFloatS(int propId, const PinM &pin)
{
	double rval = -1;
    int pinIdx = GetPinIndex(pin);
    EVD_GDTProperty *myProp(stack_chkProp(propId, pinIdx, "GetPropertyFloatS()"));
    if ( myProp )
	{
		if (myProp->get_type() == GDT_PROPERTY_TYPE_FLOAT) {
	        rval =  myProp->get_property_float(pinIdx);
		} else if(myProp->get_type() == GDT_PROPERTY_TYPE_DOUBLE) {
			rval =  myProp->get_property_double(pinIdx);
		}
	}
    return rval;

}

StringS UTL_GDT_INSTRUMENT::GetPropertyValueStringS(int propId, const PinM &pin)
{
    StringS rval = "";
    int pinIdx = GetPinIndex(pin);
    EVD_GDTProperty *myProp(stack_chkProp(propId, pinIdx, "GetPropertyStringS()"));
    if ( myProp )
    {
        if ( myProp->get_type() == GDT_PROPERTY_TYPE_ENUM )
        {
            const char *enum_value = myProp->get_property_enum (pinIdx);
            rval = StringS(enum_value);
        }
        else
            rval =  StringS(myProp->get_property_string(pinIdx));
    }
    return rval;
}

bool UTL_GDT_INSTRUMENT::GetPropertyValueBoolS(int propId, const PinM &pin)
{
    bool rval = false;
    int pinIdx = GetPinIndex(pin);
    EVD_GDTProperty *myProp(stack_chkProp(propId, pinIdx, "GetPropertyBoolS()"));
    if ( myProp )
        rval = myProp->get_property_boolean(pinIdx);
    return rval;
}

//----------------
// Get the resultant dimensional values.

IntM1D UTL_GDT_INSTRUMENT::GetPropertyValueIntM1D(int propId, const PinML &pins)
{
    IntM1D val (pins.GetNumPins());

	utl_IPinML ipins(UTL_GetInternalPinML(pins));
	ipins.SetFilter(_physicalHwAttr);
    utl_IPinMLIter pItr(ipins.Begin(_site));
    utl_IRWIntM1DIter vItr(val, pItr);
    for ( ; !pItr.End(); ++pItr )
        (*vItr) = GetPropertyValueIntS(propId, utl_PinMCast((*pItr).GetPgid()));

    return val;
}

IntM1D UTL_GDT_INSTRUMENT::GetPropertyValueIndexM1D(int propId, const PinML &pins)
{
    IntM1D val (pins.GetNumPins());

	utl_IPinML ipins(UTL_GetInternalPinML(pins));
	ipins.SetFilter(_physicalHwAttr);
    utl_IPinMLIter pItr(ipins.Begin(_site));
    utl_IRWIntM1DIter vItr(val, pItr);
    for ( ; !pItr.End(); ++pItr )
        (*vItr) = GetPropertyValueIndexS(propId, utl_PinMCast((*pItr).GetPgid()));

    return val;
}

UnsignedM1D UTL_GDT_INSTRUMENT::GetPropertyValueUnsignedM1D(int propId, const PinML &pins)
{
    UnsignedM1D val (pins.GetNumPins());

	utl_IPinML ipins(UTL_GetInternalPinML(pins));
	ipins.SetFilter(_physicalHwAttr);
    utl_IPinMLIter pItr(ipins.Begin(_site));
    utl_IRWUnsignedM1DIter vItr(val, pItr);
    for ( ; !pItr.End(); ++pItr )
        (*vItr) = GetPropertyValueUnsignedS(propId, utl_PinMCast((*pItr).GetPgid()));

    return val;
}

FloatM1D UTL_GDT_INSTRUMENT::GetPropertyValueFloatM1D(int propId, const PinML &pins)
{
    FloatM1D val (pins.GetNumPins());

	utl_IPinML ipins(UTL_GetInternalPinML(pins));
	ipins.SetFilter(_physicalHwAttr);
    utl_IPinMLIter pItr(ipins.Begin(_site));
    utl_IRWFloatM1DIter vItr(val, pItr);
    for ( ; !pItr.End(); ++pItr )
        (*vItr) = GetPropertyValueFloatS(propId, utl_PinMCast((*pItr).GetPgid()));

    return val;
}


StringM1D UTL_GDT_INSTRUMENT::GetPropertyValueStringM1D(int propId, const PinML &pins)
{
    StringM1D val (pins.GetNumPins());

	utl_IPinML ipins(UTL_GetInternalPinML(pins));
	ipins.SetFilter(_physicalHwAttr);
    utl_IPinMLIter pItr(ipins.Begin(_site));
    for ( ; !pItr.End(); ++pItr ) {
        int index = (*pItr).GetPinIndex();
        PinM pin(utl_PinMCast((*pItr).GetPgid()));
        SITE site = (*pItr).GetSite();
        val[site][index] = GetPropertyValueStringS(propId, pin);
    }

    return val;
}

BoolM1D UTL_GDT_INSTRUMENT::GetPropertyValueBoolM1D(int propId, const PinML &pins)
{
    BoolM1D val (pins.GetNumPins());

	utl_IPinML ipins(UTL_GetInternalPinML(pins));
	ipins.SetFilter(_physicalHwAttr);
    utl_IPinMLIter pItr(ipins.Begin(_site));
    utl_IRWBoolM1DIter vItr(val, pItr);
    for ( ; !pItr.End(); ++pItr )
        (*vItr) = GetPropertyValueBoolS(propId, utl_PinMCast((*pItr).GetPgid()));

    return val;
}

//------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------
// GDT Management interfaces
void UTL_GDT_INSTRUMENT::RegisterProperty(int propId, UTL_GDT_PROPERTY *prop)
{
    //std::cout << "UTL_GDT_Instrument::"<<_myInstrumentName<<" property #"<<propId<<" registered"<<std::endl;
    insert_property(propId, prop);
}

void UTL_GDT_INSTRUMENT::RegisterOperation(int operId, UTL_GDT_OPERATION *oper)
{
    //std::cout << "UTL_GDT_Instrument::"<<_myInstrumentName<<" operation #"<<operId<<" registered"<<std::endl;
    insert_operation(operId, oper);
}

void UTL_GDT_INSTRUMENT::RegisterPanel( const char *driverName, int panelId, UTL_GDT_PANEL *panel )
{
	char	xmlFilePath[ 1024 ];

    idriver = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver (driverName);
	if ( idriver == NULL )
	{
		char	msgBuff[ 256 ];
		snprintf( msgBuff, sizeof(msgBuff), "Unable to register GDT XML panel : driver %s not found\n", driverName );
		UTL_ReportError( UTL_ERR_GENERIC_WARNING, msgBuff );
	}

	strcpy( xmlFilePath, UTL_DRIVER_MANAGER::GetDriverManager()->GetDriverDirectoryPath( driverName ) );
	strcat( xmlFilePath, "/" );
	strcat( xmlFilePath, panel->get_link() );

	if ( access( xmlFilePath, F_OK ) != 0 )
	{
		char	msgBuff[ 256 ];
		snprintf( msgBuff, sizeof(msgBuff), "Unable to register GDT XML panel : XML file %s not found in directory %s\n", panel->get_link(), xmlFilePath ); 
		UTL_ReportError( UTL_ERR_GENERIC_WARNING, msgBuff );
	}

	//	replace the file name only with the full path name in the link
	//
	panel->set_link( xmlFilePath );

    //std::cout << "UTL_GDT_Instrument::"<<_myInstrumentName<<" panel #"<<panelId<<" registered"<<std::endl;
    insert_link(panelId, panel);
    read_link_data (panelId); // parse XML file to read PropertyExists data
}

//------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------
//** Key translation to const PinML interface routines.
int UTL_GDT_INSTRUMENT::GetProperties(const EVD_GDTPinIdArray &oldIds)
{
    ActiveHelper pushit(this, oldIds); // sets _currentPins and _physicalHwType	
    UTL_PROPERTY_MANAGER *propMan = (idriver) ? idriver->GetPropertyManager() : NULL;
	UTL_PROPERTY_MANAGER::FORCE_HWTYPE_SCOPE hwScope(propMan, _physicalHwType); // scope driver for this hwtype only
    GetProperties(_currentPins);
    return 0;
}

// This fulfills the pure virtual requirement of the base class, it never actually gets called
int UTL_GDT_INSTRUMENT::DoOperation(int opId, const EVD_GDTPinIdArray &oldIds)
{
    UTL_ReportError (UTL_ERR_INTERNAL, "UTL_GDT_INSTRUMENT::DoOperation should not be being called");
    return 0;
}

int UTL_GDT_INSTRUMENT::DoOperation(int opId, const EVD_GDTPinIdArray &oldIds, int pinIdx)
{
    ActiveHelper pushit(this, oldIds); // sets _currentPins and _physicalHwType
    SaveOperationPin sop(pinIdx);

    UTL_PROPERTY_MANAGER *propMan = (idriver) ? idriver->GetPropertyManager() : NULL;
    UTL_PROPERTY_MANAGER::FORCE_HWTYPE_SCOPE hwScope(propMan, _physicalHwType); // scope driver for this hwtype only
    if (_currentPins.GetNumPins() == 0) // pinless type
	{
        DoOperation(PinM(), opId);
	}
	else
	{
    PinML operationPin = _currentPins[pinIdx];
    DoOperation(operationPin, opId);
	}
    return 0;
}

int UTL_GDT_INSTRUMENT::ApplyProperties(const EVD_GDTPinIdArray &oldIds)
{
    ActiveHelper pushit(this, oldIds); // sets _currentPins and _physicalHwType
    UTL_PROPERTY_MANAGER *propMan = (idriver) ? idriver->GetPropertyManager() : NULL;
    UTL_PROPERTY_MANAGER::FORCE_HWTYPE_SCOPE hwScope(propMan, _physicalHwType); // scope driver for this hwtype only
    if (_currentPins.GetNumPins() == 0) // pinless type
        ApplyProperties(PinM());
    else for ( PinMLIter pItr(_currentPins.Begin()); !pItr.End(); ++pItr )
        ApplyProperties(*pItr);

    return 0;
}

int UTL_GDT_INSTRUMENT::PropertyCheck(const EVD_GDTPinIdArray &oldIds) 
{
    ActiveHelper pushit(this, oldIds); // sets _currentPins and _physicalHwType
    UTL_PROPERTY_MANAGER *propMan = (idriver) ? idriver->GetPropertyManager() : NULL;
    UTL_PROPERTY_MANAGER::FORCE_HWTYPE_SCOPE hwScope(propMan, _physicalHwType); // scope driver for this hwtype only
    if (_currentPins.GetNumPins() == 0) // pinless type
        CheckProperties(PinM());
    else for ( PinMLIter pItr(_currentPins.Begin()); !pItr.End(); ++pItr )
        CheckProperties(*pItr);

    return 0;
}

int UTL_GDT_INSTRUMENT::IsPinIdValid(int resource)
{
    // **** Exception depriciated unison method.
//    std::cout << "UTL_GDT_Instrument::IsPinIdValid: Depricated methhod not to be used in UNISON" << std::endl;
    return 1; // return everything as valid
}

//------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------
EVD_GDTProperty *UTL_GDT_INSTRUMENT::stack_chkProp(int propId, const std::string &sName)
{
    if ( _threadId != pthread_self() )
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "Illegal context, mismatch in threadId", UTL_VOID, NO_SITES, 
                        "currThread", IntS(pthread_self()), "contextThread", IntS(_threadId), __FILE__, __LINE__);

    EVD_GDTProperty *theProp(get_property(propId));
    if ( !theProp )
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unknown propId", UTL_VOID, NO_SITES, "Id", IntS(propId), __FILE__, __LINE__);
    return theProp;
}

EVD_GDTProperty *UTL_GDT_INSTRUMENT::stack_chkProp(int propId, int pinIdx, const std::string &sName, int siteNum)
{
    EVD_GDTProperty *theProp(stack_chkProp(propId, sName));
    if ( ((pinIdx < 0) || (pinIdx >= _currentPins.GetNumPins())) && !IsPinlessType())
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "PinIdx out-of-range", UTL_VOID, NO_SITES, 
                        "Index", IntS(pinIdx), "Max", IntS(_currentPins.GetNumPins()), __FILE__, __LINE__);

    if (siteNum == _site || siteNum == -1)
         return theProp;
     else
         return NULL;
}

EVD_GDTProperty *UTL_GDT_INSTRUMENT::stack_chkProp(int propId, const PinML &pins, const std::string &sName)
{
    EVD_GDTProperty *theProp(stack_chkProp(propId, sName));
    if ( pins > _currentPins )
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Mismatch in pins", UTL_VOID, NO_SITES, 
                        "Pins", pins, "ContextPins", _currentPins, __FILE__, __LINE__);
    return theProp;
}

EVD_GDTProperty *UTL_GDT_INSTRUMENT::stack_chkProp(int propId, const PinML &pins, const BasicVar &var, const std::string &sName)
{
    EVD_GDTProperty *theProp(stack_chkProp(propId, pins, sName));
    if ( !var.Valid() )
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter", UTL_VOID, NO_SITES, "value", var, __FILE__, __LINE__);
    return theProp;
}

//------------------------------------------------------------------------------------



//------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------
void UTL_GDT_INSTRUMENT::ActiveHelper::updatePinML(const EVD_GDTPinIdArray &oldIds)
{
    // Get the hardware type, all pins should be of the same hardware type
    const EVD_GDTPinId *firstPin = oldIds.get_pin(0);

    _par._physicalHwAttr = (firstPin) ? firstPin->get_hwtype() : -1;
    _par._site = (SITE)((firstPin) ? firstPin->get_site() : -1);
    _par._physicalHwType = (firstPin) ? firstPin->get_hwtype() : -1;
    _par._currentPins.Erase();

    int numIds(oldIds.get_num());
    for ( int i(0); i < numIds; ++i )
    {
        const EVD_GDTPinId *pId(oldIds.get_pin(i));
        if (pId)
        {
        PinM pin(utl_PinMCast((*pId).get_pgid()));
        if (pin.ValidPin())
            _par._currentPins += pin;
        }
    }
}

pthread_t UTL_GDT_INSTRUMENT::ActiveHelper::captureThreadId() 
{
    return pthread_self();
}

//------------------------------------------------------------------------------------
