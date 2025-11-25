// AdcTransfer.hxx
// Kurt R. Bunce
// July 24, 2009
// 
// The A/D transfer code for the checker, verifier, and calibrator share
// quite a bit of code in a common base class.  In order to avoid many 
// development complexities the code for all three is located in this one file.
// 
#ifndef DCV_HSIO_ADC_TRANSFER_HXX
#define DCV_HSIO_ADC_TRANSFER_HXX

#include "tm_globals.hxx"
#include "include/etic/EVe_TestPins.hxx"
#include "include/etic/EVe_VoltagePs.hxx"
#include "include/etic/EVe_WriteFloat.hxx"
#include "include/gpib.hxx"
#include "include/etic/EVe_VXControl.hxx"
#include "include/hp34401a.hxx"
#include "include/etic/EVe_WriteInt.hxx"
#include "include/etic/EVe_VoltageAdc.hxx"
#include "include/etic/EVe_VoltageCalibrator.hxx"
#include "include/etic/EVe_VoltagePmu.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"
#include "HsioDcvLibrary.hxx"
#include "HsioDCVxferCalData.hxx"
#include "HsioCalConnector.hxx"
#include "Source/IDrivers/InitTester.h"
#include <set>

class  AdcTransferBase : public iterDcvTask
{
    int32 m_tcn;
    HsioDCVxferCalDataBase &m_cal;
    virtual void voltmeter_relays (SBA_RELAY_STATE cmd) = 0;
public:
    class TaskSetup : public dcvTaskSetup
    {
    public:
        TaskSetup (evc_Pgid cpg, DiagRegistry reg[], DcvRoutineTypes routine);
    };
protected:
    DlogIdCounter m_idc;
    UINT m_slot, m_pin;
    virtual void setup(void);
    virtual void cleanup(void);
    virtual void iterSetup(int site);
    virtual DcvStatus iterTest(int site);
    AdcTransferBase 
        (TaskSetup &setup, HsioDCVxferCalDataBase &cal, UINT inc);
    virtual ~AdcTransferBase (void);
    typedef HsioBoardCalData::xferCal xferCal;
    virtual void default_cal (void) { };
    virtual void save_cal (bool ok, xferCal &vals) { };
    typedef enum
    {
        sp_vref_mtr, sp_vgnd_mtr, sp_vgnd_ovi, sp_vref_ad, sp_vgnd_ad, sp_resist, sp_meter
    } LimitSpec;
    void Header (const char *title, bool first = false);
    bool datalog (bool &ok, double msmnt, LimitSpec spec, double nom, double exact, const char *desc);
    virtual double measure_meter_volt (void) = 0;
    virtual double measure_meter_ohms (double nom) = 0;
    virtual void meter_ohms_off (void) = 0;
    virtual void switch_meter_volt_to_ohm (void) = 0;
    virtual void check_meter (HsioCalConnector &conn, HsioCalConnector::ConnectPoint *cpt, bool &ok) = 0;
    double measure_adc (void);
    virtual void set_cal_adc (double vr_mt, double vr_ad, double gn_mt, double gn_ad) { };
    EV_Pgid HsPin(void);
    class RelayConnector 
    {
        UINT m_slot; 
        SBA_RELAY_STATE m_command;
    public:
        RelayConnector (SINGLE_CAGE cage, SBA_RELAY_STATE cmd);
        void operator() (SBA_CAL_RELAY_SET set);
        void operator() (SBA_KELVIN_SET set);
        void operator() (SSBA_DVM_RELAY_SET set);
    };
};
class AdcTransferMeter : public AdcTransferBase
{
    bool g_meterInitialized;

    virtual void voltmeter_relays (SBA_RELAY_STATE cmd);
    virtual void check_meter (HsioCalConnector &conn, HsioCalConnector::ConnectPoint *cpt, bool &ok);
    void ssba_relays (SBA_RELAY_STATE cmd);
protected:
    virtual void setup (void);	
    // virtual void iterSetup(int site);
    virtual void switch_meter_volt_to_ohm (void) {};
    virtual void iterCleanup(int site);
    virtual double measure_meter_volt (void);
    virtual double measure_meter_ohms (double nom);
    virtual void meter_ohms_off (void);
public:
    AdcTransferMeter (TaskSetup &setup, HsioDCVxferCalDataBase &cal, UINT inc);
    virtual ~AdcTransferMeter(void);
};

#endif // DCV_HSIO_ADC_TRANSFER_HXX
