// AdcTransfer.cxx
// Kurt R. Bunce
// July 24, 2009
// 
// The A/D transfer code for the checker, verifier, and calibrator share
// quite a bit of code in a common base class.  
// 
// #pragma GCC diagnostic warning "-Wall" // Did not Work

#include "AdcTransfer.hxx"
// #include <etic/EVe_WriteInt.hxx>
// #include <diagCriteria.hxx>
#include <sstream>
#include <set>
#include "Missing.hxx"
#include "DcvMeter.h"
#include "DcvPmu.h"
#include "PhxXAdapterUtils.h"

// AdcTransferBase::AdcTransferBase
//     (DcvRoutineTypes routine, DiagRegistry reg[], int BPoint, evc_Pgid cpg)
// // 1 A/D per slot
// // 20 char column width ?? 
// // 4 digit precision
// :
//     iterDcvTask (fill_out("A/D Transfer and Resistor", routine, 5, reg, BPoint, cpg)),
//     m_idc(100000, 10)
// {
// }
AdcTransferBase::AdcTransferBase 
    (TaskSetup &setup, HsioDCVxferCalDataBase &cal, UINT inc)
: iterDcvTask (&setup), m_idc(inc, 10), m_cal (cal) 
{
}
AdcTransferBase::TaskSetup::TaskSetup (evc_Pgid cpg, DiagRegistry reg[], DcvRoutineTypes routine)
: dcvTaskSetup(reg, cpg)
{
    HsioPinGroupFilter filt(m_pg, 5);

    finish("ADC Transfer and Resistor", routine);
    m_pg = filt.DlogGroup();
    set_TCN_list(m_pg);
}
DcvStatus AdcTransferBase::iterTest(int tcn)
{
    typedef HsioCalConnector cpt;
    cpt::ConnectPoint
        vref_both[] = {cpt::CAL_HF, cpt::REF_DAC0, cpt::DMM_VIN, cpt::NEG_GND, cpt::RCAL_GND, cpt::CPOINT_LAST},
        // vref_adc  [] = {cpt::REF_DAC0, cpt::GND, cpt::RCAL_GND, cpt::CPOINT_LAST},
        gnd_both [] = {cpt::CAL_HF, cpt::POS_GND, cpt::DMM_VIN, cpt::NEG_GND, cpt::RCAL_GND, cpt::CPOINT_LAST},
        // gnd_adc   [] = {cpt::CAL_HF, cpt::GND, cpt::RCAL_FRC, cpt::RCAL_65, cpt::RCAL_GND, cpt::CPOINT_LAST},
        res_meter [] = {cpt::RCAL_65, cpt::DMM_VIN, cpt::DMM_RSEN, cpt::RCAL_FRC, 
            cpt::RCAL_SEN, cpt::RCAL_GND, cpt::CPOINT_LAST},
        open_cal_bus [] = {cpt::RCAL_GND, cpt::PMU_MON, cpt::CPOINT_LAST};

    HsioCalConnector conn (HsPin());
    const double vref_nom = 3;
    //
    // Disconnect the pluto's from the Sense Line
    HsioPinGroupFilter filt(HsPin(), 5);
    for (int w = 0; w < 32; w += 8)
        tr_write_int(BPMUMON, filt.ForceWire(w), 4 << 6, 0);
    tr_write_int(BPEINH, HsPin(), 2, 0);
    tr_write_int(SLVLCTRL, filt.ForceWire(0), 0x2, TPA_0);
    tr_write_float(BREFDAC, filt.ForceWire(0), vref_nom, 0);
    HsioDcvPoll (BPEST, HsPin(), (1 << 11) | (1 << 2), 0, 50e-3, "Reference D/A");
    default_cal();
    // Close the calbus relays on the cpix 
    PhxXAdapterUtils::controlXAdapterCalRelays( m_slot,
                                                true, //force_hi
                                                true, //sense_hi
                                                true, //force_low,
                                                true, //sense_low,
                                                true);//guard_hi
   
    m_idc.FirstTitle("Reference Voltage Measurements");
    conn.connect (vref_both);
    double vr_mt = measure_meter_volt();
    bool ok = true;

    datalog(ok, vr_mt, sp_vref_mtr, vref_nom, vref_nom, "Meter Reading");
    double vr_ad = measure_adc();
    datalog (ok, vr_ad, sp_vref_ad, vref_nom, vr_mt, "A/D Reading");

    Header("Ground Reference Measurements", true);
    conn.connect (gnd_both );
    double gnd_mt = measure_meter_volt();
    datalog(ok, gnd_mt, dcvType == DcvCheckType ? sp_vgnd_ovi : sp_vgnd_mtr, 0, 0, "Meter Reading");
    double gnd_ad = measure_adc();
    datalog (ok, gnd_ad, sp_vgnd_ad, 0, gnd_mt, "A/D Reading");

    if (ok)
        set_cal_adc(vr_mt, vr_ad, gnd_mt, gnd_ad);

    xferCal cv_nom, cv_file;
    double x;

    m_cal.GetCal(cv_file, HsPin());
    switch_meter_volt_to_ohm();

    check_meter(conn, open_cal_bus, ok);
    Header("Current Sense Resistor Measurements");
    *res_meter = cpt::RCAL_4K  ; conn.connect (res_meter); 
    datalog (ok, x = measure_meter_ohms(4e3), sp_resist, cv_nom.r500ua, cv_file.r500ua, "500 uA Range");
    meter_ohms_off();
    cv_file.r500ua = x;

    *res_meter = cpt::RCAL_1K  ; conn.connect (res_meter); 
    datalog (ok, x = measure_meter_ohms(1e3), sp_resist, cv_nom.r2ma, cv_file.r2ma, "2 mA Range");
    meter_ohms_off();
    cv_file.r2ma = x;

    *res_meter = cpt::RCAL_250 ; conn.connect (res_meter); 
    datalog (ok, x = measure_meter_ohms(250), sp_resist, cv_nom.r8ma, cv_file.r8ma, "8 mA Range");
    meter_ohms_off();
    cv_file.r8ma = x;

    *res_meter = cpt::RCAL_65 ; conn.connect (res_meter );
    datalog (ok, x = measure_meter_ohms(65), sp_resist, cv_nom.r32ma, cv_file.r32ma, "32 mA Range");
    meter_ohms_off();
    cv_file.r32ma = x;

    // Close the calbus relays on the cpix 
    PhxXAdapterUtils::controlXAdapterCalRelays( m_slot,
                                                false, //force_hi
                                                false, //sense_hi
                                                false, //force_low,
                                                false, //sense_low,
                                                false);//guard_hi
    conn.connect (open_cal_bus);
    save_cal(ok, cv_file);
    return DcvResultConverter().result();
}
//
// This version of the virtual function loads default values.
// 
void AdcTransferBase::setup(void)
{
}
void AdcTransferBase::cleanup(void)
{
}
AdcTransferBase::~AdcTransferBase (void)
{
}
double AdcTransferBase::measure_adc (void)
{
    EV_Pgid ch = HsPin();

    tr_write_int(BPMUCFG, ch, 2 << 2, TPA_0); // Tell the BIBB to leave the Cal HS line alone.
    return HsioAdcInputVoltage (ch);
}
void AdcTransferBase::Header (const char *title, bool first)
{
    if (dcvType == DcvVerifyType) 
    {
        if (!first)
            m_idc.PopTitle();
        m_idc.PushTitle(title, 5);
    }
    else
        m_idc.StepTitle(title);
}
bool  AdcTransferBase::datalog (bool &ok, double msmnt, LimitSpec spec, double nom, double exact, const char *desc)
{
    typedef const struct
    {
        struct
        {
            double gain, offset;
        } most, ver;
        STI_UNITS units;
    } LimEntry;
    static LimEntry limits [] =
    {
        {{0,    250e-3}, {0,      250e-3}, U_V},    // sp_vref_mtr
        {{0,    5e-3},   {0,      5e-3},   U_mV},   // sp_vgnd_mtr
        {{0,    25e-3},  {0,      25e-3},  U_mV},   // sp_vgnd_ovi
        {{0,    250e-3}, {0,      1.5e-3}, U_V},    // sp_vref_ad
        {{0,    50e-3},  {0,      1e-3},   U_mV},   // sp_vgnd_ad
        {{2e-2, 0},      {500e-6, 0},      U_Ohms}, // sp_resist
        {{1e-2, 0},      {1e-2,   0},      U_Ohms}, // sp_meter
    };
    LimEntry &lim = limits[spec];
    double tol = nom*lim.most.gain + lim.most.offset;
    bool ret;

    if (!EVt_CONNECTED_TO_TESTER)
        exact = msmnt = nom;
    if (dcvType == DcvVerifyType) 
    {
        m_idc.PushTitle(desc, 2);
        m_idc.Inc();
        m_idc.Headings(msmnt, exact + tol, exact - tol);
        tester->DLog
            (m_idc.Current(), "Reading", msmnt, nom - tol, nom + tol, lim.units, desc, m_slot, m_pin);
        tol = nom*lim.ver.gain + lim.ver.offset;
        ret = tester->DLog
            (m_idc.Tid(), "Deviation", msmnt - exact, -tol, tol, lim.units, desc, m_slot, m_pin);
        m_idc.PopTitle();
    }
    else
    {
        m_idc.Inc();
        m_idc.Headings(msmnt, nom - tol, nom + tol);
        ret = tester->DLog
            (m_idc.Current(), desc, msmnt, nom - tol, nom + tol, lim.units, "", m_slot, m_pin);
    }
    if (!ret)
        ok = false;
    return ret;
}
EV_Pgid AdcTransferBase::HsPin(void)
{
    return HsioPinGroupFilter::ToPin(m_tcn);
}
void AdcTransferBase::RelayConnector::operator() (SBA_CAL_RELAY_SET set)
{
    StiSba::SetCalBusRelay (m_slot, set, m_command);
}
void AdcTransferBase::RelayConnector::operator() (SBA_KELVIN_SET set)
{
    StiSba::SetKelvinRelay(m_slot, set, m_command);
}
void AdcTransferBase::RelayConnector::operator() (SSBA_DVM_RELAY_SET set)
{
    StiSba::SetDVMRelay(m_slot, set, m_command);
}
AdcTransferBase::RelayConnector::RelayConnector (SINGLE_CAGE cage, SBA_RELAY_STATE cmd)
{
    m_slot = SbaSlotFromCage (cage);
    m_command = cmd;
}
void AdcTransferBase::iterSetup(int tcn)
{
    m_tcn = tcn;
    m_slot = hsioTcn2slot (tcn);
    m_pin = hsioTcn2wire(tcn);
    g_pmu->init(m_slot);
    voltmeter_relays(SBA_RELAY_CLOSE);
}
void AdcTransferMeter::iterCleanup(int site)
{
    voltmeter_relays(SBA_RELAY_OPEN);
}
void AdcTransferMeter::setup (void)
{
    AdcTransferBase::setup();
    if (g_dcv_meter->meter_reset() == true)
    {
        g_meterInitialized = g_dcv_meter->rear_terminals_connected();
    }
}
double AdcTransferMeter::measure_meter_volt (void)
{
    if (g_meterInitialized)
    {
        double measureVoltage;
        g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_FAST_RATE, 10e-6);
        g_dcv_meter->make_meter_measurement(measureVoltage);
        return measureVoltage;
    }
    else
        return 99;
}
double AdcTransferMeter::measure_meter_ohms (double nom)
{
    if (!g_meterInitialized)
        return -1e6;

    std::ostringstream os;

		// SPR 148885: Convert 'nom' to the proper Measure_range enum value.
		DcvMeter::Measure_Range range = DcvMeter::DCVM_NULL_RANGE;
		double resolution = 0.01;
		if (nom <= 10.0) {
			range = DcvMeter::DCVM_10_OHM;
			resolution = 0.00001;
		}
		else if (nom <= 100.0) {
			range = DcvMeter::DCVM_100_OHM;
			resolution = 0.0001;
		}
		else if (nom <= 1000.0) {
			range = DcvMeter::DCVM_1K_OHM;
			resolution = 0.001;
		}
		else if (nom <= 10000.0) {
			range = DcvMeter::DCVM_10K_OHM;
			resolution = 0.01;
		}
		else if (nom <= 100000.0) {
			range = DcvMeter::DCVM_100K_OHM;
			resolution = 0.1;
		}
		else if (nom <= 1.0E+6) {
			range = DcvMeter::DCVM_1M_OHM;
			resolution = 1.0;
		}
		else if (nom <= 1.0E+7) {
			range = DcvMeter::DCVM_10M_OHM;
			resolution = 10.0;
		}
		else if (nom <= 1.0E+8) {
			range = DcvMeter::DCVM_100M_OHM;
			resolution = 100.0;
		}
		else {
			range = DcvMeter::DCVM_1G_OHM;
			resolution = 1000.0;
		}
		g_dcv_meter->set_meter_config(DcvMeter::DCVM_FOUR_RES, range, DcvMeter::DCVM_SLOW_RATE, resolution );

    double value;

		g_dcv_meter->make_meter_measurement(value, nom /*sim value*/);
    return value;
}
void AdcTransferMeter::meter_ohms_off (void)
{
    MISSING // may need to disconnect the meter when we switch resistors
}
AdcTransferMeter::~AdcTransferMeter (void)
{
}
AdcTransferMeter::AdcTransferMeter
    (TaskSetup &setup, HsioDCVxferCalDataBase &cal, UINT inc)
: AdcTransferBase (setup, cal, inc)
{
    g_meterInitialized = false;
}
void AdcTransferMeter::voltmeter_relays (SBA_RELAY_STATE cmd)
{
  // TODO: We need to implement this call as a generic call and the isphx should be removed.
  // Currently the x_DcvMeter does not support  ConnectDVMResistance.
    if (isPhxTH())
    {
      if (SBA_RELAY_CLOSE == cmd)
        g_dcv_meter->ConnectDVMResistance(m_slot, true); // true= 4 wire measurements.
      else
        g_dcv_meter->DisconnectDVM(m_slot);
        
      return;
    }

    RelayConnector conn (CageForSlot(m_slot), cmd);
    SBA_CAL_RELAY_SET cal_rel[4] =
    {   
        SBA_RELAY_LO_SENSE_CAL,     // K2
        SBA_RELAY_LO_FORCE_CAL,         // K3
        SBA_RELAY_HI_FORCE_CAL,         // K4
        SBA_RELAY_HI_SENSE_CAL,         // K5
    }   ;
    SSBA_DVM_RELAY_SET dvm_rel[4] =
    {   
        SSBA_RELAY_HS_DVM,              // K19
        SSBA_RELAY_HF_DVM,              // K18
        SSBA_RELAY_LF_DVM,              // K17
        SSBA_RELAY_LS_DVM               // K16
    }   ;

    std::for_each(cal_rel, &cal_rel[4], conn);
    std::for_each(dvm_rel, &dvm_rel[4], conn);
}
void AdcTransferMeter::ssba_relays (SBA_RELAY_STATE cmd)
{
    if (isPhxTH())
    {
      if (SBA_RELAY_CLOSE == cmd){
        g_pmu->close_relay_analog_bus_hi(m_slot, 1, 0x90000 );  //Connect the 200K Ohm accross Hi and Low FORCE K25
        g_pmu->close_relay_analog_bus_hi(m_slot, 1, 0x10000 );  //Hi FORCE To Hi SENSE K22
        g_pmu->close_relay_analog_bus_lo(m_slot, 1, 0x10000 );  //LO FORCE To Lo SENSE K26

      }else{
        g_pmu->open_relay_analog_bus_hi(m_slot, 1, 0x90000 );  //Open the 200K Ohm accross Hi and Low FORCE K25
        g_pmu->open_relay_analog_bus_hi(m_slot, 1, 0x10000 );  //Hi FORCE To Hi SENSE K22
        g_pmu->open_relay_analog_bus_lo(m_slot, 1, 0x10000 );  //LO FORCE To Lo SENSE K26
      }
      return;
    }

    StiSba::SetPmuCalRelay (m_slot, SBA_RELAY_PMU_HI, cmd); // K21 connect 200K Ohm, Hiforce to Low Force.
    StiSba::SetKelvinRelay (m_slot, SBA_KELVIN_HI, cmd); // K1. Hi force to Hi sense
    StiSba::SetKelvinRelay (m_slot, SBA_KELVIN_LO, cmd);// K0. Lo force Lo sense
}
void AdcTransferMeter::check_meter (HsioCalConnector &conn, HsioCalConnector::ConnectPoint *cpt, bool &ok)
{
    const double rsba =  200e3;

    conn.connect (cpt);
    ssba_relays (SBA_RELAY_CLOSE);
    if (isPhxTH())
    {
        Header("Thctl & Meter");
        if (!datalog(ok, measure_meter_ohms(rsba), sp_meter, rsba, rsba, "Pmu Cal Resistor on the Thctl"))
            std::cout << "Please check the meter wiring and try running the Thctl Checker!" << std::endl << std::endl;
    }
    else
    {
        Header("SSBA & Meter");
        if (!datalog(ok, measure_meter_ohms(rsba), sp_meter, rsba, rsba, "Pmu Cal Resistor on the SSBA"))
            std::cout << "Please check the meter wiring and try running the SSBA Checker!" << std::endl << std::endl;
    }
    ssba_relays (SBA_RELAY_OPEN);
}
