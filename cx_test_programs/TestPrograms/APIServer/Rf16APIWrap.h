// Rf16APIWrap.h: interface for the CRf16APIWrap class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_RF16APIWRAP_H__E394B1AE_AB0F_4C08_9CB9_A6C032807FF1__INCLUDED_)
#define AFX_RF16APIWRAP_H__E394B1AE_AB0F_4C08_9CB9_A6C032807FF1__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "APIWrap.h"

class CAPIServer;

class CRf16APIWrap : public CAPIWrap
{
	static bool Source( const char *buf, CAPIServer &APIServer );
	static bool SourceTwoTone( const char *buf, CAPIServer &APIServer );
	static bool MeasureSetup( const char *buf, CAPIServer &APIServer );
	static bool Measure( const char *buf, CAPIServer &APIServer );
	static bool MeasureAvg( const char *buf, CAPIServer &APIServer );
	static bool MeasureArray( const char *buf, CAPIServer &APIServer );
 	static bool ConnectSource( const char *buf, CAPIServer &APIServer );
	static bool ConnectMeasure( const char *buf, CAPIServer &APIServer );
	static bool DisconnectMeasure( const char *buf, CAPIServer &APIServer );
	static bool SetPortAttenuation( const char *buf, CAPIServer &APIServer );
	static bool MeasureSetupPortIF( const char *buf, CAPIServer &APIServer );
	static bool SetManualBandwidth( const char *buf, CAPIServer &APIServer );
	static bool MeasureSparamSetup( const char *buf, CAPIServer &APIServer );
	static bool MeasureSparam( const char *buf, CAPIServer &APIServer );
	static bool NoiseSource( const char *buf, CAPIServer &APIServer );
 	static bool Modulation( const char *buf, CAPIServer &APIServer );

public:
	CRf16APIWrap();
	virtual ~CRf16APIWrap();

	void AddAPItoMap( CAPIMap &apimap );
};

#endif // !defined(AFX_RF16APIWRAP_H__E394B1AE_AB0F_4C08_9CB9_A6C032807FF1__INCLUDED_)
