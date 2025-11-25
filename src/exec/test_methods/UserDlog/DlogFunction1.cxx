/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

        Module: DlogFunction1.cxx

        Created: Don Organ

        Purpose: A dummy little applications function (callable from the
                 expression processor). I'm using this for the development
                 of the Applications Function capability.
        History:
                 5-19-99  vas  Revised TestCurrentPPMU and TestVoltagePPMU
                               Added TestCapacitance (SPR LTXun02291)

 ***************************************************************************/
#include "DlogFunction1.hxx"
#include "DlogFunction1.mid"
#include <ev_datalog.hxx>

/* ***************************************************************************** */

void DlogFunction1::
ExecStart (EV_ExecStartDlog &dlog, FILE *flog, boolean, void *)
{
    fprintf (flog, "%s %d: DlogFunction1::ExecStart(): head %d, site %d\n",
             EV_NS(__FILE__), __LINE__,
             dlog.GetTestHead(), dlog.GetDLogSiteNum());
};

void DlogFunction1::
ExecEnd (EV_ExecEndDlog &dlog, FILE *flog, boolean, void *)
{
    fprintf (flog, "%s %d: DlogFunction1::ExecEnd(): head %d, site %d\n",
             EV_NS(__FILE__), __LINE__,
             dlog.GetTestHead(), dlog.GetDLogSiteNum());
};

void DlogFunction1::
Setup (EV_SetupDlog &dlog, FILE *flog, boolean, void *)
{
    fprintf (flog, "%s %d: DlogFunction1::Setup(): head %d, site %d\n",
             EV_NS(__FILE__), __LINE__,
             dlog.GetTestHead(), dlog.GetDLogSiteNum());
};

void DlogFunction1::
StartOfTest (EV_TestDlog &dlog, FILE *flog, boolean, void *)
{
    fprintf (flog, "%s %d: DlogFunction1::StartOfTest(): head %d, site %d\n",
             EV_NS(__FILE__), __LINE__,
             dlog.GetTestHead(), dlog.GetDLogSiteNum());
};

void DlogFunction1::
Summary (EV_SummaryDlog &dlog, FILE *flog, boolean, void *)
{
    fprintf (flog, "%s %d: DlogFunction1::Summary(): head %d, site %d\n",
             EV_NS(__FILE__), __LINE__,
             dlog.GetTestHead(), dlog.GetDLogSiteNum());
};

void DlogFunction1::
EndOfTest (EV_EndOfTestDlog &dlog, FILE *flog, boolean, void *)
{
    fprintf (flog, "%s %d: DlogFunction1::EndOfTest(): head %d, site %d\n",
             EV_NS(__FILE__), __LINE__,
             dlog.GetTestHead(), dlog.GetDLogSiteNum());
};

void DlogFunction1::
Reset (EV_ResetDlog &dlog, FILE *flog, boolean, void *)
{
    fprintf (flog, "%s %d: DlogFunction1::Reset(): head %d, site %d\n",
             EV_NS(__FILE__), __LINE__,
             dlog.GetTestHead(), dlog.GetDLogSiteNum());
};

void DlogFunction1::
Release (EV_ReleaseDlog &dlog, FILE *flog, boolean, void *)
{
    fprintf (flog, "%s %d: DlogFunction1::Release(): head %d, site %d\n",
             EV_NS(__FILE__), __LINE__,
             dlog.GetTestHead(), dlog.GetDLogSiteNum());
};

void DlogFunction1::
TestVoltagePMU (EV_VoltagePMUDlog &dlog, FILE *flog, boolean, void *)
{
    fprintf (flog, "%s %d: DlogFunction1::TestVoltagePMU(): head %d, site %d\n",
             EV_NS(__FILE__), __LINE__,
             dlog.GetTestHead(), dlog.GetDLogSiteNum());
};

void DlogFunction1::
TestVoltageADC (EV_VoltageAdcDlog &dlog, FILE *flog, boolean, void *)
{
    fprintf (flog, "%s %d: DlogFunction1::TestVoltageADC(): head %d, site %d\n",
             EV_NS(__FILE__), __LINE__,
             dlog.GetTestHead(), dlog.GetDLogSiteNum());
};

void DlogFunction1::
TestCurrentPMU (EV_CurrentPMUDlog &dlog, FILE *flog, boolean, void *)
{
    fprintf (flog, "%s %d: DlogFunction1::TestCurrentPMU(): head %d, site %d\n",
             EV_NS(__FILE__), __LINE__,
             dlog.GetTestHead(), dlog.GetDLogSiteNum());
};

void DlogFunction1::
TestCurrentPS (EV_CurrentPSDlog &dlog, FILE *flog, boolean, void *)
{
    fprintf (flog, "%s %d: DlogFunction1::TestCurrentPS(): head %d, site %d\n",
             EV_NS(__FILE__), __LINE__,
             dlog.GetTestHead(), dlog.GetDLogSiteNum());
};

void DlogFunction1::
TestCurrentPSPattern (EV_CurPSPatDlog &dlog, FILE *flog, boolean, void *)
{
    fprintf (flog, "%s %d: DlogFunction1::TestCurrentPSPattern(): head %d, site %d\n",
             EV_NS(__FILE__), __LINE__,
             dlog.GetTestHead(), dlog.GetDLogSiteNum());
};

void DlogFunction1::
TestPatterns (EV_PatsDlog &dlog, FILE *flog, boolean, void *)
{
    fprintf (flog, "%s %d: DlogFunction1::TestPatterns(): head %d, site %d\n",
             EV_NS(__FILE__), __LINE__,
             dlog.GetTestHead(), dlog.GetDLogSiteNum());
};

void DlogFunction1::
TestPins (EV_PinsDlog &dlog, FILE *flog, boolean, void *)
{
    fprintf (flog, "%s %d: DlogFunction1::TestPins(): head %d, site %d\n",
             EV_NS(__FILE__), __LINE__,
             dlog.GetTestHead(), dlog.GetDLogSiteNum());
};

void DlogFunction1::
TestPinsSeq (EV_PSeqDlog &dlog, FILE *flog, boolean, void *)
{
    fprintf (flog, "%s %d: DlogFunction1::TestPinsSeq(): head %d, site %d\n",
             EV_NS(__FILE__), __LINE__,
             dlog.GetTestHead(), dlog.GetDLogSiteNum());
};

void DlogFunction1::
TestPinsType (EV_PinsTypeDlog &dlog, FILE *flog, boolean, void *)
{
    fprintf (flog, "%s %d: DlogFunction1::TestPinsType(): head %d, site %d\n",
             EV_NS(__FILE__), __LINE__,
             dlog.GetTestHead(), dlog.GetDLogSiteNum());
};

void DlogFunction1::
TestFloat (EV_FloatDlog &dlog, FILE *flog, boolean, void *)
{
    fprintf (flog, "%s %d: DlogFunction1::TestFloat(): head %d, site %d\n",
             EV_NS(__FILE__), __LINE__,
             dlog.GetTestHead(), dlog.GetDLogSiteNum());
};

void DlogFunction1::
TestInt (EV_IntDlog &dlog, FILE *flog, boolean, void *)
{
    fprintf (flog, "%s %d: DlogFunction1::TestInt(): head %d, site %d\n",
             EV_NS(__FILE__), __LINE__,
             dlog.GetTestHead(), dlog.GetDLogSiteNum());
};

void DlogFunction1::
TestCurrentPPMU (EV_CurrentPMUDlog &dlog, FILE *flog, boolean, void *)
{
    fprintf (flog, "%s %d: DlogFunction1::TestCurrentPPMU(): head %d, site %d\n",
             EV_NS(__FILE__), __LINE__,
             dlog.GetTestHead(), dlog.GetDLogSiteNum());
};

void DlogFunction1::
TestVoltagePPMU (EV_VoltagePMUDlog &dlog, FILE *flog, boolean, void *)
{
    fprintf (flog, "%s %d: DlogFunction1::TestVoltagePPMU(): head %d, site %d\n",
             EV_NS(__FILE__), __LINE__,
             dlog.GetTestHead(), dlog.GetDLogSiteNum());
};

void DlogFunction1::
TestCapacitance (EV_CapacitanceDlog &dlog, FILE *flog, boolean, void *)
{
    fprintf (flog, "%s %d: DlogFunction1::TestCapacitance(): head %d, site %d\n",
             EV_NS(__FILE__), __LINE__,
             dlog.GetTestHead(), dlog.GetDLogSiteNum());
};


#ifndef __DATE__
#define __DATE__ "NoDate"
#endif

#ifndef __TIME__
#define __TIME__ "NoTime"
#endif

const char *
 DlogFunction1::
CompileDate ()

{
    return __DATE__ " " __TIME__;
};
void DlogFunction1::
ProgramLoad(void)
{
    TR_DEBUG2 (MID_DL, BIT_4, FALSE, "%s %d: DlogFunction1::ProgramLoad()", __FILE__, __LINE__);
}
void DlogFunction1::
ProgramUnLoad(void)
{
    TR_DEBUG2 (MID_DL, BIT_4, FALSE, "%s %d: DlogFunction1::ProgramUnLoad()", __FILE__, __LINE__);
}
void DlogFunction1::
ProcessStart(void)
{
    TR_DEBUG2 (MID_DL, BIT_4, FALSE, "%s %d: DlogFunction1::ProcessStart()", __FILE__, __LINE__);
}
void DlogFunction1::
ProcessEnd(void)
{
    TR_DEBUG2 (MID_DL, BIT_4, FALSE, "%s %d: DlogFunction1::ProcessEnd()", __FILE__, __LINE__);
}
void DlogFunction1::
ResetRecover(void)
{
    TR_DEBUG2 (MID_DL, BIT_4, FALSE, "%s %d: DlogFunction1::ResetRecover()", __FILE__, __LINE__);
}
