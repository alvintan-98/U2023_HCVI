
// AdcTransferCheck.cxx
// History:
//     2011/07/18 armkhach SPR 135809 Added HSIO_Memmory_Test function
//                                         to use it in UNISON
// Kurt R. Bunce
// July 24, 2009
// 
// The A/D transfer code for the checker, verifier, and calibrator share
// quite a bit of code in a common base class.  This is the stuff that is 
// specific to the Checker
// 
#include "AdcTransferCheck.hxx"
#include "hsioRegistry_ck.hxx"
#include "DcvPmu.h"

#define RELAY_SETTLE_DELAY 10e-3

AdcTransferCheck::AdcTransferCheck (TaskSetup &setup) :
AdcTransferBase (setup, m_xfer, 10)
{
    // MISSING maybe we are okay here.
    m_ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);
}
AdcTransferCheck::~AdcTransferCheck (void)
{

}
//
// Meter measurements are done with the Ovi in the checker.
// 
//
// The checker needs to use the Ovi instead of the meter
// 
double AdcTransferCheck::measure_meter_volt (void)
{
  if (isPhxTH()){
    UINT pmuPin=1,
      samples = 1000;
    
    double sum = 0;
    double measVolt;
    
    g_pmu->close_relay_cal_bus(m_slot, pmuPin);
    
    for (int k = 0 ; k < samples ; k++)
    {
      g_pmu->measure(m_slot, pmuPin, &measVolt);
      sum += measVolt;
    }
    
    measVolt = (sum / samples);
    return measVolt;
  }
    UINT oviSlot = OviSlotForCageSlot(m_slot);
    
    
    const UINT
      pinHi = 2,
      pinLo = 1,
      samples = 1000;
    return m_ovi->MeasureAverageDifferential(oviSlot, pinHi, pinLo, samples);
}
double AdcTransferCheck::measure_meter_ohms (double nom)
{
  if (isPhxTH()){
    const UINT pmuPin=1,
      samples = 1000;
    
    double sum = 0;
    double measVolt;
    const double
      vcHi = 2, // High Clamp
    vcLo = -200e-3; // Low Clamp Voltage
    double iforce = 1.5 / nom;
    
    g_pmu->force(m_slot, pmuPin, vcHi, vcHi, iforce, iforce, DcvPmu::ForceCurrent);
    g_pmu->close_relay_cal_bus(m_slot, pmuPin);

    // Connect the Res Voltmeter which basically connnects the meter to Hi and low sense (close RES_VMTR K51 K18).
    // also make sure the relays K 6,8,47,5,7 are open. Also disconnect the Reference resistors.
    g_pmu->close_relay_analog_bus_hi(m_slot, pmuPin, 0xA0000);
    g_pmu->gate_on(m_slot, pmuPin);
    WaitWithSlotWrite(500, m_slot);// wait 500uS for settling	
   
    for (int k = 0 ; k < samples ; k++)
      {
        g_pmu->measure(m_slot, pmuPin, &measVolt);
        sum += measVolt;
      }
    
    measVolt = (sum / samples);
    return  measVolt / iforce;
  }
    const UINT
        pinHi = 2,
        pinLo = 1,
        samples = 1000;
    UINT oviSlot = OviSlotForCageSlot(m_slot);
    const double
        vcHi = 2, // High Clamp
        vcLo = -200e-3; // Low Clamp Voltage
    double iforce = 1.5 / nom;

    //m_ovi->SetCurrent(oviSlot, pinHi, iforce, vcHi, vcLo);
    g_pmu->force(m_slot, pinHi, vcHi, vcHi, iforce, iforce, DcvPmu::ForceCurrent);
    g_pmu->gate_on(m_slot, pinHi);

    return m_ovi->MeasureAverageDifferential(oviSlot, pinHi, pinLo, samples) / iforce;
}
void AdcTransferCheck::meter_ohms_off (void)
{
    const UINT
        pinHi = 2;


    if (isPhxTH()){
    g_pmu->gate_off(m_slot, 1 );
    g_pmu->open_relay_analog_bus_hi(m_slot, 1, 0xA0000);
    }
    else
      g_pmu->gate_off(m_slot, pinHi);

}
void AdcTransferCheck::voltmeter_relays(SBA_RELAY_STATE cmd)
{
    if (isPhxTH())
      {
        if (SBA_RELAY_CLOSE == cmd){
           g_pmu->close_relay_analog_bus_hi(m_slot, 1, 0x10000 );  //Hi FORCE To Hi SENSE K22
          g_pmu->close_relay_analog_bus_lo(m_slot, 1, 0x10000 );  //LO FORCE To Lo SENSE K26
          
        }else{
           g_pmu->open_relay_analog_bus_hi(m_slot, 1, 0x10000 );  //Hi FORCE To Hi SENSE K22
          g_pmu->open_relay_analog_bus_lo(m_slot, 1, 0x10000 );  //LO FORCE To Lo SENSE K26
        }
        return;
      }

    RelayConnector conn (CageForSlot(m_slot), cmd);
    SBA_CAL_RELAY_SET cal_rel[4] =
      {SBA_RELAY_HI_FORCE_CAL/*k4*/, SBA_RELAY_LO_FORCE_CAL /*k2*/, 
       SBA_RELAY_HI_SENSE_ANA4 /*k13*/, SBA_RELAY_LO_SENSE_ANA2 /*k9*/};
    SBA_KELVIN_SET kelv_rel[2] = {SBA_KELVIN_LO, SBA_KELVIN_HI}; // K0. Lo force Lo sense, K1. Hi force to Hi sense

    std::for_each(cal_rel, &cal_rel[4], conn);
    std::for_each(kelv_rel, &kelv_rel[2], conn);
  
}
void AdcTransferCheck::iterSetup(int site)
{
    AdcTransferBase::iterSetup (site); // initialize the m_tcn, m_slot, m_pin, g_pmu->init() and voltmeter relays close.

    UINT slot  = OviSlotForCageSlot(m_slot);

    if (!isPhxTH()){
      m_ovi->ConnectAnalog(slot, 1, VI_VM);
      m_ovi->ConnectAnalog(slot, 2, VI_VM);
    }       
      EVt_delay(RELAY_SETTLE_DELAY, "Relay settling time", __FILE__,__LINE__);

}
void AdcTransferCheck::switch_meter_volt_to_ohm (void)
{
   voltmeter_relays (SBA_RELAY_OPEN);
   if (!isPhxTH()){
    SINGLE_CAGE cage = CageForSlot(m_slot);

    voltmeter_relays (SBA_RELAY_OPEN);
    StiSba::ConnectAnalogToCal (cage, ABUS_LINE_2, CAL_SENSE_LOW );
    StiSba::ConnectAnalogToCal (cage, ABUS_LINE_3, CAL_FORCE_HIGH);
    StiSba::ConnectAnalogToCal (cage, ABUS_LINE_4, CAL_SENSE_HIGH);

    UINT slot  = OviSlotForCageSlot(m_slot);

    m_ovi->ConnectAnalog(slot, 1, VI_VM); // Connect OVI Channel 1 to Analog Bus Line 2 
    m_ovi->ConnectAnalog(slot, 2, VI_REMOTE_HIZ);
    EVt_delay(RELAY_SETTLE_DELAY, "Relay settling time", __FILE__,__LINE__);
  }
}
void AdcTransferCheck::iterCleanup(int site)
{
    g_pmu->gate_off(m_slot, 1);
    g_pmu->disconnect_channel(m_slot, 1);

    if (!isPhxTH()){
    g_pmu->gate_off(m_slot, 2);
    g_pmu->disconnect_channel(m_slot, 2);

    SINGLE_CAGE cage = CageForSlot(m_slot);

    StiSba::DisconnectAnalogToCal (cage, ABUS_LINE_2, CAL_SENSE_LOW );
    StiSba::DisconnectAnalogToCal (cage, ABUS_LINE_3, CAL_FORCE_HIGH);
    StiSba::DisconnectAnalogToCal (cage, ABUS_LINE_4, CAL_SENSE_HIGH);
    EVt_delay(RELAY_SETTLE_DELAY, "Relay settling time", __FILE__,__LINE__);
    }

}

// ==========================================
// Begin code moved over from TM
// ==========================================

CCV_STATE HSIO_AdcTransfer_Test(int intPgid)
{
    from_dcv_controller dcvData ;
    dcvData.type = DcvCheckType; 
    dcvData.registry = localHsioRegistry_ck ;

    evc_Pgid testChannels = evc_Pgid(intPgid);

    AdcTransferBase::TaskSetup setup (testChannels, localHsioRegistry_ck, DcvCheckType);
    AdcTransferCheck chk(setup);

    //Run task
    return DcvTask::convertStatus(chk.runDcvTask());
}
