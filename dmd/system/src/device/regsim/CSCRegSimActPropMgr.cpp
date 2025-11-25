#include <map>
#ifdef DEBUG
    #include "dmd_addr_impl.h"
#endif
#include "CSCRegSimActPropClasses.h"
#include "dmd_addr.h"


ActionPropagationManager ActionPropagationManager::m_actPropMgrInstance;
ActionPropagationManager& ActionPropagationManager::getInstance()
{
    return m_actPropMgrInstance;
}

ActionPropagationManager::ActionPropagationManager()
    :m_pRegSim ( &RegSimManager::getInstance() )
{    
    m_mapAddrToPropagation[ A_VMC_PVL_STREAM ] = new Propagate_VMC_PVL_STREAM();
}

ActionPropagationManager::~ActionPropagationManager()
{   
    delete m_mapAddrToPropagation[ A_VMC_PVL_STREAM ];
}

bool ActionPropagationManager::propagate( csc::UINT32 addr, PropagationArguments* pArgs )
{
    std::map< csc::UINT32, IPropagate* >::iterator iterAddr;
    //TODO: move the search to initialization in Attribute class
    iterAddr = m_mapAddrToPropagation.find( addr );
    if( m_mapAddrToPropagation.end() == iterAddr )
    {
        return false;
    }

    return iterAddr->second->propagate( addr, pArgs );
}
