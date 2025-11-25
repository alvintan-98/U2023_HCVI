#pragma once
/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//  This file defines the UTL_RESOURCE_MANAGER
//   This has been broken out of the UnisonResourceManager.h and is only available in the utlrt process.
//   The UnisonResourceManager is referenced everywhere (in tool and gui's ** not sure why **)
#include "dev/UTLResourceDescriptor.h"

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.



//------------------------------------------------------------------------------
// Tester resource management services

class UTL_RESOURCE_MANAGER
{
    UTL_RESOURCE_MANAGER();
    ~UTL_RESOURCE_MANAGER();

 public:
    // Returns singleton instance of the resource manager.
    static UTL_RESOURCE_MANAGER* instance();

    ///@cond INTERNAL
    static UTL_RESOURCE_MANAGER* GetResourceManager() { return instance(); }  // returns static unique manager
    ///@endcond

    // Registers a new resource descriptor.

    void RegisterDescriptor( UTL_RESOURCE_DESCRIPTOR* descriptor );

    // Returns true if the resource with the given ID supports the specified pin type.
    bool SupportPinType( int resource, UTL::PINTYPE_TYPE pin_type ) const;

    // Returns true if the given resource type ID is valid.
    bool IsValidResourceType( int the_type ) const {
        return (the_type >= 0) && (the_type < GetDescriptorNum());
    }

    // Returns the number of registered resource descriptors.
    int GetDescriptorNum() const { return my_DescriptorNum; }

    // Returns the maximum allocated resource ID.
    int GetMaxResource() const { return my_MaxResource; }

    // NULL indicates an invalid index or resource type, (zero-based index)
    // Returns a descriptor pointer for the given index (zero-based).
    UTL_RESOURCE_DESCRIPTOR* GetDescriptorByIndex( int index ) const {
        return GetDescriptorByResourceType(index); // Index is the resourceType.
    }

    // Returns a descriptor pointer for the given resource type ID.
    UTL_RESOURCE_DESCRIPTOR* GetDescriptorByResourceType( int resource_type ) const;

    // Returns the TypeID for the given resource type name.
    int GetResourceType( const char* resource_type_name ) const;

    // Returns the resource type ID for the given resource ID.
    int GetResourceType( int resource ) const;

    // Returns the resource type name for a given resource type ID.
    const char* GetResourceTypeName( int resource_type ) const;

    // Returns array of resource type names for all resource descriptors
    std::vector<std::string> GetAllResourceTypeNames() const;

    // Returns the number of resources for a given resource type ID.
    int GetResourceNum( int resource_type ) const;

    // 	Returns the resource ID for a given resource name.
    ///	search through array of resource descriptors until found
    int GetResource( const std::string resource_name ) const;

    // Returns the resource ID for a given resource type and instance.
    int GetResource( int resource_type, int instance ) const;

    // Returns an array of all resource names for a given resource type.
    // Returns array of all resource names for the given resource type
    std::vector< std::string > GetAllResourceNames( int resourceType ) const;

    const char * GetResourceName( int resource ) const;

    // Returns the resource name for a given resource type and instance.
    const char * GetResourceName( int resource_type, int instance ) const;

    // Returns the first resource ID for a given resource type ID.
    int GetFirstResource( int resource_type ) const;

    // Returns the instance for a given resource ID.
    int GetInstance( int resource ) const;

    // Returns the instance for a given resource ID adjusted for the adapter channel offset.
    int GetAdapterInstance( int resource ) const;

    // @cond INTERNAL
    // return ID of a slave resource (e.g. digital) for a given master
    // resource ID (e.g. GTMOL). UTL_NULL_RESOURCE should be returned if
    // unsuccessful.  The actual availability of the resource isn't taken into
    // account.
    int GetSlaveResource( int master_resource, int slave_resource_type )  const;

    // return ID of a master resource (e.g. GTOML) for a given slave resource
    // ID (e.g. digital). UTL_NULL_RESOURCE should be returned if
    // unsuccessful.  The actual availability of the resource isn't taken into
    // account.
    int GetMasterResource( int slave_resource, int master_resource_type ) const;
    // @endcond

    // Returns the legacy resource type for the given resource ID.
    evC_PinResourceType GetLegacyResourceType( int resource ) const;

    // Return the module (aka cage), board slot, and board channel for the given resource ID.

    void GetSlotAndChannel(int resource, int& slot, int& channel) const;


    void GetSlotAndAdapterChannel(int resource, int &slot, int &channel) const;
    
    // Returns the number of slots per cage.
    int	GetSlotsPerCage( void ) const	{ return my_SlotsPerCage; }

    // Returns the number of cages per tester.
    int	GetCagesPerTester( void ) const { return my_CagesPerTester; }

    // Return the cage (aka module) number for the given resource ID.
    int GetCageForResource( int resource ) const;

    // Returns true if the hardware type is pinless. See RegisterPinlessHardwareType for details.
    bool	IsPinless ( int hw_type ) const;

    // Returns the maximum site for instrument given a resource ID
    int GetMaxSite ( const int resource ) const;

    // Returns the ID for a given hardware type name.
    int GetHardwareType( const char * name ) const;

    // Returns the hardware type ID for a given resource ID.
    int GetHardwareType( const int resource ) const;

    // Returns the name for the HW type identified by the given ID.
    const char* GetHardwareTypeName( int hw_type ) const;

    // Returns the family name for the HW type identified by the given ID.

    const char* GetHardwareTypeFamilyName( int hw_type ) const;

    // Returns the number of registered hardware types.
    int GetHardwareTypeNum() const;

    // Returns true if the given hardware type ID is valid.
    bool IsValidHardwareType( int hw_type ) const {
        return ((hw_type >= 0) && (hw_type < (int)my_HardwareTypeInfo.size()));
    }

    // Return true if the resource has a hardware type that is pinless
    bool ResourceHasPinlessHardwareType ( const int rtype ) const;

    ///	Return the resource descriptor vector for the slot
    const std::vector< UTL_RESOURCE_DESCRIPTOR *> &GetSlotDescriptorVector( int slotNum ) const;

    ///	Get the number of resource descriptors for the slot
    int GetNumDescriptorVectors( int	slotNum ) const;

    ///	Return the board info for the slot
    int	 GetNumBoardSlots( void ) const { return my_NumberOfTesterSlots; }

    ///	Return the board info for the slot
    const UTL_RESOURCE_BOARD_INFO &GetBoardSlotInfo( int slotNum ) const;

    ///	Returns if the slot is not valid or not
    bool SlotNotValid ( int the_index ) const;

    //----------------------------------------------------------------------------------
    void SetSlotsPerCage( int numSlots );
    void SetCagesPerTester( int numCages );

    // Registers a hardware type and returns the allocated ID.

    int	RegisterHardwareType( const char* name, const char* family_name = NULL);

    // Registers a pinless hardware type.

    int	RegisterPinlessHardwareType( const char* name, const char* family_name = NULL );

    ///	Add the resource descriptor to the vector for the slot
    void AddDescriptorToVector(int slotNum, UTL_RESOURCE_DESCRIPTOR *resDesc );

    // @cond INTERNAL
    //	increments over the tester slots retrieving board information
    void CreateBoardSlotsInfo ( void );

    //	update tester slot board information
    void UpdateBoardSlotInfo( const int slotNum, const UTL_RESOURCE_BOARD_INFO &boardData );

    // for debugging only DEBUG_UTL_RESOURCE_MANAGER
    void DebugDump( FILE* the_file = stderr, unsigned int the_indent = 0 ) const;
    static bool DebuggingResource();
    static const char* GetDebugFileName();
    // @endcond

 private:
    void createBaseRsrc(const char*, int num_rsrcs, int offset, evC_PinResourceType, UTL::PINTYPE_TYPE);

    // insert the descriptor at the index.  If the array isn't large enough,
    // reallocate the array, copy all the existing descriptor pointer to the
    // new array, set all the new element to NULL, and set the_index element
    // to the_desc.
    void insertAt( int the_index, UTL_RESOURCE_DESCRIPTOR* the_desc );
    void updateResource2TypeLUT( int the_index, UTL_RESOURCE_DESCRIPTOR* the_desc );
    bool isValidResource2TypeIndex( int the_index ) const;

    // Array of resource descriptors.  There will be at least the legacy
    // number of resource types.  It will be initialized with NULLs for
    // precaution in case not all existing resource types are registered.
    UTL_RESOURCE_DESCRIPTOR** my_Descriptors;

    // The number of descriptors registered.  It will start from the legacy
    // value of ev_MaxResourceType for new resource types and it will grow
    // further resulting into a change in ev_MaxResourceType.  It will not be
    // bumped up when registering the legacy resource types.
    int my_DescriptorNum;

    // The maximum resource ID allocated. The allocation for new resources
    // will start from the legacy value of EV_MAX_ALL_RESOURCE or
    // EV_MAX_VALID_RESOURCE, one of which may need to be deprecated and the
    // other will be turned into a variable.  Any change to MaxResource will
    // result into a change in this.  The legacy resources will be allocated
    // in the same frames as described today in the ev_TesterResource enum.
    int my_MaxResource;

    // The size of array allocated.  We allocate 100 elements first and
    // increase 10 elements at a time.
    int my_AllocateSize;

    //	keep track of resources that have no HW installed
    //
    int my_MaxInvalidResource;
    int my_NumberOfTesterSlots;
    int my_TransactionCount;
    int	my_SlotsPerCage;			//	number of slots per cage
    int	my_CagesPerTester;			//	number of slots per cage

    // An array (look-up table) to translate a resource ID to a resource
    // type.  It will grow as resource descriptors get registered.  It is used
    // in all operations that require translation from a resource ID to a
    // resource type ID.
    std::vector<int> my_Resource2TypeLUT;

    struct HARDWARE_TYPE_PIN_DATA {
        HARDWARE_TYPE_PIN_DATA( const char * the_hwt_name, const char * the_hwt_family_name = NULL, bool pinLess = false );
        ~HARDWARE_TYPE_PIN_DATA();

        bool		 IsPinless()  const { return  Pinless; }

        // modify vector holding such that pin or no pin information can be held
        std::string my_HardwareTypeName;
        std::string my_HardwareTypeFamilyName;
        bool		  Pinless;
    };
    // An array to hold the names of registered HW types.  The index of a HW
    // type in this array will be the ID for this HW type.
    std::vector< struct HARDWARE_TYPE_PIN_DATA > my_HardwareTypeInfo;

    //	A map to hold the board information for each slot
    //	The index for this map is the slot number
    std::map< signed int, UTL_RESOURCE_BOARD_INFO > my_BoardSlotInfo ;

    //	slot map of vectors to resource decriptor pointers
    std::map< int, std::vector< UTL_RESOURCE_DESCRIPTOR * > > my_ResourceDescriptorVector;
};

