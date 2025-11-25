///////////////////////////////////////////////////////////////////////////////
//
//	UTLLevelsSupport - Common properties for support of the Levels and PinType
//  				   objects
//
//  Created by Todor Petrov - 11/11/2009
//
///////////////////////////////////////////////////////////////////////////////
#include "UnisonDriver.h"
#include "dev/UTLLevelsDriverSupport.h"
#include "dev/UTLDigitalSupport.h"
#include "UTL_ModelInterface.h"
#include <utl_PinML.h>

using namespace std;

extern bool LtxSoftwareUnitTest;

// This property interprets the levels columns pertaining to VIs and generates
// MCLs. One column is passed at a time. Note that there is additional interpretation upstairs
// that checks for valid units and pin types if applicable.
void VI_LEVELS_INTERPRETER::Write (const utl_IPinML &pins, 
								   const UTL_GENERIC_STRUCT &value)
{
    UTLLevelsStruct &levels_struct = (UTLLevelsStruct&)value;
    UTLLevels 		levels_object (levels_struct.LevelsObjID);
    int 			column_index = levels_struct.ColumnIndex;
    
    switch (levels_struct.Type)
    {
		// The power sequence column is handled upstairs.
		// case UTL::SEQ_POWER_COLUMN:
        // 	   break;
		case UTL::VI_COLUMN:
        {
        	// Add the MCLs for the DCREF. The upper layer faults if the units are
            // incorrect or the expression is missing so no need to check that
            // here. The range expression can be missing though.
        	UTLVIColumn column_object = levels_object.GetVIColumn (column_index);
     		UTL::Expression pin_expr = column_object.GetPins();
     		UTL::Expression expr;
            
            // Write the cells in order. 
            expr = column_object.GetClampLo();
            if (expr != UTL_VOID)
            	column_object.AddHardwareCell (HWType+UTL_MCL_BYPASS_CCTEST_VALIDATION_BIT, UTL::VI_PR_MCL_EXEC, 
                	GetHwCellDriverID(), UTL::VI_DCREF_CLAMP_LO, 
          			pin_expr, expr, 0);
            expr = column_object.GetClampHi();
            if (expr != UTL_VOID)
            	column_object.AddHardwareCell (HWType+UTL_MCL_BYPASS_CCTEST_VALIDATION_BIT, UTL::VI_PR_MCL_EXEC, 
                	GetHwCellDriverID(), UTL::VI_DCREF_CLAMP_HI, 
            		pin_expr, expr, 0);
            expr = column_object.GetMeasureRange();
            if (expr != UTL_VOID)
            	column_object.AddHardwareCell (HWType+UTL_MCL_BYPASS_CCTEST_VALIDATION_BIT, UTL::VI_PR_MCL_EXEC, 
                	GetHwCellDriverID(), UTL::VI_DCREF_MEAS_RANGE, 
            		pin_expr, expr, 0);
			expr = column_object.GetForceRange();
            if (expr != UTL_VOID)
            	column_object.AddHardwareCell (HWType+UTL_MCL_BYPASS_CCTEST_VALIDATION_BIT, UTL::VI_PR_MCL_EXEC, 
                	GetHwCellDriverID(), UTL::VI_DCREF_FORCE_RANGE, 
            		pin_expr, expr, 0);
			expr = column_object.GetForceValue();
            column_object.AddHardwareCell (HWType+UTL_MCL_BYPASS_CCTEST_VALIDATION_BIT, UTL::VI_PR_MCL_EXEC, 
                GetHwCellDriverID(), (!strcmp (expr.GetUnits(), "V")) ? 
                UTL::VI_DCREF_FORCE_V: UTL::VI_DCREF_FORCE_I, pin_expr, expr, 0);

            // No cell should be added for the delay. That is handled upstairs,
            // because the delay needs to be waited once for all mixed pins.
            break;
     	}
		default:
        	// Complain that all other types of columns are not supported here.
        	UTL_ReportError (UTL_ERR_INVALID_SETUP, 
            				 "Unsupported levels column.",
                             *(PropertyManager->GetCurrentPins()),
                             NO_SITES, 
                             "Levels object", (StringS)levels_object.GetName(),
                             "Column index", (IntS)column_index,
                             __FILE__,__LINE__);
	}
}

// Initialize the expression handle to -1 so that we create such espression 
// the first time we need it.
int VI_PIN_TYPE_INTERPRETER::DummyExpressionHandle = -1;

// This interpretter uses the UTLPinType and UTLVIPinType Support classes which are defined in
// /vobs/objects/include/dev/dev/UTL_LevelsSupport.h
//
// Power Supply Ganging:
// Power pins support Ganging. The GetMaxAbsoluteCurrent method will return either user specified current or 
// UTL_VOID if the user did not specify anything which indicated no ganging. The Physical driver is responsible 
// for computing the number of channels are needed to meet the current, processing any errors due to channel 
// alignment, processing any over current error, and verifying that the channels needed for ganging don't 
// conflict with other Adapter reference of the channels.
//
// Power Supply Range and Limit
// Power pins are expected to keep their ranges and limits intact using the Levels interface. 
// Because the range and limit is interpretted from the Constraints and because the Constraints can be RTV, 
// the range and limit need to be set via the MCL mechanism. So for Power pins, this class will need to work 
// as an Interpretter for the range and limit values.
//
// Power Supply Compensation
// Power pins also have compensation definitions from the PinType typically specified in terms of capacitance.
// Some power supplies are more dynamic and need time constants that can change during the flow due to the
// extreme of load variance on the DUT. So capacitance and the time constants are supplied as expressions
// that can be added to the PTRanges MCL is needed. If the value is constant it can be gotten by asking the
// Expression for it's value (GetFloatValue() method).
//
// NOTE THAT THIS SHOULD BE CALLED FIRST IN DERIVED CLASSES' WRITE METHOD.
//
void VI_PIN_TYPE_INTERPRETER::Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{
    const UTLPinTypeStruct &pt_struct = (const UTLPinTypeStruct &)value;

    // Initialize the constraints tracking:
    if (pt_struct.DoReset) {
        if (HWConstraintsTracking)
            ResetHWConstraintsTracking();
        return;
    }

    UTLPinType PT = pt_struct.PinTypeObjID;
    if (PT.Valid()) {
        // Find the max counts for this pin type:
        if (HWConstraintsTracking)
            FindHWCounterLimits (pins, pt_struct.PinTypeObjID);
    } // if (PT.Valid())
} // VI_PIN_TYPE_INTERPRETER::Write ()

void VI_PIN_TYPE_INTERPRETER::RegisterHWConstraints (int hw_type, int mode, 
    					 	  PINTYPE_CONSTRAINT_TYPE constraint_type, 
                         	  double min, double max, unsigned parameter)
// Adds HW constraints and grows the arrays as needed.                   
{
	if (hw_type < 0)
    {   
		UTL_ReportError(UTL_ERR_INTERNAL,
			"Constraints Tracking: Invalid hardware type.", NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;                
    }

	if (mode < 0)
    {   
		UTL_ReportError(UTL_ERR_INTERNAL,
			"Constraints Tracking: Invalid mode.", NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;                
    }
    
	// Add a parameter:
    if (ModeData.size() <= parameter)
    	ModeData.resize (parameter + 1);
    
    // Add a HW type:
    if (ModeData[parameter].size() <= hw_type)
    {
    	ModeData[parameter].resize (hw_type + 1);
    	PinTypeData.resize (hw_type + 1);
    }    

    // Add a mode:
	CONSTRAINTS_TRACKING_INFO* pinfo;
    if (ModeData[parameter][hw_type].size() <= mode)
    	ModeData[parameter][hw_type].resize (mode + 1, NULL);
        
	// Add a CONSTRAINTS_TRACKING_INFO:
    if (!ModeData[parameter][hw_type][mode])
    {
        pinfo = new CONSTRAINTS_TRACKING_INFO;
    	ModeData[parameter][hw_type][mode] = pinfo;
	}
    else
    	pinfo = ModeData[parameter][hw_type][mode];
    	
	// Add a constraint:
    if (pinfo->HWConstraints.size() <= constraint_type)
    {
    	CONSTRAINT invalid_constraint = {false, 0, 0};
    	pinfo->HWConstraints.resize (constraint_type + 1, invalid_constraint);
    }
    if (MaxConstraintType < constraint_type)
    	MaxConstraintType = constraint_type;
    
    // Save the constraint values:
    CONSTRAINT& cs_ref = pinfo->HWConstraints[constraint_type];
    cs_ref.Valid = true;
    cs_ref.Min = min;
    cs_ref.Max = max;
}

void VI_PIN_TYPE_INTERPRETER::ResetHWConstraintsTracking ()
// Erases the counter arrays. The Find* method needs to be called
// next for each pin type to recreate them.    
{
    // Erase the resource count arrays:
    vector< vector<vector<CONSTRAINTS_TRACKING_INFO*> > >::iterator 	param_iter;
    vector< vector<CONSTRAINTS_TRACKING_INFO*> >::iterator 				hw_type_iter;
    vector<CONSTRAINTS_TRACKING_INFO*>::iterator 						mode_iter;
    vector<unsigned>::iterator 											count_iter;
	CONSTRAINTS_TRACKING_INFO* pinfo;
    for (param_iter = ModeData.begin();
    	 param_iter != ModeData.end();
         param_iter++)
    	for (hw_type_iter  = (*param_iter).begin();
    	 	 hw_type_iter != (*param_iter).end(); hw_type_iter++)
    		for (mode_iter  = (*hw_type_iter).begin();
    	 	 	 mode_iter != (*hw_type_iter).end(); mode_iter++)
    			if (*mode_iter)
                	(*mode_iter)->ResourceCount.clear();

    // Erase the pin type info:
    vector< vector<PIN_TYPE_INFO*> >::iterator hw_type_iter2;
    vector<PIN_TYPE_INFO*>::iterator 		   pin_type_iter;
    for (hw_type_iter2  = PinTypeData.begin(); 
    	 hw_type_iter2 != PinTypeData.end(); hw_type_iter2++)
    {     
    	for (pin_type_iter = (*hw_type_iter2).begin(); 
    		pin_type_iter != (*hw_type_iter2).end(); pin_type_iter++)
            if (*pin_type_iter)
            	delete *pin_type_iter;
    	(*hw_type_iter2).clear();
    }    
}
                             
void VI_PIN_TYPE_INTERPRETER::FindHWCounterLimits (
	const utl_IPinML &pins, unsigned pin_type_id)
// Finds the max counts for the given pin type and reset the resource counts.    
{
	// Count the resources for each HW type, growing arrays as needed:
    for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); piter++)
    {
    	int hw_type = (*piter).GetHardwareType();

    	if (PinTypeData.size() <= hw_type)
    	{   
			UTL_ReportError(UTL_ERR_INTERNAL,
				"Constraints Tracking: Constraints not defined for this HW type.", 
                (*piter), UTL_VOID, __FILE__, __LINE__);
        	return;                
    	}

		// Update the max count:
    	if (PinTypeData[hw_type].size() <= pin_type_id)
    		PinTypeData[hw_type].resize (pin_type_id + 1, NULL);

		PIN_TYPE_INFO* pptinfo;
    	if (!PinTypeData[hw_type][pin_type_id])
    	{
        	pptinfo = new PIN_TYPE_INFO (MaxConstraintType+1);
    		PinTypeData[hw_type][pin_type_id] = pptinfo;
		}
    	else
    		pptinfo = PinTypeData[hw_type][pin_type_id];

    	pptinfo->ResourceCount++;
    }        

    // Reset the resource counts and grow the arrays as necessary:
    vector< vector<vector<CONSTRAINTS_TRACKING_INFO*> > >::iterator 	param_iter;
    vector< vector<CONSTRAINTS_TRACKING_INFO*> >::iterator 				hw_type_iter;
    vector<CONSTRAINTS_TRACKING_INFO*>::iterator 						mode_iter;
	CONSTRAINTS_TRACKING_INFO* 					 						pminfo;
    for (param_iter = ModeData.begin();
    	 param_iter != ModeData.end();
         param_iter++)
    	for (hw_type_iter  = (*param_iter).begin();
    	 	 hw_type_iter != (*param_iter).end(); hw_type_iter++)
    		for (mode_iter  = (*hw_type_iter).begin();
    	 	 	 mode_iter != (*hw_type_iter).end(); mode_iter++)
            {
            	pminfo = *mode_iter; 
    			if (pminfo)
                    if (pminfo->ResourceCount.size() <= pin_type_id)
                    	pminfo->ResourceCount.resize (pin_type_id + 1, 0);
            }           
}    
    



VI_PIN_TYPE_INTERPRETER::~VI_PIN_TYPE_INTERPRETER()
{
	// Cleanup the HW constraints tracking structures:
    vector< vector<vector<CONSTRAINTS_TRACKING_INFO*> > >::iterator 	param_iter;
    vector< vector<CONSTRAINTS_TRACKING_INFO*> >::iterator 				hw_type_iter;
    vector<CONSTRAINTS_TRACKING_INFO*>::iterator 						mode_iter;
    for (param_iter = ModeData.begin();
    	 param_iter != ModeData.end();
         param_iter++)
    	for (hw_type_iter  = (*param_iter).begin();
    	 	 hw_type_iter != (*param_iter).end(); hw_type_iter++)
    		for (mode_iter  = (*hw_type_iter).begin();
    	 	 	 mode_iter != (*hw_type_iter).end(); mode_iter++)
    			if (*mode_iter)
        			delete *mode_iter;

	// Clean up the pin type structures:
    vector< vector<PIN_TYPE_INFO*> >::iterator hw_type_iter2;
    vector<PIN_TYPE_INFO*>::iterator 		   pin_type_iter;
    for (hw_type_iter2  = PinTypeData.begin(); 
    	 hw_type_iter2 != PinTypeData.end(); hw_type_iter2++)
    	for (pin_type_iter = (*hw_type_iter2).begin(); 
    		pin_type_iter != (*hw_type_iter2).end(); pin_type_iter++)
            if (*pin_type_iter)
            	delete *pin_type_iter;
}

// This property executes MCLs created by the VI_PR_LVL_INTR property.
void VI_MCL_EXECUTIVE::Write (const utl_IPinML &pins, 
							const UTL_GENERIC_STRUCT &value)
{
    UTLMCLCallbackDataStruct &mcl_struct = (UTLMCLCallbackDataStruct &)value;
   	int num_pins = pins.GetNumPins();

	// Establish parentDriver for this call sequence.  Auto restores prior setting on exit.
    UTL_PROPERTY_MANAGER::StuffContext stuffer(PropertyManager, ParentDriver);
    
	// Need these to cache the DCRef and Pin Type values:
	static FloatM dcref_force_range	= UTL_VOID, 
				  dcref_meas_range	= UTL_VOID, 
				  dcref_clamp_min	= UTL_VOID, 
				  dcref_clamp_max	= UTL_VOID, 
                  pt_time_const 	= UTL_VOID;
	static FloatM1D cs_min, cs_max, cs_abs;
                      
    switch (mcl_struct.Id)
    {
//----------------------------------- Power Column -------------------------------------------
    	case UTL::VI_POWER_VCC:
        {
			// Get the range from the constraints. That is to keep the force range unchanged
            // to prevent power glitches.
     	    PropertyManager->GetOverallConstraints (pins, VI_PR_VFORCE_RANGE, PINTYPE_VOLTAGE, 
            	cs_min, cs_max, cs_abs);

    	    FloatM1D force_value (num_pins, mcl_struct.Value);
     	    PropertyManager->WriteProperty (UTL::VI_PR_FORCEV_SETUP, pins, 
               	UTL_VI_FORCEV_SETUP_STRUCT (UTL_VI_FORCEV_WITH_RANGE_TASK, 
                force_value, cs_abs, true));
            break;                    
        }

//----------------------------------- DCRef Column -------------------------------------------
    	case UTL::VI_DCREF_FORCE_RANGE:
        	dcref_force_range = mcl_struct.Value;
            break;
    	case UTL::VI_DCREF_MEAS_RANGE:
        	dcref_meas_range = mcl_struct.Value;
            break;
    	case UTL::VI_DCREF_CLAMP_HI:
        	dcref_clamp_max = mcl_struct.Value;
            break;
    	case UTL::VI_DCREF_CLAMP_LO:
        	dcref_clamp_min = mcl_struct.Value;
            break;
    	case UTL::VI_DCREF_FORCE_V:
        {
			// Get the force value:
    	    FloatM1D force_value (num_pins, mcl_struct.Value);

			// Get the range from the constraints if it's not specified. 
            // That is to keep the force range unchanged to prevent power glitches.
    	    FloatM1D force_range;
            if (dcref_force_range != UTL_VOID)
            {
            	force_range.Resize (num_pins);
                force_range = dcref_force_range;

	            // Clear the static value so that we know if it's missing the next time.
                dcref_force_range = UTL_VOID;
            }
            else
            {
     	    	PropertyManager->GetOverallConstraints (pins, VI_PR_VFORCE_RANGE, PINTYPE_VOLTAGE, 
            		cs_min, cs_max, force_range);
    		}
            
            // Set the force value:
	        PropertyManager->WriteProperty (VI_PR_FORCEV_SETUP, pins, 
    	    	UTL_VI_FORCEV_SETUP_STRUCT (UTL_VI_FORCEV_WITH_RANGE_TASK, 
        		force_value, force_range, true));
            
			// Set the measure range if specified:
            if (dcref_meas_range != UTL_VOID)
            {
    			FloatM1D meas_range(num_pins, dcref_meas_range);
            	PropertyManager->WriteProperty (VI_PR_MEASURE_SETUP, pins, 
	        		UTL_VI_MEASURE_SETUP_STRUCT (UTL_VI_MEASURE_IRANGE_TASK, 
	            	meas_range, true));
	
	            // Clear the static value so that we know if it's missing the next time.
                dcref_meas_range = UTL_VOID;
			}
            
			// Set the clamps if specified:
            if (dcref_clamp_max != UTL_VOID || dcref_clamp_min != UTL_VOID)
            {
    			FloatM1D clamp_max(num_pins, ((dcref_clamp_max != UTL_VOID) ? dcref_clamp_max: -dcref_clamp_min));
    			FloatM1D clamp_min(num_pins, ((dcref_clamp_min != UTL_VOID) ? dcref_clamp_min: -dcref_clamp_max));
                
    	    	PropertyManager->WriteProperty (VI_PR_FORCEV_SETUP, pins, 
        	    	UTL_VI_FORCEV_SETUP_STRUCT (UTL_VI_SET_ICLAMPS_TASK, 
            		UTL_VOID, UTL_VOID, clamp_max, clamp_min, true));

	            // Clear the static values so that we know if they are missing the next time.
	            dcref_clamp_max = UTL_VOID;
	            dcref_clamp_min = UTL_VOID;
			}
            break;                    
        }
    	case UTL::VI_DCREF_FORCE_I:
        {
			// Get the force value:
    	    FloatM1D force_value (num_pins, mcl_struct.Value);

			// Get the range from the constraints if it's not specified. 
            // That is to keep the force range unchanged to prevent power glitches.
    	    FloatM1D force_range;
            if (dcref_force_range != UTL_VOID)
            {
            	force_range.Resize (num_pins);
                force_range = dcref_force_range;

	            // Clear the static value so that we know if it's missing the next time.
                dcref_force_range = UTL_VOID;
            }
            else
            {
     	    	PropertyManager->GetOverallConstraints (pins, VI_PR_IFORCE_RANGE, PINTYPE_CURRENT, 
            		cs_min, cs_max, force_range);
    		}
            
            // Set the force value:
	        PropertyManager->WriteProperty (VI_PR_FORCEI_SETUP, pins, 
    	    	UTL_VI_FORCEI_SETUP_STRUCT (UTL_VI_FORCEI_WITH_RANGE_TASK, 
        		force_value, force_range, true));
            
			// Set the measure range if specified:
            if (dcref_meas_range != UTL_VOID)
            {
    			FloatM1D meas_range(num_pins, dcref_meas_range);
            	PropertyManager->WriteProperty (VI_PR_MEASURE_SETUP, pins, 
	        		UTL_VI_MEASURE_SETUP_STRUCT (UTL_VI_MEASURE_VRANGE_TASK, 
	            	meas_range, true));
	
	            // Clear the static value so that we know if it's missing the next time.
                dcref_meas_range = UTL_VOID;
			}
            
			// Set the clamps if specified:
            if (dcref_clamp_max != UTL_VOID || dcref_clamp_min != UTL_VOID)
            {
    			FloatM1D clamp_max(num_pins, ((dcref_clamp_max != UTL_VOID) ? dcref_clamp_max: -dcref_clamp_min));
    			FloatM1D clamp_min(num_pins, ((dcref_clamp_min != UTL_VOID) ? dcref_clamp_min: -dcref_clamp_max));
                
    	    	PropertyManager->WriteProperty (VI_PR_FORCEI_SETUP, pins, 
        	    	UTL_VI_FORCEI_SETUP_STRUCT (UTL_VI_SET_VCLAMPS_TASK, 
            		UTL_VOID, UTL_VOID, clamp_max, clamp_min, true));

	            // Clear the static values so that we know if they are missing the next time.
	            dcref_clamp_max = UTL_VOID;
	            dcref_clamp_min = UTL_VOID;
			}
            break;                    
        }
//-------------------------------- Power Pin Type -------------------------------------------------------
    	case UTL::VI_PT_RESERVED:
            break;        
    	case UTL::VI_PT_COMP:
        {
    	    FloatM1D 				cload (num_pins, mcl_struct.Value);
            VICompensationTypeM1D 	ctype (num_pins, VI_COMP_MIN_OVERSHOOT);

        	PropertyManager->WriteProperty (VI_PR_BANDWIDTHV_SETUP, pins, 
            		UTL_VI_BANDWIDTH_SETUP_STRUCT(UTL_VI_BANDWIDTHV_TASK, ctype, cload, true));

            break;        
    	}
    	case UTL::VI_PT_TIME_CONST:
        	pt_time_const = mcl_struct.Value;
            break;        
    	case UTL::VI_PT_GAIN:
        {
    	    FloatM1D gain_arr 		(num_pins, mcl_struct.Value);
    	    FloatM1D time_const_arr (num_pins, pt_time_const);
        	PropertyManager->WriteProperty (VI_PR_BANDWIDTH_FACTORS_SETUP, pins, 
            		UTL_VI_BANDWIDTH_SETUP_STRUCT(UTL_VI_BANDWIDTH_FACTORS_TASK, 
                    UTL_VOID, time_const_arr, gain_arr));
            break;        
    	}
//----------------------------------------------------------------------------------------------------
    	default:
        	// Complain that we got an MCL that we don't support (yet). The user
            // is not supposed to get this message normally.
        	UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
            				 "Unsupported levels parameter.",
                             *(PropertyManager->GetCurrentPins()),
                             NO_SITES, 
                             "Master cell ID", (IntS)mcl_struct.Id,
                             __FILE__,__LINE__);
    }
}

// This property executes the system MCLs.
// For now this is the Power Sequence.
// Note that the passed pins are not filtered, because they belong to the VI
// drivers.
void SYSTEM_MCL_EXECUTIVE::Write (const utl_IPinML &pins, 
							const UTL_GENERIC_STRUCT &value)
{
    UTLMCLCallbackDataStruct &mcl_struct = (UTLMCLCallbackDataStruct &)value;

	// Need these to cache these values:
	static FloatM pseq_step_value, 				// not optional
                  pseq_step_delay = UTL_VOID; 	// optional
    static UTL_DELAY_MANAGER *delay_man = ParentDriver->GetDelayManager();

    switch (mcl_struct.Id)
    {
//-------------------------------- Power Sequence Column ---------------------------------------
    	case VI_POWER_SEQ_STEP_VALUE:
        	pseq_step_value = mcl_struct.Value;
            break;
    	case VI_POWER_SEQ_STEP_DELAY:
        	pseq_step_delay = mcl_struct.Value;
            break;
    	case UTL::VI_POWER_SEQ_VCC:
        {
        	// Clear the power column info in case the previous sequence was
            // aborted:
            if (SequenceInProgress)
				PowerSequenceCleanup();
            
			AddPowerColumn (*(ParentDriver->GetPropertyManager()->GetCurrentPins()), 
            				mcl_struct.Value, pseq_step_value, pseq_step_delay);    

			// Clear the cache of optional values for the next time:
            pseq_step_delay = UTL_VOID;
            break;                    
    	}        
    	case UTL::VI_POWER_SEQ_TRIGGER:
        {
        	// This is the Do-It! for the power sequence
            
            // Mark it as in progress. If an error occurs before the end,
            // this will help start clean the next time.
        	SequenceInProgress = true;
            
            // Prepare the sequence - find Vstart, Vrange, scalars, etc.
			PreparePowerSequence();

            // The requirement to enforce the settling delays for DUT safety
            // reasons in case the user has disabled them with the BIF and
            // restore that setting after the power sequence.
			bool queued_delays_enable = delay_man->GetAnonymousSystemDelays();
            delay_man->EnableAnonymousSystemDelays();

            // Execute the sequence:
			POWER_COLUMN_INFO* 	pinfo;
            bool 				columns_done = false;
            double 				*pvforce, *pvstep, *pvstop, *pdummy;
            while (!columns_done)
            {
            	// Bail out if the user hits reset,
                if(tr_sp->reset_flag != EVs_RUN_MODE) break;  

            	// Will set this flag later if we find a column still ramping:
                columns_done = true;
                
    			for (int i = 0; i < PowerColumnNum; ++i)
    			{
    				// Skip this column if it's done already:
                    pinfo = PowerColumns[i];
                    if (pinfo->IsDone) continue;
                    			
                    // Will set this flag later if we find that the column is 
                    // still ramping:
                    pinfo->IsDone = true;
                                            
                    // Step up the force value and check for done:
                    if (pinfo->IsScalar)
                    {
						if (PowerColumnValueStep ( 
                        	pinfo->VforceScalar, pinfo->VstopScalar, 
                            pinfo->VstepScalar))
                        	columns_done = pinfo->IsDone = false;    
                       	
                        pinfo->Vforce = pinfo->VforceScalar; 
                    }        
                    else
    					for (SiteIter siter = ActiveSites.Begin(); 
                        	!siter.End(); ++siter) 
    					{
							// Get the pointers to the S1Ds:
        					FloatS1DRef vforce_ref = pinfo->Vforce[*siter];
    						UTL_SV_Helpers::GetPointers(vforce_ref, pvforce, pdummy);
        					FloatS1DRef vstop_ref = pinfo->Vstop[*siter];
    						UTL_SV_Helpers::GetPointers(vstop_ref, pvstop, pdummy);
        					FloatS1DRef vstep_ref = pinfo->Vstep[*siter];
    						UTL_SV_Helpers::GetPointers(vstep_ref, pvstep, pdummy);
                                
                        	for (int i = pinfo->Pins.GetNumPins(); i > 0; 
                            	--i, ++pvforce, ++pvstop, ++pvstep)
								if (PowerColumnValueStep ( 
                        			*pvforce, *pvstop, *pvstep))
                        			columns_done = pinfo->IsDone = false;    
						}
             		// Apply the next value:
    				VIPropertyManager->WriteProperty (VI_PR_FORCEV_SETUP, 
                    	pinfo->Pins, UTL_VI_FORCEV_SETUP_STRUCT (
                        	UTL_VI_FORCEV_WITH_RANGE_TASK, 
            				pinfo->Vforce, pinfo->Vrange));

                    // Wait for step delay. The wait for the 
                    // step delay will wait for the queued delays to expire first.
                    // If the user omits the step delay, don't synchronize.
                    if (pinfo->StepDelay > 0)
                    	delay_man->Wait(pinfo->StepDelay);
                    else if (pinfo->StepDelay == 0)
                    	delay_man->WaitForSystem();
             	}       
			}
			// Clean up:
			PowerSequenceCleanup();
            if (queued_delays_enable)
            	delay_man->EnableAnonymousSystemDelays();
            else    
            	delay_man->DisableAnonymousSystemDelays();

        	break;
        }
    	case UTL::VI_POWER_SEQ_DUMMY_TRIGGER:
        	// Ignore this. The code upstairs converts this to VI_POWER_SEQ_TRIGGER
            // only for the last column in the sequence.
            break;
//----------------------------------------------------------------------------------------------------
    	default:
        	// Complain that we got an MCL that we don't support (yet). The user
            // is not supposed to get this message normally.
        	UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
            				 "Unsupported system parameter.",
                             UTL_VOID,
                             NO_SITES, 
                             "Master cell ID", (IntS)mcl_struct.Id,
                             __FILE__,__LINE__);
    }
}

void SYSTEM_MCL_EXECUTIVE::AddPowerColumn (const PinML& pins, 
	const FloatM& vcc, const FloatM& step, const FloatM& step_delay)
{
	// Get a pointer to the info structure from/to the array:
	POWER_COLUMN_INFO* pinfo;
	if (PowerColumns.size() > PowerColumnNum)
    	pinfo = PowerColumns[PowerColumnNum];
    else
    {
    	pinfo = new POWER_COLUMN_INFO;
        PowerColumns.push_back (pinfo);
    }
    
    // Save the info:
    pinfo->Pins = pins;
    int num_pins = pins.GetNumPins();
   	pinfo->Vforce.Resize (num_pins, SV_CONTENT_LOSE);
   	pinfo->Vrange.Resize (num_pins, SV_CONTENT_LOSE);
   	pinfo->Vstop.Resize (num_pins, SV_CONTENT_LOSE);
   	pinfo->Vstep.Resize (num_pins, SV_CONTENT_LOSE);
    pinfo->Vstop = vcc;
    pinfo->Vstep = step;

	// Get the range from the constraints. That is to keep the force range unchanged
    // to prevent power glitches.
	UTL::Expression ptc_expr;
	static FloatM pt_vcc_min = UTL_VOID,
                  pt_vcc_max = UTL_VOID;
	if (UTLPinType::GetConstraintExpr (UTL_GetInternalPinML(pins), 
    	PINTYPE_VOLTAGE, true, ptc_expr))
    	pt_vcc_max = ptc_expr.GetFloatValue();
	if (UTLPinType::GetConstraintExpr (UTL_GetInternalPinML(pins), 
    	PINTYPE_VOLTAGE, false, ptc_expr))
    	pt_vcc_min = ptc_expr.GetFloatValue();
    if (pt_vcc_max == UTL_VOID || pt_vcc_min == UTL_VOID) 
    {   
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Cannot find VCC constraints to use for a force range in a Power Sequence column.", 
				pins, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;                
    }
    
    if (pt_vcc_max.GetDataConfig() == SV_SCALAR_S &&
    	pt_vcc_min.GetDataConfig() == SV_SCALAR_S)
    	pinfo->Vrange = (fabs(pt_vcc_max.GetScalarValue()) < 
        	fabs(pt_vcc_min.GetScalarValue())) ? pt_vcc_min : pt_vcc_max;
    else         
    	pinfo->Vrange = (MATH.Abs(pt_vcc_max) < MATH.Abs(pt_vcc_min)) ?
          	pt_vcc_min: pt_vcc_max;

	// Clear the cache for the next time:
    pt_vcc_min = UTL_VOID;
    pt_vcc_max = UTL_VOID;

    // Figure out the step delay:
    if (step_delay == UTL_VOID)
    	pinfo->StepDelay = -1.0;		// make it a value less than zero, execution will ignore it.
    else if (step_delay.GetDataConfig() == SV_SCALAR_S)
    	pinfo->StepDelay = step_delay.GetScalarValue();
    else
    {
    	// Find the max step delay of all sites.
        // It's pointless this to be multisite, but that's how we handle
        // such stuff. It's similar to the column delay for multisite values.
        bool first_site = true;
  		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
 			if (first_site)
        	{
            	pinfo->StepDelay = step_delay[*siter];
                first_site = false;
                continue;
            }
            if (pinfo->StepDelay < step_delay[*siter])
            	pinfo->StepDelay = step_delay[*siter];
        }
    }

    pinfo->IsDone = false;    
	PowerColumnNum++;    
}

void SYSTEM_MCL_EXECUTIVE::PreparePowerSequence()
// For each column, this obtains the Vstart and Vrange, determines the step
// delay, and detects if the values are scalar or not.
{
	utl_IPinML 		col_pins;
	utl_IPinMLIter	piter;

	// Process each column:
	POWER_COLUMN_INFO* pinfo;
    for (int i = 0; i < PowerColumnNum; ++i)
    {
    	pinfo = PowerColumns[i];

		// Get the start values:
    	VIPropertyManager->GetProperty (VI_PR_VFORCE, pinfo->Pins, pinfo->Vforce);

        // Find out if the value we just got from the drivers is a scalar:
        bool 	vstart_scalar 	= true;
        bool 	first_site 		= true;
        double 	vstart;
    	utl_IRFloatM1DIter	vsiter 	(pinfo->Vforce, piter);
		col_pins = UTL_GetInternalPinML(pinfo->Pins);

	    for (piter = col_pins.Begin(); !piter.End() && vstart_scalar; piter++)
		{
        	if (first_site)
            {
            	vstart = *vsiter;
                first_site = false;
                continue;
            }
            if (vstart != *vsiter)	vstart_scalar = false;
        }

        // Detect if the voltage values are scalar. We don't care about the 
        // range, but we had to make the variable scalar if we could so that the 
        // VI drivers can broadcast in case the rest of the values are scalar.
        pinfo->IsScalar = (vstart_scalar &&
        	pinfo->Vstop.GetDataConfig() == SV_SCALAR_S &&
        	pinfo->Vstep.GetDataConfig() == SV_SCALAR_S) ? true: false;

		// Initialize the scalars:
        if (pinfo->IsScalar)  
        {
			pinfo->VforceScalar = vstart;
			pinfo->VstopScalar  = pinfo->Vstop.GetScalarValue();
        	pinfo->VstepScalar  = pinfo->Vstep.GetScalarValue();
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
// DCTEST executive

FloatM1D DCTEST_EXECUTIVE::MeasurementResults;

DCTEST_EXECUTIVE::DCTEST_EXECUTIVE (
	const vector<UTL_DRIVER*>& supported_vi_drivers,
	const vector<UTL_DRIVER*>& supported_cpmu_drivers,
    const vector<UTL_DRIVER*>& supported_digital_drivers) :
	UTL_PROPERTY_STRUCT_PINML 	(UTL_DCTEST_PR_EXECUTE, UTL_PROPERTY_WRITE_ONLY),
    SupportedVIDrivers 			(supported_vi_drivers),
    SupportedCPMUDrivers 		(supported_cpmu_drivers),
    SupportedDigitalDrivers		(supported_digital_drivers)
{
	DelayMan 		= UTL_DELAY_MANAGER::GetDelayManager();
	VIPropMan 		= UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(VI_NAME);
	CPMUPropMan 	= UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(CPMU_NAME);
	DCTestPropMan 	= UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(DCTEST_NAME);
	DigitalPropMan 	= UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(DIGITAL_NAME);
}    


void DCTEST_EXECUTIVE::GetConstraints (UTL_PROPERTY_MANAGER* prop_man, 
			      					   const std::vector<UTL_DRIVER*>& drivers,
									   int property_id, 
									   const utl_IPinML& pins, 
                                       FloatM1D& cmin, FloatM1D& cmax) const
// This method obtains the constraint for a float property. We have done this
// here for performance reasons. It also does not find the max of the mins.
// Calling the PinML-based GetPropertyConstraints of the property manager is 
// also not an option for two reasons - a) can't do nested PinML-based propman
// calls, because the pin cache driver list may get reallocated and you'll get a 
// crash, and b) there may be another DCTest driver involved that
// would need to get its constraints in a different way.
// If the property is not found, the caller is responsible to preset the result
// accordingly.
{
    vector<UTL_DRIVER*>::const_iterator drv_iter;
    utl_IPinML 							ipins(pins);
    utl_HWAttr							pins_attr = pins.GetHWTypes();
	utl_HWAttr	 						intersect_attr;
	UTL_PROPERTY_FLOAT_PM1D 			*property;
    double 								fmin, fmax;
    utl_IPinMLIter 						piter;
    utl_IRWFloatM1DIter 				mniter(cmin, piter);
    utl_IRWFloatM1DIter 				mxiter(cmax, piter);
    
	// Set the current prop man pins - the lower level drivers need that:
    UTL_PROPERTY_MANAGER::StuffContext stuffer(prop_man, *(DCTestPropMan->GetCurrentPins()));

	// Loop through the HW types:
    for (drv_iter = drivers.begin(); drv_iter != drivers.end(); ++drv_iter)
    {
    	intersect_attr = pins_attr * (*drv_iter)->GetHWTypeFilter();     
    	if (intersect_attr != EmptyHWAttr)
    	{
        	// Get a pointer to the property:
			UTL_PROPERTY_FLOAT_PM1D *property = 
            	(UTL_PROPERTY_FLOAT_PM1D*)(*drv_iter)->GetProperty(property_id);
            
            // If there is no such property, just skip it - the caller should
            // ensure the constraint array is preset with something 
            // (e.g. 0). We are not doing this here in order to not wipe out
            // accumulated results from other drivers.
            if (property)
            {
        		ipins.SetFilter(intersect_attr);
                if (property->HasConstantConstraints())
                {
                    property->GetConstraints (fmin, fmax);
                    for (piter = ipins.Begin(); !piter.End(); piter++)
                    {
                    	*mniter = fmin;
                    	*mxiter = fmax;
                    }
                }       
                else
                    property->GetConstraints (ipins, cmin, cmax);
            }
        }       
    }    
}                                             

bool DCTEST_EXECUTIVE::ValidateVI (const utl_IPinML& pins,
                                   const UTL_DCTEST_EXECUTE_STRUCT& st,
                                   UTL_DCTEST_PIN_GROUP_SETUP* setup) const
{
    vector<UTL_DRIVER*>::const_iterator drv_iter;
    utl_IPinML                          ipins(pins);
    utl_HWAttr                          pins_attr = pins.GetHWTypes();
    utl_HWAttr                          intersect_attr;
    const PinML* current_pins = DCTestPropMan->GetCurrentPins();

    switch (st.Task)
    {
        case UTL_DCTEST_EXECUTE_TASK_MEASURE:
        {
            // Set the current prop man pins - the lower level drivers need that:
            UTL_PROPERTY_MANAGER::StuffContext stuffer(VIPropMan, *current_pins);

            // The <pins> we got here are filtered so that we get only the resources
            // this driver supports. However, if we pass this utl_IPinML to the property
            // manager we want to call, it won't know how to apply additional
            // (second-order) filtering to call the corresponding physical drivers each
            // with its own second-order utl_IPinML. It only does that for PinMLs,
            // not utl_IPinMLs. This is a problem everywhere one
            // driver (CPMU, DCTEST) needs to dispatch a call to a bunch of other drivers.
            // For that reason this driver needs to do the driver loop and pin
            // filtering itself.
            for (drv_iter = SupportedVIDrivers.begin(); drv_iter != SupportedVIDrivers.end(); ++drv_iter)
            {
                intersect_attr = pins_attr * (*drv_iter)->GetHWTypeFilter();
                if (intersect_attr != EmptyHWAttr)
                {
                    ipins.SetFilter(intersect_attr);
                    UTL_PROPERTY_MANAGER::StuffContext stuffer(VIPropMan, *drv_iter);

                    // Validate the measure type:
                    if (setup->MeasureType != VI_MEASURE_V &&
                        setup->MeasureType != VI_MEASURE_I)
                    {
                        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Invalid measure type.", NO_SITES, static_cast<VIMeasureTypeS>(setup->MeasureType), __FILE__, __LINE__);
                        return false;
                    }                    

                    // Validate the force:
                    if (setup->ForceType == VI_FORCE_V)
                    {
                        if (!VIPropMan->ValidateProperty (VI_PR_FORCEV_SETUP, ipins, UTL_VI_FORCEV_SETUP_STRUCT ((setup->ClampsVoid) ? UTL_VI_FORCEV_WITH_RANGE_TASK: UTL_VI_FORCEV_WITH_CLAMPS_TASK, setup->ForceValues, setup->ForceRanges, setup->ClampMaxValues, setup->ClampMinValues)))
                            return false;
                    }
                    else
                    {
                        if (setup->MeasureType == VI_MEASURE_V)
                        {
                            //1. For FIMV, the validation of UTL_VI_FORCEI_WITH_RANGE_TASK may consider the requested measure range. The measure range
                            //   should pass to the driver (local) cache first.
                            //2. To be consistent with the coding style of this file and report the error precisely, it's better to call the
                            //   Validate() and Write() separately because the overall WriteProperty() (including validation procedure) won't
                            //   return any validation result.
                            //3. It's necessary to check if the property is registered for the driver. If not, calling VIPropMan->ValidateProperty() with utl_IPinML as an argument will
                            //   cause an UTL_ReportError (for UTL_PROPERTY_TYPE_EXTERNAL) or return false directly (for UTL_PROPERTY_TYPE_INTERNAL). The way of handling non-registered property in UTLPropertyManager::ValidateGeneric() w/ utl_IPinML is totally different with other overloadeds.
                            //   It will report an error while others stay silent.
                            UTL_DRIVER *currDriver(*drv_iter);
                            UTL_PROPERTY* prPrepareMeasureVrange = (static_cast<UTL_PROPERTY*>(currDriver->GetProperty(VI_PR_PREPARE_MEASURE_VRANGE)));

                            if (prPrepareMeasureVrange) {
                                UTL_VI_PREPARE_MEASURE_VRANGE_STRUCT prepareVrangeStruct(UTL_VI_PREPARE_MEASURE_VRANGE_TASK, setup->MeasureRanges, true);
                                if (!VIPropMan->ValidateProperty (VI_PR_PREPARE_MEASURE_VRANGE, ipins, prepareVrangeStruct))
                                    return false;

                                // RAII manner ensures the restoring code must be executed even though an exception was thrown.
                                struct ValidateFlagPusher {
                                    ValidateFlagPusher() { UTL_PROPERTY_MANAGER::SetPropertyValidation (false); }
                                    ~ValidateFlagPusher() { UTL_PROPERTY_MANAGER::SetPropertyValidation (true); }
                                } localPusher;
                                VIPropMan->WriteProperty (VI_PR_PREPARE_MEASURE_VRANGE, ipins, prepareVrangeStruct);
                            }

                            // If the property is not regstered for the driver, an error may be reported, depedent on the type of the property.
                            // else {
                            //     PropertyNotFoundNoErrorInGlobalDriver(VI_PR_PREPARE_MEASURE_VRANGE, currDriver);
                            // }
                        }
                            
                        if (!VIPropMan->ValidateProperty (VI_PR_FORCEI_SETUP, ipins, UTL_VI_FORCEI_SETUP_STRUCT ((setup->ClampsVoid) ? UTL_VI_FORCEI_WITH_RANGE_TASK: UTL_VI_FORCEI_WITH_CLAMPS_TASK, setup->ForceValues, setup->ForceRanges, setup->ClampMaxValues, setup->ClampMinValues)))
                            return false;
                    }

                    // Validate the inter-sample delay if it's not UTL_VOID:
                    if (st.MeasureDelay.Valid())
                        if (!VIPropMan->ValidateProperty (VI_PR_MEASURE_SETUP, ipins, UTL_VI_MEASURE_SETUP_STRUCT (UTL_VI_MEASURE_DELAY_TASK, UTL_VOID, UTL_VOID, UTL_VOID,  UTL_VOID, st.MeasureDelay)))
                            return false;

                    // Validate the number of samples:
                    if (!VIPropMan->ValidateProperty (VI_PR_MEASURE_SETUP, ipins, UTL_VI_MEASURE_SETUP_STRUCT (UTL_VI_MEASURE_SAMPLES_TASK, st.Average)))
                        return false;

                                        // Note that we are not combining this IF with the upper one,
                    // because there may be some order dependencies in the VI
                    // drivers and we should do this in the right execution order.
                    // We cannot validate the measure range here, because the
                    // validation may depend on the force range in FVMV and FIMI
                    // mode and we have to postpone this validation intil the
                    // force range is set.
                    if (setup->MeasureType == VI_MEASURE_V)
                    {
                        // Validate the measure:
                        if (!VIPropMan->ValidateProperty (VI_PR_MEASURE_SETUP, ipins, UTL_VI_MEASURE_SETUP_STRUCT (UTL_VI_MEASURE_VAVERAGE_TASK)))
                            return false;
                    }
                    else
                    {
                        // Validate the measure:
                        if (!VIPropMan->ValidateProperty (VI_PR_MEASURE_SETUP, ipins, UTL_VI_MEASURE_SETUP_STRUCT (UTL_VI_MEASURE_IAVERAGE_TASK)))
                            return false;
                    }
                }
            }

            // Validate the connect sequence:
            if (st.Sequence != VI_NO_BREAK &&
                st.Sequence != VI_MAKE_BEFORE_BREAK &&
                st.Sequence != VI_BREAK_BEFORE_MAKE)
            {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
                                 "Invalid connect sequence.",
                                 NO_SITES, st.Sequence,
                                 __FILE__, __LINE__);
                return false;
            }

            // Check the sequence parameter. We are not allowed to sequence on VI pins.
            if (st.Sequence != VI_NO_BREAK)
            {
                utl_HWAttr hwAttr = utl_HWAttr::MaxType();
                for (drv_iter = SupportedDigitalDrivers.begin(); drv_iter != SupportedDigitalDrivers.end(); ++drv_iter)

                // Skip this check if the pin types list is not valid - that
                // happens in EUT.
                {
                    hwAttr += (*drv_iter)->GetHWTypeFilter();
                }
                intersect_attr = pins_attr * hwAttr;

                if (intersect_attr < pins_attr)
                {
                                UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
                                                 "The VI_MAKE_BEFORE_BREAK and VI_BREAK_BEFORE_MAKE choices are allowed only on pins of the digital pin type.",
                                                 *current_pins,
                                                 NO_SITES, UTL_VOID,
                                                 __FILE__, __LINE__);
                                return false;
                }
            }

            // Validate the measure method:
            if (st.MeasureMethod != MEASURE_PARALLEL && st.MeasureMethod != MEASURE_SERIAL)
            {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Invalid measure method.", NO_SITES, st.MeasureMethod, __FILE__, __LINE__);
                return false;
            }

            // Validate the optimization method:
            if (st.OptimizationMethod != OPTIMIZE_FOR_SPEED &&
                st.OptimizationMethod != OPTIMIZE_FOR_ACCURACY)
            {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
                                 "Invalid optimization method.",
                                 NO_SITES, st.OptimizationMethod,
                                 __FILE__, __LINE__);
                return false;
            }

            return true;
        }
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Unsupported API (DCTEST_EXECUTE)",
                            NO_SITES,
                            UTL_VOID,
                            __FILE__, __LINE__);
    }
    return false;
}


VI_FORCE_MEASURE_TYPE DCTEST_EXECUTIVE::GetForceMeasureType (
	VI_FORCE_TYPE ftype, VI_MEASURE_TYPE mtype) const
{
	if (ftype == VI_FORCE_V)
    	return (mtype == VI_MEASURE_I) ? VI_FORCE_V_MEASURE_I :
        	VI_FORCE_V_MEASURE_V;
    return (mtype == VI_MEASURE_V) ? VI_FORCE_I_MEASURE_V :
        VI_FORCE_I_MEASURE_I;
}    


bool DCTEST_EXECUTIVE::ValidateCPMU (const utl_IPinML& pins, 
							         const UTL_DCTEST_EXECUTE_STRUCT& st, 
    					     	     UTL_DCTEST_PIN_GROUP_SETUP* setup) const
{
    vector<UTL_DRIVER*>::const_iterator drv_iter;
    utl_IPinML 							ipins(pins);
    utl_HWAttr							pins_attr = pins.GetHWTypes();
	utl_HWAttr	 						intersect_attr;
    int 								num_pins = pins.GetNumPins();
    const PinML* current_pins = DCTestPropMan->GetCurrentPins();

	switch (st.Task)
	{
		case UTL_DCTEST_EXECUTE_TASK_MEASURE:
        {
            // Validate the measure method:
			if (st.MeasureMethod != MEASURE_PARALLEL && st.MeasureMethod != MEASURE_SERIAL)
            {
	  			UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
								"Invalid measure method.", 
								NO_SITES, st.MeasureMethod,
	   							__FILE__, __LINE__);
                return false;               
            }
            
            // Validate the connect sequence:
			if (st.Sequence != VI_NO_BREAK && 
            	st.Sequence != VI_MAKE_BEFORE_BREAK && 
                st.Sequence != VI_BREAK_BEFORE_MAKE)
            {
	  			UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
								"Invalid connect sequence.", 
								NO_SITES, st.Sequence,
	   							__FILE__, __LINE__);
                return false;               
            }

            // Validate the optimization method:
			if (st.OptimizationMethod != OPTIMIZE_FOR_SPEED && 
            	st.OptimizationMethod != OPTIMIZE_FOR_ACCURACY)
            {
	  			UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
								"Invalid optimization method.", 
								NO_SITES, st.OptimizationMethod,
	   							__FILE__, __LINE__);
                return false;               
            }

			// Set the current prop man pins - the lower level drivers need that:
		    UTL_PROPERTY_MANAGER::StuffContext stuffer(CPMUPropMan, *current_pins);
                
			// The <pins> we got here are filtered so that we get only the resources
            // this driver supports. However, if we pass this utl_IPinML to the property
            // manager we want to call, it won't know how to apply additional 
            // (second-order) filtering to call the corresponding physical drivers each
            // with its own second-order utl_IPinML. It only does that for PinMLs,
            // not utl_IPinMLs. This is a problem everywhere one
            // driver (CPMU, DCTEST) needs to dispatch a call to a bunch of other drivers.
            // For that reason this driver needs to do the driver loop and pin 
            // filtering itself.
            
            for (drv_iter = SupportedCPMUDrivers.begin();
            	 drv_iter != SupportedCPMUDrivers.end(); ++drv_iter)
    		{
    			intersect_attr = pins_attr * (*drv_iter)->GetHWTypeFilter();     
    			if (intersect_attr != EmptyHWAttr)
            	{
 	       			ipins.SetFilter(intersect_attr);
				    UTL_PROPERTY_MANAGER::StuffContext stuffer(CPMUPropMan, *drv_iter);

                	if (!CPMUPropMan->ValidateProperty (CPMU_PR_MEASURE_SETUP, ipins, 
                        UTL_CPMU_MEASURE_SETUP_STRUCT ((setup->ClampsVoid) ? 
                        UTL_CPMU_MEASURE_START_WITHOUT_CLAMPS_TASK: UTL_CPMU_MEASURE_START_TASK, 
                        GetForceMeasureType (setup->ForceType, setup->MeasureType),
                        st.MeasureMethod, setup->ForceValues, 
                        setup->ClampMaxValues, setup->ClampMinValues, 
                        st.Sequence, st.SettlingDelay, setup->MeasureRanges,
                        VI_MEASURE_AVERAGE, st.Average, st.MeasureDelay))) 
                        return false; 
                }        
            }
			return true;
        }    
		default:
	  		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported API (DCTEST_EXECUTE)", 
				NO_SITES,
				UTL_VOID,
	   			__FILE__, __LINE__);
	}
	return false; 
}


bool DCTEST_EXECUTIVE::ValidateVI (int hw_type, int pin_index, 
								   const UTL_DCTEST_EXECUTE_STRUCT& st,
    					   		   UTL_DCTEST_PIN_GROUP_SETUP* setup) const
{
	// Set the current prop man pins - the lower level drivers need that:
    UTL_PROPERTY_MANAGER::StuffContext stuffer(VIPropMan, *(DCTestPropMan->GetCurrentPins()));
                
    vector<UTL_DRIVER*>::const_iterator drv_iter;
	switch (st.Task)
	{
		case UTL_DCTEST_EXECUTE_TASK_MEASURE:                
            for (drv_iter = SupportedVIDrivers.begin();
            	 drv_iter != SupportedVIDrivers.end(); ++drv_iter)
		    	if ((*drv_iter)->GetHWTypeFilter().Contains(hw_type))
            	{
				    UTL_PROPERTY_MANAGER::StuffContext stuffer(VIPropMan, *drv_iter);

                    // We will get a pointer to the setup property of the current driver
                    // in this variable:
					UTL_PROPERTY_STRUCT_PINML *psetup_property;
                    
                    // Validate the force:
                    if (setup->ForceType == VI_FORCE_V)
                    {
						// Get a pointer to the force setup property:
                    	psetup_property = (UTL_PROPERTY_STRUCT_PINML *)
                        	(VIPropMan->GetPropertyInstance(VI_PR_FORCEV_SETUP));

						// Call the property:                    
                    	if (!psetup_property->Validate (hw_type, pin_index, 
                        	UTL_VI_FORCEV_SETUP_STRUCT ((setup->ClampsVoid) ? 
                            	UTL_VI_FORCEV_WITH_RANGE_TASK: UTL_VI_FORCEV_WITH_CLAMPS_TASK, 
                            	setup->ForceValues, setup->ForceRanges, 
                                setup->ClampMaxValues, setup->ClampMinValues))) return false;
                    }            
                    else
                    {
						// Get a pointer to the force setup property:
                    	psetup_property = (UTL_PROPERTY_STRUCT_PINML *)
                        	(VIPropMan->GetPropertyInstance(VI_PR_FORCEI_SETUP));

						// Call the property:                    
                    	if (!psetup_property->Validate (hw_type, pin_index, 
                        	UTL_VI_FORCEI_SETUP_STRUCT ((setup->ClampsVoid) ? 
                            	UTL_VI_FORCEI_WITH_RANGE_TASK: UTL_VI_FORCEI_WITH_CLAMPS_TASK, 
                            	setup->ForceValues, setup->ForceRanges, 
                                setup->ClampMaxValues, setup->ClampMinValues))) return false;
					}

					// Get a pointer to the measure setup property:            
                    psetup_property = (UTL_PROPERTY_STRUCT_PINML *)
                        (VIPropMan->GetPropertyInstance(VI_PR_MEASURE_SETUP));

					// Validate the inter-sample delay if it's not UTL_VOID:
                    if (st.MeasureDelay.Valid())
                    	if (!psetup_property->Validate (hw_type, pin_index, 
							UTL_VI_MEASURE_SETUP_STRUCT (UTL_VI_MEASURE_DELAY_TASK, 
                        		UTL_VOID, UTL_VOID, UTL_VOID,  UTL_VOID, st.MeasureDelay))) return false;

					// Validate the number of samples:
                    if (!psetup_property->Validate (hw_type, pin_index, 
						UTL_VI_MEASURE_SETUP_STRUCT (UTL_VI_MEASURE_SAMPLES_TASK, 
                        	st.Average))) return false;

					// Note that we are not combining this IF with the upper one,
                    // because there may be some order dependencies in the VI
                    // drivers and we should do this in the right execution order.
                    if (setup->MeasureType == VI_MEASURE_V)
                    {
						// Validate the measure range:
                    	if (!psetup_property->Validate (hw_type, pin_index, 
							UTL_VI_MEASURE_SETUP_STRUCT (UTL_VI_MEASURE_VRANGE_TASK, 
                            setup->MeasureRanges))) return false;

                        // Validate the measure:
	                    if (!psetup_property->Validate (hw_type, pin_index, 
							UTL_VI_MEASURE_SETUP_STRUCT (UTL_VI_MEASURE_VAVERAGE_TASK))) 
                            return false;
					}                    
                    else
                    {
						// Validate the measure range:
	                    if (!psetup_property->Validate (hw_type, pin_index, 
							UTL_VI_MEASURE_SETUP_STRUCT (UTL_VI_MEASURE_IRANGE_TASK, 
                            setup->MeasureRanges))) return false;

                        // Validate the measure:
	                    if (!psetup_property->Validate (hw_type, pin_index, 
							UTL_VI_MEASURE_SETUP_STRUCT (UTL_VI_MEASURE_IAVERAGE_TASK))) 
                            return false;
					}                    
				}
                    
            // Validate the measure method:
			if (st.MeasureMethod != MEASURE_PARALLEL && st.MeasureMethod != MEASURE_SERIAL)
            {
	  			UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
								"Invalid measure method.", 
								NO_SITES, st.MeasureMethod,
	   							__FILE__, __LINE__);
                return false;               
            }

            // Validate the connect sequence:
			if (st.Sequence != VI_NO_BREAK && 
            	st.Sequence != VI_MAKE_BEFORE_BREAK && 
                st.Sequence != VI_BREAK_BEFORE_MAKE)
            {
	  			UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
								"Invalid connect sequence.", 
								NO_SITES, st.Sequence,
	   							__FILE__, __LINE__);
                return false;               
            }

            // Validate the optimization method:
			if (st.OptimizationMethod != OPTIMIZE_FOR_SPEED && 
            	st.OptimizationMethod != OPTIMIZE_FOR_ACCURACY)
            {
	  			UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
								"Invalid optimization method.", 
								NO_SITES, st.OptimizationMethod,
	   							__FILE__, __LINE__);
                return false;               
            }
			return true;
		default:
	  		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported API (DCTEST_EXECUTE)", 
				NO_SITES,
				UTL_VOID,
	   			__FILE__, __LINE__);
	}
	return false; 
}


bool DCTEST_EXECUTIVE::ValidateCPMU (int hw_type, int pin_index, 
								     const UTL_DCTEST_EXECUTE_STRUCT& st,
    					   		     UTL_DCTEST_PIN_GROUP_SETUP* setup) const
{
	switch (st.Task)
	{
		case UTL_DCTEST_EXECUTE_TASK_MEASURE:                
        {
            // Validate the measure method:
			if (st.MeasureMethod != MEASURE_PARALLEL && st.MeasureMethod != MEASURE_SERIAL)
            {
	  			UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
								"Invalid measure method.", 
								NO_SITES, st.MeasureMethod,
	   							__FILE__, __LINE__);
                return false;               
            }

            // Validate the connect sequence:
			if (st.Sequence != VI_NO_BREAK && 
            	st.Sequence != VI_MAKE_BEFORE_BREAK && 
                st.Sequence != VI_BREAK_BEFORE_MAKE)
            {
	  			UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
								"Invalid connect sequence.", 
								NO_SITES, st.Sequence,
	   							__FILE__, __LINE__);
                return false;               
            }

            // Validate the optimization method:
			if (st.OptimizationMethod != OPTIMIZE_FOR_SPEED && 
                st.OptimizationMethod != OPTIMIZE_FOR_ACCURACY)
            {
	  		    UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
			                    "Invalid optimization method.", 
			                    NO_SITES, st.OptimizationMethod,
	   		                    __FILE__, __LINE__);
                return false;               
            }

		    vector<UTL_DRIVER*>::const_iterator drv_iter;
			
            // Set the current prop man pins - the lower level drivers need that:
		    UTL_PROPERTY_MANAGER::StuffContext stuffer(CPMUPropMan, *DCTestPropMan->GetCurrentPins());
                
            for (drv_iter = SupportedCPMUDrivers.begin();
            	 drv_iter != SupportedCPMUDrivers.end(); ++drv_iter)
		    	if ((*drv_iter)->GetHWTypeFilter().Contains(hw_type))
            	{
				    UTL_PROPERTY_MANAGER::StuffContext stuffer(CPMUPropMan, *drv_iter);

					// Get a pointer to the setup property:
					UTL_PROPERTY_STRUCT_PINML *psetup_property =
                    	(UTL_PROPERTY_STRUCT_PINML *)
                        (CPMUPropMan->GetPropertyInstance(CPMU_PR_MEASURE_SETUP));
                    
                	if (!psetup_property->Validate (hw_type, pin_index, 
                        UTL_CPMU_MEASURE_SETUP_STRUCT ((setup->ClampsVoid) ? 
                        UTL_CPMU_MEASURE_START_WITHOUT_CLAMPS_TASK: UTL_CPMU_MEASURE_START_TASK, 
                        GetForceMeasureType (setup->ForceType, setup->MeasureType),
                        st.MeasureMethod, setup->ForceValues, 
                        setup->ClampMaxValues, setup->ClampMinValues, 
                        st.Sequence, st.SettlingDelay, setup->MeasureRanges,
                        VI_MEASURE_AVERAGE, st.Average, st.MeasureDelay))) 
                        return false; 
                 }       
			return true;
        }    
		default:
	  		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported API (DCTEST_EXECUTE)", 
				NO_SITES,
				UTL_VOID,
	   			__FILE__, __LINE__);
	}
	return false; 
}


void DCTEST_EXECUTIVE::MeasureVIParallel (utl_IPinML pins, 
										  const UTL_DCTEST_EXECUTE_STRUCT& st,
                                          UTL_DCTEST_PIN_GROUP_SETUP* setup) 
{
	// The <pins> we got here are filtered so that we get only the resources
    // this driver supports. However, if we pass this utl_IPinML to the property
    // manager we want to call, it won't know how to apply additional 
    // (second-order) filtering to call the corresponding physical drivers each
    // with its own second-order utl_IPinML. It only does that for PinMLs,
    // not utl_IPinMLs. This is a problem everywhere one
    // driver (CPMU, DCTEST) needs to dispatch a call to a bunch of other drivers.
    // For that reason this driver needs to do the driver loop and pin 
    // filtering itself.
    vector<UTL_DRIVER*>::const_iterator drv_iter;
    utl_HWAttr							pins_attr = pins.GetHWTypes();
	utl_HWAttr	 						intersect_attr;
	int									num_pins = pins.GetNumPins();    

	// Set the current prop man pins - the lower level drivers need that:
    const PinML* current_pins = DCTestPropMan->GetCurrentPins();
    UTL_PROPERTY_MANAGER::StuffContext stuffer(VIPropMan, *current_pins);
    UTL_PROPERTY_MANAGER::StuffContext stuffer2(DigitalPropMan, *current_pins);

	// Communicate the setup block to the current Shmoo if any:
	{ SetupContext cxt;

	// Do the setup:
    for (drv_iter = SupportedVIDrivers.begin();
    	 drv_iter != SupportedVIDrivers.end(); ++drv_iter)
    {
    	intersect_attr = pins_attr * (*drv_iter)->GetHWTypeFilter();     
    	if (intersect_attr != EmptyHWAttr)
    	{
			// Set the pin filter and the current driver: 
        	pins.SetFilter(intersect_attr);
		    UTL_PROPERTY_MANAGER::StuffContext stuffer(VIPropMan, *drv_iter);
                
    		if (setup->ForceType == VI_FORCE_V)
        		VIPropMan->WriteProperty (VI_PR_FORCEV_SETUP, pins, 
                	UTL_VI_FORCEV_SETUP_STRUCT ((setup->ClampsVoid) ? 
                        UTL_VI_FORCEV_WITH_RANGE_TASK: UTL_VI_FORCEV_WITH_CLAMPS_TASK, 
                    	setup->ForceValues, setup->ForceRanges, 
                        setup->ClampMaxValues, setup->ClampMinValues));
    		else
        		VIPropMan->WriteProperty (VI_PR_FORCEI_SETUP, pins, 
                	UTL_VI_FORCEI_SETUP_STRUCT ((setup->ClampsVoid) ? 
                        UTL_VI_FORCEI_WITH_RANGE_TASK: UTL_VI_FORCEI_WITH_CLAMPS_TASK, 
                    	setup->ForceValues, setup->ForceRanges, 
                        setup->ClampMaxValues, setup->ClampMinValues));

			// Set the measure range. We have to temporary enable the 
            // validation, since we could not validate the measure range 
            // before the force range was set.
    		UTL_PROPERTY_MANAGER::SetPropertyValidation (true);
			VIPropMan->WriteProperty (VI_PR_MEASURE_SETUP, pins,
				UTL_VI_MEASURE_SETUP_STRUCT (
                (setup->MeasureType == VI_MEASURE_V) ?
                UTL_VI_MEASURE_VRANGE_TASK: UTL_VI_MEASURE_IRANGE_TASK, 
                setup->MeasureRanges));
  			UTL_PROPERTY_MANAGER::SetPropertyValidation (false);

			// Set the inter-sample delay:
			VIPropMan->WriteProperty (VI_PR_MEASURE_SETUP, pins,
				UTL_VI_MEASURE_SETUP_STRUCT (UTL_VI_MEASURE_DELAY_TASK, 
                	UTL_VOID, UTL_VOID, UTL_VOID,  UTL_VOID, setup->MeasureDelays));  

			// Set the number of samples:
			VIPropMan->WriteProperty (VI_PR_MEASURE_SETUP, pins,
				UTL_VI_MEASURE_SETUP_STRUCT (UTL_VI_MEASURE_SAMPLES_TASK, 
                	st.Average));
    	}
    }   

    // Do the connect prologue for digital pins:
    if (setup->Sequence == VI_MAKE_BEFORE_BREAK)
    {
    	// Connect the PPMU:
    	for (drv_iter = SupportedVIDrivers.begin();
    	 	drv_iter != SupportedVIDrivers.end(); ++drv_iter)
    	{
    		intersect_attr = pins_attr * (*drv_iter)->GetHWTypeFilter();     
    		if (intersect_attr != EmptyHWAttr)
            {
        		pins.SetFilter(intersect_attr);
			    UTL_PROPERTY_MANAGER::StuffContext stuffer(VIPropMan, *drv_iter);

    			VIConnectPathM1D path (num_pins, VI_TO_DUT);
    			VIConnectModeM1D mode (num_pins, VI_MODE_LOCAL);
    			VIPropMan->WriteProperty(VI_PR_CONNECT_SETUP, pins, 
                	UTL_VI_CONNECT_STRUCT (UTL_VI_CONNECT_TASK, path, mode, UTL_VOID));
            }
		}
        
        // Wait for the queued delays        
		DelayMan->WaitForSystem();

    	// Disconnect the digital:
    	for (drv_iter = SupportedDigitalDrivers.begin();
    	 	drv_iter != SupportedDigitalDrivers.end(); ++drv_iter)
	    {
    		intersect_attr = pins_attr * (*drv_iter)->GetHWTypeFilter();     
    		if (intersect_attr != EmptyHWAttr)
            {
        		pins.SetFilter(intersect_attr);
			    UTL_PROPERTY_MANAGER::StuffContext stuffer(DigitalPropMan, *drv_iter);
    				
                ConnectStateM1D connect_state (num_pins, CONNECT_OFF);
				DigitalPropMan->WriteProperty(DIGITAL_PR_DCL_PATH, pins, connect_state);
            }
		}
	}

    if (setup->Sequence == VI_BREAK_BEFORE_MAKE)
    {
    	// Disconnect the digital:
    	for (drv_iter = SupportedDigitalDrivers.begin();
    	 	drv_iter != SupportedDigitalDrivers.end(); ++drv_iter)
    	{
    		intersect_attr = pins_attr * (*drv_iter)->GetHWTypeFilter();     
    		if (intersect_attr != EmptyHWAttr)
            {
        		pins.SetFilter(intersect_attr);
			    UTL_PROPERTY_MANAGER::StuffContext stuffer(DigitalPropMan, *drv_iter);
    				
                ConnectStateM1D connect_state (num_pins, CONNECT_OFF);
				DigitalPropMan->WriteProperty(DIGITAL_PR_DCL_PATH, pins, connect_state);
            }
		}
        
        // Wait for the queued delays        
		DelayMan->WaitForSystem();

    	// Connect the PPMU:
    	for (drv_iter = SupportedVIDrivers.begin();
    	 	drv_iter != SupportedVIDrivers.end(); ++drv_iter)
    	{
    		intersect_attr = pins_attr * (*drv_iter)->GetHWTypeFilter();     
    		if (intersect_attr != EmptyHWAttr)
            {
        		pins.SetFilter(intersect_attr);
			    UTL_PROPERTY_MANAGER::StuffContext stuffer(VIPropMan, *drv_iter);

    			VIConnectPathM1D path (num_pins, VI_TO_DUT);
    			VIConnectModeM1D mode (num_pins, VI_MODE_LOCAL);
    			VIPropMan->WriteProperty(VI_PR_CONNECT_SETUP, pins, 
                	UTL_VI_CONNECT_STRUCT (UTL_VI_CONNECT_TASK, path, mode, UTL_VOID));
            }
		}
	}
	} // End of setup block
	
    // Wait for the queued system delays and the settling time. Waiting for
    // the latter will do both.
    // Don't combine the two loops into one, because this delay will end up 
    // repeated.
    DelayMan->Wait(setup->SettlingDelay);
    
    RunTime.Breakpoint("AfterDriverSetup", SupportedCPMUDrivers.empty() ?
    	(StringS)"After setup in UTL_DCTEST::Measure for VI resources" :
        (StringS)"After setup in UTL_DCTEST::Measure for PPMU resources");
    
    // Do the measure:  
    for (drv_iter = SupportedVIDrivers.begin();
    	 drv_iter != SupportedVIDrivers.end(); ++drv_iter)
    {
    	intersect_attr = pins_attr * (*drv_iter)->GetHWTypeFilter();     
    	if (intersect_attr != EmptyHWAttr)
    	{
			// Set the pin filter and the current driver: 
        	pins.SetFilter(intersect_attr);
		    UTL_PROPERTY_MANAGER::StuffContext stuffer(VIPropMan, *drv_iter);
		VIPropMan->WriteProperty(VI_PR_MEASURE_CLEAR, pins, 1);

			VIPropMan->WriteProperty (VI_PR_MEASURE_SETUP, pins,
				UTL_VI_MEASURE_SETUP_STRUCT (
            		(setup->MeasureType == VI_MEASURE_V) ?
            		UTL_VI_MEASURE_VAVERAGE_TASK:UTL_VI_MEASURE_IAVERAGE_TASK));
     	}
	}
    
    // Wait for measurement to be complete, before disconnect/connect:  
    if (setup->Sequence != VI_NO_BREAK) { // VI_MAKE_BEFORE_BREAK, VI_BREAK_BEFORE_MAKE
        BoolM1D statusM1D(pins.GetNumPins());
        for (drv_iter = SupportedVIDrivers.begin();
             drv_iter != SupportedVIDrivers.end(); ++drv_iter)
        {
            intersect_attr = pins_attr * (*drv_iter)->GetHWTypeFilter();     
            if (intersect_attr != EmptyHWAttr)
            {
                // Set the pin filter and the current driver: 
                pins.SetFilter(intersect_attr);
                UTL_PROPERTY_MANAGER::StuffContext stuffer(VIPropMan, *drv_iter);
                VIPropMan->ReadProperty(VI_PR_WAIT, pins, statusM1D);
            }
        }
    }
    
	// Communicate the setup block to the current Shmoo if any:
	{ SetupContext cxt;

    // Do the connect epilogue for digital pins:
    if (setup->Sequence == VI_MAKE_BEFORE_BREAK)
    {
    	// Connect the digital:
    	for (drv_iter = SupportedDigitalDrivers.begin();
    	 	drv_iter != SupportedDigitalDrivers.end(); ++drv_iter)
	    {
    		intersect_attr = pins_attr * (*drv_iter)->GetHWTypeFilter();     
    		if (intersect_attr != EmptyHWAttr)
            {
        		pins.SetFilter(intersect_attr);
			    UTL_PROPERTY_MANAGER::StuffContext stuffer(DigitalPropMan, *drv_iter);
    				
                ConnectStateM1D connect_state (num_pins, CONNECT_ON);
				DigitalPropMan->WriteProperty(DIGITAL_PR_DCL_PATH, pins, connect_state);
            }
		}
        
        // Wait for the queued delays        
		DelayMan->WaitForSystem();

    	// disconnect the PPMU:
    	for (drv_iter = SupportedVIDrivers.begin();
    	 	drv_iter != SupportedVIDrivers.end(); ++drv_iter)
	    {
    		intersect_attr = pins_attr * (*drv_iter)->GetHWTypeFilter();     
    		if (intersect_attr != EmptyHWAttr)
            {
        		pins.SetFilter(intersect_attr);
			    UTL_PROPERTY_MANAGER::StuffContext stuffer(VIPropMan, *drv_iter);

    			VIConnectPathM1D path (num_pins, VI_DISCONNECTED);
    			VIConnectModeM1D mode (num_pins, VI_MODE_LOCAL);
    			VIPropMan->WriteProperty(VI_PR_CONNECT_SETUP, pins, 
                	UTL_VI_CONNECT_STRUCT (UTL_VI_DISCONNECT_TASK, path, mode, UTL_VOID));
            }
		}
        
        // Wait for the queued delays        
		DelayMan->WaitForSystem();
	}

    if (setup->Sequence == VI_BREAK_BEFORE_MAKE)
    {
    	// disconnect the PPMU:
    	for (drv_iter = SupportedVIDrivers.begin();
    	 	drv_iter != SupportedVIDrivers.end(); ++drv_iter)
	    {
    		intersect_attr = pins_attr * (*drv_iter)->GetHWTypeFilter();     
    		if (intersect_attr != EmptyHWAttr)
            {
        		pins.SetFilter(intersect_attr);
			    UTL_PROPERTY_MANAGER::StuffContext stuffer(VIPropMan, *drv_iter);

    			VIConnectPathM1D path (num_pins, VI_DISCONNECTED);
    			VIConnectModeM1D mode (num_pins, VI_MODE_LOCAL);
    			VIPropMan->WriteProperty(VI_PR_CONNECT_SETUP, pins, 
                	UTL_VI_CONNECT_STRUCT (UTL_VI_DISCONNECT_TASK, path, mode, UTL_VOID));
            }
		}
        
        // Wait for the queued delays        
		DelayMan->WaitForSystem();

    	// Connect the digital:
    	for (drv_iter = SupportedDigitalDrivers.begin();
    	 	drv_iter != SupportedDigitalDrivers.end(); ++drv_iter)
	    {
    		intersect_attr = pins_attr * (*drv_iter)->GetHWTypeFilter();     
    		if (intersect_attr != EmptyHWAttr)
            {
        		pins.SetFilter(intersect_attr);
			    UTL_PROPERTY_MANAGER::StuffContext stuffer(DigitalPropMan, *drv_iter);
    				
                ConnectStateM1D connect_state (num_pins, CONNECT_ON);
				DigitalPropMan->WriteProperty(DIGITAL_PR_DCL_PATH, pins, connect_state);
            }
		}
        
        // Wait for the queued delays        
		DelayMan->WaitForSystem();
	}
	} // End of setup block
}


void DCTEST_EXECUTIVE::MeasureCPMU (utl_IPinML pins, 
									const UTL_DCTEST_EXECUTE_STRUCT& st,
                                    UTL_DCTEST_PIN_GROUP_SETUP* setup) 
{
	// The <pins> we got here are filtered so that we get only the resources
    // this driver supports. However, if we pass this utl_IPinML to the property
    // manager we want to call, it won't know how to apply additional 
    // (second-order) filtering to call the corresponding physical drivers each
    // with its own second-order utl_IPinML. It only does that for PinMLs,
    // not utl_IPinMLs. This is a problem everywhere one
    // driver (CPMU, DCTEST) needs to dispatch a call to a bunch of other drivers.
    // For that reason this driver needs to do the driver loop and pin 
    // filtering itself.
    vector<UTL_DRIVER*>::const_iterator drv_iter;
    utl_HWAttr							pins_attr = pins.GetHWTypes();
	utl_HWAttr	 						intersect_attr;
	int									num_pins = pins.GetNumPins();    

	// Set the current prop man pins - the lower level drivers need that:
    UTL_PROPERTY_MANAGER::StuffContext stuffer(CPMUPropMan, *(DCTestPropMan->GetCurrentPins()));

    for (drv_iter = SupportedCPMUDrivers.begin();
    	 drv_iter != SupportedCPMUDrivers.end(); ++drv_iter)
    {
    	intersect_attr = pins_attr * (*drv_iter)->GetHWTypeFilter();     
    	if (intersect_attr != EmptyHWAttr)
        {
 	    	pins.SetFilter(intersect_attr);
		    UTL_PROPERTY_MANAGER::StuffContext stuffer(CPMUPropMan, *drv_iter);

        	CPMUPropMan->WriteProperty (CPMU_PR_MEASURE_SETUP, pins, 
                UTL_CPMU_MEASURE_SETUP_STRUCT ((setup->ClampsVoid) ? 
                UTL_CPMU_MEASURE_START_WITHOUT_CLAMPS_TASK: UTL_CPMU_MEASURE_START_TASK, 
                GetForceMeasureType (setup->ForceType, setup->MeasureType), st.MeasureMethod, setup->ForceValues, 
                setup->ClampMaxValues, setup->ClampMinValues, 
                st.Sequence, st.SettlingDelay, setup->MeasureRanges,
                VI_MEASURE_AVERAGE, st.Average, setup->MeasureDelays)); 
        }       
	}
}


void DCTEST_EXECUTIVE::MeasureVISerial   (utl_IPinML pins, 
										  const UTL_DCTEST_EXECUTE_STRUCT& st,
                                          UTL_DCTEST_PIN_GROUP_SETUP* setup) 
// This method serializes the pins, but not the sites.                                     
{
    vector<UTL_DRIVER*>::const_iterator drv_iter;
	int									num_pins = pins.GetNumPins();    
    utl_HWAttr							pin_attr;
	utl_HWAttr	 						intersect_attr;

	// Create these per pin variables once for a better performance:
	static FloatM1D								read_value (1);
	static FloatM1D								force_value (1);
	static FloatM1D								force_range (1);
	static FloatM1D								measure_range (1);
	static FloatM1D								measure_delay (1);
	static FloatM1D								clamp_max (1);
	static FloatM1D								clamp_min (1);
	static UnsignedM1D							samples (1);
    static VIConnectPathM1D 					disconnect_path (1);
    disconnect_path = VI_DISCONNECTED;
    static VIConnectPathM1D 					connect_path (1);
    connect_path = VI_TO_DUT;
   	static VIConnectModeM1D 					local_mode (1);
    local_mode = VI_MODE_LOCAL;
    static ConnectStateM1D 						connect_state (1);
    connect_state = CONNECT_ON;
    static ConnectStateM1D 						disconnect_state (1);
    disconnect_state = CONNECT_OFF;
	PinML current_pin;
         
	// Resize the results storage:
    if (MeasurementResults.GetSize() != num_pins)
    	MeasurementResults.Resize(num_pins, SV_CONTENT_LOSE);      

    for (int pin_index = 0; pin_index < num_pins; pin_index++)
    {
    	current_pin = setup->Pins[pin_index];
	    UTL_PROPERTY_MANAGER::StuffContext stuffer(VIPropMan, current_pin);
	    UTL_PROPERTY_MANAGER::StuffContext stuffer2(DigitalPropMan, current_pin);

        utl_IPinML ipin = UTL_GetInternalPinML(current_pin);
        pin_attr = ipin.GetHWTypes();

		// Communicate the setup block to the current Shmoo if any:
		{ SetupContext cxt;

		// Do the setup:
    	for (drv_iter = SupportedVIDrivers.begin();
     		 drv_iter != SupportedVIDrivers.end(); ++drv_iter)
    	{
  			intersect_attr = pin_attr * (*drv_iter)->GetHWTypeFilter();     
    		if (intersect_attr != EmptyHWAttr)
    		{
            	// Create an IPinML for the current pin and filter it.
            	ipin.SetFilter(intersect_attr);
			    UTL_PROPERTY_MANAGER::StuffContext stuffer(VIPropMan, *drv_iter);
    
    			// Do the force
				force_value = setup->ForceValues[pin_index];
                force_range = setup->ForceRanges[pin_index];
                clamp_min = setup->ClampMinValues[pin_index];
                clamp_max = setup->ClampMaxValues[pin_index];
    			if (setup->ForceType == VI_FORCE_V)
    				VIPropMan->WriteProperty (VI_PR_FORCEV_SETUP, ipin, 
            			UTL_VI_FORCEV_SETUP_STRUCT ((setup->ClampsVoid) ? 
                            UTL_VI_FORCEV_WITH_RANGE_TASK: UTL_VI_FORCEV_WITH_CLAMPS_TASK, 
                			force_value, force_range,
                            clamp_max,clamp_min));
    			else
    				VIPropMan->WriteProperty (VI_PR_FORCEI_SETUP, ipin, 
            			UTL_VI_FORCEI_SETUP_STRUCT ((setup->ClampsVoid) ? 
                            UTL_VI_FORCEI_WITH_RANGE_TASK: UTL_VI_FORCEI_WITH_CLAMPS_TASK, 
                			force_value, force_range,
                            clamp_max,clamp_min));

				// Set the measure range. We have to temporary enable the 
                // validation, since we could not validate the measure range 
                // before the force range was set.
				measure_range = setup->MeasureRanges[pin_index];
    			UTL_PROPERTY_MANAGER::SetPropertyValidation (true);
				VIPropMan->WriteProperty (VI_PR_MEASURE_SETUP, ipin,
					UTL_VI_MEASURE_SETUP_STRUCT (
                    (setup->MeasureType == VI_MEASURE_V) ?
                    UTL_VI_MEASURE_VRANGE_TASK: UTL_VI_MEASURE_IRANGE_TASK, 
                	measure_range));
    			UTL_PROPERTY_MANAGER::SetPropertyValidation (false);

				// Set the inter-sample delay:
                measure_delay = setup->MeasureDelays[pin_index];
				VIPropMan->WriteProperty (VI_PR_MEASURE_SETUP, ipin,
					UTL_VI_MEASURE_SETUP_STRUCT (UTL_VI_MEASURE_DELAY_TASK, 
            		UTL_VOID, UTL_VOID, UTL_VOID,  UTL_VOID, measure_delay));  

				// Set the number of samples:
                samples = st.Average[pin_index];
				VIPropMan->WriteProperty (VI_PR_MEASURE_SETUP, ipin,
					UTL_VI_MEASURE_SETUP_STRUCT (UTL_VI_MEASURE_SAMPLES_TASK, 
            			samples));
			}
      	}      
    			
                
        // Do the connect prologue for digital pins:
        if (setup->Sequence == VI_MAKE_BEFORE_BREAK)
        {
        	// Connect the PPMU:
        	for (drv_iter = SupportedVIDrivers.begin();
        	 	drv_iter != SupportedVIDrivers.end(); ++drv_iter)
	    	{
    			intersect_attr = pin_attr * (*drv_iter)->GetHWTypeFilter();     
    			if (intersect_attr != EmptyHWAttr)
                {
            		ipin.SetFilter(intersect_attr);
				    UTL_PROPERTY_MANAGER::StuffContext stuffer(VIPropMan, *drv_iter);

    				VIPropMan->WriteProperty(VI_PR_CONNECT_SETUP, ipin, 
            			UTL_VI_CONNECT_STRUCT (UTL_VI_CONNECT_TASK, 
                        connect_path, local_mode, UTL_VOID));
                }
			}
            
            // Wait for the queued delays        
			DelayMan->WaitForSystem();

        	// Disconnect the digital:
        	for (drv_iter = SupportedDigitalDrivers.begin();
        	 	drv_iter != SupportedDigitalDrivers.end(); ++drv_iter)
	    	{
    			intersect_attr = pin_attr * (*drv_iter)->GetHWTypeFilter();     
    			if (intersect_attr != EmptyHWAttr)
                {
            		ipin.SetFilter(intersect_attr);
				    UTL_PROPERTY_MANAGER::StuffContext stuffer(DigitalPropMan, *drv_iter);
        				
					DigitalPropMan->WriteProperty(DIGITAL_PR_DCL_PATH, ipin, 
                    	disconnect_state);
                }
			}
		}

        if (setup->Sequence == VI_BREAK_BEFORE_MAKE)
        {
        	// Disconnect the digital:
        	for (drv_iter = SupportedDigitalDrivers.begin();
        	 	drv_iter != SupportedDigitalDrivers.end(); ++drv_iter)
	    	{
    			intersect_attr = pin_attr * (*drv_iter)->GetHWTypeFilter();     
    			if (intersect_attr != EmptyHWAttr)
                {
            		ipin.SetFilter(intersect_attr);
				    UTL_PROPERTY_MANAGER::StuffContext stuffer(DigitalPropMan, *drv_iter);
        				
					DigitalPropMan->WriteProperty(DIGITAL_PR_DCL_PATH, ipin, 
                    	disconnect_state);
                }
			}
            
            // Wait for the queued delays        
			DelayMan->WaitForSystem();

        	// Connect the PPMU:
        	for (drv_iter = SupportedVIDrivers.begin();
        	 	drv_iter != SupportedVIDrivers.end(); ++drv_iter)
	    	{
    			intersect_attr = pin_attr * (*drv_iter)->GetHWTypeFilter();     
    			if (intersect_attr != EmptyHWAttr)
                {
            		ipin.SetFilter(intersect_attr);
				    UTL_PROPERTY_MANAGER::StuffContext stuffer(VIPropMan, *drv_iter);

    				VIPropMan->WriteProperty(VI_PR_CONNECT_SETUP, ipin, 
            			UTL_VI_CONNECT_STRUCT (UTL_VI_CONNECT_TASK, 
                        connect_path, local_mode, UTL_VOID));
                }
			}
		}

		} // End of setup block

        // Wait for the queued system delays and the settling time. 
    	// Waiting for the latter will do both.
	    DelayMan->Wait(setup->SettlingDelay);
    
    	RunTime.Breakpoint("AfterDriverSetup", SupportedCPMUDrivers.empty() ?
    		(StringS)"After setup in UTL_DCTEST::Measure for VI resources" :
        	(StringS)"After setup in UTL_DCTEST::Measure for PPMU resources");

		//Do the measure:
    	for (drv_iter = SupportedVIDrivers.begin();
     		 drv_iter != SupportedVIDrivers.end(); ++drv_iter)
    	{
  			intersect_attr = pin_attr * (*drv_iter)->GetHWTypeFilter();     
    		if (intersect_attr != EmptyHWAttr)
    		{
            	ipin.SetFilter(intersect_attr);
			    UTL_PROPERTY_MANAGER::StuffContext stuffer(VIPropMan, *drv_iter);
			VIPropMan->WriteProperty(VI_PR_MEASURE_CLEAR, ipin, 1);

				VIPropMan->WriteProperty (VI_PR_MEASURE_SETUP, ipin,
					UTL_VI_MEASURE_SETUP_STRUCT (
                    (setup->MeasureType == VI_MEASURE_V) ?
                    UTL_VI_MEASURE_VAVERAGE_TASK: UTL_VI_MEASURE_IAVERAGE_TASK));
                
                // Read the result. At this moment some VI drivers do not 
                // handle this graciously in sim mode and that's why we are not 
                // calling them.
    			if (!VIPropMan->GetSimulation())     
                {
    				VIPropMan->ReadProperty (VI_PR_READ_MEASURE_AVERAGE, ipin, read_value);
                	MeasurementResults.SetValue (pin_index, read_value[0]);
                }    
			}
		}
        
		// Communicate the setup block to the current Shmoo if any:
		{ SetupContext cxt;

    	// Do the connect epilogue for digital pins:
        if (setup->Sequence == VI_MAKE_BEFORE_BREAK)
        {
        	// Connect the digital:
        	for (drv_iter = SupportedDigitalDrivers.begin();
        	 	drv_iter != SupportedDigitalDrivers.end(); ++drv_iter)
	    	{
    			intersect_attr = pin_attr * (*drv_iter)->GetHWTypeFilter();     
    			if (intersect_attr != EmptyHWAttr)
                {
            		ipin.SetFilter(intersect_attr);
				    UTL_PROPERTY_MANAGER::StuffContext stuffer(DigitalPropMan, *drv_iter);
        				
					DigitalPropMan->WriteProperty(DIGITAL_PR_DCL_PATH, ipin, 
                    	connect_state);
                }
			}
            
            // Wait for the queued delays        
			DelayMan->WaitForSystem();

        	// Disconnect the PPMU:
        	for (drv_iter = SupportedVIDrivers.begin();
        	 	drv_iter != SupportedVIDrivers.end(); ++drv_iter)
	    	{
    			intersect_attr = pin_attr * (*drv_iter)->GetHWTypeFilter();     
    			if (intersect_attr != EmptyHWAttr)
                {
            		ipin.SetFilter(intersect_attr);
				    UTL_PROPERTY_MANAGER::StuffContext stuffer(VIPropMan, *drv_iter);

    				VIPropMan->WriteProperty(VI_PR_CONNECT_SETUP, ipin, 
            			UTL_VI_CONNECT_STRUCT (UTL_VI_DISCONNECT_TASK, 
                        disconnect_path, local_mode, UTL_VOID));
                }
			}
            
            // Wait for the queued delays        
			DelayMan->WaitForSystem();
		}

        if (setup->Sequence == VI_BREAK_BEFORE_MAKE)
        {
        	// Disconnect the PPMU:
        	for (drv_iter = SupportedVIDrivers.begin();
        	 	drv_iter != SupportedVIDrivers.end(); ++drv_iter)
	    	{
    			intersect_attr = pin_attr * (*drv_iter)->GetHWTypeFilter();     
    			if (intersect_attr != EmptyHWAttr)
                {
            		ipin.SetFilter(intersect_attr);
				    UTL_PROPERTY_MANAGER::StuffContext stuffer(VIPropMan, *drv_iter);

    				VIPropMan->WriteProperty(VI_PR_CONNECT_SETUP, ipin, 
            			UTL_VI_CONNECT_STRUCT (UTL_VI_DISCONNECT_TASK, 
                        disconnect_path, local_mode, UTL_VOID));
                }
			}
            
            // Wait for the queued delays        
			DelayMan->WaitForSystem();

        	// Connect the digital:
        	for (drv_iter = SupportedDigitalDrivers.begin();
        	 	drv_iter != SupportedDigitalDrivers.end(); ++drv_iter)
	    	{
    			intersect_attr = pin_attr * (*drv_iter)->GetHWTypeFilter();     
    			if (intersect_attr != EmptyHWAttr)
                {
            		ipin.SetFilter(intersect_attr);
				    UTL_PROPERTY_MANAGER::StuffContext stuffer(DigitalPropMan, *drv_iter);
        				
					DigitalPropMan->WriteProperty(DIGITAL_PR_DCL_PATH, ipin, 
                    	connect_state);
                }
			}
            
            // Wait for the queued delays        
			DelayMan->WaitForSystem();
		}
		} // End of setup block
    } // pin loop
}


////////////////////////////////////////////////////////////////////////////////
// DCTEST Read results property

DCTEST_READ_MEASURE::DCTEST_READ_MEASURE (
	const vector<UTL_DRIVER*>& supported_vi_drivers,
    const vector<UTL_DRIVER*>& supported_cpmu_drivers): 
        UTL_PROPERTY_FLOAT_PM1D (UTL_DCTEST_PR_READ_MEASURE, 
        	UTL_PROPERTY_WITHOUT_CACHE, 0, 0.0 ),
    	SupportedVIDrivers (supported_vi_drivers),
    	SupportedCPMUDrivers (supported_cpmu_drivers)
{
	VIPropMan 		= UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(VI_NAME);
	CPMUPropMan 	= UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(CPMU_NAME);
	DCTestPropMan 	= UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(DCTEST_NAME);
}

void DCTEST_READ_MEASURE::ReadVIParallel (const utl_IPinML& pins, FloatM1D& value) 
{
	// Bail out in sim mode. At this moment some VI drivers do not handle
    // this graciously and that's why we are not calling them.
    if (DCTestPropMan->GetSimulation())     
    {
    	value = 0;
        return;
    }

	// Set the current prop man pins - the lower level drivers need that:
	const PinML *current_pins(DCTestPropMan->GetCurrentPins());

	// Go over the physical drivers and read:
    vector<UTL_DRIVER*>::const_iterator drv_iter;
	utl_IPinML 							ipins(pins);
    utl_HWAttr							pins_attr = pins.GetHWTypes();
	utl_HWAttr	 						intersect_attr;
	for (drv_iter = SupportedVIDrivers.begin();
		 drv_iter != SupportedVIDrivers.end(); ++drv_iter)
    {
    	intersect_attr = pins_attr * (*drv_iter)->GetHWTypeFilter();     
    	if (intersect_attr != EmptyHWAttr)
		{
        	ipins.SetFilter(intersect_attr);
		    UTL_PROPERTY_MANAGER::StuffContext stuffer(VIPropMan, *drv_iter, current_pins);
			VIPropMan->ReadProperty (VI_PR_READ_MEASURE_AVERAGE, ipins, value);
		}
    }    
}


void DCTEST_READ_MEASURE::ReadCPMU (const utl_IPinML& pins, FloatM1D& value) 
{
	// Bail out in sim mode. At this moment some VI drivers do not handle
    // this graciously and that's why we are not calling them.
    if (DCTestPropMan->GetSimulation())     
    {
    	value = 0;
        return;
    }

	// Set the current prop man pins - the lower level drivers need that:
	const PinML *current_pins(DCTestPropMan->GetCurrentPins());

	// Go over the CPMU drivers and read:
    vector<UTL_DRIVER*>::const_iterator drv_iter;
	utl_IPinML 							ipins(pins);
    utl_HWAttr							pins_attr = pins.GetHWTypes();
	utl_HWAttr	 						intersect_attr;
	for (drv_iter = SupportedCPMUDrivers.begin();
		 drv_iter != SupportedCPMUDrivers.end(); ++drv_iter)
    {
    	intersect_attr = pins_attr * (*drv_iter)->GetHWTypeFilter();     
    	if (intersect_attr != EmptyHWAttr)
		{
        	ipins.SetFilter(intersect_attr);
		    UTL_PROPERTY_MANAGER::StuffContext stuffer(CPMUPropMan, *drv_iter, current_pins);
		    CPMUPropMan->ReadProperty (CPMU_PR_MEASURED_PM1D, ipins, value);
		}
    }    
}


void DCTEST_READ_MEASURE::ReadSerial (const utl_IPinML& pins, FloatM1D& value) 
{
	// Bail out in sim mode. At this moment some VI drivers do not handle
    // this graciously and that's why we are not calling them.
    if (DCTestPropMan->GetSimulation())     
    {
    	value = 0;
        return;
    }

	// Copy the values into the result:
	utl_IPinMLIter		piter;
    utl_IRWFloatM1DIter	viter (value, piter);
    utl_IRFloatM1DIter	riter (DCTEST_EXECUTIVE::GetMeasurementResults(), piter);
	for (piter = pins.Begin(); !piter.End(); piter++)
    	*viter = *riter;
}
