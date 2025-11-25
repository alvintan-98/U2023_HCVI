//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: Test_Stage3.cxx
// Created: Jun 09, 1994
// Description:
// History:
//   04-07-97  RST  Added AutoProfiler.
//    08-20-99  RST  change exec_fp[xx] to get_execfp( xx ) because of possible
//                   NULL pointer.
//   01-06-03  vas  Revised for expansion over 1024 digital pins (SPR LTXun23525).
//   06-19-07  DLS  Moved all the virtual functions and their non-virtual wrappers
//                  whose declarations use that use to be ifdef'd only for exec lib
//                  (now the ifdef is in their function bodies) into a new file
//                   called Test_Stage3_vtl.cxx
//

#if defined(PHASE_EV_LIB)
#include <Profiler/Region_Timer.hxx>
#else
#include <rtls_stubs.h>
#endif
#include <wnid.hxx>
#include <PatSetup.hxx>
#if !defined(PHASE_EV_LIB)
#endif

#if PHASE_EXEC_LIB

#include <RunTimeData.hxx>
#include <Levels.hxx>
#include <hwp.h>
#include <UTL_ModelInterface.h>
#include "BasicVarInterface.h"
#include "dev/UTLProgramSectionSupport.h"
#include "dev/UTLDigitalSupport.h"



void
BasicSoftReset()	// this performes a basic system reset and is available
			// in stage 2 exec lib
{
    tr_sp->reset_flag = EVs_SOFT_RESET;
    EV_CURTP->NotifyState(EV_TP_RESET);
			// state changed
    ControlNotify(EV_RESET,(int16)(EV_CURTP->GetProgNumber()),0,0);
			// reset event happens
    UTL_ProcessEvent(UTL_END_TEST_EVENT);
}

struct pin_types_to_check {
  ev_RTLS_pin_type_flags pin_type;
  const char *pin_type_name;
} PinTypesToCheck[] = { { PT_POWER,     "Power"          },
			{ PT_HIGHPOWER, "HighPower"      },
			{ PT_DC,        "Power-DC"       },
			{ PT_OUT,       "Output"         },
			{ PT_IN,        "Input"          },
			{ PT_BI,        "Bi-Directional" } };
const int num_PinTypesToCheck = sizeof(PinTypesToCheck)/sizeof(struct pin_types_to_check);

int RegistersToCheck[] = { EVp_VIL,
			   EVp_VIH,
			   EVp_VOL,
			   EVp_VOH,
			   EVp_VREF,
			   EVp_VCC };
const int num_RegistersToCheck = sizeof(RegistersToCheck)/sizeof(int);

struct reg_to_pintype {
  ev_RTLS_pin_type_flags pin_type_validation;  // PinTypeValidation flag type
  ev_RTLS_pin_type_flags except_pin_type;      // execption for PinTypeValidation
  int reg;                                     // Register to be checked for PinTypeValidation and PinTypeViolation
  ev_RTLS_pin_type_flags pin_type_violation;   // PinTypeViolation flag type
} RegistersToCheckForPinType[] = { { PT_POWER,     PT_DEFAULT,      EVp_VCC,  PT_BI    },
				   { PT_DC,        PT_DEFAULT,      EVp_VCC,  PT_BI    },
				   { PT_HIGHPOWER, PT_DEFAULT,      EVp_VCC,  PT_BI    },
				   { PT_OUT,       PT_DEFAULT,      EVp_VOL,  PT_IN    },
				   { PT_OUT,       PT_DEFAULT,      EVp_VOH,  PT_IN    },
				   { PT_OUT,       PT_LOAD_OFF_PIN, EVp_VREF, PT_IN    },
				   { PT_IN,        PT_DEFAULT,      EVp_VIL,  PT_OUT   },
				   { PT_IN,        PT_DEFAULT,      EVp_VIH,  PT_OUT   },
				   { PT_BI,        PT_DEFAULT,      EVp_VOL,  PT_POWER },
				   { PT_BI,        PT_DEFAULT,      EVp_VOH,  PT_POWER },
				   { PT_BI,        PT_LOAD_OFF_PIN, EVp_VREF, PT_POWER },
				   { PT_BI,        PT_DEFAULT,      EVp_VIL,  PT_POWER },
				   { PT_BI,        PT_DEFAULT,      EVp_VIH,  PT_POWER },
				   { PT_BI,        PT_DEFAULT,      EVp_VOL,  PT_DC    },
				   { PT_BI,        PT_DEFAULT,      EVp_VOH,  PT_DC    },
				   { PT_BI,        PT_LOAD_OFF_PIN, EVp_VREF, PT_DC    },
				   { PT_BI,        PT_DEFAULT,      EVp_VIL,  PT_DC    },
				   { PT_BI,        PT_DEFAULT,      EVp_VIH,  PT_DC    },
				   { PT_BI,        PT_DEFAULT,      EVp_VOL,  PT_HIGHPOWER },
				   { PT_BI,        PT_DEFAULT,      EVp_VOH,  PT_HIGHPOWER },
				   { PT_BI,        PT_LOAD_OFF_PIN, EVp_VREF, PT_HIGHPOWER },
				   { PT_BI,        PT_DEFAULT,      EVp_VIL,  PT_HIGHPOWER },
				   { PT_BI,        PT_DEFAULT,      EVp_VIH,  PT_HIGHPOWER } };
const int num_RegistersToCheckForPinType = sizeof(RegistersToCheckForPinType)/sizeof(struct reg_to_pintype);

#define INVALID_ENTRY -1


// const char *GetPinTypeName(ev_RTLS_pin_type_flags ptype)
// {
//   for (int i = 0; i < num_PinTypesToCheck; i++) {
//     if (PinTypesToCheck[i].pin_type == ptype)
//       return PinTypesToCheck[i].pin_type_name;
//   }
//   return "Unknown";
// }


static void
PrintValidationServiceHeader (EVC_ProgramValidation service, FILE *efile, unsigned int indent, const char* test_name)
{
  tr_assert (efile != NULL);
  EVO_FlowNode* curr_flow = EV_CURTP->GetActiveEVOFlowNode();
  tr_assert (curr_flow != NULL);
  // Display the ProgramValidation header if not already displayed
  curr_flow->DisplayProgramValidateHeader(efile, ((indent > 0) ? (indent - 1) : indent));
  
  char buff1[128];  buff1[0] = '\0';
  // char buff2[1024]; buff2[0] = '\0';
  switch (service) {
  case EVC_TIMING_VALIDATE:
    break;
  case EVC_LEVELS_VALIDATE:
    sprintf(buff1, "Level Validation Report for Test : %s.", EV_NS(test_name));
    break;
  case EVC_EXPRESSION_VALIDATE:
    sprintf(buff1, "Expression Validation Report for Test : %s.", EV_NS(test_name));
    break;
  case EVC_LEVELS_DUPLICATE:
    sprintf(buff1, "Levels Duplication Report for Test : %s.", EV_NS(test_name));
    break;
  case EVC_WAVEFORM_DUPLICATE:
    break;
  case EVC_PINMODES_DUPLICATE:
    break;
  default:
    break;
  }
  fprintf(efile,"\n%s%s\n%s", EV_NS(BaseSharedObject::Indent(indent)), EV_NS(buff1), EV_NS(BaseSharedObject::Indent(indent)));
  int length = strlen(buff1);
  for (int ii = 0; ii < length; ii++)
    fprintf(efile, "-");
  fprintf(efile, "\n%s%s\n", EV_NS(BaseSharedObject::Indent(indent)), EV_NS(tr_gettime ()));
  switch (service) {
  case EVC_TIMING_VALIDATE:
    break;
  case EVC_LEVELS_VALIDATE:
    fprintf(efile, "\n%sLevel Validate checks for following pin types and their coverage", EV_NS(BaseSharedObject::Indent(indent)));
    fprintf(efile, "\n%sof levels for each pin of the DUT. The Digital directions are   ", EV_NS(BaseSharedObject::Indent(indent)));
    fprintf(efile, "\n%sinferred from PatternSetup PinModes when applicable.            ", EV_NS(BaseSharedObject::Indent(indent)));
    fprintf(efile, "\n");
    fprintf(efile, "\n%sPinType                 Checks presence of",                 EV_NS(BaseSharedObject::Indent(indent+1)));
    fprintf(efile, "\n%s----------------------  ----------------------------------", EV_NS(BaseSharedObject::Indent(indent+1)));
    fprintf(efile, "\n%sDigital Pin             Vil/Vih pair, Vol/Voh pair",         EV_NS(BaseSharedObject::Indent(indent+1)));
    fprintf(efile, "\n%sDigital (Input Pin)     Vil, Vih",                           EV_NS(BaseSharedObject::Indent(indent+1)));
    fprintf(efile, "\n%sDigital (Output Pin)    Vol, Voh, Vref",                     EV_NS(BaseSharedObject::Indent(indent+1)));
    fprintf(efile, "\n%sDigital (Bidirect Pin)  Vil, Vih, Vol, Voh, Vref",           EV_NS(BaseSharedObject::Indent(indent+1)));
    fprintf(efile, "\n%sVI Pin                  ForceValue",                         EV_NS(BaseSharedObject::Indent(indent+1)));
    fprintf(efile, "\n%sSequenced VI Pin        PowerSupply",                        EV_NS(BaseSharedObject::Indent(indent+1)));
    fprintf(efile, "\n%sSequenced VI Pin        StepSize",                           EV_NS(BaseSharedObject::Indent(indent+1)));
    fprintf(efile, "\n%s----------------------  ----------------------------------", EV_NS(BaseSharedObject::Indent(indent+1)));
    break;
  case EVC_EXPRESSION_VALIDATE:
    fprintf(efile, "\n%sExpression Validation checks each expression that is used as part of",  EV_NS(BaseSharedObject::Indent(indent)));
    fprintf(efile, "\n%sthe Levels and Timing setup, resolves to a valid value.             ", EV_NS(BaseSharedObject::Indent(indent)));
    break;
  case EVC_LEVELS_DUPLICATE:
    fprintf(efile, "\n%sLevels Duplication checks that for each pin of the DUT, only one", EV_NS(BaseSharedObject::Indent(indent)));
    fprintf(efile, "\n%sset of levels has been provided.",                                 EV_NS(BaseSharedObject::Indent(indent)));
    break;
  case EVC_WAVEFORM_DUPLICATE:
    break;
  case EVC_PINMODES_DUPLICATE:
    break;
  default:
    break;
  }
  fprintf(efile, "\n\n");
}

	// utl_rowLU contains 
static std::map<int, std::vector<std::pair<int, std::string> > > utl_rowLU;
static std::map<int, std::set<int> > utl_direction_filter;

static bool utl_ReportLevels(::Levels &level, std::map<int, std::set<int> > &defined, std::map<int, int> &column_type)
{
    int ncols = level.GetNumOfColumns();
    if (utl_rowLU.size() == 0) {
        EVResource devr(EVResource::LEVELS_COL_DIGITAL_PINS);
        utl_rowLU[evDigitalType].push_back(std::pair<int, std::string>(devr.GetResourceLabelIndex("Vil"), "Vil"));
        utl_direction_filter[INPUT_PIN].insert(devr.GetResourceLabelIndex("Vil"));
        utl_direction_filter[BIDIRECT_PIN].insert(devr.GetResourceLabelIndex("Vil"));
        utl_rowLU[evDigitalType].push_back(std::pair<int, std::string>(devr.GetResourceLabelIndex("Vih"), "Vih"));
        utl_direction_filter[INPUT_PIN].insert(devr.GetResourceLabelIndex("Vih"));
        utl_direction_filter[BIDIRECT_PIN].insert(devr.GetResourceLabelIndex("Vih"));
        utl_rowLU[evDigitalType].push_back(std::pair<int, std::string>(devr.GetResourceLabelIndex("Vol"), "Vol"));
        utl_direction_filter[OUTPUT_PIN].insert(devr.GetResourceLabelIndex("Vol"));
        utl_direction_filter[BIDIRECT_PIN].insert(devr.GetResourceLabelIndex("Vol"));
        utl_rowLU[evDigitalType].push_back(std::pair<int, std::string>(devr.GetResourceLabelIndex("Voh"), "Voh"));
        utl_direction_filter[OUTPUT_PIN].insert(devr.GetResourceLabelIndex("Voh"));
        utl_direction_filter[BIDIRECT_PIN].insert(devr.GetResourceLabelIndex("Voh"));
        utl_rowLU[evDigitalType].push_back(std::pair<int, std::string>(devr.GetResourceLabelIndex("Vref"), "Vref"));
        utl_direction_filter[OUTPUT_PIN].insert(devr.GetResourceLabelIndex("Vref"));
        utl_direction_filter[BIDIRECT_PIN].insert(devr.GetResourceLabelIndex("Vref"));
        EVResource vevr(EVResource::LEVELS_COL_DC_REF_PINS);
        utl_rowLU[evPowerType].push_back(std::pair<int, std::string>(vevr.GetResourceLabelIndex("__ForceValue"), "ForceValue"));
        EVResource sevr(EVResource::LEVELS_COL_SEQ_POWER_PINS);
        utl_rowLU[evSeqPowerType].push_back(std::pair<int, std::string>(sevr.GetResourceLabelIndex("PowerSupply"), "PowerSupply"));
        utl_rowLU[evSeqPowerType].push_back(std::pair<int, std::string>(sevr.GetResourceLabelIndex("StepSize"), "StepSize"));
    }
    int ii = 0;
    for (int col = 0; col < ncols; col++) {
        LevelsColumnType col_type = level.GetColumnType(col);
        if ((col_type == evDigitalType) || (col_type == evPowerType) || (col_type == evSeqPowerType)) {
            EVO_PinGroupExpr *pge = level.GetColumnExprPtr(col);
            if (pge != NULL) {
                EV_Pgid pgid(pge -> GetPGID());
                int npins = 0;
                int *pins = pgid.GetPinList(npins);
                if (npins > 0) {
                    for (ii = 0; ii < npins; ii++)
                        column_type[pins[ii]] = col_type;
                    std::set<int> defs;
                    for (ii = 0; ii < utl_rowLU[col_type].size(); ii++) {
                        const Expr *ee = level.GetCell(col, utl_rowLU[col_type][ii].first);
                        const char *str = (ee != NULL) ? ee -> GetString() : NULL;
                        if ((str != NULL) && (strlen(str) > 0))
                            defs.insert(utl_rowLU[col_type][ii].first);
                    }
                    for (ii = 0; ii < npins; ii++)
                        for (auto it1 = defs.begin(); it1 != defs.end(); ++it1)
                            defined[pins[ii]].insert(*it1);
                }
            }
        }
    }
    return (defined.size() > 0) ? true : false;
}

static void utl_GetDirections(EVO_PatSetup &setup, std::map<int, int> &dir)
{
    EV_Pgid setup_pgid = setup.GetPatSetupPgid();
    int npins;
    int *pins = setup_pgid.GetPinList(npins);
    for (int ii = 0; ii < npins; ii++) {
        int row = 0, subrow = -1;
        if (setup.FindPinModesSubRow(pins[ii], row, subrow, TRUE)) {
            EVM_PinModesRow *pmrow = setup.GetPinModesRow(row, subrow);
            if (pmrow != NULL) {
                evPM_pin_drive_t drive = pmrow -> GetDrive();
                evPM_pin_compare_t comp = pmrow -> GetCompare();
                if (drive != EVPM_DriveOff) {		// input or bidirect
                    if (comp != EVPM_CompareMask)
                        dir[pins[ii]] = BIDIRECT_PIN;
                    else
                        dir[pins[ii]] = INPUT_PIN;
                }
                else if (comp != EVPM_CompareMask)
                    dir[pins[ii]] = OUTPUT_PIN;
            }
        }
    }
}

void EVO_Test::
ExtractLevelMcl(evt_object_type zz, EV_Mcl& local_mcl, boolean SkipTypeCheck, boolean lCreateDummyCalMcl)
{
  // Go though all the ENTRY/EXIT object's of type EV_LEVELS
  int num_setups = GetNumOfSetupObjects (zz);
  for (int ii = 0; ii < num_setups; ii++) {
    BaseSymbol *symb = GetSetupObject (zz, ii);
    if (symb != NULL) {
      if (symb -> GetType () == EV_LEVELS) {
	Levels *level = (Levels *)symb;
	// Make sure Level's and Level's column MCLs are upto date
	level->ExecPrep();
	int num_level_col = level -> GetNumOfColumns();
	TR_DEBUG2(TEST_SUPPORT, BIT_26, FALSE, "\t\tLevels object %s found which has %d LevelsColumn", EV_NS(level->GetName()), num_level_col);
	for (int col = 0; col < num_level_col; col++) {
	  LevelsColumn *level_col = level -> GetColumn(col);
	  if (level_col != NULL) {
	    TR_DEBUG2(TEST_SUPPORT, BIT_26, FALSE, "\t\t\tCalling UpdateMcl(local_mcl) for col = %d having Title = %s", col, EV_NS(level_col->GetTitle()));
	    // Call LevelColumn's UpdateMcl by passing local copy of MCL for storing/appending all it's MCL's in it
	    // SkipTypeCheck if passed as TRUE will create all possible MCLs (even though invalid, e.g., PinType and ResourceType doesnot match).
	    // By default SkipTypeCheck should be passed as FALSE.
	    // lCreateDummyCalMcl if passed as TRUE will create MCLs for CalibrationType LevelsColumn (even though it might just have only PinGroup specified)
	    // This MCL is created in order to flag the pins for which AutoCalibration needs to be done with all default values.
	    level_col -> UpdateMcl(local_mcl, SkipTypeCheck, lCreateDummyCalMcl);
	  } /* if (level_col != NULL) { */
	} /* for (int col = 0; ...) { */
      } /* if (symb -> GetType () == EV_LEVELS) { */
    } /* if (symb != NULL) { */
  } /* for (int ii = 0; ...) { */
}

static std::string ev_GetTestName(EVO_Test *test)
{
    if (test != NULL) {
        EVO_FlowNode *fn = test -> GetTestGroupFlowNode();
        if (fn != NULL)
            return fn -> GetExecuteObjName();
    }
    return "";
}

static boolean ev_ParamCheckMcl(EVO_Test *test, FILE *efile, EV_Mcl &mcl, const char *desc, 
		EVC_HeaderType header_type, boolean &disp_hdr, unsigned int indent) 
{
    boolean ret = FALSE;
    if ((test != NULL) && (efile != NULL) && (desc != NULL)) {
        ev_HwCellList temp_HwCellList;
        mcl.ExtractHwCells(temp_HwCellList);
        int num_mcl = temp_HwCellList.NumberOfCells();
        for (int row = 0; row < num_mcl; row++) {
	    Expr *ee = temp_HwCellList.GetExpr(row);
	    if (ee == NULL)
                continue;
            UTL::FloatM value;
            //bool haveValue = false;
            if ((ee -> GetFundementalType() == EXPR_REAL) || (ee -> GetFundementalType() == EXPR_ANY_REAL) || (ee -> GetFundementalType() == EXPR_RATIO))
                /*haveValue =*/ ExprToBasicVar(*ee, (UTL::BasicVar&)value, EV_CURTP->GetActiveSites(), NULL, false);
            else if (ee -> GetFundementalType() == EXPR_INTEGER) {
                static UTL::IntM intValue;
                /*haveValue =*/ ExprToBasicVar(*ee, (UTL::BasicVar&)intValue, EV_CURTP->GetActiveSites(), NULL, false);
                value = intValue;
            }
            if (value != UTL::UTL_VOID)
                continue;
            ret = TRUE;
            if (header_type != EVC_HEADER_OFF) {
	        if (disp_hdr == TRUE) {
                    PrintValidationServiceHeader(EVC_EXPRESSION_VALIDATE, efile, indent, ev_GetTestName(test).c_str());
		    disp_hdr = FALSE;
	        }
                EV_Pgid pgid(temp_HwCellList.GetInstanceID(row));
	        fprintf(efile, "%s%s object parameter has no value for PinGroup %s, Expression %s.\n",
		      EV_NS(test->Indent(indent+2)),
		      EV_NS(desc),
		      EV_NS(pgid.GetExprString()),
		      EV_NS(ee -> GetName()));
	    }
	}
    }
    return ret;
}

boolean EVO_Test::
ProgramValidate (ProgramValidateTransport *trans_obj)
{
  Region_Timer rt( "EVO_Test::ProgramValidate", __FILE__, __LINE__, this );
  EVC_ProgramValidation validate = trans_obj->validate;
  EVC_HeaderType header_type = trans_obj->header_type;
  EVC_AbortMode abort_mode = trans_obj->abort_mode;
  TR_DEBUG5(TEST_SUPPORT, BIT_24, FALSE, "ENTER EVO_Test::ProgramValidate(validate=%d,header_type=%d,abort_mode=%d), this=%08x, %s",
	    validate, header_type, abort_mode, this, to_cmd_line());
  
  boolean return_val = FALSE;
  unsigned int indent = 1;
  // Save the current FlowNode context
  EVO_FlowNode* curr_flow = EV_CURTP->GetActiveEVOFlowNode();
  if (curr_flow == NULL) {
    EV_WARNING0( FALSE, "No active flow node found, can't continue with operation without a proper context." );
    trans_obj->abort = TRUE;
    // return;
  }
  // Register the flow node with the run time system
  ev_RunTime.RegisterFlowNode(curr_flow);
  
  if ((validate & EVC_TIMING_VALIDATE) && (trans_obj->abort == FALSE)) {
    boolean timing_validation_return_value = TRUE;
    for (int zz = EVT_ON_ENTRY; zz <= EVT_ON_EXIT; zz++) {
      int num_setups = GetNumOfSetupObjects ((evt_object_type)zz);
      for (int ii = 0; ii < num_setups; ii++) {
	BaseSymbol *symb = GetSetupObject ((evt_object_type)zz, ii);
	if (symb != NULL) {
	    switch (symb -> GetType ()) {
	    	case EV_PAT_SETUP:
		    // Call an Execute for the current PSeq so that we can validate
		    if (EV_CURTP->GetExecNestLevel() <= 1) {
			((EVO_PatSetup *) symb)->ExecPrep ();
		    }
		    timing_validation_return_value &= ((EVO_PatSetup *) symb)->TimingValidate (EVW_TValToAsciiFile, header_type, indent);
		    break;
	    	default:
		    break;
	    }
	}
      }
    }
    trans_obj->result &= timing_validation_return_value;
    if ((trans_obj->result == FALSE) && (trans_obj->abort_mode == EVC_ABORT_ON_ERROR)) {
      trans_obj->abort = TRUE;
    }
  }

  // Force the active flow not in the test program back to the original
  EV_CURTP->SetActiveEVOFlowNode(curr_flow);
  
  if ((validate & EVC_LEVELS_VALIDATE) && (trans_obj->abort == FALSE)) {
    boolean levels_validation_return_value = TRUE;
    
    FILE *efile = get_execfp( IO_HWT, stdout );
    if (efile != NULL) {
      boolean lDisplayServiceHeader = TRUE;
      if (header_type == EVC_HEADER_ON) {
	PrintValidationServiceHeader (EVC_LEVELS_VALIDATE, efile, indent, ev_GetTestName(this).c_str());
	lDisplayServiceHeader = FALSE;
      }
      else  if (header_type == EVC_HEADER_OFF) {
	lDisplayServiceHeader = FALSE;
      }
      std::map<int, std::set<int> > defined;	// indexed by pgid, contains set of column field indexes 
      std::map<int, int> column_type;		// indexed by pgid, contains LevelsColumnType
      std::map<int, int> directions;		// indexed by pgid, contains pin direction (input, output, bidirect)
      // Level's Validation needs to be done only for Level's object specified ON_ENTRY.
      for (int zz = EVT_ON_ENTRY; zz == EVT_ON_ENTRY; zz++) {
	// Go though all the ENTRY object's of type EV_LEVELS and findout if any level's object is not yet validated
	// If even one Level's object's is not validated, process all level's object's together
	boolean levels_object_found = FALSE;
	boolean levels_object_to_validate = FALSE;
	int num_setups = GetNumOfSetupObjects ((evt_object_type)zz);
	for (int ii = 0; ii < num_setups; ii++) {
	  BaseSymbol *symb = GetSetupObject ((evt_object_type)zz, ii);
	  if (symb != NULL) {
	    if (symb -> GetType () == EV_LEVELS) {
	      levels_object_found = TRUE;
	      Levels *level = (Levels *)symb;
	      // Check whether current levels object has already been checked earlier
	      if (trans_obj->AlreadyProcessed(EVC_LEVELS_VALIDATE, level) == TRUE) {
		// Go for processing next levels object
		continue;
	      }
	      // Cache the level's object and it's validation mode to avoid revalidation of the same
              if (utl_ReportLevels(*level, defined, column_type)) {
	        trans_obj->AddObject(EVC_LEVELS_VALIDATE, level);
	        levels_object_to_validate = TRUE;
              }
	    }
            else if (symb -> GetType() == EV_PAT_SETUP)
                utl_GetDirections(*((EVO_PatSetup *)symb), directions);
	  }
	}
	
	if (levels_object_to_validate == TRUE) {
	  // Go though all the valid Pins defined in loadboard and check for valid levels
	  Loadboard *lb = (Loadboard *)EV_CURTP->GetActiveLoadboard();
	  if (lb != NULL) {
	    // Get Pgid of all-pins pin group.
	    EV_Pgid group_id(lb->GetGroupID());
	    if (group_id != EV_Pgid::NIL) {
	      // Go through all pins of the LoadBoard and check for all valid level's based on PinType
	      int num_pins = group_id.NumPins();
	      for (int i = 0; i < num_pins; i++) {
		EV_Pgid pin = group_id.GetPgid(i);
		if (pin != EV_Pgid::NIL) {
		  // Get the PinType information
                  ev_RTLS_pin_type pin_type = pin.GetPinType();
                  int pgid = (int)pin;
                  std::string my_type;
                  std::string missing;
                  if (pin_type == NORMAL_PIN) {			// Digital pin in Unison
                    auto dir_it = directions.find(pgid);
                    if (dir_it != directions.end()) {		// direction was provided by PatSetup
                      int direction = dir_it -> second;
                      if (direction == INPUT_PIN)
                        my_type = "Digital Input Pin";
                      else if (direction == OUTPUT_PIN)
                        my_type = "Digital Output Pin";
                      else if (direction == BIDIRECT_PIN)
                        my_type = "Digital Bidirect Pin";
                      bool good = false;
                      auto col_it = column_type.find(pgid);
                      if (col_it != column_type.end()) {
                        int col_type = col_it -> second;
                        if (col_type == evDigitalType) {
                          good = true;
                          std::vector<std::pair<int, std::string> > &fields = utl_rowLU[col_type];
                          auto it1 = defined.find(pgid);
                          for (int ii = 0; ii < fields.size(); ii++) {
                            if (utl_direction_filter[direction].find(fields[ii].first) != utl_direction_filter[direction].end()) {
                              if ((it1 == defined.end()) || (defined[pgid].find(fields[ii].first) == defined[pgid].end())) {
                                if (missing.size() > 0)
                                  missing += ", ";
                                missing += fields[ii].second;
                                levels_validation_return_value = FALSE;
                              }
                            }
                          }
                        }
                      }
                      if (good == false) {		// force all to fail
                        levels_validation_return_value = FALSE;
                        vector<std::pair<int, std::string> > &fields = utl_rowLU[evDigitalType];
                        for (int ii = 0; ii < fields.size(); ii++) {
                          if (utl_direction_filter[direction].find(fields[ii].first) != utl_direction_filter[direction].end()) {
                            if (missing.size() > 0)
                              missing += ", ";
                            missing += fields[ii].second;
                          }
                        }
                      }
                    }
                    else {				// check for proper pairing of vil/vih and vol/voh and make sure at least one pair is defined
                      my_type = "Digital Pin";
                      auto col_it = column_type.find(pgid);
                      if (col_it != column_type.end()) {
                        int col_type = col_it -> second;
                        if (col_type == evDigitalType) {
                          std::vector<std::pair<int, std::string> > &fields = utl_rowLU[col_type];
                          auto it1 = defined.find(pgid);
                          if (it1 != defined.end()) {
                            auto dlit = defined[pgid].find(fields[0].first);
                            auto dhit = defined[pgid].find(fields[1].first);
                            if ((dlit != defined[pgid].end()) && (dhit == defined[pgid].end())) {
                              if (missing.size() > 0)
                                missing += ", ";
                              missing += fields[1].second;
                              levels_validation_return_value = false;
                            }
                            else if ((dlit == defined[pgid].end()) && (dhit != defined[pgid].end())) {
                              if (missing.size() > 0)
                                missing += ", ";
                              missing += fields[0].second;
                              levels_validation_return_value = false;
                            }
                            auto clit = defined[pgid].find(fields[2].first);
                            auto chit = defined[pgid].find(fields[3].first);
                            if ((clit != defined[pgid].end()) && (chit == defined[pgid].end())) {
                              if (missing.size() > 0)
                                missing += ", ";
                              missing += fields[3].second;
                              levels_validation_return_value = false;
                            }
                            else if ((clit == defined[pgid].end()) && (chit != defined[pgid].end())) {
                              if (missing.size() > 0)
                                missing += ", ";
                              missing += fields[2].second;
                              levels_validation_return_value = false;
                            }
                            if ((dlit == defined[pgid].end()) && (dhit == defined[pgid].end()) && (clit == defined[pgid].end()) && (chit == defined[pgid].end())) {
                              if (missing.size() > 0)
                                missing += ", ";
                              missing += fields[0].second; 
                              missing += ", ";
                              missing += fields[1].second; 
                              missing += ", ";
                              missing += fields[2].second; 
                              missing += ", ";
                              missing += fields[3].second; 
                              levels_validation_return_value = false;
                            }
                          }
                        }
                      }
                    }
                  }
                  else if ((pin_type == POWER_PIN) || (pin_type == DCREF_PIN)) {
                    my_type = "VI Pin";
                    bool good = false;
                    auto col_it = column_type.find(pgid);
                    if (col_it != column_type.end()) {
                      int col_type = col_it -> second;
                      if ((col_type == evPowerType) || (col_type == evSeqPowerType)) {
                        good = true;
                        std::vector<std::pair<int, std::string> > &fields = utl_rowLU[col_type];
                        auto it1 = defined.find(pgid);
                        for (int ii = 0; ii < fields.size(); ii++) {
                          if ((it1 == defined.end()) || (defined[pgid].find(fields[ii].first) == defined[pgid].end())) {
                            if (missing.size() > 0)
                              missing += ", ";
                            missing += fields[ii].second;
                            levels_validation_return_value = FALSE;
                          }
                        }
                      }
                    }
                    if (good == false) {		// force all to fail
                      levels_validation_return_value = FALSE;
                      vector<std::pair<int, std::string> > &fields = utl_rowLU[evPowerType];
                      for (int ii = 0; ii < fields.size(); ii++) {
                        if (missing.size() > 0)
                          missing += ", ";
                        missing += fields[ii].second;
                      }
                    }
                  }
		  if ((missing.size() > 0) && (header_type != EVC_HEADER_OFF)) {
		    if (lDisplayServiceHeader == TRUE) {
		      PrintValidationServiceHeader (EVC_LEVELS_VALIDATE, efile, indent, ev_GetTestName(this).c_str());
		      lDisplayServiceHeader = FALSE;
		    }
		    fprintf(efile, "%sPin %s of Type %s has missing parameter(s) %s.\n",
			    EV_NS(Indent(indent+2)),
			    EV_NS(pin.GetName()),
                            EV_NS(my_type.c_str()), 
			    EV_NS(missing.c_str()));
		  }
		}
	      }
	    }
	  }
	}
	else if ((levels_object_found == TRUE) && (header_type == EVC_HEADER_ON)) {
	  fprintf(efile, "%sLevels object already validated earlier.\n", EV_NS(Indent(indent)));
	}
	else {
	  // HELP ? What about those tests where no Level's objects are defiend?
	  // levels_validation_return_value = FALSE;
	  if (header_type == EVC_HEADER_ON) {
	    fprintf(efile, "%sNo levels object defined\n", EV_NS(Indent(indent)));
	  }
	}
      }
      if ((header_type == EVC_HEADER_ON) ||
	  ((header_type == EVC_HEADER_ON_ERROR) && (levels_validation_return_value == FALSE))) {
	fprintf(efile, "\n\n%sLevels Validation %s.\n\n", EV_NS(Indent(indent)), ((levels_validation_return_value == TRUE) ? "PASSED" : "FAILED"));
      }
    }
    else {
      EV_WARNING0 (FALSE, "Unable to open the output stream. Levels Validation Report will not be generated.");
      levels_validation_return_value = FALSE;
    }
    TR_DEBUG1(TEST_SUPPORT, BIT_25, FALSE, "\tCompleted Levels Validation with return value of %d", levels_validation_return_value);
    trans_obj->result &= levels_validation_return_value;
    if ((trans_obj->result == FALSE) && (trans_obj->abort_mode == EVC_ABORT_ON_ERROR)) {
      trans_obj->abort = TRUE;
    }
  } /* if ((validate & EVC_LEVELS_VALIDATE) && ...)  */
  
  if ((validate & EVC_EXPRESSION_VALIDATE) && (trans_obj->abort == FALSE)) {
    TR_DEBUG0(TEST_SUPPORT, BIT_25, FALSE, "\tStarting Expression Validation");
    boolean expression_validation_return_value = TRUE;
    
    FILE *efile = get_execfp( IO_HWT, stdout );
    int row = 0; 

    if (efile != NULL) {
      boolean lDisplayServiceHeader = TRUE;
      if (header_type == EVC_HEADER_ON) {
	PrintValidationServiceHeader (EVC_EXPRESSION_VALIDATE, efile, indent, ev_GetTestName(this).c_str());
	lDisplayServiceHeader = FALSE;
      }
      else  if (header_type == EVC_HEADER_OFF) {
	lDisplayServiceHeader = FALSE;
      }
      // Logic for doing Expression validation
      EV_Mcl &entry_mcl = GetEntryMcl();
      if (ev_ParamCheckMcl(this, efile, entry_mcl, "Entry", header_type, lDisplayServiceHeader, indent))
        expression_validation_return_value = FALSE;
      if ((EV_CURTP -> Stage2() -> GetControlFlags() & EVt_DisableParallelSS) == 0) {
	int num_setups = GetNumOfSetupObjects (EVT_ON_ENTRY);
	for (int ii = 0; ii < num_setups; ii++) {
	  BaseSymbol *symb = GetSetupObject (EVT_ON_ENTRY, ii);
	  if (symb != NULL) {
              if (symb -> GetType () == EV_PAT_SETUP) {
		EV_Mcl &patsetup_mcl = ((EVO_PatSetup *)symb) -> GetMcl();
		if (ev_ParamCheckMcl(this, efile, patsetup_mcl, "Entry", header_type, lDisplayServiceHeader, indent))
		    expression_validation_return_value = FALSE;
	    }
          }
        }
      }

      EV_Mcl &exit_mcl = GetExitMcl();
      if (ev_ParamCheckMcl(this, efile, exit_mcl, "Exit", header_type, lDisplayServiceHeader, indent))
        expression_validation_return_value = FALSE;

      if ((header_type == EVC_HEADER_ON) ||
	  ((header_type == EVC_HEADER_ON_ERROR) && (expression_validation_return_value == FALSE))) {
	fprintf(efile, "\n\n%sExpression Validation %s.\n\n", EV_NS(Indent(indent)), ((expression_validation_return_value == TRUE) ? "PASSED" : "FAILED"));
      }
    }
    else {
      EV_WARNING0 (FALSE, "Unable to open the output stream. Expression Validation Report will not be generated.");
      expression_validation_return_value = FALSE;
    }
    TR_DEBUG1(TEST_SUPPORT, BIT_25, FALSE, "\tCompleted Expression Validation with return value of %d", expression_validation_return_value);
    trans_obj->result &= expression_validation_return_value;
    if ((trans_obj->result == FALSE) && (trans_obj->abort_mode == EVC_ABORT_ON_ERROR)) {
      trans_obj->abort = TRUE;
    }
  }
  
  if ((validate & EVC_LEVELS_DUPLICATE) && (trans_obj->abort == FALSE)) {
    TR_DEBUG0(TEST_SUPPORT, BIT_25, FALSE, "\tStarting Levels Duplication check");
    boolean levels_duplicate_return_value = TRUE;
    
    FILE *efile = get_execfp( IO_HWT, stdout );
    if (efile != NULL) {
      boolean lDisplayServiceHeader = TRUE;
      if (header_type == EVC_HEADER_ON) {
	PrintValidationServiceHeader (EVC_LEVELS_DUPLICATE, efile, indent, ev_GetTestName(this).c_str());
	lDisplayServiceHeader = FALSE;
      }
      else  if (header_type == EVC_HEADER_OFF) {
	lDisplayServiceHeader = FALSE;
      }
      for (int zz = EVT_ON_ENTRY; zz <= EVT_ON_EXIT; zz++) {
	// Initialize Register Map Table to store index for only valid register's to be checked
	int register_map_table[EVp_PARAM_END];
	memset(register_map_table, INVALID_ENTRY, sizeof(register_map_table));
	for (int i = 0; i < num_RegistersToCheck; i++) {
	  TR_DEBUG2(TEST_SUPPORT, BIT_26, FALSE, "\t\tregister_map_table[%d] = %d", RegistersToCheck[i], i);
	  register_map_table[RegistersToCheck[i]] = i;
	} /* for (int i = 0; ..) { */
	
	// Initialize this 2D array for using to find duplicates per tester channels
	int levels_defined[num_RegistersToCheck][ev_LAST_PS];
	memset(levels_defined, INVALID_ENTRY, sizeof(levels_defined));
	
	// Allow duplicates in Mcl (Note : local_mcl is created without EV_MclLStatus::CheckRedundancies flag)
	EV_Mcl local_mcl(EV_MclLStatus::KeepSequential);
	// Extract MCL of levels defined for ENTRY/EXIT evt_object_type
	ExtractLevelMcl((evt_object_type)zz, local_mcl);
	
	// Now process each row of combined MCL's of all Level's column to check for Duplicates
	int num_mcl_rows = local_mcl.NumOfCells();
	TR_DEBUG1(TEST_SUPPORT, BIT_26, FALSE, "\tTotal Number of MCL cells = %d", num_mcl_rows);
	for (int row = 0; row < num_mcl_rows; row++) {
	  int resource      = local_mcl.GetResource(row);
	  int instanceID    = local_mcl.GetInstanceID(row);
	  Expr *ee_instance = local_mcl.GetInstance(row);
	  int range         = local_mcl.GetRange(row);
	  Expr *ee          = local_mcl.GetExpr(row);
	  // Check for duplicates for only those resources which are identified and stored in register_map_table above
	  if ((instanceID != (int)EV_Pgid::NIL) && (register_map_table[resource] != INVALID_ENTRY)) {
	    EV_Pgid pgid(instanceID);
	    int num_pins = pgid.NumPins();
	    for (int pin = 0; pin < num_pins; pin++) {
	      EV_Pgid PinPgid = pgid.GetPgid(pin);
	      if (PinPgid != EV_Pgid::NIL) {
		TR_DEBUG2(TEST_SUPPORT, BIT_26, FALSE, "\t\tChecking for duplicates for PinNr : %d, PinName : %s", pin, EV_NS(PinPgid.GetName()));
		ev_SiteIterator Loop(&(EV_CURTP->GetLoadedSites()));
		for (ev_SiteNumber site = Loop.Start(); !Loop.Done(); site = Loop.Next()) {
		  int tester_channel = EV_CURTP->GetPinLog(PinPgid, site);
		  // Following logic is as ev_levels_oint.cxx logic, any changes there need to
		  // make correspoding changes here.
		  if (range & EVH_DIFF_SETUP_MASK) {
		    if (range & EVH_DIFF_NON_INVERTING) {
		      tester_channel = tester_channel & ~EVH_DIFF_MASK_BIT;
		    }
		    if (range & EVH_DIFF_INVERTING) {
		      tester_channel = tester_channel | EVH_DIFF_MASK_BIT;
		    }
		  }
		  // fprintf(efile, "\tSite %d\tGetPinLog(%d, %d) = %d\n", site, (int)PinPgid, site, tester_channel);
		  if (levels_defined[register_map_table[resource]][tester_channel] == INVALID_ENTRY) {
		    // First mcl row defining the specified level at a tester channel
		    levels_defined[register_map_table[resource]][tester_channel] = row;
		  } /* if (levels_defined[register_map_table[resource]][tester_channel] == INVALID_ENTRY) { */
		  else if (levels_defined[register_map_table[resource]][tester_channel] != row) {
		    levels_duplicate_return_value = FALSE;
		    if (header_type != EVC_HEADER_OFF) {
		      if (lDisplayServiceHeader == TRUE) {
			PrintValidationServiceHeader (EVC_LEVELS_DUPLICATE, efile, indent, ev_GetTestName(this).c_str());
			lDisplayServiceHeader = FALSE;
		      }
		      // Use the stored row number to get to first mcl row which defined the specified level at a tester channel
		      Expr *orig_expr = local_mcl.GetExpr(levels_defined[register_map_table[resource]][tester_channel]);
		      // Display error message for duplicate level's declaration
		      fprintf(efile, "%sDuplicate level defined for Pin %s [Site : %d]. Already programmed by %s to %f%s and now over-written by %s to %f%s.\n",
			      EV_NS(Indent(indent+2)),
			      EV_NS(PinPgid.GetName()),
			      site,
			      EV_NS((orig_expr != NULL) ? orig_expr->GetName() : "NullExpr"),
			      (orig_expr != NULL) ? orig_expr->GetValue(site) : 0,
			      EV_NS((orig_expr != NULL) ? orig_expr->GetUnit() : NULL),
			      EV_NS((ee != NULL) ? ee->GetName() : "NullExpr"),
			      (ee != NULL) ? ee->GetValue(site) : 0,
			      EV_NS((ee != NULL) ? ee->GetUnit() : NULL));
		    }
		  }
		}
	      }
	    }
	  }
	}
	// Clear local_mcl, since no longer required.
	local_mcl.Zap();
      } /* for (int zz = EVT_ON_ENTRY; ...) { */
      if ((header_type == EVC_HEADER_ON) ||
	  ((header_type == EVC_HEADER_ON_ERROR) && (levels_duplicate_return_value == FALSE))) {
	fprintf(efile, "\n\n%sLevels Duplication %s.\n\n", EV_NS(Indent(indent)), ((levels_duplicate_return_value == TRUE) ? "PASSED" : "FAILED"));
      }
    }
    else {
      EV_WARNING0 (FALSE, "Unable to open the output stream. Levels Duplicate Report will not be generated.");
      levels_duplicate_return_value = FALSE;
    }
    TR_DEBUG1(TEST_SUPPORT, BIT_25, FALSE, "\tCompleted Levels Duplication check with return value of %d", levels_duplicate_return_value);
    trans_obj->result &= levels_duplicate_return_value;
    if ((trans_obj->result == FALSE) && (trans_obj->abort_mode == EVC_ABORT_ON_ERROR)) {
      trans_obj->abort = TRUE;
    }
  }
  
  if ((validate & EVC_WAVEFORM_DUPLICATE) && (trans_obj->abort == FALSE)) {
    TR_DEBUG0(TEST_SUPPORT, BIT_25, FALSE, "\tStarting Waveform Duplication check");
    boolean waveform_duplicate_return_value = TRUE;
    // Logic for doing Waveform Duplication check
    for (int zz = EVT_ON_ENTRY; zz <= EVT_ON_EXIT; zz++) {
      int num_setups = GetNumOfSetupObjects ((evt_object_type)zz);
      for (int ii = 0; ii < num_setups; ii++) {
	BaseSymbol *symb = GetSetupObject ((evt_object_type)zz, ii);
	if (symb != NULL) {

	    switch (symb -> GetType ()) {
                case EV_PAT_SETUP: {
		  // fix later
		  break;
		}
                default:
                    break;
	    }
	}
      }
    }
    TR_DEBUG1(TEST_SUPPORT, BIT_25, FALSE, "\tCompleted Waveform Duplication check with return value of %d", waveform_duplicate_return_value);
    trans_obj->result &= waveform_duplicate_return_value;
    if ((trans_obj->result == FALSE) && (trans_obj->abort_mode == EVC_ABORT_ON_ERROR)) {
      trans_obj->abort = TRUE;
    }
  }

  if (((validate & EVC_TESTER_COMPATIBILITY) && (trans_obj->abort == FALSE)) ||
      (TR_DEBUG(TEST_SUPPORT, BIT_5, 0))) {
      EVP_TesterType tester = EVP_VX4;   // is user option, should not be hardcoded
      trans_obj->result &= CheckTesterCompatibility(tester, header_type, indent);
      if ((trans_obj->result == FALSE) && (trans_obj->abort_mode == EVC_ABORT_ON_ERROR)) {
	  trans_obj->abort = TRUE;
      }
  } /* if ((validate & EVC_TESTER_COMPATIBILITY) && ...)  */

  if ((validate & EVC_PINMODES_DUPLICATE) && (trans_obj->abort == FALSE)) {
    TR_DEBUG0(TEST_SUPPORT, BIT_25, FALSE, "\tStarting PinModes Duplication check");
    boolean pinmodes_duplicate_return_value = TRUE;
    // Logic for doing PinModes Duplication check
    for (int zz = EVT_ON_ENTRY; zz <= EVT_ON_EXIT; zz++) {
      int num_setups = GetNumOfSetupObjects ((evt_object_type)zz);
      for (int ii = 0; ii < num_setups; ii++) {
	BaseSymbol *symb = GetSetupObject ((evt_object_type)zz, ii);
	if (symb != NULL) {

	    switch (symb -> GetType ()) {
                case EV_PAT_SETUP: {
		  // fix later
		  break;
		}
                default:
                    break;
	    }
	}
      }
    }
    TR_DEBUG1(TEST_SUPPORT, BIT_25, FALSE, "\tCompleted PinModes Duplication check with return value of %d", pinmodes_duplicate_return_value);
    trans_obj->result &= pinmodes_duplicate_return_value;
    if ((trans_obj->result == FALSE) && (trans_obj->abort_mode == EVC_ABORT_ON_ERROR)) {
      trans_obj->abort = TRUE;
    }
  } /* if ((validate & EVC_PINMODES_DUPLICATE) && ...)  */

  // Restore the FlowNode context
  EV_CURTP->SetActiveEVOFlowNode(curr_flow);
  if (trans_obj->abort == TRUE) {
    return_val = FALSE;
  } else {
    return_val = trans_obj->result;
  }
  TR_DEBUG6(TEST_SUPPORT, BIT_24, FALSE, "EXIT EVO_Test::ProgramValidate(validate=%d,header_type=%d,abort_mode=%d), this=%08x, %s returning %d",
	    validate, header_type, abort_mode, this, to_cmd_line(), return_val);
  return return_val;
}

boolean EVO_Test::
GetCompileInfo (GetCompileInfoTransport *trans_obj)
{
  Region_Timer rt( "EVO_Test::GetCompileInfo", __FILE__, __LINE__, this );
  
  // Save the current FlowNode context
  EVO_FlowNode* curr_flow = EV_CURTP->GetActiveEVOFlowNode();
  if (curr_flow == NULL) {
    EV_WARNING0( FALSE, "No active flow node found, can't continue with operation without a proper context." );
    // trans_obj->abort = TRUE;
    return FALSE;
  }
  // Register the flow node with the run time system
  ev_RunTime.RegisterFlowNode(curr_flow);
  
  TR_DEBUG0(TEST_SUPPORT, BIT_25, FALSE, "\tStarting Tester Resource Report");
  boolean getcompileinfo_return_value = TRUE;
  for (int zz = EVT_ON_ENTRY; zz <= EVT_ON_EXIT; zz++) {
    int num_setups = GetNumOfSetupObjects ((evt_object_type)zz);

    BaseSymbol *PatSetupPtr(NULL);
    BaseSymbol *SyncRefPtr(NULL);
    for (int ii = 0; ii < num_setups; ii++) {
      BaseSymbol *symb = GetSetupObject ((evt_object_type)zz, ii);
      if (symb != NULL) {
        switch (symb -> GetType ()) {
        case EV_PAT_SETUP:
          PatSetupPtr = symb;
          break;
        case EV_SYNC_REFERENCE:
          SyncRefPtr = symb;
          break;
        }
      }
    }

    if((PatSetupPtr != NULL) || (SyncRefPtr != NULL)) {
      FILE *fp = stdout;
      if (fp != NULL)
        curr_flow -> DisplayProgramValidateHeader (fp, 0);
    }

    // Do PatSetup report first if it exists. 
    if(PatSetupPtr != NULL) {
      // Call an Execute for the current PatternSetup so that we can validate
      if (EV_CURTP->GetExecNestLevel() <= 1) {
        ((EVO_PatSetup *) PatSetupPtr)->ExecPrep ();
      }
      TR_DEBUG1(TEST_SUPPORT, BIT_26, FALSE, "\t\tCalling GetCompileInfo for PatSetup : %s", PatSetupPtr->GetName());
      // skeleton for implementation of MSDI portion of Tester Resource Report - this call should be OK,
      // but EVO_PatSetup::GetCompileInfo() needs attention to verify/make work
      getcompileinfo_return_value &= ((EVO_PatSetup *) PatSetupPtr)->GetCompileInfo (trans_obj->pgid);
    }

    // SyncReference report
    if(SyncRefPtr != NULL) {
      ((EVO_SyncReference *) SyncRefPtr)->ExecPrep ();
      TR_DEBUG1(TEST_SUPPORT, BIT_26, FALSE, "\t\tCalling GetCompileInfo for SyncTable : %s", SyncRefPtr->GetName());
      getcompileinfo_return_value &= ((EVO_SyncReference *) SyncRefPtr)->GetCompileInfo(false); // runPatternTriggerReport = false
    }
  }

  TR_DEBUG1(TEST_SUPPORT, BIT_25, FALSE, "\tCompleted GetCompileInfo with return value of %d", getcompileinfo_return_value);
  trans_obj->result &= getcompileinfo_return_value;
  return getcompileinfo_return_value;
}


// Display the tester compatibility header.

void ShowTesterCompatibilityHeader(FILE *efile, int indent, EVP_TesterType tester)
{
  EVO_FlowNode* curr_flow = EV_CURTP->GetActiveEVOFlowNode();
  tr_assert (curr_flow != NULL);
  // Display the ProgramValidation header if not already displayed
  curr_flow->DisplayProgramValidateHeader(efile, ((indent > 0) ? (indent - 1) : indent));

  const char* current_tester = EV_NS(EVP_TesterTypeName(PatternLV::GetTesterTypeBuild()));

  fprintf(efile, "\n%sTester Compatibility Report (%s -> %s): ",   EV_NS(BaseSharedObject::Indent(indent)), EV_NS(current_tester), EV_NS(EVP_TesterTypeName(tester)));
  fprintf(efile, "\n%s------------------------------------------- ",   EV_NS(BaseSharedObject::Indent(indent)));
  fprintf(efile, "\n%s%s\n", EV_NS(BaseSharedObject::Indent(indent)), EV_NS(tr_gettime ()));
  fprintf(efile, "\n%sTester Compatibility checks for :\n",   EV_NS(BaseSharedObject::Indent(indent)));
  
  int tester_cpm_size = EV_MAX_CPM_SIZE;
  double max_marker_value = MAX_DNT_TG_VALUE;

  // get info about the tester against which the compatibility is checked.
  switch (tester) {
  case EVP_DNT:
      tester_cpm_size = EV_DNT_MAX_CPM_SIZE;
      max_marker_value =  MAX_DNT_TG_VALUE;
      break;
  case EVP_VX500:
      tester_cpm_size = EV_VX500_MAX_CPM_SIZE;
      max_marker_value =  MAX_VX500_TG_VALUE;
      break;
  case EVP_VX4:
      tester_cpm_size = EV_VX4_MAX_CPM_SIZE;
      max_marker_value =  MAX_VX4_TG_VALUE;
      break;
  default:
      tester_cpm_size = EV_DNT_MAX_CPM_SIZE;
      max_marker_value =  MAX_DNT_TG_VALUE;
  }

  // get info about the current tester
  double current_max_marker_val = MAX_DNT_TG_VALUE;
  if (strcmp(EV_NS(current_tester), "DNT") == 0)
      current_max_marker_val = MAX_DNT_TG_VALUE;
  else if (strcmp(EV_NS(current_tester), "VX500") == 0)
      current_max_marker_val = MAX_VX500_TG_VALUE;
  else if (strcmp(EV_NS(current_tester), "VX4") == 0)
      current_max_marker_val = MAX_VX4_TG_VALUE;

  // Show CPM vector usage header.
  fprintf(efile, "\n%s1. CPM vector usage\n", EV_NS(BaseSharedObject::Indent(indent + 1)));
  fprintf(efile, "\n%sThe CPM vector size for %s is %d vs. %d on %s. This check will query", EV_NS(BaseSharedObject::Indent(indent + 2)), EV_NS(EVP_TesterTypeName(tester)), tester_cpm_size, EV_MAX_CPM_SIZE, EV_NS(current_tester));
  fprintf(efile, "\n%seach Thread within the active flow and check its user CPM vector usage.", EV_NS(BaseSharedObject::Indent(indent + 2)));
  if (tester == EVP_VX4) {  // this is an exception for while testing compatibility with VX4
      fprintf(efile, "\n%sAutogen vectors are not counted as Vx4 utilizes a new mechanism for pattern", EV_NS(BaseSharedObject::Indent(indent + 2)));
      fprintf(efile, "\n%ssequencing.", EV_NS(BaseSharedObject::Indent(indent + 2)));
  }
  fprintf(efile, "\n%sThis check can only be performed on resolved threads. Unresolved threads will", EV_NS(BaseSharedObject::Indent(indent + 2)));
  fprintf(efile, "\n%sbe identified in the report, and cause the tester compatibility to fail.\n", EV_NS(BaseSharedObject::Indent(indent + 2)));


  // Show sync clock compatibility header
  fprintf(efile, "\n%s2. Sync Clock Compatibility\n", EV_NS(BaseSharedObject::Indent(indent + 1)));
  if (tester == EVP_VX4) {
      fprintf(efile, "\n%sWhen using sync clock mode on digital pins for VX4, the adjacent digital tester", EV_NS(BaseSharedObject::Indent(indent + 2)));
      fprintf(efile, "\n%schannel (even and odd channel pair) can not be used as a normal pin. Therefore,", EV_NS(BaseSharedObject::Indent(indent + 2)));
      fprintf(efile, "\n%sthe adjacent tester channel may only be used as another sync clock or not used", EV_NS(BaseSharedObject::Indent(indent + 2)));
      fprintf(efile, "\n%sby the Pattern Sequence Object. This restriction is not present on the VX250 or ", EV_NS(BaseSharedObject::Indent(indent + 2)));
      fprintf(efile, "\n%sVX500 hardware. This check will be performed on each Pattern Sequence within the ", EV_NS(BaseSharedObject::Indent(indent + 2)));
      fprintf(efile, "\n%sactive flow object.\n", EV_NS(BaseSharedObject::Indent(indent + 2)));
  }
  else {
      fprintf(efile, "\n%sThis check is not performed for testing compatibility with %s.\n", EV_NS(BaseSharedObject::Indent(indent + 2)), EV_NS(EVP_TesterTypeName(tester)));
  }

  // Show marker compatibility header.
  fprintf(efile, "\n%s3. Marker Range\n", EV_NS(BaseSharedObject::Indent(indent + 1)));
  fprintf(efile, "\n%sMaximum marker placement for %s is %sS (minus calibration factors) vs %sS",
	  EV_NS(BaseSharedObject::Indent(indent + 2)), EV_NS(EVP_TesterTypeName (tester)), EV_NS(feng(max_marker_value)), EV_NS(feng(current_max_marker_val)));
  fprintf(efile, "\n%s(minus calibration factors) for %s hardware. This check is performed on each ", EV_NS(BaseSharedObject::Indent(indent + 2)), EV_NS(current_tester));
  fprintf(efile, "\n%sPattern Sequence within the active flow object.\n", EV_NS(BaseSharedObject::Indent(indent + 2)));
  
  fprintf(efile, "\n");
}
      
boolean EVO_Test::
CheckTesterCompatibility (EVP_TesterType tester, EVC_HeaderType header_type,int indent)
{
    
  TR_DEBUG0(TEST_SUPPORT, BIT_25, FALSE, "\tStarting Tester Compatibility");
  boolean ret_val = TRUE;
    
  FILE *efile = get_execfp( IO_HWT, stdout );
  if (efile != NULL) { 
   boolean show_header = TRUE;
    if (header_type == EVC_HEADER_ON) {
      ShowTesterCompatibilityHeader(efile, indent, tester);
      show_header = FALSE;
    }
    else if (header_type == EVC_HEADER_OFF) {
      show_header = FALSE;
    }
    
    for (int zz = EVT_ON_ENTRY; zz <= EVT_ON_EXIT; zz++) {
      int num_setups = GetNumOfSetupObjects ((evt_object_type)zz);
      for (int ii = 0; ii < num_setups; ii++) {
	BaseSymbol *symb = GetSetupObject ((evt_object_type)zz, ii);
	if (symb != NULL) {

	  if (symb -> GetType () == EV_PAT_SETUP) {
	  }
	}
      }
    }

    // print the result
    if ((header_type == EVC_HEADER_ON) || ((header_type == EVC_HEADER_ON_ERROR) && (show_header == FALSE))) { // show_header == FALSE indicates that something has failed
      fprintf(efile, "\n\n%sTester Compatibility %s.\n\n", EV_NS(Indent(indent)), ret_val ? "PASSED" : "FAILED");
    }
  }
  else {
    EV_WARNING0 (FALSE, "Unable to open the output stream. Tester Compatibility Check will not be performed.");
    ret_val = FALSE;
  }
    
  TR_DEBUG1(TEST_SUPPORT, BIT_25, FALSE, "\tCompleted Tester Compatibility with result %d", ret_val);
  return ret_val;
}



int CacheOtherRegisters[] = {
    EVp_VIL,
    EVp_VIH,
    EVp_VOL,
    EVp_VOH,
    EVp_VREF
};
const int num_CacheOtherRegisters = sizeof(CacheOtherRegisters)/sizeof(int);

int CalRegistersToCheck[] = {
    EVp_CP_VREF_VIH,	/* OnHi   */
    EVp_CP_VREF_VIL,	/* OnLo   */
    EVp_CP_VIH_VREF,	/* OffLo  */
    EVp_CP_VIL_VREF,	/* OffHi  */
    EVp_CP_VIL_VIH,	/* VilVih */
    EVp_CP_VIH_VIL	/* VihVil */
};
const int num_CalRegistersToCheck = sizeof(CalRegistersToCheck)/sizeof(int);

/* ********************************************************************** */

boolean EVO_Test::
SetTestSegmentContext (bool execute)
{
    TR_DEBUG2(TEST_SUPPORT, BIT_4, FALSE, "SetTestSegmentContext(%s) called on %s", GetDisplayName (), (execute ? "True" : "False"));
    if (IsTestStatusSet (EVT_SegmentOutofDate)) {
	SetupTestSegmentConfig ();			// Download the new Test Segment Context
	if (IsTestStatusSet (EVT_SegmentOutofDate)) {	// Still not cleared, means error with Test Segment Config
	    return FALSE;
	}
    }
    // Set the Test Segment Context for current test object in TPA.
    UTL_SegmentContextEvent (UTL_SET_TEST_SEGMENT_CXT_EVENT, GetTestDomainId ());
    // (EVr_SEGCXT_SID | (test_domain_id & EVr_SEGCXT_ID_MASK)));
    UTL_ProgramSectionPropertyEvent (UTL_PROGRAM_SECTION_SET_CONTEXT_EVENT, GetProgramSectionId (), (int)execute);
    return TRUE;
}

/* ********************************************************************** */

boolean EVO_Test::
ReleaseTestSegmentContext (bool execute)
{
    TR_DEBUG2(TEST_SUPPORT, BIT_4, FALSE, "ReleaseTestSegmentContext(%s) called on %s", GetDisplayName (), (execute ? "True" : "False"));
    UTL_ProgramSectionPropertyEvent (UTL_PROGRAM_SECTION_RELEASE_CONTEXT_EVENT, GetProgramSectionId (), (int)execute);
    return TRUE;
}

/* ********************************************************************** */
boolean EVO_Test::
EnableTestSegmentContext () 
{ 
    SetVPtr(); 
    return EnableTestSegmentContext__vtl(); 
}

/* ********************************************************************** */

#endif


void EVO_Test::
SetForcePatternReload (boolean reload_flag)
{
   Region_Timer rt( "EVO_Test::SetForcePatternReload", __FILE__, __LINE__, this );
    for (int zz = EVT_ON_ENTRY; zz <= EVT_ON_EXIT; zz++) {
	int num_setups = GetNumOfSetupObjects ((evt_object_type)zz);
	for (int ii = 0; ii < num_setups; ii++) {
	    BaseSymbol *symb = GetSetupObject ((evt_object_type)zz, ii);
	    if (symb != NULL) {
		switch (symb -> GetType ()) {
		    case EV_PAT_SETUP:
			((EVO_PatSetup *) symb) -> SetForcePatternReload (reload_flag);
			break;
		    default:
			break;
		}
	    }
	}
    }
}

EVP_OverrideMode EVO_Test::
GetForcePatternReload ()
{
    EVP_OverrideMode return_value = EVP_NoState;
    Region_Timer rt( "EVO_Test::GetForcePatternReload", __FILE__, __LINE__, this );
    for (int zz = EVT_ON_ENTRY; ((zz <= EVT_ON_EXIT) && (return_value != EVP_AmbigousOverride)); zz++) {
	int num_setups = GetNumOfSetupObjects ((evt_object_type)zz);
	for (int ii = 0; ii < num_setups; ii++) {
	    BaseSymbol *symb = GetSetupObject ((evt_object_type)zz, ii);
	    if (symb != NULL) {
		switch (symb -> GetType ()) {
		    case EV_PAT_SETUP:
			return_value = EVP_OverrideMode (return_value | ((EVO_PatSetup *) symb) -> GetForcePatternReload ());
			break;
		    default:
			break;
		}
	    }
	}
    }
    // If return_value is EVP_NoState, means there exist no Sequence in current Test
    return return_value; 
}

/* ***************************************************************************** */

void EVO_Test::
GenericWalk__vtl ()
{
    Region_Timer rt( "EVO_Test::GenericWalk__vtl", __FILE__, __LINE__, this );
    for (int zz = EVT_ON_ENTRY; zz <= EVT_ON_EXIT; zz++) {
	int num_setups = GetNumOfSetupObjects ((evt_object_type) zz);
	for (int ii = 0; ii < num_setups; ii++) {
	    BaseSymbol *symb = GetSetupObject ((evt_object_type) zz, ii);
	    if (symb != NULL) {
		EV_CURTP -> GenericWalkProcessObject (symb);
	    }
	}
    }
}

/* ***************************************************************************** */

boolean EVO_Test::
EnableTestSegmentContext__vtl ()
{
    boolean return_value = TRUE;
#if defined (PHASE_EXEC_LIB)
    TR_DEBUG1(TEST_SUPPORT, BIT_4, FALSE, "EnableTestSegmentContext()__vtl called on %s", GetDisplayName ());
    // Enable the Section Segment Context (SEGCXT) for current test object in TPA.
    UTL_SegmentContextEvent (UTL_ENABLE_DOMAIN_SEGMENT_CXT_EVENT, GetSectionDomainId ());
    UTL_ProgramSectionPropertyEvent (UTL_PROGRAM_SECTION_ENABLE_CONTEXT_EVENT, GetProgramSectionId ());
#endif
    return (return_value);
}

/* ***************************************************************************** */
