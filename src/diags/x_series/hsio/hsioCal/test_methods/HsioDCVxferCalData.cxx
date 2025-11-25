
//
// HsioDCVxferCalData.cxx
// Kurt R. Bunce
// November 23, 2009
// 
// The classes declared here provide access to the calibration data
// needed by the Checker and Verification Flows for the HSIO
// 
#include "HsioDCVxferCalData.hxx"
#include "HsioDcvLibrary.hxx"

HsioDCVxferCalDataCheck::HsioDCVxferCalDataCheck(void)
{
}
void HsioDCVxferCalDataCheck::GetCal (xferCal &cal, EV_Pgid pin)
{
    cal = xferCal();
}
void HsioDCVxferCalDataVerify::GetCal (xferCal &cal, EV_Pgid pin)
{
    int firstHsioRes = UTL_GetFirstHsioResource();
    cal = m_xfer[(pin.GetTCResource() - firstHsioRes) >> 5];
}
bool HsioDCVxferCalDataVerify::m_loadedVrf = false;

HsioBoardCalData::xferCal HsioDCVxferCalDataVerify::m_xfer [MAX_HSIO_SYS_BOARD_QTY];

void HsioDCVxferCalDataVerify::Load (void)
{
    if (getCalLoaded())
        return;

    UTL_RESOURCE_MANAGER* utl = UTL_RESOURCE_MANAGER::instance();
    xferCal *cal = m_xfer;

    int firstHsioRes = UTL_GetFirstHsioResource();
    int lastHsioRes = UTL_GetLastHsioResource();

    for (int tcn = firstHsioRes; tcn <= lastHsioRes; tcn += 1 << 5, ++cal)
        {
            HsioBoardCalData board;
            EV_Pgid pin = HsioPinGroupFilter::ToPin(tcn);

            board.loadFile(pin);
            board.GetXML(pin,*cal);
            cal->store_tpa(pin.GetTCNum());
        }

    HsioDCVxferCalDataVerify::setCalLoaded(true); // setting to true so that the cal does not get reloaded again.

}
