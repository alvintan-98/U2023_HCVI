// AdcTransferCheck.hxx
// Kurt R. Bunce
// August 13, 2009
// 
// The A/D transfer code for the checker, verifier, and calibrator share
// quite a bit of code in a common base class.  
// Stuff that is unique to the checker lives here.
// 
#ifndef DCV_HSIO_ADC_TRANSFER_CHECK_HXX
#define DCV_HSIO_ADC_TRANSFER_CHECK_HXX

#include "AdcTransfer.hxx"

class AdcTransferCheck : public AdcTransferBase
{
    StiVi *m_ovi;
    HsioDCVxferCalDataCheck m_xfer;

    virtual void voltmeter_relays (SBA_RELAY_STATE cmd);
    virtual void check_meter (HsioCalConnector &conn, HsioCalConnector::ConnectPoint *cpt, bool &ok) { };
protected:
    virtual void iterSetup(int site);
    virtual void switch_meter_volt_to_ohm (void);
    virtual void iterCleanup(int site);
    virtual double measure_meter_volt (void);
    virtual double measure_meter_ohms (double nom);
    virtual void meter_ohms_off (void);
public:
    AdcTransferCheck (TaskSetup &setup);
    virtual ~AdcTransferCheck (void);
};

#endif // DCV_HSIO_ADC_TRANSFER_CHECK_HXX
