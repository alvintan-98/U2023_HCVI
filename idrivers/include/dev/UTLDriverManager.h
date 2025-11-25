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
    @brief Driver management services 
    @ingroup Drivers */

#include <errno.h>
#include <string>
#include <list>
#include <vector>
#include <map>
#include <sys/types.h>
#include <sys/stat.h>
#include <dirent.h>
#include <dlfcn.h>
#include <stdexcept>


#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>

#include "dev/UTLDriverCommon.h"
#include "dev/UTLResourceManager.h"
#include "dev/UnisonGDTSupport.h"

#include "cosmlib/silo/SiloFactoryInterface.h"

// @cond INTERNAL
extern	int  using_sim;
// @endcond

/// Driver manager singleton
/** This object is responsible for locating and loading generic and physical
    drivers. 
    The generic drivers are loaded first. The driver manager allocates one 
    property manager instance for each of them.
    The physical drivers get loaded next.
    Then the inventory exchange occures (SetBoardIDs and GetBoardIDs calls to
    the physical drivers).
    Then the drivers get initialized through their Initialize method which
    includes resource descriptor, property, and GDT panel registration.
    Then the drivers for which there is no HW installed get unloaded. */
class UTL_DRIVER_MANAGER
{

public :

	friend  class UTL_DRIVER;

// @cond INTERNAL
    //-------------------------------------------------------------------
    class PluginItf : public LTXC::Cosmos::SiloFactoryInterface {
        UTL_DRIVER            *_dvr;
        UTL_PROPERTY_MANAGER  *_propMgr;
    protected:
        PluginItf(const char *driverName);
        void registerDriver(UTL_DRIVER*);  // Where registration happpens.
    public:
        virtual ~PluginItf();
        UTL_DRIVER           *getDriver()          { return _dvr; }
        UTL_PROPERTY_MANAGER *getPropertyManager() { return _propMgr; }
        static LTXC::Cosmos::Silo &getSilo();
    private: //< Disallowed copies of any type.
        PluginItf(const PluginItf&);
        PluginItf &operator=(const PluginItf&);
    };

	// driver access data
	//
	class UTL_DRIVER_ACCESS {
		UTL_DRIVER 	*driver_ptr;
		void 		*library_handle;
		PluginItf   *pluginPtr;
    public:
        UTL_DRIVER_ACCESS(UTL_DRIVER *d, void *libH);
        UTL_DRIVER_ACCESS(PluginItf*);
        ~UTL_DRIVER_ACCESS();

		UTL_DRIVER *GetDriverPtr() const { return this->driver_ptr; }
		void   *GetLibraryHandle() const { return this->library_handle; }
		PluginItf  *GetPluginItf() const { return this->pluginPtr; }

	};

	//	GDT info - one per panel supported by the hardware type
	//
	struct UTL_GDT_PANEL_INFO
	{
		int					panelEnumVal;		//	from Generic drivers panel enum
		std::string			linkName;			//	name for the link
		std::string			xmlFileName;		//	name of the XML file name
		std::string			panelTabName;		//	name to assign to the panel tab
	};

	// hardware type data structure
	//
	struct UTL_HARDWARE_TYPE
	{
		int				hardware_type_id;
		bool			pinless;

		std::string		hardware_type;
		std::string		driver_name;
		UTL_DRIVER		*driver;

		UTL_GDT_INSTRUMENT			  *PtrGDTInstrument;	//	pointer to physical instrument GDT override it desired
		std::vector< UTL_GDT_PANEL *>  GDTPanels;			//	index by panel number
	};


	void	SetDriverLoadMode( UTL_DRIVER_MODE mode )
	{ 
		CurrDriverLoadMode = mode; 
	}
	UTL_DRIVER_MODE	GetDriverLoadMode( void )
	{ 
		return CurrDriverLoadMode; 
	}

// @endcond
    //------------------------------
    template <class T> class PluginFactory : public PluginItf {
    public:
        PluginFactory(const char *driverName): PluginItf(driverName) 
            {
                registerDriver(new T);
            }
        ~PluginFactory() {}
        
    private: //< Disallowed copies of any type.
        PluginFactory(const PluginFactory&);
        PluginFactory &operator=(const PluginFactory&);
    };
    //-----------------------------------------------------------------------------

private :

	// loads generic or physical drivers
	//
	void LoadDrivers( UTL_DRIVER_TYPE driver_type, const char *physDrvr );

	// A list of loaded driver objects
	//
	std::vector <UTL_DRIVER_ACCESS *> Drivers;

	// A list of hardware types
	//
	std::vector <UTL_HARDWARE_TYPE *> HardwareTypes;

	// Constructor. 
	//
	UTL_DRIVER_MANAGER ( void );

	//	so the Driver Manager can be located
	//
	static UTL_DRIVER_MANAGER *PtrUTLDriverManager;

	//	record the driver load mode
	//
	UTL_DRIVER_MODE	 CurrDriverLoadMode;

    // simulator flag
	//
	static bool Simulator;
	
	//virtual test flag
	static bool VirtualTest;

	//virtual test suspend flag
	static bool VirtualTestSuspended;

	static	bool DriverSelfSufficiency;	//	are physical drivers self sufficient

	static bool ExtendedValidation;

	int PMID; 						//	number of property managers	present
	int	NumberOfDrivers;			//	number of drivers both generic and physical
	int	NumberOfHardwareTypes;		//	number of hardware types registered

	bool	LoadErrorHappened;		//	only meant for unit tests 

	UTL_DRIVER* PhysicalSystemDriver;	// A pointer to the physical system driver

    UTL_DRIVER_EVENT last_event;  // The last event sent out with ProcessEvent
    
protected:

// @cond INTERNAL
	// Increment number of property managers
	//
	void	IncrPropertyManagerNum( void )	{ ++PMID; }

	// Decrement number of property managers
	//
	void	DecrPropertyManagerNum( void )	{ --PMID; }
// @endcond


public:

	/// Returns a pointer to the driver manager singleton.
	static UTL_DRIVER_MANAGER *GetDriverManager( void );

	/// Destructor
	virtual  ~UTL_DRIVER_MANAGER ( void );

	/// Loads generic or physical drivers. The system does that as necessary.
	void LoadDrivers ( UTL_DRIVER_TYPE driver_type );

	/// Loads physical drivers for validation. 
    /** Can be used in EUTs to exercise the HW-type based property Validate methods.*/
	void LoadDriversForValidation( std::vector<std::string> &hardware_type );

	/// Unloads physical or generic drivers. The system does that as necessary.
	void UnloadDrivers ( UTL_DRIVER_TYPE driver_type );

// @cond INTERNAL
	/// Loads a physical driver for unit testing.
	void LoadDriver ( const char *driver_name );

	// Unload a given physical driver.
	void UnloadDriver ( UTL_DRIVER  *driver_ptr );
// @endcond

	/// Exchanges inventory information with drivers by calling their SetBoardIDs and GetBoardIDs methods.
    /** The system does that as necessary. */
	void ExchangeInventory( void );

	/// Initializes the drivers.
    /** The system does that as necessary. */
	void Initialize ( void );

	/// Returns a pointer to the driver specified by name and an optional version.
    /** The version is the build ID (e.g. U3.0.1). A NULL pointer will be
        returned if such driver is not found or it's version is lower than 
        specified. */
	UTL_DRIVER *GetDriver( 	const char *driver_name,
				  			const char *driver_version = NULL ) const;

	/// Returns a pointer to the physical system driverdriver specified by name and an optional version.
    /** A NULL pointer will be returned if such driver is not found. */
	UTL_DRIVER *GetPhysicalSystemDriver() const {return PhysicalSystemDriver;}

	/// Returns a pointer to a driver by index.
	/** This can be used to walk the driver list. */
	UTL_DRIVER *GetDriver( int index ) const;

	/// Returns a driver pointer by ID.
	UTL_DRIVER *GetDriverByID( intptr_t id ) const {return (UTL_DRIVER*)id;}



	/// Returns the type for the given driver (applications, diagnostic, physical).
	UTL_DRIVER_TYPE GetDriverType ( const char *driver_name ) const;

	/// Returns the number of drivers. 
    /** This is useful in conjunction with GetDriver(index). */
	int GetDriversNum( void ) const;



	/// Returns the path to the directory of a given driver.
	const char *GetDriverDirectoryPath ( const char *driverName ) const;

	/// Returns a pointer to the property manager object for a given driver.
	UTL_PROPERTY_MANAGER *GetPropertyManager( const char *driver_name ) const;

	/// Returns number of property managers (one per generic driver).
	int		GetPropertyManagerNum( void ) const	{ return PMID; }

	/// Returns the property type (internal/external) for a given driver and property.
    /** UTL_PROPERTY_TYPE_INVALID will be returned if the property or the driver is invalid. */
	UTL_PROPERTY_TYPE GetPropertyType( const char *driver_name, int property_id ) const;

	/// Returns the property type (internal/external) for a given driver and property.
    /** UTL_PROPERTY_TYPE_INVALID will be returned if the property or the driver is invalid. */
	UTL_PROPERTY_TYPE GetPropertyType( UTL_DRIVER *driver_ptr, int property_id ) const;

	///	Registers a hardware type. Physical drivers should use the UTL_DRIVER method for that purpose.
	void RegisterHardwareType( 	int			hardware_type_id, const char *hardware_type_name, 
								UTL_DRIVER *driver,			  bool		  pinless = false );

	/// Returns the number of hardware types.
	int GetHardwareTypeNum( void ) const;

// @cond INTERNAL
	// Returns a hardware type data structure by index
	//
	UTL_HARDWARE_TYPE *GetHardwareType( int hardware_type_index ) const;

	//
	// Returns a hardware type data structure by hardware type id and gdt instrument pointer
	//
	UTL_HARDWARE_TYPE	*GetHardwareType( int hwTypeId, UTL_GDT_INSTRUMENT *pGdt );

// @endcond

	///	Returns a hardware type ID by hardware type name and optionally a driver name.
	int GetHardwareType( const char *hwTypeName, const char *driverName = NULL );

	/// Sends a system event to the drivers for processing (progral load/unload, start/end of test, etc.)
    /** The system does that as necessary. */
	void ProcessEvent( UTL_DRIVER_EVENT driver_event );

	/// Get the last event sent out with ProcessEvent
	UTL_DRIVER_EVENT GetLastEvent();

	/// Broadcasts a message to all drivers.
	/** Unlike ProcessEvent, the message can carry data. */
	void BroadcastMessage( const UTL_DRIVER_MESSAGE& message ) const;
    
    /// Returns a list of GDT instrument objects for a given hardware type (e.g. digital, PPMU, TMU).
	bool		GetGDTInstrument( int hwType, std::vector< UTL_GDT_INSTRUMENT *> & GdtInstrArray );



	///	Registers a GDT instrument object. Physical drivers should use the UTL_DRIVER method for that purpose.
	void RegisterGDTInstrument( UTL_GDT_INSTRUMENT *gdt_instrument, UTL_DRIVER *ptrDrvr );

// @cond INTERNAL
	// Returns true if physical drivers are all self sufficient
	//
    bool IsSelfSufficient( void ) const;
// @endcond

    /// Returns true if in simulator mode.
    static bool isSimulator( void )	{ return Simulator; }

    /// Returns true if virtual test mode is enabled.
    static bool isVirtualTest( void )	{ return VirtualTest; }
    
    /// Returns true if virtual test mode is suspended.
    static bool isVirtualTestSuspended( void )	{ return VirtualTestSuspended; }

    /// sets the virtual test mode(true if vt is enabled and false if disabled).
    static void SetVirtualTestMode(bool vt_mode) { VirtualTest = vt_mode; }

    /// Returns true if virtual test mode is enabled and VT is not suspended.
    static bool isVirtualTestActive( void )	{ return VirtualTest && !VirtualTestSuspended; }

    /// Returns the number of unison instances being used.
    static int GetNumberOfInstances(void);

    /// Returns the number of the unison instance.
    static int GetInstanceNumber(void);

    /// Returns true if in MIMA mode.
    static bool InMIMAMode( void );

    /// Returns true if this is a MIMA host computer.
    static bool IsMIMAHost( void );
    
    /// Returns the number of IMA modules in MIMA mode.
    static int GetNumberOfIMAModules( void );
    
    /// Returns the number of the IMA module in MIMA mode.
    static int  GetIMAModuleNumber( void );

	/// Indicates if the loaded program is a diagnostic (returns true in that case).
    static bool IsUDSProgram();

// @cond INTERNAL
	// Will return true if a soft reset was pressed. 
    // Used to exit polling loops without ending execution.
    // Drivers should use the UTL_DRIVER::CheckForReset method instead.
    static bool NotInReset();
// @endcond

    /// Returns true if a driver load error has been detected.
	bool	DriverLoadError( void ) { return LoadErrorHappened; }		

    /// Clears any driver load error from a previous LoadDrivers call.
	void	ClearDriverLoadError( void )								
	{ 
		LoadErrorHappened = false; 
	}

// @cond INTERNAL
	// Returns true if ExtendedValidation is set to true;
	static bool IsExtendedValidation();

	// Used to set ExtendedValidation.
	static void SetExtendedValidation(bool mode);
// @endcond

// @cond INTERNAL
	//	dump out the class
	//
	void DebugDump( int mode = 3 );
// @endcond
};

//
//////////////////////////////////////////////////////////////////////
//
// Returns the number of drivers
//
inline int UTL_DRIVER_MANAGER::GetDriversNum( void ) const
{
	return NumberOfDrivers;
}

// @cond INTERNAL
//
//////////////////////////////////////////////////////////////////////
//
// Returns whether physical driver are self sufficient
//
inline bool UTL_DRIVER_MANAGER::IsSelfSufficient( void ) const
{
	return DriverSelfSufficiency;
}
// @endcond

//
//////////////////////////////////////////////////////////////////////
//
// Returns the number of hardware types
//
inline int  UTL_DRIVER_MANAGER::GetHardwareTypeNum( void ) const
{
	return NumberOfHardwareTypes;
}
