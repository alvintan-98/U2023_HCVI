#pragma once
/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

/** @file 
    @brief Property management services 
    @ingroup Drivers */

#include <vector>
#include "dev/UTLDriver.h"
#include "Unison.h"
#include "cosmlib/thread_support/AutoTune.h"
#include <time.h>
#include "cosmlib/thread_support/FutureData.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include <cfloat>

// @cond INTERNAL
extern bool LtxSoftwareUnitTest;

class utl_PinML;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFINITIONS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

typedef std::pair<const int, utl_PinML *> UTL_AutoTuneKey;
typedef std::map<UTL_AutoTuneKey, LTXC::Cosmos::AutoTune> UTL_AutoTuneData;

// Each property method (write, read, etc.)
// has it's own unique autotune data.

extern UTL_AutoTuneData utlAutoTuneDataWrite;
extern UTL_AutoTuneData utlAutoTuneDataWrite1;
extern UTL_AutoTuneData utlAutoTuneDataWrite2;
extern UTL_AutoTuneData utlAutoTuneDataWrite3;
extern UTL_AutoTuneData utlAutoTuneDataWrite4;
extern UTL_AutoTuneData utlAutoTuneDataWrite5;
extern UTL_AutoTuneData utlAutoTuneDataWrite6;
extern UTL_AutoTuneData utlAutoTuneDataWrite7;
extern UTL_AutoTuneData utlAutoTuneDataGet;
extern UTL_AutoTuneData utlAutoTuneDataGet1;
extern UTL_AutoTuneData utlAutoTuneDataGet2;
extern UTL_AutoTuneData utlAutoTuneDataGet3;
extern UTL_AutoTuneData utlAutoTuneDataRead;
extern UTL_AutoTuneData utlAutoTuneDataRead1;
extern UTL_AutoTuneData utlAutoTuneDataRead2;
extern UTL_AutoTuneData utlAutoTuneDataRead3;
extern UTL_AutoTuneData utlAutoTuneDataRead4;
extern UTL_AutoTuneData utlAutoTuneDataRead5;


// property dump type
enum UTL_PROPERTY_DUMP_TYPE
{
  UTL_PROPERTY_DUMP_INTERNAL, 
  UTL_PROPERTY_DUMP_EXTERNAL, 
  UTL_PROPERTY_DUMP_ALL
};
// @endcond

/// Property manager class
/** There is one instance for each generic driver. The communication to with drivers
    reporting to a given generic driver must happen through the corresponding
    property manager.  

    For threading support this has been split into three separate objects.
	  UTL_PROPERTY_MANAGER::RegisteredDrivers == the private driver / property tables.
	  UTL_PROPERTY_MANAGER == the interface access to the driver data. Only data is a reference to the registered driver data.
	  UTL_PROPERYY_MANAGER class private PropMem object with thread local CurrentPins / CurrentDriver / ForcedScope data.

	By maintaining the UTL_PROPERTY_MANAGER as in interface class, and the registrationData is built at process startup, 
	 there are no thread locks needed for runtimeData access.

*/
class UTL_PROPERTY_MANAGER
{
// @cond INTERNAL
    // Virtual test driver pointer
    UTL_DRIVER* VTDriver;
    
    //Virtual test mode
    bool isVirtualTestEnabled;
// @endcond
  
  public:
    static utl_HWAttr AccessedHWTypes;

	typedef std::vector<UTL_DRIVER*> DriverList;

    // ***** methods *****

    /// Constructor. Instantiates a property manager; used by the driver manager.
    /** The UTL_DRIVER class provides a method to obtain the instance of the 
        corresponding property manager. */
    UTL_PROPERTY_MANAGER (int property_manager_id, UTL_DRIVER* generic_driver);
  
    /// Destructor
    ~UTL_PROPERTY_MANAGER();

// @cond INTERNAL
    // Dump properties
    void DumpProperty(std::ostream&, UTL_PROPERTY_DUMP_TYPE, const UTL::PinML& pins = UTL::UTL_VOID, int start = -1, int end = -1) const;
// @endcond

    /// Returns the current pin group.
    /** It can be used in properties to find the original PinML for the filtered
        pin group they are processing. */
    const UTL::PinML* GetCurrentPins() const;
    const UTL::PinML* GetCurrentPins(LTXC::Core::HWContext&) const;

    /// Sets the current driver / pin group for subsequent utl_IPinML based calls.
    /// ** Object based to assure the driver / pin setup is only valid for the current call
    /// **  sequence.  When the object goes out of scope the prior settings are restored.
    /** This is needed by the system and high level drivers for communication
        with multiple physical through the utl_IPinML methods of the property
        manager in which case the original PinML is not known to the property
        manager. */
	class FORCE_HWTYPE_SCOPE;
	struct ContextData {
		const UTL::PinML   *pins; // Pointer to last processed pin list
		UTL_DRIVER         *driver; // Pointer to last driver
		FORCE_HWTYPE_SCOPE *scope;
        ContextData();
    };
	class StuffContext {
        LTXC::Cosmos::ManagedObjectPointer<LTXC::Core::HWContext::Memory> _restore;
        ContextData _priorData;
	public:
		~StuffContext(); // Prior setting restored on destruction.
		StuffContext(LTXC::Core::HWContext&, const UTL_PROPERTY_MANAGER*, UTL_DRIVER*, 
                     const UTL::PinML *p=0, FORCE_HWTYPE_SCOPE *s=0, bool doit=true);
		StuffContext(const UTL_PROPERTY_MANAGER*, UTL_DRIVER*, const UTL::PinML *p=0);
		StuffContext(const UTL_PROPERTY_MANAGER*, int property_id, int hardware_type, const UTL::PinML *p=0);
		StuffContext(const UTL_PROPERTY_MANAGER*, const UTL::PinML &p);
        void updateDriver(UTL_DRIVER*);
	private: // Disallow copies of any kind.
		StuffContext(const StuffContext&);
		StuffContext &operator=(const StuffContext&);
	};

// @cond INTERNAL
    // Returns true if has driver call redundancy flag
    static bool GetDriverCallRedundancyCheck (void);
// @endcond

    /// Returns true if the extended validation is enabled.
    /** This mode should be enabled by the system if the user has specified hardware
        types for extended validation for any pins in the pin map. It causes the
        property manager to call the property Validate (hw_type,...) methods for the corresponding
        drivers. */
    static bool GetExtendedValidation (void);

    /// Returns the name of the corresponding generic driver.
    const char* GetGenericDriverName() const;


    /// Returns the property manager ID. Each instance has an ID llocated by the driver manager.
    int GetID() const;

    /// Returns true if the programm is running.
    static bool GetProgramRunning (void);

    /// Returns the pointer to the property of current driver.
    /** This can be used from a property to obtain a pointer to another property
        of the same driver by ID. */
    UTL_PROPERTY* GetPropertyInstance(int property_id) const;

    /// Returns the name of a property by ID.
    const UTL::StringS& GetPropertyName(int property_id) const;

    /// Returns the type of a property by ID
    UTL_PROPERTY_TYPE GetPropertyType(int property_id) const;

    /// Returns the associated pin type constraint type of a property by ID.
    UTL::PINTYPE_CONSTRAINT_TYPE GetPropertyConstraintType(int property_id) const;

    /// Returns the units of a property by ID.
    const UTL::StringS& GetPropertyUnits(int property_id) const;

    /// Returns true if the property validation is enabled.
    /** If false, the property manager won't be calling the Validate methods of the properties. */
    static bool GetPropertyValidation (void);

    /// Returns true if a specific property should be validated.
    /** This is the case when the property has a validate method and the 
        validation flag of the property manager is set. */
    static bool GetPropertyValidation (UTL_PROPERTY* property);

    /// Returns the type of the value of a property by ID.
    UTL_PROPERTY_VALUE_TYPE GetPropertyValueType(int property_id) const;

    /// Returns true if in simulation mode
    static bool GetSimulation (void);


    // Returns a textual representation for a value type (UTL_PROPERTY_VALUE_TYPE).)
    const char* GetValueTypeText(int value_type) const;

    /// Initializes the property manager.
    /** It's called by the driver manager after loading and initializing all
        drivers. */
    void Initialize();

    /// Remove driver from DriverList
    /** It's called by the driver destructor to remove itself
	  	from all hardwareTypes . */
    void UninitializeDriver( UTL_DRIVER *pDrvr );

    /// Registers a driver.
    /** This is called by the driver manager. The method verifies the uniquenes
        of the driver name and repolrts a fault if the name is a duplicate. */
    void RegisterDriver (UTL_DRIVER* driver);

    /// Registers a property name
    /** The generic drivers should use the corresponding method from the 
        UTL_DRIVER class. */
    void RegisterProperty(int property_id, const char* name, const char *units, UTL_PROPERTY_TYPE type, UTL_PROPERTY_VALUE_TYPE value_type, UTL::PINTYPE_CONSTRAINT_TYPE cs_type);

    /// Returns a driver for a given property and HW type or NULL if it fails.
    UTL_DRIVER* GetDriver (int property_id, int hardware_type) const;

    /// Returns a pointer to the current driver.

    UTL_DRIVER* GetDriver (LTXC::Core::HWContext&) const;

    /// Returns an array of pointers to drivers that implement the given property.
    void GetDrivers (int property_id, std::vector <UTL_DRIVER*>& drivers) const;

    /// Returns an array of structures containing a driver pointer and a utl_IPinML for drivers that implement the given property.
    void GetDrivers (int property_id, const UTL::PinML& pins, UTL_PIN2DRIVER_LIST& drivers) const;

    /// Returns all registered drivers
	const DriverList &GetRegisteredDrivers() const;

    /// Accessed HWTypes is used by the profiler to determine the hwtypes for a given call
    static std::string GetAccessedHWTypes ();
    static void ClearAccessedHWTypes () { AccessedHWTypes.Clear(); }

// @cond INTERNAL
    // Sets driver call redundancy flag
    static void SetDriverCallRedundancyCheck (bool status);
// @endcond

    /// Sets the extended validation flag
    /** This mode should be enabled by the system if the user has specified hardware
        types for extended validation for any pins in the pin map. It causes the
        property manager to call the property Validate (hw_type,...) methods for the corresponding
        drivers. */
    static void SetExtendedValidation (bool status);

    /// Sets the program running flag. 
    /** This is set by the system accordingly so that the drivers know at any given
        moment if a user program is being executed or the calls they are getting are
        not in the context of a program. */
    static void SetProgramRunning (bool status);

    /// Sets the property validation flag
    /** If true, the property manager will be executing the property Validate methods
        if they exist. */
    static void SetPropertyValidation (bool status);

    /// Sets the simulation flag. This is set by the driver manager.
    static void SetSimulation (bool status);

    void SetVirtualTest (bool status);

    /// Sets the user function running flag. This is set by the run time executive.
    static void SetUserFunctionRunning (bool status);

    /// Removes the driver from the list. This is provided in support of the driver manager.
    void UnregisterDriver (UTL_DRIVER* driver);


    /// Checks if there is an active virtual test driver, i.e. enabled, present, and not suspended.
    bool IsVirtualTestDriverActive() const;

    /// Returns the cache dirty flag for an S-type property.
    void GetPropertyCacheDirty(int property_id, UTL::BoolS& value) const;
    /// Returns the cache dirty flag for an M-type property.
    void GetPropertyCacheDirty(int property_id, UTL::BoolM& value) const;


    /// Writes an IntS value to a property after validation.
    void WriteProperty (int property_id, const UTL::IntS& value) const;

    /// Writes an IntS1D value to a property after validation.
    void WriteProperty (int property_id, const UTL::IntS1D& value) const;
    /// Writes an IntS2D value to a property after validation.
    void WriteProperty (int property_id, const UTL::IntS2D& value) const;

    /// Writes an IntM value to a property after validation.
    void WriteProperty (int property_id, const UTL::IntM& value) const;

    /// Writes an IntM1D value to a property after validation.
    void WriteProperty (int property_id, const UTL::IntM1D& value) const;
    /// Writes an IntM2D value to a property after validation.
    void WriteProperty (int property_id, const UTL::IntM2D& value) const;
    /// Writes an IntM2D value to a pin-based property after validation.
    void WriteProperty (int property_id, const UTL::PinML& pins, const UTL::IntM2D& value) const;

    /// Writes an IntM1D value to a pin-based property after validation.
    void WriteProperty (int property_id, const UTL::PinML& pins, const UTL::IntM1D& value) const;
    /// Writes an IntM1D value to a pin-based property after validation. 
    void WriteProperty (int property_id, const utl_IPinML& pins, const UTL::IntM1D& value) const;

    /// Writes an IntM2D value to a pin-based property after validation.
    void WriteProperty (int property_id, const utl_IPinML& pins, const UTL::IntM2D& value) const;

    /// Writes an UnsignedS value to a property after validation.
    void WriteProperty (int property_id, const UTL::UnsignedS& value) const;

    /// Writes an UnsignedS1D value to a property after validation.
    void WriteProperty (int property_id, const UTL::UnsignedS1D& value) const;
    /// Writes an UnsignedS2D value to a property after validation.
    void WriteProperty (int property_id, const UTL::UnsignedS2D& value) const;
    /// Writes an UnsignedM value to a property after validation.
    void WriteProperty (int property_id, const UTL::UnsignedM& value) const;
    /// Writes an UnsignedM1D value to a property after validation.
    void WriteProperty (int property_id, const UTL::UnsignedM1D& value) const;
    /// Writes an UnsignedM2D value to a property after validation.
    void WriteProperty (int property_id, const UTL::UnsignedM2D& value) const;
    /// Writes an UnsignedM2D value to a pin-based property after validation.
    void WriteProperty (int property_id, const UTL::PinML& pins, const UTL::UnsignedM2D& value) const;

    /// Writes an UnsignedM1D value to a pin-based property after validation.
    void WriteProperty (int property_id, const UTL::PinML& pins, const UTL::UnsignedM1D& value) const;
    /// Writes an UnsignedM1D value to a pin-based property after validation.
    void WriteProperty (int property_id, const utl_IPinML& pins, const UTL::UnsignedM1D& value) const;

    /// Writes an UnsignedM2D value to a pin-based property after validation.
    void WriteProperty (int property_id, const utl_IPinML& pins, const UTL::UnsignedM2D& value) const;

    /// Writes a FloatS value to a property after validation.
    void WriteProperty (int property_id, const UTL::FloatS& value) const;
    /// Writes a FloatS1D value to a property after validation.
    void WriteProperty (int property_id, const UTL::FloatS1D& value) const;
    /// Writes a FloatS2D value to a property after validation.
    void WriteProperty (int property_id, const UTL::FloatS2D& value) const;
    /// Writes a FloatM value to a property after validation.
    void WriteProperty (int property_id, const UTL::FloatM& value) const;
    /// Writes a FloatM1D value to a property after validation.
    void WriteProperty (int property_id, const UTL::FloatM1D& value) const;
    /// Writes a FloatM2D value to a property after validation.
    void WriteProperty (int property_id, const UTL::FloatM2D& value) const;
    /// Writes a FloatM1D value to a pin-based property after validation.
    void WriteProperty (int property_id, const UTL::PinML& pins, const UTL::FloatM1D& value) const;
    /// Writes a FloatM2D value to a pin-based property after validation.
    void WriteProperty (int property_id, const UTL::PinML& pins, const UTL::FloatM2D& value) const;
    /// Writes a FloatM1D value to a pin-based property after validation.
    void WriteProperty (int property_id, const utl_IPinML& pins, const UTL::FloatM1D& value) const;

    /// Writes a FloatM2D value to a pin-based property after validation.
    void WriteProperty (int property_id, const utl_IPinML& pins, const UTL::FloatM2D& value) const;

    /// Writes a BoolS value to a property after validation.
    void WriteProperty (int property_id, const UTL::BoolS& value) const;

    /// Writes a BoolS1D value to a property after validation.
    void WriteProperty (int property_id, const UTL::BoolS1D& value) const;
    /// Writes a BoolS2D value to a property after validation.
    void WriteProperty (int property_id, const UTL::BoolS2D& value) const;
    /// Writes a BoolM value to a property after validation.
    void WriteProperty (int property_id, const UTL::BoolM& value) const;
    /// Writes a BoolM1D value to a property after validation.
    void WriteProperty (int property_id, const UTL::BoolM1D& value) const;
    /// Writes a BoolM2D value to a property after validation.
    void WriteProperty (int property_id, const UTL::BoolM2D& value) const;

    /// Writes a BoolM1D value to a pin-based property after validation.
    void WriteProperty (int property_id, const UTL::PinML& pins, const UTL::BoolM1D& value) const;

    /// Writes a BoolM2D value to a pin-based property after validation.
    void WriteProperty (int property_id, const UTL::PinML& pins, const UTL::BoolM2D& value) const;
    /// Writes a BoolM1D value to a pin-based property after validation.
    void WriteProperty (int property_id, const utl_IPinML& pins, const UTL::BoolM1D& value) const;
    /// Writes a BoolM2D value to a pin-based property after validation.
    void WriteProperty (int property_id, const utl_IPinML& pins, const UTL::BoolM2D& value) const;

    /// Writes a StringS value to a property after validation.
    void WriteProperty (int property_id, const UTL::StringS& value) const;

    /// Writes a StringS1D value to a property after validation.
    void WriteProperty (int property_id, const UTL::StringS1D& value) const;
    /// Writes a StringS2D value to a property after validation.
    void WriteProperty (int property_id, const UTL::StringS2D& value) const;

    /// Writes a StringM value to a property after validation.
    void WriteProperty (int property_id, const UTL::StringM& value) const;

    /// Writes a StringM1D value to a property after validation.
    void WriteProperty (int property_id, const UTL::StringM1D& value) const;
    /// Writes a StringM2D value to a property after validation.
    void WriteProperty (int property_id, const UTL::StringM2D& value) const;

    /// Writes a StringM1D value to a pin-based property after validation.
    void WriteProperty (int property_id, const UTL::PinML& pins, const UTL::StringM1D& value) const;
    /// Writes a StringM2D value to a pin-based property after validation.
    void WriteProperty (int property_id, const UTL::PinML& pins, const UTL::StringM2D& value) const;

    /// Writes a StringM1D value to a pin-based property after validation.
    void WriteProperty (int property_id, const utl_IPinML& pins, const UTL::StringM1D& value) const;
    /// Writes a StringM2D value to a pin-based property after validation.
    void WriteProperty (int property_id, const utl_IPinML& pins, const UTL::StringM2D& value) const;

    /// Writes a BasicVar value to a property after validation.
    void WriteProperty (int property_id, const UTL::BasicVar& value) const;

    /// Writes a PinM value to a property after validation.
    void WriteProperty (int property_id, const UTL::PinM& value) const;
    /// Writes a PinML value to a property after validation.
    void WriteProperty (int property_id, const UTL::PinML& value) const;

    /// Writes a structure to a property after validation.
    void WriteProperty (int property_id, const UTL_GENERIC_STRUCT& value) const;
    /// Writes a stucture to a pin-based property after validation.
    void WriteProperty (int property_id, const UTL::PinML& pins, const UTL_GENERIC_STRUCT& value) const;
    /// Writes a stucture to a pin-based property after validation.
    void WriteProperty (int property_id, const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    /// Writes a structure to a property after validation.
    void WritePropertyPerDriverList (int property_id, const UTL_GENERIC_STRUCT& value, const UTL_PIN2DRIVER_LIST& drivers) const;
    /// Writes a structure to a pin-based property after validation.
    void WritePropertyPerDriverList (int property_id, const UTL::PinML& pins, const UTL_GENERIC_STRUCT& value, const UTL_PIN2DRIVER_LIST& drivers) const;

    /// Writes an int value to a property after validation.
    void WriteProperty (int property_id, const int& value) const;
    /// Writes an int value to a pin-based property after validation.
    void WriteProperty (int property_id, const UTL::PinML& pins, const int& value) const;
    /// Writes an int value to a pin-based property after validation.
    void WriteProperty (int property_id, const utl_IPinML& pins, const int& value) const;

    /// Writes a stucture to a pin-based property of a given driver without validation. The pins can be filtered to the HW types registered by the driver or not.
    void WriteMCLProperty (UTL_DRIVER* driver, int property_id, const PinML& pins, const UTL_GENERIC_STRUCT& value, bool filter_pins = true, bool thread_safe_mcl = false) const;
    /// Writes a stucture to a pin-based property of a given driver without validation. The pins can be filtered to the HW types registered by the driver or not.
    void WriteMCLProperty (UTL_DRIVER* driver, int property_id, const PinML& pins, const FloatM1D& value, bool filter_pins = true, bool thread_safe_mcl = false) const;

    /// Writes an enumerated S-type value to a property after validation.
    template <typename Tenum> 
    void WriteProperty (int property_id, const UTL::EnumS<Tenum>& value) const
    { 
      Write <UTL_PROPERTY_ENUM_S<Tenum>, UTL::EnumS<Tenum> > (property_id, UTL_PROPERTY_VALUE_ENUM_S, value); 
    }

    /// Writes an enumerated S1D-type value to a property after validation.
    template <typename Tenum> 
    void WriteProperty (int property_id, const UTL::EnumS1D<Tenum>& value) const
    { 
      Write <UTL_PROPERTY_ENUM_S1D<Tenum>, UTL::EnumS1D<Tenum> > (property_id, UTL_PROPERTY_VALUE_ENUM_S1D, value); 
    }

    /// Writes an enumerated M-type value to a property after validation.
    template <typename Tenum> 
    void WriteProperty (int property_id, const UTL::EnumM<Tenum>& value) const
    { 
      Write <UTL_PROPERTY_ENUM_M<Tenum>, UTL::EnumM<Tenum> > (property_id, UTL_PROPERTY_VALUE_ENUM_M, value); 
    }

    /// Writes an enumerated M1D-type value to a pin-based property after validation.
    template <typename Tenum> 
    void WriteProperty (int property_id, const UTL::PinML& pins, const UTL::EnumM1D<Tenum>& value)  const
    { 
      Write <UTL_PROPERTY_ENUM_PM1D<Tenum>, UTL::EnumM1D<Tenum>, UTL::EnumM<Tenum> > (property_id, UTL_PROPERTY_VALUE_ENUM_PM1D, value, value.GetSize(1), pins); 
    }

    /// Writes an enumerated M1D-type value to a pin-based property after validation.
    template <typename Tenum>
    void WriteProperty (int property_id, const utl_IPinML& pins, const UTL::EnumM1D<Tenum>& value) const
    {
      Write <UTL_PROPERTY_ENUM_PM1D<Tenum>, UTL::EnumM1D<Tenum> > (property_id, UTL_PROPERTY_VALUE_ENUM_PM1D, value, value.GetSize(1), pins);
    }
    
    /// Retrieves an IntS value from property cache or through a read from hardware if cache is not available.
    void GetProperty (int property_id, UTL::IntS& value) const;

    /// Retrieves an IntS1D value through a read from hardware.
    void GetProperty (int property_id, UTL::IntS1D& value) const;
    /// Retrieves an IntS2D value through a read from hardware.
    void GetProperty (int property_id, UTL::IntS2D& value) const;
    /// Retrieves an IntM value from property cache or through a read from hardware if cache is not available.
    void GetProperty (int property_id, UTL::IntM& value) const;
    /// Retrieves an IntM1D value through a read from hardware.
    void GetProperty (int property_id, UTL::IntM1D& value) const;
    /// Retrieves an IntM2D value through a read from hardware.
    void GetProperty (int property_id, UTL::IntM2D& value) const;

    /// Retrieves an IntM1D value from a pin-based property's cache or through a read from hardware if cache is not available.
    void GetProperty (int property_id, const UTL::PinML& pins, UTL::IntM1D& value) const;

    /// Retrieves an IntM2D value from a pin-based property through a read from hardware.
    void GetProperty (int property_id, const UTL::PinML& pins, UTL::IntM2D& value) const;
    /// Retrieves an IntM1D value from a pin-based property's cache or through a read from hardware if cache is not available.
    void GetProperty (int property_id, const utl_IPinML& pins, UTL::IntM1D& value) const;
    /// Retrieves an IntM2D value from a pin-based property through a read from hardware.
    void GetProperty (int property_id, const utl_IPinML& pins, UTL::IntM2D& value) const;


    /// Retrieves an UnsignedS value from property cache or through a read from hardware if cache is not available.
    void GetProperty (int property_id, UTL::UnsignedS& value) const;

    /// Retrieves an UnsignedS1D value through a read from hardware.
    void GetProperty (int property_id, UTL::UnsignedS1D& value) const;
    /// Retrieves an UnsignedS2D value through a read from hardware.
    void GetProperty (int property_id, UTL::UnsignedS2D& value) const;
    /// Retrieves an UnsignedM value from property cache or through a read from hardware if cache is not available.
    void GetProperty (int property_id, UTL::UnsignedM& value) const;
    /// Retrieves an UnsignedM1D value through a read from hardware.
    void GetProperty (int property_id, UTL::UnsignedM1D& value) const;
    /// Retrieves an UnsignedM2D value through a read from hardware.
    void GetProperty (int property_id, UTL::UnsignedM2D& value) const;

    /// Retrieves an UsignedM1D value from a pin-based property's cache or through a read from hardware if cache is not available.
    void GetProperty (int property_id, const UTL::PinML& pins, UTL::UnsignedM1D& value) const;

    /// Retrieves an UnsignedM2D value from a pin-based property through a read from hardware.
    void GetProperty (int property_id, const UTL::PinML& pins, UTL::UnsignedM2D& value) const;

    /// Retrieves an UsignedM1D value from a pin-based property's cache or through a read from hardware if cache is not available.
    void GetProperty (int property_id, const utl_IPinML& pins, UTL::UnsignedM1D& value) const;

    /// Retrieves an UnsignedM2D value from a pin-based property through a read from hardware.
    void GetProperty (int property_id, const utl_IPinML& pins, UTL::UnsignedM2D& value) const;


    /// Retrieves a FloatS value from property cache or through a read from hardware if cache is not available.
    void GetProperty (int property_id, UTL::FloatS& value) const;
    /// Retrieves a FloatS1D value through a read from hardware.
    void GetProperty (int property_id, UTL::FloatS1D& value) const;
    /// Retrieves a FloatS2D value through a read from hardware.
    void GetProperty (int property_id, UTL::FloatS2D& value) const;
    /// Retrieves a FloatM value from property cache or through a read from hardware if cache is not available.
    void GetProperty (int property_id, UTL::FloatM& value) const;
    /// Retrieves a FloatM1D value through a read from hardware.
    void GetProperty (int property_id, UTL::FloatM1D& value) const;
    /// Retrieves a FloatM2D value through a read from hardware.
    void GetProperty (int property_id, UTL::FloatM2D& value) const;
    /// Retrieves a FloatM1D value from a pin-based property's cache or through a read from hardware if cache is not available.
    void GetProperty (int property_id, const UTL::PinML& pins, UTL::FloatM1D& value) const;
    /// Retrieves a FloatM2D value from a pin-based property through a read from hardware.
    void GetProperty (int property_id, const UTL::PinML& pins, UTL::FloatM2D& value) const;
    /// Retrieves a FloatM1D value from a pin-based property's cache or through a read from hardware if cache is not available.
    void GetProperty (int property_id, const utl_IPinML& pins, UTL::FloatM1D& value) const;

    /// Retrieves a FloatM2D value from a pin-based property through a read from hardware.
    void GetProperty (int property_id, const utl_IPinML& pins, UTL::FloatM2D& value) const;


    /// Retrieves a BoolS value from property cache or through a read from hardware if cache is not available.
    void GetProperty (int property_id, UTL::BoolS& value) const;

    /// Retrieves a BoolS1D value through a read from hardware.
    void GetProperty (int property_id, UTL::BoolS1D& value) const;
    /// Retrieves a BoolS2D value through a read from hardware.
    void GetProperty (int property_id, UTL::BoolS2D& value) const;
    /// Retrieves a BoolM value from property cache or through a read from hardware if cache is not available.
    void GetProperty (int property_id, UTL::BoolM& value) const;
    /// Retrieves a BoolM1D value through a read from hardware.
    void GetProperty (int property_id, UTL::BoolM1D& value) const;
    /// Retrieves a BoolM2D value through a read from hardware.
    void GetProperty (int property_id, UTL::BoolM2D& value) const;

    /// Retrieves a BoolM1D value from a pin-based property's cache or through a read from hardware if cache is not available.
    void GetProperty (int property_id, const UTL::PinML& pins, UTL::BoolM1D& value) const;

    /// Retrieves a BoolM2D value from a pin-based property through a read from hardware.
    void GetProperty (int property_id, const UTL::PinML& pins, UTL::BoolM2D& value) const;

    /// Retrieves a BoolM1D value from a pin-based property's cache or through a read from hardware if cache is not available.
    void GetProperty (int property_id, const utl_IPinML& pins, UTL::BoolM1D& value) const;

    /// Retrieves a BoolM2D value from a pin-based property through a read from hardware.
    void GetProperty (int property_id, const utl_IPinML& pins, UTL::BoolM2D& value) const;


    /// Retrieves a StringS value from property cache or through a read from hardware if cache is not available.
    void GetProperty (int property_id, UTL::StringS& value) const;

    /// Retrieves a StringS1D value through a read from hardware.
    void GetProperty (int property_id, UTL::StringS1D& value) const;
    /// Retrieves a StringS2D value through a read from hardware.
    void GetProperty (int property_id, UTL::StringS2D& value) const;

    /// Retrieves a StringM value from property cache or through a read from hardware if cache is not available.
    void GetProperty (int property_id, UTL::StringM& value) const;

    /// Retrieves a StringM1D value through a read from hardware.
    void GetProperty (int property_id, UTL::StringM1D& value) const;
    /// Retrieves a StringM2D value through a read from hardware.
    void GetProperty (int property_id, UTL::StringM2D& value) const;

    /// Retrieves a StringM1D value from a pin-based property's cache or through a read from hardware if cache is not available.
    void GetProperty (int property_id, const UTL::PinML& pins, UTL::StringM1D& value) const;
    /// Retrieves a StringM2D value from a pin-based property through a read from hardware.
    void GetProperty (int property_id, const UTL::PinML& pins, UTL::StringM2D& value) const;

    /// Retrieves a StringM1D value from a pin-based property's cache or through a read from hardware if cache is not available.
    void GetProperty (int property_id, const utl_IPinML& pins, UTL::StringM1D& value) const;
    /// Retrieves a StringM2D value from a pin-based property through a read from hardware.
    void GetProperty (int property_id, const utl_IPinML& pins, UTL::StringM2D& value) const;


    /// Retrieves a BasicVar value through a read from hardware.
    void GetProperty (int property_id, UTL::BasicVar& value) const;

    /// Retrieves a PinM value through a read from hardware.
    void GetProperty (int property_id, UTL::PinM& value) const;
    /// Retrieves a PinML value through a read from hardware.
    void GetProperty (int property_id, UTL::PinML& value) const;

    /// Retrieves an int value through a read from hardware.
    void GetProperty (int property_id, int& value) const;
    /// Retrieves an int value through a read from hardware for a pin-based property.
    void GetProperty (int property_id, const UTL::PinML& pins, int& value) const;
    /// Retrieves an int value through a read from hardware for a pin-based property.
    void GetProperty (int property_id, const utl_IPinML& pins, int& value) const;

    /// Retrieves a structure through a read from hardware.
    void GetProperty (int property_id, UTL_GENERIC_STRUCT& value) const;
    /// Retrieves a structure through a read from hardware for a pin-based property.
    void GetProperty (int property_id, const UTL::PinML& pins, UTL_GENERIC_STRUCT& value) const;

    /// Retrieves a structure through a read from hardware for a pin-based property.
    void GetProperty (int property_id, const utl_IPinML& pins, UTL_GENERIC_STRUCT& value) const;


    /// Retrieves an EnumS value from property cache or through a read from hardware if cache is not available.
    template <typename Tenum>
    void GetProperty (int property_id, UTL::EnumS<Tenum>& value) const
    {
      Get <UTL_PROPERTY_ENUM_S<Tenum>, UTL::EnumS<Tenum>, Tenum> (property_id, UTL_PROPERTY_VALUE_ENUM_S, value, (Tenum)(int)UTL_VOID_VALUE);
    }

    /// Retrieves an EnumS1D value through a read from hardware.
    template <typename Tenum>
    void GetProperty (int property_id, UTL::EnumS1D<Tenum>& value) const
    {
      Get <UTL_PROPERTY_ENUM_S1D<Tenum>, UTL::EnumS1D<Tenum>, Tenum> (property_id, UTL_PROPERTY_VALUE_ENUM_S1D, value, (Tenum)(int)UTL_VOID_VALUE);
    }

    /// Retrieves an EnumS value from property cache or through a read from hardware if cache is not available.
    template <typename Tenum>
    void GetProperty (int property_id, UTL::EnumM<Tenum>& value) const
    {
      Get <UTL_PROPERTY_ENUM_M<Tenum>, UTL::EnumM<Tenum>, Tenum> (property_id, UTL_PROPERTY_VALUE_ENUM_M, value, (Tenum)(int)UTL_VOID_VALUE);
    }

    /// Retrieves an EnumM1D value from a pin-based property's cache or through a read from hardware if cache is not available.
    template <typename Tenum> 
    void GetProperty (int property_id, const UTL::PinML& pins, UTL::EnumM1D<Tenum>& value) const
    { 
      Get <UTL_PROPERTY_ENUM_PM1D<Tenum>, UTL::EnumM1D<Tenum>, Tenum, utl_IRWDataM1DIter<SV_ENUM> > (property_id, UTL_PROPERTY_VALUE_ENUM_PM1D, value, value.GetSize(1), pins, (Tenum)(int)UTL_VOID_VALUE); 
    }
    
    /// Retrieves an EnumM1D value from a pin-based property's cache or through a read from hardware if cache is not available.
    template <typename Tenum>
    void GetProperty (int property_id, const utl_IPinML& pins, UTL::EnumM1D<Tenum>& value) const
    {
      Get <UTL_PROPERTY_ENUM_PM1D<Tenum>, UTL::EnumM1D<Tenum>, Tenum, utl_IRWDataM1DIter<SV_ENUM> > (property_id, UTL_PROPERTY_VALUE_ENUM_PM1D, value, value.GetSize(1), pins, (Tenum)(int)UTL_VOID_VALUE);
    }


    /// Reads an IntS value from hardware. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, UTL::IntS& value, const UTL::IntS& sim_value) const;
    /// Reads an IntS1D value from hardware. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, UTL::IntS1D& value, const UTL::IntS1D& sim_value) const;
    /// Reads an IntS2D value from hardware. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, UTL::IntS2D& value, const UTL::IntS2D& sim_value) const;
    /// Reads an IntM value from hardware. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, UTL::IntM& value, const UTL::IntM& sim_value) const;
    /// Reads an IntM1D value from hardware. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, UTL::IntM1D& value, const UTL::IntM1D& sim_value) const;
    /// Reads an IntM2D value from hardware. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, UTL::IntM2D& value, const UTL::IntM2D& sim_value) const;

    /// Reads an IntM1D value from hardware for a pin-based property. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, const UTL::PinML& pins, UTL::IntM1D& value, const UTL::IntM1D& sim_value) const;
    /// Reads an IntM2D value from hardware for a pin-based property. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, const UTL::PinML& pins, UTL::IntM2D& value, const UTL::IntM2D& sim_value) const;

    /// Reads an IntM1D value from hardware for a pin-based property.
    void ReadProperty (int property_id, const utl_IPinML& pins, UTL::IntM1D& value) const;
    /// Reads an IntM2D value from hardware for a pin-based property.
    void ReadProperty (int property_id, const utl_IPinML& pins, UTL::IntM2D& value) const;


    /// Reads an UnsignedS value from hardware. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, UTL::UnsignedS& value, const UTL::UnsignedS& sim_value) const;
    /// Reads an UnsignedS1D value from hardware. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, UTL::UnsignedS1D& value, const UTL::UnsignedS1D& sim_value) const;

    /// Reads an UnsignedS2D value from hardware. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, UTL::UnsignedS2D& value, const UTL::UnsignedS2D& sim_value) const;
    /// Reads an UnsignedM value from hardware. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, UTL::UnsignedM& value, const UTL::UnsignedM& sim_value) const;
    /// Reads an UnsignedM1D value from hardware. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, UTL::UnsignedM1D& value, const UTL::UnsignedM1D& sim_value) const;

    /// Reads an UnsignedM2D value from hardware. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, UTL::UnsignedM2D& value, const UTL::UnsignedM2D& sim_value) const;
    /// Reads an UnsignedM1D value from hardware for a pin-based property. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, const UTL::PinML& pins, UTL::UnsignedM1D& value, const UTL::UnsignedM1D& sim_value) const;
    /// Reads an UnsignedM2D value from hardware for a pin-based property. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, const UTL::PinML& pins, UTL::UnsignedM2D& value, const UTL::UnsignedM2D& sim_value) const;

    /// Reads an UnsignedM1D value from hardware for a pin-based property. 
    void ReadProperty (int property_id, const utl_IPinML& pins, UTL::UnsignedM1D& value) const;
    /// Reads an UnsignedM2D value from hardware for a pin-based property. 
    void ReadProperty (int property_id, const utl_IPinML& pins, UTL::UnsignedM2D& value) const;


    /// Reads a FloatS value from hardware. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, UTL::FloatS& value, const UTL::FloatS& sim_value) const;
    /// Reads a FloatS1D value from hardware. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, UTL::FloatS1D& value, const UTL::FloatS1D& sim_value) const;
    /// Reads a FloatS2D value from hardware. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, UTL::FloatS2D& value, const UTL::FloatS2D& sim_value) const;
    /// Reads a FloatM value from hardware. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, UTL::FloatM& value, const UTL::FloatM& sim_value) const;
    /// Reads a FloatM1D value from hardware. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, UTL::FloatM1D& value, const UTL::FloatM1D& sim_value) const;
    /// Reads a FloatM2D value from hardware. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, UTL::FloatM2D& value, const UTL::FloatM2D& sim_value) const;
    /// Reads a FloatM1D value from hardware for a pin-based property. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, const UTL::PinML& pins, UTL::FloatM1D& value, const UTL::FloatM1D& sim_value) const;
    /// Reads a FloatM2D value from hardware for a pin-based property. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, const UTL::PinML& pins, UTL::FloatM2D& value, const UTL::FloatM2D& sim_value) const;
    /// Reads a FloatM1D value from hardware for a pin-based property.
    void ReadProperty (int property_id, const utl_IPinML& pins, UTL::FloatM1D& value) const;
    /// Reads a FloatM2D value from hardware for a pin-based property.
    void ReadProperty (int property_id, const utl_IPinML& pins, UTL::FloatM2D& value) const;


    /// Reads a BoolS value from hardware. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, UTL::BoolS& value, const UTL::BoolS& sim_value) const;
    /// Reads a BoolS1D value from hardware. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, UTL::BoolS1D& value, const UTL::BoolS1D& sim_value) const;
    /// Reads a BoolS2D value from hardware. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, UTL::BoolS2D& value, const UTL::BoolS2D& sim_value) const;
    /// Reads a BoolM value from hardware. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, UTL::BoolM& value, const UTL::BoolM& sim_value) const;
    /// Reads a BoolM1D value from hardware. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, UTL::BoolM1D& value, const UTL::BoolM1D& sim_value) const;
    /// Reads a BoolM2D value from hardware. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, UTL::BoolM2D& value, const UTL::BoolM2D& sim_value) const;

    /// Reads a BoolM1D value from hardware for a pin-based property. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, const UTL::PinML& pins, UTL::BoolM1D& value, const UTL::BoolM1D& sim_value) const;

    /// Reads a BoolM2D value from hardware for a pin-based property. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, const UTL::PinML& pins, UTL::BoolM2D& value, const UTL::BoolM2D& sim_value) const;
    /// Reads a BoolM1D value from hardware for a pin-based property. 
    void ReadProperty (int property_id, const utl_IPinML& pins, UTL::BoolM1D& value) const;
    /// Reads a BoolM2D value from hardware for a pin-based property. 
    void ReadProperty (int property_id, const utl_IPinML& pins, UTL::BoolM2D& value) const;


    /// Reads a StringS value from hardware. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, UTL::StringS& value, const UTL::StringS& sim_value) const;
    /// Reads a StringS1D value from hardware. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, UTL::StringS1D& value, const UTL::StringS1D& sim_value) const;

    /// Reads a StringS2D value from hardware. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, UTL::StringS2D& value, const UTL::StringS2D& sim_value) const;

    /// Reads a StringM value from hardware. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, UTL::StringM& value, const UTL::StringM& sim_value) const;

    /// Reads a StringM1D value from hardware. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, UTL::StringM1D& value, const UTL::StringM1D& sim_value) const;
    /// Reads a StringM2D value from hardware. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, UTL::StringM2D& value, const UTL::StringM2D& sim_value) const;

    /// Reads a StringM1D value from hardware for a pin-based property. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, const UTL::PinML& pins, UTL::StringM1D& value, const UTL::StringM1D& sim_value) const;
    /// Reads a StringM2D value from hardware for a pin-based property. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    void ReadProperty (int property_id, const UTL::PinML& pins, UTL::StringM2D& value, const UTL::StringM2D& sim_value) const;

    /// Reads a StringM1D value from hardware for a pin-based property.
    void ReadProperty (int property_id, const utl_IPinML& pins, UTL::StringM1D& value) const;
    /// Reads a StringM2D value from hardware for a pin-based property. 
    void ReadProperty (int property_id, const utl_IPinML& pins, UTL::StringM2D& value) const;

    /// Reads a BasicVar value from hardware.
    void ReadProperty (int property_id, UTL::BasicVar& value) const;

    /// Reads a PinM value from the driver.
    void ReadProperty (int property_id, UTL::PinM& value) const;
    /// Reads a PinML value from the driver.
    void ReadProperty (int property_id, UTL::PinML& value) const;
    /// Reads an int value from hardware.
    void ReadProperty (int property_id, int& value) const;
    /// Reads an int value from hardware for a pin-based property.
    void ReadProperty (int property_id, const UTL::PinML& pins, int& value) const;
    /// Reads an int value from hardware for a pin-based property.
    void ReadProperty (int property_id, const utl_IPinML& pins, int& value) const;

    /// Reads a structure from hardware.
    void ReadProperty (int property_id, UTL_GENERIC_STRUCT& value) const;
    /// Reads a structure from hardware for a pin-based property.
    void ReadProperty (int property_id, const UTL::PinML& pins, UTL_GENERIC_STRUCT& value) const;
    /// Reads a structure from hardware for a pin-based property.
    void ReadProperty (int property_id, const utl_IPinML& pins, UTL_GENERIC_STRUCT& value) const;
    /// Reads a structure per driver from hardware.
    void ReadPropertyPerDriver (int property_id, UTL_GENERIC_STRUCT& value) const;
    /// Reads a structure per driver from hardware.
    void ReadPropertyPerDriverList (int property_id, UTL_GENERIC_STRUCT& value, const UTL_PIN2DRIVER_LIST& drivers) const;

    /// Reads an EnumS value from hardware. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    template <typename Tenum>
    void ReadProperty (int property_id, UTL::EnumS<Tenum>& value, const UTL::EnumS<Tenum>& sim_value) const
    {
      Read <UTL_PROPERTY_ENUM_S<Tenum>, UTL::EnumS<Tenum>, Tenum> (property_id, UTL_PROPERTY_VALUE_ENUM_S, value, (Tenum)0, sim_value);
    }

    /// Reads an EnumS1D value from hardware. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    template <typename Tenum>
    void ReadProperty (int property_id, UTL::EnumS1D<Tenum>& value, const UTL::EnumS1D<Tenum>& sim_value) const
    {
      Read <UTL_PROPERTY_ENUM_S1D<Tenum>, UTL::EnumS1D<Tenum>, Tenum> (property_id, UTL_PROPERTY_VALUE_ENUM_S1D, value, (Tenum)0, sim_value);
    }

    /// Reads an EnumM value from hardware. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    template <typename Tenum>
    void ReadProperty (int property_id, UTL::EnumM<Tenum>& value, const UTL::EnumM<Tenum>& sim_value) const
    {
      Read <UTL_PROPERTY_ENUM_M<Tenum>, UTL::EnumM<Tenum>, Tenum> (property_id, UTL_PROPERTY_VALUE_ENUM_M, value, (Tenum)0, sim_value);
    }

    /// Reads an EnumM1D value from hardware. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    template <typename Tenum>
    void ReadProperty (int property_id, const UTL::PinML& pins, UTL::EnumM1D<Tenum>& value, const UTL::EnumM1D<Tenum>& sim_value) const
    {
      Read <UTL_PROPERTY_ENUM_PM1D<Tenum>, UTL::EnumM1D<Tenum>, Tenum> (property_id, UTL_PROPERTY_VALUE_ENUM_PM1D, value, value.GetSize(1), pins, (Tenum)0, sim_value);
    }

    /// Reads an EnumM1D value from hardware for a pin-based property. The sim_value is returned right back in simulator mode unless it's equal to UTL_VOID.
    template <typename Tenum>
    void ReadProperty (int property_id, const utl_IPinML& pins, UTL::EnumM1D<Tenum>& value, const UTL::EnumM1D<Tenum>& sim_value) const
    {
      Read <UTL_PROPERTY_ENUM_PM1D<Tenum>, UTL::EnumM1D<Tenum>, Tenum> (property_id, UTL_PROPERTY_VALUE_ENUM_PM1D, value, value.GetSize(1), pins, sim_value);
    }


    /// Validates an IntS value. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::IntS& value) const;
    /// Validates an IntS1D value. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::IntS1D& value) const;
    /// Validates an IntS2D value. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::IntS2D& value) const;
    /// Validates an IntM value. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::IntM& value) const;
    /// Validates an IntM1D value. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::IntM1D& value) const;
    /// Validates an IntM2D value. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::IntM2D& value) const;
    /// Validates an IntM1D value for a pin-based property. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::PinML& pins, const UTL::IntM1D& value) const;
    /// Validates an IntM2D value for a pin-based property. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::PinML& pins, const UTL::IntM2D& value) const;

    /// Validates an IntM1D value for a pin-based property. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const utl_IPinML& pins, const UTL::IntM1D& value) const;

    /// Validates an IntM2D value for a pin-based property. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const utl_IPinML& pins, const UTL::IntM2D& value) const;

    /// Validates an UnsignedS value. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::UnsignedS& value) const;
    /// Validates an UnsignedS1D value. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::UnsignedS1D& value) const;
    /// Validates an UnsignedS2D value. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::UnsignedS2D& value) const;
    /// Validates an UnsignedM value. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::UnsignedM& value) const;
    /// Validates an UnsignedM2D value. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::UnsignedM1D& value) const;
    /// Validates an UnsignedM2D value. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::UnsignedM2D& value) const;

    /// Validates an UnsignedM1D value for a pin-based property. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::PinML& pins, const UTL::UnsignedM1D& value) const;

    /// Validates an UnsignedM2D value for a pin-based property. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::PinML& pins, const UTL::UnsignedM2D& value) const;

    /// Validates an UnsignedM1D value for a pin-based property. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const utl_IPinML& pins, const UTL::UnsignedM1D& value) const;

    /// Validates an UnsignedM2D value for a pin-based property. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const utl_IPinML& pins, const UTL::UnsignedM2D& value) const;

    /// Validates a FloatS value. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::FloatS& value) const;
    /// Validates a FloatS2D value. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::FloatS1D& value) const;
    /// Validates a FloatS2D value. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::FloatS2D& value) const;
    /// Validates a FloatM value. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::FloatM& value) const;
    /// Validates a FloatM1D value. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::FloatM1D& value) const;
    /// Validates a FloatM2D value. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::FloatM2D& value) const;
    /// Validates a FloatM1D value for a pin-based property. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::PinML& pins, const UTL::FloatM1D& value) const;
    /// Validates a FloatM2D value for a pin-based property. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::PinML& pins, const UTL::FloatM2D& value) const;
    /// Validates a FloatM1D value for a pin-based property. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const utl_IPinML& pins, const UTL::FloatM1D& value) const;

    /// Validates a FloatM2D value for a pin-based property. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const utl_IPinML& pins, const UTL::FloatM2D& value) const;

    /// Validates a BoolS value. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::BoolS& value) const;
    /// Validates a BoolS1D value. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::BoolS1D& value) const;
    /// Validates a BoolS2D value. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::BoolS2D& value) const;
    /// Validates a BoolM value. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::BoolM& value) const;
    /// Validates a BoolM1D value. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::BoolM1D& value) const;
    /// Validates a BoolM2D value. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::BoolM2D& value) const;
    /// Validates a BoolM1D value for a pin-based property. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::PinML& pins, const UTL::BoolM1D& value) const;
    /// Validates a BoolM2D value for a pin-based property. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::PinML& pins, const UTL::BoolM2D& value) const;
    /// Validates a BoolM1D value for a pin-based property. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const utl_IPinML& pins, const UTL::BoolM1D& value) const;
    /// Validates a BoolM2D value for a pin-based property. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const utl_IPinML& pins, const UTL::BoolM2D& value) const;

    /// Validates a StringS value. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::StringS& value) const;

    /// Validates a StringS1D value. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::StringS1D& value) const;
    /// Validates a StringS2D value. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::StringS2D& value) const;

    /// Validates a StringM value. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::StringM& value) const;

    /// Validates a StringM1D value. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::StringM1D& value) const;
    /// Validates a StringM2D value. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::StringM2D& value) const;

    /// Validates a StringM1D value for a pin-based property. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::PinML& pins, const UTL::StringM1D& value) const;
    /// Validates a StringM2D value for a pin-based property. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::PinML& pins, const UTL::StringM2D& value) const;
    /// Validates a StringM1D value for a pin-based property. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const utl_IPinML& pins, const UTL::StringM1D& value) const;

    /// Validates a StringM2D value for a pin-based property. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const utl_IPinML& pins, const UTL::StringM2D& value) const;


    /// Validates a BasicVar value. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::BasicVar& value) const;

    /// Validates a PinM value. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::PinM& value) const;
    /// Validates a PinML value. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::PinML& value) const;
    /// Validates an int value. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const int& value) const;
    /// Validates an int value for a pin-based property. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::PinML& pins, const int& value) const;

    /// Validates an int value for a pin-based property. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const utl_IPinML& pins, const int& value) const;

    /// Validates a structure. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL_GENERIC_STRUCT& value) const;

    bool ValidatePropertyPerDriverList(int property_id, const UTL_GENERIC_STRUCT& value, const UTL_PIN2DRIVER_LIST& drivers);

    /// Validates a structure for a pin-based property. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const UTL::PinML& pins, const UTL_GENERIC_STRUCT& value) const;

    /// Validates a structure for a pin-based property. Returns true if the value is valid.
    bool ValidateProperty (int property_id, const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;

    /// Validates an EnumS value. Returns true if the value is valid.
    template <typename Tenum> 
    bool ValidateProperty (int property_id, const UTL::EnumS<Tenum>& value) const
    { 
      return Validate <UTL_PROPERTY_ENUM_S<Tenum>, UTL::EnumS<Tenum> > (property_id, UTL_PROPERTY_VALUE_ENUM_S, value); 
    }

    /// Validates an EnumS1D value. Returns true if the value is valid.
    template <typename Tenum> 
    bool ValidateProperty (int property_id, const UTL::EnumS1D<Tenum>& value) const
    { 
      return Validate <UTL_PROPERTY_ENUM_S1D<Tenum>, UTL::EnumS1D<Tenum> > (property_id, UTL_PROPERTY_VALUE_ENUM_S1D, value); 
    }

    /// Validates an EnumM value. Returns true if the value is valid.
    template <typename Tenum> 
    bool ValidateProperty (int property_id, const UTL::EnumM<Tenum>& value) const
    { 
      return Validate <UTL_PROPERTY_ENUM_M<Tenum>, UTL::EnumM<Tenum> > (property_id, UTL_PROPERTY_VALUE_ENUM_M, value); 
    }

    /// Validates an EnumM1D value for a pin-based property. Returns true if the value is valid.
    template <typename Tenum>
    bool ValidateProperty (int property_id, const UTL::PinML& pins, const UTL::EnumM1D<Tenum>& value) const
    {
      return Validate <UTL_PROPERTY_ENUM_PM1D<Tenum>, UTL::EnumM1D<Tenum>, UTL::EnumM<Tenum> > (property_id, UTL_PROPERTY_VALUE_ENUM_PM1D, value, value.GetSize(1), pins);
    }

    /// Validates an EnumM1D value for a pin-based property. Returns true if the value is valid.
    template <typename Tenum>
    bool ValidateProperty (int property_id, const utl_IPinML& pins, const UTL::EnumM1D<Tenum>& value) const
    {
      return Validate <UTL_PROPERTY_ENUM_PM1D<Tenum>, UTL::EnumM1D<Tenum> > (property_id, UTL_PROPERTY_VALUE_ENUM_PM1D, value, value.GetSize(1), pins);
    }

    // Invalid context (e.g. bus sequence or stored state recording)
    bool InvalidContext(const UTL_PROPERTY* property) const;

    /// Obtains the constraints for an IntS type of property.
    void GetPropertyConstraints (int property_id, UTL::IntS& min, UTL::IntS& max) const;

    /// Obtains the constraints for an IntM1D type of pin-based property. The constraints for all sites are superumposed.
    void GetPropertyConstraints (int property_id, const UTL::PinML& pins, UTL::IntS1D& min, UTL::IntS1D& max) const;

    /// Obtains the constraints for an IntM1D type of pin-based property. The constraints for all sites are superumposed.
    void GetPropertyConstraints (int property_id, const utl_IPinML& pins, UTL::IntS1D& min, UTL::IntS1D& max) const;
    /// Obtains the overall constraints for an IntM1D type of pin-based property for a given hardware type.
    bool GetPropertyConstraints (int property_id, int hardware_type_id, int& min, int& max) const;

    /// Obtains the constraints for an UnsignedS type of property.
    void GetPropertyConstraints (int property_id, UTL::UnsignedS& min, UTL::UnsignedS& max) const;

    /// Obtains the constraints for an UnsignedM1D type of pin-based property. The constraints for all sites are superumposed.
    void GetPropertyConstraints (int property_id, const UTL::PinML& pins, UTL::UnsignedS1D& min, UTL::UnsignedS1D& max) const;

    /// Obtains the constraints for an UnsignedM1D type of pin-based property. The constraints for all sites are superumposed.
    void GetPropertyConstraints (int property_id, const utl_IPinML& pins, UTL::UnsignedS1D& min, UTL::UnsignedS1D& max) const;
    /// Obtains the overall constraints for an UnsignedM1D type of pin-based property for a given hardware type.
    bool GetPropertyConstraints (int property_id, int hardware_type_id, unsigned int& min, unsigned int& max) const;


    /// Obtains the constraints for a FloatS type of property.
    void GetPropertyConstraints (int property_id, UTL::FloatS& min, UTL::FloatS& max) const;
    /// Obtains the constraints for a FloatM1D type of pin-based property. The constraints for all sites are superumposed.
    void GetPropertyConstraints (int property_id, const UTL::PinML& pins, UTL::FloatS1D& min, UTL::FloatS1D& max) const;

    /// Obtains the constraints for a FloatM1D type of pin-based property. The constraints for all sites are superumposed.
    void GetPropertyConstraints (int property_id, const utl_IPinML& pins, UTL::FloatS1D& min, UTL::FloatS1D& max) const;

    /// Obtains the overall constraints for a FloatM1D type of pin-based property for a given hardware type.
    bool GetPropertyConstraints (int property_id, int hardware_type_id, double& min, double& max) const;


    /// Obtains the constraints for a FloatM1D type of pin-based property. 
    /** The constraints for the sites are kept separate and the biggest one by absolute 
        value is returned as well. */
	void GetOverallConstraints (const utl_IPinML& pins, int property_id, UTL::PINTYPE_CONSTRAINT_TYPE cs_type,
                            	UTL::FloatM1D& cs_min, UTL::FloatM1D& cs_max, 
                                UTL::FloatM1D& cs_abs) const;

	//------------------------------------------------------------------------------------------------
	/// Hardware type scope
	/** This object forces a hardware type scoping for the given property manager.
        This triggers the DriverList to be filtered to the pins handled by the property manager to forced hwType. */
	class FORCE_HWTYPE_SCOPE {
	public:
		/// Constructor - it sets the specified hardware type as current for the given property manager.
		FORCE_HWTYPE_SCOPE(const UTL_PROPERTY_MANAGER*, int hwtype = UTL_INVALID_HARDWARE_TYPE);
		/// Destructor - restores the current hardware type before the instantiation of this object.
		~FORCE_HWTYPE_SCOPE();

		const UTL_PIN2DRIVER_LIST &GetDriverList(const PinML& pins);

	private:
		const UTL_PROPERTY_MANAGER *PM;
		FORCE_HWTYPE_SCOPE *prevScope;
		int hwTypeToForce;
		UTL_PIN2DRIVER_LIST forcedDrivers;

		FORCE_HWTYPE_SCOPE();		// disable default constructor
		FORCE_HWTYPE_SCOPE(const FORCE_HWTYPE_SCOPE&);		// disable copy constructor
		FORCE_HWTYPE_SCOPE &operator=(const FORCE_HWTYPE_SCOPE&);		// disable copy
	};

  private:
	//------------------------------------------------------------------------------------------------
    // ***** methods *****

    // Get (create if necessary) list of drivers for a pin list
    const UTL_PIN2DRIVER_LIST& GetDriverList (const UTL::PinML& pins,
    						   LTXC::Core::HWContext &hwc=LTXC::Core::HWContext::getCurrentThreadHWContext()) const;

    // InvalidUserFunctionCall
    bool InvalidUserFunctionCall(int property_id) const;

    // InvalidPropertyID
    bool InvalidPropertyID(int property_id) const;

    // InconsistentDataSize
    bool InconsistentDataSize(int property_id, int value_size, int pin_size) const;

    // InconsistentDataSize
    bool InconsistentDataSize(int property_id, int value_size, int pin_size, const UTL::PinML& pins) const;

    // InconsistentDataType
    bool InconsistentDataType(int property_id, int property_type, int value_type) const;

    // InconsistentDataTypeButBasicVarS
    bool InconsistentDataTypeButBasicVarS(int property_id, int property_type, int value_type) const;

    // PropertyNotFound
    void PropertyNotFound(int property_id, UTL_DRIVER* driver) const;

    // PropertyNotFoundNoErrorInGlobalDriver
    void PropertyNotFoundNoErrorInGlobalDriver(int property_id, UTL_DRIVER* driver) const;

	//-------------------------------------------------------------------------
	// Property ExecutionHandler, supporting threading
	class ExecHandler {
    public:
		//-------------------------------------------------------------------------
		class ValueHandle {
			void _basicVarExpand(UTL::BasicVar&);
		protected:
			template <class T>
			bool _expand(T &val) { 
				_basicVarExpand(val); 
				return true;
			}

			bool _expand(int &val) { 
				return false;
			}
			bool _expand(UTL_GENERIC_STRUCT &val) { 
#if 0
				return false;
#else
				return true;
#endif
			}

		public:
			ValueHandle();
			~ValueHandle();
			virtual bool expandForReturn() { return false; }
		private: // Disallow copies of any kind.
			ValueHandle(const ValueHandle&);
			ValueHandle &operator=(const ValueHandle&);
		};

    private:
		//-------------------------------------------------------------------------

		const UTL_PROPERTY_MANAGER &_propManager;
		LTXC::Core::HWContext &_parContext; // Context to roll accumulated usDelay into.
		const int _propId;
		ValueHandle &_vHandle;
		const UTL::PinML *_utlPins;
		UTL_PROPERTY_MANAGER::FORCE_HWTYPE_SCOPE *_forceScope;

	public:
		typedef enum { WrAct, RdAct, GetAct } ActionType;
		//-------------------------------------------------------------------------
		class Action : public LTXC::Cosmos::FutureData { // REM this is a managed object.
		protected:
			const ExecHandler &_parent;
			LTXC::Cosmos::BitMask _sites;  // Sites to run with.
			UTL_DRIVER &_driver;
			LTXC::Cosmos::MicroSecDelay _remDly; // Remaining delay to rollup to parent.

			virtual void executeAction() =0; // === Threading code.
			virtual ~Action(); // Protected so only deleteable by base-class destroy method.
		public:
			Action(const ExecHandler&, UTL_DRIVER&);
			UTL_DRIVER &driver() const { return _driver; }
			virtual UTL_PROPERTY &property() const =0;
			void doDirect(bool); // Direct execution in current thread with current SiteMask.
			virtual void filterToResource(const LTXC::Core::Resource&) {}
            virtual const utl_IPinML *getIPinML() const { return 0; }
			LTXC::Cosmos::MicroSecDelay &remainingDly() { return _remDly; }
            virtual bool canMerge(const Action &rhs, bool mustBackground=false);
            virtual bool canBackground() const { return false; }
            virtual ActionType actType() const =0;
		private:
			void UserCode(); // Method called by FutureData when assigned an active thread.

			// Disallow copies of any kind.
			Action(const Action&);
			Action &operator=(const Action&);
		};
		typedef LTXC::Cosmos::ManagedObjectPointer<Action> ActionPtr;

		//-------------------------------------------------------------------------
		//-------------------------------------------------------------------------
		ExecHandler(const UTL_PROPERTY_MANAGER &, LTXC::Core::HWContext &,
		            int id, UTL_AutoTuneData *autoTuneData, ValueHandle &, 
					const UTL::PinML *p = 0);
		~ExecHandler();

		bool isThreadingEnabled(UTL_PROPERTY*, ActionType) const;

		void serialAct(ActionPtr item) { addAction(false, item); }
		void threadAct(ActionPtr item) { addAction(true,  item); }
		void threadAct(ActionPtr item, const LTXC::Core::Resource &filter) {
			item->filterToResource(filter);
			addAction(true,  item); }
		void waitForDone();

	private: 
		// The ThreadTable for the property.
		LTXC::Cosmos::FutureData::Table _threadTbl; // Actions to execute on threads.
		LTXC::Cosmos::FutureData::Table _serialTbl; // Actions to execute serially in calling thread.
		void addAction(bool, ActionPtr);
        int _cpuBound; // Number of threadable entries that are CPU bound.

		LTXC::Cosmos::AutoTune *autoTune;

        LTXC::Cosmos::CpuTickTime _startTime;
        LTXC::Cosmos::CpuTickTime _triggerTime;
        LTXC::Cosmos::CpuTickTime _mergeTime;

		// Disallow copies of any kind.
		ExecHandler(const ExecHandler&);
		ExecHandler &operator=(const ExecHandler&);
	};

	//-----------------------------------------------------------------------
	// Helper objects.
	template <typename Tvalue> class ConstValHandler : public ExecHandler::ValueHandle {
		const Tvalue &_ref;
		Tvalue *_rounder; // rounded value must last till all threads have finished.
	public:
	    ConstValHandler(const Tvalue &val) : _ref(val), _rounder(0) { }
		~ConstValHandler() { if (_rounder) delete _rounder; }

		Tvalue &rounder() {
			if (!_rounder) _rounder = new Tvalue(_ref);
			return *_rounder;
		}
		const Tvalue &get() const {
			if (_rounder) return *_rounder;
			return _ref;
		}
		const Tvalue &orig() const {
			return _ref;
		}
		bool expandForReturn() {
			return true; // Nothing to do for const variable.
		} 
	private: // Disallow copies of any kind.
		ConstValHandler(const ConstValHandler&);
		ConstValHandler &operator=(const ConstValHandler&);
	};

	template <typename Tvalue> class ReturnValHandler : public ExecHandler::ValueHandle {
		Tvalue &_ref;
	public:
	    ReturnValHandler(Tvalue &val) : _ref(val) { }
		~ReturnValHandler() { }

		const Tvalue &get() const {
			return _ref;
		}
		Tvalue &access() {
			return _ref;
		}
		bool expandForReturn() {
			return _expand(_ref);
		} 
	private: // Disallow copies of any kind.
		ReturnValHandler(const ReturnValHandler&);
		ReturnValHandler &operator=(const ReturnValHandler&);
	};

	//-----------------------------------------------------------------------
	// Access specific threading objects.
	template <typename Tproperty, typename Tvalue>
		class ExecWrite : public ExecHandler::Action {
		Tproperty &_prop;
		ConstValHandler<Tvalue> &_val;
		//-----------------------------------------------------------------------
		UTL_PROPERTY &property() const { return _prop; }
		void executeAction() { // This runs in a thread and MUST BE THREAD_SAFE.
			_prop.Write(_val.get()); }
		//-----------------------------------------------------------------------
		virtual ~ExecWrite() { } // Only deleteable by base-class destroy method.
        bool canBackground() const { return property().IsBackgroundTask(UTL_PROPERTY_BACKGROUND_WRITE); }
        ExecHandler::ActionType actType() const { return ExecHandler::WrAct; }
	public:
	ExecWrite(const ExecHandler &h, UTL_DRIVER &d, Tproperty &p, ConstValHandler<Tvalue> &v):
		Action(h,d), _prop(p), _val(v) {
		}
	private: // Disallow copies of any kind.
		ExecWrite(const ExecWrite&);
		ExecWrite &operator=(const ExecWrite&);
	};
	//-----------------------------------------------------------------------
	template <typename Tproperty, typename Tvalue>
		class ExecRead : public ExecHandler::Action {
		Tproperty &_prop;
		ReturnValHandler<Tvalue> &_val;
		//-----------------------------------------------------------------------
		UTL_PROPERTY &property() const { return _prop; }
		void executeAction() { // This runs in a thread and MUST BE THREAD_SAFE.
			_prop.Read(_val.access()); }
		//-----------------------------------------------------------------------
		virtual ~ExecRead() { } // Only deleteable by base-class destroy method.
        bool canBackground() const { return property().IsBackgroundTask(UTL_PROPERTY_BACKGROUND_READ); }
        ExecHandler::ActionType actType() const { return ExecHandler::RdAct; }
	public:
	ExecRead(const ExecHandler &h, UTL_DRIVER &d, Tproperty &p, ReturnValHandler<Tvalue> &v):
		Action(h,d), _prop(p), _val(v) {
		}
	private: // Disallow copies of any kind.
		ExecRead(const ExecRead&);
		ExecRead &operator=(const ExecRead&);
	};
	//-----------------------------------------------------------------------
	template <typename Tproperty, typename Tvalue>
		class ExecPinWrite : public ExecHandler::Action {
		Tproperty &_prop;
		ConstValHandler<Tvalue> &_val;
		utl_IPinML _pins;
		//-----------------------------------------------------------------------
		UTL_PROPERTY &property() const { return _prop; }
		void executeAction() { // This runs in a thread and MUST BE THREAD_SAFE.
			_prop.Write(pins(), _val.get()); }
		//-----------------------------------------------------------------------
		virtual ~ExecPinWrite() { } // Only deleteable by base-class destroy method.
        bool canBackground() const { return property().IsBackgroundTask(UTL_PROPERTY_BACKGROUND_WRITE); }
        ExecHandler::ActionType actType() const { return ExecHandler::WrAct; }
	public:
	ExecPinWrite(const ExecHandler &h, UTL_DRIVER &d, Tproperty &p, ConstValHandler<Tvalue> &v, 
				 const utl_IPinML &i):
		Action(h,d), _prop(p), _val(v), _pins(i) {
		}
		void filterToResource(const LTXC::Core::Resource &rsrc) {
			_pins.FilterToTesterBusRsrc(rsrc);
		}
		const utl_IPinML &pins() const { return _pins; }
        const utl_IPinML *getIPinML() const { return &_pins; }
	private: // Disallow copies of any kind.
		ExecPinWrite(const ExecPinWrite&);
		ExecPinWrite &operator=(const ExecPinWrite&);
	};
	//-----------------------------------------------------------------------
	template <typename Tproperty, typename Tvalue>
		class ExecPinGet : public ExecHandler::Action {
		Tproperty &_prop;
		ReturnValHandler<Tvalue> &_val;
		utl_IPinML _pins;
		//-----------------------------------------------------------------------
		UTL_PROPERTY &property() const { return _prop; }
		void executeAction() { // This runs in a thread and MUST BE THREAD_SAFE.
			_prop.Get(pins(), _val.access()); }
		//-----------------------------------------------------------------------
		virtual ~ExecPinGet() { } // Only deleteable by base-class destroy method.
        ExecHandler::ActionType actType() const { return ExecHandler::GetAct; }
	public:
	ExecPinGet(const ExecHandler &h, UTL_DRIVER &d, Tproperty &p, ReturnValHandler<Tvalue> &v,
			   const utl_IPinML &i):
		Action(h,d), _prop(p), _val(v), _pins(i) {
		}
		void filterToResource(const LTXC::Core::Resource &rsrc) {
			_pins.FilterToTesterBusRsrc(rsrc);
		}
		const utl_IPinML &pins() const { return _pins; }
        const utl_IPinML *getIPinML() const { return &_pins; }
	private: // Disallow copies of any kind.
		ExecPinGet(const ExecPinGet&);
		ExecPinGet &operator=(const ExecPinGet&);
	};
	//-----------------------------------------------------------------------
	template <typename Tproperty, typename Tvalue>
		class ExecPinRead : public ExecHandler::Action {
		Tproperty &_prop;
		ReturnValHandler<Tvalue> &_val;
		utl_IPinML _pins;
		//-----------------------------------------------------------------------
		UTL_PROPERTY &property() const { return _prop; }
		void executeAction() { // This runs in a thread and MUST BE THREAD_SAFE.
			_prop.Read(pins(), _val.access()); }
		//-----------------------------------------------------------------------
		virtual ~ExecPinRead() { } // Only deleteable by base-class destroy method.
        bool canBackground() const { return property().IsBackgroundTask(UTL_PROPERTY_BACKGROUND_READ); }
        ExecHandler::ActionType actType() const { return ExecHandler::RdAct; }
	public:
	ExecPinRead(const ExecHandler &h, UTL_DRIVER &d, Tproperty &p, ReturnValHandler<Tvalue> &v,
				const utl_IPinML &i):
		Action(h,d), _prop(p), _val(v), _pins(i) {
		}
		void filterToResource(const LTXC::Core::Resource &rsrc) {
			_pins.FilterToTesterBusRsrc(rsrc);
		}
		const utl_IPinML &pins() const { return _pins; }		
        const utl_IPinML *getIPinML() const { return &_pins; }
	private: // Disallow copies of any kind.
		ExecPinRead(const ExecPinRead&);
		ExecPinRead &operator=(const ExecPinRead&);
	};

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Write
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    template <typename Tproperty, typename Tvalue>
    void Write (int property_id, UTL_PROPERTY_VALUE_TYPE value_type, const Tvalue& sv) const
    {
	  LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
	  ConstValHandler<Tvalue> value(sv); // Wrap input with value handler, needed for rounding support.
	  ExecHandler execHandler(*this, hwc, property_id, &utlAutoTuneDataWrite, value);

      // check property id
      if (InvalidPropertyID(property_id))
		return;

      // check user function call
      if (InvalidUserFunctionCall(property_id))
		return;

      UTL_PROPERTY_MANAGER::StuffContext stuffer(hwc, this, 0);
      // for each registered driver
      const DriverList &drivers(GetRegisteredDrivers());
      for(DriverList::const_iterator idriver(drivers.begin()),
			  etr(drivers.end()); idriver != etr ; ++idriver) {

		UTL_DRIVER *currDriver(*idriver);

        // check driver mode and skip it if validation
        if (currDriver->GetDriverMode() == UTL_DRIVER_MODE_VALIDATION)
          continue;

        // get property object
        Tproperty* property(static_cast<Tproperty*>(currDriver->GetProperty(property_id)));

        // check property
        if (!property) {
          PropertyNotFoundNoErrorInGlobalDriver (property_id, currDriver);
          continue;
        }

		// save current driver
		stuffer.updateDriver(currDriver);

        // Store driver hwType for profiler
        AccessedHWTypes += currDriver->GetInstalledHWType(); 

        // check if the property is supported in sequences
        if (InvalidContext(property))
          return;

        // check data type against property type
        if (InconsistentDataTypeButBasicVarS(property_id, property->GetValueType(), value_type))
          return;

		// validate value if applicable
		if (GetPropertyValidation(property))
		  if (!(property->Validate(value.get())))
			return;

		// write value if runtime
		if (GetProgramRunning() && property->HasWrite()) {
          if (!execHandler.isThreadingEnabled(property,ExecHandler::WrAct)) {
            //execHandler.serialAct(new ExecWrite<Tproperty,Tvalue>(execHandler, *currDriver, *property, value));
            property->Write(value.get()); // Execute directly to eliminate overhead
          }
		  else
            execHandler.threadAct(new ExecWrite<Tproperty,Tvalue>(execHandler, *currDriver, *property, value)); 
		}
		else // set cache if entry mode or no write
		  if (property->HasCache())
			property->SetCache(value.get());
      }
	  execHandler.waitForDone();
	  
      if(IsVirtualTestDriverActive()) //checks if the VT driver is there and not suspended
      {
        Tproperty* property(static_cast<Tproperty*>(VTDriver->GetProperty(property_id)));
	
	//checks if the VT driver has the corresponding property
	if (property)
	  property->Write(value.get());
      }
    }

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Write (PinML version)
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    template <typename Tproperty, typename Tvalue, typename Tvalid>
    void Write (int property_id, UTL_PROPERTY_VALUE_TYPE value_type, const Tvalue& sv, int size, const UTL::PinML& pins) const
    {
	  LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
      ConstValHandler<Tvalue> value(sv); // Wrap input with value handler, needed for rounding support.
	  ExecHandler execHandler(*this, hwc, property_id, &utlAutoTuneDataWrite1, value, &pins);

      // check property id
      if (InvalidPropertyID(property_id))
        return;

      // check user function call
      if (InvalidUserFunctionCall(property_id))
        return;

      // check data size against num of pins
      if (InconsistentDataSize(property_id, size, pins.GetNumPins(), pins))
        return;

      // check if num pins < 0 and if in param check SPR140823
      if (pins.GetNumPins() == 0 && !GetProgramRunning())
        return;
      
      UTL_PROPERTY_MANAGER::StuffContext stuffer(hwc, this, 0, &pins);
      // loop through each driver
      const UTL_PIN2DRIVER_LIST &drivers(GetDriverList(pins, hwc));
      for(UTL_PIN2DRIVER_LIST::const_iterator idriver(drivers.begin()),
			  etr(drivers.end()); idriver != etr ; ++idriver) {

		UTL_DRIVER *currDriver((*idriver).Driver);
        const utl_IPinML &utl_pins((*idriver).Pins);

        // get property object
        Tproperty* property(static_cast<Tproperty*>(currDriver->GetProperty(property_id)));

        // check property
        if (!property) {
          PropertyNotFound (property_id, currDriver);
          continue;
        }

		// save current driver
		stuffer.updateDriver(currDriver);

        // Store driver hwType for profiler
        AccessedHWTypes += utl_pins.GetAllTypes();

        // check if the property is supported in sequences
        if (InvalidContext(property))
          return;

        // check data type against property type
        if (InconsistentDataType(property_id, property->GetValueType(), value_type))
          return;

		// validate value if applicable
		if (GetPropertyValidation(property))
		  if (!(property->Validate(utl_pins, value.get()))) {
			ExtendedValidate<Tproperty, Tvalue, Tvalid>(property_id, pins, value.get());
			return;
		  }

		// write value if runtime
		if (GetProgramRunning() && property->HasWrite()) {
          if (!execHandler.isThreadingEnabled(property,ExecHandler::WrAct)) {
            //execHandler.serialAct(new ExecPinWrite<Tproperty,Tvalue>(execHandler, *currDriver, *property, value, utl_pins));
            property->Write(utl_pins, value.get()); // Execute directly to eliminate overhead
          }
		  else
			for(LTXC::Core::SegmentRsrcIter segItr(utl_pins.GetFilteredTesterBusResource()); ! segItr.atEnd(); ++segItr)
              execHandler.threadAct(new ExecPinWrite<Tproperty,Tvalue>(execHandler, *currDriver, *property, value, utl_pins), *segItr);
		}
		else // set cache if entry mode or no write
		  if (property->HasCache())
			property->SetCache(utl_pins, value.get());
      }
	  execHandler.waitForDone();

      // Extended validation
      ExtendedValidate<Tproperty, Tvalue, Tvalid>(property_id, pins, value.get());
      
      if(IsVirtualTestDriverActive()) //checks if the VT driver is there and not suspended
      {
        Tproperty* property(static_cast<Tproperty*>(VTDriver->GetProperty(property_id)));
	
	//checks if the VT driver has the corresponding property
	if (property)
	{
	  utl_IPinML utl_ipins = UTL_GetInternalPinML(pins);
	  utl_ipins.DisableInvalidPins();
	  property->Write(utl_ipins, value.get());
	}
      }
    }
    
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Write (utl_IPinML version)
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    template <typename Tproperty, typename Tvalue>
    void Write (int property_id, UTL_PROPERTY_VALUE_TYPE value_type, const Tvalue& sv, int size, const utl_IPinML& pins) const
    {
	  LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
	  ConstValHandler<Tvalue> value(sv); // Wrap input with value handler, needed for rounding support.
	  ExecHandler execHandler(*this, hwc, property_id, &utlAutoTuneDataWrite2, value);

      // check property id
      if (InvalidPropertyID(property_id))
        return;

      // check user function call
      if (InvalidUserFunctionCall(property_id))
        return;

      // check data size against num of pins
      if (InconsistentDataSize(property_id, size, pins.GetNumPins()))
        return;

	  // get property object
      Tproperty *property(0);
	  UTL_DRIVER *currDriver(GetDriver(hwc)); // GetDriver currentThread is using.
	  if (currDriver != 0)
		  property = static_cast<Tproperty*>(currDriver->GetProperty(property_id));

      // check property
      if (!property)
        return PropertyNotFound (property_id, currDriver);

      // Store driver hwType for profiler
      AccessedHWTypes += (currDriver->GetHWTypeFilter() * pins.GetAllTypes());

      // check if the property is supported in sequences
      if (InvalidContext(property))
        return;

      // check data type against property type
      if (InconsistentDataType(property_id, property->GetValueType(), value_type))
        return;

	  // validate value if applicable
	  if (GetPropertyValidation(property))
		if (!(property->Validate(pins, value.get())))
		  return;

	  // write value if runtime
	  if (GetProgramRunning() && property->HasWrite()) {
		if (!execHandler.isThreadingEnabled(property,ExecHandler::WrAct))
		  property->Write(pins, value.get()); // No DriverLoop, execute directly
		else
		  for(LTXC::Core::SegmentRsrcIter segItr(pins.GetFilteredTesterBusResource()); ! segItr.atEnd(); ++segItr)
            execHandler.threadAct(new ExecPinWrite<Tproperty,Tvalue>(execHandler, *currDriver, *property, value, pins), *segItr);
	  }
	  else // set cache if entry mode or no write
		if (property->HasCache())
		  property->SetCache(pins, value.get());

	  execHandler.waitForDone();
	  
      if(IsVirtualTestDriverActive()) //checks if the VT driver is there and not suspended
      {
        Tproperty* property(static_cast<Tproperty*>(VTDriver->GetProperty(property_id)));
	
	//checks if the VT driver has the corresponding property
	if (property)
	  property->Write(pins, value.get());
      }
    }
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Write (generic version)
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    template <typename Tproperty, typename Tvalue>
    void WriteGeneric(int property_id, UTL_PROPERTY_VALUE_TYPE value_type, const Tvalue& sv) const
    {
	  LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
	  ConstValHandler<Tvalue> value(sv); // Wrap input with value handler, needed for rounding support.
	  ExecHandler execHandler(*this, hwc, property_id, &utlAutoTuneDataWrite3, value);

      // check property id
      if (InvalidPropertyID(property_id))
        return;

      // check user function call
      if (InvalidUserFunctionCall(property_id))
        return;

      UTL_PROPERTY_MANAGER::StuffContext stuffer(hwc, this, 0);
      // for each registered driver
      const DriverList &drivers(GetRegisteredDrivers());
      for(DriverList::const_iterator idriver(drivers.begin()),
			  etr(drivers.end()); idriver != etr ; ++idriver) {
		UTL_DRIVER *currDriver(*idriver);

        // check driver mode and skip it if validation
        if (currDriver->GetDriverMode() == UTL_DRIVER_MODE_VALIDATION)
          continue;

        // get property object and check it
        Tproperty* property(static_cast<Tproperty*>(currDriver->GetProperty(property_id)));

        // check property
        if (!property) {
          PropertyNotFoundNoErrorInGlobalDriver (property_id, currDriver);
          continue;
        }

		// save current driver
		stuffer.updateDriver(currDriver);

        // Store driver hwType for profiler
        AccessedHWTypes += currDriver->GetInstalledHWType(); 

        // check if the property is supported in sequences
        if (InvalidContext(property))
          return;

        // check data type against property type
        if (InconsistentDataType(property_id, property->GetValueType(), value_type))
          return;

        // validate value if applicable
        if (GetPropertyValidation(property))
		  if (!(property->Validate(value.get())))
            return;

        // write value if runtime
        if (GetProgramRunning() && property->HasWrite()) {
          if (!execHandler.isThreadingEnabled(property,ExecHandler::WrAct)) {
            //execHandler.serialAct(new ExecWrite<Tproperty,Tvalue>(execHandler, *currDriver, *property, value));
            property->Write(value.get()); // Execute directly to eliminate overhead
          }
		  else
			execHandler.threadAct(new ExecWrite<Tproperty,Tvalue>(execHandler, *currDriver, *property, value));
		}
        else // set cache if entry mode or no write
		  if (property->HasCache())
			property->SetCache(value.get());
      }
      
      execHandler.waitForDone();
      
      if(IsVirtualTestDriverActive()) //checks if the VT driver is there and not suspended
      {
	Tproperty* property(static_cast<Tproperty*>(VTDriver->GetProperty(property_id)));
	
	//checks if the VT driver has the corresponding property
	if (property)
	  property->Write(value.get());
      }
    }

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Write PerDriverList (generic version)
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    template <typename Tproperty, typename Tvalue>
    void WriteGenericPerDriverList(int property_id, UTL_PROPERTY_VALUE_TYPE value_type, const Tvalue& sv, const UTL_PIN2DRIVER_LIST& drivers) const
    {
	  LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
	  ConstValHandler<Tvalue> value(sv); // Wrap input with value handler, needed for rounding support.
	  ExecHandler execHandler(*this, hwc, property_id, &utlAutoTuneDataWrite4, value);

      // check property id
      if (InvalidPropertyID(property_id))
        return;

      // check user function call
      if (InvalidUserFunctionCall(property_id))
        return;

      UTL_PROPERTY_MANAGER::StuffContext stuffer(hwc, this, 0);
      // for all drivers in the list
      for(UTL_PIN2DRIVER_LIST::const_iterator idriver(drivers.begin()),
			  etr(drivers.end()); idriver != etr ; ++idriver) {

		UTL_DRIVER *currDriver((*idriver).Driver);
        if (!currDriver)
          continue;  // check driver is valid, if not skip it

        // check driver mode and skip it if validation
        if (currDriver->GetDriverMode() == UTL_DRIVER_MODE_VALIDATION)
          continue;

        // get property object and check it
        Tproperty* property(static_cast<Tproperty*>(currDriver->GetProperty(property_id)));

        // check property
        if (!property) {
          PropertyNotFoundNoErrorInGlobalDriver (property_id, currDriver);
          continue;
        }

		// save current driver
		stuffer.updateDriver(currDriver);

        // Store driver hwType for profiler
        AccessedHWTypes += currDriver->GetInstalledHWType(); 

        // check if the property is supported in sequences
        if (InvalidContext(property))
          return;

        // check data type against property type
        if (InconsistentDataType(property_id, property->GetValueType(), value_type))
          return;

        // validate value if applicable
        if (GetPropertyValidation(property))
		  if (!(property->Validate(value.get())))
            return;

        // write value if runtime
        if (GetProgramRunning() && property->HasWrite()) {
          if (!execHandler.isThreadingEnabled(property,ExecHandler::WrAct)) {
            //execHandler.serialAct(new ExecWrite<Tproperty,Tvalue>(execHandler, *currDriver, *property, value));
            property->Write(value.get()); // Execute directly to eliminate overhead
          }
		  else
			execHandler.threadAct(new ExecWrite<Tproperty,Tvalue>(execHandler, *currDriver, *property, value));
		}
        else // set cache if entry mode or no write
		  if (property->HasCache())
			property->SetCache(value.get());
      }
	  execHandler.waitForDone();
      
      if(IsVirtualTestDriverActive()) //checks if the VT driver is there and not suspended
      {
	Tproperty* property(static_cast<Tproperty*>(VTDriver->GetProperty(property_id)));
	
	//checks if the VT driver has the corresponding property
	if (property)
	  property->Write(value.get());
      }
    }

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Write (Generic PinML version)
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    template <typename Tproperty, typename Tvalue>
    void WriteGeneric(int property_id, UTL_PROPERTY_VALUE_TYPE value_type, const Tvalue& sv, const UTL::PinML& pins) const
    {
	  LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
	  ConstValHandler<Tvalue> value(sv); // Wrap input with value handler, needed for rounding support.
	  ExecHandler execHandler(*this, hwc, property_id, &utlAutoTuneDataWrite5, value, &pins);

      // check property id
      if (InvalidPropertyID(property_id))
        return;

      // check user function call
      if (InvalidUserFunctionCall(property_id))
        return;

      // check if num pins < 0 and if in param check SPR140823
      if (pins.GetNumPins() == 0 && !GetProgramRunning())
        return;
      
      UTL_PROPERTY_MANAGER::StuffContext stuffer(hwc, this, 0, &pins);
      // loop through each driver
      const UTL_PIN2DRIVER_LIST &drivers(GetDriverList(pins, hwc));
      for(UTL_PIN2DRIVER_LIST::const_iterator idriver(drivers.begin()),
			  etr(drivers.end()); idriver != etr ; ++idriver) {

		UTL_DRIVER *currDriver((*idriver).Driver);
        const utl_IPinML &utl_pins((*idriver).Pins);

        // get property object
        Tproperty* property(static_cast<Tproperty*>(currDriver->GetProperty(property_id)));

        // check property
        if (!property) {
          PropertyNotFound (property_id, currDriver);
          continue;
        }

		// save current driver
		stuffer.updateDriver(currDriver);

        // Store driver hwType for profiler
        AccessedHWTypes += utl_pins.GetAllTypes();

        // check if the property is supported in sequences
        if (InvalidContext(property))
          return;

        // check data type against property type
        if (InconsistentDataType(property_id, property->GetValueType(), value_type))
          return;

        // validate value if applicable
        if (GetPropertyValidation(property))
		  if (!(property->Validate(utl_pins, value.get()))) {
			ExtendedValidateGeneric<Tproperty, Tvalue>(property_id, pins, value.get());
			return;
		  }

        // write if runtime
        if (GetProgramRunning() && property->HasWrite()) {
          if (!execHandler.isThreadingEnabled(property,ExecHandler::WrAct)) {
            //execHandler.serialAct(new ExecPinWrite<Tproperty,Tvalue>(execHandler, *currDriver, *property, value, utl_pins));
            property->Write(utl_pins, value.get()); // Execute directly to eliminate overhead
          }
		  else
			for(LTXC::Core::SegmentRsrcIter segItr(utl_pins.GetFilteredTesterBusResource()); ! segItr.atEnd(); ++segItr)
              execHandler.threadAct(new ExecPinWrite<Tproperty,Tvalue>(execHandler, *currDriver, *property, value, utl_pins), *segItr);
		}
        else // set cache if entry mode or no write
		  if (property->HasCache())
			property->SetCache(utl_pins, value.get());
      }
	  execHandler.waitForDone();

      // Extended validation
      ExtendedValidateGeneric<Tproperty, Tvalue>(property_id, pins, value.get());
      
      if(IsVirtualTestDriverActive()) //checks if the VT driver is there and not suspended
      {
        Tproperty* property(static_cast<Tproperty*>(VTDriver->GetProperty(property_id)));
	
	//checks if the VT driver has the corresponding property
	if (property)
	{
	  utl_IPinML utl_ipins = UTL_GetInternalPinML(pins);
	  utl_ipins.DisableInvalidPins();
	  property->Write(utl_ipins, value.get());
	}
      }
    }

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Write PerDriverList (Generic PinML version)
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    template <typename Tproperty, typename Tvalue>
    void WriteGenericPerDriverList(int property_id, UTL_PROPERTY_VALUE_TYPE value_type, const Tvalue& sv, const UTL::PinML& pins, const UTL_PIN2DRIVER_LIST& drivers) const
    {
      LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
      ConstValHandler<Tvalue> value(sv); // Wrap input with value handler, needed for rounding support.
      ExecHandler execHandler(*this, hwc, property_id, &utlAutoTuneDataWrite5, value, &pins);

      // check property id
      if (InvalidPropertyID(property_id))
        return;

      // check user function call
      if (InvalidUserFunctionCall(property_id))
        return;

      // check if num pins < 0 and if in param check SPR140823
      if (pins.GetNumPins() == 0 && !GetProgramRunning())
        return;
      
      UTL_PROPERTY_MANAGER::StuffContext stuffer(hwc, this, 0, &pins);
      // loop through each driver
      for(UTL_PIN2DRIVER_LIST::const_iterator idriver(drivers.begin()), etr(drivers.end()); idriver != etr ; ++idriver) {

        UTL_DRIVER *currDriver((*idriver).Driver);
        const utl_IPinML &utl_pins((*idriver).Pins);

        // get property object
        Tproperty* property(static_cast<Tproperty*>(currDriver->GetProperty(property_id)));

        // check property
        if (!property) {
          PropertyNotFound (property_id, currDriver);
          continue;
        }

        // save current driver
        stuffer.updateDriver(currDriver);

        // Store driver hwType for profiler
        AccessedHWTypes += utl_pins.GetAllTypes();

        // check if the property is supported in sequences
        if (InvalidContext(property))
          return;

        // check data type against property type
        if (InconsistentDataType(property_id, property->GetValueType(), value_type))
          return;

        // validate value if applicable
        if (GetPropertyValidation(property))
          if (!(property->Validate(utl_pins, value.get()))) {
            ExtendedValidateGeneric<Tproperty, Tvalue>(property_id, pins, value.get());
            return;
          }

        // write if runtime
        if (GetProgramRunning() && property->HasWrite()) {
          if (!execHandler.isThreadingEnabled(property,ExecHandler::WrAct)) {
            //execHandler.serialAct(new ExecPinWrite<Tproperty,Tvalue>(execHandler, *currDriver, *property, value, utl_pins));
            property->Write(utl_pins, value.get()); // Execute directly to eliminate overhead
          }
          else
            for(LTXC::Core::SegmentRsrcIter segItr(utl_pins.GetFilteredTesterBusResource()); ! segItr.atEnd(); ++segItr)
              execHandler.threadAct(new ExecPinWrite<Tproperty,Tvalue>(execHandler, *currDriver, *property, value, utl_pins), *segItr);
        }
        else // set cache if entry mode or no write
          if (property->HasCache())
            property->SetCache(utl_pins, value.get());
      }
      execHandler.waitForDone();

      // Extended validation
      ExtendedValidateGeneric<Tproperty, Tvalue>(property_id, pins, value.get());
      
      if(IsVirtualTestDriverActive()) //checks if the VT driver is there and not suspended
      {
        Tproperty* property(static_cast<Tproperty*>(VTDriver->GetProperty(property_id)));
    
        //checks if the VT driver has the corresponding property
        if (property)
        {
          utl_IPinML utl_ipins = UTL_GetInternalPinML(pins);
          utl_ipins.DisableInvalidPins();
          property->Write(utl_ipins, value.get());
        }
      }
    }

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // WriteMCL (PinML version)
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    template <typename Tproperty, typename Tvalue>
    void WriteMCL(UTL_DRIVER* currDriver, int property_id, UTL_PROPERTY_VALUE_TYPE value_type, const Tvalue& sv, const UTL::PinML& pins, bool filter_pins, bool thread_safe_mcl) const
	{
		LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());

  		// Setup the property manager:
		UTL_PROPERTY_MANAGER::StuffContext stuffer(hwc, this, currDriver, &pins);
  
  		// Setup the IPinML. Note that it can be empty for period cells.
  		utl_IPinML ipins = pins.Valid() ? UTL_GetInternalPinML(pins) : utl_IPinML();
  		if (filter_pins)
      	  ipins.SetFilter(ipins.GetHWTypes() * currDriver->GetHWTypeFilter());
  		else
      	  ipins.DisableInvalidPins();    
        
		// check property id
		if (InvalidPropertyID(property_id))
		  return;

  		// Get and validate the property object:
  		Tproperty* property(static_cast<Tproperty*>(currDriver->GetProperty(property_id)));
  		if (!property) {
  		  PropertyNotFound (property_id, currDriver);
		  return;
  		}  

        // Store driver hwType for profiler
        AccessedHWTypes += (currDriver->GetHWTypeFilter() & ipins.GetAllTypes());

  		// Check data type against property type:
  		if (InconsistentDataType(property_id, property->GetValueType(), value_type))
	    	return;

	// validate value if applicable
        if (GetPropertyValidation(property))
          if (!(property->Validate(ipins, sv)))
	    return;

        // write if runtime
        if (GetProgramRunning() && property->HasWrite())
			property->Write(ipins, sv); 
        else // set cache if entry mode or no write
		  if (property->HasCache())
			property->SetCache(ipins, sv);
	}
    
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Write (Generic utl_IPinML version)
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    template <typename Tproperty, typename Tvalue>
    void WriteGeneric(int property_id, UTL_PROPERTY_VALUE_TYPE value_type, const Tvalue& sv, const utl_IPinML& pins) const
    {
	  LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
      ConstValHandler<Tvalue> value(sv); // Wrap input with value handler, needed for rounding support.
	  ExecHandler execHandler(*this, hwc, property_id, &utlAutoTuneDataWrite7, value);

      // check property id
      if (InvalidPropertyID(property_id))
        return;

      // check user function call
      if (InvalidUserFunctionCall(property_id))
        return;

      // get driver and property object
      Tproperty *property(0);
	  UTL_DRIVER *currDriver(GetDriver(hwc)); // GetDriver currentThread is using.
	  if (currDriver != 0)
		property = static_cast<Tproperty*>(currDriver->GetProperty(property_id));

      // check property
      if (!property)
        return PropertyNotFound (property_id, currDriver);

      // Store driver hwType for profiler
      AccessedHWTypes += (currDriver->GetHWTypeFilter() * pins.GetAllTypes());

      // check if the property is supported in sequences
      if (InvalidContext(property))
        return;

      // check data type against property type
      if (InconsistentDataType(property_id, property->GetValueType(), value_type))
        return;

      // validate value if applicable
      if (GetPropertyValidation(property))
		if (!(property->Validate(pins, value.get())))
          return;

      // write value if runtime
      if (GetProgramRunning() && property->HasWrite()) {
		if (!execHandler.isThreadingEnabled(property,ExecHandler::WrAct))
		  property->Write(pins, value.get()); // No DriverLoop, execute directly.
		else
		  for(LTXC::Core::SegmentRsrcIter segItr(pins.GetFilteredTesterBusResource()); ! segItr.atEnd(); ++segItr)
            execHandler.threadAct(new ExecPinWrite<Tproperty,Tvalue>(execHandler, *currDriver, *property, value, pins), *segItr);
	  }
      else // set cache if entry mode or no write
		if (property->HasCache())
		  property->SetCache(pins, value.get());

	  execHandler.waitForDone();
      
      if(IsVirtualTestDriverActive()) //checks if the VT driver is there and not suspended
      {
        Tproperty* property(static_cast<Tproperty*>(VTDriver->GetProperty(property_id)));
	
	//checks if the VT driver has the corresponding property
	if (property)
	  property->Write(pins, value.get());
      }
    }

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Get
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    template <typename Tproperty, typename Tvalue, typename Tvoid>
    void Get(int property_id, UTL_PROPERTY_VALUE_TYPE value_type, Tvalue& sv, const Tvoid& void_value) const
    {
	  LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());

      // check property id
      if (InvalidPropertyID(property_id))
        return;

      // check user function call
      if (InvalidUserFunctionCall(property_id))
        return;

      // get property object
	  UTL_DRIVER *currDriver(0);
      Tproperty* property = NULL;
      const DriverList &drivers(GetRegisteredDrivers());
      for(DriverList::const_iterator idriver(drivers.begin()),
			  etr(drivers.end()); idriver != etr ; ++idriver) {

		currDriver = *idriver;

        // check driver mode and skip it if validation
        if (currDriver->GetDriverMode() == UTL_DRIVER_MODE_VALIDATION)
          continue;

        // look for first driver with a valid property
        if ((property = static_cast<Tproperty*>((currDriver)->GetProperty(property_id))))
          break;
      }

      // check property
      if (!property)
      {
        sv = void_value;
        return;
      }
      
	  // Set current driver.
	  UTL_PROPERTY_MANAGER::StuffContext stuffer(hwc, this, currDriver);

      // Store driver hwType for profiler
      AccessedHWTypes += currDriver->GetInstalledHWType(); 

      // check data type against property type
      if (InconsistentDataTypeButBasicVarS(property_id, property->GetValueType(), value_type))
        return;

      // get value
	  if (GetProgramRunning()) // Single property action no pins = no reason to thread.
		property->Get(sv);
    }

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Get (PinML version)
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    template <typename Tproperty, typename Tvalue, typename Tvoid, typename Titer>
    void Get(int property_id, UTL_PROPERTY_VALUE_TYPE value_type, Tvalue& sv, int size, const UTL::PinML& pins, const Tvoid& void_value) const
    {
	  LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());

      // check property id
      if (InvalidPropertyID(property_id))
        return;

      // check user function call
      if (InvalidUserFunctionCall(property_id))
        return;

      // check data size against num of pins
      if (InconsistentDataSize(property_id, size, pins.GetNumPins(), pins))
        return;

      // check if num pins < 0 and if in param check SPR140823
      if (pins.GetNumPins() == 0 && !GetProgramRunning())
        return;
      
      UTL_PROPERTY_MANAGER::StuffContext stuffer(hwc, this, 0, &pins);
      // loop through each driver
      const UTL_PIN2DRIVER_LIST &drivers(GetDriverList(pins, hwc));
      for(UTL_PIN2DRIVER_LIST::const_iterator idriver(drivers.begin()),
			  etr(drivers.end()); idriver != etr ; ++idriver) {

		UTL_DRIVER *currDriver((*idriver).Driver);
        const utl_IPinML &utl_pins((*idriver).Pins);

        // get property object
        Tproperty* property(static_cast<Tproperty*>(currDriver->GetProperty(property_id)));

        // check property
        if (!property)
        {
          UTL_PROPERTY_TYPE property_type(getPropertyInfo(property_id).Type);
          if ((currDriver->GetDriverType() == UTL_DRIVER_TYPE_GLOBAL_PHYSICAL) ? property_type == UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL: 
                                                                                 property_type == UTL_PROPERTY_TYPE_EXTERNAL) 
          {
            utl_IPinMLIter pin_iter;
            Titer sv_iter(sv, pin_iter);
            for (pin_iter = utl_pins.Begin(); !pin_iter.End(); ++pin_iter) 
              (*sv_iter) = void_value;
          }
          continue;
        }

		stuffer.updateDriver(currDriver);

        // Store driver hwType for profiler
        AccessedHWTypes += utl_pins.GetAllTypes();

        // check data type against property type
        if (InconsistentDataType(property_id, property->GetValueType(), value_type))
          return;

        // get value
		if (GetProgramRunning()) 
          property->Get(utl_pins, sv);
      }    
    }

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Get (utl_IPinML version)
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    template <typename Tproperty, typename Tvalue, typename Tvoid, typename Titer>
    void Get(int property_id, UTL_PROPERTY_VALUE_TYPE value_type, Tvalue& sv, int size, const utl_IPinML& pins, const Tvoid& void_value) const
    {
      //static const UTL::SV_TYPE ITER_SVTYPE = Tvalue::TYPE;
	  LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());

      // check property id
      if (InvalidPropertyID(property_id))
        return;

      // check user function call
      if (InvalidUserFunctionCall(property_id))
        return;

      // check data size against num of pins
      if (InconsistentDataSize(property_id, size, pins.GetNumPins()))
        return;

      // get property object
      Tproperty *property(0);
	  UTL_DRIVER *currDriver(GetDriver(hwc)); // GetDriver currentThread is using.
	  if (currDriver != 0)
		property = static_cast<Tproperty*>(currDriver->GetProperty(property_id));

      // check property
      if (!property)
      {
        UTL_PROPERTY_TYPE property_type(getPropertyInfo(property_id).Type);
        if ((currDriver->GetDriverType() == UTL_DRIVER_TYPE_GLOBAL_PHYSICAL) ? property_type == UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL: 
                                                                               property_type == UTL_PROPERTY_TYPE_EXTERNAL) 
        {
          utl_IPinMLIter pin_iter;
          Titer sv_iter(sv, pin_iter);
          for (pin_iter = pins.Begin(); !pin_iter.End(); ++pin_iter) 
            (*sv_iter) = void_value;
        } 
        return;
      }
      
      // Store driver hwType for profiler
      AccessedHWTypes += (currDriver->GetHWTypeFilter() * pins.GetAllTypes());

      // check data type against property type
      if (InconsistentDataType(property_id, property->GetValueType(), value_type))
        return;

      // get value
	  if (GetProgramRunning())
		  property->Get(pins, sv); // No DriverLoop, execute directly.
    }

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Get (Generic version)
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    template <typename Tproperty, typename Tvalue>
    void GetGeneric(int property_id, UTL_PROPERTY_VALUE_TYPE value_type, Tvalue& sv) const
    {
	  LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());

      // check property id
      if (InvalidPropertyID(property_id))
        return;

      // check user function call
      if (InvalidUserFunctionCall(property_id))
        return;

      // for all drivers in the list
	  UTL_DRIVER *currDriver(0);
      Tproperty *property(0);
      const DriverList &drivers(GetRegisteredDrivers());
      for(DriverList::const_iterator idriver(drivers.begin()),
			  etr(drivers.end()); idriver != etr ; ++idriver) {
		currDriver = *idriver;

        // check driver mode and skip it if validation
		if (currDriver->GetDriverMode() == UTL_DRIVER_MODE_VALIDATION)
          continue;

        // look for first driver with a valid property and get out of loop
        if ((property = static_cast<Tproperty*>(currDriver->GetProperty(property_id))))
          break;

        // report error if no valid property
        if (getPropertyInfo(property_id).Type == UTL_PROPERTY_TYPE_EXTERNAL)
          UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "Property not found", UTL::UTL_VOID, UTL::NO_SITES, 
						  "Property", GetPropertyName(property_id), "Driver",
                          (UTL::BasicVar)UTL::StringS(currDriver->GetDriverName()), __FILE__, __LINE__);
      }
	  // Set current driver.
	  UTL_PROPERTY_MANAGER::StuffContext stuffer(hwc, this, currDriver);	 

      // Store driver hwType for profiler
      AccessedHWTypes += currDriver->GetInstalledHWType(); 

      // check data type against property type
      if (InconsistentDataType(property_id, property->GetValueType(), value_type))
        return;

      // just read the value
	  if (GetProgramRunning())
		property->Get(sv); // Single property, no pins = no reason to thread
    }

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Get (Generic PinML version)
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    template <typename Tproperty, typename Tvalue>
    void GetGeneric(int property_id, UTL_PROPERTY_VALUE_TYPE value_type, Tvalue& sv, const UTL::PinML& pins) const
    {
	  LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());

      // check property id
      if (InvalidPropertyID(property_id))
        return;

      // check user function call
      if (InvalidUserFunctionCall(property_id))
        return;

      // check if num pins < 0 and if in param check SPR140823
      if (pins.GetNumPins() == 0 && !GetProgramRunning())
        return;
      
      UTL_PROPERTY_MANAGER::StuffContext stuffer(hwc, this, 0, &pins);
      // loop through each driver
      const UTL_PIN2DRIVER_LIST &drivers(GetDriverList(pins, hwc));
      for(UTL_PIN2DRIVER_LIST::const_iterator idriver(drivers.begin()),
			  etr(drivers.end()); idriver != etr ; ++idriver) {

		UTL_DRIVER *currDriver((*idriver).Driver);
        const utl_IPinML &utl_pins((*idriver).Pins);

        // get property object
        Tproperty* property(static_cast<Tproperty*>(currDriver->GetProperty(property_id)));

        // check property
        if (!property) {
          PropertyNotFound (property_id, currDriver);
          continue;
        }

		stuffer.updateDriver(currDriver);

        // Store driver hwType for profiler
        AccessedHWTypes += utl_pins.GetAllTypes();

        // check data type against property type
        if (InconsistentDataType(property_id, property->GetValueType(), value_type))
          return;

        // if runtime read from hardware
		if (GetProgramRunning()) 
          property->Get(utl_pins, sv);
      }   
    }

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Get (Generic utl_IPinML version)
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    template <typename Tproperty, typename Tvalue>
    void GetGeneric(int property_id, UTL_PROPERTY_VALUE_TYPE value_type, Tvalue& sv, const utl_IPinML& pins) const
    {
	  LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());

      // check property id
      if (InvalidPropertyID(property_id))
        return;

      // check user function call
      if (InvalidUserFunctionCall(property_id))
        return;

      // get property object
      Tproperty *property(0);
	  UTL_DRIVER *currDriver(GetDriver(hwc)); // GetDriver currentThread is using.
	  if (currDriver != 0)
		property = static_cast<Tproperty*>(currDriver->GetProperty(property_id));

      // check property
      if (!property)
        return PropertyNotFound (property_id, currDriver);

      // Store driver hwType for profiler
      AccessedHWTypes += (currDriver->GetHWTypeFilter() * pins.GetAllTypes());

      // check data type against property type
      if (InconsistentDataType(property_id, property->GetValueType(), value_type))
        return;

      // read from hardware if runtime
	  if (GetProgramRunning()) 
		property->Get(pins, sv); // No DriverLoop, execute directly.
    }

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Read
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    template <typename Tproperty, typename Tvalue, typename Tnull_value>
    void Read(int property_id, UTL_PROPERTY_VALUE_TYPE value_type, Tvalue& sv, Tnull_value null_value, const Tvalue& sim_value) const
    {
	  LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
	  ReturnValHandler<Tvalue> value(sv); // Wrap return value with handler.

      // check property id
      if (InvalidPropertyID(property_id))
        return;

      // check user function call
      if (InvalidUserFunctionCall(property_id))
        return;

      if(IsVirtualTestDriverActive()) //checks if the VT driver is there and not suspended
      {
	Tproperty* property(static_cast<Tproperty*>(VTDriver->GetProperty(property_id)));
	
	//checks if the VT driver has the corresponding property
	if (property)
	{
	  property->Read(value.access());
	  return;
	}
      }
      
      // for all drivers in the list
      UTL_DRIVER *currDriver(0);
      Tproperty* property = NULL;
      const DriverList &drivers(GetRegisteredDrivers());
      for(DriverList::const_iterator idriver(drivers.begin()),
			  etr(drivers.end()); idriver != etr ; ++idriver) 
      {
		currDriver = *idriver;

        // check driver mode and skip it if validation
        if (currDriver->GetDriverMode() == UTL_DRIVER_MODE_VALIDATION)
          continue;

        // look for first driver with a valid property and get out of loop
        if ((property = static_cast<Tproperty*>(currDriver->GetProperty(property_id))))
          break;

        // report error if required property
        PropertyNotFoundNoErrorInGlobalDriver (property_id, currDriver);
      }

      if (!property)
        return;

	  UTL_PROPERTY_MANAGER::StuffContext stuffer(hwc, this, currDriver);

      // Store driver hwType for profiler
      AccessedHWTypes += currDriver->GetInstalledHWType(); 

      // check if the property is supported in sequences
      if (InvalidContext(property))
        return;

      // check data type against property type
      if (InconsistentDataTypeButBasicVarS(property_id, property->GetValueType(), value_type))
        return;

      if (GetProgramRunning()) // if runtime
      { 
		if (GetSimulation() && !(sim_value == UTL::UTL_VOID))
		  value.access() = sim_value; // return simulated value if exists
		else // Read from Hardware
		  property->Read(value.access()); // Single property, no pins == no reason to thread.
      }
      else // if data entry 
      {
        if (!(sim_value == UTL::UTL_VOID))
		  value.access() = sim_value; // retunr simulated value if exists
        else
		  value.access() = null_value;
      }
    }

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Read (PinML version)
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    template <typename Tproperty, typename Tvalue, typename Tnull_value>
    void Read(int property_id, UTL_PROPERTY_VALUE_TYPE value_type, Tvalue& sv, int size, const UTL::PinML& pins, Tnull_value null_value, const Tvalue& sim_value) const
    {
	  LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
	  ReturnValHandler<Tvalue> value(sv); // Wrap return value with handler.
	  ExecHandler execHandler(*this, hwc, property_id, &utlAutoTuneDataRead, value, &pins);

      // check property id
      if (InvalidPropertyID(property_id))
        return;

      // check user function call
      if (InvalidUserFunctionCall(property_id))
        return;

      // check data size against num of pins
      if (InconsistentDataSize(property_id, size, pins.GetNumPins(), pins))
        return;

      // check if num pins < 0 and if in param check SPR140823
      if (pins.GetNumPins() == 0 && !GetProgramRunning())
        return;
      
      if(IsVirtualTestDriverActive()) //checks if the VT driver is there and not suspended
      {
	Tproperty* property(static_cast<Tproperty*>(VTDriver->GetProperty(property_id)));
	
	//checks if the VT driver has the corresponding property
	if (property)
	{
	  utl_IPinML utl_ipins = UTL_GetInternalPinML(pins);
	  utl_ipins.DisableInvalidPins();
	  property->Read(utl_ipins, value.access());
	  return;
	}
      }
      
      UTL_PROPERTY_MANAGER::StuffContext stuffer(hwc, this, 0, &pins);
      // loop through each driver
      const UTL_PIN2DRIVER_LIST &drivers(GetDriverList(pins, hwc));
      for(UTL_PIN2DRIVER_LIST::const_iterator idriver(drivers.begin()),
			  etr(drivers.end()); idriver != etr ; ++idriver) 
      {
	UTL_DRIVER *currDriver((*idriver).Driver);
	const utl_IPinML &utl_pins((*idriver).Pins);
	
	// get property object
	Tproperty* property(static_cast<Tproperty*>(currDriver->GetProperty(property_id)));
	
	// check property
	if (!property) 
	{
          PropertyNotFound (property_id, currDriver);
          continue;
        }

		// Save driver in thread context.
		stuffer.updateDriver(currDriver);

        // Store driver hwType for profiler
        AccessedHWTypes += utl_pins.GetAllTypes();

        // check if the property is supported in sequences
        if (InvalidContext(property))
          return;

        // check data type against property type
        if (InconsistentDataType(property_id, property->GetValueType(), value_type))
          return;

        // if runtime
	if (GetProgramRunning()) 
	{
	  if (GetSimulation() && !(sim_value == UTL::UTL_VOID)) // return simulated value if exists
	  {
            if ((sim_value.GetSize() == 1) && (utl_pins.GetNumPins() > 1) && 
				(property->GetValueType() & UTL_PROPERTY_VALUE_PM1D)) 
	    {
              Tvalue new_sim_value = Tvalue(utl_pins.GetNumPins());
			  for (short pin_index = 0 ; pin_index < utl_pins.GetNumPins() ; ++pin_index)
                new_sim_value.SetValue(pin_index, sim_value[0]);
			  value.access() = new_sim_value;
			}
			else
			  value.access() = sim_value;

			if (property->HasCache())
			  property->SetCache(utl_pins, value.get());
		  }
	  else // read from hardware. 
	  {
	    if (!execHandler.isThreadingEnabled(property,ExecHandler::RdAct)) 
	    {
              //execHandler.serialAct(new ExecPinRead<Tproperty,Tvalue>(execHandler, *currDriver, *property, value, utl_pins));
              property->Read(utl_pins, value.access()); // Execute directly to eliminate overhead
            }
			else
			  for(LTXC::Core::SegmentRsrcIter segItr(utl_pins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr)
                execHandler.threadAct(new ExecPinRead<Tproperty,Tvalue>(execHandler, *currDriver, *property, value, utl_pins), *segItr);
          }
        }
	else // if data entry
	{
		  if (!(sim_value == UTL::UTL_VOID))
			value.access() =  sim_value;
		  else
			value.access() = null_value;
		}
	  }
      
	  execHandler.waitForDone();
    }

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Read (utl_IPinML version)
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    template <typename Tproperty, typename Tvalue, typename Tnull_value>
    void Read(int property_id, UTL_PROPERTY_VALUE_TYPE value_type, Tvalue& sv, int size, const utl_IPinML& pins, Tnull_value null_value) const
    {
	  LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
	  ReturnValHandler<Tvalue> value(sv); // Wrap return value with handler.
	  ExecHandler execHandler(*this, hwc, property_id, &utlAutoTuneDataRead1, value);

      // check property id
      if (InvalidPropertyID(property_id))
        return;

      // check user function call
      if (InvalidUserFunctionCall(property_id))
        return;

      // check data size against num of pins
      if (InconsistentDataSize(property_id, size, pins.GetNumPins()))
        return;

      if(IsVirtualTestDriverActive()) //checks if the VT driver is there and not suspended
      {
	Tproperty* property(static_cast<Tproperty*>(VTDriver->GetProperty(property_id)));
	
	//checks if the VT driver has the corresponding property
	if (property)
	{
	  property->Read(pins, value.access());
	  return;
	}
      }
      
      // get property object
      Tproperty *property(0);
	  UTL_DRIVER *currDriver(GetDriver(hwc)); // GetDriver currentThread is using.
	  if (currDriver != 0)
		property = static_cast<Tproperty*>(currDriver->GetProperty(property_id));

      // check property
      if (!property)
        return PropertyNotFound (property_id, currDriver);

      // Store driver hwType for profiler
      AccessedHWTypes += (currDriver->GetHWTypeFilter() * pins.GetAllTypes());

      // check if the property is supported in sequences
      if (InvalidContext(property))
        return;

      // check data type against property type
      if (InconsistentDataType(property_id, property->GetValueType(), value_type))
        return;

      // read from hardware if runtime
      if (GetProgramRunning()) 
      {
		if (!execHandler.isThreadingEnabled(property,ExecHandler::RdAct))
		  property->Read(pins, value.access()); // No DriverLoop, execute directly
		else
		  for(LTXC::Core::SegmentRsrcIter segItr(pins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr)
            execHandler.threadAct(new ExecPinRead<Tproperty,Tvalue>(execHandler, *currDriver, *property, value, pins), *segItr);
	  }
      else
		value.access() = null_value; // return null value if data entry

	  execHandler.waitForDone();

    }

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Read (Generic version)
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    template <typename Tproperty, typename Tvalue>
    void ReadGeneric(int property_id, UTL_PROPERTY_VALUE_TYPE value_type, Tvalue& sv) const
    {
	  LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
	  ReturnValHandler<Tvalue> value(sv); // Wrap return value with handler.

      // check property id
      if (InvalidPropertyID(property_id))
        return;

      // check user function call
      if (InvalidUserFunctionCall(property_id))
        return;

      if(IsVirtualTestDriverActive()) //checks if the VT driver is there and not suspended
      {
	Tproperty* property(static_cast<Tproperty*>(VTDriver->GetProperty(property_id)));
	
	//checks if the VT driver has the corresponding property
	if (property)
	{
	  property->Read(value.access());
	  return;
	}
      }
      
      // for all drivers in the list
      UTL_DRIVER *currDriver(0);
      Tproperty* property(0);
      const DriverList &drivers(GetRegisteredDrivers());
      for(DriverList::const_iterator idriver(drivers.begin()),
			  etr(drivers.end()); idriver != etr ; ++idriver) 
      {
		currDriver = *idriver;

        // check driver mode and skip it if validation
        if (currDriver->GetDriverMode() == UTL_DRIVER_MODE_VALIDATION)
          continue;

        // look for first driver with a valid property and get out of loop
        if ((property = static_cast<Tproperty*>(currDriver->GetProperty(property_id))))
          break;

        // report error if no valid property
        if (getPropertyInfo(property_id).Type == UTL_PROPERTY_TYPE_EXTERNAL)
          UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "Property not found", UTL::UTL_VOID, UTL::NO_SITES, 
						  "Property", GetPropertyName(property_id), "Driver",
                          (UTL::BasicVar)UTL::StringS(currDriver->GetDriverName()), __FILE__, __LINE__);
      }

	  UTL_PROPERTY_MANAGER::StuffContext stuffer(hwc, this, currDriver);

      // Store driver hwType for profiler
      AccessedHWTypes += currDriver->GetInstalledHWType(); 

      // check if the property is supported in sequences
      if (InvalidContext(property))
        return;

      // check data type against property type
      if (InconsistentDataType(property_id, property->GetValueType(), value_type))
        return;

      // just read the value
      if (GetProgramRunning())
		property->Read(value.access()); // Single property, no pins = no reason to thread.
    }

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Read per driver (Generic version)
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    template <typename Tproperty, typename Tvalue>
    void ReadGenericPerDriver(int property_id, UTL_PROPERTY_VALUE_TYPE value_type, Tvalue& sv) const
    {
	  LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
	  ReturnValHandler<Tvalue> value(sv); // Wrap return value with handler.
	  ExecHandler execHandler(*this, hwc, property_id, &utlAutoTuneDataRead2, value);

      // check property id
      if (InvalidPropertyID(property_id))
        return;

      // check user function call
      if (InvalidUserFunctionCall(property_id))
        return;

      if(IsVirtualTestDriverActive()) //checks if the VT driver is there and not suspended
      {
	Tproperty* property(static_cast<Tproperty*>(VTDriver->GetProperty(property_id)));
	
	//checks if the VT driver has the corresponding property
	if (property)
	{
	  property->Read(value.access());
	  return;
	}
      }
      
      // for all drivers registered
      const DriverList &drivers(GetRegisteredDrivers());
      for(DriverList::const_iterator idriver(drivers.begin()),
			etr(drivers.end()); idriver != etr ; ++idriver) 
      {
		UTL_DRIVER *currDriver(*idriver);

        // check driver mode and skip it if validation
        if (currDriver->GetDriverMode() == UTL_DRIVER_MODE_VALIDATION)
          continue;

        // get property object and check it
		Tproperty* property(static_cast<Tproperty*>(currDriver->GetProperty(property_id)));

        // check property
	if (!property) 
	{
          PropertyNotFoundNoErrorInGlobalDriver (property_id, currDriver);
          continue;
        }

		UTL_PROPERTY_MANAGER::StuffContext stuffer(hwc, this, currDriver);

        // Store driver hwType for profiler
        AccessedHWTypes += currDriver->GetInstalledHWType(); 

        // check if the property is supported in sequences
        if (InvalidContext(property))
          return;

        // check data type against property type
        if (InconsistentDataType(property_id, property->GetValueType(), value_type))
          return;

        // read the value
	if (GetProgramRunning()) 
	{
		  if (!execHandler.isThreadingEnabled(property,ExecHandler::RdAct))
			property->Read(value.access());
		  else
            execHandler.threadAct(new ExecRead<Tproperty,Tvalue>(execHandler, *currDriver, *property, value));
		}
      }

	  execHandler.waitForDone();
    }

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Read per driver (Generic version)
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    template <typename Tproperty, typename Tvalue>
    void ReadGenericPerDriverList(int property_id, UTL_PROPERTY_VALUE_TYPE value_type, Tvalue& sv, const UTL_PIN2DRIVER_LIST& drivers) const
    {
	  LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
	  ReturnValHandler<Tvalue> value(sv); // Wrap return value with handler.
	  ExecHandler execHandler(*this, hwc, property_id, &utlAutoTuneDataRead3, value);

      // check property id
      if (InvalidPropertyID(property_id))
        return;

      // check user function call
      if (InvalidUserFunctionCall(property_id))
        return;

      if(IsVirtualTestDriverActive()) //checks if the VT driver is there and not suspended
      {
	Tproperty* property(static_cast<Tproperty*>(VTDriver->GetProperty(property_id)));
	
	//checks if the VT driver has the corresponding property
	if (property)
	{
	  property->Read(value.access());
	  return;
	}
      }
      
      // for all drivers in the list
      for(UTL_PIN2DRIVER_LIST::const_iterator idriver(drivers.begin()),
			  etr(drivers.end()); idriver != etr ; ++idriver) 
      {
		UTL_DRIVER *currDriver((*idriver).Driver);

        // check driver is valid, if not skip it
        if (currDriver == NULL)
          continue;

        // check driver mode and skip it if validation
        if (currDriver->GetDriverMode() == UTL_DRIVER_MODE_VALIDATION)
          continue;

        // get property object and check it
        Tproperty* property(static_cast<Tproperty*>(currDriver->GetProperty(property_id)));

        // check property
	if (!property) 
	{
          PropertyNotFoundNoErrorInGlobalDriver (property_id, currDriver);
          continue;
        }

		UTL_PROPERTY_MANAGER::StuffContext stuffer(hwc, this, currDriver);

        // check if the property is supported in sequences
        if (InvalidContext(property))
          return;

        // check data type against property type
        if (InconsistentDataType(property_id, property->GetValueType(), value_type))
          return;

        // read the value
	if (GetProgramRunning()) 
	{
		  if (!execHandler.isThreadingEnabled(property,ExecHandler::RdAct))
			property->Read(value.access());
		  else
			execHandler.threadAct(new ExecRead<Tproperty,Tvalue>(execHandler, *currDriver, *property, value));
		}
      
        // Store driver hwType for profiler
        AccessedHWTypes += currDriver->GetInstalledHWType(); 
      }
	  execHandler.waitForDone();

    }

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Read (Generic PinML version)
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    template <typename Tproperty, typename Tvalue>
    void ReadGeneric(int property_id, UTL_PROPERTY_VALUE_TYPE value_type, Tvalue& sv, const UTL::PinML& pins) const
    {
	  LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
	  ReturnValHandler<Tvalue> value(sv); // Wrap return value with handler.
	  ExecHandler execHandler(*this, hwc, property_id, &utlAutoTuneDataRead4, value, &pins);

      // check property id
      if (InvalidPropertyID(property_id))
        return;

      // check user function call
      if (InvalidUserFunctionCall(property_id))
        return;

      // check if num pins < 0 and if in param check SPR140823
      if (pins.GetNumPins() == 0 && !GetProgramRunning())
        return;
      
      if(IsVirtualTestDriverActive()) //checks if the VT driver is there and not suspended
      {
	Tproperty* property(static_cast<Tproperty*>(VTDriver->GetProperty(property_id)));
	
	//checks if the VT driver has the corresponding property
	if (property)
	{
	  utl_IPinML utl_ipins = UTL_GetInternalPinML(pins);
	  utl_ipins.DisableInvalidPins();
	  property->Read(utl_ipins, value.access());
	  return;
	}
      }
      
      UTL_PROPERTY_MANAGER::StuffContext stuffer(hwc, this, 0, &pins);
      // loop through each driver
      const UTL_PIN2DRIVER_LIST &drivers(GetDriverList(pins, hwc));
      for(UTL_PIN2DRIVER_LIST::const_iterator idriver(drivers.begin()),
			  etr(drivers.end()); idriver != etr ; ++idriver) 
      {
	UTL_DRIVER *currDriver((*idriver).Driver);
	const utl_IPinML &utl_pins((*idriver).Pins);
	
	// get property object
	Tproperty* property(static_cast<Tproperty*>(currDriver->GetProperty(property_id)));
	
	// check property
	if (!property) 
	{
	  PropertyNotFound (property_id, currDriver);
	  continue;
	}
	
	stuffer.updateDriver(currDriver);
	
	// check if the property is supported in sequences
	if (InvalidContext(property))
	  return;
	
	// check data type against property type
	if (InconsistentDataType(property_id, property->GetValueType(), value_type))
	  return;
	
	// if runtime read from hardware
	if (GetProgramRunning()) 
	{
	  if (!execHandler.isThreadingEnabled(property,ExecHandler::RdAct)) 
	  {
	    //execHandler.serialAct(new ExecPinRead<Tproperty,Tvalue>(execHandler, *currDriver, *property, value, utl_pins));
	    property->Read(utl_pins, value.access()); // Execute directly to eliminate overhead
	  }
	  else
	    for(LTXC::Core::SegmentRsrcIter segItr(utl_pins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr)
	      execHandler.threadAct(new ExecPinRead<Tproperty,Tvalue>(execHandler, *currDriver, *property, value, utl_pins), *segItr);
	} 
        // Store driver hwType for profiler
        AccessedHWTypes += utl_pins.GetAllTypes();
      }
	  execHandler.waitForDone();

    }

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Read (Generic utl_IPinML version)
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    template <typename Tproperty, typename Tvalue>
    void ReadGeneric(int property_id, UTL_PROPERTY_VALUE_TYPE value_type, Tvalue& sv, const utl_IPinML& pins) const
    {
	  LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
	  ReturnValHandler<Tvalue> value(sv); // Wrap return value with handler.
	  ExecHandler execHandler(*this, hwc, property_id, &utlAutoTuneDataRead5, value);

      // check property id
      if (InvalidPropertyID(property_id))
        return;

      // check user function call
      if (InvalidUserFunctionCall(property_id))
        return;

      if(IsVirtualTestDriverActive()) //checks if the VT driver is there and not suspended
      {
	Tproperty* property(static_cast<Tproperty*>(VTDriver->GetProperty(property_id)));
	
	//checks if the VT driver has the corresponding property
	if (property)
	{
	  property->Read(pins, value.access());
	  return;
	}
      }
      
      // get property object
	  Tproperty* property(0);
	  UTL_DRIVER *currDriver(GetDriver(hwc));
	  if (currDriver)
		  property = static_cast<Tproperty*>(currDriver->GetProperty(property_id));

      // check property
      if (!property)
        return PropertyNotFound (property_id, currDriver);

      // Store driver hwType for profiler
      AccessedHWTypes += (currDriver->GetHWTypeFilter() * pins.GetAllTypes());

      // check if the property is supported in sequences
      if (InvalidContext(property))
        return;

      // check data type against property type
      if (InconsistentDataType(property_id, property->GetValueType(), value_type))
        return;

      // read from hardware if runtime
      if (GetProgramRunning()) 
      {
		  if (!execHandler.isThreadingEnabled(property,ExecHandler::RdAct))
			property->Read(pins, value.access()); // No DriverLoop, execute directly.
		else
		  for(LTXC::Core::SegmentRsrcIter segItr(pins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr)
            execHandler.threadAct(new ExecPinRead<Tproperty,Tvalue>(execHandler, *currDriver, *property, value, pins), *segItr);
	  }
      
	  execHandler.waitForDone();

    }

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Validate
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    template <typename Tproperty, typename Tvalue>
    bool Validate(int property_id, UTL_PROPERTY_VALUE_TYPE value_type, const Tvalue& sv) const
    {
	  LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());

      // check property id
      if (InvalidPropertyID(property_id))
        return false;

      // check user function call
      if (InvalidUserFunctionCall(property_id))
        return false;

      UTL_PROPERTY_MANAGER::StuffContext stuffer(hwc, this, 0);
      bool valid = true; // for each registered driver
      const DriverList &drivers(GetRegisteredDrivers());
      for(DriverList::const_iterator idriver(drivers.begin()),
			  etr(drivers.end()); idriver != etr ; ++idriver) {
		UTL_DRIVER *currDriver(*idriver);

        // check driver mode and skip it if validation
        if (currDriver->GetDriverMode() == UTL_DRIVER_MODE_VALIDATION)
          continue;

        // get property object and check it
        Tproperty* property(static_cast<Tproperty*>(currDriver->GetProperty(property_id)));

        // check property
        if (!property) {
          PropertyNotFoundNoErrorInGlobalDriver (property_id, currDriver);
          continue;
        }

		stuffer.updateDriver(currDriver);

        // Store driver hwType for profiler
        AccessedHWTypes += currDriver->GetInstalledHWType(); 

        // check data type against property type
        if (InconsistentDataTypeButBasicVarS(property_id, property->GetValueType(), value_type))
          return false;

		// validate value if applicable
		if (valid && GetPropertyValidation(property))
		  valid = property->Validate(sv);

		// set cache if entry mode
		if (property->HasCache() && !GetProgramRunning())
		  property->SetCache(sv);
      }
      // returns validate result
      return valid;
    }

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Validate (PinML version)
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    template <typename Tproperty, typename Tvalue, typename Tvalid>
    bool Validate(int property_id, UTL_PROPERTY_VALUE_TYPE value_type, const Tvalue& sv, int size, const UTL::PinML& pins) const
    {
	  LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());

      // check property id
      if (InvalidPropertyID(property_id))
        return false;

      // check user function call
      if (InvalidUserFunctionCall(property_id))
        return false;

      // check data size against num of pins
      if (InconsistentDataSize(property_id, size, pins.GetNumPins(), pins))
        return false;

      // check if num pins < 0 and if in param check SPR140823
      if (pins.GetNumPins() == 0 && !GetProgramRunning())
        return false;
      
      UTL_PROPERTY_MANAGER::StuffContext stuffer(hwc, this, 0, &pins);
      // loop through each driver
      bool valid = true;
      const UTL_PIN2DRIVER_LIST &drivers(GetDriverList(pins, hwc));
      for(UTL_PIN2DRIVER_LIST::const_iterator idriver(drivers.begin()),
			  etr(drivers.end()); idriver != etr ; ++idriver) {

		UTL_DRIVER *currDriver((*idriver).Driver);
        const utl_IPinML &utl_pins((*idriver).Pins);

        // get property object
        Tproperty* property(static_cast<Tproperty*>(currDriver->GetProperty(property_id)));

        // check property
        if (!property) {
          PropertyNotFound (property_id, currDriver);
          continue;
        }

		stuffer.updateDriver(currDriver);

        // Store driver hwType for profiler
        AccessedHWTypes += utl_pins.GetAllTypes();

        // check data type against property type
        if (InconsistentDataType(property_id, property->GetValueType(), value_type))
          return false;

		// validate value if applicable
		if (valid && GetPropertyValidation(property))
			valid = property->Validate(utl_pins, sv);

		// set cache if entry mode
		if (property->HasCache() && !GetProgramRunning())
		  property->SetCache(utl_pins, sv);
	  }

      // Extended validation
      ExtendedValidate<Tproperty, Tvalue, Tvalid>(property_id, pins, sv);

      // returns validate result
      return valid;
    }

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Validate (utl_IPinML version)
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    template <typename Tproperty, typename Tvalue>
    bool Validate(int property_id, UTL_PROPERTY_VALUE_TYPE value_type, const Tvalue& sv, int size, const utl_IPinML& pins) const
    {
	  LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());

      // check property id
      if (InvalidPropertyID(property_id))
        return false;

      // check user function call
      if (InvalidUserFunctionCall(property_id))
        return false;

      // check data size against num of pins
      if (InconsistentDataSize(property_id, size, pins.GetNumPins()))
        return false;

      // get property object
      Tproperty* property(0);
	  UTL_DRIVER *currDriver(GetDriver(hwc));
	  if (currDriver)
		property = static_cast<Tproperty*>(currDriver->GetProperty(property_id));

      // check property
      if (!property) {
        PropertyNotFound (property_id, currDriver);
        return false;
      }

      // Store driver hwType for profiler
      AccessedHWTypes += (currDriver->GetHWTypeFilter() * pins.GetAllTypes());

      // check data type against property type
      if (InconsistentDataType(property_id, property->GetValueType(), value_type))
        return false;

	  // validate value if applicable
      bool valid = true;
	  if (GetPropertyValidation(property))
		valid = property->Validate(pins, sv);

      // returns validate result
      return valid;
    }

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Validate (generic version)
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    template <typename Tproperty, typename Tvalue>
    bool ValidateGeneric(int property_id, UTL_PROPERTY_VALUE_TYPE value_type, const Tvalue& sv) const
    {
	  LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());

      // check property id
      if (InvalidPropertyID(property_id))
        return false;

      // check user function call
      if (InvalidUserFunctionCall(property_id))
        return false;

      bool valid = true; // for each registered driver
      const DriverList &drivers(GetRegisteredDrivers());
      for(DriverList::const_iterator idriver(drivers.begin()),
			  etr(drivers.end()); idriver != etr ; ++idriver) {
		UTL_DRIVER *currDriver(*idriver);

        // check driver mode and skip it if validation
        if (currDriver->GetDriverMode() == UTL_DRIVER_MODE_VALIDATION)
          continue;

        // get property object and check it
        Tproperty* property(static_cast<Tproperty*>(currDriver->GetProperty(property_id)));

        // check property
        if (!property) {
          PropertyNotFoundNoErrorInGlobalDriver (property_id, currDriver);
          continue;
        }

        // Store driver hwType for profiler
        AccessedHWTypes += currDriver->GetInstalledHWType(); 

        // validate value if applicable
        if (valid && GetPropertyValidation(property))
          valid = property->Validate(sv);

        // set cache if entry mode
        if (property->HasCache() && !GetProgramRunning())
		  property->SetCache(sv);
      }

      // retruns validate result
      return valid;
    }

    template<typename Tproperty, typename Tvalue>
    bool ValidateGenericPerDriverList(int property_id, UTL_PROPERTY_VALUE_TYPE value_type, const Tvalue& sv, const UTL_PIN2DRIVER_LIST& drivers)
    {
		LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());

        // check property id
        if (InvalidPropertyID(property_id))
            return false;

        // check user function call
        if (InvalidUserFunctionCall(property_id))
            return false;

        // for all drivers in the list
        bool valid = true;

		for(UTL_PIN2DRIVER_LIST::const_iterator idriver(drivers.begin()),
				etr(drivers.end()); idriver != etr ; ++idriver) {

            UTL_DRIVER *currDriver((*idriver).Driver);
            // check driver is valid, if not skip it
            if (currDriver == NULL)
                continue;

            // check driver mode and skip it if validation
            if (currDriver->GetDriverMode() == UTL_DRIVER_MODE_VALIDATION)
                continue;

            // get property object and check it
			Tproperty* property(static_cast<Tproperty*>(currDriver->GetProperty(property_id)));

            // check property
            if (!property) {
                PropertyNotFoundNoErrorInGlobalDriver(property_id, currDriver);
                continue;
            }

            // Store driver hwType for profiler
            AccessedHWTypes += currDriver->GetInstalledHWType(); 

            if (valid && GetPropertyValidation(property))
                valid = property->Validate(sv);

            // set cache if entry mode
            if (property->HasCache() && !GetProgramRunning())
                property->SetCache(sv);
        }

        // retruns validate result
        return valid;
    }


    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Validate (generic PinML version)
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    template <typename Tproperty, typename Tvalue>
    bool ValidateGeneric(int property_id, UTL_PROPERTY_VALUE_TYPE value_type, const Tvalue& sv, const UTL::PinML& pins) const
    {
	  LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());

      // check property id
      if (InvalidPropertyID(property_id))
        return false;

      // check user function call
      if (InvalidUserFunctionCall(property_id))
        return false;

      // check if num pins < 0 and if in param check SPR140823
      if (pins.GetNumPins() == 0 && !GetProgramRunning())
        return false;
      
      UTL_PROPERTY_MANAGER::StuffContext stuffer(hwc, this, 0, &pins);
      // loop through each driver
      bool valid = true;
      const UTL_PIN2DRIVER_LIST &drivers(GetDriverList(pins, hwc));
      for(UTL_PIN2DRIVER_LIST::const_iterator idriver(drivers.begin()),
			  etr(drivers.end()); idriver != etr ; ++idriver) {

		UTL_DRIVER *currDriver((*idriver).Driver);
        const utl_IPinML &utl_pins((*idriver).Pins);

        // get property object
        Tproperty* property(static_cast<Tproperty*>(currDriver->GetProperty(property_id)));

        // check property
        if (!property) {
          PropertyNotFound (property_id, currDriver);
          continue;
        }

		stuffer.updateDriver(currDriver);

        // Store driver hwType for profiler
        AccessedHWTypes += utl_pins.GetAllTypes();

        // validate value if applicable
        if (valid && GetPropertyValidation(property))
            valid = property->Validate(utl_pins, sv);

        // set cache if entry mode
        if (property->HasCache() && !GetProgramRunning())
		  property->SetCache(utl_pins, sv);
      }

      // extended validation
      ExtendedValidateGeneric<Tproperty, Tvalue>(property_id, pins, sv);

      // returns validate result
      return valid;
    }

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Validate (generic utl_IPinML version)
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    template <typename Tproperty, typename Tvalue>
    bool ValidateGeneric(int property_id, UTL_PROPERTY_VALUE_TYPE value_type, const Tvalue& sv, const utl_IPinML& pins) const
    {
	  LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());

      // check property id
      if (InvalidPropertyID(property_id))
        return false;

      // check user function call
      if (InvalidUserFunctionCall(property_id))
        return false;

      // get property object
      Tproperty* property(0);
	  UTL_DRIVER *currDriver(GetDriver(hwc));
	  if (currDriver)
		property = static_cast<Tproperty*>(currDriver->GetProperty(property_id));

      // check property
      if (!property) {
        PropertyNotFound (property_id, currDriver);
        return false;
      }

      // Store driver hwType for profiler
      AccessedHWTypes += (currDriver->GetHWTypeFilter() * pins.GetAllTypes());

      // validate value if applicable
      if (GetPropertyValidation(property))
		if (!property->Validate(pins, sv))
          return false;

      return true;
    }
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Constraints (PinML version)
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    template <typename Tvalue, typename TpropM1D, typename TpropM2D, typename Tconstr, typename Tfund>
    void Constraints (int property_id, const UTL::PinML& pins, Tvalue& mini, Tvalue& maxi) const
    {
	  LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
      static const UTL::SV_TYPE ITER_SVTYPE = Tconstr::TYPE;

      // check property id
      if (InvalidPropertyID(property_id))
        return;

      // check user function call
      if (InvalidUserFunctionCall(property_id))
        return;

      mini.Resize( pins.GetNumPins() );
      maxi.Resize( pins.GetNumPins() );

	  // Pin type constraints:
      Tfund ptmin = 0, ptmax = 0;
      
      // Return the pin type constraints if available:
	  const lcl_PropInfo &propInfo(getPropertyInfo(property_id));
      if (!LtxSoftwareUnitTest && 
          propInfo.ValueType == UTL_PROPERTY_VALUE_FLOAT_PM1D &&
          propInfo.CSType >= 0) // i.e. if a constraint type has been registered
		{
		  UTL::FloatM cs_min, cs_max;
		  if (pins.GetConstraints(propInfo.CSType, cs_min, cs_max)) {                                               
			// Test for scalar constraints:
			if (cs_min.GetDataConfig() == UTL::SV_SCALAR_S && 
				cs_max.GetDataConfig() == UTL::SV_SCALAR_S) {
			  ptmin = (Tfund)cs_min.GetScalarValue();
			  ptmax = (Tfund)cs_max.GetScalarValue();
			}  
			else { // i.e. constraints are different per site (doesn't make sense, but...)
			  ptmin = (Tfund)-DBL_MAX;
			  ptmax = (Tfund)DBL_MAX;
			  for (UTL::SiteIter site_iter = UTL::ActiveSites.Begin(); !site_iter.End(); ++site_iter) {
				if (cs_min[*site_iter] > (double)ptmin)
				  ptmin = (Tfund)cs_min[*site_iter];
				if (cs_max[*site_iter] < (double)ptmax)
				  ptmax = (Tfund)cs_max[*site_iter];
			  }
			}
		  }
		}

      // check if num pins < 0 and if in param check SPR140823
      if (pins.GetNumPins() == 0 && !GetProgramRunning())
        return;
            
      UTL_PROPERTY_MANAGER::StuffContext stuffer(hwc, this, 0, &pins);
      
      // Will record here a notion which pin is not supporting the call
      std::vector<bool> invalid_property(pins.GetNumPins(), false);

      // loop through each driver
      Tconstr mmin(pins.GetNumPins()), mmax(pins.GetNumPins());
      const UTL_PIN2DRIVER_LIST &drivers(GetDriverList(pins, hwc));
      for(UTL_PIN2DRIVER_LIST::const_iterator idriver(drivers.begin()),
			  etr(drivers.end()); idriver != etr ; ++idriver) {

		UTL_DRIVER *currDriver((*idriver).Driver);
        const utl_IPinML &utl_pins((*idriver).Pins);

        // get the property
        UTL_PROPERTY* property(currDriver->GetProperty(property_id));

        // check property
        if (!property) 
        {
          UTL_PROPERTY_TYPE property_type(getPropertyInfo(property_id).Type);
          if ((currDriver->GetDriverType() == UTL_DRIVER_TYPE_GLOBAL_PHYSICAL) ? 
              property_type == UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL : 
              property_type == UTL_PROPERTY_TYPE_EXTERNAL)
          {    
            // Mark this driver's pins as invalid  
            utl_IPinMLIter pin_iter;
            for (pin_iter = utl_pins.Begin(NO_SITES) ; !pin_iter.End() ; ++pin_iter) 
              invalid_property[(*pin_iter).GetPinIndex()] = true;
          }
          continue;
        }

		stuffer.updateDriver(currDriver);

        // if has constant constraints
        if (property->HasConstantConstraints()) {
          // get constraint values as fundamental variables
          Tfund fmin, fmax;
          if (property->GetValueType() == UTL_PROPERTY_VALUE_INT_PM1D || 
			  property->GetValueType() == UTL_PROPERTY_VALUE_UNSIGNED_PM1D || 
			  property->GetValueType() == UTL_PROPERTY_VALUE_FLOAT_PM1D)
            ((TpropM1D*)property)->GetConstraints(fmin, fmax);
          else
            ((TpropM2D*)property)->GetConstraints(fmin, fmax);

          // convert to structured variables (from f to M1D)
          utl_IPinMLIter pin_iter;
          utl_IRWDataM1DIter<ITER_SVTYPE> vmin_iter(mmin, pin_iter);
          utl_IRWDataM1DIter<ITER_SVTYPE> vmax_iter(mmax, pin_iter);
          for (pin_iter = utl_pins.Begin() ; !pin_iter.End() ; ++pin_iter) {
            *vmin_iter = fmin;
            *vmax_iter = fmax;
          }
        }

        // if no constant constraints
        else
        {
          // get constraint values as structured variables (M1D)
          if (property->GetValueType() == UTL_PROPERTY_VALUE_INT_PM1D ||
			  property->GetValueType() == UTL_PROPERTY_VALUE_UNSIGNED_PM1D ||
			  property->GetValueType() == UTL_PROPERTY_VALUE_FLOAT_PM1D)
            ((TpropM1D*)property)->GetConstraints(utl_pins, mmin, mmax);
          else
            ((TpropM2D*)property)->GetConstraints(utl_pins, mmin, mmax);
        }
      }

      // Find min of the maxes and max of the mins
      utl_IPinMLIter p;
      int pin_index;
      utl_IRWDataM1DIter<ITER_SVTYPE> vmin(mmin, p);
      utl_IRWDataM1DIter<ITER_SVTYPE> vmax(mmax, p);
	  utl_IPinML ipins = UTL_GetInternalPinML(pins);
      ipins.DisableInvalidPins();

	  // Start with the pin type constraints if we have any:
      if (ptmin != 0 || ptmax != 0)
      	for (p = ipins.Begin(NO_SITES); !p.End(); ++p) {
	      pin_index = (*p).GetPinIndex();
          mini[pin_index] = ptmin;
          maxi[pin_index] = ptmax;
      	}
      else
      {
	    UTL::SITE site = UTL_SiteInfo::GetFirstActiveSite();
      	for (p = ipins.Begin(NO_SITES); !p.End(); ++p) {
	      pin_index = (*p).GetPinIndex();
          mini[pin_index] = mmin[pin_index][site];
          maxi[pin_index] = mmax[pin_index][site];
        }  
      }    

      for (p = ipins.Begin() ; !p.End() ; ++p) {
      	 int pin_index = (*p).GetPinIndex();
        if (invalid_property[pin_index])
        {
          mini[pin_index] = UTL_VOID_VALUE;
          maxi[pin_index] = UTL_VOID_VALUE;
        }
        else
        {
          if (*vmin > mini[pin_index])
            mini[pin_index] = *vmin;
          if (*vmax < maxi[pin_index])
            maxi[pin_index] = *vmax;
        }  
      }
    }

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Constraints (utl_IPinML version)
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    template <typename Tconstr, typename TpropM1D, typename TpropM2D, typename Tconstrp, typename Tfund>
    void Constraints (int property_id, const utl_IPinML& pins, Tconstr& mini, Tconstr& maxi) const
    {
      static const UTL::SV_TYPE ITER_SVTYPE = Tconstr::TYPE;
	  LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());

      // check property property_id
      if (InvalidPropertyID(property_id))
        return;

      // check user function call
      if (InvalidUserFunctionCall(property_id))
        return;

      mini.Resize( pins.GetNumPins() );
      maxi.Resize( pins.GetNumPins() );

	  // Pin type constraints:
      Tfund ptmin = 0, ptmax = 0;
      
	  UTL_DRIVER* currDriver(GetDriver(hwc));
	  const UTL::PinML* currPins(GetCurrentPins(hwc));
	  if (!currPins || !currDriver) 
		  return;

      // Return the pin type constraints if available:
	  const lcl_PropInfo &propInfo(getPropertyInfo(property_id));
      if (!LtxSoftwareUnitTest && 
          propInfo.ValueType == UTL_PROPERTY_VALUE_FLOAT_PM1D &&
          propInfo.CSType >= 0) // i.e. if a constraint type has been registered
      {
       	UTL::FloatM cs_min, cs_max;
        if (currPins->GetConstraints(propInfo.CSType, cs_min, cs_max)) {                                               
        // Test for scalar constraints:
        if (cs_min.GetDataConfig() == UTL::SV_SCALAR_S && 
        	cs_max.GetDataConfig() == UTL::SV_SCALAR_S) 
        {
          ptmin = (Tfund)cs_min.GetScalarValue();
          ptmax = (Tfund)cs_max.GetScalarValue();
        }  
        else // i.e. constraints are different per site (doesn't make sense, but...)
        {
          ptmin = (Tfund)-DBL_MAX;
          ptmax = (Tfund)DBL_MAX;
          for (UTL::SiteIter site_iter = UTL::ActiveSites.Begin(); !site_iter.End(); ++site_iter)
          {
            if (cs_min[*site_iter] > (double)ptmin)
              ptmin = (Tfund)cs_min[*site_iter];
            if (cs_max[*site_iter] < (double)ptmax)
              ptmax = (Tfund)cs_max[*site_iter];
          }
                }      
        }      
      }
      
      // get the property
      UTL_PROPERTY* property(currDriver->GetProperty(property_id));

      // check property
      if (!property)
      {
        // Mark this driver's pins as invalid  
        utl_IPinMLIter pin_iter;
        for (pin_iter = pins.Begin(NO_SITES) ; !pin_iter.End() ; ++pin_iter) 
        {
       	  int pin_index = (*pin_iter).GetPinIndex();
          mini[pin_index] = UTL_VOID_VALUE;
          maxi[pin_index] = UTL_VOID_VALUE;
        }
        return;
      }
      
      // get the constraint values
      Tconstrp mmin(pins.GetNumPins()), mmax(pins.GetNumPins());
      switch (property->GetValueType())
      {
        case UTL_PROPERTY_VALUE_INT_PM1D:
        case UTL_PROPERTY_VALUE_UNSIGNED_PM1D:
        case UTL_PROPERTY_VALUE_FLOAT_PM1D:
          ((TpropM1D*)property)->GetConstraints(pins, mmin, mmax);
          break;

        case UTL_PROPERTY_VALUE_INT_PM2D:
        case UTL_PROPERTY_VALUE_UNSIGNED_PM2D:
        case UTL_PROPERTY_VALUE_FLOAT_PM2D:
          ((TpropM2D*)property)->GetConstraints(pins, mmin, mmax);
          break;

        default:
          UTL_ReportError(UTL_ERR_TYPE_MISMATCH, "Invalid property type", UTL::UTL_VOID, UTL::NO_SITES, 
						  "Property", GetPropertyName(property_id), "Property Type",
                          UTL::StringS(GetValueTypeText(property->GetValueType())), 
						  "Driver", UTL::StringS(currDriver->GetDriverName()), __FILE__, __LINE__);
          return;
      }

      // Find min of the maxes and max of the minis
      utl_IPinMLIter p;
      int pin_index;
      utl_IRWDataM1DIter<ITER_SVTYPE> vmin(mmin, p);
      utl_IRWDataM1DIter<ITER_SVTYPE> vmax(mmax, p);

	  // Start with the pin type constraints if we have any:
      if (ptmin != 0 || ptmax != 0)
      	for (p = pins.Begin(NO_SITES); !p.End(); ++p)
      	{
	      pin_index = (*p).GetPinIndex();
          mini[pin_index] = ptmin;
          maxi[pin_index] = ptmax;
        }  
      else
      {
        UTL::SITE site = UTL_SiteInfo::GetFirstActiveSite();
      	for (p = pins.Begin(NO_SITES); !p.End(); ++p)
      	{
	      pin_index = (*p).GetPinIndex();
          mini[pin_index] = mmin[pin_index][site];
          maxi[pin_index] = mmax[pin_index][site];
      	}    
	  }
      
      for (p = pins.Begin(); !p.End(); ++p)
      {
       	pin_index = (*p).GetPinIndex();
        if (*vmin > mini[pin_index])
          mini[pin_index] = *vmin;
        if (*vmax < maxi[pin_index])
          maxi[pin_index] = *vmax;
      }
    }

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Constraints (hardware type version)
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    template <typename Tproperty, typename Tfund>
    bool Constraints (int property_id, int hardware_type_id, Tfund& mini, Tfund& maxi) const
    {
	  LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());

      // check property id
      if (property_id < 0 || property_id >= getNumProperties())
        return false;

      const DriverList &drivers(hwtypeDrivers(hardware_type_id));
      if (drivers.empty())
        return false;

	  // if it's only one HW type registered, do it quickly:
      if (drivers.size() == 1) {
        // get property object and check it
		Tproperty* property(static_cast<Tproperty*>((drivers[0])->GetProperty(property_id)));
	    if (!property)
        	return false;

        if (property->HasConstantConstraints())
          property->GetConstraints(mini, maxi);
        else
          property->GetConstraints(hardware_type_id, mini, maxi);
          
        return true;  
      }
              
      // for each driver registered for the given HW type
      // get the constraints and find the tightest range
      std::vector<Tfund> amin, amax;
	  for(DriverList::const_iterator idriver(drivers.begin()),
			  etr(drivers.end()); idriver != etr ; ++idriver) {

        // get property object and check it
		Tproperty* property(static_cast<Tproperty*>((*idriver)->GetProperty(property_id)));

        // check property
        if (property)
        {
          // get constraint values as fundamental variables
          Tfund mini, maxi;
          if (property->HasConstantConstraints())
			property->GetConstraints(mini, maxi);
          else
            property->GetConstraints(hardware_type_id, mini, maxi);

          // add to std::vectors
          amin.push_back(mini);
          amax.push_back(maxi);
        }
      }

      // check for invalid property
      if (amin.size() == 0 || amax.size() == 0)
        return false;

      // find min of the maxes and max of the mins
      typename std::vector<Tfund>::iterator imin, imax;
      imin = amin.begin(); 
      mini = *imin;
      imax = amax.begin();
      maxi = *imax;
      for ( ; imin != amin.end() ; ++imin, ++imax)
      {
        if (*imin > mini)
          mini = *imin;
        if (*imax < maxi)
          maxi = *imax;
      }

      return true;
    }

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // ExtendedValidate
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    template <typename Tproperty, typename Tvalue, typename Tvalid>
    void ExtendedValidate(int property_id, const UTL::PinML& pins, const Tvalue& value) const
    {
      // check for extended validation
      if (GetExtendedValidation()) {
        // get internal pin
        utl_IPinML utl_pins = UTL_GetInternalPinML(pins);
		int num_pins = pins.GetNumPins();

        // for each pin
        for (int pin_index = 0; pin_index < num_pins; ++pin_index)
        {
          // get hardware type info
          utl_HWAttr hw_attr = utl_pins.GetValidationTypes(pin_index);

          // get list of hardware types
          std::vector<int> hw_types;
          hw_attr.StuffHWTypes(hw_types);

          // loop through hardware types
          for(std::vector<int>::const_iterator itype(hw_types.begin()),
				  ehr(hw_types.end()); itype != ehr ; ++itype)
          {
            // loop through the drivers for the given HW type
			const DriverList &drivers(hwtypeDrivers(*itype));
			for(DriverList::const_iterator idriver(drivers.begin()),
					etr(drivers.end()); idriver != etr ; ++idriver) {

              // get property
			  Tproperty* property(static_cast<Tproperty*>((*idriver)->GetProperty(property_id)));

              // check property
              if (!property) {
                PropertyNotFound(property_id, *idriver);
                continue;
              }

              // validate
              if (property->HasValidate())
                property->Validate(*itype, value[pin_index]);
            }
          }
        }
      }
    }

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // ExtendedValidateGeneric
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    template <typename Tproperty, typename Tvalue>
    void ExtendedValidateGeneric(int property_id, const UTL::PinML& pins, const Tvalue& value) const
    {
      // check for extended validation
      if (GetExtendedValidation()) {
        // get internal pin
        utl_IPinML utl_pins = UTL_GetInternalPinML(pins);
		int num_pins = pins.GetNumPins();

        // for each pin
        for (int pin_index = 0; pin_index < num_pins; ++pin_index)
        {
          // get hardware type info
          utl_HWAttr hw_attr = utl_pins.GetValidationTypes(pin_index);

          // get list of hardware types
          std::vector<int> hw_types;
          int hw_types_num = hw_attr.StuffHWTypes(hw_types);

          // loop through hardware types
          for(std::vector<int>::const_iterator itype(hw_types.begin()),
				  ehr(hw_types.end()); itype != ehr ; ++itype) {

            // loop through the drivers for the given HW type
			const DriverList &drivers(hwtypeDrivers(*itype));
			for(DriverList::const_iterator idriver(drivers.begin()),
					etr(drivers.end()); idriver != etr ; ++idriver) {

              // get property
			  Tproperty* property(static_cast<Tproperty*>((*idriver)->GetProperty(property_id)));

              // check property
              if (!property) {
                PropertyNotFound(property_id, *idriver);
                continue;
              }

              // validate
              if (property->HasValidate())
                property->Validate((int)*itype, pin_index, value);
            }
          }
        }
      }
    }

    // converts M constraints to S constraints (min of the maxs and max of the mins)
    template <typename TconstrS, typename TconstrM>
    void ConstraintsMToS(TconstrS& mini, TconstrS& maxi, TconstrM& mmini, TconstrM& mmaxi) const
    {
	  UTL::SiteIter site = UTL::ActiveSites.Begin();
      if (!site.End())
      {
        mini = mmini[*site];
        maxi = mmaxi[*site];
        ++site;
        for ( ; !site.End() ; ++site)
        {
          if (mmini[*site] > mini)
            mini = mmini[*site];
          if (mmaxi[*site] < maxi)
            maxi = mmaxi[*site];
        }
      }
    }

	//----------------------------------------
	// Internal data types: 
	//   Info for a property
	struct lcl_PropInfo {
		UTL::StringS Name;
		UTL::StringS Units;
		UTL_PROPERTY_TYPE Type;
		UTL_PROPERTY_VALUE_TYPE ValueType;
		UTL::PINTYPE_CONSTRAINT_TYPE CSType;
	};
	const lcl_PropInfo &nullPropInfo() const; // Method returning a null object.

    typedef std::vector<lcl_PropInfo> PropertyTable;

	const DriverList &hwtypeDrivers(int hwtype) const; // returns empty list if invalid hwtype.
	const lcl_PropInfo &getPropertyInfo(int) const; // returns Empty info if invalid index.
	const UTL_DRIVER_LOOKUP &getDriverLookupTable() const;
	int getNumProperties() const;
	int getNumHwTypes() const;

	//----------------------------------------
	//-----------------------------------------
	// Construction info.
	const int   _pmId;
	UTL_DRIVER &_genericDriver;

	// Property Manager registration data tables.
	//  The registration process occurs during TestProgram in the UTLDriverManager.
	//  Data is static const for the system runtime. 
	//  For multi-threading support this eliminates any need for data-locks.
	DriverList    _driverTable; // List of registered physical drivers.
	PropertyTable _propertyTable; // Table of registered properties by [property_id].
	UTL_DRIVER_LOOKUP _hwType2DriverLUT; // List of drivers indexed by [hardware type id]

	//-----------------------------------------
    // Disallow copies from any kind.
	UTL_PROPERTY_MANAGER(const UTL_PROPERTY_MANAGER&);
	UTL_PROPERTY_MANAGER &operator=(const UTL_PROPERTY_MANAGER&);
};

// Internal access to the property info.
inline int UTL_PROPERTY_MANAGER::getNumProperties() const
{
	return _propertyTable.size();
}

inline const UTL_PROPERTY_MANAGER::lcl_PropInfo &UTL_PROPERTY_MANAGER::getPropertyInfo(int property_id) const
{
  if ((property_id < 0) || (property_id >= getNumProperties()))
	return nullPropInfo();

  return _propertyTable[property_id];
}
