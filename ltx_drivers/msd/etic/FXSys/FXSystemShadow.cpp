#include "FXSystemShadow.h"
#include <Pgid.hxx>

void FX1SyncBusShadow::Init()
{
    for (int i=0; i<128;i++) {
        for (int j=0; j<8; j++ ) {
            m_data->mode[i][j] = false;
        }
    }
}

FX1SystemShadow::FX1SystemShadow(FX1SystemCxtData* cxtData, FX1SystemIndData* indData) :
    m_cxtData(cxtData), m_indData(indData)
{
    int i;

    for (i = 0; i < Num_MSD_MasterClocks; i++) 
        m_MasterClock[i] = new FX1MasterClockShadow(&m_cxtData->MasterClock[i]);

    for (i = 0; i < ev_MaxVSegment; i++) 
        m_vseg[i] = new FX1VSegShadow(&m_cxtData->vseg[i]);

    m_syncBus = new FX1SyncBusShadow(&m_indData->syncBus);

    Init();
}

FX1SystemShadow::~FX1SystemShadow()
{
    int i;

    for (i = 0; i < Num_MSD_MasterClocks; i++) 
        delete m_MasterClock[i];

    for (i = 0; i < ev_MaxVSegment; i++) 
        delete m_vseg[i];

    delete m_syncBus;
}

void FX1SystemShadow::Init()
{
    m_cxtData->mclk_ref  = (MSD_MCLK_REF)TR_NO_INT;
    
    int i;
    for (i = 0; i < Num_MSD_MasterClocks; i++) 
        m_MasterClock[i]->Init();

    for (i = 0; i < ev_MaxVSegment; i++) 
        m_vseg[i]->Init();

    m_syncBus->Init();
    m_cxtData->patternData.Init();
    m_cxtData->regSendWaveforms.Init();
    m_cxtData->acquireWaveforms.Init ();

    m_cxtData->TMUShadow.TestPins =  EV_Pgid::NIL;
    m_cxtData->TMUShadow.ReferencePins  = EV_Pgid::NIL;
    m_cxtData->TMUShadow.ArmPin  =  EV_Pgid::NIL;
	m_cxtData->TMUShadow.hsdiv = 0xAA;
	m_cxtData->TMUShadow.pll_invert = 0x1000;
	m_cxtData->TMUShadow.debug_flag = false;
	m_cxtData->TMUShadow.refclkdiv = 0x7;
	m_cxtData->TMUShadow.internal_start = 0X9;
	m_cxtData->TMUShadow.TMUMuxMode = false;
	m_cxtData->TMUShadow.debug_flag = false;    
	m_cxtData->TMUShadow.tmu_sites = 0;
    m_cxtData->TMUShadow.Timeout = 0;
    m_cxtData->TMUShadow.TimeoutFlag = false;  
     m_cxtData->TMUShadow.FrequencyPeriods = 1;
     m_cxtData->TMUShadow.Samples = 1;
     m_cxtData->TMUShadow.TEDEvents = 1;
     m_cxtData->TMUShadow.on_site_used = false;              
     m_cxtData->TMUShadow.on_site_used = false;
     m_cxtData->TMUShadow.SyncRef[0] = '\0';
     
	m_cxtData->lastPatternLabelExecuted[0] = '\0';
	
	m_indData->patternExecStarted = false;
 
}

void FX1SystemShadow::InitTiming()
{
    m_cxtData->mclk_ref = (MSD_MCLK_REF)TR_NO_INT;
    
    for (int i = 0; i < Num_MSD_MasterClocks; i++) 
        m_MasterClock[i]->Init();

    m_cxtData->patternData.InitTiming();
}

