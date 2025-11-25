//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf_descriptor.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2017-10-05 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// local
#include "rf_descriptor.h"
#include "dev/UTLResourceManager.h"
#include "cosmlib/string_util/EnvAccess.h"

// c++
#include <string.h>

//----------------------------------------------------------------------------------------------			-------------------------------------------------------------------------------------------------------
// NAMESPACES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace RFS;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLASS METHODS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DESCRIPTOR::DESCRIPTOR()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
DESCRIPTOR::DESCRIPTOR(const char* name, int instances, int channels, int offset, evC_PinResourceType legacy_resource_type, bool * bricks) :
    UTL_RESOURCE_DESCRIPTOR(name, instances, channels, offset, legacy_resource_type, UTL::PINTYPE_RF_PIN),
	LIBRARY("RF_DEBUG_GENERATOR"),
	_bricks(bricks)
{
    SetPrefix("RF");
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DESCRIPTOR::GetIndirectTriggerFlag()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool DESCRIPTOR::GetIndirectTriggerFlag() const
{ 
    return true; 
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DESCRIPTOR::Initialize()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DESCRIPTOR::Initialize(int res_type_id, int first_instance_id)
{ 
	static int debugging(LTXC::Cosmos::EnvAccess::getInt("LTXC_DEBUG_UTL_RESOURCE_EXEC", 0));
	
	my_ResourceType  = res_type_id;
	my_FirstResource = first_instance_id;
	if ( my_NumResourcesPerChannel < 1 )
		my_NumResourcesPerChannel = 1;			//	just for protection

    UTL_RESOURCE_MANAGER *pURM = UTL_RESOURCE_MANAGER::GetResourceManager();
    ProcessSlots(pURM, debugging);
    if (debugging) {
        fprintf( stderr, "\t\t ######## Instrument %-20s installed in %d slots with %3d channels per board and %3d resources per channel for a total of %4d resources\n",
                 this->GetResourceTypeName(), (int)installedSlots.numBits(), my_NumChannelsPerBoard, my_NumResourcesPerChannel, my_ResourceNum );
    }
    //	now we know how many instances to make
    //		- 	number of slots time number of channels per board plus the offset
    if ( my_Instances != NULL ) delete [] my_Instances;
	if ( installedSlots.empty() )
		return; //	no RF found

	//	RF always wants two slots worth of board for 32 ports (instances)
	my_ResourceNum = 2 * my_NumChannelsPerBoard * my_NumResourcesPerChannel;
	my_Instances = new RESOURCE_DATA[ my_ResourceNum ];
    int idx(0), slot;
    int slotTbl[2] = { -1,-1 };
    for(auto sItr(installedSlots.begin()); (!sItr.atEnd() && (idx < 2)); ++sItr, ++idx)
        slotTbl[idx] = *sItr;

    if (_bricks) {
        if (!_bricks[0]) slotTbl[1] = slotTbl[0], slotTbl[0] = -1; // No odd brick. Move first slot to even position
        if (!_bricks[1]) slotTbl[1] = -1;  // No even brick. Remove even slot, it is testBrick3/4 if it was present.
    }
	for(int inst(0); inst < my_ResourceNum; ++inst)
        if ((slot = slotTbl[inst%2])>=0) {
            my_Instances[inst].SetType( my_InitialLegacyResourceType, pURM->GetBoardSlotInfo(slot).HardwareType);
            my_Instances[inst].SetSlotChan(slot,inst+my_ChannelOffset);
            std::string chanName("Slot");
            chanName+=std::to_string(slot);
            chanName+=".RF_";
            chanName+=std::to_string(inst + my_ChannelOffset);
            my_Instances[inst].SetInstanceName(*this, inst, chanName);

            int aslot(slotTbl[(inst%2)^1]); // Get other slot
            if (aslot >= 0) { // For RF if adj slot exist, add it as a possible nameMatch for the Instance lookup.
                chanName="Slot";
                chanName+=std::to_string(aslot);
                chanName+=".RF_";
                chanName+=std::to_string(inst + my_ChannelOffset);
                resourceNameToInstance.emplace(chanName,inst);
            }
            
            if (debugging) {
                fprintf ( stderr, "\t\t ##### Setting up RF instance %5d of %5d  : slot %3d  channel %3d  :: legacy type %d  hwtype %2d  :: %5d  %-20s\n",
                          inst, my_ResourceNum, slot, inst / 2, my_Instances[inst].GetType(), my_Instances[inst].GetHardwareType(), my_ResourceType, this->GetResourceTypeName());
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

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
