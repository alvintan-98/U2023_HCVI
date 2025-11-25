//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//

// generic cbit driver - apps

#include "UnisonDriver.h"
#include "cbit.h"
#include "cbit_int.h"
//#include "dev/UTLCbitSupport.h"

using namespace std;

static const char *CBIT_VERSION = BUILD_ID;

#define	READ_ONLY						false
#define	WRITEABLE						true
#define	NO_UNITS						NULL
#define	UTL_GDT_SYNTAX( func, pins ) 	func( pins )

namespace UTL {
  UTL_CBIT CBIT; // useless since all methods are static be still define for completeness
}
extern CBIT_DRIVER* CBITDriver;

//--------------------------------------------------------------------------------------------------------------------------
// CBIT_DRIVER Class
//--------------------------------------------------------------------------------------------------------------------------


// store a copy of property manager here
static UTL_PROPERTY_MANAGER *cbitPropertyManager;

// constructor creates single object
CBIT_DRIVER::CBIT_DRIVER()
: UTL_DRIVER( CBIT_NAME, CBIT_VERSION, UTL_DRIVER_TYPE_GENERIC_APPS ) {
}

void CBIT_DRIVER::Initialize( UTL_DRIVER_MODE driver_mode ) 
{
    // register property names
    // parameters are:    id(enum)            name          units  type(internal/external)     value type
    RegisterPropertyName( CBIT_PR_OPEN_CLOSE, "OPEN_CLOSE", "",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_BOOL_PM1D );
    RegisterPropertyName(CBIT_PR_READ_STATUS, "Read back status", "",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_BOOL_PM1D);

  // DCV Dispatcher
  RegisterPropertyName(CBIT_PR_DCV_DISPATCH, "3rd party diag dispatch for CBIT", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

    RegisterPropertyName(CBIT_PR_DEVICE_SETUP, "CBit Device Setup", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    // save the property manager for future use
    cbitPropertyManager = GetPropertyManager();
}


//--------------------------------------------------------------------------------------------------------------------------
// Create the GDT properties and a single GDT panel that will be common to all physical drivers for the CBIT instruments.
//--------------------------------------------------------------------------------------------------------------------------
int CBIT_GDT_Instrument::Initialize ()	
{
	// Create and register GDT specific properties for output status and input status.  The input status is a read-only values
    // that doesn't have a generic driver API for setting.  Therefore, as far as the GDT is concerned, it's not editable.
	RegisterProperty(CBIT_GDT_PR_OUTPUT_STATUS, new UTL_GDT_PROPERTY("GetBooleanStatus", GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Output Status"));
	RegisterProperty(CBIT_GDT_PR_INPUT_STATUS, new UTL_GDT_PROPERTY("ReadBooleanStatus", GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Input Status"));
	
	// Call the InitializeSpecific method to create any panels and enumerations.
	InitializeSpecific();
	
	return 0;
}

//--------------------------------------------------------------------------------------------------------------------------
// Create the panel that will be common to all physical drivers for the CBIT instruments.
//
// NOTE: Normally, each physical instrument would derive from CBIT_GDT_Instrument and override this method to create the
//       GDT panels specific to that physical driver.  However, that won't be done for the CBIT as the panel is common
//       to all physical drivers.
//--------------------------------------------------------------------------------------------------------------------------
void CBIT_GDT_Instrument::InitializeSpecific ()	
{
	// Register the GDT panel for all CBIT physical instruments 
	RegisterPanel( CBIT_NAME, CBIT_GDT_PANEL_MAIN, new UTL_GDT_PANEL("Main CBIT Panel", "cbit.xml", "CBIT", GetHardwareType()));
}

//--------------------------------------------------------------------------------------------------------------------------
// Pass the instrument state to the GDT properties.  The PinML that the GDT passes is created at run time out of the 
// channels it is interested in. They are typically stored in the first active site, but we do not want to impose such 
// a limitation. There is a service that can create such a PinML out of an array of tester resources. The pin and data 
// iterators used by the driver infrastructure know how to handle such PinMLs. All pin-based instrument Get APIs return 
// M1D types and the GDT property Set APIs should accept PinML and M1D types or single-site types along with a pin index 
// and a site. The latter can be used also for non-pin-based instruments. Note that such a call will be made for each 
// hardware type of the pins of interest. This is because each hardware type may imply a different set of properties to get.
// The GDT infrastructure must provide a way for this code to find out if a given property is applicable to the hardware type 
// and its XML respectively and only then the corresponding instrument APIs should be called.
//--------------------------------------------------------------------------------------------------------------------------
void CBIT_GDT_Instrument::GetProperties (const PinML& pins)
{
	// Read the output status and input status from generic driver.  True means CBIT is closed, while false means it's open.
	if (PropertyExists(CBIT_GDT_PR_OUTPUT_STATUS))
	{
		SetPropertyValueBoolM1D(CBIT_GDT_PR_OUTPUT_STATUS, pins, UTL::CBIT.GetBooleanStatus(pins));
	}

	if (PropertyExists(CBIT_GDT_PR_INPUT_STATUS))
	{
    BoolM1D status(pins.GetNumPins(), false);
    BoolM1D simValue(pins.GetNumPins(), false);
    UTL::CBIT.ReadBooleanStatus(pins, status, simValue);
    SetPropertyValueBoolM1D(CBIT_GDT_PR_INPUT_STATUS, pins, status);
	}
}

//--------------------------------------------------------------------------------------------------------------------------
// This method's purpose is to find properties which are related with the ones which are not applied yet and modify them 
// in the GDT. This method does not interact with the hardware.
// NOTE: This method is called for one channel at a time.
//--------------------------------------------------------------------------------------------------------------------------
void CBIT_GDT_Instrument::CheckProperties (const PinM& pin)
{
	// No CBIT GDT property relations required
}

//--------------------------------------------------------------------------------------------------------------------------
// This method reads the values of each GDT property (if it exists) and then writes or generates syntax for any changed
// properties if, and only if, the corresponding property in the generic CBIT driver also exists.
// NOTE: This method is called for one channel at a time and the input status is not included because it cannot be changed.
//--------------------------------------------------------------------------------------------------------------------------
void CBIT_GDT_Instrument::ApplyProperties (const PinM& pin)
{
	if (PropertyExists(CBIT_GDT_PR_OUTPUT_STATUS) && PropertyHasNewValue(CBIT_GDT_PR_OUTPUT_STATUS, pin))
	{
        PinML   pins(pin);
        BoolS   cbitStatus = GetPropertyValueBoolS(CBIT_GDT_PR_OUTPUT_STATUS, pin);
        if (cbitStatus)
        {
		    UTL_GDT_SYNTAX(CBIT.Close, pins);
        }
        else
        {
		    UTL_GDT_SYNTAX(CBIT.Open, pins);
        }
	}
}

//--------------------------------------------------------------------------------------------------------------------------
// The purpose of this method is to perform an operation on the given pins.
// It’s naturally called for one hardware type at a time since the operation buttons are only available in the diagrams 
// and those are hardware type specific.
//--------------------------------------------------------------------------------------------------------------------------
void CBIT_GDT_Instrument::DoOperation (const PinML& pins, int operation)
{
	// No CBIT GDT operations needed
}

//-----------------------------------------------------------------------------
// UTL_CBIT methods - Cbit API
//-----------------------------------------------------------------------------

void   UTL_CBIT::Open(const PinML& Pins) {
    IDRIVER_TRACE();
    UTL_TRACE << "generic cbit open " << endl;
    BoolM1D openClose(Pins.GetNumPins());
    openClose = false;
    /* FIX (physical driver to save cache) */ cbitPropertyManager->WriteProperty( CBIT_PR_OPEN_CLOSE, Pins, openClose );
}

void   UTL_CBIT::Close(const PinML& Pins) {
    IDRIVER_TRACE();
    UTL_TRACE << "generic cbit close" << endl;
    BoolM1D openClose(Pins.GetNumPins());
    openClose = true;
    /* FIX (physical driver to save cache) */ cbitPropertyManager->WriteProperty( CBIT_PR_OPEN_CLOSE, Pins, openClose );
}

/*
 * Closes the specified CBIT pins whose indices are given in the List argument 
 * and opens the rest of the specified pins.
 */
void UTL_CBIT::Set(const PinML& Pins, const UnsignedML& List) {
    IDRIVER_TRACE();
    bool error = false; // don't really need this flag now that we bailout after first error
    int numPins = Pins.GetNumPins();
    BoolM1D openClose(numPins);
    // set all pin/site values initially to false (open)
    openClose = false;
    
    // loop through the sites
    for (SiteIter site = ActiveSites.Begin() ; !site.End() ; ++site) {
        // loop through the List for each site
        UnsignedSL s = List[*site];
        for(int i = 0; i < s.GetSize(); ++i) {
            unsigned int index = s[i];
            // get the index
            if( index >= numPins ) {
                error = true;
                // the index is out of bounds
                UTL_ErrorValueList values;
                values.push_back( UTL_ErrorValueInfo("Index",  IntS(index) ));
                values.push_back( UTL_ErrorValueInfo("UnsignedML parameter offset", IntS( i ) ));
                UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, // error enum
                        "Index out of range",               // error string
                        Pins,                               // pin variable
                        *site,                              // site variable
                        values,                             // value list
                        __FILE__,                           // file name
                        __LINE__);                          // line number
                // bail out after first error
                return;
            }
            UTL_TRACE <<  "Close pin " << index << " at site " << *site << endl;
            // mark this pin location as one to close
            openClose[*site][index] = true;
        }
    }
    
    if( !error ) {
        /* FIX (physical driver to save cache) */ cbitPropertyManager->WriteProperty( CBIT_PR_OPEN_CLOSE, Pins, openClose );
    }
}

/*
 * Closes the CBIT pins of the first pin group that are included in the reference group 
 * and opens the remaining pins of the first pin group. 
 * Note that the reference group may contain pins which are not included in the first one 
 * and these pins will not be acted upon.
 */      
void UTL_CBIT::Set(const PinML& Pins, const PinML& RefPins) {
    IDRIVER_TRACE();

    // set all pin/site values initially to false (open)
    BoolM1D openClose (Pins.GetNumPins(), false);
    
    // loop through all the input pins
    int i = 0;
    for (PinMLIter iter = Pins.Begin(); !iter.End(); ++iter, ++i) 
    	if( RefPins >= *iter) // subset test
        	openClose.SetValue(i, true);
    
    cbitPropertyManager->WriteProperty( CBIT_PR_OPEN_CLOSE, Pins, openClose );
}

/*
 * Closes the specified CBIT pins for which there is a 1 in the bit mask 
 * and opens those for which the mask holds a zero. 
 * The first pin in the list corresponds to the MSB of the mask and the last pin to the LSB. 
 */
void UTL_CBIT::Set(const PinML& Pins, const UnsignedM& Mask) {
    IDRIVER_TRACE();
    UTL_TRACE << "set mask" << endl;
    
    int numPins = Pins.GetNumPins();
    int maxMaskSize = 8 * sizeof( unsigned );
    
    if(numPins >  maxMaskSize) {
        UTL_ErrorValueList values;
        values.push_back( UTL_ErrorValueInfo("Number of pins", IntS(numPins) ));
        values.push_back( UTL_ErrorValueInfo("Max mask size", IntS(maxMaskSize) ));
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, // error enum
                "Number of pins exceeds max mask",   // error string
                Pins,                               // pin variable
                NO_SITES,                           // site variable - the site is irrelevant
                values,                             // value list
                __FILE__,                           // file name
                __LINE__);                          // line number
        return;
    }
    
    BoolM1D openClose(numPins);
    // set all pin/site values initially to false (open)
    openClose = false;
    
    // loop through the sites
    for (SiteIter site = ActiveSites.Begin() ; !site.End() ; ++site) {
        for(int i=0; i < numPins; i++) {
            if( (Mask[*site] >> i ) & 1 == 1  ) {
                openClose[ *site ][ numPins - i - 1] = true;
            }
        }
    }
    
    /* FIX (physical driver to save cache) */ cbitPropertyManager->WriteProperty( CBIT_PR_OPEN_CLOSE, Pins, openClose );
}

BoolM1D UTL_CBIT::GetBooleanStatus(const PinML& Pins) {
    IDRIVER_TRACE();
    UTL_TRACE << "GetBooleanStatus()" << endl;
    BoolM1D boolStatus(Pins.GetNumPins());
    cbitPropertyManager->GetProperty( CBIT_PR_OPEN_CLOSE, Pins, boolStatus );
    return boolStatus;
}

BoolM UTL_CBIT::GetBooleanStatus(const PinM& Pin) {
    // call the PinML version and return a BoolM value
    return GetBooleanStatus( PinML(Pin) )[0];
}

UnsignedM UTL_CBIT::GetUnsignedStatus(const PinML& Pins) {
    IDRIVER_TRACE();
    UTL_TRACE << "GetUnsignedStatus()" << endl;
    int numPins = Pins.GetNumPins();
    UnsignedM mask(0);
    
    int maxMaskSize = 8 * sizeof( unsigned );
    if(numPins >  maxMaskSize) {
        UTL_ErrorValueList values;
        values.push_back( UTL_ErrorValueInfo("Number of pins", IntS(numPins) ));
        values.push_back( UTL_ErrorValueInfo("Max mask size", IntS(maxMaskSize) ));
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, // error enum
                "Number of pins exceeds max mask",   // error string
                Pins,                               // pin variable
                NO_SITES,                           // site variable - the site is irrelevant
                values,                             // value list
                __FILE__,                           // file name
                __LINE__);                          // line number
        return mask;
    }
    
    BoolM1D boolStatus(numPins);
    cbitPropertyManager->GetProperty( CBIT_PR_OPEN_CLOSE, Pins, boolStatus );
    
    // loop through the sites
    for (SiteIter site = ActiveSites.Begin() ; !site.End() ; ++site) {
        for(int i=0; i < numPins; i++) {
            if( boolStatus[ *site ][ numPins - i - 1] == true ) {
                mask[*site] |= 1 << i;
            }
        }
    }
    return mask;
}

/*
 * Read back the status of the specified CBIT pins using the sense line. 
 * The first pin in the list corresponds to the MSB of the mask and the last pin to the LSB. 
 */
void UTL_CBIT::ReadBooleanStatus(PinML const &pins, BoolM1D &status, BoolM1D simValue)
{
  IDRIVER_TRACE();

  if (!status.GetSize())
    status.Resize(pins.GetNumPins(), SV_CONTENT_LOSE);
  cbitPropertyManager->ReadProperty(CBIT_PR_READ_STATUS, pins, status, simValue);
  // No unit to set
}

void UTL_CBIT::ReadBooleanStatus(PinM const &pin, BoolM &status, BoolM simValue)
{
  // call the PinML version and return a BoolM value
  BoolM1D statusM1D(1, status);
  ReadBooleanStatus(PinML(pin), statusM1D, BoolM1D(1, simValue));
  status = statusM1D[0];
}

void UTL_CBIT::ReadUnsignedStatus(PinML const &pins, UnsignedM &status, UnsignedM simValue)
{
  IDRIVER_TRACE();

  status = 0;

  int numPins = pins.GetNumPins();
  int maxMaskSize = 8 * sizeof(unsigned);
  if (numPins >  maxMaskSize) {
    UTL_ErrorValueList values;
    values.push_back(UTL_ErrorValueInfo("Number of pins", IntS(numPins)));
    values.push_back(UTL_ErrorValueInfo("Max mask size", IntS(maxMaskSize)));
    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,    // error enum
                    "Number of pins exceeds max mask", // error string
                    pins,                              // pin variable
                    NO_SITES,                          // site variable - the site is irrelevant
                    values,                            // value list
                    __FILE__,                          // file name
                    __LINE__);                         // line number
  }

  // convert simvalue from UnsignedM to BoolM1D status
  BoolM1D simStatus(numPins);
  if (!(simValue == UTL_VOID)) { // do not use operator!= per Sean H.
    simStatus = false;
    if (!(simValue == 0))  { // do not use operator!= per Sean H.
      for (SiteIter site(ActiveSites.Begin()); !site.End(); ++site)
        for (int pinIdx(0); pinIdx < numPins; ++pinIdx) {
          if (simValue[*site] & (1 << pinIdx))
            simStatus[*site][numPins - pinIdx - 1] = true;
        }
    }
  }
  else
    simStatus = UTL_VOID;

  // delegate to BoolM1D version
  BoolM1D boolStatus(numPins);
  cbitPropertyManager->ReadProperty(CBIT_PR_READ_STATUS, pins, boolStatus, simStatus);

  // convert returned BoolM1D status to UnsignedM value
  for (SiteIter site(ActiveSites.Begin()); !site.End(); ++site)
    for (int pinIdx(0); pinIdx < numPins; ++pinIdx)
      if (boolStatus[*site][numPins - pinIdx - 1])
	status[*site] |= 1 << pinIdx;
}
