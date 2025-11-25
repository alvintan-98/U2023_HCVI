//  Copyright (C) LTX 1990-2002.  All rights reserved.
//  Module: EVO_Search.hxx
//  Created: Mark Deome 7-16-91
//  Purpose: Class definition for the EVO_Search object that is used to
//           store pattern execute infomation for a pattern sequence.
//
#ifndef SEARCH_HXX
#define SEARCH_HXX

#include <Axis.hxx>
#include <Multi_Float.hxx>
#include <Multi_Boolean.hxx>

#define EVS_MAX_SEARCH_STAGES 4
#define EVS_MAX_SEARCH_TYPES  5

class IPC_MSG;

enum evS_end_commands {
    EVS_NO_ACTION,
    EVS_LAST_PASS,      // set to last passing state
    EVS_LAST_FAIL,      // set to last failing state
    EVS_LAST_MIN_STATE, // set to last state towards min
    EVS_LAST_MAX_STATE  // set to last state towards max
};

typedef boolean (*EVO_SearchExecFunction)(ev_SiteNumber);

class EVO_Search : public BaseSymbol {
  public:
    enum SearchState_E {
        EVS_NO_STATUS     = 0x0,
        EVS_AXIS_INFO     = 0x1,
        EVS_MCL_REDUCED   = 0x2,
        EVS_NEEDS_PCHECK  = 0x4,
        EVS_FAILED_PCHECK = 0x8,
	EVS_POST_AXIS     = 0x10,
        EVS_SEARCH_READY  = (EVS_AXIS_INFO | EVS_MCL_REDUCED)
    };
    EVO_Search(const char *name, EVO_Axis *axis = NULL);
    EVO_Search(EVO_Axis *axis = NULL);
    ~EVO_Search();
    void ChangeAxis(EVO_Axis *axis);

#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS || PHASE_TM
            // Search for transition using setup and return TRUE if
            // search succeeded
    boolean Execute(ev_SiteNumber site,
            evS_search_errors &status,
            evS_search_types method = EVS_USE_PREVIOUS);
    boolean IsTagOnCompressedEdge(); // search execute method
    virtual boolean Execute__vtl();
    void RestoreParameters( bool axis_only = false ); // Restore to previous conditions after search
    // Call this function to decide the PASS/FAIL results at each point. The
    // pointer to this function will be null'd out at the end of search
    // execution. 

      // When double reset and Ev_exec dies, ActiveAxis pointer is left dangling
      // This will search all EVO_Search objects and reset ActiveAxis pointer to
      // point to the correct place in the heap after the Ev_exec got started.
      static void active_axis_search_n_replace();
#endif

    // Error message processing
    const char *SearchStatus(evS_search_errors status) const; // Data collection methods
    const ev_multi_float& GetValue() const { return ResultValue; }
    const ev_multi_float& GetLastPass() const { return LastPassValue; }
    const ev_multi_float& GetLastFail() const { return LastFailValue; }
    const ev_multi_float& GetValueIndex() const {return present_step;}
    const ev_multi_float& GetLastPassIndex() const {return last_state[TRUE];}
    const ev_multi_float& GetLastFailIndex() const {return last_state[FALSE];}
    const ev_multi_boolean& GetSearchResult() const { return Result; }
    int   num_search_type ();  
    char* search_type_name ( int which ) const;
    int get_search_type () const;
    void  set_search_type ( int which );
    void  set_restore_flag ( boolean flag );
    boolean  get_restore_flag ();
    EVO_AxisPtr  get_axis_ptr () { return Axis; } 
    evS_search_errors get_search_status () { return error_status; }
    void set_parent_obj ( BaseSymbol *parent_ptr );
    BaseSymbol * get_parent_obj ();
    void  set_search_dir (int flag, ev_SiteNumber site = 1);
  private:
    EVO_AxisPtr Axis;   // Search parameters from Axis object
    EVO_Axis *ActiveAxis; // virtual pointer for duration of search
    EV_Mcl Mcl;     // Master Cell List needed to reduce
    SearchState_E state; // present state of object
    ev_multi_float present_step;
    ev_multi_int32 step_count;
    ev_multi_float last_state[TRUE + 1];
    ev_multi_boolean min_state;
    ev_multi_float ResultValue;
    ev_multi_float LastPassValue;
    ev_multi_float LastFailValue;
    ev_multi_boolean Result;
    int max_stages;
    int stage_number;   // present stage of search
    float step_deltas[EVS_MAX_SEARCH_STAGES];
    float end_info[EVS_MAX_SEARCH_STAGES];
    evS_search_types methods[EVS_MAX_SEARCH_STAGES];        
    evS_end_commands post_commands[EVS_MAX_SEARCH_STAGES];
    evS_search_types search_type;
    boolean restore;
    evS_search_errors error_status;
    BaseSymbolPtr base_obj_ptr;
    ev_multi_int32 search_dir;
    BaseSymbol* Uflow;
#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS || PHASE_TM
    static EVO_SearchExecFunction ExecFunction;
    void ProcessPostCommands(ev_SiteNumber site);
    void SetParamCheck(boolean param_check_fail);
    evS_search_errors ExecBinarySearch(int stage_index,
               ev_SiteNumber, boolean& param_check_fail);
    evS_search_errors ExecLinearSearch(int stage_index,
               ev_SiteNumber, boolean& param_check_fail);
    evS_search_errors ExecLinNoEndsSearch(int stage_index,
               ev_SiteNumber, boolean& param_check_fail);
    // To remove warning EVO_Search::Execute hides the function BaseStatusObj::Execute().
    boolean Execute() { EV_ASSERT0(FALSE ,"Method not defined"); return FALSE; }

      // When double reset and Ev_exec dies, ActiveAxis pointer is left dangling
      // This will reset ActiveAxis pointer to point to the correct place in the
      // heap.  This is called only by active_axis_search_n_replace().
      void active_axis_replace() { ActiveAxis = Axis.dref(); }
#endif

    void SetSearchState(SearchState_E state_bit) { state = (SearchState_E)(state | state_bit); }
    void ResetSearchState(SearchState_E state_bit) { state = (SearchState_E)(state & ~state_bit); }
    virtual void DebugDump__vtl(FILE *file = stderr,
              unsigned int indent  = 0,
              const char* selector = NULL) const;
    virtual void SetAncChange__vtl(BaseStatusObj* obj,
              const EVO_Status& status,
              EVO_StatusData* data);
      virtual void HardReset__vtl() { ActiveAxis = NULL; }
};
#endif // #ifndef SEARCH_HXX

