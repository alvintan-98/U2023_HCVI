
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCLimitCheckingLogger.cpp $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
//
// Date:
// Author:
//
// Description:
//
//
// 08/08/08 KB: Created.
//
#include "CSCLimitCheckingLogger.h"



using namespace CSC::Diag;

#define U32 csc::UINT32

void CSCLimitCheckingLoggerBase::report(bool ok)
{
    m_again = false;
    switch (pBase->ReportMsrmntResult(ok ? keTR_PASSED: keTR_FAILED))
    {
    case keCMD_REPEAT_MEASUREMENT:
        m_again = true; // fall through
    case keCMD_CONTINUE:
        break;
    case keCMD_STOP:
    case keCMD_MAX_FAIL:
        throw keTR_ABORTED;
    }
}
bool CSCLimitCheckingLoggerBase::base_log (const int id_inc, const char *desc, U32 *vplist, double *vallist)
{
    bool ok = true;

    for(U32 j = 1; j <= *vplist; ++j)
        if (! unck_log_chan(id_inc,desc, vplist[j], *vallist++))
            ok = false;
    report(ok);
    return ok;
}
bool CSCLimitCheckingLoggerBase::base_log (const int id_inc,std::stringstream &os, double value)
{
    bool ok = unck_log(id_inc,os, value);
    report (ok);
    return ok;
}
bool CSCLimitCheckingLoggerBase::log_chan (const int id_inc, std::stringstream &os, U32 ch, double val)
{
	bool ret = log_chan(id_inc, os.str().c_str(), ch, val);

	os.clear();
	os.str("");

    return ret;
}
bool CSCLimitCheckingLoggerBase::log_chan (const int id_inc, const char *desc, U32 ch, double val)
{
    bool ok = unck_log_chan(id_inc, desc, ch, val);
    report(ok);
    return ok;
}

bool CSCLimitCheckingLogger::new_chan [NUM_CH_D96];
void CSCLimitCheckingLogger::set_chan_ok (U32 ch, bool ok)
{
    if (new_chan[ch])
    {
        new_chan[ch] = false;
        if (ok){
            //pBase->SetChannelResult(keTR_PASSED, ch);
		}
    }
    if (! ok){
		//pBase->SetChannelResult(keTR_FAILED, ch);
	}
}
bool CSCLimitCheckingLoggerBase::unck_log_chan (const int id_inc, const char *desc, U32 ch, double val)
{
    std::stringstream str;
    set_slot(ch);
    ch %= NUM_CH_D96;
    str << desc << '\t' << ch << '\t';
	// the original code (value < m_lim1) == (value < m_lim2) handles both m_lim2 > m_lim1 and m_lim_1 > m_lim2 cases
	// so have to detect which of them is high/low
	double limLow = m_lim1 < m_lim2 ? m_lim1 : m_lim2;
	double limHigh = m_lim1 > m_lim2 ? m_lim1 : m_lim2;

    bool ok = pBase->m_dlog->DLog(id_inc, desc, val, limLow,  limHigh, U_s, "", DiagSupportLib::GetSlotNumber(), ch);
	if(!ok)
		set_bad();

    set_chan_ok(ch, ok);
    return ok;
}
void CSCLimitCheckingLogger::initChannelResults (void)
{
    for (U32 j = 0; j < NUM_CH_D96; ++j)
        new_chan[j] = true;
}
bool CSCLimitCheckingLoggerBase::unck_log (const int id_inc,std::stringstream &os, double value)
{
    bool bad = (value < m_lim1) == (value < m_lim2);

    //teDcLogLevel level = keDCLOG_PASS;
   /* os << value * m_scale << '\t'
        << m_lim1 * m_scale << '\t' << m_lim2 * m_scale<< '\t'
        << m_unit << '\t';*/
    if (bad)
    {
        //level = keDCLOG_FAIL;
        set_bad();
      //  os << "***FAIL***\n";
    }
     //os << "PASS\n";
   // pBase->m_dlog->DLogTestMessage(1, slot_name());
   // pBase->LogMessage(1,os);
	double LowLimit, HighLimit;
	if (m_lim1 < m_lim2) {
		LowLimit = m_lim1;
		HighLimit = m_lim2;
	} else
	{
		LowLimit = m_lim2;
		HighLimit = m_lim1;
	}
	//	pBase->m_dlog->DLog(id_inc, os.str().c_str(), value , LowLimit* m_scale,HighLimit* m_scale, U_s, "", DiagSupportLib::GetSlotNumber(), 	TR_NO_INT);
	pBase->m_dlog->DLog(
			/* int                   testINumber    */ id_inc,
			/* int                   slot           */ DiagSupportLib::GetSlotNumber(),
			/* int                   channel        */ TR_NO_INT,
			/* double                value          */ value,
			/* double                expected       */ TR_NO_FLOAT,
			/* double                loLimit		*/ LowLimit,
			/* double                hiLimit		*/ HighLimit,
			/* DCV::DLOG_SCALE_ENUM  displayScaling */ DLOG_SCALE_AUTO,
			/* DCV::DLOG_UNIT_ENUM   baseUnit       */ DLOG_UNIT_SEC,
			/* const char           *comment        */ os.str().c_str()
			/* int                   numDigits      */ /* default*/
			/* DCV::STDF_RATIO_ENUM  stdfRatio      */ /* default*/
		);
	os.clear();
    os.str("");

    return ! bad;
}
CSCLimitCheckingLogger::CSCLimitCheckingLogger
    (CSCDynamicFormatLogic *pB, double lim1, double lim2, const char *unit)
: CSCLimitCheckingLoggerBase (pB, lim1, lim2, unit)
{
    pDFL = pB;
    m_bad = false;
}
CSCLimitCheckingLoggerBase::CSCLimitCheckingLoggerBase
    (CTaskBase *pB, double lim1, double lim2, const char *unit)
{
    m_again = false;
    pBase = pB;
    m_unit = unit;
    m_lim1 = lim1;
    m_lim2 = lim2;
    switch (*unit)
    {
    case 'f': m_scale = 1e15; break;
    case 'p': m_scale = 1e12; break;
    case 'n': m_scale = 1e9;  break;
    case 'u': m_scale = 1e6;  break;
    case 'm': m_scale = 1e3;  break;
    case 'K': m_scale = 1e-3; break;
    case 'M': m_scale = 1e-6; break;
    case 'G': m_scale = 1e-9; break;
    case 'T': m_scale = 1e-12; break;
    default: m_scale = 1; break;
    }
}
teDiagResult CSCLimitCheckingLogger::result (teDiagResult prev)
{
    switch (prev)
    {
    case CSC::Diag::keCalDiagAborted: break;
    case CSC::Diag::keCalDiagFail: break;
    case CSC::Diag::keCalDiagPass:
        if(m_bad)
            prev = CSC::Diag::keCalDiagFail;
        break;
    case CSC::Diag::keCalDiagNone:
        prev = m_bad ? keCalDiagFail : keCalDiagPass;
        break;
    case CSC::Diag::keDiagErrorCode_Last:
        ASSERT (false);
    break;
    }
    return prev;
}
void CSCLimitCheckingLogger::reset (void)
{
    m_bad = false;
}
void CSCLimitCheckingLogger::set_bad (void)
{
    m_bad = true;
}
const char *CSCLimitCheckingLogger::slot_name(void)
{
    return pDFL->GetSlotName();
}
//
// It seems that overloaded functions canot be split between a base class
// and a derived class.  So, we use wrappers
//
bool CSCLimitCheckingLogger::log (int id, const char *desc, U32 *vplist, double *vallist)
{
    return base_log(id,desc, vplist, vallist);
}
bool CSCLimitCheckingLogger::log (const int id_inc, std::stringstream &os, U32 *vplist, double *vallist)
{
	bool ret = base_log(id_inc,os.str().c_str(), vplist, vallist);
	os.clear();
	os.str("");
    return ret;
}
bool CSCLimitCheckingLogger::log (const int id_inc ,std::stringstream &os, double val)
{
    return base_log(id_inc,os, val);
}
bool CSCMultiSlotLimitLogger::log (const int id_inc,std::stringstream &os, U32 *vplist, double *vallist)
{
	bool ret = base_log(id_inc,os.str().c_str(), vplist, vallist);
	os.clear();
	os.str("");
    return ret;
}
//
// the different one
//
bool CSCMultiSlotLimitLogger::log
    (const int id_inc,std::stringstream &os, STargetLocation &slot, double val)
{
    m_targloc = &slot;
    return base_log(id_inc,os, val);
}
bool CSCMultiSlotLimitLogger::log (const int id_inc,const char *desc, STargetLocation &slot, double val)
{
    std::stringstream str;
    str << desc;
    return log (id_inc,str, slot, val);
}
CSCMultiSlotLimitLogger::CSCMultiSlotLimitLogger
    (CTaskBase *base, Dpin96TimingTestBaseClass *tt_base,
        double lim1, double lim2, const char *unit) :
CSCLimitCheckingLoggerBase(base, lim1, lim2, unit),
m_base (*base), m_tt_base (*tt_base)
{
    m_cur_slot = NULL;
}
const char *CSCMultiSlotLimitLogger::slot_name(void)
{
    static char buf[10];
    sprintf (buf, "S%d\t", m_targloc->slotID);
    return buf;
}

int CSCMultiSlotLimitLogger::m_NumTargets;
STargetLocation *CSCMultiSlotLimitLogger::m_parrTargets;
CSCMultiSlotLimitLogger::slot_item
    CSCMultiSlotLimitLogger::m_slot_map[csc::NUMINSTRUMENTS];

void CSCMultiSlotLimitLogger::set_slot (U32 ch)
{
    m_cur_slot = &m_slot_map[ch / NUM_CH_D96];
    m_targloc = m_cur_slot->slot;
    if (! m_targloc)
    {
        CSCDPIN96CardImp *pDpin = m_tt_base.dpinCardImpForSignal(ch);
        int j, slot = pDpin->getSlot();

        for (j = 0; j < m_NumTargets; ++j)
        {
            STargetLocation &loc(m_parrTargets[j]);
            if (slot == loc.slotID)
                m_targloc  = m_cur_slot->slot = &loc;
        }
        for (j = 0; j < NUM_CH_D96; ++j)
            m_cur_slot->new_chan[j] = true;
    }
    ASSERT (m_targloc);
}
void CSCMultiSlotLimitLogger::set_bad (void)
{
    m_targloc->result = keTR_FAILED;
}
void CSCMultiSlotLimitLogger::set_chan_ok (U32 ch, bool ok)
{
    bool skip = ok;
    assert (m_cur_slot);
    if (m_cur_slot->new_chan[ch])
        skip = m_cur_slot->new_chan[ch] = false;
    if (skip)
        return;
    //m_base.SetChannelResult
        //(ok ? keTR_PASSED : keTR_FAILED, ch, m_targloc->slotID);
}
bool CSCMultiSlotLimitLogger::GetAllTargetsLocation
    (CTaskBase *pBase, int *pNumTargets, STargetLocation **parrTargets)
{
	for (U32 j = 0; j < csc::NUMINSTRUMENTS; ++j)
		m_slot_map[j].slot = NULL;

	std::vector<int> vSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	for (int i = 0 ; i < vSlot.size(); ++ i)
	{
		(*parrTargets)[i].slotID = vSlot[i];
		*pNumTargets = i+1;
	}
	// bool ret = pBase->GetAllTargetsLocation(pNumTargets, parrTargets);
	m_NumTargets = *pNumTargets;
	m_parrTargets = *parrTargets;
	///..
	//m_NumTargets = 6000;
	for (int j = 0; j < m_NumTargets; ++j)
		m_parrTargets[j].result = keTR_PASSED;
	return 1;//ret;
}
