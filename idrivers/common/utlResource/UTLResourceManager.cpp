/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "dev/UTLResourceManager.h" // First include to assure can compile standalone.
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "instrument_generic/generic/Instrument.h"
#include <Multisite.hxx>

extern bool LtxSoftwareUnitTest;
namespace {
    const char* my_DebugFileName;
}

//==============================================================================
UTL_RESOURCE_MANAGER* UTL_RESOURCE_MANAGER::instance( void )
{
    static UTL_RESOURCE_MANAGER *self(new UTL_RESOURCE_MANAGER()); // Compiler assures one-time thread safe instantiation.
    return self;
}

bool UTL_RESOURCE_MANAGER::DebuggingResource() 
{
    return( bool(my_DebugFileName));
}

const char* UTL_RESOURCE_MANAGER::GetDebugFileName()
{
    return my_DebugFileName; 
}

//------------------------------------------------------------------------------
UTL_RESOURCE_MANAGER::UTL_RESOURCE_MANAGER( void )
    : my_Descriptors( NULL ),
      my_DescriptorNum( 0 ),
      my_MaxResource( 0  ),			//	all resources now being dynamically allocated
      my_AllocateSize( 0 ),
      my_MaxInvalidResource( -1 ),
      my_NumberOfTesterSlots( 0 ),
      my_TransactionCount( -1 ),
      my_SlotsPerCage( 256 ),	// 	X series does not use but pretend it does for now
                                //	DMD and DMDx will set their own values in any event
      my_CagesPerTester (1)
{
    // Fill with GND and CBIT base resources.
    createBaseRsrc("GND",  1,    0, EVc_GroundPin, UTL::PINTYPE_GROUND_PIN);
    createBaseRsrc("CBIT", 1024, 1, EVc_CBitPin,   UTL::PINTYPE_CBIT_PIN);
}

//------------------------------------------------------------------------------
UTL_RESOURCE_MANAGER::~UTL_RESOURCE_MANAGER()
{
    if( my_Descriptors ) {
        for( int ii = 0; ii < my_AllocateSize; ii++ ) {
            if( my_Descriptors[ii] ) {
				delete my_Descriptors[ii];
				my_Descriptors[ii] = NULL;
            }
        }
        delete [] my_Descriptors;
    }

    // clear already calls destructors on objects within it
    my_HardwareTypeInfo.clear();
    my_BoardSlotInfo.clear();
    my_ResourceDescriptorVector.clear();
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
// returns true if the resource supports the given pin type
bool UTL_RESOURCE_MANAGER::SupportPinType( int the_resource, UTL::PINTYPE_TYPE the_pin_type ) const
{
    if( isValidResource2TypeIndex( the_resource )) {
        int type = my_Resource2TypeLUT[the_resource];
        const UTL_RESOURCE_DESCRIPTOR* desc = ( IsValidResourceType( type ) ? my_Descriptors[type] : NULL );
        int instance = ( desc ? desc->GetInstance( the_resource ) : UTL_INVALID_RESOURCE_INSTANCE );

        if( instance != UTL_INVALID_RESOURCE_INSTANCE )
            return desc->SupportPinType( the_resource, the_pin_type );
    }
    return false;
}

//------------------------------------------------------------------------------
UTL_RESOURCE_DESCRIPTOR* UTL_RESOURCE_MANAGER::GetDescriptorByResourceType( int the_type ) const
{
    return IsValidResourceType(the_type) ? my_Descriptors[the_type] : NULL;
}

//------------------------------------------------------------------------------
// return resource type id
// UTL_INVALID_RESOURCE_TYPE should be returned if unsuccessful
int UTL_RESOURCE_MANAGER::GetResourceType( const char* the_type_name ) const
{
    int rval(UTL_INVALID_RESOURCE_TYPE);
    if (!the_type_name || !the_type_name[0]) the_type_name = "";
    else
        for( int ii = 0; ii < my_DescriptorNum; ii++ ) {
            const UTL_RESOURCE_DESCRIPTOR* desc = my_Descriptors[ii];
            if( desc && ( strcmp( the_type_name, desc->GetResourceTypeName() ) == 0 )) {
                rval = desc->GetResourceType();
                break;
            }
    }
    //std::cout<<"UTL_RESOURCE_MANAGER::GetResourceType("<<the_type_name<<")="<<rval<<std::endl;
    return rval;
}

//------------------------------------------------------------------------------
int UTL_RESOURCE_MANAGER::GetResourceType( int the_resource ) const
{
    int rval(UTL_INVALID_RESOURCE_TYPE);
    if( isValidResource2TypeIndex( the_resource ))
        rval = my_Resource2TypeLUT[the_resource];
    //std::cout<<"UTL_RESOURCE_MANAGER::GetResourceType("<<the_resource<<")="<<rval<<std::endl;
    return rval;
}

//------------------------------------------------------------------------------
const char* UTL_RESOURCE_MANAGER::GetResourceTypeName( int the_type ) const
{
    if( IsValidResourceType( the_type )) {
        const UTL_RESOURCE_DESCRIPTOR* desc = my_Descriptors[the_type];
        if( desc && ( the_type == desc->GetResourceType()))
            return desc->GetResourceTypeName();
    }
    return NULL;
}

//------------------------------------------------------------------------------
// Returns array of resource type names for all resource descriptors
std::vector< std::string> UTL_RESOURCE_MANAGER::GetAllResourceTypeNames( void ) const
{
    std::vector< std::string > localStrArray;
    for( int ii = 0; ii < my_DescriptorNum; ii++ ) {
        const UTL_RESOURCE_DESCRIPTOR* desc = my_Descriptors[ii];
        if( desc && (desc->HasPinlessHardwareType() == false) ) {
            localStrArray.push_back( desc->GetResourceTypeName() );
        }
    }
    return localStrArray;
}

//------------------------------------------------------------------------------
// returns number of resources for a given resource type ID
int UTL_RESOURCE_MANAGER::GetResourceNum( int the_type ) const
{
    if( IsValidResourceType( the_type ) ) {
        const UTL_RESOURCE_DESCRIPTOR* desc = my_Descriptors[the_type];
        if( desc && ( the_type == desc->GetResourceType() ))
            return desc->GetResourceNum();
    }
    return 0;
}

//------------------------------------------------------------------------------
// returns resource ID by name. UTL_NULL_RESOURCE is returned if unsuccessful
//
int UTL_RESOURCE_MANAGER::GetResource( const std::string the_name ) const
{
    if( the_name.empty() ) 
        return UTL_NULL_RESOURCE;

    bool	descriptorFound = false;
    int 	resourceNum 	= UTL_NULL_RESOURCE;
    if ( the_name.compare( 0, 4, "Slot" ) == 0 ) {	//	slot/channel naming ?
        char 	temp_str[64];
        strcpy( temp_str, the_name.c_str() + 4 );
        char	*savePtr;
        char	*slotString = strtok_r( temp_str, ".", &savePtr );
        char	*endPtr;
        int		slotNum = strtod( slotString, &endPtr );			//	this allows detecting errors

        typedef 	std::vector< UTL_RESOURCE_DESCRIPTOR *>	 DescVector;
        DescVector slotDescVector = GetSlotDescriptorVector( slotNum );
        if ( ! slotDescVector.empty() ) {
            for ( unsigned vector = 0; vector < slotDescVector.size(); vector++ ) {
                resourceNum = slotDescVector[ vector ]->GetResource( the_name );
                if ( (resourceNum > -1) && (resourceNum < UTL_NULL_RESOURCE) ) 
                    return resourceNum;				//	found the descriptor so return it

                if ( resourceNum == UTL_UNAVAILABLE_RESOURCE_INSTANCE )
                    descriptorFound = true;			//	able to match prefix and/or suffix but not instance name
            }
        }
        if ( descriptorFound == false ) {				// in case slot was invalid to resource type
            for( int idx = 0; idx < my_DescriptorNum; idx++ ) {
                const UTL_RESOURCE_DESCRIPTOR* desc = my_Descriptors[idx];
                if( desc  ) {
                    resourceNum = desc->GetResource( the_name );
                    if ( resourceNum > -1 )
                        return resourceNum;				//	found the descriptor so return it

                    if ( resourceNum == UTL_UNAVAILABLE_RESOURCE_INSTANCE )
                        descriptorFound = true;			//	able to match prefix and/or suffix but not instance name
                }
            }
        }
        return descriptorFound ? UTL_UNAVAILABLE_RESOURCE_INSTANCE : UTL_NULL_RESOURCE;
    }
    else {
        descriptorFound = false;
        for( int ii = 0; ii < my_DescriptorNum; ii++ ) {
            const UTL_RESOURCE_DESCRIPTOR* desc = my_Descriptors[ii];
            if ( desc != NULL ) {
                resourceNum = desc->GetResource( the_name );
                if ( (resourceNum > -1) && (resourceNum < UTL_NULL_RESOURCE) )
                    return resourceNum;				//	found the descriptor so return it

                if ( resourceNum == UTL_UNAVAILABLE_RESOURCE_INSTANCE )
                    descriptorFound = true;			//	able to match prefix and/or suffix but not instance name
            }
        }
        return descriptorFound ? UTL_UNAVAILABLE_RESOURCE_INSTANCE : UTL_NULL_RESOURCE;
    }
    return resourceNum;
}

//------------------------------------------------------------------------------
int UTL_RESOURCE_MANAGER::GetResource( int the_type, int the_instance ) const
{
    if( IsValidResourceType( the_type )) {
        const UTL_RESOURCE_DESCRIPTOR* desc = my_Descriptors[the_type];
        if( desc && ( the_type == desc->GetResourceType() ))
            return desc->GetResource( the_instance );
    }
    return UTL_NULL_RESOURCE;
}

//------------------------------------------------------------------------------
// Returns array of all resource names for the given resource type
std::vector< std::string > UTL_RESOURCE_MANAGER::GetAllResourceNames( int resourceType ) const
{
    std::vector< std::string >	localStrArray;
    const	UTL_RESOURCE_DESCRIPTOR	*desc = GetDescriptorByResourceType( resourceType );
    if ( desc != NULL ) {
        int resourceNum = desc->GetResourceNum();
        for ( int instance = 0; instance < resourceNum; instance++ ) {
            int res = desc -> GetResource(instance);
            std::string resourceName = desc->GetResourceName( instance + desc->GetFirstResource() );
            //
            //	must check hardware type below by resource and not instance because of the FX pin lookup table 
            //
            if ( desc->GetHardwareType( res ) >= 0 ) {
                if ( ! resourceName.empty() )			//	ignore any empty instances
                    localStrArray.push_back( resourceName );
            }
        }
    }
    //	if more than one value and using SlotChannel naming, may need to sort
    //	else we are done so just return the array
    if ( (localStrArray.size() > 1) && (localStrArray[ 0 ].compare( 0, 4, "Slot") == 0) ) {
        //	want to sort the array by placing all common slots together
        //	but in the same order that they are discovered
        std::vector< std::string >	newStrArray;

        char	tempBuff[ 64 ];
        for ( unsigned val = 0; val < localStrArray.size(); val++ ) {
            if ( ! localStrArray[ val ].empty() ) {
                strcpy( tempBuff, localStrArray[ val ].c_str() );

                char	*savePtr;
                char 	*currSlot = strtok_r( tempBuff, ".", &savePtr );
                int		length    = strlen( tempBuff );
                newStrArray.push_back( localStrArray[ val ] );
                for ( unsigned idx = val + 1; idx < localStrArray.size();  idx++ ) {
                    if ( localStrArray[ idx ].compare( 0, length, currSlot ) == 0 ) {
                        newStrArray.push_back( localStrArray[ idx ] );
                        localStrArray[ idx ].clear();				// done with it so clear it
                    }
                }
            }
        }
        localStrArray = newStrArray;
    }
    return localStrArray;
}

//------------------------------------------------------------------------------
// return name of a resource.  NULL indicates an invalid resource
const char * UTL_RESOURCE_MANAGER::GetResourceName( int the_resource ) const
{
    if( isValidResource2TypeIndex( the_resource )) {
        int type = my_Resource2TypeLUT[the_resource];
        const UTL_RESOURCE_DESCRIPTOR* desc = ( IsValidResourceType( type ) ?  my_Descriptors[type] : NULL );
        const char * name = desc ? (desc->GetResourceName( the_resource )) : NULL;
        return name;
    }
    return NULL;
}

//------------------------------------------------------------------------------
const	char * UTL_RESOURCE_MANAGER::GetResourceName( int the_type, int the_instance ) const
{
    if( IsValidResourceType( the_type )) {
        const UTL_RESOURCE_DESCRIPTOR* desc = my_Descriptors[the_type];
        if( desc && ( the_type == desc->GetResourceType() )) 
            return desc->GetResourceNameFromInstance( the_instance );
    }
    return NULL;
}

//------------------------------------------------------------------------------
// return the 1st resource ID for a given resource type ID
int UTL_RESOURCE_MANAGER::GetFirstResource( int the_type ) const
{
    if( IsValidResourceType( the_type )) {
        const UTL_RESOURCE_DESCRIPTOR* desc = my_Descriptors[the_type];
        if( desc && ( the_type == desc->GetResourceType() ))
            return desc->GetFirstResource();
    }
    return UTL_NULL_RESOURCE;
}

//------------------------------------------------------------------------------
// return the instance for a given resource ID.
// UTL_INVALID_RESOURCE_INSTANCE(-1) is returned if unsuccessful
int UTL_RESOURCE_MANAGER::GetInstance( int the_resource ) const
{
    if( isValidResource2TypeIndex( the_resource )) {
        int type = my_Resource2TypeLUT[the_resource];
        const UTL_RESOURCE_DESCRIPTOR* desc = ( IsValidResourceType( type ) ?  my_Descriptors[type] : NULL );
        int						 instance = ( desc ? desc->GetInstance( the_resource ) : UTL_INVALID_RESOURCE_INSTANCE );
        if( instance != UTL_INVALID_RESOURCE_INSTANCE )
            return instance;
    }
    return UTL_INVALID_RESOURCE_INSTANCE;
}

//------------------------------------------------------------------------------
// Returns the instance for a given resource ID adjusted for the adapter channel offset.
// UTL_INVALID_RESOURCE_INSTANCE(-1) is returned if unsuccessful.
int UTL_RESOURCE_MANAGER::GetAdapterInstance( int the_resource ) const
{
    if( isValidResource2TypeIndex( the_resource )) {
        int type = my_Resource2TypeLUT[the_resource];
        const UTL_RESOURCE_DESCRIPTOR* desc = ( IsValidResourceType( type ) ?  my_Descriptors[type] : NULL );
        int						 instance = ( desc ? desc->GetAdapterInstance( the_resource ) : UTL_INVALID_RESOURCE_INSTANCE );
        if( instance != UTL_INVALID_RESOURCE_INSTANCE )
            return instance;
    }
    return UTL_INVALID_RESOURCE_INSTANCE;
}

//------------------------------------------------------------------------------
// return ID of a slave resource (e.g. digital) for a given master
// resource ID (e.g. GTMOL). UTL_NULL_RESOURCE should be returned if
// unsuccessful.  The actual availability of the resource isn't taken into
// account.
int UTL_RESOURCE_MANAGER::GetSlaveResource( int the_master_resource, int the_slave_type ) const
{
    int type = GetResourceType( the_master_resource );
    if( type != UTL_INVALID_RESOURCE_TYPE ) {
        const UTL_RESOURCE_DESCRIPTOR* desc = my_Descriptors[type];
        if( desc )
            return desc->GetSlaveResource( the_master_resource, the_slave_type );
    }
    return UTL_NULL_RESOURCE;
}

//------------------------------------------------------------------------------
// return ID of a master resource (e.g. GTOML) for a given slave resource
// ID (e.g. digital). UTL_NULL_RESOURCE should be returned if
// unsuccessful.  The actual availability of the resource isn't taken into
// account.
int UTL_RESOURCE_MANAGER::GetMasterResource( int the_slave_resource, int the_master_type ) const
{
    if ( the_master_type == 0 ) 
        the_master_type = GetResourceType( the_slave_resource );
 
    if( the_master_type != UTL_INVALID_RESOURCE_TYPE ) {
        const UTL_RESOURCE_DESCRIPTOR* desc = my_Descriptors[the_master_type];
        if( desc )
            return desc->GetMasterResource( the_slave_resource );
    }
    return UTL_NULL_RESOURCE;
}

//------------------------------------------------------------------------------
// obtains the legacy resource type from a resource ID
evC_PinResourceType UTL_RESOURCE_MANAGER::GetLegacyResourceType( int the_resource ) const
{
    evC_PinResourceType rval(EVc_NoPinResource);
    if( isValidResource2TypeIndex( the_resource )) {
        int type = my_Resource2TypeLUT[the_resource];
        const UTL_RESOURCE_DESCRIPTOR* desc = ( IsValidResourceType( type ) ?
                                                my_Descriptors[type] : NULL );
        int instance = ( desc ? desc->GetInstance( the_resource ) :
                         UTL_INVALID_RESOURCE_INSTANCE );
        if( instance != UTL_INVALID_RESOURCE_INSTANCE )
            rval = desc->GetLegacyResourceTypeFromInstance( instance );
    }
    //std::cout<<"UTL_RESOURCE_MANAGER::GetLegacyResourceType("<<the_resource<<")="<<rval<<std::endl;
    return rval;
}

//------------------------------------------------------------------------------
// return the board slot and the channel for the given resource ID,
// UTL_INVALID_BOARD_SLOT and UTL_INVALID_BOARD_CHANNEL should be returned
// if unsuccessful
// Similar to GetSlotAndAdapterChannel, but this calls the GetSlotAndChannel
// method in the appropriate derived class of UTL_RESOURCE_DESCRIPTOR.
void UTL_RESOURCE_MANAGER::GetSlotAndChannel( int  the_resource, int& the_slot, int& the_channel ) const
{
    if( isValidResource2TypeIndex( the_resource )) {
        int type = my_Resource2TypeLUT[the_resource];
        UTL_RESOURCE_DESCRIPTOR* desc = ( IsValidResourceType( type ) ?  my_Descriptors[type] : NULL );
        int instance = ( desc ? desc->GetInstance( the_resource ):
                         UTL_INVALID_RESOURCE_INSTANCE );
        if( instance != UTL_INVALID_RESOURCE_INSTANCE ) {
            desc->GetSlotAndChannel(the_resource, the_slot, the_channel);
            return;
        }
    }
    the_slot    = UTL_INVALID_BOARD_SLOT;
    the_channel = UTL_INVALID_BOARD_CHANNEL;
}

//------------------------------------------------------------------------------
// return the board slot and the channel for the given resource ID,
// UTL_INVALID_BOARD_SLOT and UTL_INVALID_BOARD_CHANNEL should be returned
// if unsuccessful
// Similar to GetSlotAndChannel, but this calls the GetSlotAndAdapterChannel
// method in the appropriate derived class of UTL_RESOURCE_DESCRIPTOR.
void UTL_RESOURCE_MANAGER::GetSlotAndAdapterChannel( int  the_resource, int& the_slot, int& the_channel ) const
{
    if( isValidResource2TypeIndex( the_resource )) {
        int type = my_Resource2TypeLUT[the_resource];
        UTL_RESOURCE_DESCRIPTOR* desc = ( IsValidResourceType( type ) ?  my_Descriptors[type] : NULL );
        int instance = ( desc ? desc->GetInstance( the_resource ) : UTL_INVALID_RESOURCE_INSTANCE );
        if( instance != UTL_INVALID_RESOURCE_INSTANCE ) {
            desc->GetSlotAndAdapterChannel(the_resource, the_slot, the_channel);
            return;
        }
    }
    the_slot    = UTL_INVALID_BOARD_SLOT;
    the_channel = UTL_INVALID_BOARD_CHANNEL;
}

//------------------------------------------------------------------------------
// return the cage num  for the given resource ID,
//
int UTL_RESOURCE_MANAGER::GetCageForResource( int the_resource ) const
{
    int slot;
    int chan;

    GetSlotAndChannel(the_resource, slot, chan);
    if( slot == UTL_INVALID_BOARD_SLOT || chan == UTL_INVALID_BOARD_CHANNEL) 
        return -1;

    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int cageNum;
    translator.systemSlot2physicalCageSlot(slot, cageNum);
    if(cageNum > 3) 
        return -1;

    return cageNum;
}

//------------------------------------------------------------------------------
//	Returns the pinless state for the HW type identified by the given ID
//
bool  UTL_RESOURCE_MANAGER::IsPinless( int the_hw_type ) const
{
    if( IsValidHardwareType( the_hw_type ))
        return my_HardwareTypeInfo[ the_hw_type ].Pinless;

    return false;
}

//------------------------------------------------------------------------------
int UTL_RESOURCE_MANAGER::GetMaxSite( int the_resource ) const
{
    if( isValidResource2TypeIndex( the_resource )) {
        int type = my_Resource2TypeLUT[the_resource];
        const UTL_RESOURCE_DESCRIPTOR* desc = ( IsValidResourceType( type ) ? my_Descriptors[type] : NULL );
        if (desc != NULL)
            return desc->GetMaxSite();
    }
    return ev_MaxSite;
}

//------------------------------------------------------------------------------
// return the ID for the given HW type name
// UTL_INVALID_HARDWARE_TYPE will be return if HW type is unknown.
int UTL_RESOURCE_MANAGER::GetHardwareType( const char* the_name ) const
{
    int rval(UTL_INVALID_HARDWARE_TYPE);
    if( !the_name || !the_name[0] ) the_name = "";
    else
        for( unsigned ii = 0; ii < my_HardwareTypeInfo.size(); ii++ ) {
            if( strcmp( my_HardwareTypeInfo[ ii ].my_HardwareTypeName.c_str(), the_name ) == 0 ) {
                rval = ii;
                break;
            }
    }
    //std::cout<<"UTL_RESOURCE_MANAGER::GetHardwareType("<<the_name<<")="<<rval<<std::endl;
    return rval;
}

//------------------------------------------------------------------------------
// obtains the HW type for the given resource specified by ID.
// UTL_INVALID_HARDWARE_TYPE will be return if HW type is unknown.
int UTL_RESOURCE_MANAGER::GetHardwareType( int the_resource ) const
{
    int rval(UTL_INVALID_HARDWARE_TYPE);    
    if( isValidResource2TypeIndex( the_resource )) {
        int type = my_Resource2TypeLUT[the_resource];
        const UTL_RESOURCE_DESCRIPTOR* desc = ( IsValidResourceType( type ) ? my_Descriptors[type] : NULL );
        int instance = ( desc ? desc->GetInstance( the_resource ): UTL_INVALID_RESOURCE_INSTANCE );
        if( instance != UTL_INVALID_RESOURCE_INSTANCE )
            rval = desc->GetHardwareTypeFromInstance( instance );
    }
    //std::cout<<"UTL_RESOURCE_MANAGER::GetHardwareType("<<the_resource<<")="<<rval<<std::endl;
    return rval;
}

//------------------------------------------------------------------------------
//	Returns the name for the HW type identified by the given ID;
//	NULL indicates an invalid ID.
//
const char* UTL_RESOURCE_MANAGER::GetHardwareTypeName( int the_hw_type ) const
{
   if( IsValidHardwareType( the_hw_type )) 
      return my_HardwareTypeInfo[ the_hw_type ].my_HardwareTypeName.c_str();

   return NULL;
}

//------------------------------------------------------------------------------
//	Returns the family name for the HW type identified by the given ID;
//	NULL indicates an invalid ID.
//
const char* UTL_RESOURCE_MANAGER::GetHardwareTypeFamilyName( int the_hw_type ) const
{
    if( IsValidHardwareType( the_hw_type ))
        return my_HardwareTypeInfo[ the_hw_type ].my_HardwareTypeFamilyName.c_str();

    return NULL;
}

//------------------------------------------------------------------------------
// returns the number of registered HW types
int UTL_RESOURCE_MANAGER::GetHardwareTypeNum() const
{
    return my_HardwareTypeInfo.size();
}

//------------------------------------------------------------------------------
// Return true if the resource has a hardware type that is pinless
bool UTL_RESOURCE_MANAGER::ResourceHasPinlessHardwareType( int rtype ) const
{
    UTL_RESOURCE_DESCRIPTOR *desc = GetDescriptorByResourceType(rtype);
    if (!desc) return false;

    return desc->HasPinlessHardwareType();
}

//------------------------------------------------------------------------------
/*const UTL_RESOURCE_BOARD_INFO &GetSlotBoardData ( int slot, bool slotValid )
{
    return x; // FIXME
}
*/

//------------------------------------------------------------------------------
const std::vector< UTL_RESOURCE_DESCRIPTOR *> &UTL_RESOURCE_MANAGER::GetSlotDescriptorVector( int slotNum ) const
{
    auto fitr(my_ResourceDescriptorVector.find(slotNum));
    if (fitr != my_ResourceDescriptorVector.end())
        return fitr->second;

    static std::vector< UTL_RESOURCE_DESCRIPTOR *> nullSDs;
    return nullSDs;
}

//------------------------------------------------------------------------------
int UTL_RESOURCE_MANAGER::GetNumDescriptorVectors( int	slotNum ) const 
{
    auto fitr(my_ResourceDescriptorVector.find(slotNum));
    return (fitr != my_ResourceDescriptorVector.end()) ? fitr->second.size() : 0;
}

//------------------------------------------------------------------------------
const UTL_RESOURCE_BOARD_INFO &UTL_RESOURCE_MANAGER::GetBoardSlotInfo( int slotNum ) const 
{
    auto fitr(my_BoardSlotInfo.find(slotNum));
    if (fitr != my_BoardSlotInfo.end()) return fitr->second;

    static UTL_RESOURCE_BOARD_INFO emptyInfo;
    return emptyInfo;
}

//------------------------------------------------------------------------------
bool UTL_RESOURCE_MANAGER::SlotNotValid( int slotNum ) const
{
    auto fitr(my_BoardSlotInfo.find(slotNum));
    if (fitr != my_BoardSlotInfo.end())
        return fitr->second.HardwareType == UTL_UNAVAILABLE_TESTER_SLOT;

    return true;  // Not in table, must be invalid slot.
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
void UTL_RESOURCE_MANAGER::SetSlotsPerCage( int numSlots )
{
    my_SlotsPerCage = numSlots; 
}

void UTL_RESOURCE_MANAGER::SetCagesPerTester( int numCages )
{
    my_CagesPerTester = numCages; 
}

//------------------------------------------------------------------------------
// Registers a hardware type.  It adds the name to the HardwareTypeNames
// array and returns the corresponding index that is considered the ID of
// the HW type.  It first does a uniqueness check and if the HW type
// already exists, it just returns the index without adding a duplicate entry.
int UTL_RESOURCE_MANAGER::RegisterHardwareType( const char* the_name, const char* the_family_name )
{
    int index = GetHardwareType( the_name );
    if( index == UTL_INVALID_HARDWARE_TYPE ) {
        HARDWARE_TYPE_PIN_DATA the_info( the_name, the_family_name );

        my_HardwareTypeInfo.push_back( the_info );
        return my_HardwareTypeInfo.size() - 1;
    }
    else
        return index;
}

//------------------------------------------------------------------------------
// Registers a pinless hardware type - same as above but pinless
//
int UTL_RESOURCE_MANAGER::RegisterPinlessHardwareType( const char* the_name, const char* the_family_name  )
{
    int index = GetHardwareType( the_name );
    if( index == UTL_INVALID_HARDWARE_TYPE ) {
        HARDWARE_TYPE_PIN_DATA the_info( the_name, the_family_name, true );

        my_HardwareTypeInfo.push_back( the_info );
        return my_HardwareTypeInfo.size() - 1;
    }
    else
        return index;
}

//------------------------------------------------------------------------------
void UTL_RESOURCE_MANAGER::AddDescriptorToVector(int slotNum, UTL_RESOURCE_DESCRIPTOR *resDesc )
{
    if ((slotNum >= 0) && (slotNum <= (int)(my_ResourceDescriptorVector.size())))
        my_ResourceDescriptorVector[ slotNum ].push_back( resDesc );
}

//------------------------------------------------------------------------------
//	increments over the tester slots retrieving board information
//
void UTL_RESOURCE_MANAGER::CreateBoardSlotsInfo( void )
{
    using namespace LTXC;
    using namespace Core;

    LTXC::Core::TesterBusIf 	testerBusIf;
    testerBusIf.busDetect();

    std::string	const 			 systemType = testerBusIf.getSystemConfiguratorName();
    TesterBus::InstrumentTable 	&instTable  = TesterBus::InstrumentTable::getInstrumentTable();


    int 	maxCrateSlots 	= 256;
    my_NumberOfTesterSlots = 256;		//	always use 256 because rack inventory winds up in top crates
    const	int	topCrates  = 6 * 32;	//	i.e., 192 to 255  - from X series lingo

    UTL_RESOURCE_BOARD_INFO		emptyBoardInfo;
    UTL_RESOURCE_BOARD_INFO		invalidSlot;
    invalidSlot.HardwareType = UTL_UNAVAILABLE_TESTER_SLOT;
    std::vector< UTL_RESOURCE_DESCRIPTOR * > emptyResourceDescriptorVector;
    for ( int slotNum = 0; slotNum < my_NumberOfTesterSlots; slotNum++ ) {
        my_ResourceDescriptorVector[ slotNum ] 	= emptyResourceDescriptorVector;
        if ( ( slotNum >= topCrates) || (slotNum < maxCrateSlots) )
            my_BoardSlotInfo[ slotNum ] = emptyBoardInfo;
        else
            my_BoardSlotInfo[ slotNum ] = invalidSlot;
    }

    Core::TesterBus::InstrumentTable::InstrBaseList const &instruments(instTable.getInstruments());
    for(auto instBase : instruments) {

        UTL_RESOURCE_BOARD_INFO	boardInfo;
        int slotTB(instBase->getSlotId());
        if ( ( slotTB >= topCrates) || (slotTB < maxCrateSlots) ) {
            LTXC::Core::InstrumentId const &instID = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotTB)->getId();
            boardInfo.BoardName		= instID.partName();
            boardInfo.PartNumber	= instID.partNum();
            boardInfo.Revision		= instID.revisionId();
            boardInfo.MinVariation	= atoi( instID.variationId().c_str() );;
            boardInfo.MaxVariation	= atoi( instID.variationId().c_str() );;

            my_BoardSlotInfo[ slotTB ] = boardInfo;
        }
    }
}

//------------------------------------------------------------------------------
void UTL_RESOURCE_MANAGER::UpdateBoardSlotInfo( const int slotNum, const UTL_RESOURCE_BOARD_INFO &boardData ) 
{
    if ((slotNum >= 0) && (slotNum < (int)(my_BoardSlotInfo.size())))
        my_BoardSlotInfo[slotNum] = boardData;
}

//------------------------------------------------------------------------------
void UTL_RESOURCE_MANAGER::DebugDump( FILE* the_file, unsigned int the_indent ) const
{
    std::string indent( the_indent, ' ' );
    fprintf( the_file, "%sOutput of shmem +C xx resource_manager, method UTL_RESOURCE_DESCRIPTOR::DebugDump() \n",
             indent.c_str());
    fprintf( the_file, "%s  data format: [pinType hardwareType]\n",
             indent.c_str()); //SPR 161389
    fprintf( the_file, "%s  the data repeat for each pin/instance.\n\n",
             indent.c_str()); //SPR 161389

    int num = GetDescriptorNum();
    fprintf( the_file,
             "%sDescriptor Manager: Num(%d) MaxResource(%d) AllocateSize(%d)\n",
             indent.c_str(), num, GetMaxResource(), my_AllocateSize );

    for( int ii = 0; ii < num; ii++ ) {
        const UTL_RESOURCE_DESCRIPTOR* desc = my_Descriptors[ii];
        fprintf( the_file, "%s  Descriptor[%d] = %s\n", indent.c_str(),
                 ii, desc ? desc->LineDebug( the_indent + 2 ).c_str() :
                 "NULL" );
    }

    num = GetHardwareTypeNum();
    fprintf( the_file, "%s  HardwareTypeTable[%d]\n", indent.c_str(), num );
    for( int ii = 0; ii < num; ii++ )
        fprintf( the_file, "%s    Hardware[%d] = %s\n", indent.c_str(), ii,
                 EV_NS( GetHardwareTypeName( ii )));

    num = my_Resource2TypeLUT.size();
    fprintf( the_file, "%s  Resource2TypeLUT[%d]\n%s    ",
             indent.c_str(), num, indent.c_str() );
    for( int ii = 0; ii < num; ii++ ) {
        fprintf( the_file, "[%d %d] ", ii, my_Resource2TypeLUT[ii] );
        if(( ii + 1 ) % 20 == 0 )
            fprintf( the_file, "\n%s    ", indent.c_str() );
    }
    fprintf( the_file, "\n" );
}

//------------------------------------------------------------------------------
void UTL_RESOURCE_MANAGER::createBaseRsrc(const char *name, int num_rsrcs, int offset, 
                                          evC_PinResourceType evPin, UTL::PINTYPE_TYPE utlPin) 
{
    auto desc(new UTL_RESOURCE_DESCRIPTOR(name, num_rsrcs, 1, offset, evPin, utlPin, true));
    UTL_RESOURCE_BOARD_INFO	boardInfo;
    int hw_type = RegisterHardwareType(name);
    boardInfo.HardwareType = hw_type;
    desc->AddHardwareType(hw_type, boardInfo, this); // Must pass in manager for no deadlock.
    RegisterDescriptor(desc);
}

//------------------------------------------------------------------------------
void UTL_RESOURCE_MANAGER::insertAt( int the_index, UTL_RESOURCE_DESCRIPTOR *the_desc )
{
    if(( 0 <= the_index ) && ( the_index < my_AllocateSize )) {
        my_Descriptors[the_index] = the_desc;
        if( the_index >= my_DescriptorNum ) my_DescriptorNum = the_index + 1;
        updateResource2TypeLUT( the_index, the_desc );
        return;
    }

    my_AllocateSize = ( int( the_index / 10 ) + 1 ) * 10; // round up

    UTL_RESOURCE_DESCRIPTOR** temp_des_array = new UTL_RESOURCE_DESCRIPTOR*[my_AllocateSize];
    int ii = 0;
    for( ; ii < my_DescriptorNum; ii++ ) {
        temp_des_array[ii] = my_Descriptors[ii];
        my_Descriptors[ii] = NULL;
    }
    for( ; ii < my_AllocateSize; ii++ ) {
        temp_des_array[ii] = NULL;
    }
    temp_des_array[the_index] = the_desc;

    if( my_Descriptors ) delete[] my_Descriptors;
    my_Descriptors   = temp_des_array;
    my_DescriptorNum = the_index + 1;
    updateResource2TypeLUT( the_index, the_desc );
}

//------------------------------------------------------------------------------
void UTL_RESOURCE_MANAGER::updateResource2TypeLUT( int the_index, UTL_RESOURCE_DESCRIPTOR* the_desc )
{
    if( the_desc == NULL ) return;

    int first = the_desc->GetFirstResource();
    int num  = the_desc->GetResourceNum();
    int last = first + num;
    int size = my_Resource2TypeLUT.size();

    if( last > size ) my_Resource2TypeLUT.resize( last, -1 );
    for( int ii = 0; ii < num; ii++ )
        my_Resource2TypeLUT[first+ii] = the_index;
}

//------------------------------------------------------------------------------
bool UTL_RESOURCE_MANAGER::isValidResource2TypeIndex( int the_index ) const 
{
    //	excluding region between the region where registered resources have HW and
    //	thre region where registered resources do not have HW
    if (my_MaxInvalidResource < 0)	//	no invalid (i.e., uninstalled HW) resources allocated yet
        return (the_index >= 0) && (the_index < (int)my_Resource2TypeLUT.size());
    else
        if (((the_index >= 0) && (the_index <= my_MaxResource))
            || ((the_index >= UTL_INVALID_RESOURCE_ID_START) && (the_index < (int)my_Resource2TypeLUT.size())))
            return true;
    return false;
}

//==============================================================================
UTL_RESOURCE_MANAGER::HARDWARE_TYPE_PIN_DATA::~HARDWARE_TYPE_PIN_DATA()
{ 
}

UTL_RESOURCE_MANAGER::HARDWARE_TYPE_PIN_DATA::HARDWARE_TYPE_PIN_DATA( const char *the_hwt_name, const char *the_hwt_family_name, bool pinless )
    : my_HardwareTypeName( the_hwt_name ), Pinless( pinless )
{
    if (the_hwt_family_name != NULL)
        my_HardwareTypeFamilyName = the_hwt_family_name;
}

//==============================================================================
void UTL_RESOURCE_MANAGER::RegisterDescriptor( UTL_RESOURCE_DESCRIPTOR *the_desc )
{
    if( !the_desc ) return;

    const char* name = the_desc->GetResourceTypeName();
    if( !name || !name[0] ) return;

    int resource_type = GetResourceType( name );
    if( resource_type == UTL_INVALID_RESOURCE_TYPE ) {
        int next = (my_DescriptorNum < 1) ? 0 : my_DescriptorNum;
        the_desc->Initialize( next, my_MaxResource );
        insertAt( next, the_desc );
        my_MaxResource += the_desc->GetResourceNum();
    }
    else {
        //	if running a Unison unit test, make error message more benign
        //
        if ( LtxSoftwareUnitTest ) {
            printf( " Resource descriptor %s already registered.  Unable to register again.\n", name );
        }
        else {
            tr_error_handler( ERR_CONTINUE, SYSTEM_CONFIG, TR, "ERROR_2_STR", 0,
                              __FILE__, __LINE__, name, " resource descriptor "
                              "already registered.  Unable to register again." );
        }
    }
}

//------------------------------------------------------------------------------
