#include "cached_state_info.hxx"
#include "sync_sem.hxx"
#include <pthread.h>
#include <cstring>
using namespace cached_state;



#if !defined (CDBG_INTRO)
#    define CDBG_INTRO cerr << __FILE__ << ":" << __LINE__ << " - "
#endif
#if !defined (DBG)
#if defined (OLD_DEBUG)
//    DBG executes statement within () when DEBUG is defined; NDBG is opposite
#    define DBG(tokens)            tokens
#    define DBG_OUT(tokens)        CDBG_INTRO << tokens << '\n'
#    define NDBG(tokens)
//    DBG_VAL prints out the value of the variable; ex: xyz=21
#    define DBG_VAL(var)         CDBG_INTRO #var "=" << (var) << '\n'
#else
#    define DBG(tokens)
#    define DBG_OUT(tokens)
#    define NDBG(tokens)            tokens
#    define DBG_VAL(var)
#endif // OLD_DEBUG
#endif // DBG




// singleton instance and access
static cached_state_info_t cached_state_info_instance;

// Linux
static pthread_rwlock_t cached_info_lock = PTHREAD_RWLOCK_INITIALIZER;
#define CACHE_UNLOCK pthread_rwlock_unlock(&cached_info_lock)
#define CACHE_RDLOCK pthread_rwlock_rdlock(&cached_info_lock)
#define CACHE_WRLOCK pthread_rwlock_wrlock(&cached_info_lock)
#define CACHE_UNLOCK_IMA(mod) pthread_rwlock_unlock(cached_state_info_ima::get_rw_lock_by_module(mod))
#define CACHE_RDLOCK_IMA(mod) pthread_rwlock_rdlock(cached_state_info_ima::get_rw_lock_by_module(mod))
#define CACHE_WRLOCK_IMA(mod) pthread_rwlock_wrlock(cached_state_info_ima::get_rw_lock_by_module(mod))

////////////////////////////////////////////////////////////////////////////////
// cached_state_info_ima
////////////////////////////////////////////////////////////////////////////////
static std::vector<cached_state_info_ima::cache_with_lock*> vec_cache_state;
cached_state_info_ima::~cached_state_info_ima()
{
    cache_with_lock* pCache_with_lock;
    for (unsigned int i = 0; i < vec_cache_state.size(); ++i)
    {
        pCache_with_lock = vec_cache_state[i];
        delete pCache_with_lock->p_cached_state_info_t;
        pthread_rwlock_destroy(pCache_with_lock->p_pthread_rwlock_t);

        delete pCache_with_lock;
    }
    vec_cache_state.clear();
}

void cached_state_info_ima::createCacheState(unsigned int iModule)
{
    if(vec_cache_state.size() > iModule)
        return;

    cache_with_lock* pCache_with_lock = new cache_with_lock;

    cached_state_info_t* p_sng = new cached_state_info_t;

    pthread_rwlock_t* pLock = new pthread_rwlock_t;
    pthread_rwlock_init(pLock, NULL);

    pCache_with_lock->p_cached_state_info_t = p_sng;
    pCache_with_lock->p_pthread_rwlock_t = pLock;

    vec_cache_state.push_back(pCache_with_lock);
}

cached_state_info_t* cached_state_info_ima::get_cache_state_by_modude(unsigned int iModule)
{
    if (vec_cache_state.size() <= iModule)
        return NULL;
    return vec_cache_state[iModule]->p_cached_state_info_t;
}

pthread_rwlock_t* cached_state_info_ima::get_rw_lock_by_module(unsigned int iModule)
{
    if (vec_cache_state.size() <= iModule)
        return NULL;
    return vec_cache_state[iModule]->p_pthread_rwlock_t;
}

static cached_state_info_ima cached_state_creator_instance;


////////////////////////////////////////////////////////////////////////////////
// cached_state_info_token
////////////////////////////////////////////////////////////////////////////////


cached_state_info_t& cached_state_info_token::data()
{
    if (m_iModule == -1)
        return cached_state_info_instance;
    else
        return *(cached_state_info_ima::get_cache_state_by_modude(m_iModule));
}

const cached_state_info_t& cached_state_info_token::data() const
{
    if (m_iModule == -1)
        return cached_state_info_instance;
    else
        return *(cached_state_info_ima::get_cache_state_by_modude(m_iModule));
}

void cached_state_info_token::unlock() const
{
    if (m_iModule == -1)
    {
        CACHE_UNLOCK;
    }
    else
    {
        CACHE_UNLOCK_IMA(m_iModule);
    }
}

void cached_state_info_token::rdlock() const
{
    if (m_iModule == -1)
    {
        CACHE_RDLOCK;
    }
    else
    {
        CACHE_RDLOCK_IMA(m_iModule);
    }
}

void cached_state_info_token::wrlock()
{
    if (m_iModule == -1)
    {
        CACHE_WRLOCK;
    }
    else
    {
        CACHE_WRLOCK_IMA(m_iModule);
    }
}



////////////////////////////////////////////////////////////////////////////////
// cached_state_info_t
////////////////////////////////////////////////////////////////////////////////


void cached_state_info_t::dlogChange(const EVX_DLOG_STATE state)
{
    switch (state)
    {
        case EVX_CADENCE_DLOG_OFF: 
        case EVX_CADENCE_DLOG_ON: 
        case EVX_CADENCE_DLOG_FILTER_CHANGE: 
        case EVX_CADENCE_DLIST_OFF: 
        case EVX_CADENCE_DLIST_ON: 
        case EVX_CADENCE_DLIST_PRINTER_ON: 
        case EVX_CADENCE_DLIST_PRINTER_OFF: 
        case EVX_CADENCE_DLIST_FILTER_CHANGE: 
        case EVX_DLOG_OFF: 
        case EVX_DLOG_ON: 
        case EVX_DLOG_FILTER_CHANGE:
        case EVX_DLIST_OFF: 
        case EVX_DLIST_ON:    
        default: break; 
    }
    // currently does nothing
}


void cached_state_info_t::expressionChange(const char *expr_obj_name, const char *expr_name,
                          const char *expr_value, int /*site*/)
{
    // Optool only needs to know TestProgData's expressions 
    if (expr_obj_name && strcmp(expr_obj_name, "TestProgData") == 0)
    {
        // expr_name is an extended name in this format:<object_name>.<expr_name>
        if (expr_name && expr_value)
        {
            const char* var_name = strchr(expr_name, '.');
            if (!var_name || *var_name == '\0') { return; }
            ++var_name; // move past dot
            if      (strcmp(var_name, "Operator") == 0)           { setOperator(expr_value); }
            else if (strcmp(var_name, "LotId") == 0)              { setLotId(expr_value); }
            else if (strcmp(var_name, "SublotId") == 0)           { setSublotId(expr_value); }
            else if (strcmp(var_name, "WaferId") == 0)            { setWaferId(expr_value); }
            else if (strcmp(var_name, "Device") == 0)             { setDevice(expr_value); }
            else if (strcmp(var_name, "ActiveFlowName") == 0)     { setActiveFlowName(expr_value); }
            else if (strcmp(var_name, "ActiveWaferMapName") == 0) { setActiveWaferMapName(expr_value); }
            else if (strcmp(var_name, "ActiveBinMapName") == 0)   { setActiveBinMapName(expr_value); }
            else if (strcmp(var_name, "ActiveLoadBrdName") == 0)  { setActiveLoadBrdName(expr_value); }
            else if (strcmp(var_name, "ActiveLimitTableName") == 0) { setActiveLimitTableName(expr_value); }
        }
    }
}



//void cached_state_info_t::objectChange(const XClientMessageEvent /*xmsg*/)
//{
//}



void cached_state_info_t::programChange(const EVX_PROGRAM_STATE state, const char* text_message)
{
	setProgramState(static_cast<const int>(state));
    setProgramStateMsg(text_message);
    switch (state)
    {
        case EVX_PROGRAM_PATHNAME_CHANGED:
            invalidate_text(itm::program_path);
            break;
        case EVX_PROGRAM_NAME_CHANGED:
            invalidate_text(itm::program_name);
            break;
      //case EVX_PROGRAM_OPERATOR_CHANGE: // Duplicate action: see expressionChange()                                  
      //    break;
      //case EVX_PROGRAM_SUBLOT_ID_CHANGE:// Duplicate action: see expressionChange()
      //    break;
      case EVX_PROGRAM_LOT_ID_CHANGE: // expressionChange is dependent upon registration of TestProgData so we want the redundancy incase
           if (text_message && (text_message[0] != '\0'))
               setLotId(text_message);
           else
               invalidate_text(itm::lot_id);
           break;
        case EVX_PROGRAM_SAVED:
            isProgramLoaded(1);
            isTesterLoaded(1);
            break;
        case EVX_PROGRAM_LOADED:
            invalidate_text(itm::program_path);
            invalidate_text(itm::program_name);
            isTesterReady(1);
            isProgramLoaded(1);
            isTesterLoaded(1);
            isProgramRunning(0);
            break;
        case EVX_PROGRAM_UNLOADED:
            invalidate_all();
            isTesterReady(1);
            break;
        case EVX_PROGRAM_LOAD_FAILED:
            isTesterReady(1);
            isProgramLoaded(0);
            isTesterLoaded(0);
            isProgramRunning(0);
            break;
        case EVX_ENVISION_LOADED:
            isEnvisionLoaded(1);
            break;

        case EVX_PROGRAM_LOADING:
            isProgramLoaded(0);
            isTesterLoaded(0);
            isProgramRunning(0);
            break;
        case EVX_PROGRAM_UNLOADING:
            isProgramRunning(0);
            break;
        case EVX_PROGRAM_START:
            isProgramLoaded(1); // process may have started after load
            isTesterLoaded(1);
            isProgramRunning(1);
            master_sync.busy();
            break;
        case EVX_PROGRAM_RESET:
            isProgramLoaded(1); // process may have started after load
            isTesterLoaded(1);
            isProgramRunning(1);
            master_sync.busy();
            break;
        case EVX_PROGRAM_RESET_DONE:
            isProgramLoaded(1); // process may have started after load
            isTesterLoaded(1);
            isProgramRunning(0);
            break;
        case EVX_PROGRAM_CALIBRATING:
            isProgramLoaded(1); // process may have started after load
            isTesterLoaded(1);
            isProgramRunning(1);
            master_sync.busy();
            break;
        case EVX_PROGRAM_CALIBRATING_DONE:
            isProgramLoaded(1); // process may have started after load
            isTesterLoaded(1);
            isProgramRunning(0);
            break;
        case EVX_PROGRAM_RESOLVING:
            isProgramLoaded(1); // process may have started after load
            isTesterLoaded(1);
            isProgramRunning(1);
            break;
        case EVX_PROGRAM_RUNNING:
            isProgramLoaded(1); // process may have started after load
            isTesterLoaded(1);
            isProgramRunning(1);
            master_sync.busy(); // idle set by programRunDone()
            break;
        case EVX_AT_CADENCE_BREAKPOINT:
            isProgramLoaded(1); // process may have started after load
            isTesterLoaded(1);
            isProgramRunning(0);
            break;
        case EVX_AT_EVX_BREAKPOINT:
            isProgramLoaded(1); // process may have started after load
            isTesterLoaded(1);
            isProgramRunning(0);
            break;
        case EVX_PROGRAM_READY:
            isProgramLoaded(1); // process may have started after load
            isTesterLoaded(1);
            isTesterReady(1);
            isProgramRunning(0);
            master_sync.busy(); // idle set by programChangeDone(EVX_PROGRAM_READY)
            break;
        default:
            break;
    }
}


void cached_state_info_t::programChangeDone(const EVX_PROGRAM_STATE state)
{
    switch (state)
    {
        case EVX_PROGRAM_RESET_DONE:
            master_sync.idle();
            master_sync.clear();
            break;
        case EVX_PROGRAM_CALIBRATING_DONE:
            master_sync.idle();
            break;
        case EVX_PROGRAM_READY:
            master_sync.idle();
            break;
        default:
            break;
    }
}


void cached_state_info_t::modVarChange(const int /*id*/, const char* /*value*/)
{
}


void cached_state_info_t::programRunDone()
{
    DBG(cerr << "programRunDone\n");
    isProgramRunning(0);
    master_sync.idle();
}


void cached_state_info_t::restartTester()
{
    invalidate_all();
}


void cached_state_info_t::evtcDisconnected()
{
    invalidate_all();
}


void cached_state_info_t::evtcConnected()
{
    isEnvisionLoaded(1);
}


void cached_state_info_t::streamChange()
{
}


void cached_state_info_t::tcBooting()
{
    invalidate_all();
}

 
void cached_state_info_t::testerReady()
{
    isTesterReady(1);
}

 
void cached_state_info_t::gemRunning()
{
    isGemRunning(1);
    invalidate_flag(itm::is_program_loaded);
}


void cached_state_info_t::gemStateChange()
{

}

void cached_state_info_t::gemTerminalMessage()
{

}

void cached_state_info_t::recipeDecode()
{

}

void cached_state_info_t::decodedRecipe()
{

}

void cached_state_info_t::recipeStatus()
{

}

void cached_state_info_t::datalogChange()
{

}

void cached_state_info_t::alarmChange(const EVX_ALARM_STATE alarm_state, const ALARM_TYPE alarm_type,
                              const int time_occurred, const char *description)
{
    if (alarm_state == EVX_ALARM_SET)
    {
        alarm_info.value.state       = alarm_state;
        alarm_info.value.type        = alarm_type;
        alarm_info.value.time_set    = time_occurred;
        alarm_info.value.description = description ? description : "";
        switch (alarm_type)
        {
            case UNDEFINED_TYPE  : alarm_info.value.type_str = "unspecified"; break;
            case PWR_UP_ERROR    : alarm_info.value.type_str = "power-up";    break;
            case RUNTIME_ERROR   : alarm_info.value.type_str = "runtime";     break;
            case HARDWARE_FAILURE: alarm_info.value.type_str = "hardware";    break;
            default              : alarm_info.value.type_str = "unknown";     break;
        }
    }
    else if (alarm_state == EVX_ALARM_CLEAR)
    {
        alarm_info.value.state    = alarm_state;
        alarm_info.value.time_clr = time_occurred;
    }
	alarm_info.valid = true;
}


void cached_state_info_t::testerStateChange(const EVX_TESTER_STATE tester_state)
{
    switch (tester_state)
    {
        case EVX_TESTER_PAUSED:
            isTesterReady(0);
            break;
        case EVX_TESTER_RESUMED:
            isTesterReady(1);
            break;
        default:
            break;
    }
}


void cached_state_info_t::waferChange(const EVX_WAFER_STATE wafer_state, const char *wafer_id)
{
    switch (wafer_state)
    {
        case EVX_WAFER_START:
            setWaferId(wafer_id);
            break;
        case EVX_WAFER_END:
            break;
        default:
            break;
    }
}


void cached_state_info_t::lotChange(const EVX_LOT_STATE lot_state, const char *lot_id)
{
    switch (lot_state)
    {
        case EVX_LOT_START:
            setLotId(lot_id);
            invalidate_text(itm::sublot_id);
            break;
        case EVX_LOT_END:
            break;
        default:
            break;
    }
}


void cached_state_info_t::invalidate_all()
{
    invalidate();
    alarm_info.invalidate();
}



