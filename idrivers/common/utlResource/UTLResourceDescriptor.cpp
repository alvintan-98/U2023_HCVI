/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "dev/UTLResourceDescriptor.h" // First include to assure can compile standalone.
#include "dev/UTLResourceManager.h"
#include "cosmlib/thread_support/Mutex.h"
#include "testerbus/hwaccess/RegisterBus.h"
#include "testerbus/manager/InstanceTable.h"
#include "testerbus/resource/Resource.h"
#include <Multisite.hxx>
#include <cstring>
#include <sstream>

using namespace LTXC;
//---------------------------------------------------------
//Private area for local thread-safe singleton object stuff.
namespace {
}

//------------------------------------------------------------------------------
UTL_RESOURCE_DESCRIPTOR::RESOURCE_DATA::RESOURCE_DATA()
    : my_LegacyResourceType( EVc_NoPinResource ),
      my_HardwareType( UTL_INVALID_HARDWARE_TYPE ),
      my_SlotNum(-1), my_SlotChan(-1), my_InstanceName("")
{
}

UTL_RESOURCE_DESCRIPTOR::RESOURCE_DATA &UTL_RESOURCE_DESCRIPTOR::RESOURCE_DATA::operator=(const UTL_RESOURCE_DESCRIPTOR::RESOURCE_DATA &rhs)
{
    if (this != &rhs) {
        my_LegacyResourceType = rhs.my_LegacyResourceType;
        my_HardwareType       = rhs.my_HardwareType;
        my_SlotNum            = rhs.my_SlotNum;
        my_SlotChan           = rhs.my_SlotChan;
        my_InstanceName       = rhs.my_InstanceName;
    }
    return *this;
}

UTL_RESOURCE_DESCRIPTOR::RESOURCE_DATA::~RESOURCE_DATA()
{
}

void UTL_RESOURCE_DESCRIPTOR::RESOURCE_DATA::SetInstanceName(UTL_RESOURCE_DESCRIPTOR &par, int instance, const std::string &name)
{
    auto mItr(par.resourceNameToInstance.emplace(name, instance).first);
    my_InstanceName = mItr->first.c_str();
}

//------------------------------------------------------------------------------
UTL_RESOURCE_BOARD_INFO::UTL_RESOURCE_BOARD_INFO(std::string const &boardName, std::string const &partNumber, std::string const &revision, 
                                                 int minVariation, int maxVariation, int hardwareType)
    :	BoardName(boardName),
        PartNumber(partNumber),
        Revision(revision),
        MinVariation(minVariation),
        MaxVariation(maxVariation),
        HardwareType(hardwareType)
{
}

UTL_RESOURCE_BOARD_INFO::~UTL_RESOURCE_BOARD_INFO()
{
}

//------------------------------------------------------------------------------
UTL_RESOURCE_DESCRIPTOR::HARDWARE_TYPE_DATA::HARDWARE_TYPE_DATA( int the_id, const UTL_RESOURCE_BOARD_INFO &boardInfo )
    : my_ID(the_id), my_BoardInfo(boardInfo)
{
}

UTL_RESOURCE_DESCRIPTOR::HARDWARE_TYPE_DATA::~HARDWARE_TYPE_DATA()
{
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
UTL_RESOURCE_DESCRIPTOR::UTL_RESOURCE_DESCRIPTOR(std::string const &the_res_type_name,
                                                 int         			the_num_channels,
                                                 int        			num_resources_per_channel,
                                                 int         			the_chan_offset,
                                                 evC_PinResourceType 	the_legacy,
                                                 UTL::PINTYPE_TYPE supportedPinType,
                                                 bool					notSlotChannelName )
    : my_ResourceTypeName( the_res_type_name ),
      my_NumChannelsPerBoard(the_num_channels),
      my_NumResourcesPerChannel(num_resources_per_channel),
      my_ResourceType( UTL_NULL_RESOURCE ),
      my_FirstResource( UTL_NULL_RESOURCE ),
      my_ChannelOffset( the_chan_offset ),
      my_Baseline( 0 ),
      my_InitialLegacyResourceType( the_legacy ),
      my_NotSlotChannelName( notSlotChannelName ),
      my_Instances( NULL ),
      my_HWTypeNum( 0 ),
      my_HWTypeAllocateSize( 0 ),
      my_AssociatedHardwareTypes( NULL ),
      my_IsPinless (false),
      my_MaxSite( ev_MaxSite ),
      my_ResourceNum(the_num_channels * num_resources_per_channel)
{
    validPrefixes.clear();
    validSuffixes.clear();
    installedSlots.clear();
    for (int idx(UTL::PINTYPE_MAX_TYPE); --idx >= 0; )
        supportedPinTypes[idx] = false;
    setSupportedPinType(supportedPinType);
}

UTL_RESOURCE_DESCRIPTOR::~UTL_RESOURCE_DESCRIPTOR()
{
    if( my_Instances ) delete [] my_Instances;

    validPrefixes.clear();
    validSuffixes.clear();
    installedSlots.clear();

    if ( my_AssociatedHardwareTypes != NULL ) {
        for ( int idx = 0; idx < my_HWTypeAllocateSize; ++idx ) {
            delete my_AssociatedHardwareTypes[ idx ];
        }
        delete [] my_AssociatedHardwareTypes;
        my_AssociatedHardwareTypes = NULL;
    }
}

extern int tr_sw_test_program;
extern bool LtxSoftwareUnitTest;
extern bool LtxSoftwareUnitTestUserConfig;
extern int 	ev_i_am_utlrt;

namespace {
    bool IsUnitTest() {
        return(LtxSoftwareUnitTest || tr_sw_test_program) ? true : false;
    }
    bool IsEnvisionUnitTest() {
        return ( tr_sw_test_program && ( ! LtxSoftwareUnitTest ) ) ? true : false;
    }
    bool WithoutInventory() {
        return ( tr_sw_test_program
                 && ( (LtxSoftwareUnitTest && ! LtxSoftwareUnitTestUserConfig) || IsEnvisionUnitTest() ) ) ? true : false;
    }
}

void UTL_RESOURCE_DESCRIPTOR::ProcessSlots(UTL_RESOURCE_MANAGER *pURM, bool debugging)
{
    installedSlots.clear();
    my_ResourceNum = 0;

    //	process in slot order so that GetAllResourceNames() returns names in slot order and not hardware type order
    int totalSlots = pURM->GetNumBoardSlots();
    for ( int slotNum = 0; slotNum < totalSlots; slotNum++ ) {
        UTL_RESOURCE_BOARD_INFO slotBdInfo = pURM->GetBoardSlotInfo( slotNum );
        if ( slotBdInfo.PartNumber.empty() )
            continue;			// no board in slot so go on to the next one

        for( int hwType = 0; hwType < GetAssociatedHardwareTypeNum(); hwType++ ) {
            UTL_RESOURCE_BOARD_INFO	currBdInfo = GetHardwareBoardInfo( hwType );
            if ( ! currBdInfo.PartNumber.empty() ) {
                if ( currBdInfo.PartNumber.compare( slotBdInfo.PartNumber ) == 0 ) {
                    if ( (slotBdInfo.MinVariation >= currBdInfo.MinVariation) && (slotBdInfo.MaxVariation <= currBdInfo.MaxVariation) ) {
                        slotBdInfo.HardwareType =  currBdInfo.HardwareType;		//	define the hardware type for slot
                        pURM->AddDescriptorToVector( slotNum, this );
                        pURM->UpdateBoardSlotInfo( slotNum, slotBdInfo );
                        my_ResourceNum += my_NumChannelsPerBoard * my_NumResourcesPerChannel;
                        installedSlots += slotNum;
                        if (debugging) {
                            fprintf( stderr, "\t\t ######## Board for %s in slot %4d : %s  %-26s  hwType %3d  :: rev %-4s  var %3d / %3d : cumulative resource %4d num Vectors = %d\n",
                                     this->GetResourceTypeName(), 	slotNum,
                                     slotBdInfo.PartNumber.c_str(), 	currBdInfo.BoardName.c_str(),	slotBdInfo.HardwareType,
                                     slotBdInfo.Revision.c_str(), 	slotBdInfo.MinVariation, 		slotBdInfo.MaxVariation,
                                     my_ResourceNum, 				pURM->GetNumDescriptorVectors( slotNum ) );
                        }
                        break;			//	the slot was processed so go on to the next slot
                    }
                }
            }
        }
    }
}

//------------------------------------------------------------------------------
void UTL_RESOURCE_DESCRIPTOR::Initialize( int the_res_type_id, int the_first_instance_id )
{
	static int debugging(0);
	char *env = getenv("LTXC_DEBUG_UTL_RESOURCE_EXEC");
	if ( env && ( ev_i_am_utlrt || IsUnitTest() ) ) {
		debugging=1;
	}
	my_ResourceType  = the_res_type_id;
	my_FirstResource = the_first_instance_id;

	if ( my_NumResourcesPerChannel < 1 )
		my_NumResourcesPerChannel = 1;	   // Just for protection
    
	// In case its GND or we are in unit test, mark all as available:
	if ((my_ResourceTypeName == "GND") || (my_ResourceTypeName == "CBIT") || (WithoutInventory() && !my_ResourceTypeName.empty())) {
		if (my_ResourceTypeName == "CBIT") {
			my_ResourceNum = 1024;
			my_NumResourcesPerChannel 	= 1;
			my_NumChannelsPerBoard 		= 1024;
		}
        else if (my_ResourceNum < 1) my_ResourceNum = 1;
        if (debugging) {
            fprintf( stderr, "     Init :  ResType %4d  FirstResNum %6d Num Res %5d :: my_ResourceTypeName %16s\n",
                     my_ResourceType, my_FirstResource, my_ResourceNum, my_ResourceTypeName.c_str());
        }
		if ( my_Instances != NULL ) delete [] my_Instances;
		my_Instances = new RESOURCE_DATA[ my_ResourceNum ];
		for ( int jj = 0; jj < my_ResourceNum; jj++) {
            my_Instances[jj].SetType (my_InitialLegacyResourceType, GetHardwareID(0));
            my_Instances[jj].SetSlotChan(0,jj+my_ChannelOffset);
            my_Instances[jj].SetInstanceName(*this, jj, (my_ResourceTypeName+"_"+std::to_string(jj+my_ChannelOffset)));
        }
        if (my_ResourceNum == 1) 
            resourceNameToInstance.emplace(my_ResourceTypeName, 0);
	}
	else {
        UTL_RESOURCE_MANAGER *pURM = UTL_RESOURCE_MANAGER::GetResourceManager();
        my_ResourceNum = 0;
        if (!NotSlotChannelName()) ProcessSlots(pURM, debugging);

		if (debugging) {
			fprintf( stderr, "\t\t ######## Instrument %-20s installed in %d slots with %3d channels per board and %3d resources per channel for a total of %4d resources\n",
                     this->GetResourceTypeName(), (int)installedSlots.numBits(), my_NumChannelsPerBoard, my_NumResourcesPerChannel, my_ResourceNum );
		}
		if ( my_ResourceNum < 1 )			//	some resources are not in slots or not installed
			my_ResourceNum = my_NumChannelsPerBoard * my_NumResourcesPerChannel;

		//	now we know how many instances to make
		//		- 	number of slots time number of channels per board plus the offset
		if ( my_Instances != NULL ) delete [] my_Instances;
		my_Instances = new RESOURCE_DATA[ my_ResourceNum ];

        if ( validPrefixes.size() > 0 )	{	//	need at least one valid prefix unless Resource naming used and then
            int inst = 0;
            for(auto sItr(installedSlots.begin()); !sItr.atEnd(); ++sItr) {
                int slot(*sItr);
                UTL_RESOURCE_BOARD_INFO slotBdInfo = pURM->GetBoardSlotInfo( slot );
                int numRsrcPerBoard(my_NumChannelsPerBoard * my_NumResourcesPerChannel);
                std::string slotName("Slot"+std::to_string(slot)+".");
                std::string chanName;
                for(int rsrc = 0; rsrc < numRsrcPerBoard; rsrc++, inst++ ) {
                    my_Instances[inst].SetType(my_InitialLegacyResourceType, slotBdInfo.HardwareType);
                    int chan = ((inst / my_NumResourcesPerChannel) % my_NumChannelsPerBoard);
                    my_Instances[inst].SetSlotChan(slot,chan+my_ChannelOffset);
                    chanName = slotName;
                    int	prefixNum =  inst / my_ResourceNum;
                    if (!validSuffixes.empty()) {		//	has a suffix so deal with it
                        int	suffixNum = inst % validSuffixes.size();
                        prefixNum =  (inst / validSuffixes.size()) % validPrefixes.size();
                        chanName+=validPrefixes[prefixNum]; // Suffix= "%s%d%s"
                        chanName+=std::to_string(chan + my_ChannelOffset);
                        chanName+=validSuffixes[suffixNum];
                    }
                    else {
                        chanName+=validPrefixes[prefixNum]; // Suffix= "%s%d"
                        chanName+=std::to_string(chan + my_ChannelOffset);
                    }
                    my_Instances[inst].SetInstanceName(*this, inst, chanName);

                    if ( debugging ) {
                        fprintf ( stderr, "\t\t ##### Setting up instance %5d of %5d  : slot %3d  channel %3d  :: legacy type %d  hwtype %2d  :: %5d  %-20s\n",
                                  inst, my_ResourceNum, slot, chan, my_Instances[ inst ].GetType(), my_Instances[ inst ].GetHardwareType(), 
                                  my_ResourceType, this->GetResourceTypeName() );
                    }
                }
            }
        }

		if (installedSlots.empty() && NotSlotChannelName() ) {
			for(int inst = 0; inst < my_NumChannelsPerBoard * my_NumResourcesPerChannel; inst++) {
				my_Instances[inst].SetType(my_InitialLegacyResourceType, GetHardwareID(0));
                int chan = ((inst / my_NumResourcesPerChannel) % my_NumChannelsPerBoard);
                my_Instances[inst].SetSlotChan(0,chan+my_ChannelOffset);
                my_Instances[inst].SetInstanceName(*this, inst, (my_ResourceTypeName+"_"+std::to_string(inst+my_ChannelOffset)));
				if (debugging) {
                    fprintf ( stderr, "\t\t ##### Setting up instance %5d of %5d  : channel %3d  :: legacy type %d  hwtype %2d  :: %5d  %-20s\n",
                              inst, my_ResourceNum, chan, my_Instances[ inst ].GetType(), my_Instances[ inst ].GetHardwareType(), my_ResourceType, this->GetResourceTypeName() );
				}
			}
            if (my_ResourceNum == 1) 
                resourceNameToInstance.emplace(my_ResourceTypeName, 0);
		}
	}
	if ( debugging ) {
		int		loops = my_ResourceNum;
		for ( int instance = 0;  instance < loops; instance++ ) {
			const	char *resName	= GetResourceNameFromInstance( instance );
			int		resNum 			= (resName != NULL ) ? GetResource( resName ) : -1;
			int 	hw_type 		= (resNum != -1 )    ? GetHardwareTypeFromInstance( GetInstance( resNum ) ) : -1;
			int		instNum			= GetInstance( resNum );
			int		resource		= GetResource( instNum );
			int		slot 			= 0;
			int		channel 		= 0;
			GetSlotAndChannel(instance + GetFirstResource(), slot, channel);
			fprintf ( stderr, "\t ##### GetResource %6d of %6d  name %-20s  :: resource %6d <%5d>  instance %4d :: hardware type %3d  :: instrument %-20s\n",
                      instance + 1, my_ResourceNum, resName, resNum, resource, instNum, hw_type, this->GetResourceTypeName() );
			fprintf(stderr, "\t\t       GetSlotAndChannel :  slot %3d  channel %4d\n", slot, channel);
		}
		fprintf( stdout, "\n" );
    }
}

//------------------------------------------------------------------------------
void UTL_RESOURCE_DESCRIPTOR::PerSegmentInitialize( int the_res_type_id, int the_first_instance_id )
{
    UTL_RESOURCE_DESCRIPTOR::Initialize(the_res_type_id, the_first_instance_id);
    TrimToSegment();
}

void UTL_RESOURCE_DESCRIPTOR::TrimToSegment()
{
    using namespace LTXC;
    Core::TesterBus::InstanceTable &instTbl(Core::TesterBus::InstanceTable::Reference());
    if (!instTbl.isActive()) return;

    Core::Resource instanceRsrcs(Core::TesterBus::CurrInstanceResources); // Setup by TesterBus/Instrument config.
    // Walk instance table and count how may resources we actually need.
    std::map<int,int> translateTbl; // tbl[oldInstance#] == newInstance#
    int numActResources(0);
    for(int i(0); i < my_ResourceNum; ++i) {
        Core::Resource rsrc(my_Instances[i].GetInstanceName());
        if (instanceRsrcs.hasIntersect(rsrc)) // This Rsrc is active, save new instance #
            translateTbl[i] = numActResources++; // Only count resources that map to a real / configured HW resource.
    }
        
    if (numActResources < my_ResourceNum) {
        RESOURCE_DATA *origTbl(my_Instances);
        my_Instances = new RESOURCE_DATA[numActResources];

        for(auto const &iPair : translateTbl) // Copy data into new table.
            my_Instances[iPair.second] = origTbl[iPair.first];

        // Trim resourceName lookup table.
        for(auto nameItr=resourceNameToInstance.begin(); nameItr != resourceNameToInstance.end(); ) {
            auto tItr(translateTbl.find(nameItr->second));
            if(tItr == translateTbl.end()) // Entry does not exist, erase it.
                nameItr = resourceNameToInstance.erase(nameItr);
            else {
                nameItr->second = tItr->second; // Point entry to new instance#
                ++nameItr;
            }
        }
        delete[] origTbl;
        my_ResourceNum = numActResources;
    }
}

//------------------------------------------------------------------------------
void UTL_RESOURCE_DESCRIPTOR::insertAt( int the_index, HARDWARE_TYPE_DATA *the_data )
{
    if( the_data == NULL ) return;

    if( ( my_AssociatedHardwareTypes != NULL ) && ( the_index < my_HWTypeAllocateSize ) ) {
        my_AssociatedHardwareTypes[the_index] = the_data;
        if( the_index >= my_HWTypeNum ) my_HWTypeNum = the_index + 1;
        return;
    }

    my_HWTypeAllocateSize += 10;

    HARDWARE_TYPE_DATA** hw_type_array = new HARDWARE_TYPE_DATA* [my_HWTypeAllocateSize];
    int ii = 0;
    for( ; ii < my_HWTypeNum; ii++ ) {
        hw_type_array[ii]              = my_AssociatedHardwareTypes[ii];
        my_AssociatedHardwareTypes[ii] = NULL;
    }
    for( ; ii < my_HWTypeAllocateSize; ii++ )
        hw_type_array[ii] = NULL;
    hw_type_array[the_index] = the_data;

    if( my_AssociatedHardwareTypes ) delete [] my_AssociatedHardwareTypes;

    my_AssociatedHardwareTypes = hw_type_array;
    my_HWTypeNum               = the_index + 1;
}

//------------------------------------------------------------------------------
// checks if the HW type ID is registered with the Resource Manager and
// stores it along with the HW type IU name in the AssociatedHardwareTypes
// array.  Should fault if ther HW type has not been registered yet.
void UTL_RESOURCE_DESCRIPTOR::AddHardwareType(const int hw_type_id, const UTL_RESOURCE_BOARD_INFO &boardInfo, UTL_RESOURCE_MANAGER* mgr)
{
    if (!mgr) mgr = UTL_RESOURCE_MANAGER::instance();
    if (( hw_type_id < 0 ) && ( mgr->GetHardwareTypeNum() <= hw_type_id )) {
        char temp[100] = "";
        sprintf( temp, "ID(%d) Board Name(%s)", hw_type_id, boardInfo.BoardName.c_str() );
        tr_error_handler( ERR_CONTINUE, SYSTEM_CONFIG, TR, "ERROR_2_STR", 0,
                          __FILE__, __LINE__, temp, " hardware type "
                          "has not been registered.  Unable to add to the "
                          "descriptor." );
        return;
    }

    HARDWARE_TYPE_DATA* hw_type_data = new HARDWARE_TYPE_DATA( hw_type_id, boardInfo );
    insertAt( my_HWTypeNum, hw_type_data );
    if (mgr->IsPinless(hw_type_id)) {
        my_IsPinless = true;
    }
}

// --------------------------------------------------------------------
// Indicates if another instrument is compatible with this one
//
//	to be compatible the instruments must have the same prefixes and suffixes
//
bool UTL_RESOURCE_DESCRIPTOR::IsCompatible(const UTL_RESOURCE_DESCRIPTOR *rhs) const {
    bool compatible = false;
    if (rhs != NULL ) {
        std::vector< std:: string > myPrefixes 	  = GetPrefixes();
        std::vector< std:: string > mySuffixes 	  = GetSuffixes();
        std::vector< std:: string > otherPrefixes = rhs->GetPrefixes();
        std::vector< std:: string > otherSuffixes = rhs->GetSuffixes();

        //	check first the number of prefixes and
        //	if these numbers do not match then right away not compatible
        //
        if (myPrefixes.size() == otherPrefixes.size()) {
            compatible = true;					//	so far anyway
            for( unsigned idx = 0; idx < myPrefixes.size(); idx++ ) {
                if ( myPrefixes[ idx ].compare( otherPrefixes[ idx ] ) != 0 ) {
                    compatible = false;		//	mismatch in prefixes
                    break;
                }
            }
            if ( compatible ) { 				//	if no mismatch so far....
                int smallSize = (mySuffixes.size() < otherSuffixes.size()) ? mySuffixes.size() : otherSuffixes.size();
                for( int idx = 0; idx < smallSize; idx++ ) {
                    if(mySuffixes[idx].size() > otherSuffixes[idx].size()) {
                        std::string tmpSuffix = otherSuffixes[idx];
                        otherSuffixes[idx] = mySuffixes[idx];
                        mySuffixes[idx] = tmpSuffix;
                    }
						
                    if(otherSuffixes[idx].find(mySuffixes[idx]) == std::string::npos) {
                        compatible = false;		//	mismatch in suffixes
                        break;
                    }
                }
            }
        }
    }
    return compatible;
}

//------------------------------------------------------------------------------
// Return the ID of a resource for a given instance.  UTL_NULL_RESOURCE
// is returned when unsuccessful.  The actual availability of resources
// isn't taken into account.
int UTL_RESOURCE_DESCRIPTOR::GetResource( int the_instance ) const
{
    if(IsValidInstance(the_instance))
        return( my_FirstResource + the_instance );

    return	UTL_UNAVAILABLE_RESOURCE_INSTANCE;		//	found the descriptor but instance was not found
}

//------------------------------------------------------------------------------
namespace {
    const char* matchRef(const char *cptr, const char *rptr) {
        char c;
        while(((c = *rptr++) != 0) && (c == *cptr++));
        if (c != 0) return 0; // Did not match reference string.
        return cptr; // Return pointer to next char.
    }
    int extractSlotNum(const char *cptr, const char **nptr) {
        // See if slot based prefix to determine if it is a Null or Unavailable Rsrc.
        cptr = matchRef(cptr, "Slot");
        char c(0);
        int slot(0);
        if (cptr != 0) {
            while(isdigit(c = *cptr++)) { // Extract slot, including leading zero's.
                slot *= 10;
                slot += c - '0';
            }
        }
        if (c != '.') {
            *nptr = 0;
            return -1;
        }
        *nptr = cptr;
        return slot;
    }
}

int UTL_RESOURCE_DESCRIPTOR::GetResource( const std::string  &the_res_name ) const
{
    if (the_res_name.empty()) {
        return UTL_NULL_RESOURCE;
    }

    auto rItr(resourceNameToInstance.find(the_res_name));
    if (rItr != resourceNameToInstance.end()) // Do fast name lookup first.
        return GetResource( rItr->second );

    // See if slot based prefix to determine if it is a Null or Unavailable Rsrc.
    const char *chanStr;
    int slot = extractSlotNum(the_res_name.c_str(), &chanStr);
    if (slot < 0) { // Not a slot based name, check for ResourceTypeName match.
        const char *cptr(matchRef(the_res_name.c_str(), my_ResourceTypeName.c_str()));
        if (cptr != 0) {
            if (my_ResourceNum < 2) return GetFirstResource(); // Only one of these so digit is ignored.
            if ('_' == *cptr++) { // Check for digit offset.
                int inst = 0;
                char c;
                while(isdigit(c = *cptr++)) {  // Extract instance num, including leading 0's.
                    inst *= 10;
                    inst += c - '0';
                }
                return GetResource(inst - my_ChannelOffset);
            }
        }
        return UTL_UNAVAILABLE_RESOURCE_INSTANCE;  // No type match
    }

    if (!installedSlots[slot]) // This slot does not belong to this resource descriptor
        return UTL_UNAVAILABLE_RESOURCE_INSTANCE;

    // Build trimmed name with no leading zeros
    std::string trimName("Slot");
    trimName += std::to_string(slot); // Add slot to trimName
    trimName += '.';

    char c;
    int chanNum =  0;
    const char *cptr(chanStr);
    while(!isdigit(c = *cptr++) && (c != 0))
        trimName += c; // Accum prefix into trimName

    if (c == 0) // No digit in chanString is bad syntax.
        return UTL_NULL_RESOURCE;        

    while(isdigit(c)) { // Extract chanNum including leading zero's.
        chanNum *= 10;
        chanNum += c - '0';
        c = *cptr++;
    }
    trimName += std::to_string(chanNum); // Add chanNum to trimName (no leading zeros)
    
    while(c != 0) { // Accum suffix into trimName
        trimName += c;
        c = *cptr++;
    }
    rItr = resourceNameToInstance.find(trimName); // Do lookup with trimmed name.
    if (rItr != resourceNameToInstance.end())
        return GetResource( rItr->second );

    return UTL_NULL_RESOURCE; // Matching slot without full string match is Null Resource.
}

//------------------------------------------------------------------------------
int UTL_RESOURCE_DESCRIPTOR::GetSlaveResource( int the_master_res, int ) const
{
    int instance = GetInstance( the_master_res );
    if (instance == UTL_INVALID_RESOURCE_INSTANCE ||
        instance < 0 || instance >= my_ResourceNum)
        return UTL_NULL_RESOURCE;
    return the_master_res;
}

int UTL_RESOURCE_DESCRIPTOR::GetMasterResource( int the_slave_res ) const
{
    int instance = GetInstance( the_slave_res );
    if (instance == UTL_INVALID_RESOURCE_INSTANCE ||
        instance < 0 || instance >= my_ResourceNum )
        return UTL_NULL_RESOURCE;
    return the_slave_res;
}

//------------------------------------------------------------------------------
const char *UTL_RESOURCE_DESCRIPTOR::GetResourceName( int the_resource ) const
{
    return GetResourceNameFromInstance( GetInstance( the_resource ) );
}

//------------------------------------------------------------------------------
const char *UTL_RESOURCE_DESCRIPTOR::GetResourceNameFromInstance( int the_instance ) const
{
    if(( 0 <= the_instance ) && ( the_instance < my_ResourceNum ))
        return my_Instances[the_instance].GetInstanceName();

    return "";
}

//------------------------------------------------------------------------------
void UTL_RESOURCE_DESCRIPTOR::SetPrefixes(std::vector<std::string> const &prefixes)
{
    validPrefixes = prefixes;
    for(auto &pre : validPrefixes) 
        if (pre.back() != '_') // needs to end in '_'
            pre += '_';
}

void UTL_RESOURCE_DESCRIPTOR::SetSuffixes(std::vector<std::string> const &suffixes)
{
    validSuffixes = suffixes;
    for(auto &suf : validSuffixes)
        if (suf[0] != '_') // needs to start with '_'
            suf = "_" + suf;
}

//------------------------------------------------------------------------------
void UTL_RESOURCE_DESCRIPTOR::SetPrefix(std::string const &prefix)
{
    std::vector< std::string > prefixVector;
    if (!prefix.empty()) 
        prefixVector.push_back(prefix);

    SetPrefixes(prefixVector);
}

void UTL_RESOURCE_DESCRIPTOR::SetSuffix(std::string const &suffix)
{
    std::vector< std::string > suffixVector;
    if (!suffix.empty())
        suffixVector.push_back(suffix);

    SetSuffixes(suffixVector);
}

//------------------------------------------------------------------------------
bool UTL_RESOURCE_DESCRIPTOR::HasPrefix(std::string prefix) const
{
    if (prefix.back() != '_' ) prefix += "_";
    for(auto const &itm : validPrefixes)
        if (itm == prefix) return true;
    return	false;
}

//------------------------------------------------------------------------------
// Return the instance for a given resource ID.
// UTL_INVALID_RESOURCE_INSTANCE(-1) will be returned if unsuccessful.
int UTL_RESOURCE_DESCRIPTOR::GetInstance( int the_resource ) const
{
    int instance = the_resource - my_FirstResource; // base 0
    return IsValidInstance(instance) ? instance : UTL_INVALID_RESOURCE_INSTANCE;
}

//------------------------------------------------------------------------------
// Returns the instance for a given resource ID adjusted for the adapter channel offset.
// UTL_INVALID_RESOURCE_INSTANCE(-1) is returned if unsuccessful.
int UTL_RESOURCE_DESCRIPTOR::GetAdapterInstance( int the_resource ) const
{
    return (GetInstance( the_resource ) + GetChannelOffset());
}

//------------------------------------------------------------------------------
evC_PinResourceType UTL_RESOURCE_DESCRIPTOR::GetLegacyResourceType( int the_resource ) const
{
    int instance = GetInstance( the_resource );
    if(( 0 <= instance ) && ( instance < my_ResourceNum + my_ChannelOffset ))
        return my_Instances[instance].GetType();
    return EVc_NoPinResource;
}

evC_PinResourceType UTL_RESOURCE_DESCRIPTOR::GetLegacyResourceTypeFromInstance( int the_instance ) const
{
    if(( 0 <= the_instance ) && ( the_instance < my_ResourceNum + my_ChannelOffset ))
        return my_Instances[the_instance].GetType();
    return EVc_NoPinResource;
}

//------------------------------------------------------------------------------
int UTL_RESOURCE_DESCRIPTOR::GetHardwareID(int the_index) const
{
    return IsValidHwTypeNum(the_index)
        ? my_AssociatedHardwareTypes[the_index]->GetID()
        : UTL_INVALID_HARDWARE_TYPE;
}

const UTL_RESOURCE_BOARD_INFO &UTL_RESOURCE_DESCRIPTOR::GetHardwareBoardInfo(int the_index) const 
{
    if (IsValidHwTypeNum(the_index))
        return my_AssociatedHardwareTypes[the_index]->GetBoardInfo();
        
    static UTL_RESOURCE_BOARD_INFO emptyBoardInfo;
    return emptyBoardInfo;
}

//------------------------------------------------------------------------------
// return the board slot and the channel for the given resource ID,
// UTL_INVALID_BOARD_SLOT and UTL_INVALID_BOARD_CHANNEL should be returned
// if unsuccessful
void UTL_RESOURCE_DESCRIPTOR::GetSlotAndChannel( int the_resource,
                                                 int& the_slot,
                                                 int& the_channel ) const
{
    int instance = the_resource - GetFirstResource();
    if (( 0 <= instance ) && ( instance < my_ResourceNum )) {
        auto &idat(my_Instances[instance]);
        the_slot    = idat.GetSlot();
        the_channel = idat.GetChannel();
    }
    else {
        the_slot=0;
        the_channel = GetChannelOffset();
    }
}

//------------------------------------------------------------------------------
// return the board slot and the channel for the given resource ID,
// UTL_INVALID_BOARD_SLOT and UTL_INVALID_BOARD_CHANNEL should be returned
// if unsuccessful
// It behaves the same as GetSlotAndChannel() for instruments where
// my_NotSlotChannelName is false.  When my_NotSlotChannelName is true,
// slot number is calculated differently.  This is intended for
// instruments like SDU, where there are multiple "one of" resources like
// utility power supplies.
void UTL_RESOURCE_DESCRIPTOR::GetSlotAndAdapterChannel( int the_resource,
                                                        int& the_slot,
                                                        int& the_channel ) const
{
    if (my_NotSlotChannelName) {
        int instance = the_resource - GetFirstResource();
		the_slot = instance / my_NumChannelsPerBoard;
        the_channel = ((instance / my_NumResourcesPerChannel) % my_NumChannelsPerBoard);
        the_channel += GetChannelOffset();
    }
    else //	resources using slot/channel syntax
        GetSlotAndChannel(the_resource, the_slot, the_channel);

#if 0
    printf( "\t\t\t ########  Resource Type : %-20s :: GetSlotAndChannel resource %6d:  slot %3d   channel %4d  :: instance %4d<%d>  : CPB %4d RPC %2d SPC %3d\n", 
            GetResourceTypeName(), the_resource, the_slot, the_channel, instance, GetChannelOffset(), 
            my_NumChannelsPerBoard, my_NumResourcesPerChannel, GetSlotsPerCage()  );
#endif
}

//------------------------------------------------------------------------------
int UTL_RESOURCE_DESCRIPTOR::GetSlotsPerCage( void ) const
{
    return UTL_RESOURCE_MANAGER::instance()->GetSlotsPerCage();
}

//------------------------------------------------------------------------------
void UTL_RESOURCE_DESCRIPTOR::SetMaxSite( int max_site )
{
    my_MaxSite = max_site;
}

//------------------------------------------------------------------------------
// obtains the HW type for the given resource specified by ID.
// UTL_INVALID_HARDWARE_TYPE will be return if HW type is unknown.
int UTL_RESOURCE_DESCRIPTOR::GetHardwareType( int the_resource ) const
{
    return GetHardwareTypeFromInstance( GetInstance( the_resource ));
}

int UTL_RESOURCE_DESCRIPTOR::GetHardwareTypeFromInstance( int the_instance ) const
{
    if(( 0 <= the_instance ) && ( the_instance < my_ResourceNum ))
        return my_Instances[the_instance].GetHardwareType();
    return UTL_INVALID_HARDWARE_TYPE;
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
bool UTL_RESOURCE_DESCRIPTOR::SupportPinType(int, UTL::PINTYPE_TYPE pin_type) const
{
  if (pin_type < 0 || pin_type >= UTL::PINTYPE_MAX_TYPE)
    return false;
  return supportedPinTypes[pin_type];
}

void UTL_RESOURCE_DESCRIPTOR::setSupportedPinType(UTL::PINTYPE_TYPE supportedPinType)
{
  if (supportedPinType >= 0 && supportedPinType < UTL::PINTYPE_MAX_TYPE)
    supportedPinTypes[supportedPinType] = true;
}

//------------------------------------------------------------------------------
void UTL_RESOURCE_DESCRIPTOR::DebugDump( FILE* the_file,
                                         unsigned int the_indent ) const
{
}

//------------------------------------------------------------------------------
std::string UTL_RESOURCE_DESCRIPTOR::LineDebug( unsigned int the_indent ) const
{
    static std::string buffer;
    char buff[8192];

    sprintf(buff, "Name(%s)\tNum(%d)\tID(%d)"
            "\tFirst(%d)\tOffset(%d)\tLegType(%d)\tBaseline(%d)"
            "\tHardwareTypeNum(%d)\n",
            GetResourceTypeName(), GetResourceNum(), GetResourceType(),
            GetFirstResource(), GetChannelOffset(),
            (int)my_InitialLegacyResourceType, GetBaseline(),
            GetAssociatedHardwareTypeNum() );
    std::string indent3( the_indent + 3, ' ' );
    strcat(buff, indent3.c_str());
    int num = GetResourceNum() + GetChannelOffset();
    buffer = buff;
    for( int ii = 0; ii < num; ii++ ) {
        sprintf(buff, "[%d %d]", my_Instances[ii].GetType(),
                my_Instances[ii].GetHardwareType() );
        if(( ii + 1 ) % 20 == 0 ) {
            strcat(buff, "\n");
            strcat(buff, indent3.c_str());
        }
        buffer += buff;
    }

    num = GetAssociatedHardwareTypeNum();
    if( num > 0 ) {
        sprintf(buff, "\n%sAssociatedHardwareType ", indent3.c_str() );
        buffer += buff;
    }
    for( int ii = 0; ii < num; ii++ ) {
        sprintf(buff, "%d ", my_AssociatedHardwareTypes[ii]->GetID());
        if(( ii + 1 ) % 20 == 0 ) {
            strcat(buff, "\n");
            strcat(buff, indent3.c_str());
        }
        buffer += buff;
    }

    return buffer;
}

//==============================================================================
UTL_RESOURCE_DIGITAL_DESCRIPTOR::UTL_RESOURCE_DIGITAL_DESCRIPTOR(std::string const &the_type,
                                                                 int         the_num_channels,
                                                                 int         num_resources_per_channel,
                                                                 int         the_offset,
                                                                 evC_PinResourceType the_leg_type)
    : UTL_RESOURCE_DESCRIPTOR(the_type, the_num_channels, num_resources_per_channel, 
                              the_offset, the_leg_type, UTL::PINTYPE_DIGITAL_PIN, false )
{
    setSupportedPinType(UTL::PINTYPE_VI_PIN);
}

int UTL_RESOURCE_DIGITAL_DESCRIPTOR::GetMasterResource( int the_slave_res ) const
{
    int instance = the_slave_res;
    if (instance == UTL_INVALID_RESOURCE_INSTANCE) return EV_NULL_RESOURCE;
    if ( the_slave_res >= 64 && the_slave_res < 512 ) {
        // need to consider if it is a HS pin
        UTL_RESOURCE_MANAGER * mgr = UTL_RESOURCE_MANAGER::instance();
		int hw_type = GetHardwareType( the_slave_res );
		int hs_type = mgr->GetHardwareType( "FXHS" );
		if ( ( hs_type != UTL_INVALID_HARDWARE_TYPE ) && ( hw_type == hs_type ) ) {
			return mgr->GetMasterResource( the_slave_res, mgr->GetResourceType( "HS" ) );
		}
    }
    return ev_TesterResource( the_slave_res );
}

//==============================================================================
UTL_RESOURCE_ANALOG_DESCRIPTOR::UTL_RESOURCE_ANALOG_DESCRIPTOR(std::string const &the_type,
                                                               int         the_num_channels,
                                                               int         num_resources_per_channel,
                                                               int         the_offset,
                                                               evC_PinResourceType the_leg_type,
                                                               UTL::PINTYPE_TYPE supportedPinType)
    : UTL_RESOURCE_DESCRIPTOR(the_type, the_num_channels, num_resources_per_channel, 
                              the_offset, the_leg_type, supportedPinType, false )
{
}

//==============================================================================
// Resource Descriptor for MULTIWAVE on Diamond
// A resource must be identified for each DUT terminal connected to the
// instrument. This resource descriptor will have separate channel IDs for
// the positive and negative (high/low) terminals of the AWG/DIG channel for that reason.
UTL_RESOURCE_DSP_DESCRIPTOR::UTL_RESOURCE_DSP_DESCRIPTOR(std::string const &resource_type_name, 
                                                         int num_channels_per_board,
                                                         int num_resources_per_channel,
                                                         int instance_offset,
                                                         evC_PinResourceType legacy_resource_type ) :
    UTL_RESOURCE_DESCRIPTOR(resource_type_name, num_channels_per_board, num_resources_per_channel, 
                            instance_offset, legacy_resource_type, UTL::PINTYPE_DSP_PIN )
{
}

// Returns true if offseted instance is on the second side (i.e. on negative side for MULTIWAVE on Diamond)
bool UTL_RESOURCE_DSP_DESCRIPTOR::isSecondSide(int instance) const
{
    return ( instance % 2 );
}

//------------------------------------------------------------------------------
