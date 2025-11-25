//
// AdcTransferVerify.hxx
// Kurt R. Bunce
// Sept 24, 2009
// This is a recreation because our glorius build system deletes files that
// never get added to version control
// 
// There is not much here because the base class does almost everything for us
// 
#ifndef    DCV_HSIO_ADC_TRANSFER_VERIFY_HXX
#define    DCV_HSIO_ADC_TRANSFER_VERIFY_HXX

#include "AdcTransfer.hxx"

class AdcTransferVerify: public AdcTransferMeter
{
    HsioDCVxferCalDataVerify m_xfer;
public:
//    AdcTransferVerify (int BPoint, evc_Pgid cpg);
    AdcTransferVerify (TaskSetup &setup);
    virtual ~AdcTransferVerify (void);
};

#endif //  DCV_HSIO_ADC_TRANSFER_VERIFY_HXX
