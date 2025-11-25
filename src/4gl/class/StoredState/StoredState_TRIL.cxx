
#include <TestProg.hxx>
#if PHASE_EXEC_LIB
#endif
#include "dev/UTLDigitalSupport.h"
#include "UTL_ModelInterface.h"
#include "vector"
#include "UTLErrorHandlerSA.hxx"
#undef TC

boolean ev_StoredStateId::
OpenAppend()      /* Append to an existing stored state */
{
#ifdef PHASE_EXEC_LIB
    TR_DEBUG1(EV_STORED_STATE,BIT_2,0,"OpenAppend ev_StoredStateId %d",Parts.Id);
    if (Valid()) { /* If it does not exists yet, then create it otherwise it is an error */
        boolean Ret = TRUE;
        /* now open the ID */
        if (Parts.SS_Type == HWCell)
            Ret = (UTL_HWCellStoredStateRegistry::Instance()->OpenAppend(Parts.Id)) ? TRUE : FALSE;
        else
            Ret = UTL_OpenStoredState(Parts.Id);

        TR_DEBUG1(EV_STORED_STATE,BIT_2,0,
                  "Returning %s", (Ret ? "TRUE" : "FALSE"));
        return(Ret); 
    } else {
        TR_DEBUG0(EV_STORED_STATE,BIT_2,0,
                  "Returning FALSE: Not already allocated");
        return(FALSE);
    }
#else /* PHASE_EXEC_LIB */
    return(FALSE);
#endif
}

void ev_StoredStateId::
Close()    /* close stored state */
{
#ifdef PHASE_EXEC_LIB
    TR_DEBUG1(EV_STORED_STATE,BIT_2,0,"Closing ev_StoredStateId %d",Parts.Id);
    if (Valid())        /* there is something to close */
    {
        if (Parts.SS_Type == HWCell)
            UTL_HWCellStoredStateRegistry::Instance()->Close();
        else
            UTL_CloseStoredState();
    }
#endif
}

boolean ev_StoredStateId::
Delete()    /* Delete the Stored State */
{
#ifdef PHASE_EXEC_LIB
    TR_DEBUG1(EV_STORED_STATE, BIT_2, 0, "Deleting ev_StoredStateId %d", Parts.Id);

    if ((boolean)(Parts.Id != EV_SS_ID_INVALID && Parts.SS_Type != Illegal &&
                  ValidStoredStateId(Parts.Id, Parts.Tc)))
    {
        if (Parts.SS_Type == HWCell)
            UTL_HWCellStoredStateRegistry::Instance()->Delete(Parts.Id);
        else
            UTL_DeleteStoredState(Parts.Id);

        DelValidStoredStateId(Parts.Id);
        utl_MasterStoredStateIdList::Instance()->FreeId(Parts.Id);
        Zap();  /* Reduced to old values */
        return (TRUE);
    }
    else
        return (FALSE);
#else /* PHASE_EXEC_LIB */
    return (FALSE);
#endif
}


boolean ev_StoredStateId::
Create(StoredStateType type)    /* Create a Stored State */
{
#ifdef PHASE_EXEC_LIB
    TR_DEBUG1(EV_STORED_STATE, BIT_2, 0, "Creating ev_StoredStateId %d", Parts.Id);

    boolean Ret = TRUE;
    if (Valid())
    {
        Delete();
    }
    Parts.SS_Type = type;
    Parts.Tc = StoredStateId_Transaction;
    Parts.Id = utl_MasterStoredStateIdList::Instance()->AllocateId(*this);
    switch (type)
    {
    case Sequential:
        UTL_CreateStoredState(UTL_SEQUENTIAL, Parts.Id); break;
    case NonSequential:
        UTL_CreateStoredState(UTL_NON_SEQUENTIAL, Parts.Id); break;
    case HWCell:
        UTL_HWCellStoredStateRegistry::Instance()->Create(Parts.Id); break;
    }
    Ret = (Parts.Id != EV_SS_ID_INVALID);
    AddValidStoredStateId(Parts.Id, *this);

    return (Ret);
#else /* PHASE_EXEC_LIB */
    return (FALSE);
#endif
}


void ev_StoredStateId::
Execute(ev_SiteNumber Site ) const   /* Execute a Stored State */
{
#ifdef PHASE_EXEC_LIB
    TR_DEBUG2(EV_STORED_STATE,BIT_2,0,"Execute ev_StoredStateId %d Site = %d ",Parts.Id, Site);

    if (Valid() ) {     /* Valid Id */
        if (Parts.SS_Type == HWCell)
            UTL_HWCellStoredStateRegistry::Instance()->Execute(Parts.Id);
        else
            UTL_ExecuteStoredState(Parts.Id);
    }
#endif
}

void ev_StoredStateId::
Execute() const   /* Execute a Stored State */
{
#ifdef PHASE_EXEC_LIB
    TR_DEBUG1(EV_STORED_STATE, BIT_2, 0, "Execute ev_StoredStateId %d", Parts.Id);

    if (Valid())   /* Valid Id */
    {
        if (Parts.SS_Type == HWCell)
            UTL_HWCellStoredStateRegistry::Instance()->Execute(Parts.Id);
        else
            UTL_ExecuteStoredState(Parts.Id);
    }
#endif
}

void ev_StoredStateId::
IncrementTC()
{
    ev_StoredStateId Temp;
    Temp.Parts.Tc = StoredStateId_Transaction + 1;
    unsigned32 new_tc = Temp.GetTC();
    if (new_tc == 0)            /* protect against zero being the transaction count */
        new_tc = 1;
    StoredStateId_Transaction = new_tc;
}

/******************************************************************************/
//
// This singleton class globally manages and allocates stored state IDs
utl_MasterStoredStateIdList* utl_MasterStoredStateIdList::m_instance = NULL;

utl_MasterStoredStateIdList::utl_MasterStoredStateIdList() : m_nextId(1)
{
}

utl_MasterStoredStateIdList* utl_MasterStoredStateIdList::Instance()
{
    if (m_instance == NULL)
        m_instance = new utl_MasterStoredStateIdList();
    return (m_instance);
}

int16_t utl_MasterStoredStateIdList::AllocateId(ev_StoredStateId& ssid)     // allocate an Id
{
    int allocatedId = -1;
    if (!m_freeList.empty())                  // if the free list contains any unused IDs
    {
        allocatedId = *(m_freeList.begin());         // return the first element in the free list
        m_freeList.erase(m_freeList.begin()); // remove from the free list
    }
    else                                      // allocate a new Id
    {
        allocatedId = m_nextId++;
    }
    m_storedStateIdList[allocatedId] = ssid;
    return (allocatedId);
}

void utl_MasterStoredStateIdList::FreeId(int16_t id) // free an allocated Id
{
    m_freeList.insert(id);
    m_storedStateIdList.erase(id);
}

/******************************************************************************/

UTL_HWCellStoredState::UTL_HWCellStoredState(int pgid, int id, const UTL::FloatM& value, int modifier, int hwType, int property_id, intptr_t driver_id, unsigned int flags) :
   m_pgid(pgid), m_id(id), m_value(value), m_modifier(modifier), m_hwType(hwType), m_flags(flags), m_property_id(property_id), m_driver_id(driver_id) 
{ 
};

bool UTL_HWCellStoredState::Execute() const
{ 
    bool rval = false;
#ifdef PHASE_EXEC_LIB
    rval = UTL_ExecHwCell(m_pgid, m_id, m_value, m_modifier, m_hwType, m_property_id, m_driver_id, m_flags);
#endif
    return (rval); 
}

UTL_HWCellStoredStateArray::UTL_HWCellStoredStateArray() 
{ 
};

bool UTL_HWCellStoredStateArray::Execute() const
{
    bool rval = true;
    for(const UTL_HWCellStoredState &cell : m_cellList) {
#ifdef PHASE_EXEC_LIB
		// The following is the Levels object optimization. The EVp_LEVELS_ID param will contain the LevelsID in
		// the modifier field. The UTL_OptimizeLevels will determine if optimization is needed.
        if ((cell.m_id == EVp_LEVELS_ID) && (cell.m_hwType == -1) && (cell.m_modifier >= 0) && UTL_OptimizeLevels(cell.m_modifier))
            break;
#endif
        rval &= cell.Execute();
    }
    return rval;
}

void UTL_HWCellStoredStateArray::Add(int pgid, int id, const UTL::FloatM& value, int modifier, int hwType, int property_id, intptr_t driver_id, unsigned int flags)
{
    m_cellList.push_back(UTL_HWCellStoredState(pgid, id, value, modifier, hwType, property_id, driver_id, flags));
}

UTL_HWCellStoredStateRegistry* UTL_HWCellStoredStateRegistry::m_instance = NULL;

UTL_HWCellStoredStateRegistry::UTL_HWCellStoredStateRegistry() : openStoredStateId(-1)
{
}

UTL_HWCellStoredStateRegistry* UTL_HWCellStoredStateRegistry::Instance()
{
    if (m_instance == NULL)
        m_instance = new UTL_HWCellStoredStateRegistry();
    return (m_instance);
}

void UTL_HWCellStoredStateRegistry::Create(unsigned int storedStateId)
{
    m_storedStateRegistry[storedStateId]; // touch the entry to create it
}

bool UTL_HWCellStoredStateRegistry::HaveStoredState(unsigned int storedStateId)
{
    return (m_storedStateRegistry.count(storedStateId) != 0);
}

void UTL_HWCellStoredStateRegistry::Delete(unsigned int storedStateId)
{
    if (m_storedStateRegistry.count(storedStateId) != 0)
        m_storedStateRegistry.erase(storedStateId);
}

bool UTL_HWCellStoredStateRegistry::StoredStateIsOpen()
{
    return (openStoredStateId != -1);
}

bool UTL_HWCellStoredStateRegistry::OpenAppend(unsigned int storedStateId)
{
    bool rval = HaveStoredState(storedStateId);
    if (rval)
        openStoredStateId = storedStateId;
    return rval;
}

void UTL_HWCellStoredStateRegistry::Close()
{
    openStoredStateId = -1;
}

void UTL_HWCellStoredStateRegistry::Add(int pgid, int id, const UTL::FloatM& value, int modifier, int hwType, int property_id, intptr_t driver_id, unsigned int flags)
{
    if (openStoredStateId != -1)
        m_storedStateRegistry[openStoredStateId].Add(pgid, id, value, modifier, hwType, property_id, driver_id, flags);
    else
        UTL_ReportError(UTL_ERR_INTERNAL, "UTL_HWCellStoredStateRegistry::Add Error, no stored state is open for recording", 0, __FILE__, __LINE__);
}

bool UTL_HWCellStoredStateRegistry::Execute(unsigned int storedStateId)
{
    return m_storedStateRegistry[storedStateId].Execute();
}

