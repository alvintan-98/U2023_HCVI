//_____________________________________________________________________________
//
//  Copyright(c) Credence Systems Inc. , 2003
//
//  Version:        1.0
//
//  Date:           Sept 2005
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
#include "CErrorException.h"
#include "CWarningException.h"

#include "FixtureCalContainer.h"



//--------------------------------------------------------------
using namespace std;
using namespace CSC::DMD::CalManager;


/**************************************************************
 *
 *
 */
FixtureDataContainer::FixtureDataContainer( )
{
    // nano seconds
    m_calValueTimeScale = 1e-9;

    m_ResistanceValueScale = 1;

    m_numberOfWarningsDisplayed = 0;
    m_warningLineLength         = 0;

    if ( 0 != m_numberOfWarningsDisplayed ) {
	CSCOutputImpl::getInstance()->output(csc::Warning_T, "\n" );	  
    }    
}

FixtureDataContainer::~FixtureDataContainer( )
{

}

/**************************************************************
 *
 *
 */
void 
FixtureDataContainer::setCalValueTimeScale ( double calValueTimeScale )
{
    m_calValueTimeScale = calValueTimeScale;
}

/**************************************************************
 *
 *
 */
void 
FixtureDataContainer::setResistanceValueScale ( double calValueResScale )
{
    m_ResistanceValueScale = calValueResScale;
}


/**************************************************************
 *
 *
 */
bool
FixtureDataContainer::calDataHasSignal ( const std::string& signalName )
{
    return false;
}

/**************************************************************
 *
 *
 */
bool
FixtureDataContainer::calDataHasChannel(unsigned int slot, unsigned int channel)
{
    return false;
}

/**************************************************************
 *
 *
 */
bool
FixtureDataContainer::resistanceDataHasSignal ( const std::string& signalName )
{
    return false;
}

/**************************************************************
 *
 *
 */
bool
FixtureDataContainer::resistanceDataHasSignal(unsigned int slot, unsigned int channel)
{
    return false;
}

/**************************************************************
 *
 *
 */
void
FixtureDataContainer::addOneAsignalCal ( const std::string&                signalName,
					 const AsiagnalsPerSiteDataValues& aSigPerSiteCal )
{

}

/**************************************************************
 *
 *
 */
void
FixtureDataContainer::addOneChannelCal(unsigned int slot,
					 unsigned int channel,
					 double       xcalValue )
{

}

/**************************************************************
 *
 *
 */
void
FixtureDataContainer::addOneAsignalResistance ( const std::string&                signalName,
						const AsiagnalsPerSiteDataValues& aSigPerSiteRsistance )
{

}

/**************************************************************
 *
 *
 */
void FixtureDataContainer::addOneChannelResistance(unsigned int slot, unsigned int channel, double xcalValue)
{

}

/**************************************************************
 *
 *
 */
double
FixtureDataContainer::calValue ( const std::string& signalName, 
				 int                site )
{
    return 0;
}
	    
/**************************************************************
 *
 *
 */
double FixtureDataContainer::calValue(unsigned int slot, unsigned int channel)
{
    return 0;
}

/**************************************************************
 *
 *
 */
double
FixtureDataContainer::resistanceValue ( const std::string& signalName,
					int                site )
{
    return 0;
}

/**************************************************************
 *
 *
 */
double FixtureDataContainer::resistanceValue(unsigned int slot, unsigned int channel)
{
    return 0;
}

/**************************************************************
 *
 *
 */
void
FixtureDataContainer::getAllCalSignalNames ( std::vector<std::string>& signalNames )
{

}

/**************************************************************
 *
 *
 */
void
FixtureDataContainer::getAllResistanceSignalNames ( std::vector<std::string>& signalNames )
{

}

/**************************************************************
 *
 *
 */
void
FixtureDataContainer::getAllCalChannels ( std::vector<ChannelID>& channels )
{
}

/**************************************************************
 *
 *
 */
void
FixtureDataContainer::getAllResistanceChannels ( std::vector<ChannelID>& channels )
{
}

/**************************************************************
 *
 *
 */
ChannelID::ChannelID(unsigned int argSlot, unsigned int argPin)
{
    m_channelId =  (argSlot & 0xFFFF) << 16 | (argPin & 0xFFFF);
}

/**************************************************************
 *
 *
 */
ostream&
CSC::DMD::CalManager::operator<<( ostream& oStream, const ChannelID& chnlId )
{
    oStream << " Slot " << setw(2) << chnlId.slot( ) 
	    << "  Pin " << setw ( 2 ) << chnlId.pin( );
    return oStream;
}
