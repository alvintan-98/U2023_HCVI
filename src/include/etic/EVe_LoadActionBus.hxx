//
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
// Author: Ernie Yip
// Module: EVe_LoadActionBus.hxx
// Created: Aug 11, 2000
// Description:
//
// History:
//    08-11-00  eyy  Initial version


#ifndef EVE_LOAD_ACTION_BUS_HXX
#define EVE_LOAD_ACTION_BUS_HXX

#include <etic/BaseEtic.hxx>
#include <etic/EVe_Utilities.hxx>
#include <Pgid.hxx>
#include <EV_Attr.hxx>
#include <Multi_Float.hxx>
#include <Profiler/Region_Timer.hxx>
//#include "HardwarePattern.hxx"

class EVe_LoadActionBus
  : public EVe_BaseEtic
{
  public:
    
   enum Action_E    {
	RESET_ACTION,
	LOAD
    };
    
      
    EVe_LoadActionBus(Action_E action,
		  int32 patternID,
		  int32 reset_offset,
		  ev_ArrayId *load_offset_array,
		  int32 *load_offset,
		  int32 base_load_offset,
		  int32 numVectors,
		  ev_ArrayId *actions_array,
		  int32 *actions,
		  int numActions,
		  VInt2dArray* physical_ids,
		  EVP_ExecutionMode exec_mode);

    void Load(int32 patternID,
	      int32 *load_offset_array,
	      int32 base_load_offset,
	      int32 *actions_array,
	      int numActions);
    
    boolean GetReturnVal() const;

    virtual void TriggerAfterHook() const;

  private:
    Action_E Action;
    int32 PatternID;
    int32 Reset_Offset;
    ev_ArrayId *Load_Offset_Array;
    int32 *Load_Offset;
    int32 Base_Load_Offset;
    int32 NumVectors;
    ev_ArrayId *Actions_Array;
    int32 *Actions;
    int NumActions;
    VInt2dArray* PhysicalBoardIds;
    EVP_ExecutionMode Exec_Mode;
    
    volatile EVe_TMSCommBlock Data;
    
    tr_error_codes_t Result;  // initialize to EVe_NO_ERROR;
    ev_tpa_num TpaIds;        // all TPAs for pgid
    ev_multi_int32 TPAsPerSite; // all TPAs for pgid by site

    ETIC_DECLARATIONS(EVe_LoadActionBus);
};

#if !TPA
boolean
ev_reset_action_bus(int32 patternID,
		    int32 reset_offset,
		    int32 numVectors,
		    VInt2dArray* physical_ids = NULL);


boolean
ev_load_action_bus(int32 patternID,
		   int32 *load_offset,
		   int32 base_load_offset,
		   int32 *actions,
		   int numActions,
		   VInt2dArray* physical_ids = NULL);

#endif
#endif


