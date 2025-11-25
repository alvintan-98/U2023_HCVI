//_____________________________________________________________________________
//
//  Copyright(c) Credence Systems Inc. , 2007
//
//  File ChannelBasedFixtureDataContainer.cpp
//
//  Version:        1.0
//
//
//_____________________________________________________________________________
//

#include <string>
#include <map>
#include <vector>
#include <iostream>
#include <sstream>

#include <iomanip>
#include <fstream>
#include "OutputImpl.h"
#include "CException.h"
#include "fstream"

#include "ChannelBasedFixtureCalContainer.h"


//-------------------------------------------------------------
using namespace std;
using namespace CSC::DMD::CalManager;


/**************************************************************
 *
 *
 */
ChannelBasedFixtureDataContainer::ChannelBasedFixtureDataContainer ( )
{
}

/**************************************************************
 *
 *
 */
ChannelBasedFixtureDataContainer::~ChannelBasedFixtureDataContainer( )
{
}

/**************************************************************
 *
 *
 */
bool ChannelBasedFixtureDataContainer::calDataHasChannel(unsigned int slot, unsigned int channel)
{
    return hasChannel(m_allChannelsCalValueList, slot, channel);
}

/**************************************************************
 *
 *
 */
bool ChannelBasedFixtureDataContainer::resistanceDataHasChannel(unsigned int slot, unsigned int channel)
{
    return hasChannel ( m_allChannelsResistanceValueList, slot, channel );
}

/**************************************************************
 *
 *
 */
bool
ChannelBasedFixtureDataContainer::hasChannel ( ChannelsDataList& channelsDataList,
					       unsigned int      slot,
					       unsigned int      channel)
{
    ChannelID channelId(slot, channel);

    return ( channelsDataList.find ( channelId ) != m_allChannelsCalValueList.end ( ) );
}

/**************************************************************
 *
 *
 */
void
ChannelBasedFixtureDataContainer::addOneChannelCal(unsigned int slot,
						     unsigned int channel,
						     double       argCalValue )
{
    ChannelID channelId(slot, channel);

    m_allChannelsCalValueList[ channelId ] = argCalValue*m_calValueTimeScale;
}

/**************************************************************
 *
 *
 */
void
ChannelBasedFixtureDataContainer:: addOneChannelResistance(unsigned int slot,
							     unsigned int channel,
							     double       xcalValue )
{
    ChannelID channelId(slot, channel);

    m_allChannelsResistanceValueList[ channelId ] = xcalValue;
}

/**************************************************************
 *
 *
 */
double ChannelBasedFixtureDataContainer:: calValue(unsigned int slot, unsigned int channel)
{
    double xCalValue = 0;

    if (calDataHasChannel(slot, channel)) {
	ChannelID channelId(slot, channel);
	xCalValue = m_allChannelsCalValueList[ channelId ];
    }

    return xCalValue;
}

/**************************************************************
 *
 *
 */
double ChannelBasedFixtureDataContainer::resistanceValue(unsigned int slot, unsigned int channel)
{
    double resValue = 0;

    if (resistanceDataHasChannel(slot, channel) ) {
	ChannelID channelId(slot, channel);
	resValue = m_allChannelsResistanceValueList[ channelId ];
    }

    return resValue;
}

/**************************************************************
 *
 *
 */
void
ChannelBasedFixtureDataContainer::getAllCalChannels ( std::vector<ChannelID>& channels )
{
    getAllChannels ( m_allChannelsCalValueList, channels );
}

/**************************************************************
 *
 *
 */
void
ChannelBasedFixtureDataContainer::getAllResistanceChannels ( std::vector<ChannelID>& channels )
{
    getAllChannels ( m_allChannelsResistanceValueList, channels );
}

/**************************************************************
 *
 *
 */
void
ChannelBasedFixtureDataContainer::getAllChannels ( const ChannelsDataList channelsDataList,
						   vector<ChannelID>&    channels )
{
    ChannelsDataList::const_iterator itor = channelsDataList.begin ( );
    for (; itor != channelsDataList.end ( ); ++itor ) {
	ChannelID channelId = itor->first ;
	channels.push_back ( channelId );
    }
}

/**************************************************************
 *
 *
 */
void
ChannelBasedFixtureDataContainer::displayData (  const ChannelsDataList& channelsDataList,
						 ostream&                oStream,
						 bool                    scaled,
						 double                  dataValueScale)
{
    ChannelsDataList::const_iterator itor = channelsDataList.begin ( );
    for (; itor != channelsDataList.end ( ); ++itor ) {
	oStream << itor->first << " :- " ;
	oStream <<  itor->second * ( scaled ? dataValueScale : 1 ) << endl;
    }
}

