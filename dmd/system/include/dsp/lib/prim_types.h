#ifndef PRIM_TYPES_H_INCLUDED
#define PRIM_TYPES_H_INCLUDED

/*-------------------------------------------------------------------------
 *  Copyright (C) 1993, 1994, 1995, 1997 Credence Systems Corporation
 *  All rights reserved.
 *-------------------------------------------------------------------------
 */


#if !defined(_PPC7400)
#endif

/* Used for all boolean variables throughout software */
#ifdef TRUE
#undef TRUE
#endif
#ifdef FALSE
#undef FALSE
#endif

/* the enumeric system type for the driver rail, and compliance rail, 
 * pmu ranges, and comparator DAC correction data compatability.
 */
enum systems { LT1001 };


typedef union {
	char    * str;
	int          num;
	double      dbl;
}                                         AWGSTYPE;

typedef union {
	char    * str;
	int          num;
	double      dbl;
}                                         WAVSTYPE;

typedef struct act_load                   ACT_LOAD;

#ifndef BOOL_H
typedef enum { FALSE=0, TRUE=1 }          BOOLEAN_t;
#define BOOL_H
#endif

typedef struct corr_ld_map                CORR_LD_MAP;
typedef struct cp_response              * CP_RSP_ID_t;

typedef unsigned                          ERRORTYPE;

typedef struct handleExt                * Handle_t;
typedef struct handleInt                * HandleInt_t;

typedef struct header_type                HEADER_TYPE;

typedef struct item_type                  ITEM_TYPE;

typedef struct loop_to_type               LOOP_TO_TYPE;

typedef struct menu_type                  MENU_TYPE;

typedef unsigned int                      PIN;
typedef unsigned short                    PIN_t;
typedef struct pinlist_struct             PINLIST;


typedef enum {RM_NO_MERGE, RM_COMPLETE_MERGE, RM_IDENTITY_MERGE} Rm_mergeType;
typedef struct rm_region                  Rm_region;
typedef struct rm_segment                 Rm_segment;

typedef struct rprim_function_type        RPRIM_FUNCTION_TYPE;

typedef struct scan_partition_struct      ScanPartition;
typedef struct ScanChainPinMap_struct     ScanChainPinMap;
typedef struct SpatRoot_struct            SpatRoot;
typedef struct parameters_record          SUPPLY_PARAMETERS_TYPE;

typedef struct pseq                       TESTER_SEQUENCE;

typedef struct waveform                   WAVEFORM;
typedef WAVEFORM                        * WavePtr_t;

typedef struct mk_list                    MARKER;
typedef MARKER                          * MarkerPtr_t;
typedef struct mk_data_def                MARKER_DATA;
typedef MARKER_DATA                     * MarkerDataPtr_t;
typedef void                            * MARKER_POS;

typedef struct awg_actions                AWG_ACTIONS;

typedef signed int                              WF_ID;

typedef struct {
	unsigned short  argtype;
	unsigned short  argdir;
} ARG_DESC_t;

typedef struct {
	int argCount;
	ARG_DESC_t * arg_desc_arr;
} ARG_INFO_t;

typedef struct {

#if defined(_TMS320C30)
	unsigned  et_severity:4;
	unsigned  et_msg_number:12;
	unsigned  et_number_of_occurances:16;
#else

	/* all Suns for now */

	unsigned  et_number_of_occurances:16;
	unsigned  et_msg_number:12;
	unsigned  et_severity:4;
#endif

} ERRORTYPE_t;
 
typedef struct {
	char      ets_severity[20];
	char      ets_msg_number[250];
	char      ets_number_of_occurances[15];
} ET_STRINGS_t;

typedef struct offset_types                                   offset_type;
typedef struct superclock_triggers                    SC_TRIGS;

typedef struct fteError                      FteError;

typedef struct get_vector_return_values      Gv_return_values;
typedef struct Gv_load_file_struct           Gv_load_file;
typedef struct loop_entry                    Gv_loop_entry;
typedef struct repeat_8_bit                  Gv_repeat_8_bit;

typedef struct duo_primLoop                  DUO_primLoop;
typedef struct duo_primRepeat8               DUO_primRepeat8;
typedef struct duo_LRtbl                     DUO_LRtbl;

typedef struct reg_attrib RegAttrib;
typedef struct reg_struct RegStruct;
typedef int CompareResult;

typedef enum {
	OK_e    = 0,
	WARN_e  = 0x1,
	ERROR_e = 0x3,     /* external (ie. test program) SW error */
	FATAL_e = 0x7      /* internal SW error */
} Status_t;

/*
 *  RESTRICTED
 *
 *    c_is_acceptable_status - check status to see if it is acceptable
 *
 *  SYNOPSIS
 *
 *    BOOLEAN_t
 *    c_is_acceptable_status(
 *      Status_t status
 *      )
 *
 *  RETURN VALUE
 *
 *    TRUE is returned if the status value describes success or
 *        a warning.  FALSE otherwise.
 *    The intention is that TRUE is returned whenever it is okay to
 *    proceed.
 *
 *  ARGUMENTS
 *
 *    status - The Status_t value to inspect for acceptability.
 *
 *  DESCRIPTION
 *
 *    This function is implemented as a macro for efficiency,
 *    but since it depends heavily on the definitions of the Status_t
 *    enumeration values, a functional interface is preferred over
 *    encoding presumed relationships among the enumerated symbols.
 *
 *  EXAMPLE
 *
 *    extern Status_t step1(void);
 *    extern Status_t step2(void);
 *
 *    Status_t
 *    foo()
 *    {
 *        Status_t status;
 *
 *        status = step1();
 *        //  Continue to step 2 if there is no error so far.
 *        if (c_is_acceptable_status(status)) {
 *            status = c_merge_status(status, step2());
 *        }
 *        //  Return the more severe status of the two operations.
 *        return status;
 *    }
 *
 *  SEE ALSO
 *
 *    c_merge_status()
 *
 *  DESIGN
 *
 *    Acceptable Status_t values are defined as OK_e or WARN_e.
 *    This macro makes use of the defined enum values to check for
 *    status <= WARN_e.
 *    This macro also makes use of the fact that C defines boolean
 *    values that correspond to the BOOLEAN_t enum values of TRUE
 *    and FALSE.
 */
#define c_is_acceptable_status(status)   ((status)<=WARN_e)

/*
 *  RESTRICTED
 *
 *    c_merge_status - return the more severe of the two statuses
 *
 *  SYNOPSIS
 *
 *    Status_t
 *    c_merge_status(
 *      Status_t status1,
 *      Status_t status2,
 *      )
 *
 *  RETURN VALUE
 *
 *    Either status1 or status2, whichever is more severe.
 *    Future implementations may actually allow a combined status
 *    to be returned.  In this case, the returned value may be
 *    different from both arguments but may represent their combined
 *    values.
 *
 *  ARGUMENTS
 *
 *    status1 - Any Status_t value.
 *    status2 - Any Status_t value.
 *
 *  DESCRIPTION
 *
 *    This function is implemented as a macro for efficiency,
 *    but since it depends heavily on the definitions of the Status_t
 *    enumeration values, a functional interface is preferred over
 *    encoding presumed relationships among the enumerated symbols.
 *
 *  EXAMPLE
 *
 *    extern Status_t step1(void);
 *    extern Status_t step2(void);
 *
 *    Status_t
 *    foo()
 *    {
 *        Status_t status;
 *
 *        status = step1();
 *        //  Continue to step 2 if there is no error so far.
 *        if (c_is_acceptable_status(status)) {
 *            status = c_merge_status(status, step2());
 *        }
 *        //  Return the more severe status of the two operations.
 *        return status;
 *    }
 *
 *  SEE ALSO
 *
 *    c_is_acceptable_status()
 *
 *  DESIGN
 *
 *    The simple approach is to return the status argument that is greater
 *    in value.  (i.e.)
 *        #define c_merge_status(status1, status2) \
 *            ((status1) > (status2) ? (status1) : (status2))
 *
 *    However, the repeated appearance of both arguments in the
 *    macro expansion could create side effects.  (e.g.
 *           status = c_merge_status(step1(), step2());
 *           would result in one of the functions being called twice!
 *
 *    We take adavantage of the Status_t enumeration values and
 *    simply OR the statuses together instead.
 */
#define c_merge_status(status1, status2)   ((status1)|(status2))

#endif /* PRIM_TYPES_H_INCLUDED */
