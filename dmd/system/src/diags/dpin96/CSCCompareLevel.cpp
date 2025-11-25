//
// CSCCompareLevel.cpp
// Kurt Bunce May 12, 2008
//
//  We want to be able to run comparator levels in different modes.  A
//  paramaterter in the xml file selects whetehter both comparators are set to
//  the same voltage or one is set out of the way.  With both active, the
//  slowest one defines our timing.  legal values for the parameter or one or
//  two.  The release version will force one active comparator.
//

#include "CSCCompareLevel.h"
#include "CSCDynamicFormatLogic.h"
#include "map"
#include <string>
#include "string"

bool CSC::Diag::CSCCompareLevel::compare_outway;

void CSC::Diag::CSCCompareLevel::format_levels (U32 ch, U32 fmt)
{
    const double 
        vol_ow = -0.5,
        voh_ow = 5.8;

    if (compare_outway)
        switch (fmt)
        {
        case RT_FMT_DH :
        case RT_FMT_EH :
            setlvls(ch, m_vmid, vol_ow);
            break;
        case RT_FMT_DL :
        case RT_FMT_EL :
            setlvls (ch, voh_ow, m_vmid);
            break;
        default:
            throw CSCErrorInvalidParam() ;

        }
}


void CSC::Diag::CSCCompareLevel::getParams 
    (CTaskBase *tbase, const char *key, int active)
{
    compare_outway = true;

#ifdef DEBUG_MODE
    if (0 == active){
		int val = 0;
        if(DiagSupportLib::GetCharParameter(key, val)){
			active = val;
		}
	}
    if (2 == active)
        compare_outway = false;
#endif
}


CSC::Diag::CSCCompareLevel_single::CSCCompareLevel_single 
    (CSCDPIN96CardImp *pImp, double vmid) :
        CSCCompareLevel (vmid)
{
    m_pImp = pImp;
}

CSC::Diag::CSCCompareLevel_multi::CSCCompareLevel_multi 
    (CSCDPIN96Type *pImp, double vmid) :
        CSCCompareLevel (vmid)
{
    m_pImp = pImp;
}
CSC::Diag::CSCCompareLevel::CSCCompareLevel (double vmid)
{
    m_vmid = vmid;
}
// Templates anyone???
void CSC::Diag::CSCCompareLevel_single::setlvls (U32 ch, double voh, double vol)
{
    m_pImp->setVOH(ch, PE_LEVEL_RANGE, voh);
    m_pImp->setVOL(ch, PE_LEVEL_RANGE, vol);
}
void CSC::Diag::CSCCompareLevel_multi::setlvls (U32 ch, double voh, double vol)
{
    m_pImp->setVOH(ch, PE_LEVEL_RANGE, voh);
    m_pImp->setVOL(ch, PE_LEVEL_RANGE, vol);
}

