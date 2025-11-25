/* *****************************************************************************
    Copyright (C) LTX 1990.  All rights reserved.      

    File: rtls_dynamic_config.cxx

    Created:  Mark Deome,  Date: 3-8-90
    
    Purpose: To store the RTLS dynamic config routines. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	3-31-93  vas  TEMPORARY MODIFICATIONS FOR DS ENVISION BUILD
	5-12-93  vas  Updated for Delta Series
	 6-2-93  vas  Revised EVd_PS8V_RANGE and EVd_PS16V_RANGE
       03-15-94  JNN  Fixed PS2 error limit message for systems with DDPS2's on mm.
        4-20-94  vas  Added configuration check override
	5-11-94  vas  Split out evD_config_init() from evD_config_reset()
	9-27-94  vas  Added call of evD_dps_type_init()
	6-01-95 ISOBE Added initialization for Delta50/Delta50P/DeltaET variables.
	6-21-95  vas  Added DPS compensation to ev_hwcs initialization
	7-10-95  vas  Initialize reg_limits[].modifier to -1 for constraint checking
        1-10-97  vas  Updated for Delta NT (SPR LTXtr08407)
       06-14-99  vas  Revised for scan mode TSPERIOD parameter check (SPR LTXun04682)
        6-17-99  vas  Revised calls of SetPinLogP() and GetPinLog() for multi-site (SPR LTXun3434)
       01-12-00  vas  Deleted obsolete board types (SPR LTXun08265)
       12-16-02  vas  Revised for pin expansion above 1024 (SPR LTXun23525)
       05-29-03  JT   When a pin has no tester channel assignment, check to see
                      if it's an allocated pin.  If so and the pin is in the
                      active adapterboard, this means the pin is a null pin
                      type, set the pintype flag accordingly.  If it's an
                      allocated pin, but the pin isn't in the active
                      adapterboard, set the type flag to be a null pin type and
                      not in active adapterboard.
       06-13-03  ss   Added evC_TesterType global so that it is initialized properly (SPR 75644)
       08-09-04  vas  Added PECVX/JPEC GTO boards to config (SPR 90653)
   ***************************************************************************** */
#if 1		/* this is TC code only */

#include <param_limits.h>
#include <rtus_stubs.h>
#include <TestProg_TRIL.hxx>

/* ***************************************************************************** */

#if MOVED_TO_PINTYPE_CONSTRAINT
Expr* evD_CreateConstraintExpr(const char* resource_name, EVP_AllConstraint constraint_index, int column)
{
    char buff[256];
    const char* constraint_name = EVP_AllConstraintName (constraint_index);
    const char* column_name = EVO_PinType::GetAllColumnName (column);
    sprintf(buff, "%s.%s.%s.%s", EV_CURTP->GetConfigRecName(), EV_NS(resource_name),
	    EV_NS(constraint_name), EV_NS(column_name));

    Expr* cell = BaseSymbol::ExprLookup(buff);
    if (cell == NULL) {
        cell = EV_CURTP -> CreateConfigExpr (BASE_SHMINFO, resource_name, constraint_name, column_name);

	const evp_TSPinTypeData *type_data = EVO_PinType::GetAllPinTypeData ();
	cell->FixType (type_data[constraint_index].Unit);
	cell->SetJamOnly ();
    }
    return cell;
}
#endif

/* ***************************************************************************** */
/* Routine: evD_config_reset()
   Purpose: To reset the RTLS dynamic config after a configuration change has been
	    made. This will only remove resources no longer available. */
/* ***************************************************************************** */

void evD_config_reset()
{

    evD_config_init();    /* re-initialize the 'ev_hwcs' object and reg_limits[] for constraints */
    ev_PG_MarkAllExpr (EVP_PG_Config, FALSE);		/* Update expressions dependent upon Config */

    int max_pins = (MAX_PINS < EV_MAX_POSSIBLE_PINS) ? MAX_PINS : EV_MAX_POSSIBLE_PINS;
    if (!tr_sp->config_ck_override) {

       UTL_RESOURCE_MANAGER* UtlResourceManager = UTL_RESOURCE_MANAGER::instance();

        ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
	for (int site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {

	    for (int ii = 0; ii < max_pins; ii++) {		/* check all pins for validity */
	        int32 pin_log = EV_CURTP->GetPinLog(ii, site);
		if (pin_log != EV_NULL_CONFIG) {
		    if (pin_log > EV_NULL_CONFIG)			/* pin used here */
             if( !UtlResourceManager->GetLegacyResourceType( pin_log ))
			    EV_CURTP->SetPinLogP(ii, (EV_NULL_CONFIG - 1) - pin_log, site);
		    if (pin_log < EV_NULL_CONFIG)			/* pin previously used here */
             if( !UtlResourceManager->GetLegacyResourceType( pin_log ))
			    EV_CURTP->SetPinLogP(ii, (EV_NULL_CONFIG - 1) + pin_log, site);
		}
	    }
	    evD_pin_flag_reset(site);
	}
    }
    //ev_InternalFrame bogus("evD_config_reset(): (looking for the rtls_dynamic_config.cxx assert near line 101)", __FILE__, __LINE__ );
}


/* ***************************************************************************** */

tr_error_codes_t evD_pg_manager(int32 unit, ev_param_union_t value)
{
  switch(unit) {
    case EVp_PG_ADD:		/* add this number to stack */
        if ((IS_PIN(value.iv)) || (IS_PGID(value.iv)))
            EVd_PIN_GROUP_ALLOC(value.iv);
        return EVe_NO_ERROR;
    case EVp_PG_DEL:
        if (value.iv < EV_GROUP_END)
            EVd_PIN_GROUP_DEALLOC(value.iv);
        return EVe_NO_ERROR;
    default:
        return EVe_NO_ERROR;
  }
}

/* ***************************************************************************** */

#endif			/* ifdef ENVISION_TC */

/* ***************************************************************************** */
