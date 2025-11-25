// HSIO gdt interface to the GDT GUI

#ifndef	GDT_HSIO_H
#define GDT_HSIO_H

#include <map>
//#include <expr.hxx>
#include <Pgid.hxx>
//#include <Multi_Type.hxx>
#include <Multi_Float.hxx>
#include "CXPropertySet.h"
#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "assert.h"
#include "time.h"
#include "vector"
#include "set"
#include "string"
#include "GDTInstrument.h"

struct hsioPropertyInfo
{
	int	hsioType;
    const char* propertyName;
    GDT_PROPERTY_TYPE type;
    const char* unit;
    BOOL  editable;
    const char* tip;
};


#define	PR_ENUM			GDT_PROPERTY_TYPE_ENUM
#define	PR_DOUBLE		GDT_PROPERTY_TYPE_DOUBLE
#define	PR_STRING		GDT_PROPERTY_TYPE_STRING
#define	PR_BOOL			GDT_PROPERTY_TYPE_BOOLEAN
#define	PR_INT			GDT_PROPERTY_TYPE_INT

enum {
PPMU_NONE = 0,
PPMU_CONNECT = 1,
PPMU_CONNECT_P = 2,
PPMU_CONNECT_N = 3,
PPMU_DISCONNECT = 4, 
PPMU_DISCONNECT_P = 5,
PPMU_DISCONNECT_N = 6
};

//enum {
//	HSIO_TX_P=0,
//	HSIO_TX_N=1,
//	HSIO_RX_P=2,
//	HSIO_RX_N=3,
//	HSIO_TX,
//	HSIO_RX,
//	HSIO_TXRX	//should be always at the end
//};


class XHsioInstrument : public EVD_GDTInstrument
{
public :
    XHsioInstrument();
    ~XHsioInstrument();
    //int	Initialize();                             // create properties, enumerations, operations, links 
    //int ApplyProperties(const EVD_GDTPinIdArray&);     // Properties have been updated with new data, do required actions
    //int	GetProperties(const EVD_GDTPinIdArray&);     // capture the current state of the instrument
    //int	DoOperation(int, const EVD_GDTPinIdArray&);// perform requested operation
    //int PropertyCheck(const EVD_GDTPinIdArray&);     // to evaluate apply settings are correct 
    //int	OnLoad();
    //int	OnUnload();
    //int IsPinIdValid(int resource);                 		// report if PinId resolves to a usable instrument
	
public:
	tr_float_t vil;
	tr_float_t vih;
	tr_float_t vob;
	tr_float_t vcom[2];
	tr_float_t emphasis;
	tr_float_t vod;
	tr_float_t vref;
	tr_float_t equalization;
	
	ev_RTLS_serdes_drv_mode driver_mode[2];
	ev_RTLS_serdes_cmp_mode compare_mode[2];
	ev_RTLS_serdes_load_mode load_mode[2];
	ev_RTLS_serdes_vcom_mode vcom_mode[2];
	ev_RTLS_serdes_ppmu_mode ppmu_mode[2]; //TX_FORCE
	
	float v_range_V[4]; 
	float i_range_V[4]; 
	float v_range_A[4]; 
	float i_range_A[4]; 
	ev_RTLS_on_off state_V[4];
	float delay_V[4];
	ev_RTLS_on_off state_A[4];
	float delay_A[4];
	float measure_rng[2];
	bool safe_state[4];
	bool ppmu_active[2];
	bool vcom_active[2];
	ev_RTLS_serdes_couple rly_couple[4];
	
	//ev_multi_float value_V[4];
	//ev_multi_float value_A[4];
	
	//tr_float_t a_clamp_lo_V[4];
	//tr_float_t a_clamp_hi_V[4];
	
	//tr_float_t v_clamp_lo_A[4];
	//tr_float_t v_clamp_hi_A[4];
	
	ev_RTLS_serdes_relays relay_cntl[4];
	tr_float_t delay_connect[4];
	
	ev_multi_float value_V[4];
	ev_multi_float value_A[4];
	
	float a_clamp_lo_V[4];
	float a_clamp_hi_V[4];
	
	float v_clamp_lo_A[4];
	float v_clamp_hi_A[4];
	
	ev_multi_int iReturnStatusCode[4];
	
    void InsertAllProperties();
	void TiePins(const EVD_GDTPinIdArray &pins);
	
	std::map<int, int> mapPinPair;
	std::map<int, int> mapPinIdPair;
	ev_RTLS_serdes_ppmu_mode GetPPMUMode(int iForce, int iMeasureMode);
	int GetPPMUForceChange(ev_RTLS_serdes_ppmu_mode ppmuForceCurrent, ev_RTLS_serdes_ppmu_mode ppmuForceNew);
	int GetSite(const EVD_GDTPinIdArray &pins, int pinIndex);

	float delayTX;
	float delayRX;
	int averageTX;
	int averageRX;
	
	int iCurrentRangeA[2];
	bool bRangeChanged;
	int iCurrentMeasRangeA[2];
	bool bMeasRangeChanged;
	
};

#endif //GDT_HSIO_H
