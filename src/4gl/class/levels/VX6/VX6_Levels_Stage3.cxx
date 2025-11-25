//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: Levels_Stage3.cxx
// Created: Feb 18, 1995
// Description:
// History:
//    04-07-97  RST  Added AutoProfiler.
//    08-18-04  vas  Added PPMU/AP pin info in DCRef setup range cell (SPR 89924).
//

#include <stdlib.h>
#include <Profiler/Region_Timer.hxx>
#include <Levels.hxx>
#include <include/ipc_msg.hxx>
#include <include/sock_ipc.hxx>
#include <include/sts.hxx>
#include <user_config.h>
#include <alloca.h>
#include <tester_struct.h>
#include <EVO_PTConstraint.hxx>
#include <stage_dependencies.h>
#include <contextStack.hxx>

// moved this code here from aio_levels because of EVp_DELAY
boolean matchColType( int reg )
{
	return (( reg != EV_NO_RESOURCE) && (reg != EVp_DELAY ));
}

static void evL_StuffMessage (int *Pins, int NumPins, char *buff, evC_PinResourceType type, int Mask)
{
    for (int ii = 0; ii < NumPins; ii++) {
	if (EV_CURTP -> GetPinFlag (Pins[ii]) & Mask) {
	    strcat (buff, EV_NS (EV_Pgid (Pins[ii]).GetName ()));
	    strcat (buff, " is ");
	    strcat (buff, evC_PinResourceTypeName (type));
	    strcat (buff, "; ");
	    break;
    	}
    }
}

static boolean evL_CheckForHiper2 (const EV_Pgid &Pgid)
{
     if (Pgid.Valid () && (tr_sp -> execute_mode == EVx_USING_HW)) {		/* Don't check in simulate mode */
	int NumPins = 0;
	int *Pins = Pgid.GetPinList (NumPins);
	for (int ii = 0; ii < NumPins; ii++) {
	    if ((EV_CURTP -> GetPinFlag (Pins[ii]) & PT_HIPER2) == 0)
		return ev_False;
	}
     }
#if 0
     else if (ev_ts -> UserConfig.head[0].head_type == EVc_PE_CT) {
         return ev_False;
     }
#endif
     return ev_True;
}
static boolean evL_CheckForDCREF (const EV_Pgid &Pgid)          
{
     if (Pgid.Valid ()) {		
	int NumPins = 0;
	int *Pins = Pgid.GetPinList (NumPins);
	for (int ii = 0; ii < NumPins; ii++) {
	    if ((EV_CURTP -> GetPinFlag (Pins[ii]) & PT_DCREF) != 0)
		return ev_True;
	}
     }
     return ev_False;
}

static char* evL_GetPinSubStr (const EV_Pgid &Pgid, ev_RTLS_pin_type_flags Flag ) /*This service generates the pin string(AD0+AD1+..) of the Flag type*/
{
   char *pinstr = new char[1024];
   if (Pgid.Valid () && (pinstr != NULL)) {
       pinstr[0] = '\0';
       int NumPins = 0;
       int *Pins = Pgid.GetPinList (NumPins);
       for (int ii = 0; ii < NumPins; ii++) {
	   if (EV_CURTP -> GetPinFlag (Pins[ii]) & Flag)
	       sprintf(pinstr,"%s%s%s", pinstr[0] != '\0'? pinstr : EV_NS(""),pinstr[0] != '\0'?EV_NS("+"):EV_NS(""), EV_Pgid(Pins[ii]).GetName ());
       }
   }
   return pinstr ? pinstr : NULL;
}

evC_PinResourceType LevelsColumn::
GetResourceType (boolean DisplayError, int error_msg) const
{
    evC_PinResourceType rval = EVc_NoPinResource;
    LevelsColumn *Ptr = (LevelsColumn *) this;
    EVO_PinGroupExpr *PG = Ptr -> GetPinGroupExprPtr ();
    if (PG != NULL) {
	EV_Pgid Pgid (PG -> GetPGID ());
	if (Pgid.Valid ()) {
	    int NumPins = 0;
	    int *Pins = Pgid.GetPinList (NumPins);
	    int Flags = 0;
	    EV_PinResourceFlags ResourceTypes;
	    for (int ii = 0; ii < NumPins; ii++) {
		Flags |= (EV_CURTP -> GetPinFlag (Pins[ii]) & PT_TFIELD);
		ResourceTypes |= EV_CURTP -> GetPinResourceFlags (Pins[ii]);
	    }
		
	    if (Flags != 0) {
		int NumTypes = 0;
		if (Flags & (PT_POWER | PT_DC | PT_HIGHPOWER)) {
		    NumTypes++;
		    rval = EVc_DPSPin;
		}
		if (Flags & (PT_NORM | PT_DCREF)) {
		    NumTypes++;
		    rval = EVc_LogicPin;
		}
		if (Flags & PT_CBIT) {
		    NumTypes++;
		    rval = EVc_CBitPin;
		}
		if (Flags & PT_ANALOG) {
		    NumTypes++;
		    rval = EVc_AnalogPin;
		}
		if (NumTypes > 1) {
		    if (DisplayError) {
			Levels *parent = (Levels *) Ptr -> Parent.dref ();
			const char *parent_name = (parent != NULL) ? parent -> GetFullName () : "Unknown";
			const char *title = Ptr -> GetTitle ();
			const char *pin_string = Ptr -> GetPinGroupStr ();
			int col = (parent != NULL) ? parent -> FindLevelsColumn (this) : 0;
			char buff1[1024];
			sprintf (buff1, "Unable to load levels object %s to the tester. Mixed Pin types for column %s (%d), Pins %s.",
				 EV_NS (parent_name), EV_NS (title), col, EV_NS (pin_string));
			char buff2[1024];
			buff2[0] = '\0';
		    	if (Flags & PT_POWER)
			    evL_StuffMessage (Pins, NumPins, buff2, EVc_DPSPin, PT_POWER);
		    	if (Flags & PT_HIGHPOWER)
			    evL_StuffMessage (Pins, NumPins, buff2, EVc_DPSPin, PT_HIGHPOWER);
		    	if (Flags & PT_DC)
			    evL_StuffMessage (Pins, NumPins, buff2, EVc_DPSPin, PT_DC);
			if (Flags & PT_DCREF)
			    evL_StuffMessage (Pins, NumPins, buff2, EVc_LogicPin, PT_DCREF);
		    	if (Flags & PT_NORM)
			    evL_StuffMessage (Pins, NumPins, buff2, EVc_LogicPin, PT_NORM);
		    	if (Flags & PT_CBIT)
			    evL_StuffMessage (Pins, NumPins, buff2, EVc_CBitPin, PT_CBIT);
		    	if (Flags & PT_ANALOG)
			    evL_StuffMessage (Pins, NumPins, buff2, EVc_AnalogPin, PT_ANALOG);
                        tr_error_handler (ERR_ADVISORY, LEVELS_SUPPORT, ERR_TR, 
                                              "ERROR_2_STR", 0, __FILE__, __LINE__, buff1, buff2);
		    }
		    rval = EVc_MixedPinType;
		}
	    }
	    // Check for valid resource type only if not mismatch in PinType
	    // i.e., Do not perform/display resource mismatch error, if already
	    //       Mixed PinType error message is displayed.
	    if ((rval != EVc_MixedPinType) && (ResourceTypes.IsClear () == FALSE)) {
		EV_PinResourceFlags Mask;
		Mask.SetAll ();
		switch (ColumnType) {
		case evDigitalType:
		case evCalibrationType:
		    Mask.ResetBit (evDigitalPin);
		    Mask.ResetBit (evSSCP);
		    Mask.ResetBit (evSSCN);
		    Mask &= ResourceTypes;
		    if ((Mask.IsClear () == FALSE) || (Flags & PT_DCREF)) {
			if (DisplayError) {
			    // Display error message :
			    // 	Unable to load levels object %s to the tester. Invalid pin resource for column %s (%d), Pins %s.
			    // 	Expected type is %s.
			    char buff[1024];
			    Levels *parent = (Levels *) Ptr -> Parent.dref ();
			    const char *parent_name = (parent != NULL) ? parent -> GetFullName () : "Unknown";
			    const char *title = Ptr -> GetTitle ();
			    const char *pin_string = Ptr -> GetPinGroupStr ();
			    int col = (parent != NULL) ? parent -> FindLevelsColumn (this) : 0;
			    char *DCRef_string = NULL;
			    if (Flags & PT_DCREF) {
				DCRef_string = evL_GetPinSubStr (Pgid, PT_DCREF);
			    }
			    sprintf(buff, "Unable to load levels object %s to the tester. Invalid pin resource for column %s (%d), Pins %s.\nExpected resource type is %s, %s or %s.\n",
				    EV_NS (parent_name), EV_NS (title), col, EV_NS (Flags & PT_DCREF ? DCRef_string : pin_string),
				    EV_NS(evX_ResourceTypeName(evDigitalPin)),
				    EV_NS(evX_ResourceTypeName(evSSCP)),
				    EV_NS(evX_ResourceTypeName(evSSCN)));
                            if(error_msg == 0) 
			       tr_error_handler (ERR_ADVISORY, LEVELS_SUPPORT, ERR_TR, 
                                                     "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
                            else
			    {
                               sprintf(buff, 
                                   "Invalid pin resource for column %s ( %d), Pins %s.\nExpected resource type is %s, %s or %s.\n",
                                    EV_NS (title), col, EV_NS (Flags & PT_DCREF ? DCRef_string : pin_string),
                                    EV_NS(evX_ResourceTypeName(evDigitalPin)),
				    EV_NS(evX_ResourceTypeName(evSSCP)),
				    EV_NS(evX_ResourceTypeName(evSSCN)));
 
                               tr_error_handler (EVERROR, LEVELS_SUPPORT, ERR_TR, 
                                                     "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
      			    }
			    if (DCRef_string) delete [] DCRef_string ;
			}
			rval = EVc_MixedPinType;
		    }
		    break;
		case evDCRefType:	
		    Mask.ResetBit (evDigitalPin);
                    Mask.ResetBit (evAP);
		    Mask &= ResourceTypes;
		    if ((Mask.IsClear () == FALSE) || (Flags & PT_NORM)) {
			if (DisplayError) {
			    // Display error message :
			    // 	Unable to load levels object %s to the tester. Invalid pin resource for column %s (%d), Pins %s.
			    // 	Expected type is %s.
			    char buff[1024];
			    Levels *parent = (Levels *) Ptr -> Parent.dref ();
			    const char *parent_name = (parent != NULL) ? parent -> GetFullName () : "Unknown";
			    const char *title = Ptr -> GetTitle ();
			    const char *pin_string = Ptr -> GetPinGroupStr ();
			    int col = (parent != NULL) ? parent -> FindLevelsColumn (this) : 0;
			    char *DPNorm_string = NULL;
			    if (Flags & PT_NORM) {
				DPNorm_string = evL_GetPinSubStr (Pgid, PT_NORM);
			    }
			    sprintf(buff, "Unable to load levels object %s to the tester. Invalid pin resource for column %s (%d), Pins %s.\nExpected resource type is %s.\n",
				    EV_NS (parent_name), EV_NS (title), col, EV_NS (Flags & PT_NORM ? DPNorm_string : pin_string),
				    EV_NS("DCRef"));
                            if(error_msg == 0) 
			       tr_error_handler (ERR_ADVISORY, LEVELS_SUPPORT, ERR_TR, 
                                                     "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
                            else
			    {
                               sprintf(buff, 
                                   "Invalid pin resource for column %s ( %d), Pins %s.\nExpected resource type is %s.\n",
                                    EV_NS (title), col, EV_NS (Flags & PT_NORM ? DPNorm_string : pin_string),
				       EV_NS("DCRef"));
 
                               tr_error_handler (EVERROR, LEVELS_SUPPORT, ERR_TR, 
                                                     "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
      			    }
			    if (DPNorm_string) delete [] DPNorm_string;
			}
			rval = EVc_MixedPinType;
		    }
		    break;	    
		    
		case evDCTestType:
		    Mask.ResetBit (evDigitalPin);
		    Mask.ResetBit (evSSCP);
		    Mask.ResetBit (evSSCN);
		    Mask.ResetBit (evAP);
		    Mask &= ResourceTypes;
		    if ((Mask.IsClear () == FALSE) || ((Flags & PT_DCREF) && (Flags & PT_NORM))) {
			if (DisplayError) {
			    // Display error message :
			    // 	Unable to load levels object %s to the tester. Invalid pin resource for column %s (%d), Pins %s.
			    // 	Expected type is %s.
			    char buff[1024];
			    Levels *parent = (Levels *) Ptr -> Parent.dref ();
			    const char *parent_name = (parent != NULL) ? parent -> GetFullName () : "Unknown";
			    const char *title = Ptr -> GetTitle ();
			    const char *pin_string = Ptr -> GetPinGroupStr ();
			    int col = (parent != NULL) ? parent -> FindLevelsColumn (this) : 0;
	
			    if ((Flags & PT_DCREF) && (Flags & PT_NORM)) {// DCREF and normal DP pins cannot co-exist
				char *DPNorm_string = NULL;
				char *DCRef_string = NULL;
				DPNorm_string = evL_GetPinSubStr (Pgid, PT_NORM);
				DCRef_string = evL_GetPinSubStr (Pgid, PT_DCREF);
				sprintf(buff, "Unable to load levels object %s to the tester for column %s (%d). DP and DCREF pins may not exist together.\n DP pins :%s \n DCREF pins :%s",
					EV_NS (parent_name), EV_NS (title), col, EV_NS (DPNorm_string), EV_NS (DCRef_string));
				tr_error_handler (ERR_ADVISORY, LEVELS_SUPPORT, ERR_TR, 
						  "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
				if (DPNorm_string) delete [] DPNorm_string;
				if (DCRef_string) delete [] DCRef_string;	
			    }
			    else
			    {
			       sprintf(buff, "Unable to load levels object %s to the tester. Invalid pin resource for column %s (%d), Pins %s.\nExpected resource type are %s, %s, %s or %s.\n",
				       EV_NS (parent_name), EV_NS (title), col, EV_NS (pin_string),
				       EV_NS(evX_ResourceTypeName(evDigitalPin)),
				       EV_NS(evX_ResourceTypeName(evSSCP)),
				       EV_NS(evX_ResourceTypeName(evSSCN)),
				       EV_NS(evX_ResourceTypeName(evAP)));
			       if(error_msg == 0) 
			 	  tr_error_handler (ERR_ADVISORY, LEVELS_SUPPORT, ERR_TR, 
						        "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
			       else
			       {
				  sprintf(buff, 
				      "Invalid pin resource for column %s ( %d), Pins %s.\nExpected resource type are %s, %s, %s or %s.\n",
				       EV_NS (title), col, EV_NS (pin_string),
				       EV_NS(evX_ResourceTypeName(evDigitalPin)),
				       EV_NS(evX_ResourceTypeName(evSSCP)),
				       EV_NS(evX_ResourceTypeName(evSSCN)),
				       EV_NS(evX_ResourceTypeName(evAP)));

				  tr_error_handler (EVERROR, LEVELS_SUPPORT, ERR_TR, 
					                "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
			       }
			    }
			  
			}
			rval = EVc_MixedPinType;
		    }
		    break;
		case evPowerType:
		case evSeqPowerType:
		    Mask.ResetBit (evDPS);
		    Mask.ResetBit (evCPS);
		    Mask.ResetBit (evECPS);
		    Mask.ResetBit (evPPS);
		    Mask.ResetBit (evOVI);
		    Mask.ResetBit (evVI16);
		    Mask.ResetBit (evGND);
		    Mask &= ResourceTypes;
		    if (Mask.IsClear () == FALSE) {
			if (DisplayError) {
			    // Display error message
			    // PowerType column has non PowerPins specified in PinGroup
			    char buff[1024];
			    Levels *parent = (Levels *) Ptr -> Parent.dref ();
			    const char *parent_name = (parent != NULL) ? parent -> GetFullName () : "Unknown";
			    const char *title = Ptr -> GetTitle ();
			    const char *pin_string = Ptr -> GetPinGroupStr ();
			    int col = (parent != NULL) ? parent -> FindLevelsColumn (this) : 0;
			    sprintf(buff, "Unable to load levels object %s to the tester. Invalid pin resource for column %s (%d), Pins %s.\nExpected resource types are %s, %s, %s, %s or %s.\n",
				    EV_NS (parent_name), EV_NS (title), col, EV_NS (pin_string),
				    EV_NS(evX_ResourceTypeName(evDPS)),
				    EV_NS(evX_ResourceTypeName(evCPS)),
				    EV_NS(evX_ResourceTypeName(evECPS)),
				    EV_NS(evX_ResourceTypeName(evPPS)),
				    EV_NS(evX_ResourceTypeName(evGND)));
                            if(error_msg == 0)
			       tr_error_handler (ERR_ADVISORY, LEVELS_SUPPORT, ERR_TR, 
                                                     "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
                            else
                            {
                               sprintf(buff, 
				    " Invalid pin resource for column %s (%d), Pins %s.\nExpected resource types are %s, %s, %s, %s or %s.\n",
                                    EV_NS (title), col, EV_NS (pin_string),
                                    EV_NS(evX_ResourceTypeName(evDPS)),
                                    EV_NS(evX_ResourceTypeName(evCPS)),
                                    EV_NS(evX_ResourceTypeName(evECPS)),
                                    EV_NS(evX_ResourceTypeName(evPPS)),
                                    EV_NS(evX_ResourceTypeName(evGND)));

                               tr_error_handler (EVERROR, LEVELS_SUPPORT, ERR_TR,
                                                     "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
                             }
			}
			rval = EVc_MixedPinType;
		    }
		    break;
		default:
		    break;
		}
	    }
	}
    }
    return rval;
}

#ifdef PHASE_EXEC_LIB

#include <hwp.h>

boolean Levels::
Execute__vtl ()
{
StackContext stkCtx(this);                          // Push BaseSymbol ptr onto stack

   Region_Timer rt( "Levels::Execute__vtl", __FILE__, __LINE__, this );
    if ((this != NULL) && ExecPrep())
    {
	tr_check_shm_sem_c ShmSem (__FILE__, __LINE__);
	TR_DEBUG2 (GHOST, BIT_0, 0,
		   "ENTER Levels::Exec(), this = %x, %s",
		   this, to_cmd_line ());

	DoTrigger (EV_TRIG_BEFORE);
	Mcl.Execute();
	DoTrigger (EV_TRIG_AFTER);
	TR_DEBUG2 (GHOST, BIT_0, 0,
		   "EXIT  Levels::Exec(), this = %x, %s",
		   this, to_cmd_line ());

	return TRUE;	// The following change makes the Levels object always
			// returns FALSE. I added this "if statement" for
			// returning TRUE when the Levels object is defined.
			// fannie 
    }
    return boolean(0);  // Added for C++3.0 compatability as return type is
			// boolean   Neela 
}

struct evL_RegUsageType {
    int reg;
    evC_PinResourceType type;
};
static evL_RegUsageType evL_RegUsage[] = {
    { EVp_VIL,			EVc_LogicPin },
    { EVp_VIH,			EVc_LogicPin },
    { EVp_VOL,			EVc_LogicPin },
    { EVp_VOH,			EVc_LogicPin },
    { EVp_PIN_STATE,		EVc_LogicPin },
    { EVp_IOL,			EVc_LogicPin },
    { EVp_IOH,			EVc_LogicPin },
    { EVp_VREF,			EVc_LogicPin },
#if 0 || defined(VX4) || defined(VX6_TEMPNT)
    { EVp_VTERM,                EVc_LogicPin },
#endif
    { EVp_TCLO,			EVc_LogicPin },
    { EVp_TCHI,			EVc_LogicPin },
    { PESLEW ,			EVc_LogicPin },
    { EVp_VCC,			EVc_DPSPin },
    { EVp_DELAY,		EVc_NoPinResource },
    { EVp_CP_VREF_VIH,		EVc_LogicPin },
    { EVp_CP_VREF_VIL,		EVc_LogicPin },
    { EVp_CP_VIH_VREF,		EVc_LogicPin },
    { EVp_CP_VIL_VREF,		EVc_LogicPin },
    { EVp_CP_VIL_VIH,		EVc_LogicPin },
    { EVp_CP_VIH_VIL,		EVc_LogicPin },
    { EVp_VCC_SEQ,              EVc_DPSPin   },
    { EVp_SEQ_STEP,             EVc_DPSPin   },
    { EVp_STEP_DELAY,           EVc_DPSPin   },
    { EVp_SEQ_TRIG,             EVc_DPSPin   },
    { EVp_FORCE_VALUE,		EVc_NoPinResource },	// since applicable to EVc_LogicPin or EVc_AnalogPin
    { EVp_FORCE_RANGE,		EVc_NoPinResource },	// since applicable to EVc_LogicPin or EVc_AnalogPin
    { EVp_MEASURE_RANGE,	EVc_NoPinResource },	// since applicable to EVc_LogicPin or EVc_AnalogPin
    { EVp_LOW_CLAMP,		EVc_NoPinResource },	// since applicable to EVc_LogicPin or EVc_AnalogPin
    { EVp_HIGH_CLAMP,		EVc_NoPinResource },	// since applicable to EVc_LogicPin or EVc_AnalogPin
    { EVp_LOW_LIMIT,		EVc_NoPinResource },	// since applicable to EVc_LogicPin or EVc_AnalogPin
    { EVp_HIGH_LIMIT,		EVc_NoPinResource },	// since applicable to EVc_LogicPin or EVc_AnalogPin
    { EVp_REF_VALUE,		EVc_LogicPin },		// At present support only for PPMU
    { EVp_REF_RANGE,		EVc_LogicPin }		// At present support only for PPMU
};

static evC_PinResourceType evL_FindRegUsage (int reg)
{
    if ((reg < FIRST_REG) || (reg > EVp_PARAM_END))
	return evC_PinResourceType (-1);
    for (int ii = 0; ii < sizeof (evL_RegUsage) / sizeof (evL_RegUsageType); ii++)
	if (evL_RegUsage[ii].reg == reg)
	    return evL_RegUsage[ii].type;
    return EVc_NoPinResource;
}

static boolean EVl_StuffExpr (Expr *To, const Expr *Ref, const Expr *From, char oper)
{
    if ((To != NULL) && (Ref != NULL) && (From != NULL)) {
	const char *ref_name = (Ref -> NumNames () > 0) ? Ref -> GetName (0, TRUE) : NULL;
	const char *from_name = (From -> NumNames () > 0) ? From -> GetName (0, TRUE) : NULL;
	if ((ref_name != NULL) && (from_name != NULL)) {
	    char buff[1024];
	    sprintf (buff, "%s%c%s*0.5", ref_name, oper, from_name);
	    To -> Change (buff);
	    return ev_True;
	}
    }
    return ev_False;
}

static boolean EVl_VX5_StuffExpr (Expr *To, const Expr *Ref, const Expr *From, char oper)
{
    oper;  // not used
    if ((To != NULL) && (Ref != NULL) && (From != NULL)) {
	const char *from_name = (From -> NumNames () > 0) ? From -> GetName (0, TRUE) : NULL;
	if (from_name != NULL) {
	    char buff[1024];
	    sprintf (buff, "%s", from_name);
	    To -> Change (buff);
	    return ev_True;
	}
    }
    return ev_False;
}

#define EVl_VOC_POS		0
#define EVl_VOL_POS		1
#define EVl_VOH_POS		2
#define EVl_NUM_VOx		3
#define EVl_IOL_POS		0
#define EVl_IOH_POS		1
#define EVl_NUM_LOADS		2

		/* 	Voc		Vol		Voh */
static int evL_VOx[] = { EVp_PIN_STATE,	EVp_VOL,	EVp_VOH  	};

static int evL_Find_VOx (int reg)
{
    for (int ii = 0; ii < sizeof (evL_VOx) / sizeof (int); ii++)
	if (evL_VOx[ii] == reg)
	    return ii;
    return -1;
}

boolean LevelsColumn::
UpdateMcl (EV_Mcl& mcl, boolean SkipTypeCheck, boolean lCreateDummyCalMcl)
{
    boolean rval = ev_True;
    switch (ColumnType) {
	case evDigitalType:
	{
	    EVResource evr((EVResource::EVResourceTypes)ColumnType);
	    EVO_PinGroupExpr *PG = GetPinGroupExprPtr ();
	    if (PG != NULL) {
		evC_PinResourceType PType = GetResourceType (ev_True);			/* Go figure out if there is a mixture of basic types */
		EV_Pgid Pgid (PG -> GetPGID ());
		if (Pgid.Valid () && (PType != EVc_MixedPinType)) {
		    int Locs[sizeof (evL_VOx) / sizeof (int)];
		    memset (Locs, char (-1), sizeof (Locs));
		    int NumVOx = 0;
		    Expr *DelayExpr = NULL;
		    int LoadLoc[EVl_NUM_LOADS];
		    memset (LoadLoc, char (-1), sizeof (LoadLoc));
		    int NumParams = Cell.LargestDefined () + 1;
		    int ii = 0;
		    for (ii = 0; ii < NumParams; ii++) {
			Expr *ee = (Expr *) GetCell (ii);
			if (ee != NULL) {
			    int reg = (int) evr.GetResourceReg (ii);
			    evC_PinResourceType RType = evL_FindRegUsage (reg);
			    if ((RType == EVc_NoPinResource) || (RType == PType) || (SkipTypeCheck == TRUE)) {		/* If the resource type of pin matches */
				int match = evL_Find_VOx (reg);
				if (match >= 0) {
				    Locs[match] = ii;		/* record it to look at later */
				    NumVOx++;
				}
				else {
				    if ((reg == PESLEW) && (evL_CheckForHiper2 (Pgid) == FALSE)) {
					/* Slew setting was made but Hiper2 was not installed */
					/* HELP? We're not sure what to do here. A warning seems
					   right but it seems right that this Levels instance
					   should be usable on DSPC1. Since we can't look for
					   values at this stage, how do we do it? */
					rval = ev_False;
					Levels *parent = (Levels *) Parent.dref ();
					const char *parent_name = (parent != NULL) ? parent -> GetFullName () : "Unknown";
					const char *title = GetTitle ();
					const char *pin_string = GetPinGroupStr ();
					int col = (parent != NULL) ? parent -> FindLevelsColumn (this) : 0;
					char buff1[1024];
					sprintf (buff1, "Configuration error: Levels %s, Column %s (%d), Pins %s.", EV_NS (parent_name),
					EV_NS (title), col, EV_NS (pin_string));
					char buff2[1024];
					strcpy (buff2, "Some or all of the pins do not support the Slew Rate Feature.");
					tr_error_handler (ERR_ADVISORY, LEVELS_SUPPORT, ERR_TR, "ERROR_2_STR", 0, __FILE__, __LINE__, buff1, buff2);

				    }

				    else if (reg == EVp_IOL)
					LoadLoc[EVl_IOL_POS] = ii;
				    else if (reg == EVp_IOH)
					LoadLoc[EVl_IOH_POS] = ii;
				    else if (reg == EVp_DELAY)
					DelayExpr = ee;
				    else if (reg == EVp_TCLO) {
					boolean NotFound = TRUE;
					Expr *ee2 = AllocExpr(HWClampLo);
					if (ee2 != NULL) {
					    const char *ename = (ee -> NumNames() > 0) ? ee -> GetName(0, TRUE) : NULL;
					    if (ename != NULL) {
					    	char buff[4096];
						sprintf(buff, "evMinTerminationClamp(%s)", ename);
						ee2->Change(buff);
						mcl.AddHwCell (ee2, PG, reg);
						NotFound = FALSE;
					    }
					}
					if (NotFound)
					    mcl.AddHwCell (ee, PG, reg);
				    }
				    else if (reg == EVp_TCHI) {
					boolean NotFound = TRUE;
					Expr *ee2 = AllocExpr(HWClampHi);
					if (ee2 != NULL) {
					    const char *ename = (ee -> NumNames() > 0) ? ee -> GetName(0, TRUE) : NULL;
					    if (ename != NULL) {
					    	char buff[4096];
						sprintf(buff, "evMaxTerminationClamp(%s)", ename);
						ee2->Change(buff);
						mcl.AddHwCell (ee2, PG, reg);
						NotFound = FALSE;
					    }
					}
					if (NotFound)
					    mcl.AddHwCell (ee, PG, reg);
				    }

#if 0	   
				    else if ((reg == EVp_VTERM) && (ev_ts -> UserConfig.head[0].head_type != EVc_PE_CT)) {
					rval = ev_False;

					Levels *parent = (Levels *) Parent.dref ();
					const char *parent_name = (parent != NULL) ? parent -> GetFullName () : "Unknown";
					const char *title = GetTitle ();
					const char *pin_string = GetPinGroupStr ();
					int col = (parent != NULL) ? parent -> FindLevelsColumn (this) : 0;
					char buff1[1024];
					sprintf (buff1, "Configuration error: Levels %s, Column %s (%d), Pins %s.", EV_NS (parent_name),
					EV_NS (title), col, EV_NS (pin_string));
					char buff2[1024];
					strcpy (buff2, "Some or all of the pins do not support the Vterm Feature.");
					tr_error_handler (ERR_ADVISORY, LEVELS_SUPPORT, ERR_TR, "ERROR_2_STR", 0, __FILE__, __LINE__, buff1, buff2);
				   
				    }
#endif

				    else
					mcl.AddHwCell (ee, PG, reg);
				}
			    }
			}
		    }
		    /* On the DNT, we need to post proces the load currents so we can select the
		       correct load range to satisfy possibly both load settings. The PECHF hybrid
		       only supports a single range select that controls both load currents. */
		    if ((LoadLoc[EVl_IOL_POS] >= 0) || (LoadLoc[EVl_IOH_POS] >= 0)) {
			Expr *ee = AllocExpr (LoadRange);
			tr_assert (ee != NULL);
			if ((LoadLoc[EVl_IOL_POS] >= 0) && (LoadLoc[EVl_IOH_POS] >= 0)) {
			    Expr *iol_ee = (Expr *) GetCell (LoadLoc[EVl_IOL_POS]);
			    tr_assert (iol_ee != NULL);
			    Expr *ioh_ee = (Expr *) GetCell (LoadLoc[EVl_IOH_POS]);
			    tr_assert (ioh_ee != NULL);
			    const char *iol_name = (iol_ee -> NumNames () > 0) ? iol_ee -> GetName (0, TRUE) : NULL;
			    const char *ioh_name = (ioh_ee -> NumNames () > 0) ? ioh_ee -> GetName (0, TRUE) : NULL;
			    if ((iol_name != NULL) && (ioh_name != NULL)) {
				char buff1[1024];
				sprintf (buff1, "max(fabs(%s),fabs(%s))", iol_name, ioh_name);	
				ee -> Change (buff1);
#if 0 || defined (VX6_TEMPNT)

				mcl.AddHwCell (ee, PG, PEMODE);				
#else
				mcl.AddHwCell (ee, PG, PEPGLRNG);
#endif

			    }
			    mcl.AddHwCell (iol_ee, PG, EVp_IOL);
			    mcl.AddHwCell (ioh_ee, PG, EVp_IOH);
			}
			else if (LoadLoc[EVl_IOL_POS] >= 0) {
			    Expr *iol_ee = (Expr *) GetCell (LoadLoc[EVl_IOL_POS]);
			    tr_assert (iol_ee != NULL);
			    const char *iol_name = (iol_ee -> NumNames () > 0) ? iol_ee -> GetName (0, TRUE) : NULL;
			    if (iol_name != NULL) {
				char buff1[1024];
				sprintf (buff1, "fabs(%s)", iol_name);
				ee -> Change (buff1);
#if 0 || defined (VX6_TEMPNT)

				mcl.AddHwCell (ee, PG, PEMODE);	
#else

				mcl.AddHwCell (ee, PG, PEPGLRNG);
#endif

			    }
			    mcl.AddHwCell (iol_ee, PG, EVp_IOL);
			}
			else if (LoadLoc[EVl_IOH_POS] >= 0) {
			    Expr *ioh_ee = (Expr *) GetCell (LoadLoc[EVl_IOH_POS]);
			    tr_assert (ioh_ee != NULL);
			    const char *ioh_name = (ioh_ee -> NumNames () > 0) ? ioh_ee -> GetName (0, TRUE) : NULL;
			    if (ioh_name != NULL) {
				char buff1[1024];
				sprintf (buff1, "fabs(%s)", ioh_name);
				ee -> Change (buff1);
#if 0 || defined (VX6_TEMPNT)

				mcl.AddHwCell (ee, PG, PEMODE);
#else
				mcl.AddHwCell (ee, PG, PEPGLRNG);
#endif
			    }
			    mcl.AddHwCell (ioh_ee, PG, EVp_IOH);
			}
		    }
		    if (NumVOx > 0) {				/* Process Vol & Voh & Voc */
			/* If the DSPC2 or PECHF features are installed on the pins and the Voc parameter is used
			   then the Vol and Voh parameters have a different meaning and need to be processed as
			   differential compare voltages. Intermediate expressions will be generated to program the
			   hardware using both Vol and Voc for one pin and both Voh and Voc for the pair.  */
			if (Locs[EVl_VOC_POS] >= 0) {		/* user wants differential mode */
			    boolean Continue = ev_True;
			    /* First check for complete set of expressions */
			    const Expr *Arr[EVl_NUM_VOx];
			    for (ii = 0; ii < EVl_NUM_VOx; ii++) {
				Arr[ii] = (Locs[ii] >= 0) ? GetCell (Locs[ii]) : NULL;
				if (Arr[ii] == NULL) {
				    Continue = ev_False;
				    rval = ev_False;
				}
			    }
			    /* Second check for the feature on all pins if in HW mode */
			    if (Continue) {
				if (evL_CheckForHiper2 (Pgid)) {
				    int regl = (int) evr.GetResourceReg (Locs[EVl_VOL_POS]);
				    int regh = (int) evr.GetResourceReg (Locs[EVl_VOH_POS]);
				    if ((evC_VX5_TESTER) || (evC_TesterType == EVX_VX6)){      //evC_VX5_TESTER for both VX5 and VX5_EPC
				    	Expr *ee = AllocExpr (VolNonInverting);
					if (EVl_VX5_StuffExpr (ee, Arr[EVl_VOC_POS], Arr[EVl_VOL_POS], '+'))
					    mcl.AddHwCell (ee, PG, regl, EVH_DIFF_VX5_PROGRAM | EVH_DIFF_NON_INVERTING | EVH_DIFF_ENABLE);
					ee = AllocExpr (VolInverting);
					if (EVl_VX5_StuffExpr (ee, Arr[EVl_VOC_POS], Arr[EVl_VOL_POS], '-'))
					    mcl.AddHwCell (ee, PG, regl, EVH_DIFF_VX5_PROGRAM | EVH_DIFF_INVERTING);
					ee = AllocExpr (VohNonInverting);
					if (EVl_VX5_StuffExpr (ee, Arr[EVl_VOC_POS], Arr[EVl_VOH_POS], '+'))
					    mcl.AddHwCell (ee, PG, regh, EVH_DIFF_VX5_PROGRAM | EVH_DIFF_NON_INVERTING);
					ee = AllocExpr (VohInverting);
					if (EVl_VX5_StuffExpr (ee, Arr[EVl_VOC_POS], Arr[EVl_VOH_POS], '-'))
					    mcl.AddHwCell (ee, PG, regh, EVH_DIFF_VX5_PROGRAM | EVH_DIFF_INVERTING);
				    }
				    else {
					Expr *ee = AllocExpr (VolNonInverting);
					if (EVl_StuffExpr (ee, Arr[EVl_VOC_POS], Arr[EVl_VOL_POS], '+'))
					    mcl.AddHwCell (ee, PG, regl, EVH_DIFF_NON_INVERTING | EVH_DIFF_ENABLE);
					ee = AllocExpr (VolInverting);
					if (EVl_StuffExpr (ee, Arr[EVl_VOC_POS], Arr[EVl_VOL_POS], '-'))
					    mcl.AddHwCell (ee, PG, regl, EVH_DIFF_INVERTING);
					ee = AllocExpr (VohNonInverting);
					if (EVl_StuffExpr (ee, Arr[EVl_VOC_POS], Arr[EVl_VOH_POS], '+'))
					    mcl.AddHwCell (ee, PG, regh, EVH_DIFF_NON_INVERTING);
					ee = AllocExpr (VohInverting);
					if (EVl_StuffExpr (ee, Arr[EVl_VOC_POS], Arr[EVl_VOH_POS], '-'))
					    mcl.AddHwCell (ee, PG, regh, EVH_DIFF_INVERTING);
				    }
				}
				else {				/* Format warning message */
				    rval = ev_False;
				    Levels *parent = (Levels *) Parent.dref ();
				    const char *parent_name = (parent != NULL) ? parent -> GetFullName () : "Unknown";
				    const char *title = GetTitle ();
				    const char *pin_string = GetPinGroupStr ();
				    int col = (parent != NULL) ? parent -> FindLevelsColumn (this) : 0;
				    char buff1[1024];
				    sprintf (buff1, "Configuration error: Levels %s, Column %s (%d), Pins %s.", EV_NS (parent_name),
					     EV_NS (title), col, EV_NS (pin_string));
				    char buff2[1024];
				    strcpy (buff2, "Some or all of the pins do not support the Differential Compare Feature.");
				    tr_error_handler (ERR_ADVISORY, LEVELS_SUPPORT, ERR_TR, "ERROR_2_STR", 0, __FILE__, __LINE__, buff1, buff2);
				}
			    }
			    else {					/* Format warning message */
				Levels *parent = (Levels *) Parent.dref ();
				const char *parent_name = (parent != NULL) ? parent -> GetFullName () : "Unknown";
				const char *title = GetTitle ();
				const char *pin_string = GetPinGroupStr ();
				int col = (parent != NULL) ? parent -> FindLevelsColumn (this) : 0;
				char buff1[1024];
				sprintf (buff1, "Incomplete definition: Levels %s, Column %s (%d), Pins %s.", EV_NS (parent_name),
					 EV_NS (title), col, EV_NS (pin_string));
				char buff2[1024];
				strcpy (buff2, "Voc is defined but ");
				if (Arr[EVl_VOL_POS] == NULL) {
				    if (Arr[EVl_VOH_POS] == NULL)
					strcat (buff2, "Vol and Voh are not.");
				    else
					strcat (buff2, "Vol is not.");
				}
				else
				    strcat (buff2, "Voh is not.");
				tr_error_handler (ERR_ADVISORY, LEVELS_SUPPORT, ERR_TR, "ERROR_2_STR", 0, __FILE__, __LINE__, buff1, buff2);
			    }
			}
			else {		/* Just process Vol and Voh normal */
			    if (Locs[EVl_VOL_POS] >= 0) {
				int reg = (int) evr.GetResourceReg (Locs[EVl_VOL_POS]);
				Expr *ee = (Expr *) GetCell (Locs[EVl_VOL_POS]);
				if (ee != NULL)
				    mcl.AddHwCell (ee, PG, reg, EVH_DIFF_DISABLE);
			    }
			    if (Locs[EVl_VOH_POS] >= 0) {
				int reg = (int) evr.GetResourceReg (Locs[EVl_VOH_POS]);
				Expr *ee = (Expr *) GetCell (Locs[EVl_VOH_POS]);
				if (ee != NULL)
				    mcl.AddHwCell (ee, PG, reg);
			    }
			}
		    }
		    if (DelayExpr != NULL)		/* Make sure user delay is always last */
			mcl.AddHwCell (DelayExpr, PG, EVp_DELAY);
		}
		else if (PType == EVc_MixedPinType)
		    rval = ev_False;
	    }
	    break;
	}
	case evPowerType:
	case evCalibrationType:	/* At present MCL are generated for evCalibrationType (in future they may not) */
	{
	    EVResource evr((EVResource::EVResourceTypes)ColumnType);
	    EVO_PinGroupExpr *PG = GetPinGroupExprPtr ();
	    if (PG != NULL) {
		evC_PinResourceType PType = GetResourceType (ev_True);			/* Go figure out if there is a mixture of basic types */
		EV_Pgid Pgid (PG -> GetPGID ());
		if (Pgid.Valid () && (PType != EVc_MixedPinType)) {
		    Expr *DelayExpr = NULL;
		    int NumParams = Cell.LargestDefined () + 1;
		    for (int ii = 0; ii < NumParams; ii++) {
			Expr *ee = (Expr *) GetCell (ii);
			if (ee != NULL) {
			    int reg = (int) evr.GetResourceReg (ii);
			    evC_PinResourceType RType = evL_FindRegUsage (reg);
			    if ((RType == EVc_NoPinResource) || (RType == PType) || (SkipTypeCheck == TRUE)) {		/* If the resource type of pin matches */
				if (reg == EVp_DELAY)
				    DelayExpr = ee;
				else {
				    mcl.AddHwCell (ee, PG, reg);
				}
			    }
			}
		    }

		    // Make sure user delay is always last
		    // LTXun19972 - If we created a DelaySkipExpr then use it in place of 
		    // the Delay. Note that at present we onlly create the DelaySkipExpr
		    // for evPowerType. See LevelsColumn::ExecPrep() for details
		    if (DelayExpr != NULL) {
		      if (!DelaySkipExpr.IsNull())
			mcl.AddHwCell (DelaySkipExpr.dref(), PG, EVp_DELAY);
		      else
			mcl.AddHwCell (DelayExpr, PG, EVp_DELAY);

		    }
		    if ((NumParams == 0) && (ColumnType == evCalibrationType) && (lCreateDummyCalMcl == TRUE)) {
			// This is a pure hack, but thats how I could solve this problem without changing the whole design of Levels objects.
			// Create a dummy MCL. which would contain ee = NULL, PG = PG and reg = EVp_CP_VIL_VIH.
			// This is used by Automatic Calibration generation to handle cases when user might
			// have only specified PinGroup for CalibrationType LevelsColumn and no other Cells,
			// under which case AutoCal generator would generate default values for all the Pins in PG.
			mcl.AddHwCell (NULL, PG, EVp_CP_VIL_VIH);
		    }
		}
		else if (PType == EVc_MixedPinType)
		    rval = ev_False;
	    }
	    break;
	}
	case evSeqPowerType:
	{
	    EVResource evr((EVResource::EVResourceTypes)ColumnType);
	    EVO_PinGroupExpr *PG = GetPinGroupExprPtr ();
	    if (PG != NULL) {
		evC_PinResourceType PType = GetResourceType (ev_True);			/* Go figure out if there is a mixture of basic types */
		EV_Pgid Pgid (PG -> GetPGID ());
		if (Pgid.Valid () && (PType != EVc_MixedPinType)) {
                    LevelsColumn *Ptr = (LevelsColumn *) this;
		    Levels *parent = (Levels *) Ptr -> Parent.dref ();
		    const char *parent_name = (parent != NULL) ? parent -> GetFullName () : "Unknown";
		    const char *title = Ptr -> GetTitle ();
	            const char *pin_string = Ptr -> GetPinGroupStr ();
	            int col = (parent != NULL) ? parent -> FindLevelsColumn (this) : 0;
                    char buff[1024];
		    Expr *DelayExpr = NULL;
		    int NumParams = Cell.LargestDefined () + 1;
	            if (NumParams < 3) {
	                sprintf(buff, "Unable to load levels object %s to the tester. Must provide PowerSupply and StepSize for column %s (%d), Pins %s.\n",
	     	                       EV_NS (parent_name), EV_NS (title), col, EV_NS (pin_string) );
		        tr_error_handler (ERR_XSEVERE, LEVELS_SUPPORT, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
			rval = ev_False;
		    }
		    for (int ii = 0; ii < NumParams; ii++) {
			Expr *ee = (Expr *) GetCell (ii);
			if (ee != NULL) {
			    int reg = (int) evr.GetResourceReg (ii);
			    evC_PinResourceType RType = evL_FindRegUsage (reg);
			    if ((RType == EVc_NoPinResource) || (RType == PType) || (SkipTypeCheck == TRUE)) {		/* If the resource type of pin matches */
				if (reg == EVp_DELAY)
				    DelayExpr = ee;
				else {
			            double value = ee->GetValue ();
			            if (reg == EVp_VCC_SEQ) {
		                    	if ((value == TR_NO_FLOAT) || (value == BAD_FLOAT_NUMBER)) {
			      	            // ERROR - must be a valid voltage
      	                                    sprintf(buff, "Unable to load levels object %s to the tester. Invalid PowerSupply for column %s (%d), Pins %s.\n",
      			                               EV_NS (parent_name), EV_NS (title), col, EV_NS (pin_string) );
       	                                    tr_error_handler (ERR_XSEVERE, LEVELS_SUPPORT, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
					    rval = ev_False;
       				        }
       				    }
       			            if (reg == EVp_SEQ_STEP) {
       				        if ((value == TR_NO_FLOAT) || (value == BAD_FLOAT_NUMBER) || (value <= 0.0) ) {
       				            // ERROR - must be a positive step size
		                            sprintf(buff, "Unable to load levels object %s to the tester. Invalid StepSize for column %s (%d), Pins %s.\n",
			                                   EV_NS (parent_name), EV_NS (title), col, EV_NS (pin_string) );
		                            tr_error_handler (ERR_XSEVERE, LEVELS_SUPPORT, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
					    rval = ev_False;
		        	        }
				    }
			            mcl.AddHwCell (ee, PG, reg);
			        }
			    }
			} else if ((ii == 1) || (ii == 2)) {
			    // ERROR - must specify a voltage and a step
		            sprintf(buff, "Unable to load levels object %s to the tester. Invalid %s for column %s (%d), Pins %s.\n",
				    EV_NS (parent_name), (ii == 1) ? "PowerSupply" : "StepSize", EV_NS (title), col, EV_NS (pin_string) );
		            tr_error_handler (ERR_XSEVERE, LEVELS_SUPPORT, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
			    rval = ev_False;
		        }
		    }
                    mcl.AddHwCell( NULL, PG, EVp_SEQ_DUMMY );
		    if (DelayExpr != NULL)		/* Make sure user delay is always last */
			mcl.AddHwCell (DelayExpr, PG, EVp_DELAY);
		}
		else if (PType == EVc_MixedPinType)
		    rval = ev_False;
	    }
	    break;
	}
	case evDCTestType:
	{
	    static ExprType voltsExprType ("V");
	    static ExprType ampsExprType  ("A");

	    EVResource evr((EVResource::EVResourceTypes)ColumnType);
	    EVO_PinGroupExpr *PG = GetPinGroupExprPtr ();
	    if (PG != NULL) {
		evC_PinResourceType PType = GetResourceType (ev_True);			/* Go figure out if there is a mixture of basic types */
		EV_Pgid Pgid (PG -> GetPGID ());
		if (Pgid.Valid () && (PType != EVc_MixedPinType)) {
                    LevelsColumn *Ptr = (LevelsColumn *) this;
		    Levels *parent = (Levels *) Ptr -> Parent.dref ();
		    const char *parent_name = (parent != NULL) ? parent -> GetFullName () : "Unknown";
		    const char *title = Ptr -> GetTitle ();
	            const char *pin_string = Ptr -> GetPinGroupStr ();
	            int col = (parent != NULL) ? parent -> FindLevelsColumn (this) : 0;
                    char buff[1024];
		    Expr *ForceValueExpr = NULL;
		    int ForceValueUnits = 0;	// 0 - Invalid, 1 - Current, 2 Voltage
		    int MeasureRangeUnits = 0;	// 0 - Invalid, 1 - Current, 2 Voltage
		    int NumParams = Cell.LargestDefined () + 1;
	            if (NumParams < 4) {
	                sprintf(buff, "Unable to load levels object \"%s\" to the tester. Must provide both evForceValue and evMeasureRange for column \"%s\" (%d), Pins \"%s\".\n",
	     	                       EV_NS (parent_name), EV_NS (title), col, EV_NS (pin_string) );
		        tr_error_handler (EVERROR, LEVELS_SUPPORT, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
			rval = ev_False;
		    }
		    boolean lFirstMclEntry = TRUE, lNeedToProgramLowClamp = TRUE, lNeedToProgramHighClamp = TRUE;
		    for (int ii = 0; ((ii < NumParams) && (rval == ev_True)); ii++) {
			int reg = (int) evr.GetResourceReg (ii);
			int dest_reg = FIRST_REG;
			Expr *ee = (Expr *) GetCell (ii);
			if (ee != NULL) {
			    if (ee -> NeedsParse ()) {
				ee -> GetMCLValue ();	// Need to Parse () the expression for GetUnit () to work
			    }
			    evC_PinResourceType RType = evL_FindRegUsage (reg);
			    if ((RType == EVc_NoPinResource) || (RType == PType) || (SkipTypeCheck == TRUE)) {		/* If the resource type of pin matches */
				switch (reg) {
				    case EVp_FORCE_VALUE: {
					ForceValueExpr = ee;
					if (strcmp (EV_NS(ee -> GetUnit ()), ampsExprType.PrintUnit ()) == 0) {
					    ForceValueUnits = 1;
					    dest_reg = SWFORCEVALI;
					}
					else if (strcmp (ee -> GetUnit (), voltsExprType.PrintUnit ()) == 0) {
					    ForceValueUnits = 2;
					    dest_reg = SWFORCEVALV;
					}
					else {
					    // ERROR - must be a valid voltage/current
					    sprintf(buff, "Unable to load Force parameter(s) for levels object \"%s\" to the tester. Invalid evForceValue \"%s\" for column \"%s\" (%d), Pins \"%s\".\n",
						    EV_NS (parent_name), EV_NS(ee -> GetString ()), EV_NS (title), col, EV_NS (pin_string) );
					    tr_error_handler (EVERROR, LEVELS_SUPPORT, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
					    ForceValueExpr = NULL;
					    ForceValueUnits = 0;	// Invalid force units
					    rval = ev_False;
					}
				    }
				    break;
				    case EVp_FORCE_RANGE: {
					if (evL_CheckForDCREF (Pgid) == TRUE){
					    sprintf(buff, "The \"ForceRange\" field for levels object \"%s\" consisting of DCRef type pins should be blank. Column \"%s\" (%d), Pins \"%s\".\n",
						    EV_NS (parent_name), EV_NS (title), col, EV_NS (pin_string));
					    tr_error_handler (EVERROR, LEVELS_SUPPORT, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
					    rval = ev_False;
					}
					else if ((rval == TRUE) && (ForceValueUnits != 0)) {
					    if (strcmp (EV_NS(ee -> GetUnit ()), ((ForceValueUnits == 1) ? ampsExprType.PrintUnit () : voltsExprType.PrintUnit ())) != 0) {
						// ERROR - must be same unit as Force Value
						sprintf(buff, "Unable to load evForceRange \"%s\" for levels object \"%s\" to the tester. Unit for evForceValue is \"%s\". Unit for evForceRange is \"%s\". Expecting same unit for evForceValue and evForceRange, for column \"%s\" (%d), Pins \"%s\".\n",
							EV_NS (ee -> GetString ()), EV_NS (parent_name), EV_NS ((ForceValueUnits == 1) ? ampsExprType.PrintUnit () : voltsExprType.PrintUnit ()),
							EV_NS (ee -> GetUnit ()), EV_NS (title), col, EV_NS (pin_string));
						tr_error_handler (EVERROR, LEVELS_SUPPORT, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
						rval = ev_False;
					    }
					    dest_reg = ((ForceValueUnits == 1) ? SWFORCERNGI : SWFORCERNGV);
					}
				    }
				    break;
				    case EVp_MEASURE_RANGE: {
					if (strcmp (EV_NS(ee -> GetUnit ()), ampsExprType.PrintUnit ()) == 0) {
					    MeasureRangeUnits = 1;
					    dest_reg = SWMEASRNGI;
					}
					else if (strcmp (ee -> GetUnit (), voltsExprType.PrintUnit ()) == 0) {
					    MeasureRangeUnits = 2;
					    dest_reg = SWMEASRNGV;
					}
					else {
					    // ERROR - must be a valid voltage/current
					    sprintf(buff, "Unable to load Measure parameters for levels object \"%s\" to the tester. Invalid evMeasureRange \"%s\" for column \"%s\" (%d), Pins \"%s\".\n",
						    EV_NS (parent_name), EV_NS (ee -> GetString ()), EV_NS (title), col, EV_NS (pin_string) );
					    tr_error_handler (EVERROR, LEVELS_SUPPORT, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
					    MeasureRangeUnits = 0;	// Invalid measure units
					    rval = ev_False;
					}
				    }
				    break;
				    case EVp_LOW_CLAMP: {
					lNeedToProgramLowClamp = FALSE;
					if (MeasureRangeUnits != 0) {
					    if (strcmp (EV_NS(ee -> GetUnit ()), ((MeasureRangeUnits == 1) ? ampsExprType.PrintUnit () : voltsExprType.PrintUnit ())) != 0) {
						// ERROR - must be same unit as Force Value
						sprintf(buff, "Unable to load evLowClamp \"%s\" for levels object \"%s\" to the tester. Unit for evMeasureRange is \"%s\". Unit for evLowClamp is \"%s\". Expecting same unit for evMeasureRange and evLowClamp, for column \"%s\" (%d), Pins \"%s\".\n",
							EV_NS (ee -> GetString ()), EV_NS (parent_name), EV_NS ((MeasureRangeUnits == 1) ? ampsExprType.PrintUnit () : voltsExprType.PrintUnit ()),
							EV_NS (ee -> GetUnit ()), EV_NS (title), col, EV_NS (pin_string));
						tr_error_handler (EVERROR, LEVELS_SUPPORT, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
						rval = ev_False;
					    }
					    dest_reg = ((MeasureRangeUnits == 1) ? SWLOCLAMPI : SWLOCLAMPV);
					}
				    }
				    break;
				    case EVp_HIGH_CLAMP: {
					lNeedToProgramHighClamp = FALSE;
					if (MeasureRangeUnits != 0) {
					    if (strcmp (EV_NS(ee -> GetUnit ()), ((MeasureRangeUnits == 1) ? ampsExprType.PrintUnit () : voltsExprType.PrintUnit ())) != 0) {
						// ERROR - must be same unit as Force Value
						sprintf(buff, "Unable to load evHighClamp \"%s\" for levels object \"%s\" to the tester. Unit for evMeasureRange is \"%s\". Unit for evHighClamp is \"%s\". Expecting same unit for evMeasureRange and evHighClamp, for column \"%s\" (%d), Pins \"%s\".\n",
							EV_NS (ee -> GetString ()), EV_NS (parent_name), EV_NS ((MeasureRangeUnits == 1) ? ampsExprType.PrintUnit () : voltsExprType.PrintUnit ()),
							EV_NS (ee -> GetUnit ()), EV_NS (title), col, EV_NS (pin_string));
						tr_error_handler (EVERROR, LEVELS_SUPPORT, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
						rval = ev_False;
					    }
					    dest_reg = ((MeasureRangeUnits == 1) ? SWHICLAMPI : SWHICLAMPV);
					}
				    }
				    break;
				    case EVp_LOW_LIMIT: {
					if (MeasureRangeUnits != 0) {
					    if (strcmp (EV_NS(ee -> GetUnit ()), ((MeasureRangeUnits == 1) ? ampsExprType.PrintUnit () : voltsExprType.PrintUnit ())) != 0) {
						// ERROR - must be same unit as Force Value
						sprintf(buff, "Unable to load evLowLimit \"%s\" for levels object \"%s\" to the tester. Unit for evMeasureRange is \"%s\". Unit for evLowLimit is \"%s\". Expecting same unit for evMeasureRange and evLowLimit, for column \"%s\" (%d), Pins \"%s\".\n",
							EV_NS (ee -> GetString ()), EV_NS (parent_name), EV_NS ((MeasureRangeUnits == 1) ? ampsExprType.PrintUnit () : voltsExprType.PrintUnit ()),
							EV_NS (ee -> GetUnit ()), EV_NS (title), col, EV_NS (pin_string));
						tr_error_handler (EVERROR, LEVELS_SUPPORT, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
						rval = ev_False;
					    }
					    dest_reg = ((MeasureRangeUnits == 1) ? SWLOLIMITI : SWLOLIMITV);
					}
				    }
				    break;
				    case EVp_HIGH_LIMIT: {
					if (MeasureRangeUnits != 0) {
					    if (strcmp (EV_NS(ee -> GetUnit ()), ((MeasureRangeUnits == 1) ? ampsExprType.PrintUnit () : voltsExprType.PrintUnit ())) != 0) {
						// ERROR - must be same unit as Force Value
						sprintf(buff, "Unable to load evHighLimit \"%s\" for levels object \"%s\" to the tester. Unit for evMeasureRange is \"%s\". Unit for evHighLimit is \"%s\". Expecting same unit for evMeasureRange and evHighLimit, for column \"%s\" (%d), Pins \"%s\".\n",
							EV_NS (ee -> GetString ()), EV_NS (parent_name), EV_NS ((MeasureRangeUnits == 1) ? ampsExprType.PrintUnit () : voltsExprType.PrintUnit ()),
							EV_NS (ee -> GetUnit ()), EV_NS (title), col, EV_NS (pin_string));
						tr_error_handler (EVERROR, LEVELS_SUPPORT, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
						rval = ev_False;
					    }
					    dest_reg = ((MeasureRangeUnits == 1) ? SWHILIMITI : SWHILIMITV);
					}
				    }
				    break;
				    default: {
					// default it to reg obtained from resource database
					dest_reg = reg;
				    }
				    break;
				}
			    }
			} else {
			    switch (reg) {
				case EVp_FORCE_VALUE:
				    // ERROR - must specify a force voltage/current
				    sprintf(buff, "Unable to load levels object \"%s\" to the tester. Undefined evForceValue for column \"%s\" (%d), Pins \"%s\".\n",
					    EV_NS (parent_name), EV_NS (title), col, EV_NS (pin_string) );
				    tr_error_handler (EVERROR, LEVELS_SUPPORT, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
				    rval = ev_False;
				    break;
				case EVp_FORCE_RANGE: {
				    if (ForceValueExpr != NULL) {
					dest_reg = ((ForceValueUnits == 1) ? SWFORCERNGI : ((ForceValueUnits == 2) ? SWFORCERNGV : FIRST_REG));
					ee = ForceValueExpr;
				    }
				}
				break;
				case EVp_MEASURE_RANGE:
				    // ERROR - must specify a measure voltage/current range
				    sprintf(buff, "Unable to load levels object \"%s\" to the tester. Undefined evMeasureRange for column \"%s\" (%d), Pins \"%s\".\n",
					    EV_NS (parent_name), EV_NS (title), col, EV_NS (pin_string) );
				    tr_error_handler (EVERROR, LEVELS_SUPPORT, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
				    rval = ev_False;
				    break;
				case EVp_LOW_CLAMP: {
				    lNeedToProgramLowClamp = FALSE;
				    // Get the min constraint of the PinType
				    EVO_PTConstraint *PTConst = EV_CURTP -> GetConstraint (Pgid);
				    if (PTConst != NULL) {
					EVResource PT_evr (EV_PIN_TYPE);
					if (MeasureRangeUnits == 1) {
					    int PinCurrentIndex = PT_evr.GetResourceLabelIndex ("PinCurrent");
					    ee = PTConst -> GetMinConstraint (PinCurrentIndex);
					    dest_reg = SWLOCLAMPI;
					}
					else if (MeasureRangeUnits == 2) {
					    int PinVoltageIndex = PT_evr.GetResourceLabelIndex ("PinVoltage");
					    ee = PTConst -> GetMinConstraint (PinVoltageIndex);
					    dest_reg = SWLOCLAMPV;
					}
				    }
				}
				break;
				case EVp_HIGH_CLAMP: {
				    lNeedToProgramHighClamp = FALSE;
				    // Get the max constraint of the PinType
				    EVO_PTConstraint *PTConst = EV_CURTP -> GetConstraint (Pgid);
				    if (PTConst != NULL) {
					EVResource PT_evr (EV_PIN_TYPE);
					if (MeasureRangeUnits == 1) {
					    int PinCurrentIndex = PT_evr.GetResourceLabelIndex ("PinCurrent");
					    ee = PTConst -> GetMaxConstraint (PinCurrentIndex);
					    dest_reg = SWHICLAMPI;
					}
					else if (MeasureRangeUnits == 2) {
					    int PinVoltageIndex = PT_evr.GetResourceLabelIndex ("PinVoltage");
					    ee = PTConst -> GetMaxConstraint (PinVoltageIndex);
					    dest_reg = SWHICLAMPV;
					}
				    }
				}
				break;
				default:
				    break;
			    }
		        }
			if ((ee != NULL) && (dest_reg != FIRST_REG) && (rval == ev_True)) {
			    if (lFirstMclEntry == TRUE) {
				lFirstMclEntry = FALSE;
				mcl.AddHwCell (NULL, PG, SWCLRCACHE);
			    }
			    mcl.AddHwCell (ee, PG, dest_reg);
			}
		    }
		    // Check for missing EVp_LOW_CLAMP and EVp_HIGH_CLAMP
		    if ((lFirstMclEntry == FALSE) && (rval == ev_True)) {
			if ((lNeedToProgramHighClamp == TRUE) || (lNeedToProgramLowClamp == TRUE)) {
			    EVO_PTConstraint *PTConst = EV_CURTP -> GetConstraint (Pgid);
			    if (PTConst != NULL) {
				EVResource PT_evr (EV_PIN_TYPE);
				int PinCurrentIndex = PT_evr.GetResourceLabelIndex ("PinCurrent");
				int PinVoltageIndex = PT_evr.GetResourceLabelIndex ("PinVoltage");
				if (lNeedToProgramLowClamp == TRUE) {
				    // Get the min constraint of the PinType
				    if (MeasureRangeUnits == 1) {
					Expr *ee = PTConst -> GetMinConstraint (PinCurrentIndex);
					mcl.AddHwCell (ee, PG, SWLOCLAMPI);
				    }
				    else if (MeasureRangeUnits == 2) {
					Expr *ee = PTConst -> GetMinConstraint (PinVoltageIndex);
					mcl.AddHwCell (ee, PG, SWLOCLAMPV);
				    }
				}
				if (lNeedToProgramHighClamp == TRUE) {
				    // Get the max constraint of the PinType
				    if (MeasureRangeUnits == 1) {
					Expr *ee = PTConst -> GetMaxConstraint (PinCurrentIndex);
					mcl.AddHwCell (ee, PG, SWHICLAMPI);
				    }
				    else if (MeasureRangeUnits == 2) {
					Expr *ee = PTConst -> GetMaxConstraint (PinVoltageIndex);
					mcl.AddHwCell (ee, PG, SWHICLAMPV);
				    }
				}
			    }
			}
		    }
		}
		else if (PType == EVc_MixedPinType)
		    rval = ev_False;
	    }
	    break;
	}
	case evDCRefType:
	{
	    static ExprType voltsExprType ("V");
	    static ExprType ampsExprType  ("A");
	    EVResource evr((EVResource::EVResourceTypes)ColumnType);
	    EVO_PinGroupExpr *PG = GetPinGroupExprPtr ();
	    if (PG != NULL) {
		evC_PinResourceType PType = GetResourceType (ev_True);			/* Go figure out if there is a mixture of basic types */
		EV_Pgid Pgid (PG -> GetPGID ());

		// Get the resource types for the pins in the PGID - DigitalPin or AnalogPin
		// These are set in the "range" for use by the levels object interpreter
		int PinResources = 0;
		if (Pgid.Valid ()) {
		    int NumPins = 0;
		    int *Pins = Pgid.GetPinList (NumPins);
		    EV_PinResourceFlags ResourceTypes;
		    for (int ii = 0; ii < NumPins; ii++)
		        ResourceTypes |= EV_CURTP -> GetPinResourceFlags (Pins[ii]);
		    if (ResourceTypes.TestBit(evDigitalPin))
			PinResources |= EVH_PPMU_PINS;
		    if (ResourceTypes.TestBit(evAP))
			PinResources |= EVH_AP_PINS;
		}

		if (Pgid.Valid () && (PType != EVc_MixedPinType)) {
                    LevelsColumn *Ptr = (LevelsColumn *) this;
		    Levels *parent = (Levels *) Ptr -> Parent.dref ();
		    const char *parent_name = (parent != NULL) ? parent -> GetFullName () : "Unknown";
		    const char *title = Ptr -> GetTitle ();
	            const char *pin_string = Ptr -> GetPinGroupStr ();
	            int col = (parent != NULL) ? parent -> FindLevelsColumn (this) : 0;
                    char buff[1024];
		    Expr *RefValueExpr = NULL;
		    Expr *RefRangeExpr = NULL;
		    Expr *DelayExpr = NULL;
		    int RefValueUnits = 0;	// 0 - Invalid, 1 - Current, 2 Voltage
		    int NumParams = Cell.LargestDefined () + 1;
	            if (NumParams < 2) {
	                sprintf(buff, "Unable to load levels object \"%s\" to the tester. Must provide evRefValue for column \"%s\" (%d), Pins \"%s\".\n",
	     	                       EV_NS (parent_name), EV_NS (title), col, EV_NS (pin_string) );
		        tr_error_handler (EVERROR, LEVELS_SUPPORT, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
			rval = ev_False;
		    }
		    for (int ii = 0; ((ii < NumParams) && (rval == ev_True)); ii++) {
			int reg = (int) evr.GetResourceReg (ii);
			Expr *ee = (Expr *) GetCell (ii);
			if (ee != NULL) {
			    if (ee -> NeedsParse ()) {
				ee -> GetMCLValue ();	// Need to Parse () the expression for GetUnit () to work
			    }
			    evC_PinResourceType RType = evL_FindRegUsage (reg);
			    if ((RType == EVc_NoPinResource) || (RType == PType) || (SkipTypeCheck == TRUE)) {		/* If the resource type of pin matches */
				switch (reg) {
				    case EVp_REF_VALUE: {
					RefValueExpr = ee;
					if (strcmp (EV_NS(ee -> GetUnit ()), ampsExprType.PrintUnit ()) == 0) {
					    boolean lCurrentRefSupported = FALSE;
					    if (ev_ts->TesterHWConfig.tester_config.valid_baseline_for_ppmu_fi) {
						lCurrentRefSupported = TRUE;
					    }
					    if (lCurrentRefSupported == TRUE) {
						RefValueUnits = 1;
					    }
					    else {
						// ERROR - Current reference not supported on current tester.
						sprintf(buff, "Unable to load DC Reference parameter(s) for levels object \"%s\" to the tester. Invalid evRefValue \"%s\" for column \"%s\" (%d), Pins \"%s\". Unit for evRefValue is \"%s\". Only \"%s\" unit for evRefValue supported for current tester.\n",
							EV_NS (parent_name), EV_NS (ee -> GetString ()), EV_NS (title), col, EV_NS (pin_string), EV_NS (ee -> GetUnit ()), EV_NS(voltsExprType.PrintUnit ()));
						tr_error_handler (EVERROR, LEVELS_SUPPORT, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
						RefValueExpr = NULL;
						RefValueUnits = 0;	// Invalid reference units
						rval = ev_False;
					    }
					}
					else if (strcmp (ee -> GetUnit (), voltsExprType.PrintUnit ()) == 0) {
					    RefValueUnits = 2;
					}
					else {
					    // ERROR - must be a valid voltage/current
					    sprintf(buff, "Unable to load DC Reference parameter(s) for levels object \"%s\" to the tester. Invalid evRefValue \"%s\" for column \"%s\" (%d), Pins \"%s\".\n",
						    EV_NS (parent_name), EV_NS (ee -> GetString ()), EV_NS (title), col, EV_NS (pin_string) );
					    tr_error_handler (EVERROR, LEVELS_SUPPORT, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
					    RefValueExpr = NULL;
					    RefValueUnits = 0;	// Invalid reference units
					    rval = ev_False;
					}
				    }
				    break;
				    case EVp_REF_RANGE: {
					RefRangeExpr = ee;
					if (RefValueUnits != 0) {
					    if (strcmp (EV_NS(ee -> GetUnit ()), ((RefValueUnits == 1) ? ampsExprType.PrintUnit () : voltsExprType.PrintUnit ())) != 0) {
						// ERROR - must be same unit as Force Value
						sprintf(buff, "Unable to load evRefRange \"%s\" for levels object \"%s\" to the tester. Unit for evRefValue is \"%s\". Unit for evRefRange is \"%s\". Expecting same unit for evRefValue and evRefRange, for column \"%s\" (%d), Pins \"%s\".\n",
							EV_NS (ee -> GetString ()), EV_NS (parent_name), EV_NS ((RefValueUnits == 1) ? ampsExprType.PrintUnit () : voltsExprType.PrintUnit ()),
							EV_NS (ee -> GetUnit ()), EV_NS (title), col, EV_NS (pin_string));
						tr_error_handler (EVERROR, LEVELS_SUPPORT, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
						rval = ev_False;
					    }
					}
				    }
				    break;
				    case EVp_DELAY: {
					DelayExpr = ee;
				    }
				    break;
				    default:
					break;
				}
			    }
			} else {
			    switch (reg) {
				case EVp_REF_VALUE:
				    // ERROR - must specify a force voltage/current
				    sprintf(buff, "Unable to load levels object \"%s\" to the tester. Undefined evRefValue for column \"%s\" (%d), Pins \"%s\".\n",
					    EV_NS (parent_name), EV_NS (title), col, EV_NS (pin_string) );
				    tr_error_handler (EVERROR, LEVELS_SUPPORT, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
				    rval = ev_False;
				    break;
				default:
				    break;
			    }
		        }
		    }
		    // Now add entries in MCL in order
		    if (rval == ev_True) {
			// Step 1 - Define the force mode (Current or Voltage)
			if (RefValueUnits == 1) {
			    mcl.AddHwCell (NULL, PG, SWDCREFMDI, PinResources);
			}
			else if (RefValueUnits == 2) {
			    mcl.AddHwCell (NULL, PG, SWDCREFMDV, PinResources);
			}
			// Step 2 - Define the clamps
			EVO_PTConstraint *PTConst = EV_CURTP -> GetConstraint (Pgid);
			if (PTConst != NULL) {
			    EVResource PT_evr (EV_PIN_TYPE);
			    int PinVoltageIndex = PT_evr.GetResourceLabelIndex ("PinVoltage");
			    int PinCurrentIndex = PT_evr.GetResourceLabelIndex ("PinCurrent");
			    // Get the min constraint of the PinType
			    if (RefValueUnits == 1) {		// For Current RefValue, Clamp is Voltage
				Expr *ee = PTConst -> GetMinConstraint (PinVoltageIndex);
				mcl.AddHwCell (ee, PG, SWVREFCLAMPLO, PinResources);
			    }
			    else if (RefValueUnits == 2) {	// For Voltage RefValue, Clamp is Current
				Expr *ee = PTConst -> GetMinConstraint (PinCurrentIndex);
				mcl.AddHwCell (ee, PG, SWIREFCLAMPLO, PinResources);
			    }
			    // Get the max constraint of the PinType
			    if (RefValueUnits == 1) {		// For Current RefValue, Clamp is Voltage
				Expr *ee = PTConst -> GetMaxConstraint (PinVoltageIndex);
				mcl.AddHwCell (ee, PG, SWVREFCLAMPHI, PinResources);
			    }
			    else if (RefValueUnits == 2) {	// For Voltage RefValue, Clamp is Current
				Expr *ee = PTConst -> GetMaxConstraint (PinCurrentIndex);
				mcl.AddHwCell (ee, PG, SWIREFCLAMPHI, PinResources);
			    }
			}
			// Step 3 - Define the force range
			if (RefRangeExpr == NULL) {
			    RefRangeExpr = RefValueExpr;
			}
			// Use RefValue for defining RefRange
			if (RefValueUnits == 1) {
			    mcl.AddHwCell (RefRangeExpr, PG, SWIREFRNG, PinResources);
			}
			else if (RefValueUnits == 2) {
			    mcl.AddHwCell (RefRangeExpr, PG, SWVREFRNG, PinResources);
			}
			// Step 4 : Define the force value
			mcl.AddHwCell (RefValueExpr, PG, PEPPMU, PinResources);
			// Step 5 : Delay is always last (Use DelaySkipExpr is available, else use DelayExpr)
			if (DelayExpr != NULL) {
			    if (!DelaySkipExpr.IsNull())
				mcl.AddHwCell (DelaySkipExpr.dref(), PG, EVp_DELAY);
			    else
				mcl.AddHwCell (DelayExpr, PG, EVp_DELAY);
			}
		    }
		}
		else if (PType == EVc_MixedPinType)
		    rval = ev_False;
	    }
	    break; 
	}
	default:
	    break;
    }
    return rval;
}

boolean LevelsColumn::
ExecPrep ()
{
    boolean rval = ev_True;

    // LTXun19972 - if there's a Delay expression and a PowerSupply expression then
    // add this skip expression. The return value is the Delay and it will go in the
    // MCL in place of the Delay. Since it will be a dependent of PowerSupply it will
    // get put in the reduced MCL when PowerSupply is the parameter being varied in
    // an Axis object and this will result in the desired delay between axis steps 
    // (this is as per described to me by Mark Deome).
    if (GetColumnType() == evPowerType) {
      EVResource evr ((EVResource::EVResourceTypes)ColumnType);

      // I'd like to ask the Resource for these names in case they change but I don't
      // see a way to do that. So I'll have to settle for hardcoding the names and
      // using them to retrieve the index.
      static int delayIndex = evr.GetResourceLabelIndex("Delay");
      static int pwrIndex = evr.GetResourceLabelIndex("PowerSupply");
      const Expr *delayExpr = Cell[delayIndex].dref();
      const Expr *pwrExpr = Cell[pwrIndex].dref();
      if (delayExpr != NULL  &&  pwrExpr != NULL) {
	  // I don't like this but given the present limits on Expr token size (80)
	  // this is reasonable and more efficient than newing it to a calculated length.
	  char expr[1024];
	  const char *parentName = Parent->GetFullName();
	  const char *colName = GetTitleSharedString()->GetString();
	  sprintf(expr, "skip(%s.Delay.%s, %s.PowerSupply.%s)", parentName, colName,
		  parentName, colName);
	  if (DelaySkipExpr.IsNull()) {
	    const SharedString *exprName =
	      EV_CURTP -> GetSharedStringTable ().Submit (EV_LEVELS, "Delay_");
	    DelaySkipExpr = new(BASE_SHARED_SHMINFO) Expr(Parent, exprName,
							  GetTitleSharedString ());
	  }
	  DelaySkipExpr->Change(expr);
      }
      else if (!DelaySkipExpr.IsNull()) {
	// if we made this before then delete it now that its components are not valid
	delete DelaySkipExpr.dref();
	DelaySkipExpr.SetNull();
      }
    }
    else if (GetColumnType() == evDCRefType) {
	EVResource evr ((EVResource::EVResourceTypes)ColumnType);

	// I'd like to ask the Resource for these names in case they change but I don't
	// see a way to do that. So I'll have to settle for hardcoding the names and
	// using them to retrieve the index.
	boolean badDelayOrPwr = FALSE;
	static int delayIndex    = evr.GetResourceLabelIndex("Delay");
	static int refValueIndex = evr.GetResourceLabelIndex("evRefValue");
	static int refRangeIndex = evr.GetResourceLabelIndex("evRefRange");
	const Expr *delayExpr    = Cell[delayIndex].dref();
	const Expr *refValueExpr = Cell[refValueIndex].dref();
	const Expr *refRangeExpr = Cell[refRangeIndex].dref();
	if ((delayExpr != NULL) && ((refValueExpr != NULL) || (refRangeExpr != NULL))) {
	    // I don't like this but given the present limits on Expr token size (80)
	    // this is reasonable and more efficient than newing it to a calculated length.
	    char expr[1024];
	    const char *parentName = Parent->GetFullName();
	    const char *colName = GetTitleSharedString()->GetString();
	    if ((refValueExpr != NULL) && (refRangeExpr != NULL)) {
		sprintf(expr, "skip(%s.Delay.%s, %s.evRefValue.%s, %s.evRefRange.%s)", parentName, colName, parentName, colName, parentName, colName);
	    }
	    else if (refValueExpr != NULL) {
		sprintf(expr, "skip(%s.Delay.%s, %s.evRefValue.%s)", parentName, colName, parentName, colName);
	    }
	    else if (refRangeExpr != NULL) {
		sprintf(expr, "skip(%s.Delay.%s, %s.evRefRange.%s)", parentName, colName, parentName, colName);
	    }
	    if (DelaySkipExpr.IsNull()) {
		const SharedString *exprName = EV_CURTP -> GetSharedStringTable ().Submit (EV_LEVELS, "Delay_");
		DelaySkipExpr = new(BASE_SHARED_SHMINFO) Expr(Parent, exprName, GetTitleSharedString ());
	    }
	    DelaySkipExpr -> Change (expr);
	}
	else 
	    badDelayOrPwr = TRUE;

	if (badDelayOrPwr && !DelaySkipExpr.IsNull()) {
	    // if we made this before then delete it now that its components are not valid
	    delete DelaySkipExpr.dref();
	    DelaySkipExpr.SetNull();
	}
    }
    
    int NumParams = Cell.LargestDefined () + 1;
    if ((this != NULL) && (NumParams > 0)) {
	Mcl.Zap ();
	rval &= UpdateMcl (Mcl);
    }
    return rval;
}

static void
SetTrigResource( EV_Mcl  *mcl, int resource )
{

    int num_cells = mcl->NumOfCells();
    int i;

    for ( i = 0; i < num_cells; i++ ) {
        if (mcl->GetResource( i ) == EVp_SEQ_DUMMY) {
            mcl->SetResource( i, resource );
            break;
        }
    }

} 


struct column_sort_s
{
    double sequence;
    int column;

      column_sort_s( void ) : sequence( 0.0 ), column( 0 ) {};
};

extern "C"
{
static int
column_sort(const void* p1, const void* p2)
    // 
{
    column_sort_s* s1 = (column_sort_s*)p1;
    column_sort_s* s2 = (column_sort_s*)p2;
    if (s1->sequence < s2->sequence)
        return -1;
    else if (s1->sequence > s2->sequence)
        return 1;
    else
        return (s1->column - s2->column);
}
}

boolean Levels::
ExecPrep__vtl()		// This verifies that the structure of the levels mcl is
			// correct. 
{
StackContext stkCtx(this);                          // Push BaseSymbol ptr onto stack

   Region_Timer rt( "Levels::ExecPrep__vtl", __FILE__, __LINE__, this );
    if (this != NULL)	// If this object is NULL, a proper setup cannot be
			// performed. 
    {
	boolean rval	  = ev_True; 
	EVO_Status status = GetLStatus(); 
	if (status.IsChangeBitSet(EVO_Status::ChangedExprValue) |
	    status.IsChangeBitSet(EVO_Status::ChangedExpr))
	{
	    int num = Column.LargestDefined()+1;
            boolean needs_fixup = ev_False;
            double old_sequence;
            EV_MclPtr fix_mcl;
            int BlockNum = 0;
            
            // Allocate an array of column_sort_s data. Each element holds the
            // sequence number for a column and the column number. Used below
            // for the Mcl ordering.
            column_sort_s* col_sort = new column_sort_s[ num ];
            memset( col_sort, 0, sizeof( column_sort_s ) * num );
 	    int ii = 0;
	    for (ii = 0; ii < num; ii++)
			// Loop through each column and grab its mcl, checking
			// all of its cells to make sure they are in a valid
			// state.
	    {
                // Store the column number for sorting later.
                col_sort[ii].column = ii;
		if (!Column[ii].IsNull())
                {
		    if (Column[ii]->ExecPrep () == ev_False)
			rval = ev_False;
                    switch (Column[ii]->GetColumnType ()) {
			case evDigitalType:
			case evPowerType:
			case evSeqPowerType:
			case evDCTestType:
			case evDCRefType:
			{
			    // Grab the sequence for later sorting. the zeroth element
			    // in each column is the execution sequence value.
			    col_sort[ii].sequence = Column[ii]->GetCellVal(0);
			    break;
			}
			case evCalibrationType:
			{
			    // Place the evCalibrationType type Mcl to be executed last
			    // Note : They do not contain the execution sequence value.
			    //        At present MCL are generated for evCalibrationType
			    //        (in future they may not be generated)
			    col_sort[ii].sequence = TR_NO_FLOAT;
			    break;
			}
			default:
			    break;
		    }
		}
                else
                    col_sort[ii].sequence = TR_NO_FLOAT;
	    }
	    if (rval == ev_True)
	    {
		ResetChange(EVO_Status::ChangedExprValue);
		ResetChange(EVO_Status::ChangedExpr);

                // Now, reset the Mcl and add the children back in in the order
                // that the sequence cell specifies. This is done with the
                // following algorithm:
                // 
                // 1) qsort the columns. The qsort uses the following as it's
                // sorting criteria: the sequence number, and in the event that
                // the sequence numbers are the same for more than one column,
                // the column number is used (preserving the column ordering).
                //
                // 2) walk through the col_sort array and use the info there to
                // add the column's Mcl in as a child to the Levels object Mcl.
                qsort(col_sort, num, sizeof(column_sort_s), column_sort);
                Mcl.Reset(FALSE);
                for (ii = 0; ii < num; ii++)
                {
                    int col = col_sort[ii].column;
                    if (!Column[col].IsNull()) {
                        Mcl.AddChild(Column[col]->GetMcl());
                        if (Column[col]->GetColumnType() == evSeqPowerType) {
                            if (needs_fixup == ev_False) {
                                needs_fixup = ev_True;
                                old_sequence = Column[col]->GetCellVal(0);
                                fix_mcl = Column[col]->GetMcl();
                                BlockNum = ((int *)  &(Column[col])) [0];   /* This is a serious HACK */
                                fix_mcl.dref()->SetBlockNumber( BlockNum, 0, fix_mcl.dref()->NumOfCells()-1 );
                            } else {
                                if (old_sequence != Column[col]->GetCellVal(0)) {
                                    SetTrigResource( fix_mcl.dref(), EVp_SEQ_TRIG );
                                    old_sequence = Column[col]->GetCellVal(0);
                                    BlockNum = ((int *)  &(Column[col])) [0];   /* This is a serious HACK */
                                }
                                fix_mcl = Column[col]->GetMcl();
                                fix_mcl.dref()->SetBlockNumber( BlockNum, 0, fix_mcl.dref()->NumOfCells()-1 );
                            }
                        }
                    }
                }
                if (needs_fixup == ev_True) {
                    SetTrigResource( fix_mcl.dref(), EVp_SEQ_TRIG );               
                }
	    }
            if( col_sort ) delete[] col_sort;
	}
	GetLStatus ().ResetHWOutOfDate ();
	return rval;
    }
    return ev_False;
}

boolean Levels::
CadenceExecute__vtl(CadenceEngine *, WORD)
{
    return Execute();
}

/* ***************************************************************************** */

void LevelsColumn::
StuffValues (LevelsValueHolder &Values) const
{
    EV_Mcl temp;
    LevelsColumn *Ptr = (LevelsColumn *) this;
    if (Ptr -> UpdateMcl (temp, FALSE, TRUE)) {
	int ncells = temp.NumOfCells ();
	for (int ii = 0; ii < ncells; ii++) {
	    Expr *ee = temp.GetExpr (ii);
	    if (ee != NULL) {
	    	int reg = temp.GetResource (ii);
	    	int pgid = temp.GetInstanceID (ii);
		Values.Stuff (reg, pgid, *ee);
	    }
	}
    }
}

/* ***************************************************************************** */

void Levels::
StuffValues (LevelsValueHolder &Values) const
{
    Levels *Ptr = (Levels *) this;
    int ncols = Ptr -> GetNumOfColumns ();
    for (int col = 0; col < ncols; col++) {
	LevelsColumn *LVCol = Ptr -> GetColumn (col);
	if (LVCol != NULL)
	    LVCol -> StuffValues (Values);
    }
}

#endif		/* #if defined(EXEC_LIB) */

/* ***************************************************************************** */

LevelsValueHolder::
LevelsValueHolder () : Arr (NULL), Regs (NULL), NRegs (0), NChannels (0)
{
}

LevelsValueHolder::
LevelsValueHolder (const LevelsValueHolder &other) : Arr (NULL), Regs (NULL), NRegs (0), NChannels (0)
{
    if (Config (other.NChannels, other.Regs, other.NRegs)) {
	tr_assert (other.Arr != NULL);
	int len = NChannels * NRegs;
	memcpy (Arr, other.Arr, len * sizeof (tr_float_t));
    }
}

LevelsValueHolder::
~LevelsValueHolder ()
{
    Zap ();
}

LevelsValueHolder &LevelsValueHolder::
operator = (const LevelsValueHolder &other)
{
    if (Config (other.NChannels, other.Regs, other.NRegs)) {
	tr_assert (other.Arr != NULL);
	int len = NChannels * NRegs;
	memcpy (Arr, other.Arr, len * sizeof (tr_float_t));
    }
    return *this;
}

boolean LevelsValueHolder::
Config (int num_channels, int *regs, int num_regs)
{
    if ((num_channels > 0) && (regs != NULL) && (num_regs > 0)) {
    	if ((num_channels != NChannels) || (num_regs != NRegs)) {
    	    Zap ();
	    NChannels = num_channels;
	    NRegs = num_regs;
	    Regs = new int[NRegs];
	    tr_assert (Regs != NULL);
	    memcpy (Regs, regs, NRegs * sizeof (int));
	    int nlen = NChannels * NRegs;
	    Arr = new tr_float_t[nlen];
	    tr_assert (Arr != NULL);
	}
	int len = NChannels * NRegs;
	for (int ii = 0; ii < len; ii++)
	    Arr[ii] = TR_NO_FLOAT;
	return TRUE;
    }
    return FALSE;
}

void LevelsValueHolder::
Stuff (int reg, int pgid, const Expr &expr)
{
    EV_Pgid Pgid = pgid;
    if (Pgid.Valid ()) {
	ev_SiteIterator Iter (EV_CURTP -> GetLoadedSites ());
    	for (int ii = 0; ii < NRegs; ii++) {
	    if (Regs[ii] == reg) {
	        int npins = 0;
		int *pins = Pgid.GetPinList (npins);
		for (int pin = 0; pin < npins; pin++) {
		    EV_Pgid Pin = pins[pin];
		    if (Pin.Valid ()) {
			for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
			    int chan = Pin.GetTCNum (site);
			    if ((chan >= 0) && (chan < NChannels)) {
				double value = expr.GetValue (site);
				if ((value != TR_NO_FLOAT) && (value != BAD_FLOAT_NUMBER))
				    Arr[(chan * NRegs) + ii] = value;
			    }
			}
		    }
		}
	    }
	}
    }
}

const tr_float_t *LevelsValueHolder::
GetValues (int channel) const
{
    if ((Arr != NULL) && (channel >= 0) && (channel < NChannels))
	return &Arr[channel * NRegs];
    return NULL;
}

tr_float_t *LevelsValueHolder::
GetValues (int channel)
{
    if ((Arr != NULL) && (channel >= 0) && (channel < NChannels))
	return &Arr[channel * NRegs];
    return NULL;
}

void LevelsValueHolder::
Zap ()
{
    if (Regs != NULL) {
	delete Regs;
	Regs = NULL;
    }
    if (Arr != NULL) {
	delete Arr;
	Arr = NULL;
    }
    NRegs = 0;
    NChannels = 0;
}

