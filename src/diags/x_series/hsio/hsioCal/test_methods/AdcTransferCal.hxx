
// AdcTransferVerify.hxx
// Kurt R. Bunce
// Sept. 14, 2009
// 
// The A/D transfer code for the checker, verifier, and calibrator share
// quite a bit of code in a common base class.  
// Stuff that is unique to the checker lives here.
// 
#ifndef DCV_HSIO_ADC_TRANSFER_CAL_HXX
#define DCV_HSIO_ADC_TRANSFER_CAL_HXX

#include "AdcTransfer.hxx"
#include "HsioDCVcalData.hxx"


class AdcTransferCal : public AdcTransferMeter
{
    // cal_values &CalSet();
    // HsioCalData &m_wr_calData;
    HsioDCVxferCalDataCal m_xfer;
public:
//     struct cal_values
//     {
//         double ad_raw_gain, ad_raw_offset, r32ma, r8ma, r2ma, r500ua;
//     };
    AdcTransferCal (TaskSetup &setup);
    virtual ~AdcTransferCal (void);
protected:
    // virtual void set_cal_resist (HsioCalConnector::ConnectPoint r, double value);
    virtual void set_cal_adc (double vr_mt, double vr_ad, double gnd_mt, double gnd_ad);
    virtual void save_cal (bool ok, xferCal &vals);
    virtual void default_cal (void);
};

#endif // DCV_HSIO_ADC_TRANSFER_CAL_HXX
