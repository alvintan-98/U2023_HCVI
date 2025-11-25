#include "Pgid.hxx"
#include "FXConst.h"
#include "Segments.hxx"
#include "string"
#include "FXTmuShadow.h"

FXTmuShadow::FXTmuShadow(FXTmuCxtData* cxtData, FXTmuIndData* indData) : 
    m_cxtData(cxtData) , m_indData(indData) 
{ 
//    m_pinControl = new EVm_MsdPinControl(&m_cxtData->pinControlData, &m_indData->pinControlData);
    
    Init();
}

FXTmuShadow::~FXTmuShadow()
{
//    delete m_pinControl;
}

void FXTmuShadow::Init()
{
    memset (m_cxtData, 0, sizeof (m_cxtData));
    m_cxtData->connectPath = MSD_TMU_DISCONNECTED_PATH;
}




