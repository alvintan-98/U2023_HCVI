#include "TC_calData.h"

using namespace std;

//##ModelId=40212D92010A
TC_calData::TC_calData()
{
	m_offset = 0;
	m_rate = 0;
	m_offsetVariance = 0;
}

//##ModelId=40212D920132
TC_calData::~TC_calData()
{
}

//##ModelId=47555A750708
void 
TC_calData::setOffset( double offset )
{
	m_offset = offset;
	return;	
}

//##ModelId=327775770708
void 
TC_calData::setOffsetVariance( double variance )
{
	m_offsetVariance = variance;
	return;
}

//##ModelId=4023F2FA0310
void 
TC_calData::setOffsetStdDev( double stdDev )
{
	m_offsetStdDev = stdDev;
	return;
}

//##ModelId=677757770708
void 
TC_calData::setRate( double rate )
{
	m_rate = rate;
	return;
}

//##ModelId=3724577B0708
double 
TC_calData::getRate_d()
{
	return( m_rate );
}

//##ModelId=337257170708
double 
TC_calData::getOffset_d()
{
	return( m_offset );
}

//##ModelId=774711720708
double 
TC_calData::getOffsetVariance_d()
{
	return( m_offsetVariance );
}

//##ModelId=4023F2FA0389
double 
TC_calData::getOffsetStdDev_d()
{
	return( m_offsetStdDev );
}

//##ModelId=4023F2FA036A
double 
TC_calData::getOff1_d()
{
	return( m_off1 );
}

//##ModelId=4023F2FA02DE
void 
TC_calData::setOff1( double offset)
{
	m_off1 = offset;
	return;
}

