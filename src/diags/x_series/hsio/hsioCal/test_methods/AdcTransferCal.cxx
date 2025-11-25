//
// AdcTransferCal.cxx
// Kurt R.Bunce
// Sept. 16, 2009
// 
// This is code that is specific to calibration of the A/D transfer
// resources of the HSIO.
// 
#include "AdcTransferCal.hxx"
#include "hsioRegistry_cal.hxx"


AdcTransferCal::~AdcTransferCal()
{
}

void AdcTransferCal::set_cal_adc (double vr_mt, double vr_ad, double gnd_mt, double gnd_ad)
{
    xferCal cal;

    m_xfer.GetCal(cal, HsPin());
    double &gain = cal.adc_gain;

    gain = (vr_mt - gnd_mt) / (vr_ad - gnd_ad);
    cal.adc_offset = gnd_mt - gain * gnd_ad;
    m_xfer.SetCal(cal,HsPin());
}
// void AdcTransferCal::set_cal_resist (HsioCalConnector::ConnectPoint r, double value)
// {
//     xferCal cal;
//
//     m_xfer.GetCal(cal, HsPin());
//     switch (r)
//     {
//     case HsioCalConnector::RCAL_65:  cal.r32ma  = value; return;
//     case HsioCalConnector::RCAL_250: cal.r8ma   = value; return;
//     case HsioCalConnector::RCAL_1K:  cal.r2ma   = value; return;
//     case HsioCalConnector::RCAL_4K:  cal.r500ua = value; return;
//     }
//     m_xfer.SetCal(cal,HsPin());
// }
void AdcTransferCal::save_cal (bool ok, xferCal &vals)
{
    if (ok)
        m_xfer.SetCal(vals, HsPin());
    else
        m_xfer.GetCal(vals, HsPin());
    vals.store_tpa(HsPin().GetTCNum());
}
void AdcTransferCal::default_cal (void)
{
    xferCal vals;
    vals.store_tpa(HsPin().GetTCNum());
}
AdcTransferCal::AdcTransferCal (TaskSetup &setup)
: AdcTransferMeter (setup, m_xfer, 10)
{
}

CCV_STATE HSIO_AdcTransfer_Test(int intPgid)
{
    CCV_STATE status = CCV_NOT_RUN;
    evc_Pgid testPins(intPgid);

    AdcTransferBase::TaskSetup setup (testPins, localHsioRegistry_cal, DcvCalibrationType);
    AdcTransferCal task(setup);
    status = DcvTask::convertStatus(task.runDcvTask());
    
    return status;
}
