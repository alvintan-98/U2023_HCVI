// 
////////////////////////////////////////////////////////////////////////////////
//
//  UTLDriver.cxx
//
//  Created by Andy Day, March 6, 2007
//
////////////////////////////////////////////////////////////////////////////////

#include <cstdlib>
#include <string>

#include "include/dev/UTLDelayManager.h"
#include "dev/UTLPropertyManager.h"

#include <thread_exception.hxx>		// needed for CheckForReset function below

//	#define	SHOW_DEBUG
//	#define	SHOW_DRIVER_LOAD
//	#define	SHOW_INITIALIZATION
//	#define	SHOW_REGISTER_RESOURCE

static		char	msgBuff[ 256 ];

using namespace std;

static  string MakeVersionString( const char *buildId )
{
    static char emptyStr [] = "";
	string	retStr = buildId;
	char	myBuildStr[ 256 ];

	strcpy( myBuildStr, buildId );
	char *nextChar = myBuildStr;

	//
	//		Standard BUILD_ID string is <dateStr>:<baselineStr>:<buildName>
	//		<buildName> has Rxx.x.x embedded in it someplace
	//		it is the Rxx.x.x that we are searching for
	//		if not found return the data and any driver version matches
	//
	//		Look for the first colon after the date
	//
	char *dateStr = strtok_r( nextChar, ":", &nextChar );
	if ( (dateStr != NULL) && (dateStr != nextChar) )
	{
		if ( (nextChar != NULL) && (*nextChar == '\0') )	//	no colon found
		{
			nextChar = dateStr;
			dateStr = emptyStr;
		}
		retStr = dateStr;
	}

	//
	//		Look for the second colon after the baseline
	//
	char *baselineStr = strtok_r( nextChar, ":", &nextChar );
	if ( (baselineStr != NULL) && (baselineStr != nextChar) )
	{
		if ( (nextChar != NULL) && (*nextChar == '\0') )	//	second colon not found
		{
			nextChar = baselineStr;
			baselineStr = emptyStr;
		}
	}

	//
	//	there may be more than one 'R' so make sure to get the correct one
	//
	char	*revStr;
	while ( ( revStr = strstr( nextChar, "R" ) ) )
	{
		if ( strlen( revStr ) > 1 )		//	so we don't go off the end
		{
			if ( isdigit( *( revStr + 1 ) ) )
			{
				break;
			}
		}
		nextChar = revStr + 1;
	} 

	if ( revStr != NULL )
	{
		char	*endPtr = NULL;
		char	*nextChar = revStr + 1;

		int		majorRev = strtol( nextChar, &endPtr, 10 );
		int		minorRev = 0;
		int		maintRev = 0;

		if ( (endPtr != NULL) && (endPtr != nextChar) ) 
		{
			nextChar = endPtr + 1;
			minorRev = strtol( nextChar, &endPtr, 10 );
			if ( (endPtr != NULL) && (endPtr != nextChar) ) 
			{
				nextChar = endPtr + 1;
				maintRev = strtol( nextChar, &endPtr, 10 );
			}
		}
		sprintf( myBuildStr, "R%d.%d.%d", majorRev, minorRev, maintRev );

		retStr = myBuildStr;
	}

	return retStr;
}

//
//////////////////////////////////////////////////////////////////////
//
// Generic driver onstructor. 
//
UTL_DRIVER::UTL_DRIVER ( const char *driver_name, 
						 const char *driver_version, 
						 UTL_DRIVER_TYPE driver_type )
	:	DriverName( driver_name ), 
		GenericName( driver_name ), 
		DriverVersion( MakeVersionString( driver_version ) ), 
		DriverType( driver_type ),
		NumberOfProperties( 0 ),
		NumberOfResourceDescriptors( 0 ),
		ResourceManager( NULL ), 
		DelayManager( NULL ), 
		BoardIDs( DriverBoards ),
                DriverFilter( ),
                InstalledDriverFilter( ),
		DriverSelfSufficiency( UTL_DRIVER_SELF_SUFFICIENT )		//	not used for generic but set to known state
{

#ifdef	SHOW_DRIVER_LOAD
	printf( "   ======>>>   Generic Driver '%-12s'  Version '%-15s' : Type %d : %p\n",
			GetDriverName(), GetDriverVersion(), GetDriverType(), this );
#endif

	//
	///////////////////////////////////////////////////////////////
	//
	//	instantiate the PropertyManager when it is available
	//
	UTL_DRIVER_MANAGER  *pUDM = UTL_DRIVER_MANAGER::GetDriverManager();

	PropertyManager = new UTL_PROPERTY_MANAGER( pUDM->GetPropertyManagerNum(), this );
	pUDM->IncrPropertyManagerNum();

	//
	///////////////////////////////////////////////////////////////
	//
	//	retrieve the DelayManager 
	//
	DelayManager = UTL_DELAY_MANAGER::GetDelayManager();
	//
	///////////////////////////////////////////////////////////////
	//
	//	get the ResourceManager pointer from the GenericDriver
	//
	ResourceManager = UTL_RESOURCE_MANAGER::instance();
	if ( ResourceManager == NULL )
	{
		sprintf( msgBuff, "      Getting Resource Manager FAILED for '%s'!!!", DriverName.c_str() );
		UTL_ReportError( UTL_ERR_GENERIC_WARNING, msgBuff );
	}
	//
	///////////////////////////////////////////////////////////////
}

//
//////////////////////////////////////////////////////////////////////
//
// Physical driver constructor.
//
UTL_DRIVER::UTL_DRIVER ( const char *driver_name, 
						 const char *generic_name, 
						 const char *driver_version, 
						 UTL_DRIVER_TYPE driver_type,
						 UTL_DRIVER_SUFFICIENCY	driverSufficiency )
	:	DriverName( driver_name ), 
		GenericName( generic_name ), 
		DriverVersion( MakeVersionString( driver_version ) ), 
		DriverType( driver_type ),
		NumberOfProperties( 0 ),
		NumberOfResourceDescriptors( 0 ),
		BoardIDs( DriverBoards ), 
                DriverFilter( ),
                InstalledDriverFilter( ),
		DriverSelfSufficiency( driverSufficiency )
{

#ifdef	SHOW_DRIVER_LOAD
	printf( "   ======>>>  Physical Driver '%-12s'  Version '%-15s' : Generic '%-12s'  :  Type %d : %p\n",
			GetDriverName(), GetDriverVersion(), GetGenericName(), GetDriverType(), this );
#endif

	//
	//	DriverManager knows how to get the GenericDriver pointer
	//
	UTL_DRIVER_MANAGER *pUDM = UTL_DRIVER_MANAGER::GetDriverManager();

	//
	///////////////////////////////////////////////////////////////
	//
	//	get the ResourceManager pointer from the GenericDriver
	//
	ResourceManager = UTL_RESOURCE_MANAGER::instance();
	if ( ResourceManager == NULL )
	{
		sprintf( msgBuff, "      Getting Resource Manager FAILED for '%s'!!!", DriverName.c_str() );
		UTL_ReportError( UTL_ERR_GENERIC_WARNING, msgBuff );
	}

	//
	///////////////////////////////////////////////////////////////
	//
	//	retrieve the DelayManager 
	//
	DelayManager = UTL_DELAY_MANAGER::GetDelayManager();

	//
	///////////////////////////////////////////////////////////////
	//
	//	get the PropertyManager pointer from the GenericDriver
	//
	PropertyManager = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager( GetGenericName() );
	if ( PropertyManager == NULL )
	{
		sprintf( msgBuff, "      Getting Property Manager FAILED for '%s'!!!", DriverName.c_str() );
		UTL_ReportError( UTL_ERR_GENERIC_WARNING, msgBuff );
	}
	else
	{
		DriverMode =  UTL_DRIVER_MANAGER::GetDriverManager()->GetDriverLoadMode();

		//
		//	if the PropertyManager exists, then we can register this driver
		//
		PropertyManager->RegisterDriver( this );
	}
}

//
//////////////////////////////////////////////////////////////////////
//
// Destructor.
//
UTL_DRIVER::~UTL_DRIVER ( void )
{
//	#define	SHOW_DTOR
#ifdef	SHOW_DTOR
	fprintf( stderr, "\t\t  Removing driver %10p :: %s\n", this, GetDriverName() );
#endif

	switch ( GetDriverType() )
	{
		case UTL_DRIVER_TYPE_GENERIC_APPS :
		case UTL_DRIVER_TYPE_GENERIC_DIAG :
		{
			//
			//	delete the PropertyManager
			//
			if ( PropertyManager != NULL )
			{
				PropertyManager->UninitializeDriver( this );
				delete PropertyManager;
				PropertyManager = NULL;
				UTL_DRIVER_MANAGER::GetDriverManager()->DecrPropertyManagerNum();
			}

			break;
		}

		case UTL_DRIVER_TYPE_VIRTUAL_TEST :
		case UTL_DRIVER_TYPE_PHYSICAL :
		case UTL_DRIVER_TYPE_GLOBAL_PHYSICAL :
		{
			//
			//	delete vector of resource descriptor pointers
			//
			//	resource descriptors themselves are in Resource Manager so do not delete them here
			ResourceDescriptors.clear();
			NumberOfResourceDescriptors = 0;

			//
			//	delete all properties if they exist
			//
			typedef vector <UTL_PROPERTY *>::iterator UPIter;
			for ( UPIter loop = Properties.begin(); loop != Properties.end(); ++loop )
			{
				if ( *loop != NULL )
				{
					delete *loop;
				}
			}
			Properties.clear();
			NumberOfProperties = 0;
			if ( PropertyManager != NULL ) {
				PropertyManager->UninitializeDriver( this );
				PropertyManager->UnregisterDriver( this );
			}
			break;
		}
	}
	BoardIDs.clear();
}

//
//////////////////////////////////////////////////////////////////////
//
// Returns a pointer to the resource descriptor
//
const UTL_RESOURCE_DESCRIPTOR * UTL_DRIVER::GetResourceDescriptor( int resource_index ) const
{
	const UTL_RESOURCE_DESCRIPTOR *resDesPtr;
	try
	{
		resDesPtr = ResourceDescriptors.at( resource_index );
	}
	catch ( out_of_range const& )
	{
		resDesPtr = (const UTL_RESOURCE_DESCRIPTOR *)NULL;
	}
	return  resDesPtr;
}

//
//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
//
//	Virtual Functions to be overloaded by drivers
//
//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
//

//
//////////////////////////////////////////////////////////////////////
//
// Initialize the driver							(virtual)
//

void UTL_DRIVER::Initialize( UTL_DRIVER_MODE driver_mode )
{
#ifdef	SHOW_INITIALIZATION
	printf( "  ====>>>  Initializing %-12s : Mode %d\n", DriverName.c_str(), driver_mode );
#endif

	// save driver mode
	DriverMode = driver_mode;
}

//
//////////////////////////////////////////////////////////////////////
//
// Stores the Board IDs information					(virtual)
//
void UTL_DRIVER::SetBoardIDs( UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload )
{
	//
	//	not required to do anything wih the boards
	//	if something is to be done, overload this function
	//
	//	this is a requirement for drivers that do not have their iu encoded with the board such as cbits
	//
}

//
//////////////////////////////////////////////////////////////////////
//
// Search for boardName in crate_board_info and return found boards
void UTL_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload, UTL_BOARD_ENTRY_LIST &boards, char const boardNames[]) const
{
  // caller must initialize OkayToUnload to true once before calling to this function (one or many times)
  // OkayToUnload will depend on initial value
  // found boards will be appended in boards (thus depends on initial value)

  // In simulate mode this function will get the board info and
  // if board is listed, it should set OkayToUnload to false.
  for (UTL_BOARD_ENTRY_LIST::const_iterator bItr(crate_board_info.begin()), bEnd(crate_board_info.end()); bItr != bEnd; ++bItr) {
    if (!strcmp(bItr->brd_name, boardNames)) {
      OkayToUnload = false;
      boards.push_back(*bItr);
    }
  }
}

//
//////////////////////////////////////////////////////////////////////
//
// Returns a pointer to the Board ID structures		(virtual)
//
UTL_DRIVER::UTL_BOARD_ENTRY_LIST &UTL_DRIVER::GetBoardIDs( bool &noNewBoards ) const
{
	BoardIDs.clear();						//	clear out internal board vector

	// UTL_BOARD_ENTRY	board;
	// memset( &board, 0, sizeof( board ) );	//	clear board structure before use

	//
	//	not required to do anything wih any boards
	//	if something is to be done, overload this function
	//
	//	this is intended for boards that are probed by the driver and then
	//	are to be returned to be include in the board database
	//

	//	BoardIDs.push_back( board );	//	if any boards found and filled in, add to vector

	noNewBoards = BoardIDs.empty();			//	if any boards were found, keep driver loaded
	return BoardIDs;
}

//
//////////////////////////////////////////////////////////////////////
//
// Process system events (driver related only)		(virtual)
//
void  UTL_DRIVER::ProcessEvent( UTL_DRIVER_EVENT driver_event )
{
	switch ( driver_event )
	{
/* If any event is handled here, that will apply to all drivers.
   Overload this function in the derived class if you want to exception that 
   on a per driver basis.
   
		case	UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD :
		{

			break;
		}

		case	UTL_DRIVER_EVENT_PROGRAM_POST_LOAD :
		{

			break;
		}

		case	UTL_DRIVER_EVENT_PROGRAM_START :
		{

			break;
		}

		case	UTL_DRIVER_EVENT_PROGRAM_END_OF_TEST :
		{

			break;
		}

		case	UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD :
		{

			break;
		}

		case	UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD :
		{

			break;
		}

		case	UTL_DRIVER_EVENT_POWER_CYCLED :
		{

			break;
		}

		case	UTL_DRIVER_GLOBAL_STORED_STATE_OPENED :
		{

			break;
		}

		case	UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED :
		{

			break;
		}

		case	UTL_DRIVER_GLOBAL_STORED_STATE_CLOSED :
		{

			break;
		}

		case	UTL_DRIVER_MESSAGE_SYNCBUS_FREE :
		{

			break;
		}

		default : break;
*/
	}
}

//////////////////////////////////////////////////////////////////////
//
//	Method is intended to be overloaded by any driver needing to provide content
//	  	reports into shared memory even if that driver is scheduled to be unloaded. 	(virtual)
//
void	UTL_DRIVER::PreInitialize( void )
{
}

//
//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
//
//	End of Virtual Functions
//
//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
//

//
//////////////////////////////////////////////////////////////////////
//
// Receives messages from other drivers through the DriverManager
//
void  UTL_DRIVER::ReceiveMessage( const UTL_DRIVER_MESSAGE& message )
{
}

//
//////////////////////////////////////////////////////////////////////
//
// Register a resource
//
void  UTL_DRIVER::RegisterResource( const UTL_RESOURCE_DESCRIPTOR *resource )
{
	if ( resource != NULL )		//	assembled previously
	{
		ResourceDescriptors.push_back( resource );
		NumberOfResourceDescriptors = ResourceDescriptors.size();	//	less error prone

#ifdef	SHOW_REGISTER_RESOURCE
		printf( "   RegisterDescriptor : TypeName %-10s : NumResources %4d : NumChan %4d : ChannelOffset : %d\n",
				resource->GetResourceTypeName(), resource->GetResourceNum(),
				resource->GetNumChannelsPerBoard(), resource->GetChannelOffset()  );
#endif

		GetResourceManager()->RegisterDescriptor(( UTL_RESOURCE_DESCRIPTOR *)resource);
        }
	else
	{
		sprintf( msgBuff, "   Attempt to Register a NULL Resource for %s", GetDriverName() );
		UTL_ReportError( UTL_ERR_GENERIC_WARNING, msgBuff );
	}
}

//
//////////////////////////////////////////////////////////////////////
//
// Register a resource
//
void  UTL_DRIVER::RegisterResource( const char *resourceName )
{
	if ( resourceName != NULL )		//	assembled previously
	{
		int idx = GetResourceManager()->GetResourceType( resourceName ); 

		if ( idx != -1 )
		{
			UTL_RESOURCE_DESCRIPTOR *resource = GetResourceManager()->GetDescriptorByIndex( idx );

			ResourceDescriptors.push_back( resource );
			NumberOfResourceDescriptors = ResourceDescriptors.size();	//	less error prone
		}
		else
		{
			sprintf( msgBuff, "   Resource '%s' does not exist in ResourceManager", resourceName );
			UTL_ReportError( UTL_ERR_GENERIC_WARNING, msgBuff );
		}
	}
	else
	{
		sprintf( msgBuff, "   Attempt to Register a NULL Resource for %s", GetDriverName() );
		UTL_ReportError( UTL_ERR_GENERIC_WARNING, msgBuff );
	}
}

//
//////////////////////////////////////////////////////////////////////
//
// Register a property
//
void UTL_DRIVER::RegisterProperty(UTL_PROPERTY* property)
{
	if (property != NULL)
	{
    // get property ID
    int	propID = property->GetID();

    // check property value type against generic property
    if (property->GetValueType() != GetPropertyManager()->GetPropertyValueType(propID))
    {
			char s1[11], s2[11];
			sprintf(s1, "%08X", property->GetValueType());
			sprintf(s2, "%08X", GetPropertyManager()->GetPropertyValueType(propID));
			UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Inconsistent property value type", UTL_VOID, NO_SITES, "Driver", StringS(GetPropertyManager()->GetGenericDriverName()), 
											"ID", GetPropertyManager()->GetPropertyName(propID), "Value Type", StringS(s1), "Property Type", StringS(s2), __FILE__, __LINE__);
      return;
    }

		property->SetDriver(this);

		int	numProps	= GetPropertiesNum();

		//	populate the lower part of the vector before this ID if required
		for (int idx = numProps; idx < propID + 1; idx++)
		{
			Properties.push_back(NULL);
		}
		Properties[propID] = property;
		NumberOfProperties = Properties.size();		//	less error prone and only used when registering at startup
	}
}

//
//////////////////////////////////////////////////////////////////////
//
// Register a hardware type
//
//		1)	Calls the Resource Manager with the Hardware Type Name and gets back the Resource Id
//		2)	Calls the Driver Manager to register the id, name and driver pointer
//
int  UTL_DRIVER::RegisterHardwareType( const char *hardware_type_name, const char *family_name )
{
	if ( GetResourceManager() != NULL )
	{
		int hwtId = GetResourceManager()->RegisterHardwareType( (char *)hardware_type_name, (char *)family_name );

		UTL_DRIVER_MANAGER *pUDM = UTL_DRIVER_MANAGER::GetDriverManager();
		if ( ( pUDM != NULL ) && ( hwtId != UTL_NULL_RESOURCE ) )
		{
			pUDM->RegisterHardwareType( hwtId, hardware_type_name, this );
			DriverFilter += hwtId;

		}

		return hwtId;
	}
	return -1;
}

//
//////////////////////////////////////////////////////////////////////
//
// Register a pinless hardware type
//
//		1)	Calls the Resource Manager with the Hardware Type Name and gets back the Resource Id
//		2)	Calls the Driver Manager to register the id, name and driver pointer
//
int  UTL_DRIVER::RegisterPinlessHardwareType( const char *hardware_type_name )
{
	if ( GetResourceManager() != NULL )
	{
		int hwtId = GetResourceManager()->RegisterPinlessHardwareType( (char *)hardware_type_name );

		UTL_DRIVER_MANAGER *pUDM = UTL_DRIVER_MANAGER::GetDriverManager();
		if ( ( pUDM != NULL ) && ( hwtId != UTL_NULL_RESOURCE ) )
		{
			pUDM->RegisterHardwareType( hwtId, hardware_type_name, this, true );
		}

		return hwtId;
	}
	return -1;
}

//
//////////////////////////////////////////////////////////////////////
//
// Register a property name
//
void  UTL_DRIVER::RegisterPropertyName(	int prop_id,
				      			const char *prop_name, 
				      			const char *prop_units, 
								UTL_PROPERTY_TYPE prop_type,
								UTL_PROPERTY_VALUE_TYPE prop_value_type )
{
	GetPropertyManager()->RegisterProperty(prop_id, prop_name, prop_units, prop_type, prop_value_type, (UTL::PINTYPE_CONSTRAINT_TYPE)(-1));
}

void  UTL_DRIVER::RegisterPropertyName(	int prop_id,
				      			const char *prop_name, 
				      			const char *prop_units, 
								UTL_PROPERTY_TYPE prop_type,
								UTL_PROPERTY_VALUE_TYPE prop_value_type,
                                UTL::PINTYPE_CONSTRAINT_TYPE cs_type)
{
	GetPropertyManager()->RegisterProperty(prop_id, prop_name, prop_units, prop_type, prop_value_type, cs_type);
}

//
//////////////////////////////////////////////////////////////////////
//
void UTL_DRIVER::CheckForReset()
{
	LTXC::Exception::ThrowExceptionOnReset();
}

//
//////////////////////////////////////////////////////////////////////
//
//	dump out the class
//
void UTL_DRIVER::DebugDump( int mode )
{
	int	idx;

	printf( "\n\t\tUTL_DRIVER::DebugDump() :\n\n" );

	if ( mode & 1 )		// Dump the Properties vector
	{
		printf( "\t\tThere are a total of %d properties for Driver %s\n", 
				GetPropertiesNum(), GetDriverName() );
#if 1
		for ( idx = 0; idx < GetPropertiesNum(); ++idx )
		{
			if ( GetProperty( idx ) )
			{
				printf(	"\t\t\tIndex %2d : property ID  %4d : ValueType %6d : CacheMode %d\n",
					idx, GetProperty( idx )->GetID(), GetProperty( idx )->GetValueType(), 
					GetProperty( idx )->HasCache() ); 
			}
		}
#endif
		if ( idx > 0 ) printf( "\n" );
	}

	if ( mode & 2 )		// Dump the Resource Descriptor vector		
	{
		printf( "\t\tThere are a total of %d Resource Descriptors for Driver %s\n", 
				GetResourceDescriptorsNum(), GetDriverName() );
		for ( idx = 0; idx < GetResourceDescriptorsNum(); ++idx )
		{
			printf(	"\t\t\tIndex %3d : Resource Type Name %-8s : Type # %d : Num %d\n", idx,
				ResourceDescriptors[ idx ]->GetResourceTypeName(), 
				ResourceDescriptors[ idx ]->GetResourceType(), 
				ResourceDescriptors[ idx ]->GetResourceNum() ); 
		}
		if ( idx > 0 ) printf( "\n" );
	}

	printf( "\n" );

}

//
//////////////////////////////////////////////////////////////////////


#include <UTL_TracerExtensions.h>
#include <vector>
#include <Profiler/ProfilerTimer.hxx>
#include <UTLDataSeqManager.h>
#include <boost/static_assert.hpp>

class HiddenImplementation
{
public:
    HiddenImplementation(const char * file, int line, const char * func) : tracer(UTL_Tracer::context(file,line,func))
    {
    }

    idriver_tracer_type tracer;
};


IDriverTracer::IDriverTracer(const char * file, int line, const char * func)
{
    // Enforce that if the size of HiddenImplementation changes, the third party implementation is updated
    // Check is compile-time only
    BOOST_STATIC_ASSERT(sizeof(HiddenImplementation) <= sizeof(buffer));
    void * mem = buffer;
    new (mem) HiddenImplementation(file,line,func);
}

IDriverTracer::~IDriverTracer()
{
    void * mem = buffer;
    HiddenImplementation * data = static_cast<HiddenImplementation*>(mem);
    data->~HiddenImplementation();
}

bool IDriverTracer::SetUserCallback(void (*Handler)())
{
    return UTL_Tracer::DriverBifCallbackType::SetUserCallback(Handler);
}
