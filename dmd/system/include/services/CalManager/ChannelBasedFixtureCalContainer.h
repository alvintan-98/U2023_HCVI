#pragma once
#ifndef __CHANNEL_BASED_FIXTURE_CAL_CONTAINER_H__
#define __CHANNEL_BASED_FIXTURE_CAL_CONTAINER_H__


#include "FixtureCalContainer.h"

namespace CSC {
    namespace DMD {
	namespace CalManager {

	    ///-------------------------------------------------------------------
	    //

	    typedef std::map<const ChannelID, double /* cal value*/> ChannelsDataList;

	    ///-------------------------------------------------------------------
	    //
	    class ChannelBasedFixtureDataContainer : public FixtureDataContainer {
	    public:
		ChannelBasedFixtureDataContainer ( );

		~ChannelBasedFixtureDataContainer( );

		bool calDataHasChannel(unsigned int slot, unsigned int channel);

		bool resistanceDataHasChannel(unsigned int slot, unsigned int channel);

		void addOneChannelCal(unsigned int slot, unsigned int channel, double calValue);

		void  addOneChannelResistance(unsigned int slot, unsigned int channel, double calValue);

		double calValue(unsigned int slot, unsigned int channel);
	    
		double resistanceValue(unsigned int slot, unsigned int channel);
	    
		void getAllCalChannels ( std::vector<ChannelID>& channels );

		void getAllResistanceChannels ( std::vector<ChannelID>& channels );

		void displayCal ( std::ostream& oStream,
				  bool          scaled  = true ) {
		    oStream << std::endl << "Timing Cal Data Start :-" << std::endl;
		    displayData ( m_allChannelsCalValueList, oStream, scaled,
				  m_calValueTimeScale ) ;
		    oStream << "Timing Cal Data End" << std::endl;
		    
		}

		void displayResistance ( std::ostream& oStream,
					 bool          scaled  = true ) {
		    oStream << std::endl << "Resisitence Cal Data Start:-" << std::endl;
		    displayData ( m_allChannelsResistanceValueList, oStream, scaled,
				  m_ResistanceValueScale ) ;
		    oStream << "Resisitence Cal Data End" << std::endl;
		}

	    private:

		void getAllChannels ( const ChannelsDataList   channelsDataList,
				      std::vector<ChannelID>& channels );
					
		bool hasChannel(ChannelsDataList &channelsDataList, unsigned int slot, unsigned int channel);

		void addOneChannelData ( ChannelsDataList& channelsDataList,
					 const ChannelID& channelId,
					 double            value,
					 double            valueScale);

		void displayData (  const ChannelsDataList& channelsDataList,
				    std::ostream&           oStream,
				    bool                    scaled,
				    double                  dataScale);


	    private:

		ChannelsDataList m_allChannelsCalValueList;

		ChannelsDataList m_allChannelsResistanceValueList;
	    };


	} // namespace CalManager
    } // namespace DMD
} // namespace CSC

#endif // CHANNEL_BASED_FIXTURE_CAL_CONTAINER_H__
