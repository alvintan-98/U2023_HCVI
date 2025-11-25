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
//  This file defines the UTL_RESOURCE_DESCRIPTOR referenced by the UnisonResourceManager 
//   This has been broken out of the UnisonResourceManager.h and is only available in the utlrt process.
//   The UnisonResourceManager is referenced everywhere (in tool and gui's ** not sure why **)
#include "dev/UnisonResourceManager.h"
#include "testerbus/resource/ResourceItem.h"

struct	UTL_RESOURCE_BOARD_INFO
{
    std::string BoardName;    // board name for this hardware type (use this ??)
    std::string PartNumber;   // part number for the board for this hardware type
    std::string Revision;     // revision of the board for this hardware type
    int         MinVariation; // minimum variation of the board for this hardware type
    int         MaxVariation; // maximum variation of the board for this hardware type
    int         HardwareType; // index to hardware type
    
    UTL_RESOURCE_BOARD_INFO(std::string const &boardName = "",
                            std::string const &partNumber = "",
                            std::string const &revision = "",
                            int minVariation = 0, int maxVariation = 255,
                            int hardwareType = UTL_INVALID_HARDWARE_TYPE);
    ~UTL_RESOURCE_BOARD_INFO();
};

/// Tester resource descriptor
/** This class describes instrument resources.
    An instance needs to be registered with the system for every group of
    resources (aka channels) that have identical or very simmilar functionality.
    Such a group of resources is called resource type.
    From a PackageTool perspective there is a 1:1 relationship between the
    resource descriptor objects and the entities in the left column of the
    resource finder (resource types). The right column shows the individual resources.
*/
class UTL_RESOURCE_MANAGER; // forward declaration.
class UTL_RESOURCE_DESCRIPTOR
{
   public:

    /// Constructor
    /** The resource_type_name argument is used to identify the resource
        descriptor by name. It is what gets displayed in the left column
        of the PackageTool's resource finder.
        The num_channels_per_board argument is self-explanatory.
        channel_offset should be 0 for the digital resources and one for most all 
        others.
        The legacy_resource_type argument is used to find out if the resource
        descriptor represents a specific type of resources such as digital, serdes,
        CBIT, etc.
        The hwInstalled argument indicates to the system if any hardware associated
        with the given descriptor has been detected. This is important for 
        being able to load and save programs with adapterboard objects that have 
        resources not present in the actual configuration.

        The UTL_RESOURCE_DESCRIPTOR is a static const object once built at Unison startup time.
        It's constructed during the UTLDriverManager bootup time.
      */
    UTL_RESOURCE_DESCRIPTOR( std::string const &resource_type_name,
                             int        				num_channels_per_board,
                             int        				num_resources_per_channel,
                             int         				channel_offset,
                             evC_PinResourceType legacy_resource_type = EVc_AnalogPin,
                             UTL::PINTYPE_TYPE supportedPinType = UTL::PINTYPE_MAX_TYPE,
                             bool notSlotChannelName = false );

    /// Destructor
    virtual ~UTL_RESOURCE_DESCRIPTOR();

    /// Check if a pin type is supported.
    /** This method indicates if the passed pin type is supported for the given
        resource. These are PackageTool pin types - digital, dsp, rf, vi, etc.
        The method needs to be implemented in the derived classes.
    */
    virtual bool SupportPinType( int resource, UTL::PINTYPE_TYPE pin_type ) const;

    /// Returns the resource type name from the constructor.
    virtual const char* GetResourceTypeName() const { return my_ResourceTypeName.c_str(); }

    /// Returns the allocated resource type ID.
    virtual int GetResourceType()             const { return my_ResourceType; }

    /// Returns the number of resources from initialization.
    virtual int GetResourceNum()              const { return my_ResourceNum; }

    /// Returns the number of resources per channel from the constructor.
    virtual int GetNumResourcesPerChannel()   const { return my_NumResourcesPerChannel; }

    /// Returns the ID of the first resource.
    virtual int GetFirstResource()            const { return my_FirstResource; }

    /// Returns the Channel offset (zero or one).
    virtual int GetChannelOffset()            const { return my_ChannelOffset; }

    /// Returns the maximum site supported by instrument
    virtual int GetMaxSite()                  const { return my_MaxSite; }


    /// Returns the ID of a resource for a given instance.
    /** UTL_NULL_RESOURCE is returned if unsuccessful. The actual availability of resources
        isn't taken into account. */
    virtual int GetResource( int instance ) const; // ignore offset like original evx_GetResource

    /// Returns the ID of a resource for a given resource name.
    virtual int GetResource( const std::string &resource_name ) const;

    virtual const char *GetResourceName( int the_resource ) const;

    /** The naming scheme is Slot[N].[pref]_[n]_[suf] (i.e. Slot4.AWG_2_AN) */
    virtual const char *GetResourceNameFromInstance( int instance ) const;

    /// Returns the instance for a given resource ID.
    /** UTL_INVALID_RESOURCE_INSTANCE(-1) is returned if unsuccessful. */
    virtual int GetInstance( int resource ) const;

    /// Returns the instance for a given resource ID adjusted for the adapter channel offset.
    /** UTL_INVALID_RESOURCE_INSTANCE(-1) is returned if unsuccessful. */
    virtual int GetAdapterInstance( int resource ) const;

    /// Returns the legacy resource type for the resource with the given ID.
    virtual evC_PinResourceType GetLegacyResourceType( int resource ) const;

    /// Returns the legacy resource type for the resource with the given instance.
    virtual evC_PinResourceType GetLegacyResourceTypeFromInstance( int instance ) const;

    /// Returns the module, board slot, and board channel for the given resource ID.
    /** UTL_INVALID_BOARD_SLOT and UTL_INVALID_BOARD_CHANNEL are returned
        if unsuccessful.
        This method needs to be implemented in derived classes.
        It is called by physical driver code.
    */
    virtual void GetSlotAndChannel(int resource, int &slot, int &channel) const;

    /// Returns the module, board slot, and board channel for the given resource ID.
    /** UTL_INVALID_BOARD_SLOT and UTL_INVALID_BOARD_CHANNEL are returned
        if unsuccessful.
        This method needs to be implemented in derived classes.
        It behaves the same as GetSlotAndChannel() for instruments where
        my_NotSlotChannelName is false.  When my_NotSlotChannelName is true,
        slot number is calculated differently.  This is intended for
        instruments like SDU, where there are multiple "one of" resources like
        utility power supplies.  */
    virtual void GetSlotAndAdapterChannel(int resource, int &slot, int &channel) const;

    /// Obtains the HW type for the given resource specified by ID.
    /** UTL_INVALID_HARDWARE_TYPE is returned if the HW type is unknown. */
    virtual int GetHardwareType( int resource ) const;

    /// Returns the resource type baseline. See the Set command for more information.
    virtual int  GetBaseline() const { return my_Baseline; }

    /// Obtains the HW type for the given resource specified by instance.
    /** UTL_INVALID_HARDWARE_TYPE is returned if the HW type is unknown. */
    virtual	int GetHardwareTypeFromInstance( int instance ) const;

    /// Returns the number of associated hardware types.
    virtual int GetAssociatedHardwareTypeNum() const { return my_HWTypeNum; }
    /// Returns the ID / BoardInfo of an associated HW type for the given index (zero-based). 
    virtual int GetHardwareID( int the_index ) const;
    virtual const UTL_RESOURCE_BOARD_INFO &GetHardwareBoardInfo(int the_index) const;

    /// Indicates if the resource type includes a pinless hardware type.
    /** See the registration of such a HW type in the resource manager for details. */
    virtual bool HasPinlessHardwareType() const { return my_IsPinless; }

    /// Indicates if another instrument is compatible with this one
    virtual bool IsCompatible(const UTL_RESOURCE_DESCRIPTOR *otherInstrument ) const;

    /// Store the supported pin type(s).
    virtual void setSupportedPinType(UTL::PINTYPE_TYPE supportedPinType);

    virtual int GetMasterResource( int the_master_res) const;
    virtual int GetSlaveResource( int the_master_res, int gangOffs ) const;

    /// Adds a hardware type to the resource descriptor.
    /** The specified IU is
        used to determine the availability of the resources. Multiple
        hardware types can be associated with one descriptor. That needs to happen
        immediately after construction and before the descriptor is registered
        with the system. */
    virtual void AddHardwareType( const int      			hw_type_id,
                                  UTL_RESOURCE_BOARD_INFO	const &boardInfo,
                                  UTL_RESOURCE_MANAGER* mgr=0); // Needed for manager startup to prevent startup-deadlock, everybody else it's ok.

    bool IsValidHwTypeNum(int htNum) const { return ((htNum >= 0) && (htNum < my_HWTypeNum)); }
    bool IsValidInstance(int inst) const { return ((inst >= 0) && (inst < my_ResourceNum)); }

    const LTXC::Cosmos::BitMask &GetInstalledSlots() const { return installedSlots; }

    virtual void DebugDump( FILE*        the_file   = stderr,
                            unsigned int the_indent = 0 ) const;
    virtual std::string  LineDebug( unsigned int the_indent = 0 ) const;

    virtual bool GetIndirectTriggerFlag() const { return false; }

    evC_PinResourceType GetInitialLegacyResourceType() const { return my_InitialLegacyResourceType; }

    const char *GetInstanceName(int instance ) const {
        return IsValidInstance(instance) 
            ? my_Instances[instance].GetInstanceName()
            : NULL;
    }

    void SetPrefix  (std::string const &prefix);
    void SetPrefixes(std::vector<std::string> const &prefixes);
    void SetSuffix  (std::string const &suffix);
    void SetSuffixes(std::vector<std::string> const &suffixes);

    /// Setup the maximum site supported. By default is equal to MAX_SUPPORTED_SITES
    void SetMaxSite(int max_site);

    /// Sets the resource type baseline.
    /** Can be used by instruments (e.g. digital)
        that utilize such a concept to store the baseline number.  It's meant
        to be the overall baseline for all boards of a given resource type.
        It's usually the smallest of all board baselines. */
    virtual void SetBaseline( int baseline ) { my_Baseline = baseline; }

    std::vector<std::string> const &GetPrefixes() const { return validPrefixes; }
    std::vector<std::string> const &GetSuffixes() const { return validSuffixes; }

    virtual bool HasPrefix(std::string prefix) const;

    ///	Returns whether the resource follows Slot/Channel naming or not
    bool  	NotSlotChannelName() const { return my_NotSlotChannelName; }

    /// Returns the number of channels per board from the constructor.
    virtual int GetNumChannelsPerBoard() const { return my_NumChannelsPerBoard; }
    /// Returns the number of slots per cage (aka module).
    virtual int	GetSlotsPerCage( void ) const;

 protected:

    virtual void ProcessSlots(UTL_RESOURCE_MANAGER*, bool debugging); // Fills installedSlots, used by Initialize method.

    /// Initializes the resource descriptor.
    /** This method is called by the resource manager upon registration.
        The resource manager allocates numerical IDs for the resource type
        and the individual resources and it passes them back with this method.
        The method is responsible for processing the inventory units associated
        with the hardware types and marking the resources with the corresponding
        hardware type IDs. Unless a unique relationship between resources
        and UIs is sought (e.g. 3:1), this method doesn't need to be implemented in
        derived classes. */
    virtual void Initialize( int resource_type_id, int first_instance_id );

    // Specialized init for per-segment support.  
    //  Boards that support segmentation must subclass the Descriptor and redirect the 
    //   Initialize method to call the PerSegementInitialize method instead.
    //   PerSegment initialize only worrks for Slot based ResourceDescriptors
    virtual void PerSegmentInitialize( int resource_type_id, int first_instance_id );

    // helper method for perSegmentInit to trim the resources to the supported segments.
    virtual void TrimToSegment(); 

    // Anything that we might need on a per instance basis goes here.
    class RESOURCE_DATA {
    public:
        RESOURCE_DATA();
        ~RESOURCE_DATA();

        // Runtime fast access.
        evC_PinResourceType GetType() const { return my_LegacyResourceType; }
        int         GetHardwareType() const { return my_HardwareType; }
        int         GetSlot        () const { return my_SlotNum; }
        int         GetChannel     () const { return my_SlotChan; }
        const char *GetInstanceName() const { return my_InstanceName; }

        // Setup is done from UTl_RESOURCE_DESCRIPTOR::Initialize method.
        RESOURCE_DATA &operator=(const RESOURCE_DATA&);
        void SetType(evC_PinResourceType the_type, int hardware_type ) {
            my_LegacyResourceType = the_type;
            my_HardwareType = hardware_type;
        }
        void SetSlotChan(int slot, int chan) {
            my_SlotNum  = slot; // Only legal slots are 0-256 for Unison.
            my_SlotChan = chan; // Only legal chans are less than 4k currently.
        }
        void SetInstanceName(UTL_RESOURCE_DESCRIPTOR&, int instance, const std::string&);

        RESOURCE_DATA(const RESOURCE_DATA&) = delete; // No copies.

    private:
        // This is meant to replace pin_used in the tester_config_struct. It
        // is used to either identify if the instance is present in the
        // config or to indicate some driver affiliation.
        evC_PinResourceType my_LegacyResourceType;
          
        // Hold the ID of the hardware type for the resource instances.
        int my_HardwareType;
          
        int my_SlotNum;
        int my_SlotChan;
        const char *my_InstanceName; // Points to string in the parent UTLResourceDescriptor.resourceNameToInstance;
    };

    class HARDWARE_TYPE_DATA {
    public:
        HARDWARE_TYPE_DATA( int the_id, const UTL_RESOURCE_BOARD_INFO &boardInfo );
        ~HARDWARE_TYPE_DATA();

        int                                   GetID() const { return my_ID; }
        const UTL_RESOURCE_BOARD_INFO &GetBoardInfo() const { return my_BoardInfo; }

        //void SetBoardInfo( const UTL_RESOURCE_BOARD_INFO &boardInfo ) {
        // my_BoardInfo = boardInfo; }
        //void SetID( int the_id ) { my_ID = the_id; }

        HARDWARE_TYPE_DATA(const HARDWARE_TYPE_DATA&) = delete; // No copies
        HARDWARE_TYPE_DATA &operator=(const HARDWARE_TYPE_DATA&) = delete; // No assignment

    private:
        // ID of the HW types as allocated by the Resource Manager
        int my_ID;

        // board information including hardware type name
        UTL_RESOURCE_BOARD_INFO	my_BoardInfo;
    };

    // Insert the hardware type at the index.  If necessary, reallocate and
    // copy the existing array to the new one.  Reallocate at increments of 10.
    void insertAt( int the_index, HARDWARE_TYPE_DATA* the_data );

    std::string  my_ResourceTypeName;			// Resource type name
    int          my_NumChannelsPerBoard;		// Number of channels per board
    int          my_NumResourcesPerChannel;	    // Number of resources per channel (should be an uniques suffix for each)
    int          my_ResourceType;    			// Resource type ID
    int          my_FirstResource;   			// ID of the first resource
    int          my_ChannelOffset;  			// 0- or 1- based channels
    int          my_Baseline;        			// the resource baseline

    // Value passed at construction to initialize each instances
    evC_PinResourceType	my_InitialLegacyResourceType;
    bool supportedPinTypes[UTL::PINTYPE_MAX_TYPE];
    bool my_NotSlotChannelName;

    RESOURCE_DATA*          my_Instances;
    int                 	my_HWTypeNum;
    int                 	my_HWTypeAllocateSize;
    HARDWARE_TYPE_DATA**	my_AssociatedHardwareTypes;
    bool					my_IsPinless;
    int			            my_MaxSite;

    LTXC::Cosmos::BitMask       installedSlots;
    std::vector< std::string >	validPrefixes;
    std::vector< std::string >	validSuffixes;
    std::map<std::string, int>  resourceNameToInstance;

    /// The number of resource instances, installed or not.
    int         	my_ResourceNum;

private:
    friend class UTL_RESOURCE_MANAGER;
    friend void TestInitialize();
    friend void ImitateQTMUInitialize();

    void TestImitateQTMUInitialize();
    void TestInitialize();
};

//------------------------------------------------------------------------------
/// Base class for digital resource descriptor classes.
/** The resource names are 0-based numbers. Digital and VI pin types are accepted. */
class UTL_RESOURCE_DIGITAL_DESCRIPTOR : public UTL_RESOURCE_DESCRIPTOR
{
 public:
    UTL_RESOURCE_DIGITAL_DESCRIPTOR(std::string const &resource_type_name,
                                    int         num_channels_per_board,
                                    int         num_resources_per_channel,
                                    int         channel_offset,
                                    evC_PinResourceType legacy_resource_type = EVc_LogicPin );

    virtual ~UTL_RESOURCE_DIGITAL_DESCRIPTOR() {}
    virtual int GetMasterResource( int slave_resource ) const;
};

//------------------------------------------------------------------------------
/// Base class for pairs resource descriptor classes.
/** The resource name formatting is like AWG_1_P, DIG_1_N, VI_1_A, VI_1_B, etc.
    The relationship with the IUs is 2:1. The DSP pin type is accepted. */
class UTL_RESOURCE_DSP_DESCRIPTOR : public UTL_RESOURCE_DESCRIPTOR
{
 public:
    UTL_RESOURCE_DSP_DESCRIPTOR(std::string const &resource_type_name,
                                int 				 num_channels_per_board,
                                int         		 num_resources_per_channel,
                                int 				 channel_offset,
                                evC_PinResourceType legacy_resource_type = EVc_AnalogPin );

    virtual ~UTL_RESOURCE_DSP_DESCRIPTOR() {}

    /// Returns true if the instance represents a negative terminal.
    bool isSecondSide(int instance) const;
};

//------------------------------------------------------------------------------
/// Base class for new native non-digital resource descriptor classes.
/** AdadpterBoard channels start at 1 but the internal channels start at 0. */
class UTL_RESOURCE_ANALOG_DESCRIPTOR : public UTL_RESOURCE_DESCRIPTOR
{
 public:
    UTL_RESOURCE_ANALOG_DESCRIPTOR(std::string const &resource_type_name,
                                   int 				 num_channels_per_board,
                                   int         		 num_resources_per_channel,
                                   int 				 channel_offset,
                                   evC_PinResourceType legacy_resource_type = EVc_AnalogPin,
                                   UTL::PINTYPE_TYPE supportedPinType = UTL::PINTYPE_VI_PIN );

    virtual ~UTL_RESOURCE_ANALOG_DESCRIPTOR() {}

    /// Returns channels offset from 0 when AdapterBoard channels are offset from 1.
    void GetSlotAndChannel( int resource, int &slot, int &channel ) const {
        UTL_RESOURCE_DESCRIPTOR::GetSlotAndChannel( resource, slot, channel );
        if ( channel > 0 ) channel -= 1;
    }
    /// Returns AdapterBoard channels offset from 1.
    void GetSlotAndAdapterChannel( int resource, int &slot, int &channel ) const {
        UTL_RESOURCE_DESCRIPTOR::GetSlotAndChannel( resource, slot, channel );
    }
};

//------------------------------------------------------------------------------
