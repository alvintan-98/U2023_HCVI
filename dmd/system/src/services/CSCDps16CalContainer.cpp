
//
//**************************************************************
//
//  $Workfile:   CSCDps16CalContainer = r.h $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2005
//
//  Version:    1.0
//
//  Author:     Belayneh Zawde
//
//  Description:    
//
//
//--------------------------------------------------------------
//
#include <sys/time.h>
#include <unistd.h>

#include <stdlib.h>
#include <algorithm>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <cmath>

#include "OutputImpl.h"
#include "CInstrumentException.h"
#include "CSCDps16CalContainer.h"
#include "CSCTesterMode.h"

using namespace Dps16Cal;

static const char *strGmt = "GMT";

const std::string CSCDps16ImeasureCalContainer::rangeName[ dps16::numOfCurrentRanges ] = {
    "2A   ", "200mA", "2mA  ", "200uA"
};

const int CSCDps16ImeasureCalContainer::gainAddress [ dps16::numOfCurrentRanges ] = {
    Dps16Cal::softCal2AGainAdrs,  Dps16Cal::softCal200mAGainAdrs,
    Dps16Cal::softCal2mAGainAdrs, Dps16Cal::softCal200uAGainAdrs
};

const int CSCDps16ImeasureCalContainer::offsetAddress [ dps16::numOfCurrentRanges ] = { 
    Dps16Cal::softCal2AOffsetAdrs,  Dps16Cal::softCal200mAOffsetAdrs, 
    Dps16Cal::softCal2mAOffsetAdrs, Dps16Cal::softCal200uAOffsetAdrs
};

const int CSCDps16ImeasureCalContainer::boundaryAddress [ dps16::numOfCurrentRanges ] = { 
    Dps16Cal::softCal2ABoundaryAdrs,  Dps16Cal::softCal200mABoundaryAdrs, 
    Dps16Cal::softCal2mABoundaryAdrs, Dps16Cal::softCal200uABoundaryAdrs
};

const double CSCDps16ImeasureCalContainer::boundaryMax[ dps16::numOfCurrentRanges ] = {
    dps16::boundaryMax2A,  dps16::boundaryMax200mA,
    dps16::boundaryMax2mA, dps16::boundaryMax200uA
};

const double CSCDps16ImeasureCalContainer::offsetMax[ dps16::numOfCurrentRanges ] = {
    dps16::offsetMax_2A,  dps16::offsetMax_200mA,
    dps16::offsetMax_2mA, dps16::offsetMax_200uA
};

const double CSCDps16ImeasureCalContainer::gainMax[ dps16::numOfCurrentRanges ] = {
    dps16::gainMax_2A,  dps16::gainMax_200mA,
    dps16::gainMax_2mA, dps16::gainMax_200uA
};

const int CSCDps16ImeasureCalContainer::maxSegment[ dps16::numOfCurrentRanges ] = {
    dps16::numSegment_2A,      dps16::numSegment_200mA,
    dps16::numSegment_2mA,     dps16::numSegment_200uA 
};

std::map<dps16::MeasSourceCal, int> CSCDps16ImeasureCalContainer::m_measSrcCalToIndexMap;

static CSCDps16CalContainerInitalizer cscDps16Calinitalizer;

/*!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
 *
 *
 */
CSCDps16CalContainerInitalizer::CSCDps16CalContainerInitalizer ( )
{
    CSCDps16ImeasureCalContainer::startUpInit ( );
}

void CSCDps16ImeasureCalContainer::startUpInit ( )
{
    if ( m_measSrcCalToIndexMap.size ( ) == 0 ) {
	m_measSrcCalToIndexMap[ dps16::I_MEAS_2A_CAL ]    = 0;
	m_measSrcCalToIndexMap[ dps16::I_MEAS_200mA_CAL ] = 1;
	m_measSrcCalToIndexMap[ dps16::I_MEAS_2mA_CAL ]   = 2;
	m_measSrcCalToIndexMap[ dps16::I_MEAS_200uA_CAL ] = 3;
    }
}


/*********************************************************************
 *
 */
CSCDps16CalContainerBase::CSCDps16CalContainerBase ( )
{
    m_calDate.tm_mday = 0xFF; // anything negative indecate the time is not set
}

/*********************************************************************
 *
 */
void  CSCDps16CalContainerBase::setAddress ( int baseAddress )
{
    m_calDateAddressOffset = baseAddress;
}

/*********************************************************************
 *
 */
void CSCDps16CalContainerBase::print ( std::ostream&        oStream,
				       const std::string&   title, 
				       const CalValue&      cal,
				       bool                 printEpromValue ) 
{
    oStream << "\t" 
		   << std::left  << std::setw( 35 ) << title 
		   << std::right << std::setw( 10 ) << cal.value;

    if ( printEpromValue ) {
	oStream << std::showbase 
		       << std::hex   << std::setw ( 10 ) << cal.epromValue;
    }

    oStream << std::endl;

    oStream << std::noshowbase << std::dec ;

}

/*********************************************************************
 *
 */
void CSCDps16CalContainerBase::print ( std::ostream&  oStream,
				       double         calGain,
				       double         calOffset,
				       bool           printEndOfLine,
				       unsigned int   printInHexFlag )
{
    if ( printInHexFlag & PRINT_CAL_GAIN_IN_HEX) {
	oStream << std::showbase << std::hex   
		  << std::setw ( 15 ) << static_cast<int>(calGain)
		  << std::noshowbase << std::dec;
    } else {
	oStream << std::setw ( 15 ) << calGain ;
    }

    if ( printInHexFlag & PRINT_CAL_OFFSET_IN_HEX) {
	oStream << std::showbase << std::hex   
		  << std::setw ( 15 ) << static_cast<int>(calOffset)
		  << std::noshowbase << std::dec;
    } else {
	oStream << std::setw ( 15 ) << calOffset;
    }

    if ( printEndOfLine ) oStream << std::endl;
}

/*********************************************************************
 *
 */
void CSCDps16CalContainerBase::writeCalValues ( CSCDps16Eeprom& dpsEeprom )
{
    EpromAddressValueMap adrsValueMap;

    getEpromCalValuesAndAddress ( adrsValueMap );
  
    dpsEeprom.writeToEeprom ( adrsValueMap );
}


/*********************************************************************
 *
 */
csc::UINT32 CSCDps16CalContainerBase::gainToEpromValue ( double gain, double gainMax )
{
    csc::UINT32 epromGainVal = static_cast<csc::UINT32>( ( gain / gainMax ) * 0xffff );
    return  epromGainVal & 0xFFFF;
}

/*********************************************************************
 *
 */
double CSCDps16CalContainerBase::epromValueToGain ( csc::UINT32 epromGainVal, double gainMax ) 
{
    double gain = ( epromGainVal * gainMax ) / 0xffff;
    return gain;
}

/*********************************************************************
 *
 */
csc::UINT32 CSCDps16CalContainerBase::offsetToEpromValue ( double offset, double offsetMax )
{
    csc::UINT08 signBit = ( offset >= 0) ? 0x0 : 0x1;
    csc::UINT32 epromOffsetValue = static_cast<csc::UINT32>( abs ( offset / offsetMax ) * 0x7fff ) << 1;
    return (epromOffsetValue | signBit) & 0xFFFF;
}

/*********************************************************************
 *
 */
double CSCDps16CalContainerBase::epromValueToOffset ( csc::UINT32 epromOffsetValue, double offsetMax )
{
    double sign = ( epromOffsetValue & 1 ) ? -1 : 1;
    double offset = epromOffsetValue >> 1;
    offset = offset / 0x7fff;
    offset = offset * offsetMax;
    return offset * sign;
}

/*********************************************************************
 *
 */
void CSCDps16CalContainerBase::displayTime ( std::ostream&  oStream,
					     struct tm&     tmDate )
{
    std::string localTime;

    if ( tmDate.tm_mday >= 0 && tmDate.tm_mday  <= 31 
	 && tmDate.tm_sec  >= 0 && tmDate.tm_sec  <= 62
	 && tmDate.tm_min  >= 0 && tmDate.tm_min  <= 60
	 && tmDate.tm_hour >= 0 && tmDate.tm_hour <= 24
	 && tmDate.tm_mday >= 0 && tmDate.tm_mday <= 365
	 && tmDate.tm_mon  >= 0 && tmDate.tm_mon  <= 12 ) {

	time_t tt2 = timegm ( &tmDate );

    char tb[32];
	localTime = ctime_r ( &tt2, tb ) ;

	localTime.erase( localTime.size ( ) - 1 );

    }

    oStream << std::setw( 30 ) << localTime ;
}


/*********************************************************************
 *
 */
void CSCDps16CalContainerBase::getGmTime ( struct tm& tmDate )
{
    time_t      t;
    t = time ( &t );
    struct tm* gmTime = gmtime_r ( &t, &tmDate );

    // the c++ compiler creates a default assignment 
    // operator that is good enough.
    tmDate = *gmTime;
}

/*********************************************************************
 *
 */
void CSCDps16CalContainerBase::packTm ( const struct tm& t,
					std::vector<unsigned int>&  tmPacked )
{
    tmPacked.clear ( );

    unsigned int tmp;

    tmp = t.tm_sec  << 8 | t.tm_min  << 0;
    tmPacked.push_back ( tmp );

    tmp = t.tm_hour <<  8 | t.tm_mday  <<  0 ;
    tmPacked.push_back ( tmp );
    
    tmp = t.tm_mon << 12 | t.tm_year  <<  0 ;
    tmPacked.push_back ( tmp );

    tmp = t.tm_wday << 12 | t.tm_yday <<  1 ;
    tmPacked.push_back ( tmp );
}


/*********************************************************************
 *
 */
void CSCDps16CalContainerBase::getPackedCalDate ( EpromAddressValueMap& adrsValueMap ) const
{
    for ( size_t i = 0 ; i < m_packedCalTime.size ( ) ; ++i ) {
	adrsValueMap [ m_calDateAddressOffset + i ] = m_packedCalTime [ i ];
    }
}


/*********************************************************************
 *
 */
void CSCDps16CalContainerBase::unPackTm ( struct tm& t, 
					  const std::vector<unsigned int>& tmPacked ) 
{

    unsigned int tmp = tmPacked[ 0 ];
    t.tm_sec = (tmp >> 8 ) & 0xFF;
    t.tm_min = tmp & 0xFF;

    tmp = tmPacked [ 1 ];
    t.tm_hour = (tmp >> 8 ) & 0xFF;
    t.tm_mday = tmp & 0xFF;

    tmp = tmPacked [ 2 ];
    t.tm_mon = (tmp >> 12) & 0xF;
    t.tm_year = tmp & 0xFFF;

    tmp = tmPacked [ 3 ];
    t.tm_wday = (tmp >> 12 ) & 0xF;
    t.tm_yday = (tmp >>  1) & 0x7FF ;
    t.tm_isdst = tmp & 1 ;

    t.tm_gmtoff = 0;

    t.tm_zone = strGmt;

}

/*********************************************************************
 *
 */
void CSCDps16CalContainerBase::setCalDate ( )
{
    getGmTime ( m_calDate );
    packTm ( m_calDate,	m_packedCalTime );
}

/*********************************************************************
 *
 */
void CSCDps16CalContainerBase::setCalDateFromEprom (  const EpromValueList& epromCalData )
{
    m_packedCalTime.clear ( );

    for ( int i = 0 ; i < Dps16Cal::numOfWordsPerCalDate; ++i ) {
	m_packedCalTime.push_back ( epromCalData[ m_calDateAddressOffset + i ] );
    }

    unPackTm ( m_calDate, m_packedCalTime ) ;
}


/*!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
 *
 *
 */


/*********************************************************************
 *
 */
CSCDps16ImeasureCalContainer::CSCDps16ImeasureCalContainer (  int addressOffset )
{
    m_addressOffset = addressOffset;

    setAddress ( );
    setToDefault ( );
}

/*********************************************************************
 *
 */
void CSCDps16ImeasureCalContainer::setCalValuesFromEprom ( const EpromValueList& epromCalData ) 
{
    for ( int currentRange = 0; currentRange < dps16::numOfCurrentRanges; ++currentRange ) {
    
	CalValue *gainCal     = &m_gainCurrent[ currentRange ][0];
	CalValue *offsetCal   = &m_offsetCurrent[ currentRange ][0];
	CalValue *boundaryCal = &m_boundary_Current[ currentRange ][0];

	for (int segment = 0; segment < maxSegment[ currentRange ]; ++segment ) {

	    gainCal->epromValue = epromCalData[ gainCal->address ];
	    offsetCal->epromValue = epromCalData[ offsetCal->address ];
	    boundaryCal->epromValue = epromCalData[ boundaryCal->address ];

	    ++gainCal, ++offsetCal, ++boundaryCal;
	}
    }

    convertFromEpromValues ( );

    setCalDateFromEprom ( epromCalData );
}

void CSCDps16ImeasureCalContainer::setOneRangeCalValues ( dps16::MeasSourceCal measureCalCurrentRange,
							  const std::vector<double>& gain,
							  const std::vector<double>& offset,
							  const std::vector<double>& boundary )
{
    int currentRangeIndex = currentRangeToCurrentRangeIndex ( measureCalCurrentRange );

    CalValue *gainCal     = &m_gainCurrent[ currentRangeIndex ][0];
    CalValue *offsetCal   = &m_offsetCurrent[ currentRangeIndex ][0];
    CalValue *boundaryCal = &m_boundary_Current[ currentRangeIndex ][0];

    for ( int segment = 0; segment < maxSegment[ currentRangeIndex ]; ++segment ) {

	gainCal->value = gain [ segment ];
	offsetCal->value = offset [ segment ];
	boundaryCal->value = boundary [ segment ];

	++gainCal, ++offsetCal, ++boundaryCal;
    }

    convertToEpromValues ( );
}

void CSCDps16ImeasureCalContainer::getOneRangeCalValues ( dps16::MeasSourceCal measureCalCurrentRange,
							  std::vector<double>& gain,
							  std::vector<double>& offset,
							  std::vector<double>& boundary ) const
{

    int currentRangeIndex = currentRangeToCurrentRangeIndex ( measureCalCurrentRange );

    const CalValue *gainCal     = &m_gainCurrent[ currentRangeIndex ][0];
    const CalValue *offsetCal   = &m_offsetCurrent[ currentRangeIndex ][0];
    const CalValue *boundaryCal = &m_boundary_Current[ currentRangeIndex ][0];

    for (int segment = 0; segment < maxSegment[ currentRangeIndex ]; ++segment ) {
    
	gain.push_back ( gainCal->value );
	offset.push_back ( offsetCal->value );
	boundary.push_back ( boundaryCal->value );  

	++gainCal, ++offsetCal, ++boundaryCal;
    }

}

/*********************************************************************
 *
 */
void CSCDps16ImeasureCalContainer::getEpromCalValuesAndAddress ( EpromAddressValueMap& adrsValueMap ) const
{
    getPackedCalDate ( adrsValueMap );

    for ( int currentRange = 0; currentRange < dps16::numOfCurrentRanges; ++currentRange ) {

	const CalValue *gainCal     = &m_gainCurrent[ currentRange ][0];
	const CalValue *offsetCal   = &m_offsetCurrent[ currentRange ][0];
	const CalValue *boundaryCal = &m_boundary_Current[ currentRange ][0];

	for (int segment = 0; segment < maxSegment[ currentRange ]; ++segment ) {

	    adrsValueMap[ gainCal->address ] = gainCal->epromValue ;
	    adrsValueMap [ offsetCal->address ] = offsetCal->epromValue;
	    adrsValueMap [ boundaryCal->address ] = boundaryCal->epromValue;

	    ++gainCal, ++offsetCal, ++boundaryCal;
	}

    }
}

/*********************************************************************
 *
 */
void CSCDps16ImeasureCalContainer::print ( std::ostream&  oStream,
					   bool           printEpromValue )
{
  
    for ( int currentRange = 0; currentRange < dps16::numOfCurrentRanges; ++currentRange) {

	CalValue *gainCal     = &m_gainCurrent[ currentRange ][0];
	CalValue *offsetCal   = &m_offsetCurrent[ currentRange ][0];
	CalValue *boundaryCal = &m_boundary_Current[ currentRange ][0];

	for (int segment = 0; segment < maxSegment[ currentRange ]; ++segment ) {
	    std::stringstream  oStringStream;
	    oStringStream << "I measure " << rangeName [ currentRange ] << " Seg_" << segment << " " ;
	    std::string msg = oStringStream.str ( );

	    CSCDps16CalContainerBase::print ( oStream, msg + "Gain", *gainCal, printEpromValue );
	    CSCDps16CalContainerBase::print ( oStream, msg + "Offset", *offsetCal, printEpromValue);
	    CSCDps16CalContainerBase::print ( oStream, msg + "Boundary", *boundaryCal, printEpromValue );

	    ++gainCal, ++offsetCal, ++boundaryCal;
	}

    }
}

/*********************************************************************
 *
 */
void CSCDps16ImeasureCalContainer::print ( std::ostream&  oStream,
					   int             whichOne )
{
    displayCalDate ( oStream );

    if ( whichOne == 0 ) {
	CalValue& gain200uA     = m_gainCurrent[ 3 ][0];
	CalValue& offset200uA   = m_offsetCurrent[ 3 ][0];

	CalValue& gain2mA       = m_gainCurrent[ 2 ][0];
	CalValue& offset2mA     = m_offsetCurrent[ 2 ][0];

	CSCDps16CalContainerBase::print ( oStream, gain200uA.value, offset200uA.value, false );
	oStream << std::setw ( 13 ) << " " ;
	CSCDps16CalContainerBase::print ( oStream, gain2mA.value, offset2mA.value, true );

    } else {
	CalValue& gain200mA     = m_gainCurrent[ 1 ][0];
	CalValue& offset200mA   = m_offsetCurrent[ 1 ][0];

	CalValue& gain2A       = m_gainCurrent[ 0 ][0];
	CalValue& offset2A     = m_offsetCurrent[ 0 ][0];
	CSCDps16CalContainerBase::print ( oStream, gain200mA.value, offset200mA.value, false );
	oStream << std::setw ( 13 ) << " " ;
	CSCDps16CalContainerBase::print ( oStream, gain2A.value, offset2A.value, true );
    }
}

/*********************************************************************
 *
 */
void CSCDps16ImeasureCalContainer::convertToEpromValues ( )
{
    for ( int currentRange = 0; currentRange < dps16::numOfCurrentRanges; ++currentRange) {

	CalValue *gainCal     = &m_gainCurrent[ currentRange ][0];
	CalValue *offsetCal   = &m_offsetCurrent[ currentRange ][0];
	CalValue *boundaryCal = &m_boundary_Current[ currentRange ][0];

	for (int segment = 0; segment < maxSegment[ currentRange ]; ++segment ) {
	    gainCal->epromValue     = gainToEpromValue ( gainCal->value, gainMax[ currentRange ] );
	    offsetCal->epromValue   = offsetToEpromValue ( offsetCal->value, offsetMax [ currentRange ] );
	    boundaryCal->epromValue = gainToEpromValue ( fabs(boundaryCal->value), boundaryMax [ currentRange ] );
	    ++gainCal, ++offsetCal, ++boundaryCal;
	}

    }
}

/*********************************************************************
 *
 */
void CSCDps16ImeasureCalContainer::convertFromEpromValues ( )
{
    for ( int currentRange = 0; currentRange < dps16::numOfCurrentRanges; ++currentRange) {

	CalValue *gainCal     = &m_gainCurrent[ currentRange ][0];
	CalValue *offsetCal   = &m_offsetCurrent[ currentRange ][0];
	CalValue *boundaryCal = &m_boundary_Current[ currentRange ][0];

	for (int segment = 0; segment < maxSegment[ currentRange ]; ++segment ) {
	    gainCal->value     = epromValueToGain ( gainCal->epromValue, gainMax [ currentRange ] );
	    offsetCal->value   = epromValueToOffset ( offsetCal->epromValue, offsetMax [ currentRange ] );
	    boundaryCal->value = epromValueToGain ( boundaryCal->epromValue, boundaryMax [ currentRange ] );
	    ++gainCal, ++offsetCal, ++boundaryCal;
	}

    }
}

/*********************************************************************
 *
 */
void CSCDps16ImeasureCalContainer::setToDefault ( )
{
    for ( int currentRange = 0; currentRange < dps16::numOfCurrentRanges; ++currentRange ) {
	for (int segment = 0; segment < dps16::maxSegment; ++segment ) {
	    m_gainCurrent[ currentRange ][ segment ].value = 1.0;
	    m_offsetCurrent[ currentRange ][ segment ].value = 0;
	    if ( 0 == segment )
		m_boundary_Current[ currentRange ][ segment ].value = boundaryMax[ currentRange ];
	    else 
		m_boundary_Current[ currentRange ][ segment ].value = 0;
	}
    }

    convertToEpromValues ( );
}

/*********************************************************************
 *
 */
int CSCDps16ImeasureCalContainer::currentRangeToCurrentRangeIndex ( dps16::MeasSourceCal currentRange ) const
{
    int currentRangeIndex = 0;

    if ( m_measSrcCalToIndexMap.find ( currentRange ) != m_measSrcCalToIndexMap.end ( ) ) {
	currentRangeIndex = m_measSrcCalToIndexMap [ currentRange ];
    } else {
    }

    return currentRangeIndex;
}

/*********************************************************************
 *
 */
void CSCDps16ImeasureCalContainer::setAddress ( )
{

    CSCDps16CalContainerBase::setAddress ( m_addressOffset + Dps16Cal::iMeasureCalDateAdrs );
 
    for ( int currentRange = 0 ; currentRange < dps16::numOfCurrentRanges ; currentRange++ ) {
	for (int segment = 0; segment < maxSegment[ currentRange ]; ++segment ) {
	    int address = m_addressOffset + gainAddress [ currentRange ] + segment;
	    m_gainCurrent[ currentRange ][ segment ].address = address;

	    address = m_addressOffset + offsetAddress [ currentRange ] + segment;
	    m_offsetCurrent[ currentRange ][ segment ].address = address;

	    address = m_addressOffset + boundaryAddress [ currentRange ] + segment;
	    m_boundary_Current[ currentRange ][ segment ].address = address;
	}
    }
}

/*!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
 *
 *
 */

/*********************************************************************
 *
 */
CSCDps16VForceCalContainer::CSCDps16VForceCalContainer ( int addressOffset )
{
    m_addressOffset = addressOffset;
    setAddress ( );
    setToDefault ( );
}

void CSCDps16VForceCalContainer::setToDefault ( )
{
    m_VForceGain.value   = 0x7f;
    m_VForceOffset.value = 0x7f;

    convertToEpromValues ( );
}


/*********************************************************************
 *
 */
void CSCDps16VForceCalContainer::setCalValuesFromEprom ( const EpromValueList& epromCalData ) 
{
    m_VForceGain.epromValue   = epromCalData[ m_VForceGain.address ];
    m_VForceOffset.epromValue = epromCalData[ m_VForceOffset.address ];

    convertFromEpromValues ( );

    setCalDateFromEprom ( epromCalData );
}

/*********************************************************************
 *
 */
void CSCDps16VForceCalContainer::setCalValues ( double gain,
						double offset )
{
    m_VForceGain.value = gain;
    m_VForceOffset.value = offset;

    convertToEpromValues ( );
}


/*********************************************************************
 *
 */
void CSCDps16VForceCalContainer::getCalValues ( double& gain, 
						double& offset ) const
{
    gain   = m_VForceGain.value;
    offset = m_VForceOffset.value;
}

/*********************************************************************
 *
 */
void CSCDps16VForceCalContainer::getEpromCalValuesAndAddress ( EpromAddressValueMap& adrsValueMap ) const
{
    getPackedCalDate ( adrsValueMap );

    adrsValueMap[ m_VForceGain.address ]   = m_VForceGain.epromValue;
    adrsValueMap[ m_VForceOffset.address ] = m_VForceOffset.epromValue;

}

/*********************************************************************
 *
 */
void CSCDps16VForceCalContainer::print ( std::ostream&  oStream,
					 bool           printEpromValue )
{
    displayCalDate ( oStream  );

    CSCDps16CalContainerBase::print ( oStream, "V Force Gain     ", m_VForceGain, printEpromValue );
    CSCDps16CalContainerBase::print ( oStream, "V Force Offset   ", m_VForceOffset, printEpromValue);

}


/*********************************************************************
 *
 */
void CSCDps16VForceCalContainer::print ( std::ostream&  oStream )
{
    displayCalDate ( oStream );

    bool printNewLine = true;
    unsigned int printInHexFlag  = PRINT_CAL_GAIN_IN_HEX | PRINT_CAL_OFFSET_IN_HEX;
    CSCDps16CalContainerBase::print ( oStream, m_VForceGain.value, m_VForceOffset.value,
				      printNewLine, printInHexFlag );
}

/*********************************************************************
 *
 */
void CSCDps16VForceCalContainer::convertToEpromValues ( )
{
    m_VForceGain.epromValue   =  static_cast<unsigned int>(m_VForceGain.value);
    m_VForceOffset.epromValue =  static_cast<unsigned int>(m_VForceOffset.value);
}

/*********************************************************************
 *
 */
void CSCDps16VForceCalContainer::convertFromEpromValues ( )
{
    m_VForceGain.value   = m_VForceGain.epromValue;
    m_VForceOffset.value = m_VForceOffset.epromValue;
}


/*********************************************************************
 *
 */
void CSCDps16VForceCalContainer::setAddress ( )
{
    CSCDps16CalContainerBase::setAddress ( m_addressOffset + Dps16Cal::forcVoltageCalDateAdrs );

    m_VForceGain.address   = m_addressOffset + Dps16Cal::forceVoltageGainAdrs;
    m_VForceOffset.address = m_addressOffset + Dps16Cal::forceVoltageOffsetAdrs;
}



/*!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
 *
 *
 */

/*********************************************************************
 *
 */
CSCDps16IClampCalContainer::CSCDps16IClampCalContainer ( int addressOffset )
{
    m_addressOffset = addressOffset;
    setAddress ( );
    setToDefault ( );
}

void CSCDps16IClampCalContainer::setToDefault ( )
{
    m_iClampGain.value   = 0.995;
    m_iClampOffset.value = 0x78;

    convertToEpromValues ( );
}


/*********************************************************************
 *
 */
void CSCDps16IClampCalContainer::setCalValuesFromEprom ( const EpromValueList& epromCalData ) 
{
    m_iClampGain.epromValue   = epromCalData[ m_iClampGain.address ];
    m_iClampOffset.epromValue = epromCalData[ m_iClampOffset.address ];

    convertFromEpromValues ( );

    setCalDateFromEprom ( epromCalData );
}

/*********************************************************************
 *
 */
void CSCDps16IClampCalContainer::setCalValues ( double gain,
						double offset )
{
    m_iClampGain.value = gain;
    m_iClampOffset.value = offset;

    convertToEpromValues ( );
}


/*********************************************************************
 *
 */
void CSCDps16IClampCalContainer::getCalValues ( double& gain, 
						double& offset ) const
{
    gain   = m_iClampGain.value;
    offset = m_iClampOffset.value;
}

/*********************************************************************
 *
 */
void CSCDps16IClampCalContainer::getEpromCalValuesAndAddress ( EpromAddressValueMap& adrsValueMap ) const
{
    getPackedCalDate ( adrsValueMap );

    adrsValueMap[ m_iClampGain.address ]   = m_iClampGain.epromValue;
    adrsValueMap[ m_iClampOffset.address ] = m_iClampOffset.epromValue;

}

/*********************************************************************
 *
 */
void CSCDps16IClampCalContainer::print ( std::ostream&  oStream,
					 bool           printEpromValue )
{
    displayCalDate ( oStream );

    CSCDps16CalContainerBase::print ( oStream, "I Clamp Gain     ", m_iClampGain, printEpromValue );
    CSCDps16CalContainerBase::print ( oStream, "I Clamp Offset   ", m_iClampOffset, printEpromValue );

}


/*********************************************************************
 *
 */
void CSCDps16IClampCalContainer::print ( std::ostream&  oStream )
{
    displayCalDate ( oStream );
    
    bool printNewLine = true;
    unsigned int printInHexFlag  = PRINT_CAL_OFFSET_IN_HEX;
    CSCDps16CalContainerBase::print ( oStream, m_iClampGain.value, m_iClampOffset.value, 
				      printNewLine, printInHexFlag );
}

/*********************************************************************
 *
 */
void CSCDps16IClampCalContainer::convertToEpromValues ( )
{
    m_iClampGain.epromValue   =  gainToEpromValue ( m_iClampGain.value, 1 );
    m_iClampOffset.epromValue =  static_cast<unsigned int>(m_iClampOffset.value);
}

/*********************************************************************
 *
 */
void CSCDps16IClampCalContainer::convertFromEpromValues ( )
{
    m_iClampGain.value   = epromValueToGain ( m_iClampGain.epromValue, 1 );
    m_iClampOffset.value = m_iClampOffset.epromValue;
}


/*********************************************************************
 *
 */
void CSCDps16IClampCalContainer::setAddress ( )
{
    CSCDps16CalContainerBase::setAddress ( m_addressOffset + Dps16Cal::iClampCalDateAdrs );

    m_iClampGain.address   = m_addressOffset + Dps16Cal::iclampGainAdrs;
    m_iClampOffset.address = m_addressOffset + Dps16Cal::iclampOffsetAdrs;
}


/*!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
 *
 *
 */

/*********************************************************************
 *
 */
CSCDps16AdcCalContainer::CSCDps16AdcCalContainer ( int addressOffset )
{
    m_addressOffset = addressOffset;
    setAddress ( );
    setToDefault ( );
}

void CSCDps16AdcCalContainer::setToDefault ( )
{
    m_v4AdcGain.value = 1.0;
    m_v4AdcOffset.value = 0;

    m_v8AdcGain.value = 1.0;
    m_v8AdcOffset.value = 0;

    convertToEpromValues ( );
}


/*********************************************************************
 *
 */
void CSCDps16AdcCalContainer::setCalValuesFromEprom ( const EpromValueList& epromCalData ) 
{
    m_v4AdcGain.epromValue   = epromCalData[ m_v4AdcGain.address ];
    m_v4AdcOffset.epromValue = epromCalData[ m_v4AdcOffset.address ];

    m_v8AdcGain.epromValue   = epromCalData[ m_v8AdcGain.address ];
    m_v8AdcOffset.epromValue = epromCalData[ m_v8AdcOffset.address ];
 
    convertFromEpromValues ( );

    setCalDateFromEprom ( epromCalData );
}

/*********************************************************************
 *
 */
void CSCDps16AdcCalContainer::setCalValues ( double v4AdcGainCal, 
						  double v4AdcOffsetCal,
						  double v8AdcGainCal, 
						  double v8AdcOffsetCal )
{
    m_v4AdcGain.value   = v4AdcGainCal;
    m_v4AdcOffset.value = v4AdcOffsetCal;

    m_v8AdcGain.value   = v8AdcGainCal;
    m_v8AdcOffset.value = v8AdcOffsetCal;

    convertToEpromValues ( );
}


/*********************************************************************
 *
 */
void CSCDps16AdcCalContainer::getCalValues ( double& v4AdcGainCal, 
						  double& v4AdcOffsetCal,
						  double& v8AdcGainCal, 
						  double& v8AdcOffsetCal ) const
{
    v4AdcGainCal   = m_v4AdcGain.value;
    v4AdcOffsetCal = m_v4AdcOffset.value;

    v8AdcGainCal   = m_v8AdcGain.value;
    v8AdcOffsetCal = m_v8AdcOffset.value;
}

/*********************************************************************
 *
 */
void CSCDps16AdcCalContainer::getEpromCalValuesAndAddress ( EpromAddressValueMap& adrsValueMap ) const
{
    getPackedCalDate ( adrsValueMap );

    adrsValueMap[ m_v4AdcGain.address ]   = m_v4AdcGain.epromValue; 
    adrsValueMap[ m_v4AdcOffset.address ] = m_v4AdcOffset.epromValue; 

    adrsValueMap[m_v8AdcGain.address ]    = m_v8AdcGain.epromValue; 
    adrsValueMap[ m_v8AdcOffset.address ] = m_v8AdcOffset.epromValue;
}

/*********************************************************************
 *
 */
void CSCDps16AdcCalContainer::print ( std::ostream&  oStream,
				      bool           printEpromValue ) 
{
    CSCDps16CalContainerBase::print ( oStream, "4V Measure Gain  ",  m_v4AdcGain, printEpromValue );
    CSCDps16CalContainerBase::print ( oStream, "4V Measure Offset",  m_v4AdcOffset, printEpromValue );

    CSCDps16CalContainerBase::print ( oStream, "8V Measure Gain  ",  m_v8AdcGain, printEpromValue );
    CSCDps16CalContainerBase::print ( oStream, "8V Measure Offset",  m_v8AdcOffset, printEpromValue );
}


/*********************************************************************
 *
 */
void CSCDps16AdcCalContainer::print ( std::ostream&  oStream )
{
    displayCalDate ( oStream );
    CSCDps16CalContainerBase::print ( oStream, m_v4AdcGain.value, m_v4AdcOffset.value, false );
    oStream << std::setw ( 13 ) << " " ;
    CSCDps16CalContainerBase::print ( oStream, m_v8AdcGain.value, m_v8AdcOffset.value, true  );
}

/*********************************************************************
 *
 */
void CSCDps16AdcCalContainer::convertToEpromValues ( )
{
    m_v4AdcGain.epromValue = gainToEpromValue ( m_v4AdcGain.value, dps16::gainMax_4V );
    m_v4AdcOffset.epromValue = offsetToEpromValue ( m_v4AdcOffset.value, dps16::offsetMax_4V);

    m_v8AdcGain.epromValue = gainToEpromValue ( m_v8AdcGain.value, dps16::gainMax_8V );
    m_v8AdcOffset.epromValue = offsetToEpromValue ( m_v8AdcOffset.value, dps16::offsetMax_8V);
}

/*********************************************************************
 *
 */
void CSCDps16AdcCalContainer::convertFromEpromValues ( )
{
    m_v4AdcGain.value   = epromValueToGain ( m_v4AdcGain.epromValue, dps16::gainMax_4V );
    m_v4AdcOffset.value = epromValueToOffset ( m_v4AdcOffset.epromValue, dps16::offsetMax_4V);

    m_v8AdcGain.value   = epromValueToGain ( m_v8AdcGain.epromValue, dps16::gainMax_8V );
    m_v8AdcOffset.value = epromValueToOffset ( m_v8AdcOffset.epromValue, dps16::offsetMax_8V);
}


/*********************************************************************
 *
 */
void CSCDps16AdcCalContainer::setAddress ( )
{
    CSCDps16CalContainerBase::setAddress ( m_addressOffset + Dps16Cal::adcCalDateAdrs );

    m_v4AdcGain.address   = m_addressOffset + Dps16Cal::adc4vGainAdrs;
    m_v4AdcOffset.address = m_addressOffset + Dps16Cal::adc4vOffsetAdrs;

    m_v8AdcGain.address   = m_addressOffset + Dps16Cal::adc8vGainAdrs;
    m_v8AdcOffset.address = m_addressOffset + Dps16Cal::adc8vOffsetAdrs;
}


/*!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
 *
 *
 */

/*********************************************************************
 *
 */
CSCDps16VreferenceCalContainer::CSCDps16VreferenceCalContainer ( int addressOffset )
{
    m_addressOffset = addressOffset;
    setAddress ( );
    setToDefault ( );
}

void CSCDps16VreferenceCalContainer::setToDefault ( )
{
    m_ref3v.value  = 3.0;
    m_refGrnd.value = 0.0;

    convertToEpromValues ( );
}

/*********************************************************************
 *
 */
void CSCDps16VreferenceCalContainer::setCalValuesFromEprom ( const EpromValueList& epromCalData ) 
{
    m_ref3v.epromValue   = epromCalData[ m_ref3v.address ];
    m_refGrnd.epromValue  = epromCalData[ m_refGrnd.address ];
 
    convertFromEpromValues ( );

    setCalDateFromEprom ( epromCalData );
}

/*********************************************************************
 *
 */
void CSCDps16VreferenceCalContainer::setCalValues ( double ref3V, 
						    double refGrnd )
{
    m_ref3v.value  = ref3V;
    m_refGrnd.value = refGrnd;

    convertToEpromValues ( );
}


/*********************************************************************
 *
 */
void CSCDps16VreferenceCalContainer::getCalValues ( double& ref3v, 
						    double& refGrnd ) const
{
    ref3v   = m_ref3v.value;
    refGrnd = m_refGrnd.value;
}

/*********************************************************************
 *
 */
void CSCDps16VreferenceCalContainer::getEpromCalValuesAndAddress ( EpromAddressValueMap& adrsValueMap ) const
{
    getPackedCalDate ( adrsValueMap );

    adrsValueMap[ m_ref3v.address ]   = m_ref3v.epromValue; 
    adrsValueMap[ m_refGrnd.address ] = m_refGrnd.epromValue; 

}

/*********************************************************************
 *
 */
void CSCDps16VreferenceCalContainer::print ( std::ostream&  oStream,
					     bool           printEpromValue ) 
{
    displayCalDate ( oStream ); 
    CSCDps16CalContainerBase::print ( oStream, "3 V reference     ",  m_ref3v, printEpromValue );
    displayCalDate ( oStream ); 
    CSCDps16CalContainerBase::print ( oStream, "Ground  reference ",  m_refGrnd, printEpromValue );
}

void CSCDps16VreferenceCalContainer::print ( std::ostream&  oStream ) 
{
    print ( oStream, false );
}

/*********************************************************************
 *
 */
const double vTolerance   = 0.05 / 100.0; // 2% tolerance
const double ground       = 0.1;
const double ref3vBase    = 3.0  - ( 3.0    * vTolerance);
const double refGndBase   = 0.0  - ( ground * vTolerance);


const double ref3vMax    = 2.0 * ( 3.0    * vTolerance );
const double refGndMax   = 2.0 * ( ground * vTolerance );

void CSCDps16VreferenceCalContainer::convertToEpromValues ( )
{
    m_ref3v.epromValue   = offsetToEpromValue ( m_ref3v.value - ref3vBase, ref3vMax );
    m_refGrnd.epromValue = offsetToEpromValue ( m_refGrnd.value - refGndBase, refGndMax );
}

/*********************************************************************
 *
 */
void CSCDps16VreferenceCalContainer::convertFromEpromValues ( )
{
    m_ref3v.value   = epromValueToOffset ( m_ref3v.epromValue, ref3vMax ) + ref3vBase;
    m_refGrnd.value = epromValueToOffset ( m_refGrnd.epromValue, refGndMax ) + refGndBase;
}


/*********************************************************************
 *
 */
void CSCDps16VreferenceCalContainer::setAddress ( )
{
    CSCDps16CalContainerBase::setAddress ( m_addressOffset + Dps16Cal::nistCalDate );

    m_ref3v.address  = m_addressOffset + Dps16Cal::nistRef3v;
    m_refGrnd.address = m_addressOffset + Dps16Cal::nistRefGrnd;
}


/*!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
 *
 *
 */

/*********************************************************************
 *
 */
CSCDps16RreferenceCalContainer::CSCDps16RreferenceCalContainer ( int addressOffset )
{
    m_addressOffset = addressOffset;
    setAddress ( );
    setToDefault ( );
}

void CSCDps16RreferenceCalContainer::setToDefault ( )
{
    m_ref3ohms.value   = 3.0;
    m_ref30ohms.value  = 30.0;
    m_ref3Kohms.value  = 3.0e3;
    m_ref30Kohms.value = 30.0e3;

    convertToEpromValues ( );
}

/*********************************************************************
 *
 */
void CSCDps16RreferenceCalContainer::setCalValuesFromEprom ( const EpromValueList& epromCalData ) 
{
    m_ref3ohms.epromValue   = epromCalData[ m_ref3ohms.address ];
    m_ref30ohms.epromValue  = epromCalData[ m_ref30ohms.address ];
    m_ref3Kohms.epromValue  = epromCalData[ m_ref3Kohms.address ];
    m_ref30Kohms.epromValue = epromCalData[ m_ref30Kohms.address ];

    convertFromEpromValues ( );

    setCalDateFromEprom ( epromCalData );
}

/*********************************************************************
 *
 */
void CSCDps16RreferenceCalContainer::setCalValues ( double ref3ohms,
						    double ref30ohms,
						    double ref3Kohms,
						    double ref30Kohms )
{
    m_ref3ohms.value   = ref3ohms;
    m_ref30ohms.value  = ref30ohms;
    m_ref3Kohms.value  = ref3Kohms;
    m_ref30Kohms.value = ref30Kohms;

    convertToEpromValues ( );
}


/*********************************************************************
 *
 */
void CSCDps16RreferenceCalContainer::getCalValues ( double& ref3ohms,
						    double& ref30ohms,
						    double& ref3Kohms,
						    double& ref30Kohms ) const
{
    ref3ohms   = m_ref3ohms.value;
    ref30ohms  = m_ref30ohms.value;
    ref3Kohms  = m_ref3Kohms.value;
    ref30Kohms = m_ref30Kohms.value;
}

/*********************************************************************
 *
 */
void CSCDps16RreferenceCalContainer::getEpromCalValuesAndAddress ( EpromAddressValueMap& adrsValueMap ) const
{
    getPackedCalDate ( adrsValueMap );

    adrsValueMap[ m_ref3ohms.address ]   = m_ref3ohms.epromValue; 
    adrsValueMap[ m_ref30ohms.address ]  = m_ref30ohms.epromValue; 
    adrsValueMap[ m_ref3Kohms.address ]  = m_ref3Kohms.epromValue; 
    adrsValueMap[ m_ref30Kohms.address ] = m_ref30Kohms.epromValue; 

}

/*********************************************************************
 *
 */
void CSCDps16RreferenceCalContainer::print ( std::ostream&  oStream,
					     bool           printEpromValue ) 
{
    displayCalDate ( oStream ); 
    CSCDps16CalContainerBase::print ( oStream, "3   Ohms refererance ",  m_ref3ohms, printEpromValue );
    displayCalDate ( oStream ); 
    CSCDps16CalContainerBase::print ( oStream, "30  Ohms refererance ",  m_ref30ohms, printEpromValue );
    displayCalDate ( oStream ); 
    CSCDps16CalContainerBase::print ( oStream, "3K  Ohms refererance ",  m_ref3Kohms, printEpromValue );
    displayCalDate ( oStream ); 
    CSCDps16CalContainerBase::print ( oStream, "30K Ohms refererance ",  m_ref30Kohms, printEpromValue );
}

void CSCDps16RreferenceCalContainer::print ( std::ostream&  oStream ) 
{
    print ( oStream, false );
}

/*********************************************************************
 *
 */
const double rTolerance     = 3.0 / 100.0; // 3% rTolerance
const double ref3ohmsBase   = 3     - ( 3.0     * rTolerance);
const double ref30ohmsBase  = 30    - ( 30.0    * rTolerance);
const double ref3KohmsBase  = 3000  - ( 3000.0  * rTolerance) ;
const double ref30KohmsBase = 30000 - ( 30000.0 * rTolerance) ;
const double ref3ohmsMax    = 2 * (3.0     * rTolerance );
const double ref30ohmsMax   = 2 * (30.0    * rTolerance );
const double ref3KohmsMax   = 2 * (3000.0  * rTolerance );
const double ref30KohmsMax  = 2 * (30000.0 * rTolerance );

void CSCDps16RreferenceCalContainer::convertToEpromValues ( )
{
    m_ref3ohms.epromValue   = offsetToEpromValue ( m_ref3ohms.value - ref3ohmsBase, ref3ohmsMax); 
    m_ref30ohms.epromValue  = offsetToEpromValue ( m_ref30ohms.value - ref30ohmsBase, ref30ohmsMax);
    m_ref3Kohms.epromValue  = offsetToEpromValue ( m_ref3Kohms.value - ref3KohmsBase, ref3KohmsMax);
    m_ref30Kohms.epromValue = offsetToEpromValue ( m_ref30Kohms.value - ref30KohmsBase, ref30KohmsMax); 
}

/*********************************************************************
 *
 */
void CSCDps16RreferenceCalContainer::convertFromEpromValues ( )
{
    m_ref3ohms.value = epromValueToOffset ( m_ref3ohms.epromValue, ref3ohmsMax ) + ref3ohmsBase;
    m_ref30ohms.value = epromValueToOffset ( m_ref30ohms.epromValue, ref30ohmsMax ) + ref30ohmsBase;;
    m_ref3Kohms.value = epromValueToOffset ( m_ref3Kohms.epromValue, ref3KohmsMax ) + ref3KohmsBase;
    m_ref30Kohms.value = epromValueToOffset ( m_ref30Kohms.epromValue, ref30KohmsMax ) + ref30KohmsBase;
}


/*********************************************************************
 *
 */
void CSCDps16RreferenceCalContainer::setAddress ( )
{
    CSCDps16CalContainerBase::setAddress ( m_addressOffset + Dps16Cal::nistCalDate );

    m_ref3ohms.address   = m_addressOffset + Dps16Cal::nistRef3ohms;
    m_ref30ohms.address  = m_addressOffset + Dps16Cal::nistRef30ohms;
    m_ref3Kohms.address  = m_addressOffset + Dps16Cal::nistRef3Kohms;
    m_ref30Kohms.address = m_addressOffset + Dps16Cal::nistRef30Kohms;
}

/*!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
 *
 *
 */
/*********************************************************************
 *
 */
static unsigned int dpsOffset ( int dpsNum )
{
    return (Dps16Cal::dpsElementCalMemSize * dpsNum ) + Dps16Cal::dpsCalPreambleSize;
}

CSCDps16AdpsCalContainer::CSCDps16AdpsCalContainer ( int dpsNum ) : 
    m_vForceCal ( dpsOffset ( dpsNum ) ),
    m_iClampCal ( dpsOffset ( dpsNum ) ),
    m_adcCal ( dpsOffset ( dpsNum ) ),
    m_iMeasureCal ( dpsOffset ( dpsNum ) )
{
  
    m_dpsNumber = dpsNum;
  
    m_addressOffset = dpsOffset ( m_dpsNumber );

    setCalsToDefaultValues ( );
}

/*********************************************************************
 *
 */
void CSCDps16AdpsCalContainer::print ( std::ostream&  oStream,
				       bool           printEpromValue )
{
    m_vForceCal.print ( oStream, printEpromValue );
    m_adcCal.print ( oStream, printEpromValue );
    m_iMeasureCal.print ( oStream, printEpromValue );
    m_iClampCal.print ( oStream, printEpromValue );
}


/*********************************************************************
 *
 */
void CSCDps16AdpsCalContainer::printAdcCal ( std::ostream&  oStream )
{
    oStream << std::setw ( 10 ) << m_dpsNumber ;
    m_adcCal.print ( oStream );
}

/*********************************************************************
 *
 */
void CSCDps16AdpsCalContainer::printVforceCal ( std::ostream&  oStream )
{
    oStream << std::setw ( 10 ) << m_dpsNumber ;
    m_vForceCal.print ( oStream );
}

void CSCDps16AdpsCalContainer::printIClampCal ( std::ostream&  oStream ) 
{
    oStream << std::setw ( 10 ) << m_dpsNumber ;
    m_iClampCal.print ( oStream );
}

/*********************************************************************
 *
 */
void CSCDps16AdpsCalContainer::printImeasCal ( std::ostream&  oStream,
					       int            whichOne)
{
    oStream << std::setw ( 10 ) << m_dpsNumber ;
    m_iMeasureCal.print ( oStream, whichOne );
}

/*********************************************************************
 *
 */
void CSCDps16AdpsCalContainer::setCalsToDefaultValues ( )
{
    m_vForceCal.setToDefault ( );
    m_adcCal.setToDefault ( );
    m_iMeasureCal.setToDefault ( );
    m_iClampCal.setToDefault ( );
}

/*********************************************************************
 *
 */
void CSCDps16AdpsCalContainer::setCalValuesFromEprom ( const EpromValueList& epromCalData )
{
    m_vForceCal.setCalValuesFromEprom ( epromCalData );
    m_adcCal.setCalValuesFromEprom ( epromCalData );
    m_iMeasureCal.setCalValuesFromEprom ( epromCalData );
    m_iClampCal.setCalValuesFromEprom ( epromCalData );
}

/*********************************************************************
 *
 */
void CSCDps16AdpsCalContainer::getEpromCalValuesAndAddress ( EpromAddressValueMap& adrsValueMap ) const
{
    m_vForceCal.getEpromCalValuesAndAddress ( adrsValueMap );
    m_adcCal.getEpromCalValuesAndAddress ( adrsValueMap );
    m_iMeasureCal.getEpromCalValuesAndAddress ( adrsValueMap  );
    m_iClampCal.getEpromCalValuesAndAddress ( adrsValueMap  );
}

/*********************************************************************
 *
 */
void CSCDps16AdpsCalContainer::setAdcCalDate ( )
{
    m_adcCal.setCalDate ( );
}

/*********************************************************************
 *
 */
void CSCDps16AdpsCalContainer::setIClampCalDate ( )
{
    m_iClampCal.setCalDate ( );
}

/*********************************************************************
 *
 */
void CSCDps16AdpsCalContainer::setVforceCalDate ( )
{
    m_vForceCal.setCalDate ( );
}

/*********************************************************************
 *
 */
void CSCDps16AdpsCalContainer::setImeasureCalDate ( )
{
    m_iMeasureCal.setCalDate ( );
}

/*********************************************************************
 *
 */
void CSCDps16AdpsCalContainer::setAdcCal ( double v4AdcGainCal, 
						double v4AdcOffsetCal,
						double v8AdcGainCal, 
						double v8AdcOffsetCal )

{
    m_adcCal.setCalValues ( v4AdcGainCal, v4AdcOffsetCal,
				 v8AdcGainCal, v8AdcOffsetCal );
}

/*********************************************************************
 *
 */
void CSCDps16AdpsCalContainer::getAdcCal ( double& v4AdcGainCal, 
						double& v4AdcOffsetCal,
						double& v8AdcGainCal, 
						double& v8AdcOffsetCal ) const

{
    m_adcCal.getCalValues ( v4AdcGainCal, v4AdcOffsetCal,
				 v8AdcGainCal, v8AdcOffsetCal );
}

void CSCDps16AdpsCalContainer::writeAdcCal ( CSCDps16Eeprom& dpsEeprom )
{
    m_adcCal.writeCalValues ( dpsEeprom );
}

/*********************************************************************
 *
 */
void CSCDps16AdpsCalContainer::setVforceCal ( double vForceGain, 
					      double vForceOffset )
{
    m_vForceCal.setCalValues ( vForceGain, vForceOffset );
}

void CSCDps16AdpsCalContainer::getVforceCal ( double& vForceGain, 
					      double& vForceOffset ) const
{
    m_vForceCal.getCalValues ( vForceGain, vForceOffset );
}

void CSCDps16AdpsCalContainer::writeVforceCal ( CSCDps16Eeprom& dpsEeprom )
{
    m_vForceCal.writeCalValues ( dpsEeprom );
}

/*********************************************************************
 *
 */
void CSCDps16AdpsCalContainer::setIClampCal ( double iClampGain, 
					      double iClampOffset )
{
    m_iClampCal.setCalValues ( iClampGain, iClampOffset );
}

void CSCDps16AdpsCalContainer::getIClampCal ( double& iClampGain, 
					      double& iClampOffset ) const
{
    m_iClampCal.getCalValues ( iClampGain, iClampOffset );
}

void CSCDps16AdpsCalContainer::writeIClampCal ( CSCDps16Eeprom& dpsEeprom )
{
    m_iClampCal.writeCalValues ( dpsEeprom );
}

/*********************************************************************
 *
 */
void CSCDps16AdpsCalContainer::setImeasureSgmentCal ( dps16::MeasSourceCal currentRange,
						      const std::vector<double>& gain,
						      const std::vector<double>& offset,
						      const std::vector<double>& boundary )
{
    m_iMeasureCal.setOneRangeCalValues ( currentRange, gain, offset, boundary );
}

void CSCDps16AdpsCalContainer::getImeasureSgmentCal ( dps16::MeasSourceCal currentRange,
						      std::vector<double>& gain,
						      std::vector<double>& offset,
						      std::vector<double>& boundary ) const
{
    m_iMeasureCal.getOneRangeCalValues ( currentRange, gain, offset, boundary );
}

void CSCDps16AdpsCalContainer::writeImeasureCal ( CSCDps16Eeprom& dpsEeprom )
{
    m_iMeasureCal.writeCalValues ( dpsEeprom );
}

/*!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
 *
 *
 */

/*********************************************************************
 *
 */
CSCDps16CalContainer::CSCDps16CalContainer(csc::UINT32 slot)
{
    m_slot   = slot;

    CSCTesterMode*  tmode = CSCTesterMode::getInstance();
    m_testerOnLine        = tmode->isTesterOnLine ( );

    m_dpsEeprom = new CSCDps16Eeprom(m_slot);

    m_vRefCal   = new CSCDps16VreferenceCalContainer ( 0 );
    m_rRefCal   = new CSCDps16RreferenceCalContainer ( 0 );

    for ( int i = 0 ; i < dps16::numPhysicalDPS; i++ ) {
	m_dpsCalContainers.push_back ( new CSCDps16AdpsCalContainer ( i ) );
    }

    
    m_calStatus = checkIfCalDataInEprom ( );
    if ( m_testerOnLine && CalStat_calDataGood == m_calStatus ) {
	readCal ( );
    } else if ( m_testerOnLine == false || 
		CalStat_noCalDataInEprom == m_calStatus ) {
	bool saveCalData = true;
	initCal ( saveCalData );
    } else {
	bool saveCalData = false;
	initCal ( saveCalData );
    }
}

/*********************************************************************
 *
 */
CSCDps16CalContainer::~CSCDps16CalContainer ( )
{
    for ( ADpsCalContainersList::iterator adpsItor = m_dpsCalContainers.begin( );
	  adpsItor != m_dpsCalContainers.end ( ); ++adpsItor ) {
	delete *adpsItor;
    }

    m_dpsCalContainers.clear( );

    delete m_dpsEeprom;
    delete m_vRefCal;
    delete m_rRefCal;
}

/*********************************************************************
 *
 */
Dps16CalStatus CSCDps16CalContainer::checkIfCalDataInEprom( )
{

    std::vector<unsigned int> preamble;

    m_dpsEeprom->readFromEeprom ( preamble, 0, Dps16Cal::dpsCalPreambleSize );

    unsigned int chkSum = (preamble[ Dps16CalDirCalDataReady ] 
			   + preamble[ Dps16CalDirCalDataEEPROMDate ] ) & 0xFFFF;

    if ( preamble[ Dps16CalDirCalDataReady ] != Dps16Cal::calDataReadyInEPROM ||
	 chkSum != preamble [ Dps16CalDirChkSum ] ) {
	return CalStat_noCalDataInEprom;
    }

    m_calRev = preamble[ Dps16CalDirCalRev ];

    if ( m_calRev != Dps16Cal::calDataRevision ) {
	std::stringstream sStream1; 
	std::stringstream sStream2; 
	sStream1 << std::showbase << std::hex << preamble[ Dps16CalDirCalRev ];
	sStream2 << std::showbase << std::hex <<  Dps16Cal::calDataRevision;

	CSCWarningDPSCalDataVersionErrorException e;
	std::string format = e.getMessage();

	CSCOutputImpl *msgStream = CSCOutputImpl::getInstance();

	msgStream->output(csc::Warning_T, format.c_str ( ), m_slot, 
			  sStream1.str ( ).c_str ( ), sStream2.str ( ).c_str ( ) );
    }

    return CalStat_calDataGood;
}

/*********************************************************************
 *
 */
void CSCDps16CalContainer::printCal ( std::ostream&  oStream,
				      bool           perDps )
{
    if ( perDps ) printPerDps ( oStream );
    else print ( oStream );
}

void CSCDps16CalContainer::printPerDps ( std::ostream&  oStream )
{
    oStream << std::endl << std::endl;
    bool printEpromValue = true;
    m_vRefCal->print ( oStream, printEpromValue );
    m_rRefCal->print ( oStream, printEpromValue );

    int dpsNum = 0;

    for ( ADpsCalContainersList::iterator adpsItor = m_dpsCalContainers.begin( );
	  adpsItor != m_dpsCalContainers.end ( ); ++adpsItor ) {
	CSCDps16AdpsCalContainer *adpsContainer = *adpsItor;
	oStream << std::endl << "Dps Element " << dpsNum++ << std::endl;
	adpsContainer->print ( oStream, printEpromValue );
    }
}

void CSCDps16CalContainer::displayAdcCalHeader ( std::ostream&  oStream )
{
    int fw1 = 15;
    int fw2 = 15;
    int fw3 = 26;
    int fw4 = 15;

    oStream << std::endl << std::endl
		   << std::setw( 30 + 7 + fw1 + fw2 ) << "Adc 4V Calibration" 
		   << std::setw( 5 + fw2 + fw3 )      << "Adc 8V Calibration" 
		   << std::endl 
		   << std::setw( fw1 ) << " dpsNum"
		   << std::setw( 24 ) << "Calibration date "
		   << std::setw( fw1 ) << " Gain"
		   << std::setw( fw2 ) << " Offset"
		   << std::setw( fw3) << " Gain"
		   << std::setw( fw4 ) << " Offset"
		   << std::endl
		   << std::setw( fw1 ) << "======="                            // dps num 
		   << std::setw( 30 ) << "  =========================== "      // cal date 
		   << std::setw( fw1 - 6) << "====="                           // gain
		   << std::setw( fw2 ) << "======="                            // offset
		   << std::setw( fw3) << "====="                               // gain
		   << std::setw( fw4 ) << "======="                            // offset
		   << std::endl;
}

void CSCDps16CalContainer::displayVforceCalHeader ( std::ostream&      oStream,
						    const std::string& calType )
{
    int fw1 = 15;
    int fw2 = 15;

    oStream << std::endl << std::endl
		   << std::setw( 30 + 7 + fw1 + fw2 ) << calType
		   << std::endl 
		   << std::setw( fw1 ) << " dpsNum"
		   << std::setw( 24 ) << "Calibration date "
		   << std::setw( fw1 ) << " Gain"
		   << std::setw( fw2 ) << " Offset"
		   << std::endl
		   << std::setw( fw1 ) << "======="                            // dps num 
		   << std::setw( 30 ) << "  =========================== "      // cal date 
		   << std::setw( fw1 - 6) << "====="                           // gain
		   << std::setw( fw2 ) << "======="                            // offset
		   << std::endl;

}

void CSCDps16CalContainer::displayImeasureCalHeader1 ( std::ostream&        oStream,
						       const std::string&   col1,
						       const std::string&   col2)
{
    int fw1 = 15;
    int fw2 = 15;

    oStream << std::endl << std::endl
		   << std::setw( 42 + fw1 + fw2) << col1
		   << std::setw( 10 + fw1 + fw2) << col2
		   << std::endl
		   << std::setw( fw1 ) << "dpsNum" 
		   << std::setw( 24 )  << "Calibration date "
		   << std::setw( fw1 ) << "Gain" 
		   << std::setw( fw2 ) << "Offset" 
		   << std::setw( fw1 + 10) << "Gain" 
		   << std::setw( fw2 ) << "Offset" 
		   << std::endl
		   << std::setw( fw1 ) << "======"                              // dps num
		   << std::setw( 30 )  << "  =========================== "      // cal date 
		   << std::setw( fw1 - 6 ) << "====="                            // gain
		   << std::setw( fw2 ) << "======="                            // offset
		   << std::setw( fw1 + 10) << "=====" 
		   << std::setw( fw2 ) << "=======" 
		   << std::endl;
}

/*********************************************************************
 *
 */
void CSCDps16CalContainer::print ( std::ostream&  oStream )
{
    oStream << "Calibration values for Dps in slot " << m_slot 
	      << ". Cal Rev " << std::hex << m_calRev << std::dec << std::endl;

     oStream << std::endl << std::endl;

     oStream << std::setw( 20 ) << " " << "Referance Voltage and Resistor Calibration"  << std::endl
	       << std::setw( 20 ) << " " << "=========================================="  << std::endl;
	       

     oStream << std::setw( 10 ) << " " << "Calibration date " << std::endl
	       << std::setw( 10 ) << " " << "================" << std::endl;
     m_vRefCal->print ( oStream );
     m_rRefCal->print ( oStream );

    displayAdcCalHeader ( oStream );
    for ( ADpsCalContainersList::iterator adpsItor = m_dpsCalContainers.begin( );
	  adpsItor != m_dpsCalContainers.end ( ); ++adpsItor ) {
	CSCDps16AdpsCalContainer *adpsContainer = *adpsItor;
	adpsContainer->printAdcCal ( oStream );
    }

    displayVforceCalHeader ( oStream, "Voltage force Calibration"  );
    for ( ADpsCalContainersList::iterator adpsItor = m_dpsCalContainers.begin( );
	  adpsItor != m_dpsCalContainers.end ( ); ++adpsItor ) {
	CSCDps16AdpsCalContainer *adpsContainer = *adpsItor;
	adpsContainer->printVforceCal ( oStream );
    }

    displayVforceCalHeader ( oStream, "Current Clamp Calibration"  );
    for ( ADpsCalContainersList::iterator adpsItor = m_dpsCalContainers.begin( );
	  adpsItor != m_dpsCalContainers.end ( ); ++adpsItor ) {
	CSCDps16AdpsCalContainer *adpsContainer = *adpsItor;
	adpsContainer->printIClampCal ( oStream );
    }

    displayImeasureCalHeader1 ( oStream, "200 uA Current Calibration", "2 mA Current Calibration" );
    for ( ADpsCalContainersList::iterator adpsItor = m_dpsCalContainers.begin( );
	  adpsItor != m_dpsCalContainers.end ( ); ++adpsItor ) {
	CSCDps16AdpsCalContainer *adpsContainer = *adpsItor;
	adpsContainer->printImeasCal ( oStream, 0 );
    }

    displayImeasureCalHeader1 ( oStream, "200 mA Current Calibration", "2 A Current Calibration" );
    for ( ADpsCalContainersList::iterator adpsItor = m_dpsCalContainers.begin( );
	  adpsItor != m_dpsCalContainers.end ( ); ++adpsItor ) {
	CSCDps16AdpsCalContainer *adpsContainer = *adpsItor;
	adpsContainer->printImeasCal ( oStream, 1 );
    }

    oStream << std::endl << std::endl;

}

/*********************************************************************
 *
 */
void CSCDps16CalContainer::setCalsToDefaultValues ( )
{
    m_vRefCal->setToDefault ( );
    m_rRefCal->setToDefault ( );

    for ( ADpsCalContainersList::iterator adpsItor = m_dpsCalContainers.begin( );
	  adpsItor != m_dpsCalContainers.end ( ); ++adpsItor ) {
	CSCDps16AdpsCalContainer *adpsContainer = *adpsItor;
	adpsContainer->setCalsToDefaultValues (  );
    }
}

/*********************************************************************
 *
 */
void CSCDps16CalContainer::initCal ( bool saveCalData )
{
    setCalsToDefaultValues ( );
  
    if ( saveCalData ) writeCalToEeprom ( );
}

/*********************************************************************
 *
 */
void CSCDps16CalContainer::writeCalToEeprom ( )
{
    EpromAddressValueMap calAdrsValueMap;

    writePreamble ( );
    writeNistCal ( );

    for ( ADpsCalContainersList::iterator adpsItor = m_dpsCalContainers.begin( );
	  adpsItor != m_dpsCalContainers.end ( ); ++adpsItor ) {
	calAdrsValueMap.clear( ) ;

	CSCDps16AdpsCalContainer *adpsContainer = *adpsItor;
	adpsContainer->getEpromCalValuesAndAddress ( calAdrsValueMap );

	m_dpsEeprom->writeToEeprom ( calAdrsValueMap );
    }

}

/*********************************************************************
 *
 */
void CSCDps16CalContainer::writePreamble ( )
{
    EpromAddressValueMap calAdrsValueMap;

    calAdrsValueMap [ Dps16CalDirCalDataReady ] = Dps16Cal::calDataReadyInEPROM;

    // Denotes date 3-28-04
    calAdrsValueMap [ Dps16CalDirCalDataEEPROMDate ] = Dps16Cal::calEEPROMDate;

    unsigned int chkSum = (calAdrsValueMap[ 0 ] + calAdrsValueMap[ 1 ] ) & 0xFFFF;

    calAdrsValueMap [ Dps16CalDirChkSum ] = chkSum;

    calAdrsValueMap [ Dps16CalDirCalRev ] = Dps16Cal::calDataRevision;

    calAdrsValueMap [ Dps16CalDirNistCalStart ] = nistRefStart;
    calAdrsValueMap [ Dps16CalDirADpsCalSize ]  = dpsElementCalMemSize;
    calAdrsValueMap [ Dps16CalDirADpsCalStart ] = Dps16Cal::dpsCalPreambleSize;

    m_dpsEeprom->writeToEeprom ( calAdrsValueMap );
}

/*********************************************************************
 *
 */
void CSCDps16CalContainer::setAdcCalDate ( unsigned int dpssCaled )
{
    for ( int dpsNum = 0 ; dpsNum < dps16::numPhysicalDPS ; ++dpsNum ) {
	if ( ( dpssCaled & ( 1 << dpsNum ) ) == 0 ) continue;
	CSCDps16AdpsCalContainer *adpsContainer = m_dpsCalContainers[ dpsNum ];
	adpsContainer->setAdcCalDate ( );
    }
}

/*********************************************************************
 *
 */
void CSCDps16CalContainer::setVforceCalDate ( unsigned int dpssCaled )
{
    for ( int dpsNum = 0 ; dpsNum < dps16::numPhysicalDPS ; ++dpsNum ) {
	if ( ( dpssCaled & ( 1 << dpsNum ) ) == 0 ) continue;
	CSCDps16AdpsCalContainer *adpsContainer = m_dpsCalContainers[ dpsNum ];
	adpsContainer->setVforceCalDate ( );
    }
}

/*********************************************************************
 *
 */
void CSCDps16CalContainer::setIClampCalDate ( unsigned int dpssCaled )
{
    for ( int dpsNum = 0 ; dpsNum < dps16::numPhysicalDPS ; ++dpsNum ) {
	if ( ( dpssCaled & ( 1 << dpsNum ) ) == 0 ) continue;
	CSCDps16AdpsCalContainer *adpsContainer = m_dpsCalContainers[ dpsNum ];
	adpsContainer->setIClampCalDate ( );
    }
}

/*********************************************************************
 *
 */
void CSCDps16CalContainer::setImeasureCalDate ( unsigned int dpssCaled )
{
    for ( int dpsNum = 0 ; dpsNum < dps16::numPhysicalDPS ; ++dpsNum ) {
	if ( ( dpssCaled & ( 1 << dpsNum ) ) == 0 ) continue;
	CSCDps16AdpsCalContainer *adpsContainer = m_dpsCalContainers[ dpsNum ];
	adpsContainer->setImeasureCalDate ( );
    }
}

/*********************************************************************
 *
 */
void CSCDps16CalContainer::setNistRref ( double ref3ohm,  double ref30ohm,
					 double ref3Kohm, double ref30Kohm)
{
    m_rRefCal->setCalValues ( ref3ohm, ref30ohm, ref3Kohm, ref30Kohm);
}

/*********************************************************************
 *
 */
void CSCDps16CalContainer::getNistRref ( double& ref3ohm,  double& ref30ohm,
					 double& ref3Kohm, double& ref30Kohm) const
{
    m_rRefCal->getCalValues ( ref3ohm, ref30ohm, ref3Kohm, ref30Kohm);
}

/*********************************************************************
 *
 */
void CSCDps16CalContainer::setNistVref ( double ref3v, 
					 double refGrnd )
{
    m_vRefCal->setCalValues ( ref3v, refGrnd );
}

/*********************************************************************
 *
 */
void CSCDps16CalContainer::getNistVref ( double& ref3v, 
					 double& refGrnd ) const
{
    m_vRefCal->getCalValues ( ref3v, refGrnd );
}

/*********************************************************************
 *
 */
void CSCDps16CalContainer::setNistCalDate ( unsigned int dpssCaled )
{
    m_vRefCal->setCalDate ( );
    m_rRefCal->setCalDate ( );
}

void CSCDps16CalContainer::writeNistCal ( )
{
    EpromAddressValueMap calAdrsValueMap;

    m_vRefCal->getEpromCalValuesAndAddress ( calAdrsValueMap );
    m_rRefCal->getEpromCalValuesAndAddress ( calAdrsValueMap );

    m_dpsEeprom->writeToEeprom ( calAdrsValueMap );
}

/*********************************************************************
 *
 */
void CSCDps16CalContainer::setAdcCal ( const std::vector<double>& v4AdcGainCal, 
					    const std::vector<double>& v4AdcOffsetCal, 
					    const std::vector<double>& v8AdcGainCal, 
					    const std::vector<double>& v8AdcOffsetCal )

{

    for ( size_t i = 0 ; i < m_dpsCalContainers.size ( ); i++ ) {
	CSCDps16AdpsCalContainer *adpsContainer = m_dpsCalContainers[ i ];
	adpsContainer->setAdcCal ( v4AdcGainCal[ i ], v4AdcOffsetCal[ i ],
					v8AdcGainCal[ i ], v8AdcOffsetCal[ i ]);
    }

}

/*********************************************************************
 *
 */
void CSCDps16CalContainer::getAdcCal ( int dpsNum,
					    double& v4AdcGainCal, 
					    double& v4AdcOffsetCal, 
					    double& v8AdcGainCal, 
					    double& v8AdcOffsetCal ) const

{
    CSCDps16AdpsCalContainer *adpsContainer = m_dpsCalContainers[ dpsNum ];

    adpsContainer->getAdcCal ( v4AdcGainCal, v4AdcOffsetCal,
				    v8AdcGainCal, v8AdcOffsetCal );
}


void CSCDps16CalContainer::getAdcCal ( std::vector<double>& v4AdcGainCal, 
					    std::vector<double>& v4AdcOffsetCal, 
					    std::vector<double>& v8AdcGainCal, 
					    std::vector<double>& v8AdcOffsetCal ) const
{
    double v4gain;
    double v4offset;
    double v8gain;
    double v8offset;

    for ( size_t dpsNum = 0 ; dpsNum < m_dpsCalContainers.size ( ); ++dpsNum ) {

	getAdcCal ( dpsNum, v4gain, v4offset, v8gain, v8offset );

	v4AdcGainCal.push_back ( v4gain );
	v4AdcOffsetCal.push_back ( v4offset );
	v8AdcGainCal.push_back ( v8gain );
	v8AdcOffsetCal.push_back ( v8offset );
    }

}

void CSCDps16CalContainer::writeAdcCal ( )
{
    for ( size_t i = 0 ; i < m_dpsCalContainers.size ( ); i++ ) {
	CSCDps16AdpsCalContainer *adpsContainer = m_dpsCalContainers[ i ];
	adpsContainer->writeAdcCal ( *m_dpsEeprom );
    }

}


/*********************************************************************
 *
 */
void CSCDps16CalContainer::setVforceCal ( const std::vector<double>& vForceGain, 
					  const std::vector<double>& vForceOffset )
{
    for ( size_t dpsNum = 0 ; dpsNum < m_dpsCalContainers.size ( ); ++dpsNum ) {

	CSCDps16AdpsCalContainer *adpsContainer = m_dpsCalContainers[ dpsNum ];

	adpsContainer->setVforceCal ( vForceGain[ dpsNum ], vForceOffset[ dpsNum ] );

    }

}


/*********************************************************************
 *
 */
void CSCDps16CalContainer::getVforceCal ( int dpsNum,
					  double& vForceGain, 
					  double& vForceOffset ) const
{

    CSCDps16AdpsCalContainer *adpsContainer = m_dpsCalContainers[ dpsNum ];

    adpsContainer->getVforceCal ( vForceGain, vForceOffset );

}

void CSCDps16CalContainer::getVforceCal ( std::vector<double>& vForceGain, 
					  std::vector<double>& vForceOffset ) const
{

    for ( size_t dpsNum = 0 ; dpsNum < m_dpsCalContainers.size ( ); ++dpsNum ) {
	double gain;
	double offset;
	getVforceCal ( dpsNum, gain, offset );

	vForceGain.push_back ( gain );
	vForceOffset.push_back ( offset );
    }

}

/*********************************************************************
 *
 */
void CSCDps16CalContainer::setIClampCal ( const std::vector<double>& iClampGain, 
					  const std::vector<double>& iClampOffset )
{
    for ( size_t dpsNum = 0 ; dpsNum < m_dpsCalContainers.size ( ); ++dpsNum ) {

	CSCDps16AdpsCalContainer *adpsContainer = m_dpsCalContainers[ dpsNum ];

	adpsContainer->setIClampCal ( iClampGain[ dpsNum ], iClampOffset[ dpsNum ] );

    }

}


/*********************************************************************
 *
 */
void CSCDps16CalContainer::getIClampCal ( int dpsNum,
					  double& iClampGain, 
					  double& iClampOffset ) const
{

    CSCDps16AdpsCalContainer *adpsContainer = m_dpsCalContainers[ dpsNum ];

    adpsContainer->getIClampCal ( iClampGain, iClampOffset );

}

void CSCDps16CalContainer::getIClampCal ( std::vector<double>& iClampGain, 
					  std::vector<double>& iClampOffset ) const
{

    for ( size_t dpsNum = 0 ; dpsNum < m_dpsCalContainers.size ( ); ++dpsNum ) {
	double gain;
	double offset;
	getIClampCal ( dpsNum, gain, offset );

	iClampGain.push_back ( gain );
	iClampOffset.push_back ( offset );
    }

}

/*********************************************************************
 *
 */
void CSCDps16CalContainer::writeVforceCal ( )
{
    for ( size_t i = 0 ; i < m_dpsCalContainers.size ( ); i++ ) {
	CSCDps16AdpsCalContainer *adpsContainer = m_dpsCalContainers[ i ];
	adpsContainer->writeVforceCal ( *m_dpsEeprom );
    }

}

/*********************************************************************
 *
 */
void CSCDps16CalContainer::writeIClampCal ( )
{
    for ( size_t i = 0 ; i < m_dpsCalContainers.size ( ); i++ ) {
	CSCDps16AdpsCalContainer *adpsContainer = m_dpsCalContainers[ i ];
	adpsContainer->writeIClampCal ( *m_dpsEeprom );
    }

}

/*********************************************************************
 *
 */
void CSCDps16CalContainer::setAdpsImeasureSgmentCal ( int dpsNum,
						      dps16::MeasSourceCal currentRange,
						      const std::vector<double>& gain,
						      const std::vector<double>& offset,
						      const std::vector<double>& boundary )
{
    m_dpsCalContainers[ dpsNum ]->setImeasureSgmentCal ( currentRange, gain,
							 offset, boundary );
}

void CSCDps16CalContainer::getAdpsImeasureSgmentCal ( int dpsNum,
						      dps16::MeasSourceCal currentRange,
						      std::vector<double>& gain,
						      std::vector<double>& offset,
						      std::vector<double>& boundary ) const
{
    m_dpsCalContainers[ dpsNum ]->getImeasureSgmentCal ( currentRange, gain,
							 offset, boundary );
}

void gateDate ( int& date )
{
    struct timeval time;
    struct timezone tzone;
    gettimeofday ( &time, &tzone ); 
}

void CSCDps16CalContainer::writeImeasureCal ( )
{
    int date;
    gateDate ( date ); 
    for ( size_t i = 0 ; i < m_dpsCalContainers.size ( ); i++ ) {
	CSCDps16AdpsCalContainer* adpsContainer = m_dpsCalContainers[ i ];
	adpsContainer->writeImeasureCal ( *m_dpsEeprom );
    }
}


/*********************************************************************
 *
 */
Dps16CalStatus CSCDps16CalContainer::readCal ( )
{
    EpromValueList calData;

    m_dpsEeprom->readFromEeprom ( calData, 0, Dps16Cal::dpsCalDataSize );

    m_vRefCal->setCalValuesFromEprom ( calData );
    m_rRefCal->setCalValuesFromEprom ( calData );

    for ( size_t dpsNum = 0 ; dpsNum < m_dpsCalContainers.size ( ); ++dpsNum ) {
	CSCDps16AdpsCalContainer *adpsContainer = m_dpsCalContainers[ dpsNum ];
	adpsContainer->setCalValuesFromEprom ( calData );
    }

    return m_calStatus;
}



