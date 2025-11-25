////////////////////////////////////////////////////////////////////////////////
// LTX-Credence 2010, Todor Petrov
// This is support infrastructure for grouping channels in groups for parallel
// measurements, one per slot. Useful for VIs (X, DPIN96 PPMU) that share 
// one measurement circuit per board.
////////////////////////////////////////////////////////////////////////////////

#include "UnisonDriver.h"
#include "UTLVIParallelMeasureSupport.h"
#include <utl_PinML.h>

using namespace LTXC;

namespace {

	class UTL_VIPMS_DATA_CONTAINER : public Core::HWContext::Memory {
		// This class contains the private (per thread) data the VIPMS functions collects.

		// Sparse array of slot data. We use this for fast access while populating the slot data.
		UTL_VIPMS_SLOT_DATA _sparseSlotDataArray[UTL_VIPMS_MAX_SLOTS];

		// Dense array of pointers to valid slot data. We return this to the caller.
		UTL_VIPMS_SLOT_DATA* _denseSlotDataArray[UTL_VIPMS_MAX_SLOTS];
    
		// The number of slots used:
		int _usedSlotsCount;

		UTL_VIPMS_DATA_CONTAINER(): _usedSlotsCount(0) {
		}

		~UTL_VIPMS_DATA_CONTAINER() {
		}

	public:
		// Initialize for a new job.
		static UTL_VIPMS_DATA_CONTAINER *Initialize()
		{
			static int uniqueMgr(0);
			Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

			UTL_VIPMS_DATA_CONTAINER *self(static_cast<UTL_VIPMS_DATA_CONTAINER*>(hwc.getContextMemory(&uniqueMgr)));
			if (!self) hwc.setContextMemory(&uniqueMgr, self = new UTL_VIPMS_DATA_CONTAINER);

			for (int i = 0; i < UTL_VIPMS_MAX_SLOTS; i++)
				self->_sparseSlotDataArray[i].Slot = -1; // mark unused
			self->_usedSlotsCount = 0;    

			return self;
		}

		// Return the dense array and it's size:
		int GetUsedSlots(UTL_VIPMS_SLOT_DATA**& slot_data) 
		{
			slot_data = _denseSlotDataArray;
			return _usedSlotsCount;
		}   
    
		// Add a channel for a non-differential measurement:
		void AddChannel (int slot, int channel, int instance, double *result_ptr)
		{
			UTL_VIPMS_SLOT_DATA &slot_data = _sparseSlotDataArray[slot];
			// Initialize the slot if not used yet and add it to the dense array:
			if (slot_data.Slot < 0) {
				slot_data.SerialChannelsCount = 0;
				slot_data.Slot = slot;
				_denseSlotDataArray[_usedSlotsCount++] = &slot_data;
			}
        
			// Add the channel data:
			slot_data.SerialChannels[slot_data.SerialChannelsCount++].
				Set (channel, instance, result_ptr);
		}
	
		// Add a channel for a differential measurement:
		void AddChannel (int slot, int channel, int instance, int ref_channel, double *result_ptr)
		{
			UTL_VIPMS_SLOT_DATA &slot_data = _sparseSlotDataArray[slot];
			// Initialize the slot if not used yet and add it to the dense array:
			if (slot_data.Slot < 0) {
				slot_data.SerialChannelsCount = 0;
				slot_data.Slot = slot;
				_denseSlotDataArray[_usedSlotsCount++] = &slot_data;
			}
        
			// Add the channel data:
			slot_data.SerialChannels[slot_data.SerialChannelsCount++].
				Set (channel, instance, ref_channel, result_ptr);
		}

	private: // Disallow copies of any kind.
		UTL_VIPMS_DATA_CONTAINER(const UTL_VIPMS_DATA_CONTAINER&);
		UTL_VIPMS_DATA_CONTAINER &operator=(const UTL_VIPMS_DATA_CONTAINER&);
	};
}

int UTL_VIPMSGroupChannels (const utl_IPinML& pins, 
							UTL_VIPMS_SLOT_DATA**& slot_array, FloatM1D& result,
							const UTL_PROPERTY_PINBASE_INDEXER &idxer)
// Groups the channels for one measure per slot, points slot_data to the
// result and returns the size of it.                            
// This is the non-differential single result per channel version.
{
    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter riter (result, piter);          

	UTL_VIPMS_DATA_CONTAINER *ourInfo(UTL_VIPMS_DATA_CONTAINER::Initialize());

    // Add the channels to the container:
	for (piter = pins.Begin(); !piter.End(); piter++)
        ourInfo->AddChannel ((*piter).GetBoardSlot(), 
        	(*piter).GetBoardChannel(), idxer.GetPinInstance( *piter ), &(*riter));

	return ourInfo->GetUsedSlots (slot_array);
}	
                            
int UTL_VIPMSGroupChannels (const utl_IPinML& pins, const utl_IPinML& ref_pins,
							UTL_VIPMS_SLOT_DATA**& slot_array, FloatM1D& result,
							const UTL_PROPERTY_PINBASE_INDEXER &idxer)
// Groups the channels for one measure per slot, points slot_data to the
// result and returns the size of it.                            
// This is the differential single result per channel version.
{
    utl_IPinMLIter piter;
	utl_IPinMLIter rpiter;
    utl_IRWFloatM1DIter riter (result, piter);          

	UTL_VIPMS_DATA_CONTAINER *ourInfo(UTL_VIPMS_DATA_CONTAINER::Initialize());

	for (piter = pins.Begin(), rpiter = ref_pins.Begin(); 
		!piter.End(); piter++, rpiter++)
    {
    	// Check if the slots match:    
		int slot 		= (*piter).GetBoardSlot();
		int ref_slot 	= (*rpiter).GetBoardSlot();
        if (slot != ref_slot) return -1;
        
        // Add the channel to the container:
        ourInfo->AddChannel (slot, (*piter).GetBoardChannel(), 
        		idxer.GetPinInstance( *piter ), (*rpiter).GetBoardChannel(), &(*riter));
    }        
	return ourInfo->GetUsedSlots (slot_array);
}	

int UTL_VIPMSGroupChannels (const utl_IPinML& pins, 
							UTL_VIPMS_SLOT_DATA**& slot_array, FloatM2D& result,
							const UTL_PROPERTY_PINBASE_INDEXER &idxer)
// Groups the channels for one measure per slot, points slot_data to the
// result and returns the size of it.                            
// This is the non-differential multiple results per channel version.
{
    utl_IPinMLIter piter;
	double *stptr, *spptr;
    int points = result.GetSize(1);
    
	UTL_VIPMS_DATA_CONTAINER *ourInfo(UTL_VIPMS_DATA_CONTAINER::Initialize());

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) 
    {
		// Get the pointers to the S2D result for the current site:
        FloatS2DRef data_ref = result[*siter];
    	UTL_SV_Helpers::GetPointers(data_ref, stptr, spptr);

	    // Add the channels to the container for the current site:
        for (piter = pins.Begin(*siter); !piter.End(); piter++)
        	ourInfo->AddChannel ((*piter).GetBoardSlot(), 
        		(*piter).GetBoardChannel(), idxer.GetPinInstance( *piter ),
                stptr + points * (*piter).GetPinIndex());
	}
	return ourInfo->GetUsedSlots (slot_array);
}	

int UTL_VIPMSGroupChannels (const utl_IPinML& pins, const utl_IPinML& ref_pins,
							UTL_VIPMS_SLOT_DATA**& slot_array, FloatM2D& result,
							const UTL_PROPERTY_PINBASE_INDEXER &idxer)
// Groups the channels for one measure per slot, points slot_data to the
// result and returns the size of it.                            
// This is the differential multiple results per channel version.
{
    utl_IPinMLIter piter;
	utl_IPinMLIter rpiter;
	double *stptr, *spptr;
    int points = result.GetSize(1);

	UTL_VIPMS_DATA_CONTAINER *ourInfo(UTL_VIPMS_DATA_CONTAINER::Initialize());

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) 
    {
		// Get the pointers to the S2D result for the current site:
        FloatS2DRef data_ref = result[*siter];
    	UTL_SV_Helpers::GetPointers(data_ref, stptr, spptr);

	    // Add the channels to the container for the current site:
		for (piter = pins.Begin(*siter), rpiter = ref_pins.Begin(*siter); 
			!piter.End(); piter++, rpiter++)
        {    
    		// Check if the slots match:    
			int slot 		= (*piter).GetBoardSlot();
			int ref_slot 	= (*rpiter).GetBoardSlot();
        	if (slot != ref_slot) return -1;
        
        	// Add the channel to the container:
        	ourInfo->AddChannel (slot, (*piter).GetBoardChannel(), 
        		idxer.GetPinInstance( *piter ), (*rpiter).GetBoardChannel(),
                stptr + points * (*piter).GetPinIndex());
        }        
    }        
	return ourInfo->GetUsedSlots (slot_array);
}	
