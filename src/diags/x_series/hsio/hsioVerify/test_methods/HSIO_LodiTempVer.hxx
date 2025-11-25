
//
// HSIO_LodiTempVer.hxx
// Oct. 12, 2010
// Kurt R. Bunce
// 
// Defines a class derived from dcvTask to act as a wrapper around the Lodi Temperature Test
// which shares code from the checker.
// 
#ifndef    HSIO_LODI_TEMPERATURE_VERIFY
#define    HSIO_LODI_TEMPERATURE_VERIFY

#include "dcvTask.hxx"

class HsioLodiTempVerTest : public DcvTask
{
    EV_Pgid m_pg;
public:
    HsioLodiTempVerTest (from_dcv_controller &dcvData);
    virtual ~HsioLodiTempVerTest (void);
protected:
    virtual DcvStatus Test();
    virtual void setup();
    virtual void cleanup();
};

#endif //  HSIO_LODI_TEMPERATURE_VERIFY
