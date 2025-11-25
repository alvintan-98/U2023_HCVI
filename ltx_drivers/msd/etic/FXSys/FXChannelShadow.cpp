#include "FXChannelShadow.h"

FX1ChannelShadow::FX1ChannelShadow(FX1ChannelCxtData* cxtData, FX1ChannelIndData* indData) : 
    m_cxtData(cxtData) , m_indData(indData) 
{ 
    m_pinControl = new EVm_MsdPinControl(&m_cxtData->pinControlData, &m_indData->pinControlData);
    
    Init();
}

FX1ChannelShadow::~FX1ChannelShadow()
{
    delete m_pinControl;
}

void FX1ChannelShadow::Init()
{
    MsdPinLevels().Init();
    MsdPinControl().Init();
    m_cxtData->maskFails = false;
    m_cxtData->dspSendModeNeedsUpdate = false;
    m_cxtData->dspSendMode = MSD_DSP_SEND_NONE;
    InitTiming();
}

void FX1ChannelShadow::InitTiming()
{
    for (int i = 0; i < Num_MSD_TimeSets; i++) 
        MsdPinTimeSets(i).Init();
    
    m_cxtData->clock = (MSD_TSET_CLK)TR_NO_INT;
    m_cxtData->sync_clock_mode = (MSD_SYNC_CLK_MODE)TR_NO_INT;
    m_cxtData->drive_off_mode = MSD_DRIVE_OFF_ALWAYS_ENABLED;
    m_cxtData->drive_off_status = MSD_UPDATE_NEEDED;
}

