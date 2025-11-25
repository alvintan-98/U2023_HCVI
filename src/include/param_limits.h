#ifndef RTLS_PARAMS_H
#define RTLS_PARAMS_H

/* *****************************************************************************

  COPYRIGHT (C) Trillium A Division of LTX 1989.  All rights reserved.

  CREATED BY:  Mark Deome,  Nov 1989

  PURPOSE:  RTLS_PARAMS.H contains the definitions, macros, and function templates
            used by the RTLS parameter checking functions.

  HISTORY:
 	3-7-90  .MED.	Removed CPMU and DPS defines (redundant to tester_config.h) 
			and remove tr_runtime_params struct (moved into 
			shmem_struct so it could shared).
 	3-9-90  .MED. 	Removed tr_config_params struct (moved into shmem_struct 
			as user_config structure.
	3-12-90 .MED.	Added pin_def and reg_name to rtls_param_names_t enum.
	3-23-90 .MED.	Moved parameter enum from here to param_enums.h.
   ***************************************************************************** */

#ifdef ENVISION_TC

#ifndef TR_TYPEDEFS
#endif
#ifndef PARAM_INTERCHANGE_H
#endif
#ifndef TR_ERROR_CODES_H
#endif
#ifndef TESTPROG_HXX
#include <TestProg.hxx>
#endif
#ifndef TESTER_STRUCT_H
#include <tester_struct.h>
#endif
#ifndef MULTISITE_HXX
#endif
    
/* ***************************************************************************** */
/* * TC RTLS config macro definitions                                          * */
/* ***************************************************************************** */

/* ***************************************************************************** */
/* Set a pin_group as shown allocated with no pins */

inline void EVd_PIN_GROUP_ALLOC(int32 pgid) { EV_CURTP->SetPinLogG(pgid, 0); }

/* ***************************************************************************** */
/* Set a pin_group as shown deallocated */

inline void EVd_PIN_GROUP_DEALLOC(int32 pgid) { EV_CURTP->SetPinLogG(pgid, -1); }

/* ***************************************************************************** */
/* Test whether a pin_group is valid and allocated */

inline boolean
EVd_VALID_PG_NUMBER(int32 pgid, ev_SiteNumber site)
{
    return(((IS_PIN(pgid)) || (IS_PGID(pgid)))
	   ? ((EV_CURTP->GetPinLog(pgid, site) > EV_NULL_CONFIG)
	      ? TRUE
	      : FALSE)
	   : FALSE);
}

/* ***************************************************************************** */
/* RTLS parameter checking definitions */
/* ***************************************************************************** */


/* ***************************************************************************** */
/* Test for RTLS regression tests */

inline boolean EVr_NOT_RTLS_TEST() { return boolean(tr_sp->reset_flag == EVs_RUN_MODE); };

/* ***************************************************************************** */
/* Loop through all the configured TPAs */

#define EVr_TPA_LOOP(indexr) \
  for (indexr = 0; ((tr_sp->tpa_map[indexr] > EV_NULL_CONFIG) && (indexr < MAX_TPA)); indexr++)

/* ***************************************************************************** */
/* Offset the pin_group number to match it's expected position in the TPA */

#define EVr_PG_TO_TPA(group) ((group) -= EV_GROUP_OFFSET)

/* ***************************************************************************** */
/* Offset the pin_group number to match it's expected position in the TC */

#define EVr_PG_TO_TC(group) ((group) += EV_GROUP_OFFSET)

/* ***************************************************************************** */
/* RTLS enum declarations */
/* ***************************************************************************** */

enum  rtls_pg_manager_t {			/* pin group param check manager types */
  EVp_PG_ADD,
  EVp_PG_DEL,
  EVp_PG_ALLOC_OK,
  EVp_PG_DEALLOC_OK,
  EVp_PG_RESULT,
  EVp_PG_VALID
};

/* ***************************************************************************** */
/* RTLS routine declarations */
/* ***************************************************************************** */

float evFloatFloor(double);
float evFloatCeil(double);
boolean evFloatGT(float ref, float val);
boolean evFloatLT(float ref, float val);
boolean evFloatGTEQ(float ref, float val);
boolean evFloatLTEQ(float ref, float val);
boolean evFloatEQ(float ref, float val);

#endif		/* ifdef ENVISION_TC */

#endif		/* ifndef RTLS_PARAMS_H */
