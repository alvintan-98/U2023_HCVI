// 
// AdcTransferVerify.cxx
// Kurt R. Bunce
// Sept 14, 2009
// 
// Not too much here.  The base class does just about everything.
// 
#include "AdcTransferVerify.hxx"
#include "hsioRegistry_vrf.hxx"

AdcTransferVerify::~AdcTransferVerify (void)
{
}
AdcTransferVerify::AdcTransferVerify (TaskSetup &setup):
AdcTransferMeter (setup, m_xfer, 50)
{
    m_xfer.Load();
}

CCV_STATE HSIO_AdcTransfer_Test(int intPgid)
{
    CCV_STATE status = CCV_NOT_RUN;

    try
    {   
		dcv_load_hsio_cal (false );
		evc_Pgid testPins(intPgid);
        AdcTransferBase::TaskSetup setup (testPins, localHsioRegistry_vrf, DcvVerifyType);
        AdcTransferVerify task(setup);
        status = DcvTask::convertStatus(task.runDcvTask());
    }
    catch(std::exception &e)
    {
        std::cout << e.what() << std::endl;
        return CCV_NOT_RUN;
    }

    return status;
}
