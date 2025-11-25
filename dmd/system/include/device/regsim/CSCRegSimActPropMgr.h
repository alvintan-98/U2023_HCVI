#ifndef _REG_SIM_PROPAGATION_MANAGER_H_
#define _REG_SIM_PROPAGATION_MANAGER_H_

#include <map>
#include "CSCRegSimManager.h"
/**********************************************************************/
//>>this is the default Argument data structure
struct PropagationArguments
{
    //csc::UINT32 m_address;
    csc::UINT16 m_boardID;
    ChipId m_chipId;
    const csc::UINT32* m_pData;
    csc::UINT32 m_dataCount;


    csc::UINT16 m_module;
    csc::UINT16 m_slot;
    //ChipType m_chipType; this is probaboy extra, review!
    
    bool m_result;
    void* pOtherArgs;
};
//<<

class IPropagate
{
public:    
    //typedef bool (IPropagate::*PropagationRoutine)( csc::UINT32 addr, void* );
    IPropagate( csc::UINT32 genericAddress )
        :m_genericAddress( genericAddress )
    {}

    virtual bool propagate( csc::UINT32 addr, PropagationArguments* pArgs ) = 0;
    virtual ~IPropagate(){}

protected:
    csc::UINT32 m_genericAddress;
};


class ActionPropagationManager
{    
public:
    static ActionPropagationManager& getInstance();
    bool propagate( csc::UINT32 addr, PropagationArguments* pArgs );

private:
    static ActionPropagationManager m_actPropMgrInstance;
    ActionPropagationManager();
    ~ActionPropagationManager();

    RegSimManager* m_pRegSim;
    std::map< csc::UINT32, IPropagate* > m_mapAddrToPropagation;
};
/**********************************************************************/
#endif //_REG_SIM_PROPAGATION_MANAGER_H_
