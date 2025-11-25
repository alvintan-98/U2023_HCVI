#pragma once
typedef enum {	RF16_PORT1,	RF16_PORT2,
				RF16_PORT3,	RF16_PORT4,
				RF16_PORT5,	RF16_PORT6,
				RF16_PORT7,	RF16_PORT8,
				RF16_PORT9,	RF16_PORT10,
				RF16_PORT11,RF16_PORT12,
				RF16_PORT13,RF16_PORT14,
				RF16_PORT15,RF16_PORT16,
				RF16_PORT_NONE } RF16_PORT ;


#ifdef skipit
//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Board Support information.
// This module is used to manage Rf16 board configuration, calibration, and
// status information.
//
// Board classes bridge driver supported calibration functions, shadowing and
// hardware status with the test exec.
//---------------------------------------------------------------------------

#ifndef Rf16Board_H
#define Rf16Board_H

#include "TestHeadBoard.h"

#define RF16_HS_KEY 			0x1E0F0F1E

#define RF16_LEVEL_NONE 		-200.0
#define RF16_FREQ_NONE     		0.0

#define RF16_SOURCE_FACTORS		6
#define RF16_MEASURE_FACTORS	10
#define RF16_MUX_FACTORS		7
#define RF16_QBOX_PATHS			4
#define RF16_VECTOR_RANGES		2

#define RF16_ALL_PORTS    		16
#define RF16_SIDES        		2
#define RF16_IF_RANGES    		12
#define RF16_IF_FILTERS   		5

#define RF16_MAXCALFREQS     8000 		//	was 4000, raised on 03/10/2008 with SPR 112479

#define RF16_MAXLOWLOWFREQS  1000
#define RF16_MAXLOWFREQS     1260
#define RF16_MAXMIDFREQS     1370
#define RF16_MAXHIGHFREQS    6300
#define RF16_NO_FREQ_CAL     	-1
#define RF16_MAX_PORT 			16
#define RF16_MAX_MUX  			2
#define RF16_SIDE_GENS  		2
#define RF16_MAX_BRICKS  		4
#define RF16_INTERPOLATE_OFFSET 1000.0

//	port enums

typedef enum {	RF16_PORT1,	RF16_PORT2,
				RF16_PORT3,	RF16_PORT4,
				RF16_PORT5,	RF16_PORT6,
				RF16_PORT7,	RF16_PORT8,
				RF16_PORT9,	RF16_PORT10,
				RF16_PORT11,RF16_PORT12,
				RF16_PORT13,RF16_PORT14,
				RF16_PORT15,RF16_PORT16,
				RF16_PORT_NONE } RF16_PORT ;

typedef enum {RF16_LEFT, RF16_RIGHT, RF16_BOTH, RF16_NO_SIDE} RF16_SIDE;

typedef enum {RANGE_M30dB, RANGE_M20dB, RANGE_M16dB, RANGE_M1dB, 
			  RANGE_P15dB, RANGE_P30dB, RANGE_M10dB, RANGE_P5dB} RF16_PORTRANGE;

typedef enum {RF16_NO_ATTEN, RF16_ATTEN1, RF16_ATTEN2, 
			  RF16_ATTEN3,   RF16_ATTEN4, RF16_ATTEN5} RF16_PORT_ATTEN;

typedef enum {RF16_AMP_ON, RF16_AMP_OFF}  RF16_PORT_AMP;

//	brick enums

typedef enum {RF16Brick0234, RF16Brick0287, RF16Brick0300, RF16Brick1138} eRF16BrickVer;

typedef enum {RF16_BRICK1, RF16_BRICK2} RF16_BRICK;

typedef enum {RF16_100HZ_BW,    RF16_300HZ_BW,    RF16_1KHZ_BW,    RF16_3KHZ_BW, RF16_10KHZ_BW,
			  RF16_30KHZ_BW,    RF16_100KHZ_BW,   RF16_300KHZ_BW,  RF16_USER_BW, 
			  RF16_100HZ_BW_US, RF16_300HZ_BW_US, RF16_1KHZ_BW_US, RF16_3KHZ_BW_US} RF16_BANDWIDTH;

typedef enum {RF16_SCALAR, RF16_TIME, RF16_FREQ} RF16_MEASTYPE;

typedef enum {RF16_SCALAR_MODE, RF16_INCIDENT_MODE, RF16_REFLECT_MODE} RF16_MEASMODE;

//	source enums

typedef enum {RF16_SRC1_LEFT, RF16_SRC1_RIGHT, RF16_SRC2_LEFT, RF16_SRC2_RIGHT, RF16_LO} RF16_GEN;

typedef enum {RF16_SRCA_GEN, RF16_SRCB_GEN, RF16_SRCAB_GEN} RF16_SRC_GEN;

//typedef enum {REFL_THRU, PAD_THRU, PAD_AMP, AMP_THRU, AMP_AMP, FWD_THRU, FWD_AMP, REFL_AMP,
//						ISOLATION, SOURCE, NOISE_ON, NOISE_OFF, MEASURE, SOURCE_ATTEN}RF16_PORTMODE;

typedef enum {SRCA,       SRCB,      SRCA_TT,   SRCB_TT,    SRCA_ATTEN, 
			  SRCB_ATTEN, NOISEA_ON, NOISEB_ON, NOISEA_OFF, NOISEB_OFF, SRC_ISO} RF16_SRCMODE;

typedef enum {MEAS_ISO, MEASA_SCALAR, MEASB_SCALAR, MEASA_FWD, MEASA_REFL, 
			  MEASB_FWD, MEASB_REFL, SRCA_FWD, SRCA_REFL, SRCB_FWD, SRCB_REFL} RF16_PORT_MEASMODE;

typedef enum {RF16_SOURCEA, RF16_SOURCEB, RF16_TWOTONE, RF16_SOURCE_OFF} RF16_GENMODE;

typedef enum {FREQ_LOW, FREQ_HIGH} RF16_FREQMODE;

//	MSB enums

typedef enum {RF16_MSB_IN1, RF16_MSB_IN2, RF16_MSB_IN3, RF16_MSB_IN4, RF16_MSB_IN_NONE} RF16_MSB_INPUT;

typedef enum {RF16_FILTER_BYPASS, RF16_1MHZ_BPF, RF16_2_5MHZLPF, 
			  RF16_5MHZLPF, RF16_10MHZLPF, RF16_FILTER_OPEN} RF16_MSB_FILTER;

typedef enum {RF16_MSB_N6DB, RF16_MSB_0DB, RF16_MSB_6DB, RF16_MSB_12DB, RF16_MSB_18DB, 
			  RF16_MSB_24DB, RF16_MSB_30DB, RF16_MSB_36DB, RF16_MSB_42DB, 
			  RF16_MSB_48DB, RF16_MSB_54DB, RF16_MSB_60DB, RF16_MSB_18DB_SPECIAL} RF16_MSB_GAIN;

	//		RF16_MSB_10DB = 0, RF16_MSB_16DB, RF16_MSB_22DB, RF16_MSB_28DB, RF16_MSB_34DB, 
	//		RF16_MSB_40DB, RF16_MSB_46DB, RF16_MSB_52DB, RF16_MSB_58DB, RF16_MSB_64DB, RF16_MSB_70DB} RF16_MSB_GAIN;

typedef enum {RF16_NONE, RF16_IFA, RF16_IFB, RF16_LOG_AMP, RF16_HS_DIG} RF16_MSB_OUTPUT;

typedef enum {RF16_MSB_OFF, RF16_MSB_LO, RF16_MSB_SRCA, RF16_MSB_SRCB, 
			  RF16_LOGAMP, RF16_MSB_PORT1, RF16_MSB_PORT2, RF16_MSB_PORT3, RF16_MSB_PORT4} RF16_MSB_MUX;

typedef enum {RF16_ABUS_NONE, RF16_ABUS1, RF16_ABUS3} RF16_MSB_ABUS;

typedef enum {RF16_LOG_OFF, RF16_LOG_ON} RF16_MSB_LOGAMP;

typedef enum {RF16_VSWR, RF16_RLDB, RF16_REFL, RF16_CART, RF16_CART_CAL} RF16_RL_FORMAT; // RF16_CART_CAL is used to condition functions for Rf16 vector 1-port cal only

typedef enum {RF16_POLAR, RF16_LOG_POLAR, RF16_RECT, RF16_RAW, RF16_RECT_CAL} RF16_SPARAM_FORMAT; // RF16_RECT_CAL is used to condition functions for Rf16 vector 2-port cal only

typedef enum {RF16_DIR_FWD_REV, RF16_DIR_FORWARD, RF16_DIR_REVERSE} RF16_SPARAM_DIRECTION;

//typedef enum {RF16_VECTOR_THRU, RF16_VECTOR_AMP} RF16_VECTOR_RANGE;

// Rev1 Port
typedef enum {RF16_R1_REFL, RF16_R1_SPLITTER, RF16_R1_PAD, RF16_R1_AMP, RF16_R1_FWD, RF16_R1_NONE} RF16_PORT_RANGE1;

typedef enum {RF16_R2_PAD, RF16_R2_AMP, RF16_R2_NONE} RF16_PORT_RANGE2;

typedef enum {RF16_ISOLATION, RF16_MEASURE, RF16_SOURCE, RF16_SOURCE_ATTEN, RF16_NOISE_ON, RF16_NOISE_OFF} RF16_PORTMODE;

typedef enum {RF16_SRCA_MUX, RF16_SRCB_MUX, RF16_LO_MUX, RF16_SRCAB_MUX} RF16_MUX;

typedef enum {RF16_MUX_ATTEN0DB,  RF16_MUX_ATTEN16DB, RF16_MUX_ATTEN32DB, 
			  RF16_MUX_ATTEN48DB, RF16_MUX_ATTEN64DB, RF16_MUX_ATTEN80DB, 
			  RF16_MUX_ATTEN64DB_ON	} RF16_MUX_ATTEN;

typedef enum {RF16_MUX_OUT1, RF16_MUX_OUT2, RF16_MUX_OUT3, 
	          RF16_MUX_OUT4, RF16_MUX_OUT_NONE} RF16_MUX_OUTPUT;

typedef enum {RF16_ATTEN_AUTO, RF16_ATTEN_FIXED, RF16_ATTEN_ELECTRONIC} RF16_ATTEN_MODE;

typedef enum {RF16_MUX_ON, RF16_MUX_OFF, RF16_MUX_LOCKED} RF16_MUX_MODE;


// Noise power measurement setup
typedef enum {NPOINTS_1K = 0, NPOINTS_2K,  NPOINTS_4K,   NPOINTS_8K,   NPOINTS_16K, 
			  NPOINTS_32K,    NPOINTS_64K, NPOINTS_128K, NPOINTS_256K, NPOINTS_512K} RF16_NPOINTS_TO_DIG;

//QBOX Stuff
typedef enum {QBOX_PORT18, QBOX_PORT19, QBOX_PORT21, QBOX_NONE} QBOX_PORT;

typedef enum {QBOX_THRU, QBOX_AMPS, QBOX_PCS, QBOX_IMT, QBOX_OFF} QBOX_PATH;

typedef enum {QBOX_NORMAL, QBOX_FWD, QBOX_REFL} QBOX_MODE;

//	User intent enums - to help out with GDT
//
typedef enum { 	USER_SOURCE_NO_ATTEN, USER_SOURCE_ATTEN, USER_TWO_TONE, 
				USER_NOISE_ON, USER_NOISE_OFF, USER_SOURCE_ISO} RF16_USER_SRC_MODE;

typedef enum { USER_PORT_MODE_NONE = -1, 
			   USER_MAX_ATTEN, USER_MIN_ATTEN, USER_THRU,
			   USER_LOW_GAIN,  USER_MID_GAIN,  USER_HIGH_GAIN} RF16_USER_PORT_MODE;

typedef enum { USER_NO_MEAS = -1, 
			   USER_SCALAR, USER_INCIDENT, USER_REFLECTED,
			   USER_NOISE,  USER_VECT_1P,  USER_VECT_2P} RF16_USER_MSR_MODE;

#ifdef __cplusplus // Required for compatibility with CVI


struct Rf16PortState
{
	RF16_PORTMODE  		m_portMode;
    RF16_SRCMODE   		m_srcMode;
    RF16_PORT_MEASMODE  m_measMode;
	RF16_FREQMODE  		m_portFreq;
    RF16_MEASTYPE  		m_measType;			//	SCALAR, TIME, FREQUENCY
    RF16_BANDWIDTH 		m_measBW;
    RF16_PORT_RANGE1 	m_range1;
    RF16_PORT_RANGE2 	m_range2;

    double 		m_srcAFreq;
    double 		m_srcALevel;
    double 		m_srcBFreq;
    double 		m_srcBLevel;
    double 		m_measFreq;
    double 		m_measLevel;
    double 		m_measResult;

    int    		m_measAveCount;
	BOOL   		m_portAmpOn;	
	BOOL   		m_calFactorValid;

	//	following provide information for GDT

	RF16_USER_PORT_MODE m_userPortMode;		//	port mode (or max level) set by user
    RF16_USER_MSR_MODE	m_userMeasMode;		//	measure mode requested from user
    RF16_USER_SRC_MODE	m_userSrcMode;		//	source  mode requested from user

	double				m_userMeasFreq;		//	measure frequency requested from user
	double				m_userMeasLevel;	//	measure level requested from user
	double				m_userMeasMaxLevel;	//	max measure level requested from user
	double				m_userMeasIfGain;	//	IF gain requested from user
	double				m_userMeasDutGain;	//	DUT gain requested from user

};

struct Rf16MsbState
{
	UINT			 m_brickVersion;
	RF16_MSB_INPUT   m_input;
	RF16_MSB_GAIN    m_gain;
    RF16_MSB_FILTER  m_filter;
    RF16_MSB_OUTPUT  m_output;
	RF16_MSB_MUX     m_mux;
    RF16_MSB_ABUS    m_abus;
    RF16_MSB_LOGAMP  m_logAmp;
};


struct Rf16DigState
{
	UINT			 m_slot;
    UINT			 m_points;
    UINT			 m_startAddr;
    UINT			 m_bin;
    float			 m_timeOut;
    float			 m_sampleFreq;
	RF16_MEASTYPE    m_measType;
	BOOL			 m_timeOutFlag;
};


#ifndef COMPLEX_DEFINED
typedef struct {
    float real;
    float imag;
}complex;
#define  COMPLEX_DEFINED
#endif

typedef struct RF16_E2P_TERMS_t {
	::complex e00_1;
	::complex e10e01_1;
	::complex e11_1;
	::complex e00_2;
	::complex e10e01_2;
	::complex e11_2;
	::complex e30_1;
	::complex e30_2;
	::complex e22_1;
	::complex e10e32_1;
	::complex e22_2;
	::complex e10e32_2;
} RF16_E2P_TERMS_t;

typedef struct RF16_SPARAM_CAL_RECORD_t {
	double freq;
	RF16_E2P_TERMS_t eterms;
} RF16_SPARAM_CAL_RECORD_t;

typedef struct RF16_RL_CAL_RECORD_t {
	double freq;
	::complex e00;
	::complex e10e01;
	::complex e11;
} RF16_RL_CAL_RECORD_t;

struct s_rf16Cals /*RfCalFactors*/
{
    double	sourceFactors[RF16_SOURCE_FACTORS];
	double	measureFactors[RF16_MEASURE_FACTORS];
	double	MsrFctrVSWRcrrctd[RF16_MEASURE_FACTORS];	// scalar measurement cal. factors compensated for reflection and loss between source and measure ports
 	double  muxFactors[RF16_MAX_MUX][RF16_MUX_FACTORS];  // SCRA Mux, SRCB Mux

};

struct s_qboxCals /*QBOX Cal Factors*/
{
    double	sourceFactors[RF16_SOURCE_FACTORS];
	double	measureFactors[RF16_QBOX_PATHS][RF16_MEASURE_FACTORS];
};
struct s_rf16PortCals /*RfCalFactors for all ports*/
{
    double  frequency;
    s_rf16Cals ports[RF16_MAX_PORT];
};

struct s_rf16QBoxCals /*QBOx CalFactors for all ports*/
{
    double  frequency;
    s_qboxCals ports[4];
};

struct Rf16NFMeasmntData
{
	double	dDUTgain;
};

struct Rf16HardwareStatus
{
    int m_key;

    // Hardware Status data goes here.
	UINT 			brickSlot[RF16_MAX_BRICKS];
	Rf16PortState 	portState[RF16_ALL_PORTS];

	double 			portFactor[RF16_MAX_BRICKS];
	double 			gainFactor[RF16_MAX_BRICKS];
	double 			filterFactor[RF16_MAX_BRICKS];

	RF16_MUX_OUTPUT muxOutput[RF16_MAX_BRICKS][RF16_MAX_MUX+1];
	RF16_MUX_ATTEN 	muxAttenuation[RF16_MAX_BRICKS][RF16_MAX_MUX+1][RF16_MUX_OUT_NONE];
	RF16_GENMODE  	genStatus[RF16_ALL_PORTS/2];

	Rf16MsbState 	msbState[RF16_MAX_BRICKS];
	RF16_PORT 		measurePort[RF16_SIDES];
	double 			qboxMeasureFactor;
    double 			qboxSourceFactor;

	Rf16DigState 	digState;
	Rf16NFMeasmntData	NFdata;

	double 			vectorFreq;
	double 			vectorLevel;
	double 			vectorFreq2;
	double 			vectorLevel2;
	RF16_PORT 		vectorPort;
//  RF16_VECTOR_RANGE vectorRange;

	BOOL 			quietMode;
	RF16_MUX_MODE 	srcMuxAttenMode[RF16_SIDES][RF16_MAX_MUX];
	BOOL 			srcGenAttenMode[RF16_SIDES][RF16_SIDE_GENS];
};

class INVENTORY_API StiRf16Shadow : public CObject
{
public:
    //-------------------- 'get' or 'set' functions--------------

    UINT			getBrickNumber(UINT slot) const;
	void			SetBrickSlot	(UINT brick, UINT slot);
    void			SetQuietMode	(BOOL state);
    BOOL		    GetQuietMode	() const;
    void			SetSourceMuxAttenMode	(RF16_SIDE side, RF16_MUX mux, RF16_MUX_MODE state);
    RF16_MUX_MODE   GetSourceMuxAttenMode	(RF16_SIDE side, RF16_MUX mux) const;
    void			SetSourceGenAttenMode	(RF16_SIDE side, RF16_SRC_GEN generator, BOOL state);
    BOOL		    GetSourceGenAttenMode	(RF16_SIDE side, RF16_SRC_GEN generator) const;
    void			SetMeasurePort	(RF16_SIDE side, RF16_PORT port);
    RF16_PORT		GetMeasurePort	(RF16_SIDE side) const;
    void			SetPortSrcMode  (RF16_PORT port, RF16_SRCMODE mode);
    RF16_SRCMODE    GetPortSrcMode  (RF16_PORT port) const;
    void			SetPortMeasMode (RF16_PORT port, RF16_PORT_MEASMODE mode);
    RF16_PORT_MEASMODE   GetPortMeasMode (RF16_PORT port) const;
    void			SetPortRange1 (RF16_PORT port, RF16_PORT_RANGE1 range1);
    RF16_PORT_RANGE1   GetPortRange1 (RF16_PORT port) const;
    void			SetPortRange2 (RF16_PORT port, RF16_PORT_RANGE2 range2);
    RF16_PORT_RANGE2   GetPortRange2 (RF16_PORT port) const;
    void			SetPortAmpOn    (RF16_PORT port, BOOL state);
    BOOL			GetPortAmpOn    (RF16_PORT port) const;

	//	added to ease GDT support

    void				SetUserPortMode(RF16_PORT port, RF16_USER_PORT_MODE portMode);
    RF16_USER_PORT_MODE GetUserPortMode(RF16_PORT port) const;
    void				SetUserSrcMode (RF16_PORT port, RF16_USER_SRC_MODE userSrcMode);
    RF16_USER_SRC_MODE  GetUserSrcMode (RF16_PORT port) const;
    void				SetUserMeasMode(RF16_PORT port, RF16_USER_MSR_MODE userMeasMode);
    RF16_USER_MSR_MODE  GetUserMeasMode(RF16_PORT port) const;

    void			SetUserMeasFreq  (RF16_PORT port, double userMeasFreq);
    double			GetUserMeasFreq  (RF16_PORT port) const;
    void			SetUserMeasLevel(RF16_PORT port, double userMeasLevel);
    double			GetUserMeasLevel(RF16_PORT port) const;
    void			SetUserMeasMaxLevel(RF16_PORT port, double userMeasMaxLevel);
    double			GetUserMeasMaxLevel(RF16_PORT port) const;
    void			SetUserMeasIfGain  (RF16_PORT port, double userIfGain);
    double			GetUserMeasIfGain  (RF16_PORT port) const;
    void			SetUserMeasDutGain (RF16_PORT port, double userDutGain);
    double			GetUserMeasDutGain (RF16_PORT port) const;

	//	end of GDT support

    void			SetPortMode     (RF16_PORT port, RF16_PORTMODE mode);
    RF16_PORTMODE   GetPortMode     (RF16_PORT port) const;
    void			SetPortFreq     (RF16_PORT port, RF16_FREQMODE mode);
    void			SetGenMode      (RF16_PORT port, RF16_GENMODE mode);
    RF16_GENMODE    GetGenMode      (RF16_PORT port) const;
	void			SetMuxAttenuation(UINT slot, RF16_MUX mux,RF16_MUX_OUTPUT output,RF16_MUX_ATTEN atten);
	RF16_MUX_ATTEN	GetMuxAttenuation(UINT slot, RF16_MUX mux,RF16_MUX_OUTPUT output) const;
	void			SetMuxOutput(UINT slot, RF16_MUX mux,RF16_MUX_OUTPUT output);
	RF16_MUX_OUTPUT	GetMuxOutput(UINT slot, RF16_MUX mux) const;
    void			SetCalFactorValid    (RF16_PORT port, BOOL state);

	void			SetBrickVersion  (UINT slot, UINT version);
    UINT			GetBrickVersion  (UINT slot, BOOL sim = FALSE) const;
	void			SetMsbInput     (UINT slot, RF16_MSB_INPUT input);
	void			SetMsbGain      (UINT slot, RF16_MSB_GAIN gain);
    RF16_MSB_GAIN   GetMsbGain      (UINT slot) const;
	void			SetMsbFilter    (UINT slot, RF16_MSB_FILTER filter);
    RF16_MSB_FILTER GetMsbFilter    (UINT slot) const;

	void			SetDigSlot       (UINT slot);
    UINT		    GetDigSlot       () const;
	void			SetDigBin        (UINT bin);
    UINT		    GetDigBin        () const;
	void			SetDigSampleFreq (float freq);
	float			GetDigSampleFreq () const;
	void			SetDigPoints     (UINT points);
    UINT		    GetDigPoints     () const;
	void			SetDigStartAddr  (UINT address);
    UINT		    GetDigStartAddr  () const;
	void			SetDigTimeOut    (float timeOut);
    float		    GetDigTimeOut    () const;
	void			SetDigTimeOutFlag(void);
    void		    ClearDigTimeOutFlag(void);
	void			SetDigMeasType   (RF16_MEASTYPE measType);
    RF16_MEASTYPE   GetDigMeasType   () const;
	void			SetVectorFreq( double freq );
	double			GetVectorFreq() const;
	void			SetVectorLevel( double level );
	void			SetVectorFreq2( double freq );
	double			GetVectorFreq2() const;
	void			SetVectorPort( RF16_PORT port );
	RF16_PORT		GetVectorPort() const;
//	void			SetVectorRange( RF16_VECTOR_RANGE range );
//	RF16_VECTOR_RANGE		GetVectorRange() const;


    void			SetPortFactor  (RF16_SIDE side, double factor);
    double          GetPortFactor  (RF16_SIDE side) const;
    void			SetGainFactor(UINT slot, double factor);
    double          GetGainFactor(UINT slot) const;
    void			SetFilterFactor(UINT slot, double factor);
    double          GetFilterFactor(UINT slot) const;

    void	SetSrcAFreq   (RF16_PORT port, double freq);
    double 	GetSrcAFreq   (RF16_PORT port) const;
    void	SetSrcALevel  (RF16_PORT port, double level);
    double	GetSrcALevel  (RF16_PORT port) const;
    void	SetSrcBFreq   (RF16_PORT port, double freq);
    double	GetSrcBFreq   (RF16_PORT port) const;
    void	SetSrcBLevel  (RF16_PORT port, double level);
    double	GetSrcBLevel  (RF16_PORT port) const;

    void    SetMeasFreq   (RF16_PORT port, double freq);
	double	GetMeasFreq   (RF16_PORT port) const;
    void    SetMeasLevel  (RF16_PORT port, double level);
    void    SetMeasResult (RF16_PORT port, double result);
    void    SetMeasBW     (RF16_PORT port, RF16_BANDWIDTH bandwidth);
    RF16_BANDWIDTH    GetMeasBW     (RF16_PORT port) const;

	void    SetMeasAverageCount  (RF16_PORT port, int aveCount);
	int		GetMeasAverageCount( RF16_PORT port ) const;
    void    SetMeasureType  (RF16_PORT port, RF16_MEASTYPE type);

	// Noise figure
	void	SetDUTgain( double x );
	void	SetUnits( bool bLinear );
	bool	GetUnits() const;


    StiRf16Shadow ();
    StiRf16Shadow (const StiRf16Shadow&);
    StiRf16Shadow& operator = (const StiRf16Shadow&);
    virtual ~StiRf16Shadow ();
    // Hardware status structure accessors go here.

    void SetupHardwareStatus (char* ptr, BOOL initialize);
    BOOL HardwareStatusValid (void);
    Rf16HardwareStatus* GetHs (void);
private:
    Rf16HardwareStatus* m_hs;        // Shared memory.
    Rf16HardwareStatus m_altHs;
};

#include "NFCalData.h"

class INVENTORY_API StiRf16Calibration : public CObject
{
public:
    //-------------------- 'get' or 'set' functions--------------
	void	SetLoadboardVersion	(UINT version);
    UINT	GetLoadboardVersion	();
 
	void	UseVSWRcorrection( bool b ) { m_bUseVSWRcorrection = b; }	// set flag whether to use VSWR corrected measurement calfactors or not
	int     GetFreqCount() const;
	double  GetSourceFactor (RF16_PORT port, RF16_SRCMODE mode, double freq);
//	double  GetPortFactor (RF16_PORT port, RF16_PORTMODE mode, double freq);
	double  GetPortFactor (RF16_PORT port, RF16_PORT_RANGE1 range1,RF16_PORT_RANGE2 range2, double freq);
	double  GetMuxFactor (RF16_PORT port, RF16_MUX mux, RF16_MUX_ATTEN atten, double freq);
	double  GetGainFactor (RF16_SIDE side, RF16_MSB_GAIN gain);
	double  GetFilterFactor (RF16_SIDE side, RF16_MSB_FILTER filter);
	void    SetSourceFactor (RF16_PORT port, RF16_SRCMODE mode, double freq, double factor);
	void	SetPortFactor(RF16_PORT port, RF16_PORT_RANGE1 range1,RF16_PORT_RANGE2 range2, double freq,double factor);
	void	SetMuxFactor(RF16_PORT port, RF16_MUX mux, RF16_MUX_ATTEN atten, double freq,double factor);
//	void	SetPortFactor(RF16_PORT port, RF16_PORTMODE mode, double freq,double factor);
	void    SetGainFactor(RF16_SIDE side, RF16_MSB_GAIN gain, double factor);
	void	SetFilterFactor(RF16_SIDE side, RF16_MSB_FILTER filter, double factor);
	void    ClearCalFactors(void);
	void    ClearIfCalFactors(void);
    void    SetVectorFreqCount(int count);
	void	FillZerosInCalTable( int version );
	void    FillZeroSourceFactors(int port,int freqIndex, int factorIndex);
	void    FillZeroMuxFactors(int port,int freqIndex);
	void    FillZeroMeasureFactors(int port,int freqIndex);
	void    InterpolateZeroSourceFactors(int port,int freqIndex, int factorIndex);
	void    InterpolateZeroMuxFactors(int port,int freqIndex);
	void    InterpolateZeroMeasureFactors(int port,int freqIndex);


 	// Noise figure cal
	CPortNFCalTable* GetPortNFCalData( RF16_PORT port );
	CPortNewNFCalTable			*GetPortNewNFCalData( RF16_PORT port );
	void						SetPortNewNFCalData ( RF16_PORT port, const CPortNewNFCalTable &ctbl );

	RF16_SPARAM_CAL_RECORD_t* GetSParamCalPtr(RF16_PORT port,RF16_PORT_RANGE2 range, int index);
    RF16_E2P_TERMS_t* GetSParamETerm(RF16_PORT port,RF16_PORT_RANGE2 range, double frequency);
	RF16_RL_CAL_RECORD_t* GetReflectCalPtr(RF16_PORT port,RF16_PORT_RANGE2 range, int index);
    RF16_E2P_TERMS_t* GetReflectETerm(RF16_PORT port, double frequency);
	int   FindSParamIndex(RF16_PORT port,RF16_PORT_RANGE2 range, double freq);
    int   FindReflectIndex(RF16_PORT port,RF16_PORT_RANGE2 range, double freq, int fIndex[]);


	const s_rf16PortCals& GetPortCalFactors (int index) const;
	s_rf16PortCals& ModPortCalFactors(int index);

    StiRf16Calibration ();
    StiRf16Calibration (const StiRf16Calibration&);
    StiRf16Calibration& operator = (const StiRf16Calibration&);
    virtual ~StiRf16Calibration ();

	// Serialization support items
	void Serialize(CArchive& ar);
	void SerializeTextOut(CStdioFile& outFile);
	int SerializeTextIn(CStdioFile& inFile);
	int m_numberOfQBoxFrequencies;

private:

  // Scalar Cal
	int m_numberOfFrequencies;
	UINT m_loadboardVersion;
	bool m_bUseVSWRcorrection;
    s_rf16PortCals* m_rfCalFactorPtrs[RF16_MAXCALFREQS];
  	s_rf16QBoxCals* m_rfQBoxCalFactorPtrs[RF16_MAXCALFREQS];

    double	m_ifGainFactors[RF16_SIDES][RF16_IF_RANGES];
    double	m_ifFilterFactors[RF16_SIDES][RF16_IF_FILTERS];

	// Noise figure cal
	CPortsNFCalData	m_rfNFcal;

 	// Revised Noise figure cal per DragonRF work
	//
	CPortsNewNFCalData	m_rfNewNFcal;

   // Vector Cal
//#define RF16_MAX_VECTOR_CAL_FREQ 500
#define RF16_MAX_VECTOR_CAL_FREQ 1000 //Chuck Brooks May 5, 2009 SPR 121710/124980
    int     m_numberOfVectorFrequencies;
    RF16_SPARAM_CAL_RECORD_t m_rf16SparamCals[RF16_ALL_PORTS][RF16_VECTOR_RANGES][RF16_MAX_VECTOR_CAL_FREQ];
    RF16_RL_CAL_RECORD_t     m_rf16ReflCals  [RF16_ALL_PORTS][RF16_VECTOR_RANGES][RF16_MAX_VECTOR_CAL_FREQ];

	RF16_RL_CAL_RECORD_t    m_rfQBoxReflCals  [3][RF16_MEASURE_FACTORS][RF16_MAX_VECTOR_CAL_FREQ];

	int     m_lowLowFreqCalPtr  [RF16_MAXLOWLOWFREQS];
	int     m_lowFreqCalPtr     [RF16_MAXLOWFREQS];
	int     m_midFreqCalPtr     [RF16_MAXMIDFREQS];
	int     m_highFreqCalPtr    [RF16_MAXHIGHFREQS];

	double GetFrequency (int index) const {return m_rfCalFactorPtrs[index]->frequency;}
    int    AddFrequency(double frequency);
	s_rf16Cals& ModCalFactors(int port, int index);

    int   GetCalPtr(double freq);
    int   SearchCalFactors(double freq);
   int   InterpolateCalFactors(double freq);
    const s_rf16Cals& GetCalFactors (int port, int index) const;

};

class INVENTORY_API StiRf16Board : public StiTestHeadBoard
{
public:
    //-------------------- 'get' or 'set' functions--------------
    const StiRf16Shadow& GetShadow (void) const {return m_shadow;}
    StiRf16Shadow* GetShadowPtr (void)  {return &m_shadow;}
    StiRf16Board ();
    StiRf16Board (const StiRf16Board&);
    StiRf16Board& operator = (const StiRf16Board&);
    virtual ~StiRf16Board ();

	StiFlashHeader& ModPortEEProm (UINT index)       {return m_portEEProms[index];}
    const StiFlashHeader& GetPortEEProm (UINT index) const {return m_portEEProms[index];}
    void SetPortEEProm (UINT index, const StiFlashHeader& in) {m_portEEProms[index] = in;}

    void ResetRegisterShadow    (void);
    BOOL IsRegisterIllegal      (UINT address);
    BOOL IsRegisterNoShadow     (UINT address);
    BOOL IsRegisterMustShadow   (UINT address);
	// Serialization support items
	void Serialize      (CArchive& ar);
    void SerializeCal   (CArchive& ar);     // Calibration factors.
    void SerializeCalTextOut(CStdioFile& outFile);
    int  SerializeCalTextIn (CStdioFile& inFile);
    void CopyCalFactors (StiTestHeadBoard* testHeadBoard);
    StiRf16Calibration* GetCalibrationPtr (void) {return &m_calibration;}
    Rf16HardwareStatus* GetHs (void) {return m_shadow.GetHs();}
    void SetHardwareStatusAddress (char* in, BOOL initialize);
    BOOL HardwareStatusValid (void) {return m_shadow.HardwareStatusValid();}
private:
    StiRf16Shadow m_shadow;
    StiRf16Calibration m_calibration;
    StiFlashHeader m_portEEProms[8];
};

#endif // __cplusplus

#endif
#endif
