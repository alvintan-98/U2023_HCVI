////////////////////////////////////////////////////////////////////////////////
// LTX-Credence 2010, Todor Petrov
// This is support infrastructure for grouping channels in groups for parallel
// measurements, one per slot. Useful for VIs (X, DPIN96 PPMU) that share 
// one measurement circuit per board.
////////////////////////////////////////////////////////////////////////////////

#ifndef UTL_VIPMS
#define UTL_VIPMS

#include "dev/UTLProperty.h"

// The maximum number of supported channels per board:
#define UTL_VIPMS_MAX_CHANNEL_NUM_PER_BOARD 97	//+1 for 1 based

// The maximum number of supported slots:
#define UTL_VIPMS_MAX_SLOTS 129					//+1 for 1 based

struct UTL_VIPMS_CHANNEL_DATA
// This structure holds per channel data
{
    int 	Channel;	// The board channel
    int 	Instance;	// The channel instance in the resource descriptor
    int 	RefChannel;	// Ref channel of the same slot for differential measurements
    double* ResultPtr;	// The destination of the measurement result	
    
    void Set (int channel, int instance, int ref_channel, double *result_ptr)
    {Channel = channel; Instance = instance; 
     RefChannel = ref_channel; ResultPtr = result_ptr;}

    void Set (int channel, int instance, double *result_ptr)
    {Channel = channel; Instance = instance; ResultPtr = result_ptr;}
};

struct UTL_VIPMS_SLOT_DATA
// This structure holds per slot data
{
	int 					Slot;					// The board slot
	int						SerialChannelsCount;	// # of channels to serialize    										
	UTL_VIPMS_CHANNEL_DATA  SerialChannels[UTL_VIPMS_MAX_CHANNEL_NUM_PER_BOARD];
};

// The following functions group the pins by slots, assign the slot_data pointer
// to the created data structure and returns the size of it.
// -1 is returned if the ref pin slots to not match the pin slots.
// The M1D versions are for one value per channel and the M2D - for a 1D array
// per channel.
// Note that they do not account for redundant channels per slot. That's the job
// of the pin iterators (eventually!)
int UTL_VIPMSGroupChannels (const utl_IPinML& pins, 
							UTL_VIPMS_SLOT_DATA**& slot_array, UTL::FloatM1D& result,
							const UTL_PROPERTY_PINBASE_INDEXER &idxer = UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());
int UTL_VIPMSGroupChannels (const utl_IPinML& pins, const utl_IPinML& ref_pins,
							UTL_VIPMS_SLOT_DATA**& slot_array, UTL::FloatM1D& result,
							const UTL_PROPERTY_PINBASE_INDEXER &idxer = UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());
int UTL_VIPMSGroupChannels (const utl_IPinML& pins, 
							UTL_VIPMS_SLOT_DATA**& slot_array, UTL::FloatM2D& result,
							const UTL_PROPERTY_PINBASE_INDEXER &idxer = UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());
int UTL_VIPMSGroupChannels (const utl_IPinML& pins, const utl_IPinML& ref_pins,
							UTL_VIPMS_SLOT_DATA**& slot_array, UTL::FloatM2D& result,
							const UTL_PROPERTY_PINBASE_INDEXER &idxer = UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());
#endif
