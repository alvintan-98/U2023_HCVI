//
// HsioKrbLibrary.cxx
// Sept 21, 2009
// Kurt R. Bunce
// 
// This is stuff that was originally written for the A/D transfer stuff.
// But, it should be useful with the levels stuff as well.
// 
#include "HsioKrbLibrary.hxx"


//
// The Data log ID counter maintains test ID's with a hierarchy of tests.
// Each level of the stack holds a next value and an increment.
// The current top of the stack defines the TestId after the next subtitle.
// The next level down defines data log test ID's.
void DlogIdCounter::PushTitle (const char *title, UINT inc)
{
    GoodTop();
    ++ptr;
    ptr->inc = inc * dl_inc;
    ptr[1].cur = ptr->cur;
    ptr[1].inc = dl_inc;
    LogTitle(title);
}
void DlogIdCounter::PopTitle (void)
{
    GoodTop();
    ptr->inc = dl_inc;
    --ptr;
}
void DlogIdCounter::StepTitle (const char *title)
{
    GoodTop();
    LogTitle (title);
}
// We let the Logging counter run free.  Whenever we need the title
// counter, call this 
void DlogIdCounter::GoodTop (void)
{
    while (ptr->cur < ptr[1].cur) 
        ptr->cur += ptr->inc;
    ptr[1].cur = ptr->cur;
}
void DlogIdCounter::FirstTitle (const char *title)
{
    ptr = stack;
    ptr->cur = ptr[1].cur = 0;
    LogTitle (title);
}
DlogIdCounter::DlogIdCounter (UINT inc, UINT dlg)
{
    ptr = stack;
    ptr->cur = ptr[1].cur = 0;
    ptr->inc = inc * dlg;
    ptr[1].inc = dl_inc = dlg;
}
void DlogIdCounter::LogTitle (const char *title)
{
    tester->DLogTestSubtitle(title);
}
void DlogIdCounter::RestartTitle(void)
{
    ptr[1].cur = ptr->cur;
}
int DlogIdCounter::Tid (void)
{
    int ret = ptr[1].cur;
    ptr[1].cur += ptr[1].inc;
    return ret;
}
#ifdef OLD_STUFF
from_dcv_controller *fill_out
        (const char *title, DcvRoutineTypes routine, int shift,
         DiagRegistry reg[], int BPoint, evc_Pgid cpg)
{
    static from_dcv_controller ctl;
    static iterList list;
    static EV_Pgid pg(cpg);

    // filter pg and populate list

    evPinIterator pinInfo(pg);
    EV_Pgid pin;
    UTL_RESOURCE_MANAGER* utl = UTL_RESOURCE_MANAGER::instance();
    std::set<int32> chSet;

    // sorted listed of Tester channel numbers of the first wire 
    for (pin = pinInfo.Next(); !pinInfo.Done(); pin = pinInfo.Next())  //Check group.
    {

        int32 chan = pin.GetTCNum();
#if 0
        if (utl->IsResourceInstalled(chan))
#else
#endif
        {
            int32 slot = (chan - HSIOTX1P_new) >> shift;
            chSet.insert(HSIOTX1P_new + (slot << shift));
        }
    }
    list.clear();
    std::copy(chSet.begin(), chSet.end(), std::back_inserter(list));

    ctl.type = routine;
    switch (routine) 
    {
    case DcvCalibrationType: ctl.title = "hsiox_cal:"; break;
    case DcvCheckType      : ctl.title = "hsiox_ck:" ; break;
    case DcvVerifyType     : ctl.title = "hsiox_vrf:"; break;
    }
    ctl.title += title;
    ctl.registry = reg;
    ctl.special_breakPoint = BPoint;
    ctl.channel_list = "";
    ctl.ilist = &list;
    ctl.PinG = &pg;
}
#endif // OLD_STUFF
DcvStatus DcvResultConverter::result()
{
    switch (getTestResult()) 
    {
    case FAIL: return DcvFail;
    case PASS: return DcvPass;
    case DUT_SETUP_FAIL:
    case PARAM_FAIL:
    case SEARCH_FAIL:
    case TIME_OUT_FAIL: return DcvHalted;
    case NO_TEST: return DcvNotDone;
    case REPAIRABLE: return DcvNeedReCal;
    case FLOW_SIM_OFF:
    case RANDOM_PASS_25:
    case RANDOM_PASS_50:
    case RANDOM_PASS_75:
    case RANDOM_PASS_90: 
        assert (false);
        return DcvNotDone;
    }
} 
DcvResultConverter::DcvResultConverter (void)
{
}
DcvResultConverter::~DcvResultConverter (void)
{
}
dcvTaskSetup *dcvTaskSetup::finish(std::string tname, DcvRoutineTypes routine)
{
    type = routine;
    switch (routine) 
    {
    case DcvCalibrationType: title = "hsiox_cal: "; break;
    case DcvCheckType      : title = "hsiox_ck: " ; break;
    case DcvVerifyType     : title = "hsiox_vrf: "; break;
    default: ASSERT (false); break;
    }
    title += tname;
    return this;
}
dcvTaskSetup *dcvTaskSetup::finish(std::string tname)
{
    return finish (tname, type);
}
dcvTaskSetup::~dcvTaskSetup (void)
{
}
void dcvTaskSetup::init (DiagRegistry reg[],  evc_Pgid cpg)
{
    registry           = reg;
    ilist              = &m_list;
    PinG               = &m_pg;
    m_pg = cpg;
}
dcvTaskSetup::dcvTaskSetup (DiagRegistry reg[], evc_Pgid cpg)
{
    init (reg, cpg);
}
dcvTaskSetup::dcvTaskSetup 
    (DiagRegistry reg[], evc_Pgid cpg, DcvRoutineTypes routine)
{
    init (reg, cpg);
    type = routine;
}
void dcvTaskSetup::set_TCN_list(EV_Pgid pg)
{
    evPinIterator pinInfo(pg);

    m_list.clear();
    for (EV_Pgid pin = pinInfo.Next(); !pinInfo.Done(); pin = pinInfo.Next()) 
        m_list.push_back(pin.GetTCNum());
}
