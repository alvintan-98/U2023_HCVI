// OviAPIWrap.cpp: implementation of the COviAPIWrap class.
//
//////////////////////////////////////////////////////////////////////

#include "StdAfx.h"
#include "OviAPIWrap.h"
#include "Ovi/OviIDriver.h"
#include "Output.h"
#include "APIMap.h"
#include "CAPIServer.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

COviAPIWrap::COviAPIWrap()
{
}

COviAPIWrap::~COviAPIWrap()
{
}


void COviAPIWrap::AddAPItoMap( CAPIMap &apimap )
{
	apimap.insert( FuncMap::value_type("ViSetVoltage",(FuncPointer)SetVoltage) );
	apimap.insert( FuncMap::value_type("ViSetCurrent",(FuncPointer)SetCurrent) );
	apimap.insert( FuncMap::value_type("ViSetVoltageRange",(FuncPointer)SetVoltageRange) );
	apimap.insert( FuncMap::value_type("ViSetCurrentRange",(FuncPointer)SetCurrentRange) );
	apimap.insert( FuncMap::value_type("ViGate",(FuncPointer)Gate) );
	apimap.insert( FuncMap::value_type("ViConnect",(FuncPointer)Connect) );
	apimap.insert( FuncMap::value_type("ViConnectAnalog",(FuncPointer)ConnectAnalog) );
	apimap.insert( FuncMap::value_type("ViDisconnect",(FuncPointer)Disconnect) );
	apimap.insert( FuncMap::value_type("ViMeasureVoltage",(FuncPointer)MeasureVoltage) );
	apimap.insert( FuncMap::value_type("ViMeasureCurrent",(FuncPointer)MeasureCurrent) );
	apimap.insert( FuncMap::value_type("ViMeasureDifferential",(FuncPointer)MeasureDifferential) );
	apimap.insert( FuncMap::value_type("ViMeasureAverageVoltage",(FuncPointer)MeasureAverageVoltage) );
	apimap.insert( FuncMap::value_type("ViMeasureAverageCurrent",(FuncPointer)MeasureAverageCurrent) );
	apimap.insert( FuncMap::value_type("ViMeasureAverageDifferential",(FuncPointer)MeasureAverageDifferential) );
}

bool COviAPIWrap::SetVoltage( const char *buf, CAPIServer &APIServer )
{
	int slot, pin;
	double forceVoltage, iClampHi, iClampLo;
    VI_RANGES vRange, clampRange;
	VI_CONTROL_MODE bw;
	bool sts = false;

	if ( sscanf(buf, "%d %d %lf %lf %lf %d %d %d", &slot, &pin, &forceVoltage, &iClampHi, &iClampLo, &vRange, &clampRange, &bw) == 8 )
		sts = ViSetVoltage(slot, pin, forceVoltage, iClampHi, iClampLo, vRange, clampRange, bw) == STISTATUS_OK;

	APIServer.SendStatus( sts );
	COutput::LogFormatted( COutput::vlCommand, "SetVoltage(slot%d, pin%d, %lfV, %lfA, %lfA, %d, %d, %d)", slot, pin, forceVoltage, iClampHi, iClampLo, vRange, clampRange, bw );

	return sts;
}

bool COviAPIWrap::SetCurrent( const char *buf, CAPIServer &APIServer )
{
	int slot, pin;
	double forceCurrent, vClampHi, vClampLo;
    VI_RANGES vRange, clampRange;
	VI_CONTROL_MODE bw;
	bool sts = false;

	if ( sscanf(buf, "%d %d %lf %lf %lf %d %d %d", &slot, &pin, &forceCurrent, &vClampHi, &vClampLo, &vRange, &clampRange, &bw) == 8 )
		sts = ViSetCurrent(slot, pin, forceCurrent, vClampHi, vClampLo, vRange, clampRange, bw) == STISTATUS_OK;

	APIServer.SendStatus( sts );
	COutput::LogFormatted( COutput::vlCommand, "SetCurrent(slot%d, pin%d, %lfA, %lfV, %lfV, %d, %d, %d)", slot, pin, forceCurrent, vClampHi, vClampLo, vRange, clampRange, bw );

	return sts;
}

bool COviAPIWrap::SetVoltageRange( const char *buf, CAPIServer &APIServer )
{
	int slot, pin;
    VI_RANGES vRange, clampRange;
	VI_CONTROL_MODE bw;
	bool sts = false;

	if ( sscanf(buf, "%d %d %d %d %d", &slot, &pin, &vRange, &clampRange, &bw) == 5 )
		sts = ViSetVoltageRange(slot, pin, vRange, clampRange, bw) == STISTATUS_OK;

	APIServer.SendStatus( sts );
	COutput::LogFormatted( COutput::vlCommand, "SetVoltageRange(slot%d, pin%d, %d, %d, %d)", slot, pin, vRange, clampRange, bw );

	return sts;
}

bool COviAPIWrap::SetCurrentRange( const char *buf, CAPIServer &APIServer )
{
	int slot, pin;
    VI_RANGES iRange, measureRange;
	VI_CONTROL_MODE bw;
	bool sts = false;

	if ( sscanf(buf, "%d %d %d %d %d", &slot, &pin, &iRange, &measureRange, &bw) == 5 )
		sts = ViSetCurrentRange(slot, pin, iRange, measureRange, bw) == STISTATUS_OK;

	APIServer.SendStatus( sts );
	COutput::LogFormatted( COutput::vlCommand, "SetCurrentRange(slot%d, pin%d, %d, %d, %d)", slot, pin, iRange, measureRange, bw );

	return sts;
}

bool COviAPIWrap::Gate( const char *buf, CAPIServer &APIServer )
{
	int slot, pin;
	bool bOn = true;
	int retval = sscanf( buf, "%d %d %d", &slot, &pin, &bOn );
	bool sts = false;

	if ( retval == 2  ||  retval == 3 )
		if ( bOn )
			sts = ViGateOn( slot, pin, FALSE ) == STISTATUS_OK;
		else
			sts = ViGateOff( slot, pin, FALSE ) == STISTATUS_OK;

	APIServer.SendStatus( sts );
	COutput::LogFormatted( COutput::vlCommand, "Gate(slot%d, pin%d, %s)", slot, pin, bOn ? "on" : "off" );

	return sts;
}

bool COviAPIWrap::Connect( const char *buf, CAPIServer &APIServer )
{
	int slot, pin;
	VI_CONNECTION_MODE mode;
	VI_SWITCH_MODE gate;
	bool sts = false;

	if ( sscanf(buf, "%d %d %d %d", &slot, &pin, &mode, &gate) == 4 )
		sts = ViConnect(slot, pin, mode, gate) == STISTATUS_OK;

	APIServer.SendStatus( sts );
	COutput::LogFormatted( COutput::vlCommand, "Connect(slot%d, pin%d, %d, %d)", slot, pin, mode, gate );

	return sts;
}

bool COviAPIWrap::ConnectAnalog( const char *buf, CAPIServer &APIServer )
{
	int slot, pin;
	VI_CONNECTION_MODE mode;
	VI_SWITCH_MODE gate;
	bool sts = false;

	if ( sscanf(buf, "%d %d %d %d", &slot, &pin, &mode, &gate) == 4 )
		sts = ViConnectAnalog(slot, pin, mode, gate) == STISTATUS_OK;

	APIServer.SendStatus( sts );
	COutput::LogFormatted( COutput::vlCommand, "ConnectAnalog(slot%d, pin%d, %d, %d)", slot, pin, mode, gate );

	return sts;
}

bool COviAPIWrap::Disconnect( const char *buf, CAPIServer &APIServer )
{
	int slot, pin;
	bool sts = false;

	if ( sscanf(buf, "%d %d", &slot, &pin) == 2 )
		sts = ViDisconnect(slot, pin) == STISTATUS_OK;

	APIServer.SendStatus( sts );
	COutput::LogFormatted( COutput::vlCommand, "Disconnect(slot%d, pin%d)", slot, pin );

	return sts;
}

bool COviAPIWrap::MeasureVoltage( const char *buf, CAPIServer &APIServer )
{
	int slot, pin, samples = 1;
	double period = SAMPLE_PERIOD_MINIMUM;
	long ret_false = 0;
	int retval = sscanf( buf, "%d %d %d %lf", &slot, &pin, &samples, &period );

	if ( retval < 2 )
	{
		APIServer.SendClient( (const char*)&ret_false, sizeof(long) );
		return false;
	}
	
	const unsigned long sz = sizeof(long)+samples*sizeof(float);
	char *response = new char[sz];
	((long*)response)[0] = samples*sizeof(float);	// number of bytes to send
	double *result = new double[samples];
	float *data = (float*)&response[sizeof(long)];

	bool sts = ViMeasureVoltage( slot, pin, result, samples, period ) == STISTATUS_OK;
	
	if ( sts )
	{
		for ( unsigned int i = 0;  i < samples;  data[i] = result[i++] );
		APIServer.SendClient( response, sz );
	} else
		APIServer.SendClient( (const char*)&ret_false, sizeof(long) );

	COutput::LogFormatted( COutput::vlCommand, "MeasureVoltage(slot%d, pin%d, %d, %lf)", slot, pin, samples, period );

	delete[] result;
	delete[] response;
	return sts;
}

bool COviAPIWrap::MeasureCurrent( const char *buf, CAPIServer &APIServer )
{
	int slot, pin, samples = 1;
	double period = SAMPLE_PERIOD_MINIMUM;
	long ret_false = 0;
	int retval = sscanf( buf, "%d %d %d %lf", &slot, &pin, &samples, &period );

	if ( retval < 2 )
	{
		APIServer.SendClient( (const char*)&ret_false, sizeof(long) );
		return false;
	}
	
	const unsigned long sz = sizeof(long)+samples*sizeof(float);
	char *response = new char[sz];
	((long*)response)[0] = samples*sizeof(float);	// number of bytes to send
	double *result = new double[samples];
	float *data = (float*)&response[sizeof(long)];

	bool sts = ViMeasureCurrent( slot, pin, result, samples, period ) == STISTATUS_OK;
	
	if ( sts )
	{
		for ( unsigned int i = 0;  i < samples;  data[i] = result[i++] );
		APIServer.SendClient( response, sz );
	} else
		APIServer.SendClient( (const char*)&ret_false, sizeof(long) );

	COutput::LogFormatted( COutput::vlCommand, "MeasureCurrent(slot%d, pin%d, %d, %lf)", slot, pin, samples, period );

	delete[] result;
	delete[] response;
	return sts;
}

bool COviAPIWrap::MeasureDifferential( const char *buf, CAPIServer &APIServer )
{
	int slot, pinHi, pinLo, samples = 1;
	double period = SAMPLE_PERIOD_MINIMUM;
	long ret_false = 0;
	int retval = sscanf( buf, "%d %d %d %d %lf", &slot, &pinHi, &pinLo, &samples, &period );

	if ( retval < 3 )
	{
		APIServer.SendClient( (const char*)&ret_false, sizeof(long) );
		return false;
	}
	
	const unsigned long sz = sizeof(long)+samples*sizeof(float);
	char *response = new char[sz];
	((long*)response)[0] = samples*sizeof(float);	// number of bytes to send
	double *result = new double[samples];
	float *data = (float*)&response[sizeof(long)];

	bool sts = ViMeasureDifferential( slot, pinHi, pinLo, result, samples, period ) == STISTATUS_OK;
	
	if ( sts )
	{
		for ( unsigned int i = 0;  i < samples;  data[i] = result[i++] );
		APIServer.SendClient( response, sz );
	} else
		APIServer.SendClient( (const char*)&ret_false, sizeof(long) );

	COutput::LogFormatted( COutput::vlCommand, "MeasureDifferential(slot%d, pin%d, pin%d, %d, %lf)", slot, pinHi, pinLo, samples, period );

	delete[] result;
	delete[] response;
	return sts;
}

bool COviAPIWrap::MeasureAverageVoltage( const char *buf, CAPIServer &APIServer )
{
	int slot, pin, samples;
	double period = SAMPLE_PERIOD_MINIMUM;
	float val = 0.0;

	if ( sscanf(buf, "%d %d %d %lf", &slot, &pin, &samples, &period) >= 3 )
		val = ViMeasureAverageVoltage( slot, pin, samples, period );
	
	APIServer.SendValue( val );
	COutput::LogFormatted( COutput::vlCommand, "MeasureAverageVoltage(slot%d, pin%d, %d, %lf)", slot, pin, samples, period );
	return true;
}

bool COviAPIWrap::MeasureAverageCurrent( const char *buf, CAPIServer &APIServer )
{
	int slot, pin, samples;
	double period = SAMPLE_PERIOD_MINIMUM;
	float val = 0.0;

	if ( sscanf(buf, "%d %d %d %lf", &slot, &pin, &samples, &period) >= 3 )
		val = ViMeasureAverageCurrent( slot, pin, samples, period );
	
	APIServer.SendValue( val );
	COutput::LogFormatted( COutput::vlCommand, "MeasureAverageCurrent(slot%d, pin%d, %d, %lf)", slot, pin, samples, period );
	return true;
}

bool COviAPIWrap::MeasureAverageDifferential( const char *buf, CAPIServer &APIServer )
{
	int slot, pinHi, pinLo, samples;
	double period = SAMPLE_PERIOD_MINIMUM;
	float val = 0.0;

	if ( sscanf(buf, "%d %d %d %d %lf", &slot, &pinHi, &pinLo, &samples, &period) >= 4 )
		val = ViMeasureAverageDifferential( slot, pinHi, pinLo, samples, period );
	
	APIServer.SendValue( val );
	COutput::LogFormatted( COutput::vlCommand, "MeasureAverageDifferential(slot%d, pin%d, pin%d, %d, %lf)", slot, pinHi, pinLo, samples, period );
	return true;
}
