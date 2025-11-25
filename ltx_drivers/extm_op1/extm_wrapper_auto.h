/************************************************************************************************
	extm_wrapper_auto.h	-	Contain information about the instrument for the driver code
	Copyright 2001-2010, LTX Corporation, Westwood, MA

	THIS FILE IS CREATED AUTOMATICALLY.  PLEASE DO NOT MODIFY THIS FILE.
	All extern functions declared in this file must be implemented in the driver code!!
*************************************************************************************************/

#ifndef EXTM_WRAPPER_AUTO_H
#define EXTM_WRAPPER_AUTO_H
#ifdef HOME_COMPILE
#include "include/op_bus.hxx"
#include "include/sti_bus.hxx"
#include "include/extm_wrapper_def.h"
#include "include/extm_status_page.h"
#else
#include "/ltx/extm/include/op_bus.hxx"
#include "/ltx/extm/include/sti_bus.hxx"
#include "/ltx/extm/include/extm_wrapper_def.h"
#include "/ltx/extm/include/extm_status_page.h"
#endif

#include "./extm_status_code_auto.h"
#ifdef __cplusplus
extern "C" {
#endif

#ifdef EXTM_WRAPPER_AUTO_C
int EXTM_SIM;
AP_PTR extm_data_buff;
STI_BUS *extm_sti_ptr;
#else
extern int EXTM_SIM;
extern AP_PTR extm_data_buff;
extern STI_BUS *extm_sti_ptr;
#endif

/*	Following functions are used to fill read buffer - extm_data_buff for each read clause
	For regular data, PUSH_START (unsigned long sz) must be called first with the whole data buffer size (not include size itself);
	PUSH_START returns EXTM_PASS upon success; otherwise a fault code is returned.
	For STRING data, PUSH_STRING_START (unsigned long num, unsigned short str_size) should be called first,
	where num is the number of strings, str_size is the maximum size among all strings.
	Then PUSH_STRING is used to push each string.  PUSH_STRING_START and PUSH_STRING must be used together.
	PUSH_END must be called at the end; PUSH_END checks if the given size in PUSH_START matches the actual size;
	PUSH_END returns EXTM_PASS upon success; otherwise a fault code is returned.
	Driver code should check the return status of each PUSH_* call.	*/

#ifndef EXTM_WRAPPER_AUTO_C
extern int PUSH_START (unsigned long sz);
extern int PUSH_STRING_START (unsigned long num, unsigned short str_size);
extern int PUSH_END ();
extern int PUSH_BLOCK (void *data, unsigned long sz);
extern int PUSH_WORD (unsigned short c);
extern int PUSH_LWORD (unsigned long c);
extern int PUSH_SHORT (short c);
extern int PUSH_INT (int c);
extern int PUSH_BOOL (boolean c);
extern int PUSH_FLOAT (float c);
extern int PUSH_DOUBLE (double c);
extern int PUSH_STRING (char *c);
#endif

/*	enum declaration as in the syntax definition file	*/

enum size
{
	small = 2,
	medium = 3,
	large = 4
};

typedef short unsigned int boolean;

typedef struct
{
	unsigned short    crate;              /* The crate the board is installed into */
	unsigned short    slot;               /* The slot the board is installed into */
	unsigned short    pfx;                /* The 3-digit part # prefix */
	unsigned short    id;                 /* The 4-digit part # id */
	unsigned short    var;                /* The board variation */
	unsigned short    rev   ;             /* The board revision (Two byte acii char EX: 0x4142 (AB)*/ 
	unsigned short    bank;        /* The bank number of the board */                              
	unsigned short    spare;       /* A spare field which helps alignment */                       
	unsigned long     snum     ;   /* The board serial number */                                   
	hss               *hssptr   ;  /* The pointer to the hss object for this board, if it exists */
	unsigned long     hss_offset;  /* The offset address from the box number for this board      */
	unsigned long     pad[4];      /* extra space */
} EXTM_BOARD_ENTRY;
#define NULL_INIT_EXTM_BOARD_ENTRY {0,0,0,0, 0,0,0,0, 0,NULL,0,{0,0,0,0}}
#define EXTM_MAX_BOARD_COUNT 100


#define EXTM_USEABLE_FUNC_EXSTAR
#ifdef HOME_COMPILE
#include "include/extm_useable_func.h"
#else
#include "/ltx/extm/include/extm_useable_func.h"
#endif


/*	Following extern functions are general routines for status page or inventory
	and must be implemented in the driver code.	*/

extern int init_extm_status();	/* initialize status page */
extern int gen_extm_status();	/* generate status page */
extern int extm_switches(char *ap);	/* switch options for status page */
extern int local_extm_get_inventory(unsigned long *num_boards, EXTM_BOARD_ENTRY *board_info_array);
extern int local_extm_send_user_config(unsigned long *num_boards, EXTM_BOARD_ENTRY *board_info_array);
extern int extm_send_user_config ();
extern int extm_get_inventory ();
extern int extm_load_pinmap (unsigned short *ap);



/*	For each action, the flag for each clause, and the structure are declared.
	There are one or two extern functions for each action needed to be implemented in the driver code.	*/

/*
	For action_instrument_fp:	measure_extm_op1_v
*/

#define flag_measure_extm_op1_v_v_on 0x1
#define flag_measure_extm_op1_v_v_average 0x2
#define flag_measure_extm_op1_v_v_sample 0x4
#define flag_measure_extm_op1_v_v_into 0x8

typedef struct
{
	unsigned long flags;
	word v_average;
	float v_sample;
} FP_measure_extm_op1_v;


#ifdef EXTM_WRAPPER_AUTO_C

FP_measure_extm_op1_v fp_measure_extm_op1_v;

FP_measure_extm_op1_v *fp_measure_extm_op1_v_m;

#endif



/*	Following extern functions for measure_extm_op1_v must be implemented in the driver code	*/

extern int measure_extm_op1_v_s(const unsigned short *chan, const unsigned short cnt, const FP_measure_extm_op1_v *fp_measure_extm_op1_v);

extern int measure_extm_op1_v_m(const unsigned short *chan, const unsigned short cnt, const FP_measure_extm_op1_v fp_measure_extm_op1_v[]);


/*
	For action_instrument_fp:	read_extm_op1_read
*/

#define flag_read_extm_op1_read_into_str 0x1
#define flag_read_extm_op1_read_into_w 0x2

typedef struct
{
	unsigned long flags;
} FP_read_extm_op1_read;


#ifdef EXTM_WRAPPER_AUTO_C

FP_read_extm_op1_read fp_read_extm_op1_read;

#endif



/*	Following extern functions for read_extm_op1_read must be implemented in the driver code	*/

extern int read_extm_op1_read_s(const unsigned short *chan, const unsigned short cnt, const FP_read_extm_op1_read *fp_read_extm_op1_read);


/*
	For action_instrument_fp:	select_extm_op1_select
*/

#define flag_select_extm_op1_select_val 0x1
#define flag_select_extm_op1_select_ind 0x2

typedef struct
{
	unsigned long flags;
	float val;
	word ind;
} FP_select_extm_op1_select;


#ifdef EXTM_WRAPPER_AUTO_C

FP_select_extm_op1_select fp_select_extm_op1_select;

FP_select_extm_op1_select *fp_select_extm_op1_select_m;

#endif



/*	Following extern functions for select_extm_op1_select must be implemented in the driver code	*/

/* chan_list_cnt - number of chan list (number of active sites), chan_cnt - number of chans per site */
extern int select_extm_op1_select_s(const unsigned short *chan, const unsigned short chan_list_cnt, const unsigned short chan_cnt, const FP_select_extm_op1_select *fp_select_extm_op1_select);

extern int select_extm_op1_select_g(const unsigned short *chan, const unsigned short chan_list_cnt, const unsigned short chan_cnt, const FP_select_extm_op1_select fp_select_extm_op1_select[]);


/*
	For action_instrument_fp:	set_extm_op1_fv
*/

#define flag_set_extm_op1_fv_fv 0x1
#define flag_set_extm_op1_fv_measure_i_max_float 0x2
#define flag_set_extm_op1_fv_measure_i_max_word 0x4
#define flag_set_extm_op1_fv_measure_i_max_double 0x8
#define flag_set_extm_op1_fv_clamp_imax 0x10
#define flag_set_extm_op1_fv_clamp_imin 0x20
#define flag_set_extm_op1_fv_largecap 0x40

typedef struct
{
	unsigned long flags;
	float fv;
	float measure_i_max_float;
	word measure_i_max_word;
	double measure_i_max_double;
	float clamp_imax;
	float clamp_imin;
} FP_set_extm_op1_fv;


#ifdef EXTM_WRAPPER_AUTO_C

FP_set_extm_op1_fv fp_set_extm_op1_fv;

FP_set_extm_op1_fv *fp_set_extm_op1_fv_m;

#endif



/*	Following extern functions for set_extm_op1_fv must be implemented in the driver code	*/

extern int set_extm_op1_fv_s(const unsigned short *chan, const unsigned short cnt, const FP_set_extm_op1_fv *fp_set_extm_op1_fv);

extern int set_extm_op1_fv_m(const unsigned short *chan, const unsigned short cnt, const FP_set_extm_op1_fv fp_set_extm_op1_fv[]);


/*
	For action_instrument_fp:	set_extm_op1_fi
*/

#define flag_set_extm_op1_fi_fi 0x1
#define flag_set_extm_op1_fi_str_1 0x2
#define flag_set_extm_op1_fi_str_2 0x4

typedef struct
{
	unsigned long flags;
	unsigned long fi_len;
	float *fi;
	char str_1[255];
	unsigned long str_2_len;
	char **str_2;
} FP_set_extm_op1_fi;


#ifdef EXTM_WRAPPER_AUTO_C

FP_set_extm_op1_fi fp_set_extm_op1_fi;

FP_set_extm_op1_fi *fp_set_extm_op1_fi_m;

#endif



/*	Following extern functions for set_extm_op1_fi must be implemented in the driver code	*/

extern int set_extm_op1_fi_s(const unsigned short *chan, const unsigned short cnt, const FP_set_extm_op1_fi *fp_set_extm_op1_fi);

extern int set_extm_op1_fi_m(const unsigned short *chan, const unsigned short cnt, const FP_set_extm_op1_fi fp_set_extm_op1_fi[]);


/*
	For action_instrument_fp:	set_extm_op1_cbit
*/

#define flag_set_extm_op1_cbit_cbit_set 0x1
#define flag_set_extm_op1_cbit_cbit_list 0x2

typedef struct
{
	unsigned long flags;
	unsigned long cbit_set_len;
	word *cbit_set;
	unsigned long cbit_list_len;
	word *cbit_list;
} FP_set_extm_op1_cbit;


#ifdef EXTM_WRAPPER_AUTO_C

FP_set_extm_op1_cbit fp_set_extm_op1_cbit;

#endif



/*	Following extern functions for set_extm_op1_cbit must be implemented in the driver code	*/

extern int set_extm_op1_cbit_s(const unsigned short *chan, const unsigned short cnt, const FP_set_extm_op1_cbit *fp_set_extm_op1_cbit);

#ifdef __cplusplus
}
#endif

#endif
