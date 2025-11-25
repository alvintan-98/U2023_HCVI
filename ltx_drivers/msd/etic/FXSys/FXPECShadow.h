#ifndef FXPECSHADOW_H
#define FXPECSHADOW_H
#include <evx_typedefs.hxx>
#include <EVm_Include.h>

struct FX1PECCxtData {
    VSegmentID segmentID;
    double     a0_period;     // The user setting for the A0 clock period.
                                // TR_NO_FLOAT indicates that it's undefined.
    MSD_UPDATE_STATUS a0_status;  // Indicates if the A0 period 
                        // needs to be reprogrammed. TR_NO_INT means
                    // it's unknown.  
};

struct FX1PECIndData {
    int stub;
};

class FX1PECShadow {
public:
    FX1PECShadow(FX1PECCxtData* cxtData, FX1PECIndData* indData) :
        m_indData(indData), m_cxtData(cxtData) { Init();}

    void Init();
    void InitTiming();

    void SetVSegID(const VSegmentID vseg)
        {m_cxtData->segmentID = vseg;}
    void GetVSegID(VSegmentID& vseg)
        {vseg = m_cxtData->segmentID;}

    void SetA0Period (const double period)
        {m_cxtData->a0_period = period;}
    void GetA0Period (double& period)
        {period = m_cxtData->a0_period;}

    void SetA0PeriodStatus(const MSD_UPDATE_STATUS sts)
    	{m_cxtData->a0_status = sts;}
    bool IsA0PeriodDirty()
    	{return m_cxtData->a0_status == MSD_UPDATE_NEEDED;}
    bool IsA0PeriodValid()
    	{return m_cxtData->a0_status != (MSD_UPDATE_STATUS)TR_NO_INT;}

private:
    FX1PECIndData* m_indData;
    FX1PECCxtData* m_cxtData;
};

inline void FX1PECShadow::Init()
{
    m_cxtData->segmentID = 0;
    InitTiming();
}

inline void FX1PECShadow::InitTiming()
{
    m_cxtData->a0_period = TR_NO_FLOAT;
    m_cxtData->a0_status = (MSD_UPDATE_STATUS)TR_NO_INT;
}



#endif //FXPECSHADOW_H

