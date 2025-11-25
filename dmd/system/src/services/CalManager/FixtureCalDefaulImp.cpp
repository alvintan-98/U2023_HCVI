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

#include "FixtureCalDefaultImp.h"

//-------------------------------------------------------------
using namespace std;
using namespace CSC::DMD::CalManager;

/**************************************************************
 *
 *
 */
FixtureCalDefaultImp::FixtureCalDefaultImp ( )
{
}

/**************************************************************
 *
 *
 */
FixtureCalDefaultImp::~FixtureCalDefaultImp ( )
{
}

/**************************************************************
 *
 *
 */
void
FixtureCalDefaultImp::getSerialNumber ( string& serialNumber )
{
}

/**************************************************************
 *
 *
 */
void
FixtureCalDefaultImp::getAllCalSignalNames ( std::vector<std::string>& signalNames )
{
}

/**************************************************************
 *
 *
 */
double 
FixtureCalDefaultImp::getCalValue ( const std::string& signalName,
				    int siteNumber )
{
    return 0;
}

/**************************************************************
 *
 *
 */
double FixtureCalDefaultImp::getCalValue(unsigned int slot, unsigned int channel)
{
    return 0;
}

/**************************************************************
 *
 *
 */
double 
FixtureCalDefaultImp::getResistanceValue (const std::string& signalName, 
					  int                siteNumber )
{
    return 0;
}

/**************************************************************
 *
 *
 */
double FixtureCalDefaultImp::getResistanceValue(unsigned int slot, unsigned int channelNumber)
{
    return 0;
}

/**************************************************************
 *
 *
 */
void
FixtureCalDefaultImp:: getAllResistanceSignalNames ( std::vector<std::string>& signalNames )
{
}

/**************************************************************
 *
 *
 */
void
FixtureCalDefaultImp::getAllCalChannels ( std::vector<ChannelID>& channelIds )
{
}

/**************************************************************
 *
 *
 */
void
FixtureCalDefaultImp::getAllResistanceChannels ( std::vector<ChannelID>& channelIds )
{
}

