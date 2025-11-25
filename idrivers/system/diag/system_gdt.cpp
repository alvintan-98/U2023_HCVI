//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// system_gdt.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include "UnisonDriver.h"


///////////////////////////////////////////////////////
//
//      SYS APPS DRIVER
//
///////////////////////////////////////////////////////
/*
#include <RunTimeData.hxx>
#include <EVO_SyncReference.hxx>
#include <Unison.h>		// global definitions 
#include "include/ltx_std.h"
#include "invfct.h"
#include "inv_bif_funct.h"
#include "include/strlib_subs.h"
#include "Gpib/Gpib.h"
#include "Gpib/GpibIDriver.h"
#include "dev/UTLSystem.h"
#include "dev/UTLProperty.h"
#include "include/build_version.h"
#include <dev/PinSupport.h>
*/
#include "dev/UTLConnectionManager.h"
#include <TestProg.hxx> // for EV_CURTP

using namespace std;

//#define TRACE_SYSGDT
//#define TRACE_SYSDMMGDT
//#define TRACE_SYSXIOGDT


// for readability sake
#define WRITEABLE           (true)
#define READ_ONLY           (false)
#define NO_UNIT             (NULL)
#define SYS_CONNECTION_COLUMN  (7)

namespace {

    class SitePusher
    {
    public:
        SitePusher()
        {
            savedSites = ActiveSites;
            RunTime.SetActiveSites(LoadedSites);
        }

        ~SitePusher()
        {
            RunTime.SetActiveSites(savedSites);
        }

    private:
        Sites savedSites;
    };

};

//-------------------------------------------------------------------------------------------------
// SYSTEM_GDT_Instrument
//-------------------------------------------------------------------------------------------------

// Create the GDT properties.
// The enumerated lists are supposed to be loaded by the GDT infrastructure from the XML files when such a file is selected.
//
int SYSTEM_GDT_Instrument::Initialize ()	
{
    // Create and register properties by specifying an ID, name, type, 
    // units, editable flag and optional tool tip and property check flags.
    //
    //	printf( "\nSYSTEM_GDT_Instrument::Initialize ()\n" );

    //RegisterProperty(SYS_GDT_PR_ADAPTERBOARD, new UTL_GDT_PROPERTY("Adapter Board", GDT_PROPERTY_TYPE_BOOLEAN, NULL, false));
    RegisterProperty(SYS_GDT_PR_POWER,               new UTL_GDT_PROPERTY("DUT PowerStatus",   GDT_PROPERTY_TYPE_BOOLEAN, NO_UNIT, READ_ONLY));

    // DUT Power operations
    RegisterOperation(SYS_GDT_OP_POWER_ENABLE,  new UTL_GDT_OPERATION("Power On"));
    RegisterOperation(SYS_GDT_OP_POWER_DISABLE, new UTL_GDT_OPERATION("Power Off"));


    // defined by each physical driver GDT instrument
    InitializeSpecific();		

    return 0;
}

void SYSTEM_GDT_Instrument::InitializeSpecific(void)
{

}

// Pass the instrument state to the GDT properties.  The PinML that the GDT passes is created at run time out of the 
// channels it is interested in. They are typically stored in the first active site, but we do not want to impose such 
// a limitation. There is a service that can create such a PinML out of an array of tester resources. The pin and data 
// iterators used by the driver infrastructure know how to handle such PinMLs. All pin-based instrument Get APIs return 
// M1D types and the GDT property Set APIs should accept PinML and M1D types or single-site types along with a pin index 
// and a site. The latter can be used also for non-pin-based instruments. Note that such a call will be made for each 
// hardware type of the pins of interest. This is because each hardware type may imply a different set of properties to get.
// The GDT infrastructure must provide a way for this code to find out if a given property is applicable to the hardware type 
// and its XML respectively and only then the corresponding instrument APIs should be called.
//
void SYSTEM_GDT_Instrument::GetProperties (const PinML& pins)
{
#ifdef TRACE_SYSGDT
    printf( "TRACE[SYS_GDT] => SYSTEM_GDT_Instrument::GetProperties() : Pins = " );
    pins.Print();
#endif

    utl_IPinML     internalPins = UTL_GetInternalPinML(pins);
    utl_IPinMLIter iter;

	int	npins = pins.GetNumPins();
	int	idx;

	// Read the data from the driver and pass it to GDT only for the 
	// properties that are valid for the current XML/HW type:
	//

	if (PropertyExists(SYS_GDT_PR_POWER))
	{
        //printf("SYSTEM_GDT_Instrument::GetProperties -> SYS_GDT_PR_POWER\n");
		SYSPowerStateM1D status_enum = UTL::SYS.ReadDUTPowerStatus(pins);
		SYSPowerStateM1D status_test(pins.GetNumPins(), SYS_POWER_ON);

		SetPropertyValueBoolM1D(SYS_GDT_PR_POWER, pins, status_enum.Equal(status_test));
        //SetPropertyEditable(SYS_GDT_PR_POWER, pins, false);
	}
}

// This method is called for one channel at a time.
// The purpose is to find properties which are related with the ones which are not applied yet and modify them 
// in the GDT. This method does not interact with the hardware.
//
void SYSTEM_GDT_Instrument::CheckProperties (const PinM& pin)
{
	// Check if specific properties have new values for the given pin,
	// then modify the data or the state of the related properties 
	// accordigly.
	// If a property does not exist for the given pin 
	// PropertyHasNewValue should return false.

//	printf( "\nSYSTEM_GDT_Instrument::CheckProperties() : Pin = " );
//	pin.Print();

#if 0		//	intended as an example only

	if (PropertyHasNewValue (SYSTEM_GDT_PR_SOME_PROPERTY, pin))
		if (GetPropertyValueIntS (SYSTEM_GDT_PR_SOME_PROPERTY, pin) == SomeValue)
			SetPropertyValue (SYSTEM_GDT_PR_SOME_OTHER_PROPERTY, pin, Value1); 
		else
			SetPropertyValue (SYSTEM_GDT_PR_SOME_OTHER_PROPERTY, pin, Value2); 

	if (PropertyHasNewValue (SYSTEM_GDT_PR_SOME_PROPERTY, pin))
		if (GetPropertyValueIntS (SYSTEM_GDT_PR_SOME_PROPERTY, pin) == SomeValue)
			SetPropertyEditable (SYSTEM_GDT_PR_SOME_OTHER_PROPERTY, pin, false); 
		else
			SetPropertyEditable (SYSTEM_GDT_PR_SOME_OTHER_PROPERTY, pin, true); 
#endif
}

//////////////////////////////////////////////////////////////////////////////////
//
// This method is called for one channel at a time.
// The purpose is apply the new values to the hardware.  This will also be
// used for syntax generation, hence the use of the macro.
//

// The syntax generation macros were moved to UnisonGDTSupport.h 

// This method is called for one channel at a time.
// The purpose is apply the new values to the hardware.  This will also be used for syntax generation, 
// hence the use of the macro.
//
void SYSTEM_GDT_Instrument::ApplyProperties (const PinM& pin)
{
	// For each instrument statement, check if all corresponding 
	// properties exist and if any of them have new values, call the 
	// statement.

//	printf( "\nSYSTEM_GDT_Instrument::ApplyProperties() : Pin  = " );
//	pin.Print();

	if (PropertyExists(SYS_GDT_PR_POWER))
	{
		PinML pins(pin);
		bool value = GetPropertyValueBoolS(SYS_GDT_PR_POWER, pin);
		if (value)
			UTL::SYS.EnableDUTPower(pins);
		else
			UTL::SYS.DisableDUTPower(pins);
	}
}

// The purpose of this method is to perform an operation on the given pins.
// It’s naturally called for one hardware type at a time since the operation buttons are only available in the diagrams 
// and those are hardware type specific.
//
void SYSTEM_GDT_Instrument::DoOperation(const PinML& pins, int operation)
{
    #ifdef TRACE_SYSGDT
    printf("TRACE[SYS_GDT] => SYSTEM_GDT_Instrument::DoOperation() : operation %d : Pins = ", operation);
    pins.Print();
    #endif

    switch (operation)
    {
        case SYS_GDT_OP_POWER_ENABLE:
	    UTL::SYS.EnableDUTPower(pins);
	    break;
        case SYS_GDT_OP_POWER_DISABLE:
	    UTL::SYS.DisableDUTPower(pins);
	    break;
    }
}


int SYSTEM_I2C_GDT_Instrument::Initialize ()
{
    // Create and register properties by specifying an ID, name, type,
    // units, editable flag and optional tool tip and property check flags.
    //

#ifdef TRACE_SYSI2CGDT
    printf( "\nSYSTEM_I2C_GDT_Instrument::Initialize ()\n" );
#endif

    // I2C GDT Properties                                                        name                    type               units   write         tool tip                     prop_check on
    RegisterProperty(SYS_GDT_PR_I2C_FREQUENCY,       new UTL_GDT_PROPERTY("I2C_Frequency",        GDT_PROPERTY_TYPE_FLOAT,   NULL, false));
    RegisterProperty(SYS_GDT_PR_I2C_SLAVE_ID,        new UTL_GDT_PROPERTY("I2C_SlaveID",          GDT_PROPERTY_TYPE_UINT,    NULL, false));
    RegisterProperty(SYS_GDT_PR_I2C_ADDRESS_LENGTH,  new UTL_GDT_PROPERTY("I2C_AddressLength",    GDT_PROPERTY_TYPE_UINT,    NULL, false));
    RegisterProperty(SYS_GDT_PR_I2C_ADDRESS,         new UTL_GDT_PROPERTY("I2C_Address",          GDT_PROPERTY_TYPE_UINT,    NULL, false));
    RegisterProperty(SYS_GDT_PR_I2C_DATA,            new UTL_GDT_PROPERTY("I2C_Data",             GDT_PROPERTY_TYPE_UINT,    NULL, true));

    // I2C GDT Operation
    RegisterOperation(SYS_GDT_OP_I2C_WRITE,          new UTL_GDT_OPERATION("Write"));
    RegisterOperation(SYS_GDT_OP_I2C_READ,           new UTL_GDT_OPERATION("Read"));

    InitializeSpecific();		//	defined by each physical driver GDT instrument
    
    return 0;
}

void SYSTEM_I2C_GDT_Instrument::InitializeSpecific(void)
{
}

// Pass the instrument state to the GDT properties.  The PinML that the GDT passes is created at run time out of the
// channels it is interested in. They are typically stored in the first active site, but we do not want to impose such
// a limitation. There is a service that can create such a PinML out of an array of tester resources. The pin and data
// iterators used by the driver infrastructure know how to handle such PinMLs. All pin-based instrument Get APIs return
// M1D types and the GDT property Set APIs should accept PinML and M1D types or single-site types along with a pin index
// and a site. The latter can be used also for non-pin-based instruments. Note that such a call will be made for each
// hardware type of the pins of interest. This is because each hardware type may imply a different set of properties to get.
// The GDT infrastructure must provide a way for this code to find out if a given property is applicable to the hardware type
// and its XML respectively and only then the corresponding instrument APIs should be called.
//
void SYSTEM_I2C_GDT_Instrument::GetProperties (const PinML& pins)
{
//	printf( "\nSYSTEM_I2C_GDT_Instrument::GetProperties() : Pins = " );
//	pins.Print();

	int	npins = pins.GetNumPins();
	int	idx;

	// Read the data from the driver and pass it to GDT only for the
	// properties that are valid for the current XML/HW type:
	//
}

// This method is called for one channel at a time.
// The purpose is to find properties which are related with the ones which are not applied yet and modify them
// in the GDT. This method does not interact with the hardware.
//
void SYSTEM_I2C_GDT_Instrument::CheckProperties (const PinM& pin)
{
	// Check if specific properties have new values for the given pin,
	// then modify the data or the state of the related properties
	// accordigly.
	// If a property does not exist for the given pin
	// PropertyHasNewValue should return false.

//	printf( "\nSYSTEM_I2C_GDT_Instrument::CheckProperties() : Pin = " );
//	pin.Print();
}

// This method is called for one channel at a time.
// The purpose is apply the new values to the hardware.  This will also be used for syntax generation,
// hence the use of the macro.
//
void SYSTEM_I2C_GDT_Instrument::ApplyProperties (const PinM& pin)
{
	// For each instrument statement, check if all corresponding
	// properties exist and if any of them have new values, call the
	// statement.

//	printf( "\nSYSTEM_I2C_GDT_Instrument::ApplyProperties() : Pin  = " );
//	pin.Print();

}

// The purpose of this method is to perform an operation on the given pins.
// It’s naturally called for one hardware type at a time since the operation buttons are only available in the diagrams
// and those are hardware type specific.
//
void SYSTEM_I2C_GDT_Instrument::DoOperation(const PinML& pins, int operation)
{
//	printf("\nSYSTEM_I2C_GDT_Instrument::DoOperation() : operation %d : Pins = ", operation);
//	pins.Print();

	switch (operation)
	{
		case SYS_GDT_OP_I2C_WRITE:
			{
				SYSBusExtendedConfigInfoStruct busConfig;
				busConfig.ClockFrequency = GetPropertyValueFloatS(SYS_GDT_PR_I2C_FREQUENCY, pins[0]);
				busConfig.SlaveID = GetPropertyValueUnsignedS(SYS_GDT_PR_I2C_SLAVE_ID, pins[0]);
				busConfig.AddressLength = GetPropertyValueUnsignedS(SYS_GDT_PR_I2C_ADDRESS_LENGTH, pins[0]);

//				SYSBusConfigInfoStruct Config(busConfig);
				UTL::SYS.ConfigDUTBus(pins[0], busConfig);

				UnsignedM1D Data(busConfig.AddressLength);
				Data = GetPropertyValueUnsignedM1D(SYS_GDT_PR_I2C_DATA, pins);
				UnsignedS Address = GetPropertyValueUnsignedS(SYS_GDT_PR_I2C_ADDRESS, pins[0]);

				UTL::SYS.WriteDUTBus(pins[0], Address, Data[0]);
			}
			break;
		case SYS_GDT_OP_I2C_READ:
			{
				SYSBusExtendedConfigInfoStruct busConfig;
				busConfig.ClockFrequency = GetPropertyValueFloatS(SYS_GDT_PR_I2C_FREQUENCY, pins[0]);
				busConfig.SlaveID = GetPropertyValueUnsignedS(SYS_GDT_PR_I2C_SLAVE_ID, pins[0]);
				busConfig.AddressLength = GetPropertyValueUnsignedS(SYS_GDT_PR_I2C_ADDRESS_LENGTH, pins[0]);

//				SYSBusConfigInfoStruct Config(busConfig);
				UTL::SYS.ConfigDUTBus(pins[0], busConfig);

				UnsignedM Data(busConfig.AddressLength);
				UnsignedM1D simData(busConfig.AddressLength);
				simData = GetPropertyValueUnsignedM1D(SYS_GDT_PR_I2C_DATA, pins);
				UnsignedS Address = GetPropertyValueUnsignedS(SYS_GDT_PR_I2C_ADDRESS, pins[0]);

				UTL::SYS.ReadDUTBus(pins[0], Address, Data, simData[0]);
				UnsignedM1D DataM1D(busConfig.AddressLength, Data);
				SetPropertyValueUnsignedM1D(SYS_GDT_PR_I2C_DATA, pins, DataM1D);
			}
			break;
	}
}




int SYSTEM_SPI_GDT_Instrument::Initialize ()
{
    // Create and register properties by specifying an ID, name, type,
    // units, editable flag and optional tool tip and property check flags.
    //

#ifdef TRACE_SYSSPIGDT
    printf( "\nSYSTEM_SPI_GDT_Instrument::Initialize ()\n" );
#endif

    // SPI GDT Properties                                                        name                    type               units   write         tool tip                     prop_check on
    RegisterProperty(SYS_GDT_PR_SPI_FREQUENCY,       new UTL_GDT_PROPERTY("SPI_Frequency",        GDT_PROPERTY_TYPE_FLOAT,   NULL, WRITEABLE));
    RegisterProperty(SYS_GDT_PR_SPI_MODE,            new UTL_GDT_PROPERTY("SPI_Mode",         	  GDT_PROPERTY_TYPE_ENUM,    NULL, WRITEABLE));
    RegisterProperty(SYS_GDT_PR_SPI_OUTPUT_ENABLE,   new UTL_GDT_PROPERTY("SPI_OutputEnable",     GDT_PROPERTY_TYPE_BOOLEAN, NULL, WRITEABLE));
    RegisterProperty(SYS_GDT_PR_SPI_CS_HOLD,         new UTL_GDT_PROPERTY("SPI_CSHold",           GDT_PROPERTY_TYPE_BOOLEAN, NULL, WRITEABLE));
    RegisterProperty(SYS_GDT_PR_SPI_DATA,            new UTL_GDT_PROPERTY("SPI_Data",             GDT_PROPERTY_TYPE_UINT,    NULL, WRITEABLE));

    // SPI GDT Operation
    RegisterOperation(SYS_GDT_OP_SPI_WRITE,          new UTL_GDT_OPERATION("Write"));
    RegisterOperation(SYS_GDT_OP_SPI_READ,           new UTL_GDT_OPERATION("Read"));
    RegisterOperation(SYS_GDT_OP_SPI_CONFIG_APPLY,   new UTL_GDT_OPERATION("Apply"));

    InitializeSpecific();		//	defined by each physical driver GDT instrument
    
    return 0;
}

void SYSTEM_SPI_GDT_Instrument::InitializeSpecific(void)
{
}

// Pass the instrument state to the GDT properties.  The PinML that the GDT passes is created at run time out of the
// channels it is interested in. They are typically stored in the first active site, but we do not want to impose such
// a limitation. There is a service that can create such a PinML out of an array of tester resources. The pin and data
// iterators used by the driver infrastructure know how to handle such PinMLs. All pin-based instrument Get APIs return
// M1D types and the GDT property Set APIs should accept PinML and M1D types or single-site types along with a pin index
// and a site. The latter can be used also for non-pin-based instruments. Note that such a call will be made for each
// hardware type of the pins of interest. This is because each hardware type may imply a different set of properties to get.
// The GDT infrastructure must provide a way for this code to find out if a given property is applicable to the hardware type
// and its XML respectively and only then the corresponding instrument APIs should be called.
//
void SYSTEM_SPI_GDT_Instrument::GetProperties (const PinML& pins)
{
//	printf( "\nSYSTEM_SPI_GDT_Instrument::GetProperties() : Pins = " );
//	pins.Print();

	int	npins = pins.GetNumPins();
	int	idx;

	// Read the data from the driver and pass it to GDT only for the
	// properties that are valid for the current XML/HW type:
	//
}

// This method is called for one channel at a time.
// The purpose is to find properties which are related with the ones which are not applied yet and modify them
// in the GDT. This method does not interact with the hardware.
//
void SYSTEM_SPI_GDT_Instrument::CheckProperties (const PinM& pin)
{
	// Check if specific properties have new values for the given pin,
	// then modify the data or the state of the related properties
	// accordigly.
	// If a property does not exist for the given pin
	// PropertyHasNewValue should return false.

//	printf( "\nSYSTEM_SPI_GDT_Instrument::CheckProperties() : Pin = " );
//	pin.Print();
}

// This method is called for one channel at a time.
// The purpose is apply the new values to the hardware.  This will also be used for syntax generation,
// hence the use of the macro.
//
void SYSTEM_SPI_GDT_Instrument::ApplyProperties (const PinM& pin)
{
	// For each instrument statement, check if all corresponding
	// properties exist and if any of them have new values, call the
	// statement.

//	printf( "\nSYSTEM_SPI_GDT_Instrument::ApplyProperties() : Pin  = " );
//	pin.Print();

}

// The purpose of this method is to perform an operation on the given pins.
// It’s naturally called for one hardware type at a time since the operation buttons are only available in the diagrams
// and those are hardware type specific.
//
void SYSTEM_SPI_GDT_Instrument::DoOperation(const PinML& pins, int operation)
{
//	printf("\nSYSTEM_SPI_GDT_Instrument::DoOperation() : operation %d : Pins = ", operation);
//	pins.Print();

	switch (operation)
	{
		case SYS_GDT_OP_SPI_WRITE:
			{
			        UnsignedS numBytes;
				numBytes = 1;
				UnsignedM1D Data(numBytes);
				Data = GetPropertyValueUnsignedM1D(SYS_GDT_PR_SPI_DATA, pins);
				UnsignedS csHold = GetPropertyValueBoolS(SYS_GDT_PR_SPI_CS_HOLD, pins[0]);

				UTL::SYS.WriteDUTBus(pins[0], csHold, Data[0]);
			}
			break;
		case SYS_GDT_OP_SPI_READ:
			{
				UnsignedS numBytes;
				numBytes = 1;
				UnsignedM Data(numBytes);
				UnsignedM1D simData(numBytes);
				simData = GetPropertyValueUnsignedM1D(SYS_GDT_PR_SPI_DATA, pins);
				UnsignedS csHold = GetPropertyValueBoolS(SYS_GDT_PR_SPI_CS_HOLD, pins[0]);

				UTL::SYS.ReadDUTBus(pins[0], csHold, Data, simData[0]);
				UnsignedM1D DataM1D(numBytes, Data);
				SetPropertyValueUnsignedM1D(SYS_GDT_PR_SPI_DATA, pins, DataM1D);
			}
			break;
		case SYS_GDT_OP_SPI_CONFIG_APPLY:
			{
				SYSBusExtendedConfigInfoStruct busConfig;
				DUTBusSpiModeS spiMode = (DUTBusSpiModeS)GetPropertyValueIntS(SYS_GDT_PR_SPI_MODE, pins[0]);
				busConfig.ClockFrequency = GetPropertyValueFloatS(SYS_GDT_PR_SPI_FREQUENCY, pins[0]);
				busConfig.SPIMode = spiMode;
				busConfig.SPIEnable = GetPropertyValueBoolS(SYS_GDT_PR_SPI_OUTPUT_ENABLE, pins[0]);

				UTL::SYS.ConfigDUTBus(pins[0], busConfig);
			}
			break;
	}
}





int SYSTEM_DUTBUS_IO_GDT_Instrument::Initialize ()
{
    // Create and register properties by specifying an ID, name, type,
    // units, editable flag and optional tool tip and property check flags.
    //

#ifdef TRACE_SYSXIOGDT
    printf( "\nSYSTEM_DUTBUS_IO_GDT_Instrument::Initialize ()\n" );
#endif

    // DUTBUS_IO GDT Properties                                                   name                    type               units   write         tool tip                  prop_check on
    RegisterProperty(SYS_GDT_PR_PARALLEL_ADDRESS,    new UTL_GDT_PROPERTY("Parallel Bus Address", GDT_PROPERTY_TYPE_UINT, NO_UNIT, WRITEABLE, "DUT Bus Address (0 thru 15)",     0));
    RegisterProperty(SYS_GDT_PR_PARALLEL_DATA   ,    new UTL_GDT_PROPERTY("Parallel Bus Data",    GDT_PROPERTY_TYPE_UINT, NO_UNIT, WRITEABLE, "DUT Bus Data (0 thru 255)",       0));
    RegisterProperty(SYS_GDT_PR_PARALLEL_RESULT ,    new UTL_GDT_PROPERTY("Parallel Bus Read",    GDT_PROPERTY_TYPE_UINT, NO_UNIT, READ_ONLY, "DUT Bus Read",                    0));

    // Parallel BUS GDT Operation
    RegisterOperation(SYS_GDT_OP_PARALLEL_WRITE,     new UTL_GDT_OPERATION("Parallel Write"));
    RegisterOperation(SYS_GDT_OP_PARALLEL_READ,      new UTL_GDT_OPERATION("Parallel Read"));

    InitializeSpecific();		//	defined by each physical driver GDT instrument
    
    return 0;
}

void SYSTEM_DUTBUS_IO_GDT_Instrument::InitializeSpecific(void)
{
}

// Pass the instrument state to the GDT properties.  The PinML that the GDT passes is created at run time out of the
// channels it is interested in. They are typically stored in the first active site, but we do not want to impose such
// a limitation. There is a service that can create such a PinML out of an array of tester resources. The pin and data
// iterators used by the driver infrastructure know how to handle such PinMLs. All pin-based instrument Get APIs return
// M1D types and the GDT property Set APIs should accept PinML and M1D types or single-site types along with a pin index
// and a site. The latter can be used also for non-pin-based instruments. Note that such a call will be made for each
// hardware type of the pins of interest. This is because each hardware type may imply a different set of properties to get.
// The GDT infrastructure must provide a way for this code to find out if a given property is applicable to the hardware type
// and its XML respectively and only then the corresponding instrument APIs should be called.
//
void SYSTEM_DUTBUS_IO_GDT_Instrument::GetProperties (const PinML& pins)
{

#ifdef TRACE_SYSXIOGDT
    printf( "\nSYSTEM_DUTBUS_IO_GDT_Instrument::GetProperties() : Pins = " );
    pins.Print();
#endif

    // Read the data from the driver and pass it to GDT only for the
    // properties that are valid for the current XML/HW type:
    if ( PropertyExists(SYS_GDT_PR_PARALLEL_ADDRESS) )
    {
        // retrieve from the GDT Panel and set the value
        UnsignedM1D addressM1D = GetPropertyValueUnsignedM1D(SYS_GDT_PR_PARALLEL_ADDRESS, pins);

	addressM1D &= UnsignedM1D(pins.GetNumPins(), 0x000F);
	SetPropertyValueUnsignedM1D(SYS_GDT_PR_PARALLEL_ADDRESS, pins, addressM1D);

#ifdef TRACE_SYSXIOGDT
	printf("  -> SYS_GDT_PR_PARALLEL_ADDRESS: ");
	addressM1D.Print();
#endif
    }

    if ( PropertyExists(SYS_GDT_PR_PARALLEL_DATA) )
    {
        // retrieve from the GDT Panel and set the value
        UnsignedM1D dataM1D = GetPropertyValueUnsignedM1D(SYS_GDT_PR_PARALLEL_DATA,    pins);

	dataM1D &= UnsignedM1D(pins.GetNumPins(), 0x00FF);
	SetPropertyValueUnsignedM1D(SYS_GDT_PR_PARALLEL_DATA, pins, dataM1D);

#ifdef TRACE_SYSXIOGDT
	printf("  -> SYS_GDT_PR_PARALLEL_DATA: ");
	dataM1D.Print();
#endif
    }

}

// This method is called for one channel at a time.
// The purpose is to find properties which are related with the ones which are not applied yet and modify them
// in the GDT. This method does not interact with the hardware.
//
void SYSTEM_DUTBUS_IO_GDT_Instrument::CheckProperties (const PinM& pin)
{
	// Check if specific properties have new values for the given pin,
	// then modify the data or the state of the related properties
	// accordigly.
	// If a property does not exist for the given pin
	// PropertyHasNewValue should return false.

//	printf( "\nSYSTEM_DUTBUS_IO_GDT_Instrument::CheckProperties() : Pin = " );
//	pin.Print();
}

// This method is called for one channel at a time.
// The purpose is apply the new values to the hardware.  This will also be used for syntax generation,
// hence the use of the macro.
//
void SYSTEM_DUTBUS_IO_GDT_Instrument::ApplyProperties (const PinM& pin)
{
	// For each instrument statement, check if all corresponding
	// properties exist and if any of them have new values, call the
	// statement.

//	printf( "\nSYSTEM_DUTBUS_IO_GDT_Instrument::ApplyProperties() : Pin  = " );
//	pin.Print();

}

// The purpose of this method is to perform an operation on the given pins.
// It’s naturally called for one hardware type at a time since the operation buttons are only available in the diagrams
// and those are hardware type specific.
//
void SYSTEM_DUTBUS_IO_GDT_Instrument::DoOperation(const PinML& pins, int operation)
{
#ifdef TRACE_SYSXIOGDT
    printf("\nSYSTEM_DUTBUS_IO_GDT_Instrument::DoOperation() : operation %d : Pins = ", operation);
    pins.Print();
#endif

    switch (operation)
    {
        case SYS_GDT_OP_PARALLEL_WRITE:
	{
	    UnsignedS   addrS   = GetPropertyValueUnsignedS  (SYS_GDT_PR_PARALLEL_ADDRESS, pins[0]);
	    UnsignedM1D dataM1D = GetPropertyValueUnsignedM1D(SYS_GDT_PR_PARALLEL_DATA,    pins   ); 

	    UTL::SYS.WriteDUTBus(pins[0], addrS, dataM1D[0]);

#ifdef TRACE_SYSXIOGDT
	    printf("  -> operation SYS_GDT_OP_PARALLEL_WRITE\n");
	    printf("       addrS :"); addrS.Print();
	    printf("       dataM1D[0] :"); dataM1D[0].Print();
#endif
	}
	break;
	
	case SYS_GDT_OP_PARALLEL_READ:
	{

	    UnsignedS    addrS      = GetPropertyValueUnsignedS  (SYS_GDT_PR_PARALLEL_ADDRESS, pins[0]);
	    UnsignedM    dataM   (1);
	    UnsignedM    simDataM(addrS);    // return address when simulated; good for debugging

	    UTL::SYS.ReadDUTBus(pins[0], addrS, dataM, simDataM);
	    SetPropertyValueUnsignedM1D(SYS_GDT_PR_PARALLEL_RESULT, pins, UnsignedM1D(pins.GetNumPins(), dataM));

#ifdef TRACE_SYSXIOGDT
	    printf("  -> operation SYS_GDT_OP_PARALLEL_WRITE\n");
	    printf("       addrS :"); addrS.Print();
	    printf("       dataM :"); dataM.Print();
#endif
	}
	break;
    }
}



////////////////////////////////////////////////////////////////////////////////
//
// GPIB GDT Stuff
//
////////////////////////////////////////////////////////////////////////////////

PinM Pinless;
unsigned taddr = 0;
unsigned teos = 0;
unsigned teosc = 0;
double   ttime = 0.0;
char     tsend[256] = "";
char     trec[256] = "";
unsigned tpoll = 0;
int      tmode = 0;
unsigned tchar = 0;
int      tremote = 0;

//-------------------------------------------------------------------------------------------------
// UTL_GPIB_GDT_Instrument Class
//-------------------------------------------------------------------------------------------------

// Create the GDT properties.
//
//	Note that registering a GDT property here determines if it appears in the spreadsheet but the order is set by the GDT property enum
//
int UTL_GPIB_GDT_Instrument::Initialize ()	
    {
    // Create and register properties by specifying an ID, name, type, 
    // units, editable flag and optional tool tip and property check flags.
    //
    //	printf( "\nUTL_GPIB_GDT_Instrument::Initialize ()\n" );

    //
    //	NOTE : below is the effective constructor used for UTL_GDT_PROPERTY. Note the last argument indicated whether to call CheckProperties or not. It is defaulted to not.
    //
    //	UTL_GDT_PROPERTY( const char *name, GDT_PROPERTY_TYPE typ, const char *unitsString, int editable, const char *toolTip = NULL, int checkProperty = 0 );
    //
    // Create and register properties by specifying an ID, name, type, 
    // units, editable flag and optional tool tip and property check flags.
    //
    RegisterProperty(GPIB_GDT_PR_ADDR,         new UTL_GDT_PROPERTY("GPIB Address",    GDT_PROPERTY_TYPE_UINT,    NULL, true));
    RegisterProperty(GPIB_GDT_PR_TIMEOUT,      new UTL_GDT_PROPERTY("Timeout",         GDT_PROPERTY_TYPE_FLOAT,   NULL, true));
    RegisterProperty(GPIB_GDT_PR_POLL_RESULT,  new UTL_GDT_PROPERTY("Poll Result",     GDT_PROPERTY_TYPE_BOOLEAN, NULL, false));
    RegisterProperty(GPIB_GDT_PR_SEND_MESSAGE, new UTL_GDT_PROPERTY("Send Message",    GDT_PROPERTY_TYPE_STRING,  NULL, true));
    RegisterProperty(GPIB_GDT_PR_RECV_MESSAGE, new UTL_GDT_PROPERTY("Receive Message", GDT_PROPERTY_TYPE_STRING,  NULL, false));
    RegisterProperty(GPIB_GDT_PR_EOS_MODE,     new UTL_GDT_PROPERTY("EOS Mode",        GDT_PROPERTY_TYPE_ENUM,    NULL, true));
    RegisterProperty(GPIB_GDT_PR_EOS_CHAR,     new UTL_GDT_PROPERTY("EOS Char",        GDT_PROPERTY_TYPE_UINT,    NULL, true));
    RegisterProperty(GPIB_GDT_PR_REMOTE_MODE,  new UTL_GDT_PROPERTY("Remote Mode",     GDT_PROPERTY_TYPE_ENUM, NULL, true));
    RegisterProperty(GPIB_GDT_PR_SQR,          new UTL_GDT_PROPERTY("SQR",             GDT_PROPERTY_TYPE_UINT,    NULL, false));
    //
    RegisterOperation(GPIB_GDT_OP_TALK,            new UTL_GDT_OPERATION("GPIB Talk"));
    RegisterOperation(GPIB_GDT_OP_LISTEN,          new UTL_GDT_OPERATION("GPIB Listen"));
    RegisterOperation(GPIB_GDT_OP_POLL,            new UTL_GDT_OPERATION("GPIB Poll"));
    RegisterOperation(GPIB_GDT_OP_DEVICE_CLEAR,    new UTL_GDT_OPERATION("GPIB Device Clear"));
    RegisterOperation(GPIB_GDT_OP_CLEAR_ALL,       new UTL_GDT_OPERATION("GPIB Clear All"));
    RegisterOperation(GPIB_GDT_OP_TRIGGER,         new UTL_GDT_OPERATION("GPIB Trigger"));
    RegisterOperation(GPIB_GDT_OP_INITIALIZE,      new UTL_GDT_OPERATION("GPIB Initialize"));
    RegisterOperation(GPIB_GDT_OP_UNTALK_UNLISTEN, new UTL_GDT_OPERATION("GPIB Untalk UnListen"));
    
    InitializeSpecific();		//	defined by each physical driver GDT instrument
    
    return 0;
    }


//////////////////////////////////////////////////////////////////////////////////
//
//	Following is not intended to be instantiated or used as this is a generic instrument and 
//	GDT instruments are created from physical instruments. This is here as an example only.
//
//	Note : Call to GetHardwareType() should fail as generic drivers do not have hardware types.
//
void UTL_GPIB_GDT_Instrument::InitializeSpecific( void )
    {
    const	char	*xmlFile = "SYS_gpib.xml" ;
    
    //
    //	register the GDT panel for the hardware type
    //
    RegisterPanel( SYSTEM_NAME, GPIB_GDT_PANEL_MAIN, new UTL_GDT_PANEL( "GDT_GPIB_Link", xmlFile, "GPIB", GetHardwareType() ) ); 
    
    //
    //	register the all possible enum values for this physical GDT instrument
    //
    LoadEnum( GPIB_GDT_PR_EOS_MODE, 	0, "GPIB_EOS_TERMINATE", GPIB_EOS_TERMINATE );	
    LoadEnum( GPIB_GDT_PR_EOS_MODE, 	1, "GPIB_EOS_END",	 GPIB_EOS_END );		
    LoadEnum( GPIB_GDT_PR_EOS_MODE, 	2, "GPIB_EOS_8BIT",      GPIB_EOS_8BIT);		
    LoadEnum( GPIB_GDT_PR_EOS_MODE, 	3, "GPIB_EOS_DEFAULT",   GPIB_EOS_DEFAULT);	
    LoadEnum( GPIB_GDT_PR_EOS_MODE, 	4, "GPIB_EOS_NEWLINE",   GPIB_EOS_NEWLINE);	
   
    StringS1D 	RemoteTypes( 2 ) ;
    RemoteTypes[ 0 ] = "Remote Disable";
    RemoteTypes[ 1 ] = "Remote Enable";
    LoadEnums( GPIB_GDT_PR_REMOTE_MODE, RemoteTypes );

    //
    // Set the Address property to zero so we know it has a valid value
    // SetPropertyValueIntS(int propId, int pinIdx, int siteNum, int val)
    //
    SetPropertyValueUnsignedS (GPIB_GDT_PR_ADDR, 0, -1, 0);

    }


//////////////////////////////////////////////////////////////////////////////////
//
// Pass the instrument state to the GDT properties.
// The PinML that the GDT passes is created at run time out of the 
// channels it is interested in. They are typically stored in the first 
// active site, but we do not want to impose such a limitation.
// There is a service that can create such a PinML out of an 
// array of tester resources. The pin and data iterators used by the
// driver infrastructure know how to handle such PinMLs.
// All pin-based instrument Get APIs return M1D types and the GDT 
// property Set APIs should accept PinML and M1D types or single-site
// types along with a pin index and a site. The latter can be used also
// for non-pin-based instruments.
// Note that such a call will be made for each hardware type of the pins of
// interest. This is because each hardware type may imply a different set of 
// properties to get. The GDT infrastructure must provide a way for this code
// to find out if a given property is applicable to the hardware type and its
// XML respectively and only then the corresponding instrument APIs should be
// called.
//
void UTL_GPIB_GDT_Instrument::GetProperties (const PinML& pins)
    {
    // pins is likely UTL_VOID  
    //     int	npins = pins.GetNumPins();
    //     int	idx;
    //const char*   tstr = 0;
    
    // Return the data for the currently specified address
    taddr = SaveAddr;
    SetPropertyValueUnsignedS(GPIB_GDT_PR_ADDR, 0, -1, SaveAddr);
    
    ttime = SaveTimeout[SaveAddr];
    SetPropertyValueFloatS(GPIB_GDT_PR_TIMEOUT, 0, -1, SaveTimeout[SaveAddr]);
    
    tpoll = SavePoll[SaveAddr];
    SetPropertyValueBoolS(GPIB_GDT_PR_POLL_RESULT, 0, -1, (tpoll == 1));

    //tstr = SaveTalk[SaveAddr].c_str();
    SetPropertyValueStringS(GPIB_GDT_PR_SEND_MESSAGE, 0, -1, SaveTalk[SaveAddr].c_str());

    //tstr = SaveListen[SaveAddr].c_str();
    SetPropertyValueStringS(GPIB_GDT_PR_RECV_MESSAGE, 0, -1, SaveListen[SaveAddr].c_str());

    tmode = SaveEosMode[SaveAddr];
    SetPropertyValueIntS(GPIB_GDT_PR_EOS_MODE, 0, -1, SaveEosMode[SaveAddr]);

    tchar = SaveEosChar[SaveAddr];
    SetPropertyValueUnsignedS(GPIB_GDT_PR_EOS_CHAR, 0, -1, SaveEosChar[SaveAddr]);

    tremote = SaveRemoteEnable;
    SetPropertyValueIntS(GPIB_GDT_PR_REMOTE_MODE, 0, -1, SaveRemoteEnable);
    
#if 0
    printf( "\n *****     Calling GDT GetProperties() : Pins = " );
    pins.Print();
#endif
    
    }

//////////////////////////////////////////////////////////////////////////////////
//
// This method is called for one channel at a time.
// The purpose is to find properties which are related with the ones which 
// are not applied yet and modify them in the GDT. This method does not
// interact with the hardware.
//
void UTL_GPIB_GDT_Instrument::CheckProperties (const PinM& pin)
    {
    
    // Check if specific properties have new values for the given pin,
    // then modify the data or the state of the related properties 
    // accordingly.
    // If a property does not exist for the given pin 
    // PropertyHasNewValue should return false.
    
#if 0
    printf( "\n *****     Calling GDT CheckProperties() : Pin = " );
    pin.Print();
#endif
    
    }


//////////////////////////////////////////////////////////////////////////////////
//
// This method is called for one channel at a time.
// The purpose is apply the new values to the hardware.  This will also be 
// used for syntax generation, hence the use of the macro.
//

//	for now, make UTL_GDT_SYNTAX a no op until actual implementation gets done
//
#define		UTL_GDT_SYNTAX0( func ) 				func(  )
#define		UTL_GDT_SYNTAX1( func, a ) 				func( a )
#define		UTL_GDT_SYNTAX2( func, a, b ) 			func( a, b )
#define		UTL_GDT_SYNTAX3( func, a, b, c ) 		func( a, b, c )
#define		UTL_GDT_SYNTAX4( func, a, b, c, d ) 	func( a, b, c, d )
#define		UTL_GDT_SYNTAX5( func, a, b, c, d, e ) 	func( a, b, c, d, e )


void UTL_GPIB_GDT_Instrument::ApplyProperties (const PinM& pin)
    {
    // For each instrument statement, check if all corresponding 
    // properties exist and if any of them have new values, call the 
    // statement.
    //
    // Do the same for enums, getting the value as integer.
    //

    if (PropertyHasNewValue (GPIB_GDT_PR_ADDR, Pinless) )
        {
        // Don't do anything if they've just changed the address
        // Perhaps modify SaveAddr?
        SaveAddr = GetPropertyValueUnsignedS (GPIB_GDT_PR_ADDR, Pinless);
        }
    
    if (PropertyHasNewValue (GPIB_GDT_PR_TIMEOUT, Pinless) )
        {
        UTL_GDT_SYNTAX2 (UTL::GPIB.SetTimeout, SaveAddr,
                              GetPropertyValueFloatS (GPIB_GDT_PR_TIMEOUT, Pinless));
        }
    
    if (PropertyHasNewValue (GPIB_GDT_PR_SEND_MESSAGE, Pinless) )
        {
        UTL_GDT_SYNTAX2 (UTL::GPIB.Talk, SaveAddr,
                              GetPropertyValueStringS (GPIB_GDT_PR_SEND_MESSAGE, Pinless));
        }
    
    if (PropertyHasNewValue (GPIB_GDT_PR_EOS_MODE, Pinless) )
        {
        UTL_GDT_SYNTAX3 (UTL::GPIB.Initialize, SaveAddr,
                              GetPropertyValueIntS (GPIB_GDT_PR_EOS_MODE, Pinless),
                              GetPropertyValueUnsignedS (GPIB_GDT_PR_EOS_CHAR, Pinless));
        }
    
    if (PropertyHasNewValue (GPIB_GDT_PR_EOS_CHAR, Pinless) )
        {
        UTL_GDT_SYNTAX3 (UTL::GPIB.Initialize, SaveAddr,
                              GetPropertyValueIntS (GPIB_GDT_PR_EOS_MODE, Pinless),
                              GetPropertyValueUnsignedS (GPIB_GDT_PR_EOS_CHAR, Pinless));
        }
    
    if (PropertyHasNewValue (GPIB_GDT_PR_REMOTE_MODE, Pinless) )
        {
        UTL_GDT_SYNTAX1 (UTL::GPIB.SetRemoteMode, 
                              GetPropertyValueIntS (GPIB_GDT_PR_REMOTE_MODE, Pinless));
        }

    
#if 0
    printf( "\n *****     Calling GDT ApplyProperties() : Pin  = " );
    pin.Print();
    
#endif
    
    }

//////////////////////////////////////////////////////////////////////////////////
//
// The purpose of this method is to perform an operation on the given pins.
// Its naturally called for one hardware type at a time since the operation
// buttons are only available in the diagrams and those are hardware type 
// specific.
//
void UTL_GPIB_GDT_Instrument::DoOperation (const PinML& pins, int operation)
    {
#if 0
    printf( "\n *****     Calling GDT DoOperation() : operation %d : Pins = ", operation );
    pins.Print();
#endif
    switch (operation)
	{
        //	general GDT operations
        //
        case	GPIB_GDT_OP_TALK:
            {
            SaveAddr = GetPropertyValueUnsignedS (GPIB_GDT_PR_ADDR, Pinless);
            UTL::GPIB.Talk(SaveAddr,
                       GetPropertyValueStringS (GPIB_GDT_PR_SEND_MESSAGE, Pinless));
            break;
            }
            
        case	GPIB_GDT_OP_LISTEN:
            {
            SaveAddr = GetPropertyValueUnsignedS (GPIB_GDT_PR_ADDR, Pinless);
            StringS tmpStr("");
            tmpStr = UTL::GPIB.Listen(SaveAddr, 255);
            SaveListen[SaveAddr] = tmpStr;
            SetPropertyValueStringS(GPIB_GDT_PR_RECV_MESSAGE, 0, -1, SaveListen[SaveAddr].c_str());
            break;
            }
            
        case	GPIB_GDT_OP_POLL:
            {
            SaveAddr = GetPropertyValueUnsignedS (GPIB_GDT_PR_ADDR, Pinless);
            UnsignedS status(0);
            
            status = UTL::GPIB.Poll(SaveAddr);
            SavePoll[SaveAddr] = status;
            SetPropertyValueBoolS(GPIB_GDT_PR_POLL_RESULT, 0, -1, (status == 1));
            break;
            }
            
        case	GPIB_GDT_OP_DEVICE_CLEAR:
            {
            SaveAddr = GetPropertyValueUnsignedS (GPIB_GDT_PR_ADDR, Pinless);
            UTL::GPIB.DeviceClear(SaveAddr);
            break;
            }
            
        case	GPIB_GDT_OP_CLEAR_ALL:
            {
            UTL::GPIB.DeviceClear();
            break;
            }
            
        case	GPIB_GDT_OP_TRIGGER:
            {
            SaveAddr = GetPropertyValueUnsignedS (GPIB_GDT_PR_ADDR, Pinless);
            UTL::GPIB.Trigger(SaveAddr);
            break;
            }
            
        case	GPIB_GDT_OP_INITIALIZE:
            {
            SaveAddr = GetPropertyValueUnsignedS (GPIB_GDT_PR_ADDR, Pinless);
            UTL::GPIB.Initialize(SaveAddr,
                              GetPropertyValueIntS (GPIB_GDT_PR_EOS_MODE, Pinless),
                              GetPropertyValueUnsignedS (GPIB_GDT_PR_EOS_CHAR, Pinless));
            break;
            }
            
        case	GPIB_GDT_OP_UNTALK_UNLISTEN:
            {
            UTL::GPIB.UntalkUnlisten();
            break;
            }
            
	}
    
    }




//-------------------------------------------------------------------------------------------------
// SYSTEM_GDT_Pinless_Instrument
//-------------------------------------------------------------------------------------------------

// Create the GDT properties.
// The enumerated lists are supposed to be loaded by the GDT infrastructure from the XML files when such a file is selected.
//
int SYSTEM_GDT_Pinless_Instrument::Initialize ()	
{
    // Create and register properties by specifying an ID, name, type, 
    // units, editable flag and optional tool tip and property check flags.
    //
#ifdef TRACE_SYSGDT
    printf( "\nSYSTEM_GDT_Pinless_Instrument::Initialize ()\n" );
#endif

    // ssbi sequence names  and  ABUS Connection  GDT Properties (combined table )
    RegisterProperty(SYS_GDT_PR_SEQ_NAMES_AND_ABUS_CONNECT_STATUS,  new UTL_GDT_PROPERTY("Sequence and Abus Table",   GDT_PROPERTY_TYPE_TABLE, NO_UNIT, READ_ONLY, "Sequence and Abus Table",   0));
    RegisterProperty(SYS_GDT_PR_SYNCREF_STATUS,                     new UTL_GDT_PROPERTY("SyncRef Table",             GDT_PROPERTY_TYPE_TABLE, NO_UNIT, READ_ONLY, "SyncRef Table",             0));

    // DUTBUS GDT Properties
    RegisterProperty(SYS_GDT_PR_DUTBUS_IO_BUS    ,    new UTL_GDT_PROPERTY("DUTBUS Instance",       GDT_PROPERTY_TYPE_UINT,  NO_UNIT, WRITEABLE, "DUT Bus Instance (0 thru 3)",     0));
    RegisterProperty(SYS_GDT_PR_DUTBUS_IO_ADDRESS,    new UTL_GDT_PROPERTY("DUTBUS Address",        GDT_PROPERTY_TYPE_UINT,  NO_UNIT, WRITEABLE, "DUT Bus Address (0 thru 15)",     0));
    RegisterProperty(SYS_GDT_PR_DUTBUS_IO_DATA   ,    new UTL_GDT_PROPERTY("DUTBUS Data",           GDT_PROPERTY_TYPE_UINT,  NO_UNIT, WRITEABLE, "DUT Bus Data (0 thru 255)",       0));
    RegisterProperty(SYS_GDT_PR_DUTBUS_IO_RESULT ,    new UTL_GDT_PROPERTY("DUTBUS Result",         GDT_PROPERTY_TYPE_UINT,  NO_UNIT, READ_ONLY, "DUT Bus Read",                    0));

    // DUTBUS GDT Operation
    RegisterOperation(SYS_GDT_OP_DUTBUS_IO_WRITE,     new UTL_GDT_OPERATION("DUTBUS Write"));
    RegisterOperation(SYS_GDT_OP_DUTBUS_IO_READ,      new UTL_GDT_OPERATION("DUTBUS Read"));

    // defined by each physical driver GDT instrument
    InitializeSpecific();		

    return 0;
}

void SYSTEM_GDT_Pinless_Instrument::InitializeSpecific(void)
{
  const	char	*xmlFile = "SYS_gdt.xml" ;
  const	char	*xmlSRFile = "SYNCREF_gdt.xml" ;
 // register the GDT panel for the system instrument
  RegisterPanel(SYSTEM_NAME, SYS_GDT_PANEL, new UTL_GDT_PANEL("GDT_SYSTEM_Link", xmlFile, "SYSTEM", GetHardwareType()));
  RegisterPanel(SYSTEM_NAME, SYS_GDT_PANEL_SECONDARY, new UTL_GDT_PANEL("GDT_SYSTEM_Link", xmlSRFile, "SYNCREF", GetHardwareType()));
  
  SRTable.numGdtTableRows = 0;
  SRTable.numGdtTableColumns = 0;
}

void SYSTEM_GDT_Pinless_Instrument::SetCellBgColor(EVD_GDTProperty* prop, int row, int col, int color)
{
    EVD_GDTPropertyData* p_PData = prop->get_property_data (0);
    GdtTableCell* pCell = p_PData->GetCell(row, col); 
    pCell->SetReadOnly(false);
    pCell->SetHeader(true);
    pCell->SetBackground(color);
}

void SYSTEM_GDT_Pinless_Instrument::ClearSyncRefTableInfo()
{
    int rows = SRTable.listRows.size();
    
    for(int r = 0; r < rows; r++)
    {
        SRRow* pRow = SRTable.listRows.at(r);
        
        int srcRows = pRow->listSrc.size();
        for(int s = 0; s < srcRows; s++) // s means src
        {
            GDTSyncRefPinInfo* pPinInfo = pRow->listSrc.at(s);
            
            pPinInfo->site.clear();
            pPinInfo->line.clear();
            
            delete pPinInfo;
        }
        
        int dstRows = pRow->listDst.size();
        for(int d = 0; d < dstRows; d++) // d means dst
        {
            GDTSyncRefPinInfo* pPinInfo = pRow->listDst.at(d);
            
            pPinInfo->site.clear();
            pPinInfo->line.clear();
            
            delete pPinInfo;
        }
        
        delete pRow;
    }
    
    SRTable.listRows.clear();
}

void SYSTEM_GDT_Pinless_Instrument::processSyncRefTableInfo()
{
    SRTable.numGdtTableRows = 0;
    SRTable.numGdtTableColumns = 0;

    int rows = SRTable.listRows.size();
    
    for(int r = 0; r < rows; r++)
    {
        SRRow* pRow = SRTable.listRows.at(r);
        
        pRow->valid = false;
        //SOURCE
        int numSrc = pRow->listSrc.size();
        int numDst = pRow->listDst.size();
        
        if( (numSrc > 0) || (numDst > 0) )
        {
            pRow->valid = true;
            SRTable.numGdtTableRows += 3; // 1 for Row Name, 1 for header (source | destinations), 1 for pin names
            
            if(numDst > 0)
            {
                if( SRTable.numGdtTableColumns < (numDst + 1) ) //+1 is column for Src
                    SRTable.numGdtTableColumns = (numDst + 1);
            }
            else // numSrc > 0
            {
                if( SRTable.numGdtTableColumns < (numSrc + 1) ) //+1 is column for Dst
                    SRTable.numGdtTableColumns = (numSrc + 1);
            }
        }
    }

}

bool SYSTEM_GDT_Pinless_Instrument::GetGDTSyncRefPinInfo(GDTSyncRefPinInfo* sri, const StringS syncref, PinM pin, bool source)
{
    sri->pintype = PinML(pin).GetBasicTypes();
    sri->strPinName = pin.GetName();
    
    std::string trigTypeStr = "";
    bool connected = false;
    
    bool isRFpin = false;
    //bool resource = false;
    bool pattern = false;
    
    
    switch (sri->pintype[0]) 
    {
        case PINTYPE_DIGITAL_PIN:
            {
                sri->strPinType = "DIGITAL";
                
                UTL_DRIVER* dig_driver = NULL;
                UTL_DRIVER_MANAGER* drvMgr = UTL_DRIVER_MANAGER::GetDriverManager();
                if (drvMgr != NULL) 
                {
                    //UTL_DRIVER_MESSAGE_DIGITAL_SYNCREF_STATUS().Send();
                    dig_driver = drvMgr->GetDriver("digital");
                    
                    if (dig_driver != NULL)
                    {
                        UTL_DRIVER_MESSAGE_DIGITAL_SYNCREF_STATUS message;
                        message.syncref = syncref;
                        message.TriggerPin = pin.GetName();
                        dig_driver->ReceiveMessage( (UTL_DRIVER_MESSAGE&) message );
                        if (message.TriggerMode == -1) 
                        {
                            // The Sync Reference is not connected to digital pins.
                        } 
                        else 
                        {
                            connected = true;
                            
                            if(message.TriggerMode == DIGITAL_TRIGGER_EDGE)
                                trigTypeStr = "Edge";
                            else if(message.TriggerMode == DIGITAL_TRIGGER_PULSE)
                                trigTypeStr = "Pulse";
                            else if(message.TriggerMode == DIGITAL_TRIGGER_LATCH)
                                trigTypeStr = "Latch";
                            else
                                trigTypeStr = "??? type";
                            
                            sri->strTriggerType = trigTypeStr;
                        }      
                    }
                }
            }
            break;
        case PINTYPE_RF_PIN:
            {
                isRFpin = true;
                sri->strPinType = "RF";
                
                PinM rfawg_i_1 = pin.GetName()+"_AWG_I_1";
                PinM rfawg_i_2 = pin.GetName()+"_AWG_I_2";
                PinM rfawg_q_1; // = pin.GetName()+"_AWG_Q_1"; Q not used currently
                PinM rfawg_q_2; // = pin.GetName()+"_AWG_Q_2"; Q not used currently
                PinM rfdig   = pin.GetName()+"_DIG";
                
                if (rfawg_i_1.Valid() || rfawg_i_2.Valid() || rfawg_q_1.Valid() || rfawg_q_2.Valid()) {
//+                     cout << "\tRF Source" << endl;
                }
                if (rfdig.Valid()) {
//+                     cout << "\tRF Measure" << endl;
                }
                
                if (rfawg_i_1.Valid()) {
                    pin = rfawg_i_1;
                }
                else if (rfawg_i_2.Valid()) {
                    pin = rfawg_i_2;
                }
                else if (rfawg_q_1.Valid()) {
                    pin = rfawg_q_1;
                }
                else if (rfawg_q_2.Valid()) {
                    pin = rfawg_q_2;
                }
                else if (rfdig.Valid()) {
                    pin = rfdig;
                }
                else
                    break;
            }
            //break;  //DO NOT BREAK, just continue with DSP
        case PINTYPE_DSP_PIN:
            {
                if(!isRFpin)
                    sri->strPinType = "DSP";
                UTL_PROPERTY_MANAGER *dspPM = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(DSP_NAME);
                if (dspPM != NULL)
                {
                    for (int Type = DSP_TRIGGER_START; Type < DSP_TRIGGER_NONE; Type++) 
                    {
                        ConnectStateM1D	connectStatus(1);
                        StringM1D		used_syncrefM1D(1);

                        if (Type == DSP_TRIGGER_START){ trigTypeStr = "Start";
                            dspPM->GetProperty(UTL_DSP_PR_TRIGGER_STATUS_START, pin, connectStatus); 
                            dspPM->GetProperty(UTL_DSP_PR_TRIGGER_SYNCREF_START, pin, used_syncrefM1D);
                        }
                        else if (Type == DSP_TRIGGER_STEP){ trigTypeStr = "Step";
                            dspPM->GetProperty(UTL_DSP_PR_TRIGGER_STATUS_STEP, pin, connectStatus); 
                            dspPM->GetProperty(UTL_DSP_PR_TRIGGER_SYNCREF_STEP, pin, used_syncrefM1D);
                        }
                        else if (Type == DSP_TRIGGER_STOP){ trigTypeStr = "Stop";
                            dspPM->GetProperty(UTL_DSP_PR_TRIGGER_STATUS_STOP, pin, connectStatus); 
                            dspPM->GetProperty(UTL_DSP_PR_TRIGGER_SYNCREF_STOP, pin, used_syncrefM1D);
                        }
                        else if (Type == DSP_TRIGGER_LOOP){ trigTypeStr = "Loop";
                            dspPM->GetProperty(UTL_DSP_PR_TRIGGER_STATUS_LOOP, pin, connectStatus); 
                            dspPM->GetProperty(UTL_DSP_PR_TRIGGER_SYNCREF_LOOP, pin, used_syncrefM1D);
                        }
                        else if (Type == DSP_TRIGGER_NEXT){ trigTypeStr = "Next";
                            dspPM->GetProperty(UTL_DSP_PR_TRIGGER_STATUS_NEXT, pin, connectStatus); 
                            dspPM->GetProperty(UTL_DSP_PR_TRIGGER_SYNCREF_NEXT, pin, used_syncrefM1D);
                        }
                        else if (Type == DSP_TRIGGER_GATE){  trigTypeStr = "Gate";
                            dspPM->GetProperty(UTL_DSP_PR_TRIGGER_STATUS_GATE, pin, connectStatus); 
                            dspPM->GetProperty(UTL_DSP_PR_TRIGGER_SYNCREF_GATE, pin, used_syncrefM1D);
                        }
                        else if (Type == DSP_TRIGGER_MARKER_1){ trigTypeStr = "Marker1";
                            dspPM->GetProperty(UTL_DSP_PR_TRIGGER_STATUS_MARKER_1, pin, connectStatus); 
                            dspPM->GetProperty(UTL_DSP_PR_TRIGGER_SYNCREF_MARKER_1, pin, used_syncrefM1D);
                        }
                        else if (Type == DSP_TRIGGER_MARKER_2){ trigTypeStr = "Marker2";
                            dspPM->GetProperty(UTL_DSP_PR_TRIGGER_STATUS_MARKER_2, pin, connectStatus); 
                            dspPM->GetProperty(UTL_DSP_PR_TRIGGER_SYNCREF_MARKER_2, pin, used_syncrefM1D);
                        }
                        else trigTypeStr = "??? type";
                        
                        StringM used_syncrefM = used_syncrefM1D[0];
                        StringS used_syncref = used_syncrefM[ActiveSites.Begin().GetValue()];
                        if ((used_syncref == syncref) && (connectStatus[0] == CONNECT_ON))
                        {
                            sri->strTriggerType = trigTypeStr;
                            connected = true;
                            break; //for loop
                        }                    
                    }
                }
            }
            break;
        case PINTYPE_VI_PIN:
            {
                sri->strPinType = "VI";
                UTL_PROPERTY_MANAGER *viPM = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(VI_NAME);
                if (viPM != NULL)
                {
                    if(source)
                    {
                        for (int Type = VI_TRIGGER_START; Type <= VI_TRIGGER_GATE; Type++) 
                        {
                            ConnectStateM1D returnValue (1);
                            StringM1D		syncRefM1D(1, "");
                            
                            if (Type == VI_TRIGGER_START){ trigTypeStr = "Start";
                                viPM->GetProperty(VI_PR_SOURCE_TRIGGER_STATUS_START, pin, returnValue); 
                                viPM->GetProperty(VI_PR_SOURCE_TRIGGER_SYNCREF_START, pin, syncRefM1D);}
                            else if (Type == VI_TRIGGER_STEP){ trigTypeStr = "Step";
                                viPM->GetProperty(VI_PR_SOURCE_TRIGGER_STATUS_STEP, pin, returnValue); 
                                viPM->GetProperty(VI_PR_SOURCE_TRIGGER_SYNCREF_STEP, pin, syncRefM1D);}
                            else if (Type == VI_TRIGGER_GATE){ trigTypeStr = "Gate";
                                viPM->GetProperty(VI_PR_SOURCE_TRIGGER_STATUS_GATE, pin, returnValue); 
                                viPM->GetProperty(VI_PR_SOURCE_TRIGGER_SYNCREF_GATE, pin, syncRefM1D);}
                            else trigTypeStr = "??? type";
 
                            StringS1D syncRefS1D;
                            for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) {
                                const SITE site(*siteItr);
                                syncRefS1D = syncRefM1D[site];
                                break;
                            }

                            StringS used_syncref = syncRefS1D[0];
                            
                            if ((used_syncref == syncref) && (returnValue[0] == CONNECT_ON))
                            {
                                sri->strTriggerType = trigTypeStr;
                                connected = true;
                                break; //for loop
                            }                    
                        }
                    }
                    else //destination
                    {
                        for (int Type = VI_TRIGGER_START; Type < VI_TRIGGER_GATE; Type++) 
                        {
                            ConnectStateM1D returnValue (1);
                            StringM1D		syncRefM1D(1, "");
                            
                            if (Type == VI_TRIGGER_START){ trigTypeStr = "Start";
                                viPM->GetProperty(VI_PR_MEASURE_TRIGGER_STATUS_START, pin, returnValue); 
                                viPM->GetProperty(VI_PR_MEASURE_TRIGGER_SYNCREF_START, pin, syncRefM1D);}
                            else if (Type == VI_TRIGGER_STEP){ trigTypeStr = "Step";
                                viPM->GetProperty(VI_PR_MEASURE_TRIGGER_STATUS_STEP, pin, returnValue); 
                                viPM->GetProperty(VI_PR_MEASURE_TRIGGER_SYNCREF_STEP, pin, syncRefM1D);}
                            else trigTypeStr = "??? type";

                            StringS1D syncRefS1D;
                            for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) {
                                const SITE site(*siteItr);
                                syncRefS1D = syncRefM1D[site];
                                break;
                            }

                            StringS used_syncref = syncRefS1D[0];
                            
                            if ((used_syncref == syncref) && (returnValue[0] == CONNECT_ON))
                            {
                                sri->strTriggerType = trigTypeStr;
                                connected = true;
                                break; //for loop
                            }                    
                        }
                    }
                }
            }
            break;
        case PINTYPE_TMU_PIN:
            {
                sri->strPinType = "TMU";
                UTL_PROPERTY_MANAGER *tmuPM = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(TMU_NAME);
                if (tmuPM != NULL)
                {
                    StringM1D syncRefM1D (1, "");
                    tmuPM->GetProperty(TMU_PR_TRIGGER_SYNC, (const PinML) pin, syncRefM1D);
                    
                    StringS1D syncRefS1D;
                    for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr)
                    {
                        const SITE site(*siteItr);
                        syncRefS1D = syncRefM1D[site];
                        break;
                    }
                    
                    StringS syncrefName = syncRefS1D[0];
                    if(syncrefName == syncref)
                    {
                        connected = true;
                        break; //for loop
                    }
                }
            }
            break;
            case PINTYPE_SERDES_PIN:
            {
                sri->strPinType = "SERDES";
                UTL_PROPERTY_MANAGER *serdesPM = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(SERDES_NAME);
                if (serdesPM != NULL)
                {
                    ConnectStateM1D returnValue (1);
                    StringM1D		used_syncrefM1D(1);
                    serdesPM->GetProperty(UTL_SERDES_PR_TRIGGER_STATUS, (const PinML) pin, returnValue);
                    
                    if(returnValue[0] == CONNECT_ON)
                    {
                        serdesPM->GetProperty(UTL_SERDES_PR_TRIGGER_SYNCREF, (const PinML) pin, used_syncrefM1D);
                        
                        StringS1D syncRefS1D;
                        for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) {
                            const SITE site(*siteItr);
                            syncRefS1D = used_syncrefM1D[site];
                            break;
                        }
                        StringS syncrefName = syncRefS1D[0];
                        if(syncrefName == syncref)
                        {
                            sri->strTriggerType = "";
                            connected = true;
                        }
                    } 
                }
            }
            break;
            case PINTYPE_RESOURCE_PIN:
            {
                //resource = true;
                sri->strPinType = "RESOURCE";
                ConnectStateM connectStatus_CPU      = SYS.GetTriggerConnectState (pin,  SYNC_REF_SOURCE_CPU);
                ConnectStateM connectStatus_SEQUENCE = SYS.GetTriggerConnectState (pin, SYNC_REF_SOURCE_SEQUENCE);
                if(connectStatus_CPU == CONNECT_ON)
                {
                    StringS syncrefName = SYS.GetTriggerSyncRef (pin,  SYNC_REF_SOURCE_CPU);
                    if(syncrefName == syncref)
                    {
                        connected = true;
                        sri->strTriggerType = "CPU";
                    }
                }
                else if(connectStatus_SEQUENCE == CONNECT_ON)
                {
                    StringS syncrefName = SYS.GetTriggerSyncRef (pin,  SYNC_REF_SOURCE_SEQUENCE);
                    if(syncrefName == syncref)
                    {
                        connected = true;
                        sri->strTriggerType = "SEQUENCE";
                    }
                }
            }
            break;

        case PINTYPE_NULL_PIN:
        case PINTYPE_GROUND_PIN:
        case PINTYPE_CBIT_PIN:
        default: break;
    }
    
    //int nums = EV_CURTP->GetActiveSites().GetMaxSite(); //always returns 1
    
//+     Loadboard *lb = (Loadboard*)EV_CURTP->GetActiveLoadboard();
//+     if (lb )
//+         int maxsites = lb->GetMaxSite();
    ev_SiteInfo viewableSites = EV_CURTP->GetViewableSites();
    ev_SiteIterator viewableSitesIter(viewableSites);
    if(connected)
    {
        if(source)
        {
            IntM1D Lines(1);
            IntM1D Crates(1);
            
            if(UTL_GetSyncRefGDTLine(syncref, pin, Crates, Lines))
            {
//+                 cout << syncref << endl;
//+                 cout << "SRC  pin = " << pin.GetName() << endl;
                
                for (ev_SiteNumber sn = viewableSitesIter.Start(); !viewableSitesIter.Done(); sn = viewableSitesIter.Next())
                {
                    int ln = Lines[SITE(sn)][0];
                    int crate = Crates[SITE(sn)][0];                    
                    sri->site.push_back(sn);
                    sri->line.push_back(ln);
                    sri->crate.push_back(crate);
                    
//+                     cout << "        site " << sn << "    line " << ln << endl;
                }
            }
        }
        else
        {
            IntM1D Lines(1);
            IntM1D Crates(1);
            if(UTL_GetSyncRefGDTLine(syncref, pin, Crates, Lines))
            {
//+                 cout << syncref << endl;
//+                 cout << "DST  pin = " << pin.GetName() << endl;
                for (ev_SiteNumber sn = viewableSitesIter.Start(); !viewableSitesIter.Done(); sn = viewableSitesIter.Next())
                {
                    int ln = Lines[SITE(sn)][0];
                    int crate = Crates[SITE(sn)][0];                    
                    sri->site.push_back(sn);
                    sri->line.push_back(ln);
                    sri->crate.push_back(crate);
                    
//+                     cout << "        site " << sn << "    line " << ln << endl;
                }
            }
            else
            {
                for (ev_SiteNumber sn = viewableSitesIter.Start(); !viewableSitesIter.Done(); sn = viewableSitesIter.Next())
                {
                    int ln = -1;
                    int crate = -1;
                    sri->site.push_back(sn);
                    sri->line.push_back(ln);
                    sri->crate.push_back(crate);
                }
            }
        }
    }
    return connected;
}

// Pass the instrument state to the GDT properties.  The PinML that the GDT passes is created at run time out of the 
// channels it is interested in. They are typically stored in the first active site, but we do not want to impose such 
// a limitation. There is a service that can create such a PinML out of an array of tester resources. The pin and data 
// iterators used by the driver infrastructure know how to handle such PinMLs. All pin-based instrument Get APIs return 
// M1D types and the GDT property Set APIs should accept PinML and M1D types or single-site types along with a pin index 
// and a site. The latter can be used also for non-pin-based instruments. Note that such a call will be made for each 
// hardware type of the pins of interest. This is because each hardware type may imply a different set of properties to get.
// The GDT infrastructure must provide a way for this code to find out if a given property is applicable to the hardware type 
// and its XML respectively and only then the corresponding instrument APIs should be called.
//
void SYSTEM_GDT_Pinless_Instrument::GetProperties (const PinML& pins)
{
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@ SYNC REF 

    ClearSyncRefTableInfo();
    EVD_GDTProperty *SyncRefTable = get_property ("SyncRef Table");
    
    if (SyncRefTable)
    {
        //ZapAllRows -----------
        //int rnun = SyncRefTable->num_property_table_rows(0);
        int rnun = SRTable.numGdtTableRows;
        int cnun = SRTable.numGdtTableColumns;
        for (int rn = 0; rn < rnun; ++rn)
        {
            for (int columnIndex = 0; columnIndex < cnun; ++columnIndex) //set Sequence Header names
            {
                SyncRefTable->change_property_tableall(0, "", 0/*attribute[rowIndex]*/, rn, columnIndex);
                
                EVD_GDTPropertyData* p_PData = SyncRefTable->get_property_data (0); //this should be after "change_property_tableall"
                GdtTableCell* pCell = p_PData->GetCell(rn, columnIndex);
                pCell->Zap();
                pCell->SetReadOnly(true);
            }
        }
        SRTable.numGdtTableRows = 0;
        //SRTable.numGdtTableColumns = 0;

        //----------------------
    }
    
    StringS syncref;
    bool displayInfo = false;
    int maxrow = 0;
    
    SyncTable table = RunTime.GetActiveSyncTable();
    if (!table.Valid()) 
    {
        //cout << "No active SyncTable in this flow node."  << endl;
    }
    else
    {
        //cout << "Active SyncTable found."  << endl;
        //displayInfo = true;
        
        maxrow = table.GetNumberOfRows();
        if (maxrow == 0) 
        {
            //cout << "No rows in this SyncTable."  << endl;
        }
        else
        {
            //cout << "Rows in this SyncTable found."  << endl;
            displayInfo = true;
        }
    }
//Collect SyncRef information    
    if(displayInfo)
    {
        SitePusher sp; // Ctor sets ActiveSites to Loaded sites. Dtor restores
        StringS srTableName = table.GetName();
        //@@@@@@@@@
        SRTable.Name = srTableName;
        //@@@@@@@@@
        StringS srRowName;
        for (int row = 0; row < maxrow; row++) 
        {
            SyncTableRowInfo rowInfo = table.GetRowInfo(row);
            srRowName = rowInfo.SyncRefName;
            //@@@@@@@@@
            SRRow* pSyncRefRow = new SRRow;
            pSyncRefRow->Name = srRowName;
            SRTable.listRows.push_back(pSyncRefRow);
            //@@@@@@@@@
            
            //SOURCE
            if (rowInfo.Type == SYNC_REF_PIN) 
            {
                PinM pin = rowInfo.SourcePin[0];
                GDTSyncRefPinInfo* sri = new GDTSyncRefPinInfo;
                sri->pattern = false;
                if(GetGDTSyncRefPinInfo(sri, srRowName, pin, true)) //if connected
                {
                    //@@@@@@@@@
                    pSyncRefRow->listSrc.push_back(sri);
                    //@@@@@@@@@
                }
                else
                    delete sri;
                    //cout << "\t\t\tpin:      " << sri->strPinName << "     trigger: " << sri->strTriggerType << endl;
            }
            else if (rowInfo.Type == SYNC_REF_PATTERN) 
            {
                bool connected = true;
                GDTSyncRefPinInfo* sri = new GDTSyncRefPinInfo;
                sri->pattern = true;
                sri->globalFlag = rowInfo.GlobalFlag;
                //@@@@@@@@@
                
//+                 cout << srRowName << endl;
//+                 cout << "SRC PATTERN" << endl;
              
                ev_SiteInfo viewableSites = EV_CURTP->GetViewableSites();
                ev_SiteIterator viewableSitesIter(viewableSites);
                for (ev_SiteNumber sn = viewableSitesIter.Start(); !viewableSitesIter.Done(); sn = viewableSitesIter.Next())
                {
                    IntS patTrigLine;
                    IntS crate;
                    UTL_GetSyncRefGDTSourceLineForPatternTrigger(srRowName, (SITE)(sn), crate, patTrigLine);
                    int ln = patTrigLine;
                    if(ln < 0)
                    {
                        connected = false;
                        break;
                    }
//+                     cout << "        site " << SITE_1 + ss << "    line " << ln << endl;
                    sri->site.push_back(sn);
                    sri->line.push_back(ln);
                    sri->crate.push_back(crate);
                }
                
                if(connected)
                    pSyncRefRow->listSrc.push_back(sri);
                else
                    delete sri;
                //@@@@@@@@@

            }
            else if (rowInfo.Type== SYNC_REF_NO_CONNECT) 
            {
//+                 cout << "\t\t\tSet to no connect" << endl;
            }
            else 
            {
//+                 cout << "\t\t\tInvalid sync type" << endl;
            }
            
            //DESTINATIONS
            if ((rowInfo.Type == SYNC_REF_PIN) || (rowInfo.Type == SYNC_REF_PATTERN)) 
            {
                //cout << "\t\tDestinations:" << endl;
                if (rowInfo.DestinationPins.Valid()) 
                {
                    //cout << rowInfo.DestinationPins;
                } 
                else 
                {
                    //cout << "not specified";
                }
                //cout << endl;
                // destination
                PinML pins = rowInfo.DestinationPins;
                
                //----------
                //utl_IPinML ipins = UTL_GetInternalPinML(pins);
                //utl_HWAttr alltypes = ipins.GetAllTypes();
                //alltypes.DisableInvalidPins();		// Remove NULL_PIN type
                //----------
                
                int i = 0;
                for (PinMLIter p = pins.Begin(); !p.End(); ++p) 
                {
                    PinM pin = *p;
                    GDTSyncRefPinInfo* sri = new GDTSyncRefPinInfo;
                    sri->pattern = false;
                    if(GetGDTSyncRefPinInfo(sri, srRowName, pin, false))
                    {
                        //@@@@@@@@@
                        pSyncRefRow->listDst.push_back(sri);
                        //@@@@@@@@@
                        //cout << "\t\t\tpin:      " << sri->strPinName << "     trigger: " << sri->strTriggerType << endl;
                    }
                    else
                        delete sri;
                }
            }
        }
        
//display SYNC REF state in GDT Table       
        EVD_GDTProperty *SyncRefTable = get_property ("SyncRef Table");
        
        if (SyncRefTable)
        {
            ////PrintSyncRefTableInfo();
            processSyncRefTableInfo();
            
            int rows = SRTable.listRows.size();
            
            std::string tmpstr;
            int rowIndex = 0;
            int colIndex = 0;
            bool firstSRRow = true;
            
            for(int r = 0; r < rows; r++)
            {
                SRRow* pRow = SRTable.listRows.at(r);
                
                if(!pRow->valid)
                    continue;
                
                if(!firstSRRow) // add blank line dividing SyncRef Rows
                {
                    tmpstr = "";
                    
                    for (int colIndex = 0; colIndex < SRTable.numGdtTableColumns; colIndex++)
                    {
                        SyncRefTable->change_property_tableall(0, tmpstr.c_str(), GDT_TCELL_READONLY, rowIndex, colIndex);
                    }
                    rowIndex++;
                    
                }
                else
                    firstSRRow = false;
                
                //----------------------
                //SyncRef row name
                for (int colIndex = 0; colIndex < SRTable.numGdtTableColumns; colIndex++)
                {
                    if(colIndex == 0)
                    {
                        tmpstr = pRow->Name;  
                    }
                    else
                    {
                        tmpstr = "";           
                    }
                    SyncRefTable->change_property_tableall(0, tmpstr.c_str(), 0, rowIndex, colIndex);
                    SetCellBgColor(SyncRefTable, rowIndex, colIndex, 2); //yellow  //this should be after "change_property_tableall"
                }
                rowIndex++;
                
                //SyncRef Source | Destinations
                for (int colIndex = 0; colIndex < SRTable.numGdtTableColumns; colIndex++)
                {
                    if(colIndex == 0)
                    {
                        tmpstr = "Source";  
                    }
                    else if(colIndex == 1)
                    {
                        tmpstr = "Destinations";           
                    }
                    else
                    {
                        tmpstr = "";           
                    }
                    SyncRefTable->change_property_tableall(0, tmpstr.c_str(), GDT_TCELL_READONLY, rowIndex, colIndex);
                }
                rowIndex++;
                
                //SyncRef Source | Destinations
                int numSrc = pRow->listSrc.size();
                int numDst = pRow->listDst.size();
                for (int colIndex = 0; colIndex < SRTable.numGdtTableColumns; colIndex++)
                {
                    if(colIndex == 0)
                    {
                        if(numSrc > 0)
                        {
                            if(pRow->listSrc.at(0)->pattern)
                                tmpstr = "Pattern"; 
                            else
                                tmpstr = pRow->listSrc.at(0)->strPinName; 
                        }
                        else
                            tmpstr = "";           
                    }
                    else
                    {
                        tmpstr = "";
                        if(numDst > 0)
                        {
                            if(numDst >= colIndex)
                                tmpstr = pRow->listDst.at(colIndex - 1)->strPinName; 
                        }
                    }
                    SyncRefTable->change_property_tableall(0, tmpstr.c_str(), 0, rowIndex, colIndex);
                    SetCellBgColor(SyncRefTable, rowIndex, colIndex, 0); //white  //this should be after "change_property_tableall"
                }
                rowIndex++;
                
                GDTSyncRefPinInfo* sri; 
                int idx = 0;
                int nums = EV_CURTP->GetViewableSites().NumberOfSites();
                for (int ss = 0; ss < nums; ss++)
                {

                    for (int colIndex = 0; colIndex < SRTable.numGdtTableColumns; colIndex++)
                    {
                        if(colIndex == 0)
                        {
                            if(numSrc > 0)
                            {
                                sri = pRow->listSrc.at(0);
                                if(sri->pattern)
                                {
                                    //tmpstr = "Pattern";
                                    tmpstr = sri->globalFlag ? " Global Flag " : " ";
                                    std::ostringstream s;
                                    s << "Site " << sri->site.at(idx) << tmpstr;
                                    int crate = sri->crate.at(idx);
                                    if (crate != -1)
                                        s << "crate " << crate << " ";
                                    s << "line " << sri->line.at(idx); 
                                    tmpstr = s.str();
                                }
                                else
                                {
                                    //tmpstr = sri->strPinName; 
                                    tmpstr = sri->strTriggerType;
                                    std::ostringstream s;
                                    s << "Site " << sri->site.at(idx) << " " << tmpstr;
                                    int crate = sri->crate.at(idx);
                                    if (crate != -1)
                                        s << " crate " << crate;
                                    s << " line " << sri->line.at(idx);
                                    tmpstr = s.str();
                                }
                            }
                            else
                                tmpstr = "";           
                        }
                        else
                        {
                            tmpstr = "";
                            if(numDst > 0)
                            {
                                if(numDst >= colIndex)
                                {
                                    sri = pRow->listDst.at(colIndex - 1);
                                    tmpstr = sri->strTriggerType;
                                    std::ostringstream s;
                                    s << "Site " << sri->site.at(idx) << " " << tmpstr;
                                    int crate = sri->crate.at(idx);
                                    if (crate != -1)
                                        s << " crate " << crate;
                                    s << " line " << sri->line.at(idx);
                                    tmpstr = s.str();
                                }
                            }
                        }
                        SyncRefTable->change_property_tableall(0, tmpstr.c_str(), 0, rowIndex, colIndex);
                        SetCellBgColor(SyncRefTable, rowIndex, colIndex, 6); //cian  //this should be after "change_property_tableall"
                    }
                    idx++;
                    rowIndex++;
                }
                //----------------------
                
            } //for(row)
            ClearSyncRefTableInfo();
            SRTable.numGdtTableRows = rowIndex;
        }
    }
    
        
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@ END of SYNC REF       
        
   
#ifdef TRACE_SYSGDT
    printf( "TRACE[SYS_GDT] => SYSTEM_GDT_Pinless_Instrument::GetProperties() : Pins = " );
    pins.Print();
#endif

    UTL_SYS_CONNECTION_MANAGER* conn_mgr = UTL_SYS_CONNECTION_MANAGER::GetInstance();

#ifdef TRACE_SYSGDT
    int usage = 0;
    printf ("==============================================\n");
    usage = conn_mgr->GetBusUsage(UTL_SYS_BUS_SYSTEM_ABUS);
    printf ("System bus = 0x%0X\n",usage); 
    usage = conn_mgr->GetBusUsage(UTL_SYS_BUS_CAGE0_ABUS);
    printf ("Cage 0 bus = 0x%0X\n",usage); 
    usage = conn_mgr->GetBusUsage(UTL_SYS_BUS_CAGE1_ABUS);
    printf ("Cage 1 bus = 0x%0X\n",usage); 
    usage = conn_mgr->GetBusUsage(UTL_SYS_BUS_CAGE2_ABUS);
    printf ("Cage 2 bus = 0x%0X\n",usage); 
    usage = conn_mgr->GetBusUsage(UTL_SYS_BUS_CAGE3_ABUS);
    printf ("Cage 3 bus = 0x%0X\n",usage); 
    printf ("==============================================\n");

    conn_mgr->DumpConnection(-1);
#endif

    int                colIndex   = 0;
    int                rowIndex   = 0; 


    /////////////////////////////////////////////////////////////////////////////////////////////
    //////////////////////////begin sequence names and abus connect status combined table ///////
    /////////////////////////////////////////////////////////////////////////////////////////////

    EVD_GDTProperty *SeqAndAbusTable = get_property ("Sequence and Abus Table");

    if (SeqAndAbusTable)
    {
        //ZapAllRows -----------
        int rnun = SeqAndAbusTable->num_property_table_rows(0);

        for (int rn = 0; rn < rnun; ++rn)
        {
            for (int columnIndex = 0; columnIndex < SYS_CONNECTION_COLUMN; ++columnIndex) //set Sequence Header names
            {
                SeqAndAbusTable->change_property_tableall(0, "", 0/*attribute[rowIndex]*/, rn, columnIndex);
                
                EVD_GDTPropertyData* p_PData = SeqAndAbusTable->get_property_data (0); //this should be after "change_property_tableall"
                GdtTableCell* pCell = p_PData->GetCell(rn, columnIndex);
                pCell->Zap();
                pCell->SetReadOnly(true);
            }
        }
        //----------------------
        
        // reset indexes for the new table
        colIndex   = 0;
        rowIndex   = 0; 
        std::string tmpstr;
        
        StringS1D seqNames = SEQ.GetSequenceNames();
        int sequenceCount = seqNames.GetSize();
        int seqIdx = 0;
        int connectionCount = conn_mgr->GetConnectionNum();
        int conIdx = 0;
        
        // This number doesn't include all connection counts
        int tableRowsNum = sequenceCount + 0/*connectionCount*/ + 2/*table names*/ + 2/*column headers*/ + 1/*blank row between tables*/;

        //    setup table with at 2 columns
        for (rowIndex = 0; rowIndex < tableRowsNum; rowIndex++)
        {
            for (colIndex = 0; colIndex < SYS_CONNECTION_COLUMN; colIndex++)
            {
                //Table Name
                if (rowIndex == 0)
                {
                    switch(colIndex)
                    {
                        case 0:  
                            tmpstr = "Sequences";  
                            SeqAndAbusTable->change_property_tableall(0, tmpstr.c_str(), 0, rowIndex, colIndex);
                            SetCellBgColor(SeqAndAbusTable, rowIndex, colIndex, 2); //yellow  //this should be after "change_property_tableall"
                            break;
                        default: 
                            tmpstr = "";           
                            SeqAndAbusTable->change_property_tableall(0, tmpstr.c_str(), GDT_TCELL_READONLY, rowIndex, colIndex);
                            break;
                    }
                }
                //Column header
                else if (rowIndex == 1)
                {
                    switch(colIndex)
                    {
                        case 0:  tmpstr = "Name";       break;
#if 0
                        case 1:  tmpstr = "Size";       break; // TODO : is the sequence size available?  if so, display it as second column
#endif
                        default: tmpstr = "";           break;
                    }
                    SeqAndAbusTable->change_property_tableall(0, tmpstr.c_str(), GDT_TCELL_READONLY, rowIndex, colIndex);
                }
                //Data
                else if ( (rowIndex > 1) && (rowIndex < (sequenceCount + 2)) )
                {
                    GdtTableCell* pCell;
                    switch(colIndex)
                    {
                        case 0:  
                            SeqAndAbusTable->change_property_tableall(0, (const char*)seqNames[seqIdx], 0, rowIndex, colIndex);
                            SetCellBgColor(SeqAndAbusTable, rowIndex, colIndex, 0); //white  //this should be after "change_property_tableall"
                            seqIdx++;
                            break;
                        default: 
                            SeqAndAbusTable->change_property_tableall(0, "", GDT_TCELL_READONLY, rowIndex, colIndex);
                            break;
                    }
                }
                //----------------------------------
                //Blank
                else if (rowIndex == (sequenceCount + 2) )
                {
                    SeqAndAbusTable->change_property_tableall(0, "", GDT_TCELL_READONLY, rowIndex, colIndex);
                }
                //Table Name
                else if (rowIndex == (sequenceCount + 3))
                {
                    switch(colIndex)
                    {
                        case 0:  tmpstr = "BUS Connections";  break;
                        default: tmpstr = "";           break;
                    }
                    SeqAndAbusTable->change_property_tableall(0, tmpstr.c_str(), 0, rowIndex, colIndex);
                    SetCellBgColor(SeqAndAbusTable, rowIndex, colIndex, 2); //yellow  //this should be after "change_property_tableall"
                }
                //Column headers
                else if (rowIndex == (sequenceCount + 4))
                {
                    switch(colIndex)
                    {
                        case 0:  tmpstr = "Pin1";        break;
                        case 1:  tmpstr = "Path1";       break;
                        case 2:  tmpstr = "Mode1";       break;
                        case 3:  tmpstr = "Pin2";        break;
                        case 4:  tmpstr = "Path2";       break;
                        case 5:  tmpstr = "Mode2";       break;
                        case 6:  tmpstr = "RefPin";      break;
                        default: tmpstr = "";           break;
                    }
                    SeqAndAbusTable->change_property_tableall(0, tmpstr.c_str(), GDT_TCELL_READONLY, rowIndex, colIndex);
                }
            }
        }

        // Draw Connection Data
        for (conIdx = 0; conIdx < connectionCount; conIdx++)
        {
            colIndex = 0;

            UTL_SYS_CONNECTION connection = conn_mgr->GetConnection(conIdx);
            utl_IPinMLIter piter1, piter2, pinref1iter, pinref2iter;
            PinML dig_pins1 = connection.GetPin1();
            PinML dig_pins2 = connection.GetPin2();
            PinML dig_refpins1 = connection.GetRefPin1();
            PinML dig_refpins2 = connection.GetRefPin2();

            utl_IPinML ipins1(UTL_GetInternalPinML(connection.GetPin1())); 
            utl_IPinML ipins2(UTL_GetInternalPinML(connection.GetPin2())); 
            utl_IPinML ipinsref1(UTL_GetInternalPinML(connection.GetRefPin1())); 
            utl_IPinML ipinsref2(UTL_GetInternalPinML(connection.GetRefPin2())); 
            // 20240502, For now, SYSTEM_PR_CONNECT_PIN_SETUP_PHX::Write only supports 1 Pin vs 1 Pin connection, so actually no pinIter would be looped
            // In the future, if this issue is fixed (eg. support PinML vs PinML), this pinIter loop condition should be reorganized.
            for (piter1 = ipins1.Begin(), piter2 = ipins2.Begin(), pinref1iter = ipinsref1.Begin(), pinref2iter = ipinsref2.Begin(); !(piter1.End() || piter2.End()); piter1++, piter2++)
            {
                int   pin_index1 = (*piter1).GetPinIndex();
                StringS pin1Name = dig_pins1[pin_index1].GetName();
                int   pin_index2 = (*piter2).GetPinIndex();
                StringS pin2Name = dig_pins2[pin_index2].GetName();
                StringS prefName("");
                // 20240502, Under current conditions for SYS.Connect, only either refPin1 or refPin2 has valid name.
                if (!pinref1iter.End()) {
                    int   pin_ref1idx = (*pinref1iter).GetPinIndex();
                    prefName = dig_refpins1[pin_ref1idx].GetName();
                    pinref1iter++;
                }
                else if (!pinref2iter.End()) {
                    int   pin_ref2idx = (*pinref2iter).GetPinIndex();
                    prefName = dig_refpins2[pin_ref2idx].GetName();
                    pinref2iter++;
                }
                
                // pin Names
                SeqAndAbusTable->change_property_tableall(0, pin1Name, 0, rowIndex, colIndex  );
                SetCellBgColor(SeqAndAbusTable, rowIndex, colIndex, 0); //white  //this should be after "change_property_tableall"
                
                SeqAndAbusTable->change_property_tableall(0, pin2Name, 0, rowIndex, colIndex+3);
                SetCellBgColor(SeqAndAbusTable, rowIndex, colIndex+3, 0); //white  //this should be after "change_property_tableall"
                
                if(prefName != "") {
                    SeqAndAbusTable->change_property_tableall(0, prefName, 0, rowIndex, colIndex+6);
                    SetCellBgColor(SeqAndAbusTable, rowIndex, colIndex+6, 0); //white  //this should be after "change_property_tableall"
                }
                else {
                    SeqAndAbusTable->change_property_tableall(0, "", GDT_TCELL_READONLY, rowIndex, colIndex+6);
                }

                // connection Path
                StringS1D   connectionPath(SYS_PATH_LAST) ;
                connectionPath[ 0] = "SYS_PATH_INSTRUMENT";
                connectionPath[ 1] = "SYS_PATH_DUT";
                connectionPath[ 2] = "SYS_PATH_RIPPLE";
                connectionPath[ 3] = "SYS_PATH_LOCAL";
                connectionPath[ 4] = "SYS_PATH_INSTRUMENT_REPLACE";
                
                SeqAndAbusTable->change_property_tableall(0, (const char *)(connectionPath[connection.GetPath1()]), 0, rowIndex,   colIndex+1);
                SetCellBgColor(SeqAndAbusTable, rowIndex, colIndex+1, 0); //white  //this should be after "change_property_tableall"
                
                SeqAndAbusTable->change_property_tableall(0, (const char *)(connectionPath[connection.GetPath2()]), 0, rowIndex  , colIndex+4);
                SetCellBgColor(SeqAndAbusTable, rowIndex, colIndex+4, 0); //white  //this should be after "change_property_tableall"
                
                // connection mode
                StringS1D   connectionMode(SYS_MODE_LAST);
                connectionMode[ 0] = "SYS_DSP_MODE_SE";		   
                connectionMode[ 1] = "SYS_DSP_MODE_SE_SHORTED";
                connectionMode[ 2] = "SYS_DSP_MODE_DIFF";   
                connectionMode[ 3] = "SYS_DSP_MODE_DIFF_SHORTED";
                connectionMode[ 4] = "SYS_DSP_MODE_DIFF_AC";
                connectionMode[ 5] = "SYS_DSP_MODE_DIFF_AC_SHORTED";
                connectionMode[ 6] = "SYS_DSP_MODE_PSEUDO_DIFF";
                connectionMode[ 7] = "SYS_VI_MODE_LOCAL";
                connectionMode[ 8] = "SYS_VI_MODE_REMOTE";	   
                connectionMode[ 9] = "SYS_VI_MODE_REMOTE_HIZ";
                connectionMode[10] = "SYS_VI_MODE_VM";		   
                connectionMode[11] = "SYS_VI_MODE_SE";	   
                connectionMode[12] = "SYS_VI_MODE_DIFF";		   
                connectionMode[13] = "SYS_DIGITAL_MODE_SE_SHORTED";
                connectionMode[14] = "SYS_DMM_MODE_MEASURE_V";
                connectionMode[15] = "SYS_DMM_MODE_MEASURE_I";   
                connectionMode[16] = "SYS_DMM_MODE_MEASURE_R2W";
                connectionMode[17] = "SYS_DMM_MODE_MEASURE_R4W";   
                connectionMode[18] = "SYS_MODE_ABUS";
                connectionMode[19] = "SYS_DIGITAL_MODE_LOCAL";
                connectionMode[20] = "SYS_TAILOR_MODE_LOCAL";
                connectionMode[21] = "SYS_TAILOR_MODE_REMOTE";
                connectionMode[22] = "SYS_VI_MODE_DIFF_HIGH";
                connectionMode[23] = "SYS_VI_MODE_DIFF_CME_HIGH";
                
                SeqAndAbusTable->change_property_tableall(0, (const char *)(connectionMode[connection.GetMode1()]), 0, rowIndex,   colIndex+2);
                SetCellBgColor(SeqAndAbusTable, rowIndex, colIndex+2, 0); //white  //this should be after "change_property_tableall"
                
                SeqAndAbusTable->change_property_tableall(0, (const char *)(connectionMode[connection.GetMode2()]), 0, rowIndex , colIndex+5);
                SetCellBgColor(SeqAndAbusTable, rowIndex, colIndex+5, 0); //white  //this should be after "change_property_tableall"
                
                rowIndex++;

            }                 
        }
    }

    /////////////////////////////////////////////////////////////////////////////////////////////
    ////////////////////////// end  sequence names and abus connect status combined table ///////
    /////////////////////////////////////////////////////////////////////////////////////////////



    // Read the data from the driver and pass it to GDT only for the
    // properties that are valid for the current XML/HW type:
    if ( PropertyExists(SYS_GDT_PR_DUTBUS_IO_BUS) )
    {
        // retrieve from the GDT Panel and set the value
        UnsignedS busInstance = GetPropertyValueUnsignedS(SYS_GDT_PR_DUTBUS_IO_BUS, Pinless);

	busInstance &= UnsignedS(0x0003);
	SetPropertyValueUnsignedS(SYS_GDT_PR_DUTBUS_IO_BUS, 0, -1, busInstance);

#ifdef TRACE_SYSGDT
	printf("  -> SYS_GDT_PR_DUTBUS_IO_BUS: ");
	busInstance.Print();
#endif
    }

    if ( PropertyExists(SYS_GDT_PR_DUTBUS_IO_ADDRESS) )
    {
        // retrieve from the GDT Panel and set the value
        UnsignedS addr = GetPropertyValueUnsignedS(SYS_GDT_PR_DUTBUS_IO_ADDRESS, Pinless);

	addr &= UnsignedS(0x000F);
	SetPropertyValueUnsignedS(SYS_GDT_PR_DUTBUS_IO_ADDRESS, 0, -1, addr);

#ifdef TRACE_SYSGDT
	printf("  -> SYS_GDT_PR_DUTBUS_IO_ADDRESS: ");
	addr.Print();
#endif
    }

    if ( PropertyExists(SYS_GDT_PR_DUTBUS_IO_DATA) )
    {
        // retrieve from the GDT Panel and set the value
        UnsignedS data = GetPropertyValueUnsignedS(SYS_GDT_PR_DUTBUS_IO_DATA, Pinless);

	data &= UnsignedS(0x00FF);
	SetPropertyValueUnsignedS(SYS_GDT_PR_DUTBUS_IO_DATA, 0, -1, data);

#ifdef TRACE_SYSGDT
	printf("  -> SYS_GDT_PR_DUTBUS_IO_DATA: ");
	data.Print();
#endif
    }

    
    
}



// This method is called for one channel at a time.
// The purpose is to find properties which are related with the ones which are not applied yet and modify them 
// in the GDT. This method does not interact with the hardware.
//
void SYSTEM_GDT_Pinless_Instrument::CheckProperties (const PinM& pin)
{
#ifdef TRACE_SYSGDT
    printf( "\nSYSTEM_GDT_Pinless_Instrument::CheckProperties() : Pin = " );
    pin.Print();
#endif
}

// This method is called for one channel at a time.
// The purpose is apply the new values to the hardware. 
//
void SYSTEM_GDT_Pinless_Instrument::ApplyProperties (const PinM& pin)
{
#ifdef TRACE_SYSGDT
    printf( "\nSYSTEM_GDT_Pinless_Instrument::ApplyProperties() : Pin  = " );
    pin.Print();
#endif
}

// The purpose of this method is to perform an operation on the given pins.
// It’s naturally called for one hardware type at a time since the operation buttons are only available in the diagrams 
// and those are hardware type specific.
//
void SYSTEM_GDT_Pinless_Instrument::DoOperation(const PinML& pins, int operation)
{
#ifdef TRACE_SYSGDT
    printf("TRACE[SYS_GDT] => SYSTEM_GDT_Pinless_Instrument::DoOperation() : operation %d : Pins = ", operation);
    pins.Print();
#endif

    switch (operation)
    {
        //	general GDT operations
        //
        case	SYS_GDT_OP_DUTBUS_IO_WRITE:
	{

	    UTL::SYS.WriteDUTBus(SYSBusTypeS(SYS_BUS_PARALLEL),
				 GetPropertyValueUnsignedS (SYS_GDT_PR_DUTBUS_IO_BUS,     Pinless),
				 GetPropertyValueUnsignedS (SYS_GDT_PR_DUTBUS_IO_ADDRESS, Pinless),
				 GetPropertyValueUnsignedS (SYS_GDT_PR_DUTBUS_IO_DATA, Pinless));

#ifdef TRACE_SYSGDT
	    printf("TRACE[SYS_GDT] ==> DoOperation() : SYS_GDT_PR_DUTBUS_IO_WRITE : \n");
	    UnsignedS value = GetPropertyValueUnsignedS(SYS_GDT_PR_DUTBUS_IO_BUS, Pinless);
	    value.Print();
	    value = GetPropertyValueUnsignedS(SYS_GDT_PR_DUTBUS_IO_ADDRESS, Pinless);
	    value.Print();
	    //	data.Print();
#endif

	}
	break;
            
        case	SYS_GDT_OP_DUTBUS_IO_READ:
	{
	    UnsignedS  simData(0xFF), data(0x00);

	    UTL::SYS.ReadDUTBus(SYSBusTypeS(SYS_BUS_PARALLEL),
				GetPropertyValueUnsignedS (SYS_GDT_PR_DUTBUS_IO_BUS,     Pinless),
				GetPropertyValueUnsignedS (SYS_GDT_PR_DUTBUS_IO_ADDRESS, Pinless),
				data, simData);
	    SetPropertyValueUnsignedS(SYS_GDT_PR_DUTBUS_IO_RESULT, 0, -1, data);

#ifdef TRACE_SYSGDT
	    printf("TRACE[SYS_GDT] ==> DoOperation() : SYS_GDT_PR_DUTBUS_IO_READ : \n");
	    UnsignedS value = GetPropertyValueUnsignedS(SYS_GDT_PR_DUTBUS_IO_BUS, Pinless);
	    value.Print();
	    value = GetPropertyValueUnsignedS(SYS_GDT_PR_DUTBUS_IO_ADDRESS, Pinless);
	    value.Print();
	    //	data.Print();
#endif
	}
	break;
    }
    
}
