#include "CorrectionManager.h"


CorrectionManager::CorrectionManager()
: m_enabled(16, calObjectType::user), //we know there will be at least 16 correctors
m_correctorList(16),
m_extCorrectorList(16)
{
    for(auto &ptr : m_extCorrectorList) {
        ptr = new IqCorrector("NoCorrector");
    }
}

CorrectionManager::~CorrectionManager()
{
    for(auto &ptr : m_extCorrectorList) {
        if(ptr)
            delete ptr;
    }
}

CorrectionManager& CorrectionManager::get()
{
    static CorrectionManager manager;
    return manager;
}

WaveCorrector* CorrectionManager::GetWaveCorrector(int correctorIndex)
{
    if(GetCalType(correctorIndex) == calObjectType::user)
        return nullptr;
    
    return m_correctorList[correctorIndex].get();
}

IqCorrector* CorrectionManager::GetCorrector(int correctorIndex)
{
    if(GetCalType(correctorIndex) == calObjectType::user) {
        return m_extCorrectorList[correctorIndex];
    }
    
    return m_correctorList[correctorIndex].get();
}

void CorrectionManager::SetUserObject(IqCorrector* iqPtr, int correctorIndex)
{
    if(m_extCorrectorList[correctorIndex]){
        delete m_extCorrectorList[correctorIndex];
    }
    
    m_extCorrectorList[correctorIndex] = iqPtr;
}

void CorrectionManager::Enable(calObjectType calType, int correctorIndex)
{
    if(correctorIndex > m_enabled.size()-1){
        m_enabled.resize(correctorIndex+1, calObjectType::user);
        m_correctorList.resize(correctorIndex+1);
        m_extCorrectorList.resize(correctorIndex+1, nullptr);
        
    }

    if(calType == calObjectType::internal) {
        if(m_correctorList[correctorIndex].get() == nullptr){
            m_correctorList[correctorIndex] = std::move(std::unique_ptr<WaveCorrector>(new WaveCorrector));
        }
    }
    else {
        if(!m_extCorrectorList[correctorIndex]) {
            m_extCorrectorList[correctorIndex] = new IqCorrector("NoCorrector");
        }
    }
    
    m_enabled[correctorIndex] = calType;
}

void CorrectionManager::Disable(int correctorIndex)
{
    m_enabled[correctorIndex] = calObjectType::user;
    
    if(m_extCorrectorList[correctorIndex])
         delete m_extCorrectorList[correctorIndex];
            
    m_extCorrectorList[correctorIndex] = new IqCorrector("NoCorrector");    
}

calObjectType CorrectionManager::GetCalType(int correctorIndex)
{
    if(correctorIndex > m_enabled.size() -1){
        Enable(calObjectType::user, correctorIndex);
    }
        
    return m_enabled[correctorIndex];
}
