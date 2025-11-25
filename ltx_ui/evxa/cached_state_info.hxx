#ifndef CACHED_STATE_INFO_HXX
#define CACHED_STATE_INFO_HXX
#include "EVXA.hxx"
#include <sys/types.h>
#include <stdlib.h>
#include "alarms_def.hxx"
#include <iostream>
#include <string>
#include <vector>


namespace cached_state
{

////////////////////////////////////////////////////////////////////////////////
// Storage for data providing a valid flag to indicate that the data member
// value contains valid data (has been set). Supports tribool operations to test
// for validity and value. For example:
//     cache_item<int> i;
//     ...
//     if       (i) { /* valid and value != 0 */ }
//     else if (!i) { /* valid and value == 0 */ }
//     else         { /* invalid */ }
//
// The cast operator allows the object to operate like a data_type type.
//     int x = i.value; <--- get value explicitly
//     int y = i;       <--- get value implicitly via cast operator
////////////////////////////////////////////////////////////////////////////////
template<typename data_type> struct cache_item
{
	cache_item()      : valid(false), value() {}
	cache_item(data_type val) : valid(true),  value(val) {}
	cache_item(bool ok, data_type val) : valid(ok),  value(val) {}
	cache_item(const cache_item& obj) : valid(obj.valid),  value(obj.value) {}
	~cache_item() {}

	void set(data_type val)
	{
		value = val; 
		valid = true;
	}
	void invalidate()
	{
		value = data_type(); 
		valid = false;
	}
	cache_item<data_type>& operator=(const cache_item<data_type>& obj) { valid = obj.valid; value = obj.value; return *this; }
	cache_item<data_type>& operator=(data_type& val) { set(val); return *this; }
	operator data_type()     const { return value; }
	operator bool()  const { return valid && value != data_type(); }
	bool operator!() const { return valid && value == data_type(); }

	bool      valid;
	data_type value;
};

// cache_item comparison
template<typename data_type> bool operator==(const cache_item<data_type>& o1, const cache_item<data_type>& o2)
{
	return o1.valid == o2.valid && o1.value == o2.value;
}

template<typename data_type> bool operator!=(const cache_item<data_type>& o1, const cache_item<data_type>& o2)
{
	return o1.valid != o2.valid || o1.value != o2.value;
}

// print the value if valid or "<invalid>" if invalid
template<typename data_type> std::ostream& operator<<(std::ostream& ost, const cache_item<data_type>& obj)
{
	if (obj.valid) { return ost << obj.value; }
	else           { return ost << "<invalid>"; }
}



////////////////////////////////////////////////////////////////////////////////
// cache_container
// Container for cache_item<data_type> objects.
// Functions:
//     get - const/non-const access via enum selector_type
//     set - change value of item specified via enums elector_type
//     invalidate_all - make all stored items invalid
//     size - returns the number of stored items
////////////////////////////////////////////////////////////////////////////////
template<typename data_type, typename selector_type> class cache_container
{
	public:
	typedef cache_item<data_type> item;

	cache_container(size_t size) : data(size) {}
	~cache_container() {}

    const item& get(selector_type which) const { return data[which]; }
    item& get(selector_type which)             { return data[which]; }
    void  set(selector_type which, data_type val) { get(which).set(val); }
    void  invalidate_all()
	{
   		for (typename std::vector<item>::iterator it = data.begin(); it < data.end(); ++it)
		{
			invalidate(*it);
		}
	}
	size_t size() const { return data.size(); }

	private:
    void  invalidate(item& d) { d.invalidate(); }
    std::vector<item> data;
};



////////////////////////////////////////////////////////////////////////////////
// cache flag (int)
// The enum defines the flag fields to be stored in the cache_flag_container
// specialization of cache_container.
//
// The cache_flag_container type holds the flags (ints).
// The cache_flag_item type refers to the items (flags) stored in the above.
////////////////////////////////////////////////////////////////////////////////
namespace itm {
enum flag_selector
{
    is_tester_ready,
    is_program_loaded,

    is_envision_loaded,
    is_tester_loaded,
    is_program_running,
    is_led_running,
    is_gem_running,
    program_state,
	max_flags
};
} // namespace itm
typedef cache_container<int, itm::flag_selector> cache_flag_container;
typedef cache_item<int> cache_flag_item;



////////////////////////////////////////////////////////////////////////////////
// cache text (string)
// The enum defines the text fields to be stored in the cache_text_container
// specialization of cache_container.
//
// The cache_text_container type holds the strings.
// The cache_text_item type refers to the items (strings) stored in the above.
// The cache_pstr_item type is used for const char*.
////////////////////////////////////////////////////////////////////////////////
namespace itm {
enum text_selector
{
    nic_ltx_home,
    program_path,
    program_name,
    user_name,
    operator_id,
    lot_id,
    sublot_id,
    wafer_id,
    device_id,
    active_flow_name,
    active_wafermap_name,
    active_binmap_name,
    active_loadbrd_name,
    active_limittable_name,
	program_state_msg,
	max_texts
};
} // namespace itm
typedef cache_container<std::string, itm::text_selector> cache_text_container;
typedef cache_item<std::string> cache_text_item;

// for const char*
struct cache_pstr_item : cache_item<const char*>
{
	typedef cache_item<const char*> base;
	cache_pstr_item(const cache_text_item& obj) : base(obj.valid, obj.value.c_str()) {}
};



////////////////////////////////////////////////////////////////////////////////
// cached_state_data
//
// Container for enVision state notification data using cache_container
// specializations. Provides get/set and invalidate functions based on those of
// cache_container<> and cache_item<>.
////////////////////////////////////////////////////////////////////////////////
class cached_state_data
{
    public:
	typedef cache_flag_item flag;
	typedef cache_text_item text;
	typedef cache_pstr_item pstr;

    cached_state_data() : flag_data(itm::max_flags), text_data(itm::max_texts) {}

	// get, set, invalidate flag specified via selector enum
    const flag get_flag(itm::flag_selector which)    const { return flag(flag_data.get(which)); }
    void set_flag(itm::flag_selector which, int val)       { flag_data.set(which, val); }
    void invalidate_flag(itm::flag_selector which)         { flag_data.get(which).invalidate(); }

	// get, set, invalidate text specified via selector enum
    const text get_text(itm::text_selector which)    const { return text(text_data.get(which)); }
    void set_text(itm::text_selector which, std::string s) { text_data.set(which, s); }
    void set_text(itm::text_selector which, const char* s) { text& t = text_data.get(which); if (s) { t.set(s); } else { t.invalidate(); } }
    void invalidate_text(itm::text_selector which)         { text_data.get(which).invalidate(); }
    pstr get_pstr(itm::text_selector which)          const { return pstr(text_data.get(which)); }

	// invalidate all cached data
    void invalidate()
	{	flag_data.invalidate_all();
		text_data.invalidate_all();
	}

	private:
    cache_flag_container flag_data;
    cache_text_container text_data;
};



////////////////////////////////////////////////////////////////////////////////
// cached_state_info_t
//
// Implements both the state information cache (via cached_state_data) and the
// logic to update the cached data via state notifications. Although functions
// are provided to set the various flags and strings, these may be modified at
// any time via calls to the various state notification routines such as
// programChange. These routines may modify multiple flags and string values.
//
// Data is stored as cache_item<> specializations so that every item has an
// individual bool valid flag indicating if the data value is valid. Because the
// cache_item<> class provides cast operators to the underlying type, the data
// items will work like the underlying type (no need to explicitly reference the
// value member in most cases) but with the addition of a valid member.
//
// Example:
//     cached_state_info cache;
//     cached_state_info_t& info = cache.data();
//     cached_state_data::flag f = info.isTesterReady();
//     if (f.valid)         <--- check if value is valid
//     {   int x = f.value; <--- get value explicitly
//         int y = f;       <--- get value implicitly via cast operator
//     }
//
// This class is intended to be instantiated as a singleton. Access routines and
// thread synchronization are provided separately.
////////////////////////////////////////////////////////////////////////////////
class cached_state_info_t : public cached_state_data
{
    public:
    cached_state_info_t() : cached_state_data() {}

    struct alarm_info_t
    {
        EVX_ALARM_STATE state;
        ALARM_TYPE      type;
        int             time_set;
        int             time_clr;
        std::string     description;
        std::string     type_str;
		bool            compare( const alarm_info_t& obj) const
        {
	        return state       == obj.state && 
                   type        == obj.type &&
                   time_set    == obj.time_set &&
                   time_clr    == obj.time_clr &&
                   description == obj.description &&
                   type_str    == obj.type_str;
        }
        bool operator==(const alarm_info_t& obj) const { return compare(obj); }
        bool operator!=(const alarm_info_t& obj) const { return !compare(obj); }
    };
	typedef cache_item<alarm_info_t> alarm;

    // state queries
	// the cached_state_info_t::flag return value will look like an int but also
	// contain a bool valid member which is true if the data value has been set
    flag isTesterReady()         const { return get_flag(itm::is_tester_ready); }
    flag isProgramLoaded()       const { return get_flag(itm::is_program_loaded); }

    flag isEnvisionLoaded()      const { return get_flag(itm::is_envision_loaded); }
    flag isTesterLoaded()        const { return get_flag(itm::is_tester_loaded); }
    flag isProgramRunning()      const { return get_flag(itm::is_program_running); }
    flag isLedRunning()          const { return get_flag(itm::is_led_running); }
    flag isGemRunning()          const { return get_flag(itm::is_gem_running); }
    flag getProgramState()       const { return get_flag(itm::program_state); }

    // program info
	// the cached_state_info_t::flag return value will look like a const char* but also
	// contain a bool valid member which is true if the data value has been set
    pstr getNicLtxhome()         const { return get_pstr(itm::nic_ltx_home); }
    pstr getProgramPath()        const { return get_pstr(itm::program_path); }
    pstr getProgramName()        const { return get_pstr(itm::program_name); }
    pstr getUserName()           const { return get_pstr(itm::user_name); }
    pstr getOperator()           const { return get_pstr(itm::operator_id); }
    pstr getLotId()              const { return get_pstr(itm::lot_id); }
    pstr getSublotId()           const { return get_pstr(itm::sublot_id); }
    pstr getWaferId()            const { return get_pstr(itm::wafer_id); }
    pstr getDevice()             const { return get_pstr(itm::device_id); }
    pstr getActiveFlowName()     const { return get_pstr(itm::active_flow_name); }
    pstr getActiveWaferMapName() const { return get_pstr(itm::active_wafermap_name); }
    pstr getActiveBinMapName()   const { return get_pstr(itm::active_binmap_name); }
    pstr getActiveLoadBrdName()  const { return get_pstr(itm::active_loadbrd_name); }
    pstr getActiveLimitTableName() const { return get_pstr(itm::active_limittable_name); }
    pstr getProgramStateMsg()    const { return get_pstr(itm::program_state_msg); }

    // updating information
    void setNicLtxhome(const char* s)         { set_text(itm::nic_ltx_home, s); }
    void setProgramPath(const char* s)        { set_text(itm::program_path, s); }
    void setProgramName(const char* s)        { set_text(itm::program_name, s); }
    void setUserName(const char* s)           { set_text(itm::user_name, s); }
    void setOperator(const char* s)           { set_text(itm::operator_id, s); }
    void setLotId(const char* s)              { set_text(itm::lot_id, s); }
    void setSublotId(const char* s)           { set_text(itm::sublot_id, s); }
    void setWaferId(const char* s)            { set_text(itm::wafer_id, s); }
    void setDevice(const char* s)             { set_text(itm::device_id, s); }
    void setActiveFlowName(const char* s)     { set_text(itm::active_flow_name, s); }
    void setActiveWaferMapName(const char* s) { set_text(itm::active_wafermap_name, s); }
    void setActiveBinMapName(const char* s)   { set_text(itm::active_binmap_name, s); }
    void setActiveLoadBrdName(const char* s)  { set_text(itm::active_loadbrd_name, s); }
    void setActiveLimitTableName(const char* s) { set_text(itm::active_limittable_name, s); }

    void isTesterReady(int f)    { set_flag(itm::is_tester_ready, f); }
    void isProgramLoaded(int f)  { set_flag(itm::is_program_loaded, f); }

    void isEnvisionLoaded(int f) { set_flag(itm::is_envision_loaded, f); }
    void isTesterLoaded(int f)   { set_flag(itm::is_tester_loaded, f); }
    void isProgramRunning(int f) { set_flag(itm::is_program_running, f); }
    void isLedRunning(int f)     { set_flag(itm::is_led_running, f); }
    void isGemRunning(int f)     { set_flag(itm::is_gem_running, f); }

    void setProgramState(int f)  { set_flag(itm::program_state, f); }
    void setProgramStateMsg(const char* s)    { set_text(itm::program_state_msg, s); }

    // misc queries
    alarm getAlarmInfo()         const { return alarm_info; }

    // state notification routines to be called by StateNotification object
    void dlogChange(const EVX_DLOG_STATE state);
    void expressionChange(const char *expr_obj_name, const char *expr_name, const char *expr_value, int site);
    // void objectChange(const XClientMessageEvent /*xmsg*/) {}
    // programChange: call programChange before processing the event and programChangeDone afterwards
    void programChange(const EVX_PROGRAM_STATE prog_state, const char *text_message); 
    void programChangeDone(const EVX_PROGRAM_STATE prog_state); 
    void modVarChange(const int id, const char* value);
    void programRunDone(); // we don't use the bin array etc. args here
    void restartTester();
    void evtcDisconnected();
    void evtcConnected();
    void streamChange();    
    void tcBooting(); 
    void testerReady(); 
    void gemRunning();
    void gemStateChange();
    void gemTerminalMessage();
    void recipeDecode();
    void decodedRecipe();
    void recipeStatus();
    void datalogChange();
    void alarmChange(const EVX_ALARM_STATE alarm_state, const ALARM_TYPE alarm_type,
                              const int time_occurred, const char *description = NULL);
    void testerStateChange(const EVX_TESTER_STATE tester_state);
    void waferChange(const EVX_WAFER_STATE wafer_state, const char *wafer_id);
    void lotChange(const EVX_LOT_STATE lot_state, const char *lot_id);

	// other modifiers
    void invalidate_all();

    private:
    EVX_PROGRAM_STATE ProgramState;
    alarm alarm_info;
};



////////////////////////////////////////////////////////////////////////////////
// cached_state_info_token
// cached_state_info
// cached_state_info_rw
//
// This class provides a token which provides rwlock protected access to the
// cached state information contained in a cached_state_info_t singleton.
// The data() members provide access to the instace of cached_state_info_t.
// The constructor/destructor provide locking and unlocking at instantiation
// and destruction. An object of this or derived classes should only be used
// as an automatic or temporary variable, otherwise it will retain the lock.
//
// This class is a base for the read-only cached_state_info and the read/write
// cached_state_info_rw classes which provide better semantics (eliminating the
// need for cached_state_info_token::read_only or cached_state_info_token::read_write
// constructor arguments.
//
// Note that if using the cached_state_data::pstr type the value may change once
// the lock is released since it points to the std::string buffer that could be
// updated by a state notification or another thread etc. Using the
// cached_state_info_t::get_text (cached_state_data::get_text) function avoids
// this since it returns a std::string by value.
//
// Examples using automatic variable instance:
//     flag (int) usage:
//         cached_state_info_rw cache;
//         cached_state_data::flag f = cache.data().isTesterReady();
//         if (f.valid) { return f; } /* note: cast operator returns int */
//         /* cached data not valid so do query */
//         ...
//         /* update the cache (or skip this and just let state notifications do it */
//         cache.data().isTesterReady(queried_value);
//         return queried_value;
//
//     text (const char*) usage:
//         cached_state_info_rw cache;
//         cached_state_data::pstr s = cache.data().getProgramName();
//         if (s.valid) { return s; } /* note: cast operator returns const char* */
//         /* cached data not valid so do query and update */
//         ...
//         cache.data().setProgramName(queried_value);
//         return queried_value;
//
//     Usage with enums:
//         cached_state_info_rw cache;
//         cached_state_data::flag f = cache.data().get_flag(itm::is_tester_ready);
//         if (f.valid) { return f; } /* note: cast operator returns int */
//         /* cached data not valid so do query and update */
//         ...
//         cache.data().set_flag(is_tester_ready, queried_value);
//         return queried_value;
//
//     text (std::string) usage:
//         cached_state_info_rw cache;
//         cached_state_data::text s = cache.data().get_text(program_name);
//         if (s.valid) { return s; }
//         /* cached data not valid so do query and update */
//         ...
//         cache.data().set_text(program_name, queried_value);
//         return queried_value;
//
// Examples using temporaries:
//     flag (int) usage:
//         cached_state_data::flag f = cached_state_info().data().isTesterReady();
//         if (f.valid) { return f; } /* note: cast operator returns int */
//         /* cached data not valid so do query */
//         ...
//         /* update the cache (or skip this and just let state notifications do it */
//         cached_state_info_rw().data().isTesterReady(queried_value);
//         return queried_value;
//
//     Tribool-type usage:
//         cached_state_data::flag f = cached_state_info().data().isTesterReady();
//         if (f || !f) { return f; } /* three cases: true|!true|else (true|false|invalid) */
//         /* cached data not valid */
//         ...
//
//     DON'T do this because locking twice in the same thread is undefined:
//         cached_state_info cache; <---READ LOCKED HERE!
//         cached_state_data::flag f1 = cache.data().isTesterReady(); <---OK
//         cached_state_data::flag f2 = cached_state_info().data().isTesterReady(); <---BAD! already locked
//         cached_state_info_rw().data().isTesterReady(queried_value); <---BAD! already locked
//
//     DON'T do this because it defeats the read/write locks:
//         const cached_state_info_t& info = cached_state_info().data(); <---lock released here
//         cached_state_data::flag f = info.isTesterReady();             <---BAD! unlocked access
//
//     DON'T do this because of above plus it violates C++ standard and may not compile:
//         cached_state_info_t& info = cached_state_info().data(); <---lock released here
//         cached_state_data::flag f = info.isTesterReady();       <---BAD! unlocked access
////////////////////////////////////////////////////////////////////////////////
class cached_state_info_token
{
	public:
	enum rw_mode { read_only, read_write };
	cached_state_info_token(int iModule, rw_mode mode) : m_iModule(iModule)
	{
		if (mode == read_write) { wrlock(); } 
		else                    { rdlock(); }
	}
	cached_state_info_token(rw_mode mode = read_only) : m_iModule(-1)
	{
		if (mode == read_write) { wrlock(); } 
		else                    { rdlock(); }
	}
	~cached_state_info_token() { unlock(); }

	cached_state_info_t& data();
	const cached_state_info_t& data() const;

	void unlock() const;

 	protected:
	void rdlock() const;
	void wrlock();

    int m_iModule;
};

// instantiate (auto or temporary) to gain a read-only access token
// see cached_state_info_token for usage
class cached_state_info : public cached_state_info_token
{
	public:
	cached_state_info() : cached_state_info_token(cached_state_info_token::read_only) {}
	cached_state_info(int iModule) : cached_state_info_token(iModule, cached_state_info_token::read_only) {}
};

// instantiate (auto or temporary) to gain a read-write access token
// see cached_state_info_token for usage
class cached_state_info_rw : public cached_state_info_token
{
	public:
	cached_state_info_rw() : cached_state_info_token(cached_state_info_token::read_write) {}
	cached_state_info_rw(int iModule) : cached_state_info_token(iModule, cached_state_info_token::read_write) {}

};

class cached_state_info_ima
{
public:
    ~cached_state_info_ima();
    static void createCacheState(unsigned int iModule);
    static cached_state_info_t* get_cache_state_by_modude(unsigned int iModule);
    static pthread_rwlock_t* get_rw_lock_by_module(unsigned int iModule);

    struct cache_with_lock
    {
        cached_state_info_t* p_cached_state_info_t;
        pthread_rwlock_t* p_pthread_rwlock_t;
    };
};

} // namespace cached_state


#endif // CACHED_STATE_INFO_HXX
