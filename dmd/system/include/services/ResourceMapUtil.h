#pragma once

#include <vector>
#include <map>
#include "CSCBasicTypes.h"

class SlotChannel {
 public:
    SlotChannel(unsigned int slot, int channel)
	: m_slot(slot), m_channel(channel) { }

    SlotChannel(const SlotChannel& rhs)
	: m_slot(rhs.m_slot), m_channel(rhs.m_channel) { }

    unsigned int slot() const { return m_slot; }
    unsigned int channelNum ( ) const { return m_channel; }

 private:
    unsigned int m_slot;
    unsigned int m_channel;
};

typedef std::vector<SlotChannel>                   SlotChannelList;
typedef std::vector<csc::Channel>                  VectorOfChannels;
typedef std::map<unsigned int, VectorOfChannels>   SlotChannelsMap;

class ResourceMapUtil {
 public:

    static bool getFirstSiteChanBySig(csc::SignalID sigID,  
				      int           &brdIndex, 
				      csc::Channel  &chanNum,
				      bool          encodeBrdIndex);

    static void getAsigGroupChannelsForAsite ( csc::SignalID          sigGroupID,
					       int                    siteNum, 
					       SlotChannelList& siteChannels );

    static void getChannelsOfSigGroupfromResMap ( csc::SignalID          sigGroupID,
						  SlotChannelsMap& slotChannelsMap );

    static void getChannelsOfSigGroupOnAnInstrument ( csc::SignalID sigGroupID,
						      csc::ResID resID, 
						      VectorOfChannels& chnlsVectors );

    static void getChannelsOfGroupOnAnInstrument ( csc::UINT32       grpID,
						   csc::ResID        resID, 
						   VectorOfChannels& chnlsVectors );

    static csc::UINT32 getResourceId ( csc::InstrumentTypeID instrumentType_ID, 
				csc::UINT32 slot);
};


