// Rf16APIWrap.cpp: implementation of the CRf16APIWrap class.
//
//////////////////////////////////////////////////////////////////////

#include "StdAfx.h"
#include "TestExecApi.h"
#include "Rf16APIWrap.h"
#include "Rf16/Rf16IDriver.h"
#include "Rf16/Rf16Reg.h"
#include "Output.h"
#include "APIMap.h"
#include "CAPIServer.h"

const char *BWs[] = {"RF16_100HZ_BW", "RF16_300HZ_BW", "RF16_1KHZ_BW", "RF16_3KHZ_BW", "RF16_10KHZ_BW", "RF16_30KHZ_BW", "RF16_100KHZ_BW", "RF16_300KHZ_BW", "RF16_USER_BW"};
const char *MTs[] = {"RF16_SCALAR", "RF16_TIME", "RF16_FREQ"};
const char *MMs[] = {"RF16_SCALAR_MODE", "RF16_INCIDENT_MODE", "RF16_REFLECT_MODE"};

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CRf16APIWrap::CRf16APIWrap()
{
}

CRf16APIWrap::~CRf16APIWrap()
{
}


void CRf16APIWrap::AddAPItoMap( CAPIMap &apimap )
{
	apimap.insert( FuncMap::value_type("Rf16Source",(FuncPointer)Source) );
	apimap.insert( FuncMap::value_type("Rf16SourceTwoTone",(FuncPointer)SourceTwoTone) );
	apimap.insert( FuncMap::value_type("Rf16MeasureSetup",(FuncPointer)MeasureSetup) );
	apimap.insert( FuncMap::value_type("Rf16Measure",(FuncPointer)Measure) );
	apimap.insert( FuncMap::value_type("Rf16MeasureAvg",(FuncPointer)MeasureAvg) );
	apimap.insert( FuncMap::value_type("Rf16MeasureArray",(FuncPointer)MeasureArray) );
	apimap.insert( FuncMap::value_type("Rf16ConnectSource",(FuncPointer)ConnectSource) );
	apimap.insert( FuncMap::value_type("Rf16ConnectMeasure",(FuncPointer)ConnectMeasure) );
	apimap.insert( FuncMap::value_type("Rf16DisconnectMeasure",(FuncPointer)DisconnectMeasure) );
	apimap.insert( FuncMap::value_type("Rf16SetPortAttenuation",(FuncPointer)SetPortAttenuation) );
	apimap.insert( FuncMap::value_type("Rf16MeasureSetupPortIF",(FuncPointer)MeasureSetupPortIF) );
	apimap.insert( FuncMap::value_type("Rf16SetManualBandwidth",(FuncPointer)SetManualBandwidth) );
	apimap.insert( FuncMap::value_type("Rf16MeasureSparamSetup",(FuncPointer)MeasureSparamSetup) );
	apimap.insert( FuncMap::value_type("Rf16MeasureSparam",(FuncPointer)MeasureSparam) );
	apimap.insert( FuncMap::value_type("Rf16NoiseSource",(FuncPointer)NoiseSource) );
	apimap.insert( FuncMap::value_type("Rf16Modulation",(FuncPointer)Modulation) );
}


bool CRf16APIWrap::Source( const char *buf, CAPIServer &APIServer )
{
	int port;
	double freq;
	float level;
	bool sts = false;

	if ( sscanf(buf, "%d %f %lf", &port, &level, &freq) == 3 )
		sts = Rf16Source( RF16_PORT(port-1), level, freq ) == STISTATUS_OK;

	APIServer.SendStatus( sts );
	COutput::LogFormatted( COutput::vlCommand, "Source(port%d, %gdBm, %gHz)", port, level, freq );

	return sts;
}

bool CRf16APIWrap::SourceTwoTone( const char *buf, CAPIServer &APIServer )
{
	int port;
	double freq, freq2;
	float level, level2;
	bool sts = false;

	if ( sscanf(buf, "%d %f %lf %f %lf", &port, &level, &freq, &level2, &freq2) == 5 )
		sts = Rf16SourceTwoTone( RF16_PORT(port-1), level, freq, level2, freq2 ) == STISTATUS_OK;

	APIServer.SendStatus( sts );
	COutput::LogFormatted( COutput::vlCommand, "SourceTwoTone(port%d, %gdBm, %gHz, %gdBm, %gHz)", port, level, freq, level2, freq2 );
	return sts;
}

bool CRf16APIWrap::MeasureSetup( const char *buf, CAPIServer &APIServer )
{
	int port;
	double freq;
	float level;
	RF16_BANDWIDTH bw;
	RF16_MEASTYPE type;
	RF16_MEASMODE mode;
	bool sts = false;

	if ( sscanf(buf, "%d %f %lf %d %d %d", &port, &level, &freq, &bw, &type, &mode) == 6 )
		sts = Rf16MeasureSetup( RF16_PORT(port-1), level, freq, bw, type, mode ) == STISTATUS_OK;

	APIServer.SendStatus( sts );
	COutput::LogFormatted( COutput::vlCommand, "MeasureSetup(port%d, %gdBm, %gHz, %s, %s, %s)", port, level, freq, BWs[bw], MTs[type], MMs[mode]);
	return sts;
}

bool CRf16APIWrap::Measure( const char *buf, CAPIServer &APIServer )
{
	int port;
	float val = 0.0;

    if ( sscanf(buf, "%d", &port) == 1 )
		val = Rf16Measure( RF16_PORT(port-1) );

	APIServer.SendValue( val );
	COutput::LogFormatted( COutput::vlCommand, "Measure(port%d)", port );

	return true;
}

bool CRf16APIWrap::MeasureAvg( const char *buf, CAPIServer &APIServer )
{
	int port, count;
	float val = 0.0;

    if (sscanf(buf, "%d %d", &port, &count) == 2 )
		val = Rf16MeasureAvg( RF16_PORT(port-1), count );

	APIServer.SendValue( val );
	COutput::LogFormatted( COutput::vlCommand, "MeasureAvg(port%d, %d)", port, count );

	return true;
}

bool CRf16APIWrap::MeasureArray( const char *buf, CAPIServer &APIServer )
{
	int port;
	long ret_false = 0;

    if (sscanf(buf, "%d", &port) != 1 )
	{
		APIServer.SendClient( (const char*)&ret_false, sizeof(long) );
		return false;
	}

	const StiRf16Shadow *shadow = Rf16GetShadow();
	
	if ( !shadow )
	{
		APIServer.SendClient( (const char*)&ret_false, sizeof(long) );
		return false;
	}

	RF16_MEASTYPE measType = const_cast<StiRf16Shadow*>(shadow)->GetDigMeasType();
	unsigned long pnts = const_cast<StiRf16Shadow*>(shadow)->GetDigPoints();

	if ( measType == RF16_FREQ )
		pnts /= 2;

	if ( !pnts )
	{
		APIServer.SendClient( (const char*)&ret_false, sizeof(long) );
		return false;
	}

	const unsigned long sz = sizeof(long)+pnts*sizeof(float);
	char *response = new char[sz];
	((long*)response)[0] = pnts*sizeof(float);	// number of bytes to be sent
	float *data = (float*)&response[sizeof(long)];

	bool sts = Rf16MeasureArray( RF16_PORT (port-1), data ) == STISTATUS_OK;
	
	if ( !sts )
		APIServer.SendClient( response, sz );
	else
		APIServer.SendClient( (const char*)&ret_false, sizeof(long) );

	COutput::LogFormatted( COutput::vlCommand, "MeasureArray(port%d)", port );

	delete[] response;
	return sts;
}

bool CRf16APIWrap::ConnectSource( const char *buf, CAPIServer &APIServer )
{
	int port;
	RF16_GENMODE mode;
	bool sts = false;

    if (sscanf(buf, "%d %d", &mode, &port) == 2 )
		sts = Rf16ConnectSource( mode, RF16_PORT(port-1) ) == STISTATUS_OK;

	APIServer.SendStatus( sts );
	COutput::LogFormatted( COutput::vlCommand, "ConnectSource(%d port%d)", mode, port );

	return sts;
}

bool CRf16APIWrap::ConnectMeasure( const char *buf, CAPIServer &APIServer )
{
	int port;
	RF16_MEASMODE mode;
	bool sts = false;

    if (sscanf(buf, "%d %d", &port, &mode) == 2 )
		sts = Rf16ConnectMeasure( RF16_PORT(port-1), mode ) == STISTATUS_OK;

	APIServer.SendStatus( sts );
	COutput::LogFormatted( COutput::vlCommand, "ConnectMeasure(port%d %d)", port, mode );

	return sts;
}

bool CRf16APIWrap::DisconnectMeasure( const char *buf, CAPIServer &APIServer )
{
	int port;
	bool sts = false;

	if ( sscanf(buf, "%d", &port) == 1 )
		sts = Rf16DisconnectMeasure( RF16_PORT(port-1) ) == STISTATUS_OK;

	APIServer.SendStatus( sts );
	COutput::LogFormatted( COutput::vlCommand, "DisconnectMeasure(port%d)", port );

	return sts;
}

bool CRf16APIWrap::SetPortAttenuation( const char *buf, CAPIServer &APIServer )
{
	int port;
	RF16_PORT_ATTEN atten;
	RF16_PORT_AMP amp;
	bool sts = false;

	if ( sscanf(buf, "%d %d %d", &port, &atten, &amp) == 3 )
		sts = Rf16SetPortAtten( RF16_PORT(port-1), atten, amp ) == STISTATUS_OK;

	APIServer.SendStatus( sts );
	COutput::LogFormatted( COutput::vlCommand, "SetPortAttenuation(port%d, %d, %d)", port, atten, amp );

	return sts;
}

bool CRf16APIWrap::MeasureSetupPortIF( const char *buf, CAPIServer &APIServer )
{
	int port;
	RF16_PORTMODE portMode;
	float gain;
	double freq;
	RF16_BANDWIDTH bw;
	RF16_MEASTYPE measType;
	RF16_MEASMODE measMode;
	bool sts = false;

	if ( sscanf(buf, "%d %d %f %lf %d %d %d", &port, &portMode, &gain, &freq, &bw, &measType, &measMode) == 7 )
		sts = Rf16MeasureSetupPortIF( RF16_PORT(port-1), portMode, gain, freq, bw, measType, measMode ) == STISTATUS_OK;

	APIServer.SendStatus( sts );
	COutput::LogFormatted( COutput::vlCommand, "MeasureSetupPortIF(port%d, %d, %fdBm, %lfHz, %d, %d, %d)", port, portMode, gain, freq, bw, measType, measMode );

	return sts;
}

bool CRf16APIWrap::SetManualBandwidth( const char *buf, CAPIServer &APIServer )
{
	double loOffset, sampleFreq;
	RF16_MSB_FILTER filter;
	unsigned int freqBin, points;
	bool sts = true;

	if ( sscanf(buf, "%lf %lf %d %d %d", &loOffset, &sampleFreq, &filter, &freqBin, &points) == 5 )
		Rf16SetManualBandwidth( loOffset, sampleFreq, filter, freqBin, points );
	else
		sts = false;

	APIServer.SendStatus( sts );
	COutput::LogFormatted( COutput::vlCommand, "SetManualBandwidth(%lfHz, %lfHz, %d, %d, %d)", loOffset, sampleFreq, filter, freqBin, points );

	return sts;
}

bool CRf16APIWrap::MeasureSparamSetup( const char *buf, CAPIServer &APIServer )
{
	int sPort, mPort;
	float sourceLevel, dut_gain;
	double freq;
	bool sts = false;

	if ( sscanf(buf, "%d %d %f %lf %f", &sPort, &mPort, &sourceLevel, &freq, &dut_gain) == 5 )
		sts = Rf16MeasureSparamSetup( RF16_PORT(sPort-1), RF16_PORT(mPort-1), sourceLevel, freq, dut_gain ) == STISTATUS_OK;

	APIServer.SendStatus( sts );
	COutput::LogFormatted( COutput::vlCommand, "MeasureSparamSetup(port%d, port%d, %fdBm, %lfHz, %fdB)", sPort, mPort, sourceLevel, freq, dut_gain );

	return sts;
}

bool CRf16APIWrap::MeasureSparam( const char *buf, CAPIServer &APIServer )
{
	RF16_SPARAM_FORMAT mode;
	const unsigned long sz = sizeof(long)+8*sizeof(float);
	char response[sz] = {0};

	if ( sscanf(buf, "%d", &mode) != 1 )
	{
		APIServer.SendClient( response, sizeof(long) );
		return false;
	}

	float *data = (float*)&response[sizeof(long)];

	bool sts = Rf16MeasureSparam( data, mode ) == STISTATUS_OK;
	
	if ( sts )
	{
		((long*)response)[0] = 8*sizeof(float);	// number of bytes to be sent
		APIServer.SendClient( response, sz );
	} else
		APIServer.SendClient( response, sizeof(long) );

	COutput::LogFormatted( COutput::vlCommand, "MeasureSparam(%d)", mode );

	return sts;
}

bool CRf16APIWrap::NoiseSource( const char *buf, CAPIServer &APIServer )
{
	int port;
	bool bOn = true, sts = false;

	int retval = sscanf( buf, "%d %d", &port, &bOn );

	if ( retval == 1  ||  retval == 2 )
		if ( bOn )
			sts = Rf16NoiseSourceOn( RF16_PORT(port-1) ) == STISTATUS_OK;
		else
			sts = Rf16NoiseSourceOff( RF16_PORT(port-1) ) == STISTATUS_OK;

	APIServer.SendStatus( sts );
	COutput::LogFormatted( COutput::vlCommand, "NoiseSource(port%d, %s)", port, bOn ? "on" : "off" );

	return sts;
}

bool CRf16APIWrap::Modulation( const char *buf, CAPIServer &APIServer )
{
	int port;
	RF16_GENMODE mode;
	bool bOn = true, sts = false;

	int retval = sscanf( buf, "%d %d %d", &port, &mode, &bOn );

	if ( retval == 2  ||  retval == 3 )
		if ( bOn )
			sts = Rf16EnableModulation( RF16_PORT(port-1), mode ) == STISTATUS_OK;
		else
			sts = Rf16DisableModulation( RF16_PORT(port-1), mode ) == STISTATUS_OK;

	APIServer.SendStatus( sts );
	COutput::LogFormatted( COutput::vlCommand, "Modulation(port%d, %d, %sable)", port, mode, bOn ? "en" : "dis" );

	return sts;
}
