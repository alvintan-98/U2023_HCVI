#ifndef HSIO_CTRL_H
#define HSIO_CTRL_H

#include <rtls_bit_codes.h>
#include <hsio_reg_bit_values.h>
#include <dev/UTLDigitalSupport.h>
#include <HsioIterator.h>
#include "primitives.h"
#include <HsioSupport.h>
#include <hsio.h>
//#include <ArrayId.hxx>

//using namespace UTL;

class CHsioCtrl;

// +-----------+-----------+-----------+-----------+-----------+-----------+-----------+-----------+
// |           |           |           |           |      V  H |    A  A  A|    D  V  P|           |
// |           |           |           |           |      T  Z |    D  V  P|           |           |
// +-----------+-----------+-----------+-----------+-----------+-----------+-----------+-----------+
//  31 30 29 28 27 26 25 24 23 22 21 20 19 18 17 16 15 14 13 12 11 10  9  8  7  6  5  4  3  2  1  0

enum HSIO_State_enum {
    hsio_state_ppmu_bit     = 4,
    hsio_state_vcom_bit     = 5,
    hsio_state_dcl_bit      = 6,        // dcl connection
    hsio_state_act_ppmu_bit = 8,
    hsio_state_act_vcom_bit = 9,
    hsio_state_act_dsafe_bit= 10,
    hsio_state_hiz_bit      = 12,
    hsio_state_vterm_bit    = 13
};

enum HSIO_CHAN_SELECT {
    HSIO_CHAN_TX,
    HSIO_CHAN_RX,
    HSIO_CHAN_ALL
};

// Given a normalized resource Calculate P or N channel by XOR this mask
// i.e. Given HSIOTX2N (normalized res of 5 ) 0x05 ^ TCHAN_P_N_MAPPING will result in 0x04 (HSIOTX2P)
#define TCHAN_P_N_MAPPING       0x01

#define HSIO_BP_IR1_H           8.000000000000e-06
#define HSIO_BP_IR6_H           8.000000000000e-03
#define HSIO_BP_IR7_H           3.200000000000e-02

const double HSIO_IRangeVals[] =   // Array of actual HSIO ppmu current range values as defined by rdbu
{
    HSIO_BP_IR1_H,         // 8uA
    HSIO_BP_IR6_H,         // 8mA
    HSIO_BP_IR7_H          // 32mA
};

const int HSIO_IRangeBits[] =    //
{                                   // actual current range values in the ev_IRangeVals array
    HSIO_PPMU_IR1_RANGE,  // 8uA
    HSIO_PPMU_IR6_RANGE,  // 8mA
    HSIO_PPMU_IR7_RANGE   // 32mA
};

const int HSIO_VRangeBits[] =
{
    HSIO_PPMU_VR1_RANGE
};

const int HSIO_MaxIRangeIndex = EV_DIM (HSIO_IRangeVals) - 1;

struct HSIOEvent {

    bool           dut_op;
    bool           dut_flg;
    bool           vcom_op;
    bool           vcom_flg;
    bool           ppmu_op;
    bool           ppmu_fv;
    double          vRange;
    double          iRange;
    double          clampLow;
    double          clampHigh;
    int            state;
    double          userDelay;
    FloatM1D mvalue;

    HSIOEvent() :
        dut_op(false), dut_flg(false), vcom_op(false), vcom_flg(false), ppmu_op(false), ppmu_fv(false), vRange(TR_NO_FLOAT), iRange(TR_NO_FLOAT), clampLow(TR_NO_FLOAT), clampHigh(TR_NO_FLOAT), state(TR_NO_INT), userDelay(TR_NO_FLOAT)
    {
    }

    HSIOEvent(const HSIOEvent &src);

    HSIOEvent(bool dut_op, bool dut_flg, bool vcom_op, bool vcom_flg, bool ppmu_op, bool ppmu_fv, double vRange, double iRange, double clampLow, double clampHigh, int state, double userDelay, FloatM1D mvalue);

    int GetEventNum() const;
};

enum EV_SERDES_OOB_MODE {
    EV_SERDES_OOB_ENA,
    EV_SERDES_OOB_DIS,
    EV_SERDES_OOB_NO = TR_NO_INT
};

class CSerdesConnect {
public:
    CSerdesConnect();
    ~ CSerdesConnect();
    void Initialize ();

    void SetInh(const utl_IPinML& iPins, int pinIndex, bool update);
    void ToggleInhIfDutConnected(const utl_IPinML& iPins, int pinIndex, bool bInhFlag);

    void ConnectPins(const utl_IPinML& iPins, int pinIndex, ev_RTLS_serdes_relays relayCtrl, double userDelay);
    tr_error_codes_t GetConnect(const utl_IPinML& iPins, int pinIndex, ev_RTLS_serdes_relays &relayCtrl, double &delay);

    void DisconnectPins(const utl_IPinML& iPins, int pinIndex, ev_RTLS_serdes_relays relayCtrl, double userDelay);

    void EnterDutSafe(const utl_IPinML& iPins, int pinIndex);
    void EnterDutSafe(int tChan, int chanInst);

    void ExitDutSafe(const utl_IPinML& iPins, int pinIndex);
//    void ExitDutSafe(int tChan, int chanInst);

//    EV_SERDES_OOB_MODE GetOobMode(const utl_IPinML& iPins);

private:
    CHsioCtrl *HsioCtrl;
    int *INH_CACHE;
    int m_MaxResourcePerSystem;

    void SetOobMode(const utl_IPinML& iPins, int pinIndex, EV_SERDES_OOB_MODE oob_mode);
    void SetDutRlyMode(int tChan, int chanInst, ev_RTLS_serdes_couple relayMode);
    void DisconnectPpmu(const utl_IPinML& iPins, int pinIndex);
};

class CSerdesCurrentPpmu {
public:
    CSerdesCurrentPpmu()  { HsioCtrl = NULL; };
    ~CSerdesCurrentPpmu() { HsioCtrl = NULL; };

    void Initialize ();
    void MeasureCurrent(const utl_IPinML& iPins, int pinIndex, FloatM1D& multiValue, double iRange, int averages,
                            ev_RTLS_on_off state, double delay, ev_RTLS_meas_method method);
    void SetCurrent(const utl_IPinML& iPins, int pinIndex, const FloatM1D &multiValue, double iRange,
                    double clampLow, double clampHigh, ev_RTLS_on_off state, double userDelay);
    void DoSetCurrent(const utl_IPinML& iPins, int pinIndex, const FloatM1D &multiValue,
                    double iRange, double clampLow, double clampHigh, ev_RTLS_on_off state, double userDelay);
    int SetIRange(const utl_IPinML& iPins, int pinIndex, const FloatM1D& multiValue, double iRange, double &delay_value);
    void SetForceI(const utl_IPinML& iPins, int pinIndex, const FloatM1D& multiValue, double delay_value);

private:
    CHsioCtrl *HsioCtrl;

    void VcomXferCurrentState(const utl_IPinML& iPins, int pinIndex, const FloatM1D& value, double iRange,
                                double clampLow, double clampHigh, ev_RTLS_on_off state, double delay);
    double GetHsioIForceDelay(int iRangeBit, double iForce);

};

class CSerdesLevels {

public:
    CSerdesLevels();
    ~CSerdesLevels() {};

    void Initialize();
//    void SetLevels();
//    tr_error_codes_t GetLevels();
    void LodiLevelPreSetup(const utl_IPinML& iPins, int pinIndex);
    void LodiLevelPostSetup(const utl_IPinML& iPins, int pinIndex);
    void SetVIHVIL(  const utl_IPinML& iPins,     const FloatM1D&  vih, const FloatM1D&  vil);
    void SetVOB   (  const utl_IPinML& iPins,     const FloatM1D&  vob);
    void SetVCOM  (  const utl_IPinML& iPins,     const FloatM1D&  vcom);
    void SetEMPHASIS(const utl_IPinML& iPins,     const FloatM1D&  emphasis);
    void SetVOD   (  const utl_IPinML& iPins,     const FloatM1D&  vod);
    void SetVREF  (  const utl_IPinML& iPins,     const FloatM1D&  vref);
    void SetEQUALIZATION(const utl_IPinML& iPins, const FloatM1D&  equalization);
    void SetPropertyReference(
        UTL_PROPERTY_FLOAT_PM1D  *vihProp,
        UTL_PROPERTY_FLOAT_PM1D  *vilProp,
        UTL_PROPERTY_FLOAT_PM1D  *vobProp,
        UTL_PROPERTY_FLOAT_PM1D  *vcomProp,
        UTL_PROPERTY_FLOAT_PM1D  *emphasisProp,
        UTL_PROPERTY_FLOAT_PM1D  *vodProp,
        UTL_PROPERTY_FLOAT_PM1D  *vrefProp,
        UTL_PROPERTY_FLOAT_PM1D  *equalizationProp
        );
private:
    CHsioCtrl *HsioCtrl;

    UTL_PROPERTY_FLOAT_PM1D *vihProp; //to access it's cache
    UTL_PROPERTY_FLOAT_PM1D *vilProp;
    UTL_PROPERTY_FLOAT_PM1D *vobProp;
    UTL_PROPERTY_FLOAT_PM1D *vcomProp;
    UTL_PROPERTY_FLOAT_PM1D *emphasisProp;
    UTL_PROPERTY_FLOAT_PM1D *vodProp;
    UTL_PROPERTY_FLOAT_PM1D *vrefProp;
    UTL_PROPERTY_FLOAT_PM1D *equalizationProp;

    IntM1D savedLOTXOOBCTL;
};

class CSerdesPinMode {
public:
    CSerdesPinMode();
    ~CSerdesPinMode() { HsioCtrl = NULL; };

    void Initialize ();
    void SetCompareMode(const utl_IPinML& iPins, const SerdesCmpModeM1D& cmpMode );
    void SetCompareMode(const utl_IPinML& iPins, int pinIndex, const int mode );
    void SetCommonMode (const utl_IPinML& iPins, const SerdesCommonModeM1D& commonMode);
    void SetDriveMode(const utl_IPinML& iPins, const SerdesDrvModeM1D& drvMode);
    void SetDriveMode(const utl_IPinML& iPins, int pinIndex, const int mode);
    void SetJitterMode(const utl_IPinML& iPins, const SerdesJitterModeM1D& jitterMode);
    void SetLoadMode (const utl_IPinML& iPins, const SerdesLoadModeM1D& loadMode);

private:
    CHsioCtrl *HsioCtrl;

    void Ev_HSIO_Set_Vcom_Flag(const utl_IPinML& iPins, int pinIndex, bool vcom_ena);
};

class CSerdesSequencer {
public:

private:
    CHsioCtrl *HsioCtrl;
};


class CSerdesVoltagePpmu {
public:
    CSerdesVoltagePpmu()  { HsioCtrl = NULL; };
    ~CSerdesVoltagePpmu() { HsioCtrl = NULL; };

    void Initialize ();
    void MeasureVoltage(const utl_IPinML& iPins, int pinIndex, FloatM1D& multiValue, double vRange, int averages, ev_RTLS_on_off state, double delay,  ev_RTLS_meas_method method);

    void SetVoltage(const utl_IPinML& iPins, int pinIndex, const FloatM1D& multiValue, double vRange, double iRange,
                    double clampLow, double clampHigh, ev_RTLS_on_off state, double userDelay);
    void DoSetVoltage(const utl_IPinML& iPins, int pinIndex, const FloatM1D& multiValue, double vRange, double iRange,
                    double clampLow, double clampHigh, ev_RTLS_on_off state, double userDelay);
    void SetForceV(const utl_IPinML& iPins, int pinIndex, const FloatM1D& multiValue, double delay_value);
    void SetIRange(const utl_IPinML& iPins, int pinIndex, const FloatM1D& /* multiValue */, double iRange, double &delay_value);


    void EnterVcomMode(const utl_IPinML& iPins, int pinIndex);
    void EnterVcomMode(int chanInst, double dVcomVal);


    void ExitVcomMode(const utl_IPinML& iPins, int pinIndex);
    void ExitVcomMode(int chanInst);



private:
    CHsioCtrl *HsioCtrl;

    void VcomXferVoltageState(const utl_IPinML& iPins, int pinIndex, const FloatM1D& value,  double vRange, double iRange,
                                double clampLow, double clampHigh, ev_RTLS_on_off state, double delay);
    double GetHsioVForceDelay(int /* iRangeBit */);
};

class CSerdesWaveForm {
    CSerdesWaveForm() {};
    ~CSerdesWaveForm() {};
public:

private:
    CHsioCtrl *HsioCtrl;
};

class CSerdesTrigger {
    CSerdesTrigger() {};
    ~CSerdesTrigger() {};
public:

private:
    CHsioCtrl *HsioCtrl;
};

int HSIO_No_Op(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src);
int HSIO_s_0_event_1(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src);
int HSIO_s_0_event_2(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src);
int HSIO_s_0_event_4(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src);
int HSIO_s_1_event_1(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src);
int HSIO_s_1_event_2(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src);
int HSIO_s_1_event_4(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src);
int HSIO_s_2_event_1(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src);
int HSIO_s_2_event_2(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src);
int HSIO_s_2_event_4(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src);
int HSIO_s_3_event_1(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src);
int HSIO_s_3_event_2(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src);
int HSIO_s_3_event_4(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src);
int HSIO_s_4_event_1(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src);
int HSIO_s_4_event_2(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src);
int HSIO_s_4_event_4(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src);
int HSIO_s_5_event_1(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src);
int HSIO_s_5_event_2(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src);
int HSIO_s_5_event_4(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src);
int HSIO_s_6_event_1(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src);
int HSIO_s_6_event_2(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src);
int HSIO_s_6_event_4(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src);
int HSIO_s_7_event_1(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src);
int HSIO_s_7_event_2(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src);
int HSIO_s_7_event_4(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src);

class CHsioStateMachine {
public:
    CHsioStateMachine();
    ~CHsioStateMachine();

    void Initialize();
    void InitHSIOCoupling();
    void SetHsioCoupling(const utl_IPinML& iPins, const bool dcCoupled);
    bool GetHsioDcCoupling(int chanInst) const;
    bool GetHsioDcRelayStatus(int chanInst);

    void InitHSIOVFState();
    void SetHSIOVFState(int chanInst, int fv_state);
    void SetHSIOVFState(const utl_IPinML& iPins, int pinIndex, int fv_state);

    void InitHSIOIFState();
    void SetHSIOIFState(int chanInst, int fi_state);
    void SetHSIOIFState(const utl_IPinML& iPins, int pinIndex, int fi_state);

    void InitHSIODrvMode();
    void SetHSIODrvMode(const utl_IPinML& iPins, int pinIndex, int drvMode);
    void RestoreHSIODrvMode(const utl_IPinML& iPins, int pinIndex);

    void InitHSIOVComVal();
    void SetHSIOVComVal(int chanInst, double vcom_val);
    void SetHSIOVComVal(const utl_IPinML& iPins, int pinIndex, double vcom_val);
    double GetHSIOVComVal(int chanInst) const;

    void InitHSIOVTermVal();
    void SetHSIOVTermVal(int chanInst, double vterm_val);
    void SetHSIOVTermVal(const utl_IPinML& iPins, int pinIndex, double vterm_val);
    double GetHSIOVTermVal(int chanInst) const;

    void InitHSIOVSFTVal();
    void SetHSIOVSFTVal(int chanInst, double vsft_val);
    //      double GetHSIOVSFTVal( int chanInst ) const;
    //      bool  GetHSIOVSFTVal( const utl_IPinML& iPins, int pinIndex, double &vsft_val ) const;
    void RestoreHsioVSFTVal(const utl_IPinML &iPins, int pinIndex) const;

    void InitHSIOOOOBCTL();
    void SetHSIOOOBCTL(int chanInst, int oobctl);
    void SetHSIOOOBCTL(const utl_IPinML& iPins, int pinIndex, int oobctl);

    void InitHSIOSTXDPCTL();
    void SetHSIOSTXDPCTL(int chanInst, int stxdpctl);
    void SetHSIOSTXDPCTL(const utl_IPinML& iPins, int pinIndex, int stxdpctl);
    void RestoreHsioSTXDPCTL(const utl_IPinML& iPins, int pinIndex) const;

    void InitHSIOBPMUVFVal();

    void InitHSIOBPMUIFVal();

    void InitHSIOVClampHiVal();
    void SetHSIOVClampHiVal(const utl_IPinML& iPins, int pinIndex, double vclamp_hi);

    void InitHSIOVClampLoVal();
    void SetHSIOVClampLoVal(const utl_IPinML& iPins, int pinIndex, double vclamp_lo);

    void InitHSIOVComMode();
    void SetHSIOVComState(int chanInst, char vcomMode);
    void SetHSIOVComFlag(int chanInst, bool vcom_stat);
    bool GetHSIOVComFlag(int chanInst);
    void SetHSIOPpmuFlag(int chanInst, bool ppmu_stat);

    void SetDutSafeFlag(int chanInst, bool dsafe_stat);
    bool GetDutSafeFlag(int chanInst);

    void HSIOVComRealize(int chanInst);
    bool HSIOVComActState(int chanInst);
    bool HSIOPPmuActState(int chanInst);
    void SetHSIOVTermState(int chanInst, bool vterm_stat);
    bool GetHSIOVTermState(int chanInst) const;

    void InitHSIOHiZState();
    void SetHSIOHiZState(int chanInst, bool hiZ_stat);
    void SetHSIOVTermState(const utl_IPinML& iPins, int pinIndex, bool vterm_stat);
    void SetHSIOHiZState(const utl_IPinML& iPins, int pinIndex, bool hiZ_stat);

    void SetHSIOPpmuFlag(const utl_IPinML& iPins, int pinIndex, bool ppmu_stat);
    void SetHSIOVComState(const utl_IPinML& iPins, int pinIndex, char vcomMode);

    ev_hsio_vcom_mode GetHSIOVComMode(int chanInst);
    ev_hsio_vcom_mode GetHSIOVComMode(const utl_IPinML& iPins, int pinIndex);

    void UpdateStateMachine(const utl_IPinML& iPins, const HSIOEvent& event);
    void UpdateStateMachine(const utl_IPinML& iPins, int pinIndex, const HSIOEvent& event);

private:
    CHsioCtrl *HsioCtrl;
    int m_MaxResourcePerSystem;
    int m_MaxLanesPerSystem;

    double *HSIO_VTERM_Val;
    double *HSIO_VSFT_Val;
    unsigned int *HSIO_OOBCTL;
    unsigned int *HSIO_STXDPCTL;

    double *HSIO_VCOM_Val;
    double *HSIO_BPMUVF_Val;
    double *HSIO_BPMUIF_Val;
    double *HSIO_VCL_HI_Val; // vclamp hi
    double *HSIO_VCL_LO_Val; // vclamp lo

    unsigned int *HSIO_MA_State;
    unsigned int *HSIO_VF_State;
    unsigned int *HSIO_IF_State;
    unsigned int *HSIO_DRV_MD;


    int (*State_Tbl[EV_VCOM_MODE_LAST][8])(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src);
};

class CHsioJitterState {
public:
    CHsioJitterState();
    ~CHsioJitterState();

    void Initialize();
    SERDES_JITTER_WF_TYPE GetHSIOJitterType(int sd_idx) const;
    void SetHSIOJitterType(int sd_idx, SERDES_JITTER_WF_TYPE type);

    int GetHSIOJitterAmplitude(int sd_idx) const;
    void SetHSIOJitterAmplitude(int sd_idx, int amp);

    double GetHSIOJitterFrequency(int sd_idx) const;
    void SetHSIOJitterFrequency(int sd_idx, double freq);

    void SetHSIOJitterUI(int sd_idx, double ui);
    double GetHSIOJitterUI(int sd_idx) const;

    void SetHSIOJitterSubRate(int sd_idx, int sr);
    int GetHSIOJitterSubRate(int sd_idx) const;

    void SetHSIOJitterLoaded(int sd_idx, bool loaded);
    bool GetHSIOJitterLoaded(int sd_idx) const;

    void InitHSIOJitterModeIsPattern();
    void SetHSIOJitterModeIsPattern(int sd_idx, bool isPattern);
    bool GetHSIOJitterModeIsPattern(int sd_idx) const;

private:
    int m_MaxSdPerSystem;

    SERDES_JITTER_WF_TYPE *m_Type; // sine, triangle, square
    int                 *m_Amplitude; // percentage of UI
    double                *m_Frequency;
    double                *m_UI;
    int                 *m_SubRate;
    bool                  *m_Loaded; // jitter table has already been load, it used this HSIO_JITTER_UI, HSIO_JITTER_SubRate
    bool                  *m_modeIsPattern; // jitter mode can be "pattern" or "off"
};

class CHsioCtrl {
public:
    CHsioCtrl();
    ~CHsioCtrl();

    static CHsioCtrl *GetInstance();

    CHsioStateMachine StateMachine;
    CHsioJitterState JitterState;

    CSerdesPinMode serdesPinMode;
    CSerdesCurrentPpmu serdesCurrentPpmu;
    CSerdesConnect serdesConnect;
    CSerdesVoltagePpmu serdesVoltagePpmu;
    CSerdesLevels  serdesLevels;

    UTL_DELAY_MANAGER *DelayMgr;

    // HSIO utility functions
    int PpmuMakeMeasurement(const utl_IPinML& iPins, int pinIndex, int iAverage, bool bParallel, double /* del_val */, bool isVoltMeas);
    void RestoreFromVoltMeterMode(const utl_IPinML& iPins, int pinIndex);
    int GetBFaultRegStatus(const utl_IPinML& iPins, int pinIndex);
    bool PPmuNotBusy(int tChan, int busyMask);
    bool PPmuNotBusy(const utl_IPinML& iPins, int pinIndex, int busyMask);
    ev_hsio_vcom_mode GetVcomMode(const utl_IPinML& iPins, int pinIndex);

    static void HsioRead(reg_names reg_name, const PinML &pins, IntM1D &retVal);
    static void HsioRead(reg_names reg_name, const PinML &pins, FloatM1D &retVal);
    static void HsioRead(reg_names reg_name, int tChan, double &retVal);
    static void HsioRead(reg_names reg_name, int tChan, unsigned int &retVal);
    static int HsioRead(reg_names reg_name, const utl_IPinML& iPins, int pinIndex,
              HsioIterator::hsio_iterator_filter hsioFilter=HsioIterator::hsio_resource_grp_1);
    static void HsioRead(reg_names reg_name, const utl_IPinML& iPins, int pinIndex, IntM1D& retValue,
              HsioIterator::hsio_iterator_filter hsioFilter=HsioIterator::hsio_resource_grp_1);
    static void HsioRead(reg_names reg_name, const utl_IPinML& iPins, int pinIndex, FloatM1D& retValue,
              HsioIterator::hsio_iterator_filter hsioFilter=HsioIterator::hsio_resource_grp_1);
    static void HsioReadWithRange(reg_names reg_name, const utl_IPinML& iPins, int pinIndex, FloatM1D& retValue, int range,
              HsioIterator::hsio_iterator_filter hsioFilter=HsioIterator::hsio_resource_grp_1);

    static void HsioWrite(reg_names reg_name, int tChan, unsigned int value, const char * traceStr=NULL);
    static void HsioWrite(reg_names reg_name, int tChan, double fValue, const char * traceStr=NULL);
    static void HsioWrite(reg_names reg_name, const utl_IPinML& iPins, int pinIndex, unsigned int value,
              HsioIterator::hsio_iterator_filter hsioFilter=HsioIterator::hsio_resource_grp_1, const char * traceStr=NULL);
    static void HsioWrite(reg_names reg_name, const utl_IPinML& iPins, int pinIndex, double fValue,
              HsioIterator::hsio_iterator_filter hsioFilter=HsioIterator::hsio_resource_grp_1, const char * traceStr=NULL);
    static void HsioWrite(reg_names reg_name, const utl_IPinML& iPins, int pinIndex, const FloatM1D& multiValue,
              HsioIterator::hsio_iterator_filter hsioFilter=HsioIterator::hsio_resource_grp_1, const char * traceStr=NULL);
    static void HsioWrite(reg_names reg_name, const utl_IPinML& iPins, int pinIndex, IntM1D& multiValue,
              HsioIterator::hsio_iterator_filter hsioFilter=HsioIterator::hsio_resource_grp_1, const char * traceStr=NULL);

private:
    void Initialize ();

    static CHsioCtrl  *Instance;


};

struct SerdesADCBuff {

    SerdesADCBuff();
    SerdesADCBuff(int buff, int cnt);
    SerdesADCBuff(const SerdesADCBuff &);

    int getBuff()
    {
        return buff;
    }
    bool operator <(const SerdesADCBuff &rhs)
    {
        return (cnt < rhs.cnt);
    }
    SerdesADCBuff &operator =(const SerdesADCBuff &rhs)
    {
        if (this == &rhs)
            return *this;
        else {
            buff = rhs.buff;
            cnt = rhs.cnt;
        }
        return *this;
    }

    static bool grpSortAlgo(SerdesADCBuff &lhs, SerdesADCBuff &rhs)
    {
        return (lhs.cnt < rhs.cnt);
    }

    int buff;
    int cnt;
};

class SerdesADCIterator {

    public:
        SerdesADCIterator(const utl_IPinML& iPins);
        ~SerdesADCIterator();
        void Start();
        void Next();
        bool Done();
        int GetCurPos() {
            return m_CurPosition;
        }
        int GetCurTCh();
        int GetCurBuf() {
            return getADCBuff(m_CurPosition);
        }
    private:
        int getADCBuff(int idx)
        {
            return m_ADCBuff[idx].buff;
        }

        int m_CurPosition;
        int m_MaxPosition;
        SerdesADCBuff *m_ADCBuff;
};


#endif /* #ifndef HSIO_CTRL_H */

