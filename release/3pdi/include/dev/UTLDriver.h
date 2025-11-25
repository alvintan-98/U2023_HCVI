/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once



#include "dev/UTLDriverManager.h"
#include "dev/UTLProperty.h"

// @cond INTERNAL
static const unsigned short MAX_BRD_NAME_LEN = 31;
// @endcond

// Driver base class.

class UTL_DRIVER
{

public :

	friend  class UTL_DRIVER_MANAGER;

	// Model interfaces suported by the system.
 
    enum	UTL_DRIVER_MODEL
	{
        // Pin map model interface. Required for system drivers. 
		UTL_DRIVER_MODEL_PINMAP,
        // Pin group model interface. Required for system drivers.
		UTL_DRIVER_MODEL_PINGROUP,
        // Pin type model interface. Required for digital and VI drivers.
		UTL_DRIVER_MODEL_PINTYPE,
        // Levels model interface. Required for digital and VI drivers.
		UTL_DRIVER_MODEL_LEVELS,
        // Pattern model interface. Required for digital drivers.
		UTL_DRIVER_MODEL_PATTERN,
        // Patern burst model interface. Required for digital drivers.
		UTL_DRIVER_MODEL_BURST,
        // Patten setup model interface. Required for digital drivers.
		UTL_DRIVER_MODEL_PATSETUP,
        // Sync table model interface. Required for system drivers.
		UTL_DRIVER_MODEL_SYNCTABLE,
        // Pattern debug tool model interface. Required for digital drivers.
		UTL_DRIVER_MODEL_PATDEBUG,
        // Scope tool model interface. Required for digital drivers.
		UTL_DRIVER_MODEL_SCOPETOOL,
        // Hardware tool model interface. Required for digital drivers.
		UTL_DRIVER_MODEL_HWTOOL,
        // Pattern translation model interface. Required for digital drivers.
		UTL_DRIVER_MODEL_TRANSLATE,
        // Object translation model interface. Required for digital drivers.
		UTL_DRIVER_MODEL_TRANSL_OBJ,
        // Serdes tasks model interface. Required by the serdes drivers.
		UTL_DRIVER_MODEL_SERDES_TASK
	};

// @cond INTERNAL
	enum	UTL_DRIVER_SUFFICIENCY
	{
		UTL_DRIVER_SELF_SUFFICIENT,
		UTL_DRIVER_NOT_SELF_SUFFICIENT
	};

	struct	UTL_PROPERTY_NAME
	{
		int					property_id;
		std::string			property_name;
		std::string			property_units;
		UTL_PROPERTY_TYPE	property_type;
	};
// @endcond

    // Board information
	struct	UTL_BOARD_ENTRY
	{
        // The crate the board is installed in (104, 105, etc.)
		unsigned	short	crate;		
        // The slot the board is installed into
		unsigned	short	slot;		

        // 3-digit part number prefix
		unsigned	short	pfx;		
        // 4-digit part number ID
		unsigned	short	id;   

		// 2-digit board variation
        unsigned	short	var;		
        
        // 2-letter board variation (e.g. AB is equal to 0x4142)
		unsigned	short	rev;		

// @cond INTERNAL
		unsigned	short	bank;		//	the board number of the board
		unsigned	short	spare;		//	spare field to help structure alignment
// @endcond

		// The serial number of the board.
        unsigned int	snum;		

// @cond INTERNAL
		void	       		*hss_ptr;	//	pointer to hss object of this board if it exists
		unsigned int	hss_offset;	//	offset address for hss object of this board if it exists
		unsigned int	pad[ 4 ];	//	extra space
// @endcond

		// The board name.
        char	brd_name[ MAX_BRD_NAME_LEN + 1 ];	
	};
	
    // A vector of board information structures
    typedef std::vector<UTL_BOARD_ENTRY> UTL_BOARD_ENTRY_LIST;

protected :

	// The board ID vector and reference (physical driver only)
	//
    
    // Storage for the board information if needed
	UTL_BOARD_ENTRY_LIST  DriverBoards;

    // Reference to the storage of board information if located elsewhere.
	UTL_BOARD_ENTRY_LIST &BoardIDs;

	// The driver name 
	std::string 		DriverName;

	// The generic driver name 
	std::string 		GenericName;

	// The version of the driver
	std::string 		DriverVersion;

	// The type of driver (generic apps, generic diag, physical, etc.)
	UTL_DRIVER_TYPE 	DriverType;

	// The load mode of the driver (runtime or validation)
	UTL_DRIVER_MODE 		DriverMode;

	// A pointer to the property manager
    UTL_PROPERTY_MANAGER 	*PropertyManager;

	// A vector of registered properties (physical driver only)
	std::vector < UTL_PROPERTY * > 	Properties;

	// A pointer to the resource manager
    UTL_RESOURCE_MANAGER 	*ResourceManager;

	// A vector of registered resource descriptors (physical driver only)
	std::vector < const UTL_RESOURCE_DESCRIPTOR * > ResourceDescriptors;

	// A pointer to the delay manager
    UTL_DELAY_MANAGER 	*DelayManager;

    // Number of registered properties
	int	NumberOfProperties;				
    
    // Number of registered resource descriptors
	int	NumberOfResourceDescriptors;	

// @cond INTERNAL
	UTL_DRIVER_SUFFICIENCY	DriverSelfSufficiency;
// @endcond

    // A hardware type filter based on the registered hardware types
	utl_HWAttr DriverFilter;
        utl_HWAttr InstalledDriverFilter; // installed registered hardware types				
public:


	// Generic driver constructor. The driver version is the name of the build (e.g. U3.0.1).
	UTL_DRIVER ( const char 	*driver_name, 
		     	 const char 	*driver_version,
				 UTL_DRIVER_TYPE driver_type );

	// Physical driver constructor. 

	UTL_DRIVER ( const char 	*driver_name, 
				 const char 	*generic__name,
				 const char 	*driver_version,
				 UTL_DRIVER_TYPE driver_type,
				 UTL_DRIVER_SUFFICIENCY	driverSufficiency = UTL_DRIVER_SELF_SUFFICIENT );

	// Destructor. 

	virtual  ~UTL_DRIVER ( void );

	// Returns the driver name.
	const char *GetDriverName ( void ) const;				

	// Returns the name of the generic driver this driver reports to.
	const char *GetGenericName ( void ) const;	

	// Returns the driver version.
	const char *GetDriverVersion ( void ) const;

	// Returns the driver type (generic apps, generic diag, physical).
	UTL_DRIVER_TYPE GetDriverType ( void ) const;

	// Returns the driver ID.
	intptr_t GetDriverID ( void ) const {return (intptr_t)this;}

	// Returns a pointer to the property manager.
	UTL_PROPERTY_MANAGER *GetPropertyManager( void ) const;

	// Returns a pointer to the delay manager.
	UTL_DELAY_MANAGER *GetDelayManager( void ) const;

	// Returns the number of properties.
	int GetPropertiesNum( void ) const;

	// Returns a pointer to a property. Can be use to walk the registered properties.
	UTL_PROPERTY *GetProperty ( int property_id ) const;

	// Returns the pointer to the resource manager.
	UTL_RESOURCE_MANAGER *GetResourceManager( void ) const;

	// Returns the number of resource descriptors.
	int GetResourceDescriptorsNum( void ) const;

	// Returns a pointer to the resource descriptor.
	const UTL_RESOURCE_DESCRIPTOR *GetResourceDescriptor( int resource_index ) const;

	// Returns the HWType filter for the driver
	const utl_HWAttr &GetHWTypeFilter( void ) const			{ return DriverFilter; }
        const utl_HWAttr &GetInstalledHWType ( void ) const             { return InstalledDriverFilter; }
        void AddInstalledHWType ( const utl_HWAttr &hwType )           { InstalledDriverFilter += hwType; }

	// Returns the driver load mode.
	UTL_DRIVER_MODE GetDriverMode ( void ) const;

// @cond INTERNAL
	//	return driver sufficiency state
	//
	UTL_DRIVER_SUFFICIENCY	DriverSelfSufficient( void );
// @endcond

	// Use this to test for reset in any type of polling loop or operation that can take more than 10mS.

	static void CheckForReset();

	// Indicates if the specified model interface is supported.

	virtual bool ModelSupported ( UTL_DRIVER_MODEL model ) const
	{return (DriverSelfSufficiency == UTL_DRIVER_SELF_SUFFICIENT) ? true: false;}

// @cond INTERNAL
	//	dump out the class
	//
	void DebugDump( int mode = 0xFF );
// @endcond

	//
	/////////////////////////////////////////////////////////////////////////
	//
	//	virtual functions below are meant to be overloaded
	//	by the actual drivers
	//
	////////////////////////////////////////////////////////////////////////
	//

	///	Initializes the driver.

	virtual void Initialize( UTL_DRIVER_MODE driver_mode);

	// Method provided for updating shared memory prior to drivers being unloaded

	virtual void PreInitialize( void );

	// Passes the board ID information to the physical driver.

	virtual void SetBoardIDs( UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload );

	// Detects boards and returns a list of board information.

	virtual UTL_BOARD_ENTRY_LIST &GetBoardIDs( bool &noNewBoards ) const;

	// Processs system events
	virtual void ProcessEvent( UTL_DRIVER_EVENT driver_event );

	// Receives messages from other drivers. See the message class for sending.
	virtual void ReceiveMessage( const UTL_DRIVER_MESSAGE& message );

protected:

	// Registers a resource with the resource manager.
	void RegisterResource( const UTL_RESOURCE_DESCRIPTOR *resource );

// @cond INTERNAL
	// Register a resource
	// This is no longer in use
	void RegisterResource( const char *resourceName );
// @endcond

	// Registers a property with the property manager (physical drivers only).
	void RegisterProperty( UTL_PROPERTY *property );

	// Registers a property name with the property manager (generic drivers only).

	void RegisterPropertyName( 	int						property_id,
				      			const char *			property_name,
				      			const char *			property_units,
   				      			UTL_PROPERTY_TYPE		property_type,
							    UTL_PROPERTY_VALUE_TYPE property_value_type );

	// Registers a property name with the property manager (generic drivers only).

	void RegisterPropertyName( 	int						property_id,
				      			const char *			property_name,
				      			const char *			property_units,
   				      			UTL_PROPERTY_TYPE		property_type,
							    UTL_PROPERTY_VALUE_TYPE property_value_type,
                                UTL::PINTYPE_CONSTRAINT_TYPE cs_type);

	// Registers a hardware type. Must be used in the derived object constructor.

        int RegisterHardwareType( const char *hardware_type_name, const char *family_name = NULL );

	// Registers a pinless hardware type

	int RegisterPinlessHardwareType( const char *hardware_type_name );

   	// Registers the GDT instrument

	void RegisterGDTInstrument ( UTL_GDT_INSTRUMENT *gdt_instrument );

	// Searches for a board name in a list of board information

	void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload, UTL_BOARD_ENTRY_LIST &boards, char const boardNames[]) const;
};

//
//////////////////////////////////////////////////////////////////////
//
// Returns the driver name
//
inline const char * UTL_DRIVER::GetDriverName ( void ) const				
{
	return	DriverName.c_str();
}

//
//////////////////////////////////////////////////////////////////////
//
// Returns the generic driver name
//
inline const char * UTL_DRIVER::GetGenericName ( void ) const	
{
	return	GenericName.c_str();
}

//
//////////////////////////////////////////////////////////////////////
//
// Returns the driver version
//
inline const char * UTL_DRIVER::GetDriverVersion ( void ) const
{
	return	DriverVersion.c_str();
}

//
//////////////////////////////////////////////////////////////////////
//
// Returns the driver type (generic apps, generic diag, physical or oem)
//
inline UTL_DRIVER_TYPE UTL_DRIVER::GetDriverType ( void ) const
{
	return	DriverType;
}

//
//////////////////////////////////////////////////////////////////////
//
// Returns the driver mode
//
inline UTL_DRIVER_MODE UTL_DRIVER::GetDriverMode ( void ) const
{
      return DriverMode;
}

//
//////////////////////////////////////////////////////////////////////
//
// Returns a pointer to the property manager
//
inline UTL_PROPERTY_MANAGER * UTL_DRIVER::GetPropertyManager( void ) const
{
	return	PropertyManager;
}

//
//////////////////////////////////////////////////////////////////////
//
// Returns the number of properties
//
inline int  UTL_DRIVER::GetPropertiesNum( void ) const
{
	return	NumberOfProperties;
}

//
//////////////////////////////////////////////////////////////////////
//
// Returns a pointer to a property
//
inline UTL_PROPERTY * UTL_DRIVER::GetProperty ( int property_id ) const
{
	if ( ( property_id >= 0 ) && ( property_id < GetPropertiesNum() ) )
	{
	return Properties[property_id];
  }
	return NULL;
}

//
//////////////////////////////////////////////////////////////////////
//
// Returns the pointer to the delay manager
//
inline UTL_DELAY_MANAGER * UTL_DRIVER::GetDelayManager( void ) const
{
	return	DelayManager;
}

//
//////////////////////////////////////////////////////////////////////
//
// Returns the pointer to the resource manager
//
inline UTL_RESOURCE_MANAGER * UTL_DRIVER::GetResourceManager( void ) const
{
	return	ResourceManager;
}

//
//////////////////////////////////////////////////////////////////////
//
// Returns the number of resource descriptors
//
inline int  UTL_DRIVER::GetResourceDescriptorsNum( void ) const
{
	return	NumberOfResourceDescriptors;
}

//
//////////////////////////////////////////////////////////////////////
//
// Register the GDT instrument
//
inline void UTL_DRIVER::RegisterGDTInstrument( UTL_GDT_INSTRUMENT *gdt_instrument )
{
	UTL_DRIVER_MANAGER::GetDriverManager()->RegisterGDTInstrument( gdt_instrument, this );
}
// @cond INTERNAL

//
//////////////////////////////////////////////////////////////////////
//
//	return driver sufficiency state
//
inline	UTL_DRIVER::UTL_DRIVER_SUFFICIENCY	UTL_DRIVER::DriverSelfSufficient( void )
{
	return	DriverSelfSufficiency;
}
// @endcond

// @cond INTERNAL
//
//////////////////////////////////////////////////////////////////////
//
// The following is used to trace a Generic Driver. The IDRIVER_TRACE macro should be
// placed at the beginning of the driver method:
//    IDRIVER_TRACE();

class IDriverTracer
{
public:
    IDriverTracer(const char *, int, const char *);
    ~IDriverTracer();
    static bool SetUserCallback(void(*Handler)(void));
private:
    IDriverTracer(const IDriverTracer &);
    // Create an aligned buffer to the max alignment
    union
    {
        char buffer[128];
        long double dummy;
    };
};
// @endcond

// Trace macro for use in the user APIs implemented in generic drivers.
#define IDRIVER_TRACE() IDriverTracer __IDRIVER_TRACE_OBJ(__FILE__,__LINE__,__PRETTY_FUNCTION__);

