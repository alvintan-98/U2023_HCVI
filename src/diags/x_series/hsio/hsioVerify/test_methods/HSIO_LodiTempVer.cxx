//
// HSIO_LodiTempVer.cxx
// Oct. 12, 2010
// Kurt R. Bunce
// 
// Defines a class derived from dcvTask to act as a wrapper around the Lodi Temperature Test
// which shares code from the checker.
// 
#include "HSIO_LodiTempVer.hxx"
#include "Hsio_LodiTemperature.hxx"

HsioLodiTempVerTest::HsioLodiTempVerTest (from_dcv_controller &dcvData)
: DcvTask (&dcvData)
{
    m_pg = *dcvData.PinG;
}
HsioLodiTempVerTest::~HsioLodiTempVerTest (void)
{
}
DcvStatus   HsioLodiTempVerTest::Test()
{
    const double temp = 75.0;
    const int tid = 0;

    return LodiTemperature (m_pg, temp, tid);
}
void        HsioLodiTempVerTest::setup()
{
}
void        HsioLodiTempVerTest::cleanup()
{
}
