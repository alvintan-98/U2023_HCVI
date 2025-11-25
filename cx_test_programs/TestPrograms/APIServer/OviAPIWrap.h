// OviAPIWrap.h: interface for the COviAPIWrap class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_OVIAPIWRAP_H__9677F778_8FBC_4A39_B3D7_2FF7BFAD717E__INCLUDED_)
#define AFX_OVIAPIWRAP_H__9677F778_8FBC_4A39_B3D7_2FF7BFAD717E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "APIWrap.h"

class CAPIServer;

class COviAPIWrap : public CAPIWrap
{
	static bool SetVoltage( const char *buf, CAPIServer &APIServer );
	static bool SetCurrent( const char *buf, CAPIServer &APIServer );
	static bool SetVoltageRange( const char *buf, CAPIServer &APIServer );
	static bool SetCurrentRange( const char *buf, CAPIServer &APIServer );
	static bool Gate( const char *buf, CAPIServer &APIServer );
	static bool Connect( const char *buf, CAPIServer &APIServer );
	static bool ConnectAnalog( const char *buf, CAPIServer &APIServer );
	static bool Disconnect( const char *buf, CAPIServer &APIServer );
	static bool MeasureVoltage( const char *buf, CAPIServer &APIServer );
	static bool MeasureCurrent( const char *buf, CAPIServer &APIServer );
	static bool MeasureDifferential( const char *buf, CAPIServer &APIServer );
	static bool MeasureAverageVoltage( const char *buf, CAPIServer &APIServer );
	static bool MeasureAverageCurrent( const char *buf, CAPIServer &APIServer );
	static bool MeasureAverageDifferential( const char *buf, CAPIServer &APIServer );

public:
	COviAPIWrap();
	virtual ~COviAPIWrap();

	void AddAPItoMap( CAPIMap &apimap );
};

#endif // !defined(AFX_OVIAPIWRAP_H__9677F778_8FBC_4A39_B3D7_2FF7BFAD717E__INCLUDED_)
