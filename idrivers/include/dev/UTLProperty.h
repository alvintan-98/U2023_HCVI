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
    @brief Property base class 
    @ingroup Drivers */

#include <stdarg.h>
#include <stdio.h>
#include <map>
#include "dev/UTLCacheUpdate.h"
#include "UnisonVars.h"
#include "dev/UnisonErrors.h"
#include "cosmlib/thread_support/Mutex.h"

class UTL_DRIVER;
class UTL_PROPERTY;

/// Property description bit field.
enum UTL_PROPERTY_DESCRIPTION
{
  /// Default property functionality (cache, validate, write or read, constant constraints, etc.)
  UTL_PROPERTY_NORMAL                       = 0x00, 
  
  /// Property without cache 
  UTL_PROPERTY_WITHOUT_CACHE                = 0x02, 
  
  /// Property without Validate methods
  UTL_PROPERTY_WITHOUT_VALIDATE             = 0x04, 
  
  /// Property without a Write method, typical for read properties
  /** The property manager will save the value in the cache (if available) upon
      the WriteProperty call. */
  UTL_PROPERTY_WITHOUT_WRITE                = 0x08, 
  
  /// Property without a Read method, typical for write properties
  UTL_PROPERTY_WITHOUT_READ                 = 0x10, 
  
  /// Property without constant constraints
  /** This means the constraints vary during program execution and the driver
      needs to implement the GetConstraints methods that take a utl_IPinML and
      a hardware type as opposed to the method that doesn't take pin information. */
  UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS = 0x20, 
  
  /// The property doesn't support execution in a bus sequence
  /** The property manager will issue an error if an attempt is made to use such
      a property in a sequence. */
  UTL_PROPERTY_WITHOUT_GLOBAL_SS            = 0x40, 

  /// The property doesn't support stored states local to the instrument.  
  /** This is mutually exclusive with UTL_PROPERTY_WITHOUT_GLOBAL_SS. */
  UTL_PROPERTY_WITHOUT_LOCAL_SS             = 0x80, 

  /// The property supports test method parameter checks.
  /** Unless this is specified, the Validate method of the property won't be
      called in the context of a test method's ParamCheck execution. */
  UTL_PROPERTY_WITH_PARAMCHECK_SUPPORT      = 0x100,

  /// Uses enhanced cache for Concurrent Test (a value per section).
  UTL_PROPERTY_WITH_CONCURRENT_CACHE        = 0x200,

  /// Indicates the property has minimal CPU usage and can be backgrounded, such as Diamondx HW-DMA / HW StatusPoller.
  /** Conceptualy applies to any interface, but is only used with UTL_PROPERY_THREAD_SAFE and 
      informs system runtime that more threads than available CPU-Cores can be executed in parallel. */
  UTL_PROPERTY_BACKGROUND_READ     			= 0x800,  // Only read  operation is background capable.
  UTL_PROPERTY_BACKGROUND_WRITE    			= 0x1000, // Only write operation is background capable.
  UTL_PROPERTY_BACKGROUND_TASK              = (UTL_PROPERTY_BACKGROUND_READ | UTL_PROPERTY_BACKGROUND_WRITE),

  /// Indicates the property can be multithreaded. This is the norm for native DiamondX instruments.
  UTL_PROPERTY_THREAD_SAFE        			= 0x400,
  UTL_PROPERTY_THREAD_BACKGROUND   			= (UTL_PROPERTY_THREAD_SAFE | UTL_PROPERTY_BACKGROUND_TASK),
  UTL_PROPERTY_THREAD_READ_BACKGROUND       = (UTL_PROPERTY_THREAD_SAFE | UTL_PROPERTY_BACKGROUND_READ),
  UTL_PROPERTY_THREAD_WRITE_BACKGROUND      = (UTL_PROPERTY_THREAD_SAFE | UTL_PROPERTY_BACKGROUND_WRITE),

  /// Property with cache and no Write and Read methods
  UTL_PROPERTY_CACHE_ONLY                   = (UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ),
  
  /// Property with cache and no Read method
  UTL_PROPERTY_WRITE_ONLY                   = UTL_PROPERTY_WITHOUT_READ,

  /// Property with cache and no Write method
  UTL_PROPERTY_READ_ONLY                    = UTL_PROPERTY_WITHOUT_WRITE
};

/// Property value type bit field
/** It describes the value type for the property manager to be able to validate
    the type of the actual value being passed to the property. */
enum UTL_PROPERTY_VALUE_TYPE
{
  /// Invalid property type
  UTL_PROPERTY_VALUE_INVALID              = 0x00000000,
                                          
  /// Scalar value                                          
  UTL_PROPERTY_VALUE_S                    = 0x00000001,
  
  /// Scalar 1D array
  UTL_PROPERTY_VALUE_S1D                  = 0x00000002,

  /// Scalar 2D array
  UTL_PROPERTY_VALUE_S2D                  = 0x00000004,

  /// Multisite value
  UTL_PROPERTY_VALUE_M                    = 0x00000008,

  /// Multisite 1D array
  UTL_PROPERTY_VALUE_M1D                  = 0x00000010,

  /// Multisite 2D array
  UTL_PROPERTY_VALUE_M2D                  = 0x00000020,

  /// Multisite 1D array along with pins
  UTL_PROPERTY_VALUE_PM1D                 = 0x00000040,

  /// Multisite 2D array along with pins
  UTL_PROPERTY_VALUE_PM2D                 = 0x00000080,

  /// Generic value (int or structure)
  UTL_PROPERTY_VALUE_GENERIC              = 0x00000100,

  /// Generic value (int or structure) along with pins
  UTL_PROPERTY_VALUE_GENERIC_PINML        = 0x00000200,
                                          
  /// Integer value
  UTL_PROPERTY_VALUE_INT                  = 0x00010000,

  /// Unsigned integer value
  UTL_PROPERTY_VALUE_UNSIGNED             = 0x00020000,

  /// Floating point value (64-bit)
  UTL_PROPERTY_VALUE_FLOAT                = 0x00040000,

  /// Boolean value
  UTL_PROPERTY_VALUE_BOOL                 = 0x00080000,

  /// String value
  UTL_PROPERTY_VALUE_STRING               = 0x00100000,

  /// Enumerated value
  UTL_PROPERTY_VALUE_ENUM                 = 0x00200000,

  /// Structure as value
  UTL_PROPERTY_VALUE_STRUCT               = 0x00400000,

  /// Pin as value
  UTL_PROPERTY_VALUE_PIN                  = 0x00800000,

  /// A pin group as value
  UTL_PROPERTY_VALUE_PINML                = 0x01000000,

  /// Any structured variable as value
  UTL_PROPERTY_VALUE_BASICVAR             = 0x02000000,

  /// IntS value
	UTL_PROPERTY_VALUE_INT_S                = UTL_PROPERTY_VALUE_INT | UTL_PROPERTY_VALUE_S,		 

  /// IntS1D value
  UTL_PROPERTY_VALUE_INT_S1D              = UTL_PROPERTY_VALUE_INT | UTL_PROPERTY_VALUE_S1D,		 

  /// IntS2D value
  UTL_PROPERTY_VALUE_INT_S2D              = UTL_PROPERTY_VALUE_INT | UTL_PROPERTY_VALUE_S2D,		 

  /// IntM value
	UTL_PROPERTY_VALUE_INT_M                = UTL_PROPERTY_VALUE_INT | UTL_PROPERTY_VALUE_M, 

  /// IntM1D value
	UTL_PROPERTY_VALUE_INT_M1D              = UTL_PROPERTY_VALUE_INT | UTL_PROPERTY_VALUE_M1D, 

  /// IntM2D value
	UTL_PROPERTY_VALUE_INT_M2D              = UTL_PROPERTY_VALUE_INT | UTL_PROPERTY_VALUE_M2D, 

  /// IntM1D value along with pins
  UTL_PROPERTY_VALUE_INT_PM1D             = UTL_PROPERTY_VALUE_INT | UTL_PROPERTY_VALUE_PM1D, 

  /// IntM2D value along with pins
  UTL_PROPERTY_VALUE_INT_PM2D             = UTL_PROPERTY_VALUE_INT | UTL_PROPERTY_VALUE_PM2D, 

  /// Fundamental int value
  UTL_PROPERTY_VALUE_INT_GENERIC          = UTL_PROPERTY_VALUE_INT | UTL_PROPERTY_VALUE_GENERIC,

  /// Fundamental int value along with pins
  UTL_PROPERTY_VALUE_INT_GENERIC_PINML    = UTL_PROPERTY_VALUE_INT | UTL_PROPERTY_VALUE_GENERIC_PINML,

  /// UnsignedS value
  UTL_PROPERTY_VALUE_UNSIGNED_S           = UTL_PROPERTY_VALUE_UNSIGNED | UTL_PROPERTY_VALUE_S,		 

  /// UnsignedS1D value
  UTL_PROPERTY_VALUE_UNSIGNED_S1D         = UTL_PROPERTY_VALUE_UNSIGNED | UTL_PROPERTY_VALUE_S1D,		 

  /// UnsignedS2D value
  UTL_PROPERTY_VALUE_UNSIGNED_S2D         = UTL_PROPERTY_VALUE_UNSIGNED | UTL_PROPERTY_VALUE_S2D,		 

  /// UnsignedM value
  UTL_PROPERTY_VALUE_UNSIGNED_M           = UTL_PROPERTY_VALUE_UNSIGNED | UTL_PROPERTY_VALUE_M, 

  /// UnsignedM1D value
  UTL_PROPERTY_VALUE_UNSIGNED_M1D         = UTL_PROPERTY_VALUE_UNSIGNED | UTL_PROPERTY_VALUE_M1D, 

  /// UnsignedM2D value
  UTL_PROPERTY_VALUE_UNSIGNED_M2D         = UTL_PROPERTY_VALUE_UNSIGNED | UTL_PROPERTY_VALUE_M2D, 

  /// UnsignedM1D value along with pins
  UTL_PROPERTY_VALUE_UNSIGNED_PM1D        = UTL_PROPERTY_VALUE_UNSIGNED | UTL_PROPERTY_VALUE_PM1D, 

  /// UnsignedM2D value along with pins
  UTL_PROPERTY_VALUE_UNSIGNED_PM2D        = UTL_PROPERTY_VALUE_UNSIGNED | UTL_PROPERTY_VALUE_PM2D, 
                                          
  /// FloatS value
  UTL_PROPERTY_VALUE_FLOAT_S              = UTL_PROPERTY_VALUE_FLOAT | UTL_PROPERTY_VALUE_S,		 

  /// FloatS1D value
  UTL_PROPERTY_VALUE_FLOAT_S1D            = UTL_PROPERTY_VALUE_FLOAT | UTL_PROPERTY_VALUE_S1D,		 

  /// FloatS2D value
  UTL_PROPERTY_VALUE_FLOAT_S2D            = UTL_PROPERTY_VALUE_FLOAT | UTL_PROPERTY_VALUE_S2D,		 

  /// FloatM value
  UTL_PROPERTY_VALUE_FLOAT_M              = UTL_PROPERTY_VALUE_FLOAT | UTL_PROPERTY_VALUE_M, 

  /// FloatM1D value
  UTL_PROPERTY_VALUE_FLOAT_M1D            = UTL_PROPERTY_VALUE_FLOAT | UTL_PROPERTY_VALUE_M1D, 

  /// FloatM2D value
  UTL_PROPERTY_VALUE_FLOAT_M2D            = UTL_PROPERTY_VALUE_FLOAT | UTL_PROPERTY_VALUE_M2D, 

  /// FloatM1D value along with pins
  UTL_PROPERTY_VALUE_FLOAT_PM1D           = UTL_PROPERTY_VALUE_FLOAT | UTL_PROPERTY_VALUE_PM1D, 

  /// FloatM2D value along with pins
  UTL_PROPERTY_VALUE_FLOAT_PM2D           = UTL_PROPERTY_VALUE_FLOAT | UTL_PROPERTY_VALUE_PM2D, 
                                          
  /// BoolS value
  UTL_PROPERTY_VALUE_BOOL_S               = UTL_PROPERTY_VALUE_BOOL | UTL_PROPERTY_VALUE_S,		 

  /// BoolS1D value
  UTL_PROPERTY_VALUE_BOOL_S1D             = UTL_PROPERTY_VALUE_BOOL | UTL_PROPERTY_VALUE_S1D,		 

  /// BoolS2D value
  UTL_PROPERTY_VALUE_BOOL_S2D             = UTL_PROPERTY_VALUE_BOOL | UTL_PROPERTY_VALUE_S2D,		 

  /// BoolM value
  UTL_PROPERTY_VALUE_BOOL_M               = UTL_PROPERTY_VALUE_BOOL | UTL_PROPERTY_VALUE_M, 

  /// BoolM1D value
  UTL_PROPERTY_VALUE_BOOL_M1D             = UTL_PROPERTY_VALUE_BOOL | UTL_PROPERTY_VALUE_M1D, 

  /// BoolM2D value
  UTL_PROPERTY_VALUE_BOOL_M2D             = UTL_PROPERTY_VALUE_BOOL | UTL_PROPERTY_VALUE_M2D, 

  /// BoolM1D value along with pins
  UTL_PROPERTY_VALUE_BOOL_PM1D            = UTL_PROPERTY_VALUE_BOOL | UTL_PROPERTY_VALUE_PM1D, 

  /// BoolM2D value along with pins
  UTL_PROPERTY_VALUE_BOOL_PM2D            = UTL_PROPERTY_VALUE_BOOL | UTL_PROPERTY_VALUE_PM2D, 
                                          
  /// StringS value                                          
  UTL_PROPERTY_VALUE_STRING_S             = UTL_PROPERTY_VALUE_STRING | UTL_PROPERTY_VALUE_S,		 

  /// StringS1D value                                          
  UTL_PROPERTY_VALUE_STRING_S1D           = UTL_PROPERTY_VALUE_STRING | UTL_PROPERTY_VALUE_S1D,		 

  /// StringS2D value                                          
  UTL_PROPERTY_VALUE_STRING_S2D           = UTL_PROPERTY_VALUE_STRING | UTL_PROPERTY_VALUE_S2D,		 

  /// StringM value                                          
  UTL_PROPERTY_VALUE_STRING_M             = UTL_PROPERTY_VALUE_STRING | UTL_PROPERTY_VALUE_M, 

  /// StringM1D value                                          
  UTL_PROPERTY_VALUE_STRING_M1D           = UTL_PROPERTY_VALUE_STRING | UTL_PROPERTY_VALUE_M1D, 

  /// StringM2D value                                          
  UTL_PROPERTY_VALUE_STRING_M2D           = UTL_PROPERTY_VALUE_STRING | UTL_PROPERTY_VALUE_M2D, 

  /// StringM1D value along with pins                                          
  UTL_PROPERTY_VALUE_STRING_PM1D          = UTL_PROPERTY_VALUE_STRING | UTL_PROPERTY_VALUE_PM1D, 

  /// StringM2D value along with pins                                          
  UTL_PROPERTY_VALUE_STRING_PM2D          = UTL_PROPERTY_VALUE_STRING | UTL_PROPERTY_VALUE_PM2D, 
                                          
  /// EnumS value                                          
  UTL_PROPERTY_VALUE_ENUM_S               = UTL_PROPERTY_VALUE_ENUM | UTL_PROPERTY_VALUE_S,		 

  /// EnumS1D value                                          
  UTL_PROPERTY_VALUE_ENUM_S1D             = UTL_PROPERTY_VALUE_ENUM | UTL_PROPERTY_VALUE_S1D,		 

  /// EnumS2D value                                          
  UTL_PROPERTY_VALUE_ENUM_S2D             = UTL_PROPERTY_VALUE_ENUM | UTL_PROPERTY_VALUE_S2D,		 

  /// EnumM value                                          
  UTL_PROPERTY_VALUE_ENUM_M               = UTL_PROPERTY_VALUE_ENUM | UTL_PROPERTY_VALUE_M, 

  /// EnumM1D value                                          
  UTL_PROPERTY_VALUE_ENUM_M1D             = UTL_PROPERTY_VALUE_ENUM | UTL_PROPERTY_VALUE_M1D, 

  /// EnumM2D value                                          
  UTL_PROPERTY_VALUE_ENUM_M2D             = UTL_PROPERTY_VALUE_ENUM | UTL_PROPERTY_VALUE_M2D, 

  /// EnumM1D value along with pins                                          
  UTL_PROPERTY_VALUE_ENUM_PM1D            = UTL_PROPERTY_VALUE_ENUM | UTL_PROPERTY_VALUE_PM1D, 

  /// EnumM2D value along with pins                                          
  UTL_PROPERTY_VALUE_ENUM_PM2D            = UTL_PROPERTY_VALUE_ENUM | UTL_PROPERTY_VALUE_PM2D, 

  /// Structure as value
  UTL_PROPERTY_VALUE_STRUCT_GENERIC       = UTL_PROPERTY_VALUE_STRUCT | UTL_PROPERTY_VALUE_GENERIC,
  
  /// Structure as value along with pins
  UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML = UTL_PROPERTY_VALUE_STRUCT | UTL_PROPERTY_VALUE_GENERIC_PINML,

  /// PinM as value
	UTL_PROPERTY_VALUE_PIN_M                = UTL_PROPERTY_VALUE_PIN | UTL_PROPERTY_VALUE_S,

  /// PinML as value
	UTL_PROPERTY_VALUE_PIN_ML               = UTL_PROPERTY_VALUE_PINML | UTL_PROPERTY_VALUE_S, 
                                          
  /// BasicVar value                                        
	UTL_PROPERTY_VALUE_BASICVAR_S           = UTL_PROPERTY_VALUE_BASICVAR | UTL_PROPERTY_VALUE_S,
};

/// Diagnostic dispatcher action for use with the UTLDCVDispatchStruct structure.
enum UTL_DISPATCH_ACTION
{
    /// Execute the diagnostic InitParam function
    UTL_DCV_INIT_PARAMS,             

    /// Execute the diagnostic TaskSetup function
    UTL_DCV_TASK_SETUP,              
    
    /// Execute the diagnostic RunTask function
    UTL_DCV_TASK_EXECUTE,            

    /// Execute the diagnostic Cleanup function
    UTL_DCV_TASK_CLEANUP,            
    
    /// Execute the diagnostic UpdateCharParams function
    UTL_DCV_UPDATE_CHAR_PARAMS,
    
    /// Unload the current library (useful after compilation) 163665
    UTL_DCV_UNLOAD_LIBRARY
};

/// Maximum number of concurrent test sections.
const int UTL_PROPERTY_NUMBER_OF_CONCURRENT_SECTIONS = 16; 

/// Property base class
/** Upper layer property classes derive from it before the driver writer can
    derive his own property objects. */
class UTL_PROPERTY
{
  public:

    /// Constructor. It instantiates the property base and saves the arguments.
    /** The ID needs to be unique for the given property manager / generic driver.
        The value type indicates the valid type of value to pass to the property
        methods. The decription indicates which property methods/features are implemented
        in the derived class.*/
  	UTL_PROPERTY (int property_id, UTL_PROPERTY_VALUE_TYPE value_type, UTL_PROPERTY_DESCRIPTION description);
    /// Destructor
	virtual ~UTL_PROPERTY();
  
    /// Returns the property ID.
  	int GetID () const
    { 
      return ID; 
    }

	/// Returns the number of times the property needs to be called in order to complete all HW interactions
    /** This is intended for use with global physical drivers where the global driver
        calls the same property of a number of physical drivers multiple times, waiting
        for the queued delays to expire in between. It's a mechanism to prevent the 
        serialization of settling delays that need to occur durring the property execution. */
	int GetNumStages ()
	  {
		return NUM_STAGES;
	  }

	/// Sets the number of times the property needs to be called in order to complete all HW interactions
    /** This is intended for use with global physical drivers where the global driver
        calls the same property of a number of physical drivers multiple times, waiting
        for the queued delays to expire in between. It's a mechanism to prevent the 
        serialization of settling delays that need to occur durring the property execution. */
	void SetNumStages( int stage_number )
	  {
		NUM_STAGES = stage_number;
	  }
	
    /// Returns a pointer to the driver stored by the SetDriver method.
    UTL_DRIVER* GetDriver() const
    { 
      return Driver; 
    }
  
    /// Returns the property description
    UTL_PROPERTY_DESCRIPTION GetDescription () const
    { 
      return Description; 
    }

    /// Returns the property name as registered with the property manager
    const UTL::StringS& GetName() const;

    /// Returns the property units as registered with the property manager
    const UTL::StringS& GetUnits() const;

    /// Returns the value type. It's used by the property manager to check if its method type matches property value passed by the generic driver.
    UTL_PROPERTY_VALUE_TYPE GetValueType () const
    { 
      return ValueType; 
    }

    /// Returns true if the property has cache.
    bool HasCache() const 
    { 
      return !(Description & UTL_PROPERTY_WITHOUT_CACHE); 
    }

    /// Returns true if the property has concurrent cache.
    bool HasConcurrentCache() const 
    { 
      return (!(Description & UTL_PROPERTY_WITHOUT_CACHE) && 
              (Description & UTL_PROPERTY_WITH_CONCURRENT_CACHE));
    }

    /// Returns true if the property has constant constraints.
    bool HasConstantConstraints() const 
    { 
      return (!(Description & UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS)); 
    }

    /// Returns the global stored states support flag
    bool HasGlobalStoredStateSupport() const
    { 
      return !(Description & UTL_PROPERTY_WITHOUT_GLOBAL_SS); 
    }

    /// Returns the local stored states support flag
    bool HasLocalStoredStateSupport() const
    { 
      return !(Description & UTL_PROPERTY_WITHOUT_LOCAL_SS); 
    }

    /// Returns true if the property has a Read() method.
    bool HasRead() const 
    { 
      return !(Description & UTL_PROPERTY_WITHOUT_READ); 
    }

    /// Returns true if the property supports validation.
    bool HasValidate() const 
    { 
      return !(Description & UTL_PROPERTY_WITHOUT_VALIDATE); 
    }

    /// Returns true if the property has a Write() method.
    bool HasWrite() const 
    { 
      return !(Description & UTL_PROPERTY_WITHOUT_WRITE); 
    }

    /// Returns true if the property support validation calls in the context of a test method ParamCheck method.
    bool HasParamCheckSupport() const
    { 
      return (Description & UTL_PROPERTY_WITH_PARAMCHECK_SUPPORT); 
    }

    /// Returns true if the property support multithreading.
    bool IsThreadSafe() const
    { 
      return (Description & UTL_PROPERTY_THREAD_SAFE); 
    }

    /// Returns true if the property uses background execution (minimal CPU usage) such as HW DMA.
    bool IsBackgroundTask(UTL_PROPERTY_DESCRIPTION msk) const
    { 
      return ((Description & msk) == msk);
    }

    /// Stores a pointer to the driver
    void SetDriver(UTL_DRIVER* driver)
    { 
      Driver = driver; 
    }

    /// Initializes the cache with the initial value passed to the constructor of the derived class. 
    /** This method is meant to be overriden by the derived class that knows how to deal with the cache.*/
    virtual void InitializeCache(const int instance = -1)
    {
    }
    typedef UTL_PROPERTY Impl_InitCacheI;  // Define self as implementer of InitCache method

    /// Sets the cache dirty flag.
    /** That will cause any value to be considered non-redundant until the cache is updated. 
        This method needs to be implemented in the derived classes that know how to handle the cache.*/
    virtual void SetCacheDirty()
    {
    }
    typedef UTL_PROPERTY Impl_SetCacheDirtyE; // Define self as implementer of SetCacheDirty method

    /// Sets the cache dirty flag for the given pins.
    /** That will cause any value to be considered non-redundant until the cache is updated.
        This method needs to be implemented in the derived classes that know how to handle the cache.*/
    virtual void SetCacheDirty(const UTL::PinML& pins)
    {
    }

    /// Sets the cache dirty flag for the given pins.
    /** That will cause any value to be considered non-redundant until the cache is updated.
        This method needs to be implemented in the derived classes that know how to handle the cache.*/
    virtual void SetCacheDirty(const utl_IPinML& pins)
    {
    }
    typedef UTL_PROPERTY Impl_SetCacheDirtyIPin; // Define self as implementer of SetCacheDirty method

    /// Returns the cache dirty flag for a scalar property value
    /** This method is meant to be overriden by the derived class that knows how to deal with the cache.*/
    virtual void GetCacheDirty(UTL::BoolS& dirty)
    {
    }
    typedef UTL_PROPERTY Impl_GetCacheDirtyBoolS; // Define self as implementer of GetCacheDirty method

    /// Returns the cache dirty flags for a multisite property value
    /** This method is meant to be overriden by the derived class that knows how to deal with the cache.*/
    virtual void GetCacheDirty(UTL::BoolM& value)
    {
    }
    typedef UTL_PROPERTY Impl_GetCacheDirtyBoolM; // Define self as implementer of GetCacheDirty method

    /// Returns the cache dirty flags for a PM1D property
    /** This method is meant to be overriden by the derived class that knows how to deal with the cache.*/
    virtual void GetCacheDirty(const utl_IPinML& pins, UTL::BoolM1D& value)
    {
    }
    typedef UTL_PROPERTY Impl_GetCacheDirtyIPinBoolM; // Define self as implementer of GetCacheDirty method

    /// Returns a string representation of the property data.
    /** This method is meant to be overriden by the derived class that knows how to deal with the cache.*/
    virtual UTL::StringS GetText()
    { 
      return "<not applicable>"; 
    }
    typedef UTL_PROPERTY Impl_GetTextE; // Define self as implementer of GetText method

    /// Returns a string representation of the pin based property data
    /** This method is meant to be overriden by the derived class that knows how to deal with the cache.*/
    virtual UTL::StringS GetText(const utl_IPinML& pins)
    { 
      return "<not applicable>"; 
    }
    typedef UTL_PROPERTY Impl_GetTextIPin; // Define self as implementer of GetText method

    /// Reports an error for a missing property method implementation.
    bool NeedImplementation(const char* method) const;

    /// Callback to set the concurrent cache on start of concurrent test.
    virtual void InitConcurrentPropertyCache(void)
    {
      // Intentionally left blank
    }
    typedef UTL_PROPERTY Impl_InitConcPropCacheE; // Define self as implementer of InitConcPropCache method
 
    /// Sets the active section number. Used under Concurrent TestGroup context.
    static void SetSectionNum(int sectionNum);

    /// Gets the active section number. Used under Concurrent TestGroup context.
    /** Defaults to -1 when not under Concurrent TestGroup context.
        Valid values under Concurrent TestGroup are greater or equal to zero. */
    static int GetSectionNum(void)
    {
      return (UTL_PROPERTY::SectionNumber);
    }

    /// This function iterates over the concurrent cached objects initializing the cache for the start of a concurrent test block.
    static void InitConcurrentCache( void )
    {
      int numberOfCachedProperties = UTL_PROPERTY::ConcurrentCachedProperties.size();
      for (int ii = 0; ii < numberOfCachedProperties; ++ii) 
      {
        UTL_PROPERTY *ptr = UTL_PROPERTY::ConcurrentCachedProperties[ii];
        if ( 0 != ptr ) 
        {
          ptr->InitConcurrentPropertyCache();
        }
      }
    }
  protected:

    /// Driver pointer
    UTL_DRIVER* Driver;

    /// Cache update type
    UTL_CACHE_UPDATE_TYPE CacheUpdateType;

  private:
    // Static member to store the active section number for the Properties
    static int SectionNumber;

    // static member vector of objects w/concurrent cache
    static std::vector<UTL_PROPERTY *> ConcurrentCachedProperties;

    // Property identifier in the list of properties for the given generic interface.
    int ID;

    // Property value type.
    UTL_PROPERTY_VALUE_TYPE ValueType;

    // Property descrition.
    UTL_PROPERTY_DESCRIPTION Description;

	// Number of times an xxx_HW driver needs to be called to complete all the HW Writes
	int NUM_STAGES;

    // Register the current property for InitConcurrentCache
    void RegisterConcurrentCachedProperty( void )
    {
      UTL_PROPERTY::ConcurrentCachedProperties.push_back( this );
    }

    // Unregister the current property for InitConcurrentCache
    void UnregisterConcurrentCachedProperty()
    {
      int numOfCCProperties = UTL_PROPERTY::ConcurrentCachedProperties.size();
      for (int ii = 0; ii < numOfCCProperties; ++ii)
      {
        if ( UTL_PROPERTY::ConcurrentCachedProperties[ii] == this )
        {
          UTL_PROPERTY::ConcurrentCachedProperties[ii] = 0;
          break;
        }
      }
    }
};



/// Property template base class for S/S1D/S2D/M/M1D/M2D types of value without cache.
template <typename Tvalue>
class UTL_PROPERTY_BASE : public UTL_PROPERTY
{
  public:

    /// Constructor - it instantiates the property template and the saves arguments in the base class.
  	UTL_PROPERTY_BASE (int property_id, UTL_PROPERTY_VALUE_TYPE value_type, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY(property_id, value_type, description) 
    {
    }
  
    /// Calls Read to return the value from hardware for the lack of cache.
    virtual void Get(Tvalue& value)
    { 
      Read(value); 
    }

    /// Reads the value from hardware. Needs to be implemented in derived classes.
    virtual void Read(Tvalue& value)
    { 
      NeedImplementation("void Read(Tvalue& value)"); 
    }

    /// Validates the value against the constraints. Needs to be implemented in derived classes.
    virtual bool Validate(const Tvalue& value) const
    { 
      return NeedImplementation("bool Validate(const Tvalue& value) const"); 
    }

    /// Writes the value to the hardware. Needs to be implemented in derived classes.
    virtual void Write(const Tvalue& value)
    { 
      NeedImplementation("void Write(const Tvalue& value)"); 
    }

// @cond INTERNAL
    // just to support the property manager
    virtual void SetCache(const Tvalue& value)
    {
    }

    virtual void SetUnitsIfUndefined(Tvalue& value, const UTL::StringS& unit) const 
    {
    }
// @endcond
};

// @cond INTERNAL
template<> inline void UTL_PROPERTY_BASE<UTL::FloatS>  ::SetUnitsIfUndefined(UTL::FloatS&   value, const UTL::StringS& unit) const  { if (!(unit == UTL::UTL_VOID)) value.SetUnitsIfUndefined(unit); }
template<> inline void UTL_PROPERTY_BASE<UTL::FloatS1D>::SetUnitsIfUndefined(UTL::FloatS1D& value, const UTL::StringS& unit) const  { if (!(unit == UTL::UTL_VOID)) value.SetUnitsIfUndefined(unit); }
template<> inline void UTL_PROPERTY_BASE<UTL::FloatS2D>::SetUnitsIfUndefined(UTL::FloatS2D& value, const UTL::StringS& unit) const  { if (!(unit == UTL::UTL_VOID)) value.SetUnitsIfUndefined(unit); }
template<> inline void UTL_PROPERTY_BASE<UTL::FloatM>  ::SetUnitsIfUndefined(UTL::FloatM&   value, const UTL::StringS& unit) const  { if (!(unit == UTL::UTL_VOID)) value.SetUnitsIfUndefined(unit); }
template<> inline void UTL_PROPERTY_BASE<UTL::FloatM1D>::SetUnitsIfUndefined(UTL::FloatM1D& value, const UTL::StringS& unit) const  { if (!(unit == UTL::UTL_VOID)) value.SetUnitsIfUndefined(unit); }
template<> inline void UTL_PROPERTY_BASE<UTL::FloatM2D>::SetUnitsIfUndefined(UTL::FloatM2D& value, const UTL::StringS& unit) const  { if (!(unit == UTL::UTL_VOID)) value.SetUnitsIfUndefined(unit); }
// @endcond


/// Property template base class for S/S1D/S2D/M/M1D/M2D types of value without cache.
template <typename Tvalue>
class UTL_PROPERTY_BASIC : public UTL_PROPERTY_BASE<Tvalue>
{
  public:

    /// Constructor - it instantiates the property template and the saves arguments in the base class.
  	UTL_PROPERTY_BASIC (int property_id, UTL_PROPERTY_VALUE_TYPE value_type, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_BASE<Tvalue>(property_id, value_type, description) 
    {
    }
  
    /// Returns a text representation of the property data
    virtual UTL::StringS GetText()
    { 
      Tvalue value; 
      this->Get((Tvalue&)value); 
      return value.GetText(); 
    }
    typedef UTL_PROPERTY_BASIC<Tvalue> Impl_GetTextE; // Redefine implementer of GetText as self
};

/// Property template base class for M1D/M2D types of values with pins and no cache.
template <typename Tvalue, typename Tvalid>
// Tvalue M1D/M2D
// Tvalid M/M1D   (used for hardware type validation)
class UTL_PROPERTY_PIN_BASE: public UTL_PROPERTY
{
  public:
    /// Constructor - it instantiates the property template and the saves arguments in the base class.
  	UTL_PROPERTY_PIN_BASE (int property_id, UTL_PROPERTY_VALUE_TYPE value_type, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY(property_id, value_type, description) 
    {
    }
  
    /// Calls Read to return the value from hardware for the lack of cache.
    virtual void Get(const utl_IPinML& pins, Tvalue& value)
    { 
      Read(pins, value); 
    }

    /// Reads the value from hardware. Needs to be implemented in derived classes.
    virtual void Read(const utl_IPinML& pins, Tvalue& value)
    { 
      NeedImplementation("void Read(const utl_IPinML& pins, Tvalue& value)"); 
    }

    /// Validates the value against the constraints. Needs to be implemented in derived classes.
    virtual bool Validate(const utl_IPinML& pins, const Tvalue& value) const
    { 
      return NeedImplementation("bool Validate(const utl_IPinML& pins, const Tvalue& value) const"); 
    }

    /// Validates the value against the constraints for a given hardware type. Needs to be implemented in derived classes.
    virtual bool Validate(int hardware_type_id, const Tvalid& value) const
    { 
      return NeedImplementation("bool Validate(int hardware_type_id, const Tvalid& value) const"); 
    }

    /// Writes the value to the hardware. Needs to be implemented in derived classes.
    virtual void Write(const utl_IPinML& pins, const Tvalue& value)
    { 
      NeedImplementation("void Write(const utl_IPinML& pins, const Tvalue& value)"); 
    }

// @cond INTERNAL
    // just to support the property manager
    virtual void SetCache(const utl_IPinML& pins, const Tvalue& value)
    {
    }

    virtual void SetUnitsIfUndefined(Tvalue& value, const UTL::StringS& unit) const 
    {
    }
// @endcond
};

// @cond INTERNAL
template<> inline void UTL_PROPERTY_PIN_BASE<UTL::FloatM1D, UTL::FloatM>  ::SetUnitsIfUndefined(UTL::FloatM1D& value, const UTL::StringS& unit) const  { value.SetUnitsIfUndefined(unit); }
template<> inline void UTL_PROPERTY_PIN_BASE<UTL::FloatM2D, UTL::FloatM1D>::SetUnitsIfUndefined(UTL::FloatM2D& value, const UTL::StringS& unit) const  { value.SetUnitsIfUndefined(unit); }
// @endcond

/// PinBase Indexer for Cache / Driver indexing when PinSRec.Instance is not the real cache index.
class UTL_PROPERTY_PINBASE_INDEXER {
 public:
	UTL_PROPERTY_PINBASE_INDEXER() { 
	}
	virtual ~UTL_PROPERTY_PINBASE_INDEXER() {
	}

	// returns default cache / pinIndexer where GetPinInstance returns PinSRec.GetInstance();
	static const UTL_PROPERTY_PINBASE_INDEXER &GetDefaultIndexer(); 

	// Pure virtual interfaces to assure only created from sub-class objects.
    virtual int GetPinInstance(const utl_PinSRec&) const = 0; // Default is utl_PinSRec.GetInstance();
	virtual int GetNumInstances(int numInstances) const = 0; // Default is numInstances.

 private: // Disallow copies of any kind;
	UTL_PROPERTY_PINBASE_INDEXER(const UTL_PROPERTY_PINBASE_INDEXER&);
	UTL_PROPERTY_PINBASE_INDEXER &operator=(const UTL_PROPERTY_PINBASE_INDEXER&);
};

/// Generic structure base class for passing to properties as a value.
class UTL_GENERIC_STRUCT
{
  public:
    virtual ~UTL_GENERIC_STRUCT() {}

 // @cond INTERNAL
    virtual UTL_GENERIC_STRUCT& operator = (const UTL_GENERIC_STRUCT& other) 
    { 
      return *this; 
    }

    virtual bool operator == (const UTL_GENERIC_STRUCT& other) 
    { 
      return false; 
    }

    virtual const UTL::StringS GetText()
    { 
      return UTL::UTL_VOID; 
    }

    virtual const int GetSize()
    { 
      return 0; 
    }

    virtual void AddResultStruct(UTL_DRIVER* driver)
    { 
    }

// @endcond
};

/// Generic structure template class for passing to properties as a value.
/** This template should be used with the corresponding ReadProperty
    method of the Property Manager to allow each physical driver to populate
    a separate results structure. The derived class can add elements to
    pass down to all drivers and through the template it can define the 
    the return structure. The property manager will add a result structure
    for each driver. The driver will be able to obtain it through the 
    GetResultStruct method. The caller can obtain the results structures
    the same way knowing the driver pointers or it can simply iterate through
    the map returned by the GetResultStructMap method. */ 
template <typename T>
class UTL_GENERIC_STRUCT_PER_DRIVER: public UTL_GENERIC_STRUCT
{
// @cond INTERNAL
    LTXC::Cosmos::Mutex ResultStructMutex;
// @endcond

	/// Map of result structures, one per driver
    std::map<UTL_DRIVER*, T> ResultStructMap;
    
  public:

// @cond INTERNAL
    virtual UTL_GENERIC_STRUCT_PER_DRIVER& operator = (
    	const UTL_GENERIC_STRUCT_PER_DRIVER& other) 
    { 
    	ResultStructMap = other.ResultStructMap;
      	return *this; 
    }
// @endcond

	/// Adds a blank structure for a given driver.
    void AddResultStruct(UTL_DRIVER* driver)
    { 
		LTXC::Cosmos::Mutex::Lock lock(ResultStructMutex);
      	ResultStructMap.insert(std::pair<UTL_DRIVER*, T>(driver, T())); 
    }

	/// Returns a structure for a given driver.
    T& GetResultStruct(UTL_DRIVER* driver)
    { 
		LTXC::Cosmos::Mutex::Lock lock(ResultStructMutex);
      	return ResultStructMap[driver]; 
    }

	/// Returns the result structure map. Useful for linear iteration.
    std::map<UTL_DRIVER*, T>& GetResultStructMap()
    { 
      	return ResultStructMap; 
    }
};

/// Structure passed to the pin type interpreter properties (e.g. VI_PR_PT_INTR).
/** These events occur at program load and every time the user edits pin types 
    or the pin map. The interpreter property needs to
    translate the pin type object information into a list of MCLs (master cells), each
    containing an ID, a hardware type to identify the given driver, a pin expression,
    a value expression, and an optional modifier such as range identifier. 
    The pin type object has a method for creating an MCL - AddCellToPTRanges. */
struct UTLPinTypeStruct : public UTL_GENERIC_STRUCT
{
   /// Construstor - saves the pin type ID object.
   UTLPinTypeStruct(unsigned int pintypeObjID) : UTL_GENERIC_STRUCT(), PinTypeObjID(pintypeObjID), Stat(true), DoReset(false) { }

   /// Pin type ID object. 
   /** Can be used to instantiate the actual pin type object (UTLPinType).
       The pin type object provides methods for accessing the values entered
       in PackageTool's pin type editor and creating an MCL 
       (e.g. UTLPinType::AddCellToPTRanges). */
   unsigned int PinTypeObjID;

// @cond INTERNAL
   bool Stat;
// @endcond
   
   /// Pin type reset flag. 
   /** A structure with that flag set is passed right before sending the 
       actual pin type object IDs. It's intended for the instrument drivers to 
       reset any cache related with previosly processed pin types. */
   bool DoReset;
};

/// Structure passed to the Levels object interpreter properties (e.g. VI_PR_LVL_INTR).
/** These events occur for each Levels column at least once and every time the 
    user edits Levels objects. The interpreter property needs to
    translate the object information into a list of MCLs (master cells), each
    containing an ID, a hardware type to identify the given driver, a pin expression,
    a value expression, and an optional modifier such as range identifier. 
    The column object has a method for creating an MCL - AddHardwareCell. */
struct UTLLevelsStruct : public UTL_GENERIC_STRUCT
{
    /// Construstor - saves the object ID, column index, and column type.
    UTLLevelsStruct(unsigned int levelsObjID, int columnIndex, UTL::LEVELS_COL_TYPE type):UTL_GENERIC_STRUCT(),LevelsObjID(levelsObjID), ColumnIndex(columnIndex), Type(type)
    { }
    
    /// Levels object ID. Can be used to instantiate the actual Levels object (UTLLevels).
    unsigned int LevelsObjID;

    /// Index of the Levels column being interpreted. 
    /** It can be used to obtain the column object (e.g. UTLVIColumn) with a 
        UTLLevels method (e.g. UTLLevels::GetVIColumn). The column object 
        provides methods to access the column cells and create an MCL 
        (e.g. UTLVIColumn::AddHardwareCell). */
    int ColumnIndex;
    
    /// The type of the Levels column being interpreted.
    UTL::LEVELS_COL_TYPE Type;
};

/// Structure passed to the MCL executive properties (e.g. VI_PR_MCL_EXEC).
/** Each master cell (MCL) is a product of the model interpreter properties.
    It stores an ID, pin expression, hardware type, a multisite value expression, and
    a value modifier such as range. This structure is used to pass the ID, value,
    and modifier to a driver property that knows how to apply this information to 
    the hardware. These properties are pin based, i.e. the pins come down as a
    separate argument to the property Write method. The hardware type information
    is used to determine which driver should get the call.*/
struct UTLMCLCallbackDataStruct : public UTL_GENERIC_STRUCT
{
    /// Constructor - saved the MCL parameters (ID, value, value modifier).
    UTLMCLCallbackDataStruct(int id, const UTL::FloatM &value, int modifier, unsigned int flags = 0):UTL_GENERIC_STRUCT(), Id(id), Value(value), Modifier(modifier), Flags(flags)
    {
    }
    
    /// Master cell ID. It's generated by the interpreter property for the executive to recognize the MCL.
    int Id;
    
    /// The value of the the corresponding expression in the MCL.
    const UTL::FloatM &Value;
    
    /// Value modifier if applicable
    int Modifier;

// @cond INTERNAL
    unsigned int Flags;
    int DomainCxt;
// @endcond
};

/// Structure passed to a diagnostic dispatch property (e.g. VI_PR_DCV_DISPATCH).
struct UTLDCVDispatchStruct : public UTL_GENERIC_STRUCT
{
    /// Constructor - it saves the parameters (action, library name, task name, hardware type name).
    UTLDCVDispatchStruct(UTL_DISPATCH_ACTION act,
            const char *lib,
            const char *task,
            const char *hwtype
            )
        : UTL_GENERIC_STRUCT(), Action(act), LibName(lib), TaskName(task), HardwareType(hwtype), Result(0)
    { }
    
    /// Diagnostic dispatch action
    UTL_DISPATCH_ACTION Action;
    
    /// Diagnostic library name
    const char *LibName;
    
    /// Diagnostic task name
    const char *TaskName;
    
    /// Hardware type name
    const char *HardwareType;
    
    /// Diagnostic task execution result
    int Result;
};

