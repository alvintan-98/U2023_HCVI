/* ****************************************************************************
   Copyright (C) LTX 1989.  All rights reserved.      

   File: HardwarePattern.cxx

   Created:  

   Purpose: Tester specific routines to display Pattern data

   Example:

   Performance:

   Bugs:

   Limitations and Side Effects:

   Coding and Maintenance Information:

   History:

   ***************************************************************************** */
#include <stdio.h>
#include <stdlib.h>
#include <strings.h>
#include <rtls_stubs.h>
#include "include/rtts_stubs.h"
#include <rtus_stubs.h>
#include <TIPattern.hxx>
#include <HWT_Primitives.hxx>
#include <memory.h>
#include <RunTimeData.hxx>
#include <byteswap.h>
#include "evIterator.hxx"//for evH_GetDigitalPinGroup to iterate over all pins

#include "HardwarePattern.hxx"


//#include <mtplib/evx_utils.hxx>
#include <synchro_config.h>
#include "vector"
#include <sstream>
#include <algorithm>
#include "UTLErrorHandlerSA.hxx"


//#include <Vx4_MicroInstr.hxx>
//#include <Vx6_MicroInstr.hxx>
const char *EVH_SPACES = "  ";
static tr_float_t TSPer;
static char evH_patsel[4] = {'C', 'D', 'S', 'A'};
static char evH_patsel3[4][4] = {"CPM", "DPM", "SHD", "APG"};
static char evH_swc_sel[4][4] = {"NA", "DPM", "CPM", "NA"};
static char evH_period_sel[4] = {'P', 'D', 'C', '-'};

int32 EvH_Pattern::TSINT_NUM = 0;
int32 EvH_Pattern::VSEG_NUM = 0;
int32 EvH_Pattern::DOMAIN_NUM = -1;
int32 EvH_Pattern::DISPLAY_MODE = EVH_DISPLAY_NORMAL;
#define MAX_CPM_TYPE_ONE 18
#define MAX_UI_BUFFER_LEN 512
static char evH_window_op[4][40] =
{"No extended window operation",
 "Window LOW is open at end of cycle",
 "Window HIGH is open at end of cycle",
 "Close extended window"};

static char evH_drive_event_name[4][16][32] = {
    /* TG1 */
    { "NO_ACTION", "?(1)",      "LOW",       "HIGH",      "OFF",       "ON",        "ON_LOW",    "ON_HIGH",
      "?(8)",      "?(9)",      "?(10)",     "?(11)",     "?(12)",     "?(13)",     "?(14)",     "?(15)"},
    /* TG2 */
    { "NO_ACTION", "?(1)",      "LOW",       "HIGH",      "OFF",       "ON",        "ON_LOW",    "ON_HIGH",
      "?(8)",      "?(9)",      "?(10)",     "?(11)",     "?(12)",     "?(13)",     "?(14)",     "?(15)"},
    /* TG3 */
    { "NO_ACTION", "?(1)",      "LOW",       "HIGH",      "OFF",       "ON",        "ON_LOW",    "ON_HIGH",
      "?(8)",      "?(9)",      "?(10)",     "?(11)",     "?(12)",     "?(13)",     "?(14)",     "?(15)"},
    /* TG4 */
    { "NO_ACTION", "?(1)",      "LOW",       "HIGH",      "OFF",       "ON",        "ON_LOW",    "ON_HIGH",
      "?(8)",      "?(9)",      "?(10)",     "?(11)",     "?(12)",     "?(13)",     "?(14)",     "?(15)"}
};

static char evH_response_event_name[4][16][32] = {
    /* TG1 */
    { "NO_ACTION", "ES_FLOAT",  "ES_LOW",    "ES_HIGH",   "WIN_VALID", "WIN_FLOAT", "WIN_LOW",   "WIN_HIGH",
      "ES_VALID",  "?(9)",      "?(10)",     "?(11)",     "?(12)",     "?(13)",     "EV_ESHI",   "EV_ESLI"},
    /* TG2 */
    { "NO_ACTION", "ES_FLOAT",  "ES_LOW",    "ES_HIGH",   "?(4)",      "?(5)",      "?(6)",      "?(7)",
      "ES_VALID",  "?(9)",      "?(10)",     "?(11)",     "EV_CW",     "?(13)",     "EV_ESHI",   "EV_ESLI"},
    /* TG3 */
    { "NO_ACTION", "ES_FLOAT",  "ES_LOW",    "ES_HIGH",   "WIN_VALID", "WIN_FLOAT", "WIN_LOW",   "WIN_HIGH",
      "ES_VALID",  "?(9)",      "?(10)",     "?(11)",     "?(12)",     "?(13)",     "EV_ESHI",   "EV_ESLI"},
    /* TG4 */
    { "NO_ACTION", "ES_FLOAT",  "ES_LOW",    "ES_HIGH",  "?(4)",      "?(5)",      "?(6)",     "?(7)",
      "ES_VALID",  "?(9)",      "?(10)",     "?(11)",    "EV_CW",     "?(13)",     "EV_ESHI",   "EV_ESLI"}
};

const int MAX_LOG_DMODE = 32;
const uint32_t plogd4_data_mask[MAX_LOG_DMODE] = {0, 0x0F0F0F0F, 0x3F3F3F3F, 0x03030303, 0,0,0,0, 0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0};
const uint32_t plogd4_ss_mask[MAX_LOG_DMODE] = {0, 0x40404040, 0xC0C0C0C0, 0x0, 0,0,0,0, 0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0};
const char dlog_mode[32][32] = { "DLOGA", "DLOGB", "DLOGC", "DLOGD", "DPRO1", "DPRO2", "DPRO4", "?", "FLMYT", "?", "?", "?", "?","?", "?", "?", "?", "?", "?","?", "?", "?", "WFCP", "?", "?", "?", "?", "?", "?", "?","?", "?" };

#define MAX_CPM_TYPE_TWO 4
#define MAX_CPM_TYPE_FOUR 6

const int CPM_LDA_INSTR = 1;

static struct {
    char name[6];
    uint32_t mask;
    uint32_t inst;
    EVH_CPM_UINS_DATA uins_data;
} cpm_type_one[MAX_CPM_TYPE_ONE] =
{ 
{ "COND", 0X000010FF, 0X00000001, EVH_CPM_COND },	       /*NOP not includes, display blank space for NOP */
{ "JSR",  0X000030FF, 0X00002006, EVH_CPM_LABEL },
{ "CJSR", 0X000030FF, 0X00000006, EVH_CPM_LABEL },
{ "JMP",  0X000030FF, 0X00002004, EVH_CPM_LABEL },
{ "CJMP", 0X000030FF, 0X00000004, EVH_CPM_LABEL },
{ "RET",  0X000030FF, 0X00003000, EVH_CPM_NULL },
{ "CRET", 0X000030FF, 0X00001000, EVH_CPM_NULL },
{ "JSRI", 0X000030FF, 0X00003006, EVH_CPM_NULL },
{ "CJSRI",0X000030FF, 0X00001006, EVH_CPM_NULL },
{ "RPT",  0X000010FF, 0X00000008, EVH_CPM_RPT  },
{ "FLAG", 0X000010FF, 0X00000020, EVH_CPM_FLAG },
{ "MODE", 0X000010FF, 0X00000040, EVH_CPM_MODE },
{ "LC1",  0X00001FFF, 0X00000180, EVH_CPM_VALUE },
{ "LC2",  0X00001FFF, 0X00000280, EVH_CPM_VALUE },
{ "LC3",  0X00001FFF, 0X00000480, EVH_CPM_VALUE },
{ "LC4",  0X00001FFF, 0X00000880, EVH_CPM_VALUE },
};



static struct {
    char name[6];
    uint32_t mask;
    uint32_t inst;
} cpm_type_two[MAX_CPM_TYPE_TWO] =
{ 
{ "DC1", 0x00001780, 0x00000100 },
{ "DC2", 0x00001780, 0x00000200 },
{ "DC3", 0x00001780, 0x00000400 },
{ "DC4", 0x00001F80, 0x00000800 },
};


const int bank_A = 0;
const int bank_B = 0x20;    // presently bank for phase B is 0x20, and 0 for phase A

static char CPM_COND[16][6] =
{
    "TRUE", "EXTD2", "FAIL", "PASS", "NZC1", "NZC2", "NZC3", "NZC4", "CONT", "??", "SEQF", "??", "F1", "F2", "F3", "GFLAG"
};

// Lookup table to conver APG enum
// set by the tpa into output by
// APG command.
// The enum can be found in 
// pattern_load.h.
// There are different enums and
// lookups for VX6.

const char * ev_APG_cmd_output[] = {
  "FG",  // EVr_APG_NOP
  "BG",  // EVr_APG_BGD
  "IN",  // EVr_APG_INV
  "B=",  // EVr_APG_PUT
  "=0",  // EVr_APG_LOAD
  "++",  // EVr_APG_INC
  "--",  // EVr_APG_DEC
  "==",  // EVr_APG_SWAP
  "LD",  // EVr_APG_LD
  "LV",  // EVr_APG_LDV
  "GT",  // EVr_APG_ADV
  "<1",  // EVr_APG_LSH1
  "<0",  // EVr_APG_LSH0
  "FL",  // EVr_APG_FLOG
  "<<",  // EVr_APG_LROT
  ".."   // EVr_APG_NOSEL
};

static char dlog_type[4][500] = { "\tFX1, FXHV, FXHS, FX2  Source Select: 0 bits, Pattern Data: 0 bits",                                                   //DLOGA
"\tFX1, FXHV, FXHS, FX2-16  Source Select: 1 bit [7], Pattern Data: 4 bits [3:0]\n\t                 FX2-32  Source Select: 1 bit [7], Pattern Data: 3 bits [2:0]",         //DLOGB
"\tFX1, FXHV, FXHS, FX2-16  Source Select: 2 bits [7:6], Pattern Data: 6 bits [5:0]\n\t                 FX2-32  Source Select: 2 bits [7:6], Pattern Data: 3 bits [2:0]",   //DLOGC
"\tFX1,  FXHV    Source Select: 0 bits,     Pattern Data: 2 bits [1:0]\n\tFXHS, FX2-16  Source Select: 1 bits [7], Pattern Data: 4 bits [3:0]\n\t      FX2-32  Source Select: 0 bits,     Pattern Data: 3 bits [2:0]"};               //DLOGD

static char rlog_type[4][500] = { "\tFX1, FXHV, FXHS, FX2-16  Fail Log: 4 bits\n                FX2-32  Fail Log: 2 bits ",    //DLOGA
"\tFX1, FXHV, FX2-32  Fail Log: 2 bits\n\t     FXHS, FX2-16  Fail Log: 4 bits",                                                //DLOGB
"\tFX1, FXHV, FX2-32  Fail Log: 2 bits\n\t     FXHS, FX2-16  Fail Log: 4 bits",                                                //DLOGC
"\tFX1, FXHV, FXHS, FX2-16  Fail Log: 4 bits\n\t                 FX2-32  Fail Log: 2 bits"                                     //DLOGD
};

static int fmt0_pin = ~0;

#define EVH_MAX_DPR_SIZE 0x7FFE
char evH_dpa_buf[EVH_MAX_DPR_SIZE + 3];
static EVP_ExecutionMode present_ExecMode;
static int present_pat_start, present_pat_stop, start_address;

/* ***************************************************************************** */
int evH_GetDigitalPinGroup( char* token, EV_Pgid& pinGroup, int& pinNumber, int*& pPinList )
{
    int retValue;
    EV_Pgid tempPinGroup;
    int tempPinNumber;
    int* pTempPinList = 0;

    //>>clean old pins, allocate new object
    pinGroup.Deallocate ();
    pinGroup.Allocate ();
    //<<    
    //>>get all pins in tempPinGroup
    retValue = evH_GetPinGroup( token, tempPinGroup, tempPinNumber, &pTempPinList );
    if( 0 != retValue )
    {
        return retValue;
    }
    //<<get all pins in tempPinGroup
    
    //>>iterate on each pin and add only digital pins to output group
    evPinIterator evPinIter( tempPinGroup );        
    evPinIter.Start();//first element returned twice: bug in library, skip first one
    
    for(    EV_Pgid currPin = evPinIter.Next(); 
            false == evPinIter.Done(); 
            currPin = evPinIter.Next() 
    )    
    {
        if( NORMAL_PIN == currPin.GetPinType() )//TODO: does the NORMAL_PIN refer to Digital pins only?   
        {
            //current pin is of fitital type, add it to output pin-group
            pinGroup += currPin;
        }
    }
    //<<iterate on each pin   
    
    //>>free tempPinGroup object
    tempPinGroup.Deallocate();
    //<<
    
    pPinList = pinGroup.GetPinList( pinNumber );  
    return 0;
}

/* ***************************************************************************** */
int evH_GetStartAddress (int pid)
{
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, " This function has not been updated for UDIG.", NULL, __FILE__, __LINE__);
    return 0;
}

/* ***************************************************************************** */

void 
evH_memcopy (void *src_p, void *dest_p, int src_bytes_per_col, int dest_bytes_per_col, int num_col = 1)
{
    int MaxBytePerCol = (src_bytes_per_col > dest_bytes_per_col) ? dest_bytes_per_col : src_bytes_per_col;
    for (int col = 0; col < num_col; col++) {
	char *src_ptr = (char *) src_p + col * src_bytes_per_col;
	char *dest_ptr = (char *) dest_p + col * dest_bytes_per_col;
	memcpy (dest_ptr, src_ptr, MaxBytePerCol);
    }
}

/* ***************************************************************************** */
void 
evH_PT_get_flat (ev_tpa_num tpa_num, int32 pid, int32 mem_type, int32 offset, int32 num_vectors, void *vector_data, int size, int byte_per_column, float bytes_per_column_per_vector, int num_column, const char *err_msg, int32 exec_mode, int32 tsint_num)
{

  // Here's some definitions to what the parameters are:
  // offset - the starting location of the pattern dump.
  // num_vectors - The number of vectors per pin that is requested
  // vector_data - the array that holds the data
  // size - size of the array that holds the data
  // byte_per_column - number of bytes per pin that is needed
  // bytes_per_column_per_vector - number of bytes needed per pin for one vector.
  // num_col - number of pins that is being retrieved.
  // 
  // An example I use is the following:
  // cpm AD0+AD1+Ad2 (32) (10)
  // offset = 32
  // num_vectors = 10
  // size = 30
  // byte_per_col = 10
  // bytes_per_col_per_vec = 1
  // num_col = 3

  
    TR_DEBUG8 (HARDWARE_SUPPORT, BIT_15, FALSE, "Parms to ev_PT_get_flat for Pattern, pid = %d, offset = %d, num_vectors = %d, size = %d, byte_per_column = %d, num_column = %d, exec_mode = %d, tsint_num = %d",
	       pid, offset, num_vectors, size, byte_per_column, num_column, exec_mode, tsint_num);

    int32 r_status = 0;
    int *vec_data = (int *) evH_dpa_buf;
    int *v_data = (int *) vector_data;
    char *v_data_c = (char *) vector_data;
    char *vec_data_c = (char *) vec_data;
    float MaxVectorFloat = EVH_MAX_DPR_SIZE / (bytes_per_column_per_vector * (float) num_column);
    int MaxVector = ((int) MaxVectorFloat) & 0xFFF8;	/* the DPR space limit, &  mult of 8 for CPM/DPM- each char contains 8 vectors */
    if (MaxVector > 1024)
	MaxVector = 1024;	       /*ev_PT_get_flat limits to 1024 */


    for (int count_1k = 0; count_1k < ((num_vectors - 1) / MaxVector + 1); count_1k++) {
	int vec_num = (int) (num_vectors - MaxVector * count_1k);
	if (vec_num > MaxVector)
	    vec_num = MaxVector;
	int vec_s = (int) (vec_num * bytes_per_column_per_vector);  // number of bytes for one pin's vector data
	if (bytes_per_column_per_vector < 1) {
	    int vecs_per_byte = (int) (1. / bytes_per_column_per_vector);
	    if (vec_num % vecs_per_byte)
		vec_s++;	       /*increment for fractional vecs */
	}

	int vec_size = num_column * vec_s;
	if (vec_size & 3)
	    vec_size += 3;	       /*round it up to the next int32 boundary for rpc */
	int vec_offset = offset + count_1k * MaxVector;

	TR_DEBUG6 (HARDWARE_SUPPORT, BIT_15, FALSE, "vec_size = %d, vec_num = %d, vec_offset = %d, MaxVector = %d, bytes_per_column_per_vector = %g, vec_s = %d", vec_size, vec_num, vec_offset, MaxVector, bytes_per_column_per_vector, vec_s);
	r_status = ev_PT_get_flat (tpa_num, FALSE, pid, mem_type, vec_offset, vec_num, vec_data, vec_size, exec_mode, tsint_num);	/*rpc truncates to word boundary */	

	if (ev_PT_errors (r_status, EV_PT_GET_FLAT, __FILE__, __LINE__));
	else
	    fprintf (evH_file, "%s returned FALSE\n", EV_NS(err_msg));
	
	evH_memcopy (vec_data_c, v_data_c, vec_s, byte_per_column, num_column);
	v_data_c += vec_s;
	if (TR_DEBUG (HARDWARE_SUPPORT, BIT_14, 0)) {
	    fprintf (evH_file, "**count_1k = %d, status :%d(decimal), %x(hex)\n", count_1k, r_status, r_status); // 32_to_64_porting
	    fprintf (evH_file, "Contents of ev_PT_get_flat: \n");
	    int *vector = (int *) vec_data;
	    for (int temp_count1 = 0; temp_count1 < vec_size / 4; temp_count1++)
		fprintf (evH_file, "temp_count1 = %d, data = %08x ", temp_count1, vector[temp_count1]);
	    fprintf (evH_file, "\n\n");
	}
    }
    if (TR_DEBUG (HARDWARE_SUPPORT, BIT_14, 0)) {
	fprintf (evH_file, "ERR_MSG: %s, status :%d(decimal), %x(hex)\n", EV_NS(err_msg), r_status, r_status); // 32_to_64_porting
	fprintf (evH_file, "Contents of ev_PT_get_flat: \n");
	int *vector = (int *) vector_data;
	for (int temp_count1 = 0; temp_count1 < size / 4; temp_count1++)
	    fprintf (evH_file, "temp_count1 = %d, data = %08x ", temp_count1, vector[temp_count1]);
	fprintf (evH_file, "\n\n");
    }
}

/* ***************************************************************************** */
EvH_Pattern::
EvH_Pattern ():pid1 (0), pid2 (0), offset1 (0), offset2 (0), number_of_pins (0), number_of_hfm_pins(0), number_of_vectors (1),
display_vectors (1), evh_vectors_error (0), stop_loc_not_label (FALSE), start_loc_not_label (FALSE), vectors (NULL), cpm_vectors (NULL), 
vectors1 (NULL), vectors2 (NULL), vector_len (0), period_map (NULL), pin_list_array (NULL), hfm_pin_list_array(NULL), period_map_aux (NULL), 
wid_memory (NULL), wid_memory_aux (NULL), vx_trigger (NULL), wid_size (0), stop_length (1), start_length (strlen (evH_db_com.tokens[2])),
StartLabel (evH_db_com.tokens[2]), StopLabel (evH_db_com.tokens[3]), header_start_offset (1),
label_field_length (1), OutputTPAUsed (1), X2present (0), context (NULL), LabelPattern (NULL), num_hfm_pins (0),
segment_pin_list_array (NULL), segment_number_of_pins (NULL), number_of_segments (0), segen2_data (0)
{
    if (TR_DEBUG (HARDWARE_SUPPORT, BIT_29, 0)) {
	fprintf (evH_file, "*********** DEBUG DATA ONLY  **********\n");
	X2present = 1;
    }
    fmt0_pin = ~0;
    if (TR_DEBUG (HARDWARE_SUPPORT, BIT_7 | BIT_8, 0)) {
	fprintf (evH_file, "Please set: bits -h hardware_support 80\n");
    if ((TR_DEBUG (HARDWARE_SUPPORT, BIT_8, 0)) && (TR_DEBUG (HARDWARE_SUPPORT, BIT_7, 0))) {
	   fprintf (evH_file, "*********** DEBUG MODE ONLY  **********\n** DATA IS FROM TSINT STARTING AT PIN 768 **\n");
	   fmt0_pin = -1-768; // used to read TSINT data from upper  pins
	   }
    else if (TR_DEBUG (HARDWARE_SUPPORT, BIT_8, 0)) {
	   fprintf (evH_file, "*********** DEBUG MODE ONLY  **********\n** DATA IS FROM TSINT STARTING AT PIN 512 **\n");
	   fmt0_pin = -1-512; // used to read TSINT data from upper 512 pins
	   }
    else {
	   fprintf (evH_file, "*********** DEBUG MODE ONLY  **********\n** DATA IS FROM TSINT STARTING AT PIN 256 **\n");
	   fmt0_pin = -1-256; // used to read TSINT data from upper 256 pins
       }
    }

    int error_val = TR_NO_INT;
    present_pat_start = -1;
    present_pat_stop = -1;
    start_address = -1;

    APGpresent = FALSE;

    domain_value = 0;
    int error;
    cpm_start = tr_read_int (TPA_0, IGSTART, ~0, &error_val);
    segen_data = (tr_read_int (TPA_0,SEGEN, ~0 , &error_val) & EVr_SEGEN_DATA_MASK); // Save for restore 
    ts_pin_domain = new int[MAX_DOMAIN];
    for( int i = 0;i < MAX_DOMAIN;i++)
      ts_pin_domain[i] = -2;
    int reg_value = 0;
    for(int tester_ch = 0;tester_ch < MAX_TESTER_PINS;(tester_ch = tester_ch + 16)) {
      int tch_pgid = -1 - tester_ch;
      reg_value = (tr_read_int(TPA_0,SEGID,tch_pgid,&error) & 0x0000000F );
      switch(reg_value) {
      case 0: 
	if(ts_pin_domain[0] == -2)
	  ts_pin_domain[0] = tch_pgid;
	break;
      case 1: 
	if(ts_pin_domain[1] == -2)
	  ts_pin_domain[1] = tch_pgid;
	break;
      case 2: 
	if(ts_pin_domain[2] == -2)
	  ts_pin_domain[2] = tch_pgid;
	break;
      case 3: 
	if(ts_pin_domain[3] == -2)
	  ts_pin_domain[3] = tch_pgid;
	break;
      case 4: 
	if(ts_pin_domain[4] == -2)
	  ts_pin_domain[4] = tch_pgid;
	break;
      case 5: 
	if(ts_pin_domain[5] == -2)
	  ts_pin_domain[5] = tch_pgid;
	break;
      case 6: 
	if(ts_pin_domain[6] == -2)
	  ts_pin_domain[6] = tch_pgid;
	break;
      case 7: 
	if(ts_pin_domain[7] == -2)
	  ts_pin_domain[7] = tch_pgid;
	break;
      }
    }
}

/* ***************************************************************************** */
#define EVh_Delete(pntr)	if (pntr != NULL) { delete pntr; pntr = NULL; }
#define EVh_ArrDelete(pntr)	if (pntr != NULL) { delete [] pntr; pntr = NULL; }

EvH_Pattern::
~EvH_Pattern ()
{
    EVh_ArrDelete (vectors);
    EVh_Delete (cpm_vectors);
    EVh_Delete (vectors1);
    EVh_Delete (vectors2);
    EVh_ArrDelete (period_map);
    EVh_ArrDelete (period_map_aux);
    EVh_ArrDelete (wid_memory);
    EVh_ArrDelete (wid_memory_aux);
    EVh_ArrDelete (vx_trigger);
    /*  free ( pin_list_array );  - Do not free- This gets freed up when Pin_Group is destructed */
    /*  free ( StartLabel );      - Do not free- This is a pointer to a global variable */
    /*  free ( StopLabel );       - Do not free- This is a pointer to a global variable */
    tr_write_int (IGSTART, ~0, cpm_start, TR_SECURITY_CODE);
    tr_write_int(SEGEN, ~0, (segen_data | EVr_SEGEN_WRITE_BIT), TR_SECURITY_CODE); //restore 
    EVh_Delete (context);
    
    //>>free Pin_Group object
    Pin_Group.Deallocate();
    //<<
}

/* ***************************************************************************** */

int EvH_Pattern::
GetNumDisplayVectors ()
{
//    if ((X2present) && (LabelPattern != NULL) && !start_loc_not_label && stop_loc_not_label) {
//    	ExecutionContextSet1 ExecCxt (EVP_ExecuteDVM);
//    	int dummyx, x2_ref, x2_to;
//	(void) LabelPattern -> GetDestAddr (offset1, x2_ref, dummyx);
//	(void) LabelPattern -> GetDestAddr (offset2, dummyx, x2_to);
//	int num_vecs = x2_to - x2_ref + 1;	/* one extra to get the end points */
//	    return num_vecs;
//    }
    if ((!start_loc_not_label) && (LabelPattern != NULL)) {
	const char *PatName = LabelPattern -> GetFullName ();
	if (PatName != NULL) {
	    start_length = stop_length = strlen (PatName);
	    StartLabel = StopLabel = (char *)PatName;
	}
    }
    if (start_loc_not_label)
	return number_of_vectors;
    return offset2 - offset1 + 1;
}

/* ***************************************************************************** */

int EvH_Pattern::
GetOffset (int offset)
{
    return offset;
}

/* ***************************************************************************** */
/* Given a memory location and a memory type, this will return the PID (Pattern Id)
   and offset into that PID of the location */

static int evH_GetPID (int Location, ev_PT_patt_types mem_type, int &offset)
{
    int xType = EVr_DPM_REV_LOOKUP;
    switch (mem_type) {
	    case EVr_CPM:
		    xType = EVr_CPM_REV_LOOKUP;
		    break;
	    case EVr_APG:
		    xType = EVr_APG_REV_LOOKUP;
		    break;
	    case EVr_DPM:
		    break;
	    default:
		    return 0;
    }
    int Pid = ev_PT_size (TPA_0, xType, Location, &offset, NULL);
	return Pid;
}

/* ***************************************************************************** */
#define EVh_MAX_PATTERNS	32768
static EVP_ExecutionMode evH_FindExecMode (int Pid, int &start, int &stop)
{
  BaseSymbol *patts[EVh_MAX_PATTERNS];
  int NumOfPatts = EV_GetObjectPtrList (patts, EVh_MAX_PATTERNS, EV_TI_PATTERN);

  for (int ii = 0; ii < NumOfPatts; ii++) {
    EVO_TIPattern *Pat = (EVO_TIPattern *) patts[ii];
    if (Pat != NULL) {
      PatternLV* patlv = Pat->GetPatternLV(Pid);
      if (patlv != NULL)
	{
	    start = 0;
	    int NumVecs = patlv -> NumVectors();
	    stop = start + NumVecs - 1;
	    // PatternMode patterns do not use the context to get the LoadVariation
	    // thus the exec_mode from the iterator may not be the same as the 
	    // execmode of the pattern.
	    return patlv->GetPatternType().GetDataRatio();
	}
    }
  }
  start = stop = 0;
  return EV_CURTP -> GetExecutionContext ();
}

/* ***************************************************************************** */
static EVP_ExecutionMode evH_GetExecMode (EVO_TIPattern *Pat)
{
  tr_assert (Pat != NULL);
  EVP_ExecutionMode present_cxt = EV_CURTP -> GetExecutionContext ();

#if 0
  if (Pat -> GetPID (FALSE) > 0)
    return present_cxt;			/* default to active if it's loaded */
    
  EVP_ExecModeIterator ExecModes;
  while (ExecModes.Next())
    {
      EVP_ExecutionMode exec_mode = ExecModes.GetExecMode();
      if (exec_mode != present_cxt) {
	ExecutionContextSet Cxt (exec_mode);
	if (Pat -> GetPID (FALSE) > 0)
	  return exec_mode;
      }
    }
#endif

  return present_cxt;
}

/* ***************************************************************************** */

int EvH_Pattern::
evh_GetStartLoc (char *token)
{
    TR_DEBUG1 (HARDWARE_SUPPORT, BIT_1, FALSE, "enter evh_GetStartLoc, token %s", token);
    if (evH_GetAutoGenVec (token, pid1, offset1)) {
	pid2 = pid1;
	offset2 = offset1;
    }
    else {
	Expr start_label (token);
	TR_DEBUG0 (HARDWARE_SUPPORT, BIT_1, FALSE, "after Expr start_label");
	EV_Plid Start_Label = start_label.GetPlid ();
	TR_DEBUG0 (HARDWARE_SUPPORT, BIT_1, FALSE, "after GetPlid");
	if (Start_Label.Valid ()) {
	    int present_nest_level = EV_CURTP -> GetExecNestLevel ();
	    LabelPattern = (EVO_TIPattern *) TR_FindSymbol (Start_Label.PatObjName ());
	    tr_assert (LabelPattern != NULL);
	    EVP_ExecutionMode PatCxt = evH_GetExecMode (LabelPattern);
	    if (PatCxt != EV_CURTP -> GetExecutionContext ()) {
		context = new ExecutionContextSet (PatCxt);	/* cause it to change to pattern's mode */
	    }
	    X2present = 0;
            if (PatCxt >= EVP_ExecuteDVM)
		X2present = 1;
	    pid1 = pid2 = Start_Label.Pid ();
	    offset1 = offset2 = Start_Label.Vector ();
	    TR_DEBUG2 (HARDWARE_SUPPORT, BIT_1, FALSE, "Start_Label Pid = %d  Vector =  %d", pid1, offset1);
	}
	else {
	    evH_display_error (token, "Invalid start location");
	    return (1);
	}
    }

    if (pid1 == 0) {
	evH_display_error (token, "Pattern location not loaded");
	return (1);
    }
    return (0);
}
/* ***************************************************************************** */
int EvH_Pattern::
evh_GetStopLoc (char *token, int &loc_not_label)
{
    if (evH_GetAutoGenVec (token, pid2, offset2) == FALSE) {
	EV_Plid Stop_Label;
	Expr stop_label (token);
	switch (stop_label.GetFundementalType ()) {
	case EXPR_REAL:
	    {
		loc_not_label = TRUE;
		pid2 = pid1;
		int delta = stop_label.GetIntValue ();
		offset2 = offset1 + delta - 1;
		TR_DEBUG2 (HARDWARE_SUPPORT, BIT_1, FALSE, "A Scalor Value was encountered, offset2 = %d, offset1 = %d", offset2, offset1);
		break;
	    }
	case EXPR_PAT_LABEL:
	    {
		Stop_Label = stop_label.GetPlid ();
		if (Stop_Label.Valid ()) {
		    pid2 = Stop_Label.Pid ();
		    offset2 = Stop_Label.Vector (EVL_UseAsStop);
		    /*fprintf( stderr, "END Offset = %d\n", offset2 ); */
		}
		else {
		    evH_display_error (token, "Invalid stop location");
		    return (1);
		}
		TR_DEBUG2 (HARDWARE_SUPPORT, BIT_1, FALSE, "Stop_Label Pid = %d  Vector =  %d", pid1, offset1);
	    }
	}
    }
    if (pid2 == 0) {
	evH_display_error (token, "Pattern location not loaded");
	return (1);
    }

    if ((offset2 - offset1) < 0) {
	evH_display_error (" ", "Number of Vectors requested is less than one");
	return (1);
    }
    return (0);
}
/* ***************************************************************************** */
int EvH_Pattern::
GetTsPin ()
{

    domain_value = 0;
    ts_pin = -1;
    if(TSINT_NUM != -1)
      if ((TSINT_NUM > 0) && (TSINT_NUM < 64)) 
	ts_pin = -1- (TSINT_NUM*16);
      else if ((DOMAIN_NUM >= 0) && (DOMAIN_NUM < MAX_DOMAIN))
	{	
	  switch(DOMAIN_NUM){
	  case 0:domain_value = 0x1;
	    ts_pin = ts_pin_domain[0];
	    break;
	  case 1: domain_value = 0x2;
	    ts_pin = ts_pin_domain[1];
	    break;
	  case 2: domain_value = 0x4;
	    ts_pin = ts_pin_domain[2];
	    break;
	  case 3: domain_value = 0x8;
	    ts_pin = ts_pin_domain[3];
	    break;
	  case 4: domain_value = 0x10;
	    ts_pin = ts_pin_domain[4];
	    break;
	  case 5: domain_value = 0x20;
	    ts_pin = ts_pin_domain[5];
	    break;
	  case 6: domain_value = 0x40;
	    ts_pin = ts_pin_domain[6];
	    break;
	  case 7: domain_value = 0x80;
	    ts_pin = ts_pin_domain[7];
	    break;
	  }
	  tr_write_int(SEGEN, ~0, (domain_value | EVr_SEGEN_WRITE_BIT), TR_SECURITY_CODE);
	}
      else {  // DOMAIN_NUM < 0
	// Use the first pin of the pin list as ts_pin
	ev_SiteNumber site_num = EV_CURTP -> GetDisplayableSite ();
	EV_Pgid pin_used = ((EV_Pgid)(pin_list_array[0]));
	int tester_chan = pin_used.GetTCNum (site_num);
	ts_pin = ~tester_chan;
      }
    return ts_pin;
}

/* ***************************************************************************** */
static int evH_InX2Mode () // returns 1 in DVM and 0 in SVM mode
{
    int error = 0;
    int ExecModeVal = tr_read_int (TPA_0, EXECMODE, ~0, &error);
    return (ExecModeVal > 0 ?  1 : 0);

}

/* ***************************************************************************** */
int EvH_Pattern::
GetX2present (int vec_number, ev_PT_patt_types mem_type, boolean reset_pid1)
{
  boolean X2mode = FALSE;
  int pat_offset = -1;
  int present_pid = -2;
  if (present_pat_start == -1) {
    // 0th pid is an invalid pattern. Set to Vx125 and only cache the current vector such that the 
    // effect is limited to the current vector in question only.
    if (pid1 == 0) {
      present_ExecMode = EVP_ExecuteNormal;
      present_pat_start = vec_number+offset1;
      present_pat_stop = vec_number+offset1;
    }
    else if (pid1 < 0) {
      if (mem_type == EVr_ATTR) return FALSE;    // if absolute loc specified, only normal mode is used

      int local_pid1 = pid1;
      start_address = offset1;
      if (EV_CURTP->IsUserTypeProgram ())  // do not check for diagnostic programs
	  local_pid1 = evH_GetPID (vec_number+start_address, mem_type, pat_offset);

      if (local_pid1 == 0) {
        present_ExecMode = EVP_ExecuteNormal;
        present_pat_start = vec_number+start_address;
        present_pat_stop = vec_number+start_address;
      } else {
        present_ExecMode = evH_FindExecMode(local_pid1, present_pat_start, present_pat_stop); 
      }
      if (reset_pid1) pid1 = local_pid1;
    }
    else {
      present_ExecMode = evH_FindExecMode(pid1, present_pat_start, present_pat_stop); 
      start_address = present_pat_start;
    }
  }

  if (((vec_number + start_address) >=  present_pat_start) && ((vec_number + start_address) <=  present_pat_stop)) return present_ExecMode;

  TR_DEBUG1 (HARDWARE_SUPPORT, BIT_3, FALSE, "pat_offset = %d", pat_offset);
  if (EV_CURTP->IsUserTypeProgram())  // do not check for diagnostic programs
      present_pid = evH_GetPID (vec_number+start_address, mem_type, pat_offset);

  TR_DEBUG2 (HARDWARE_SUPPORT, BIT_3, FALSE, "After evH_GetPID present_pid = %d, pat_offset = %d", present_pid, pat_offset);
  if (present_pid == 0) {
     present_ExecMode = EVP_ExecuteNormal;
     present_pat_start = vec_number+start_address;
     present_pat_stop = vec_number+start_address;
  } 
  else {
     present_ExecMode = evH_FindExecMode(present_pid, present_pat_start, present_pat_stop); 
  }
  
  return present_ExecMode;
}


/* ***************************************************************************** */
ev_tpa_num EvH_Pattern::
evH_get_fmt0_tpa ()
{
    if (TR_DEBUG (HARDWARE_SUPPORT, BIT_31, 0)) {
	if (OutputTPAUsed)
	    fprintf (evH_file, "** Using TPA_1 for format_0 register read/write**\n");
	OutputTPAUsed = 0;
	return TPA_1;
    }
    if (TR_DEBUG (HARDWARE_SUPPORT, BIT_30, 0)) {
	if (OutputTPAUsed)
	    fprintf (evH_file, "** Using TPA_0 and TPA_1 for format_0 register read/write**\n");
	OutputTPAUsed = 0;
	return (ev_tpa_num) (TPA_1 | TPA_0);
    }

    return TPA_0;
}
/* ***************************************************************************** */
void EvH_Pattern::
OutputPatternLabel (int loc, int X2cycle, ev_PT_patt_types pattern_memory, int OutputDivBy2Addr)
{
    ev_PT_patt_types mem_type = pattern_memory;
    if (start_loc_not_label) {
	int user_loc = offset1 + loc;
	    
	if (OutputDivBy2Addr) {
	    if (X2cycle == 1)
		user_loc *= 2;
	    else if (X2cycle == 2)
		user_loc = (user_loc * 2) + 1;
	}

	if (label_field_length == 18)
	    fprintf (evH_file, "%8d(%08X)", user_loc, user_loc);
	else
	    fprintf (evH_file, "%5d(%04X)", user_loc, user_loc);
	}
	else {
	    if (StartLabel == StopLabel) {
		int ActOffset = offset1 + loc;
		int real_offset = GetOffset (ActOffset);
		if (real_offset == 0)
		    fprintf (evH_file, "%s       ", EV_NS(StartLabel));
		else
		    fprintf (evH_file, "%s + %-3d ", EV_NS(StartLabel), real_offset);
		for (int s = start_length + 7; s < (label_field_length); s++)
		    fprintf (evH_file, " ");
	    }
	    else if (loc == 0) {
		fprintf (evH_file, "%s ", EV_NS(StartLabel));
		for (int s = start_length + 1; s < (label_field_length); s++)
		    fprintf (evH_file, " ");
	    }
	    else if ((loc == (number_of_vectors - 1)) && (!stop_loc_not_label)) {
		fprintf (evH_file, "%s ", EV_NS(StopLabel));
		for (int s = stop_length + 1; s < (label_field_length); s++)
		    fprintf (evH_file, " ");
	    }
	    else {
/****output label + offset here and modify the following ********/
		int ActOffset = offset1 + loc;
		int real_offset = GetOffset (ActOffset);
		fprintf (evH_file, "%s + %-3d ", EV_NS(StartLabel), real_offset);
		for (int s = start_length + 7; s < (label_field_length); s++)
		    fprintf (evH_file, " ");
	    }
	}

    if (X2cycle != 0) {
    	switch (X2cycle) {	      
	case 1:
	  fprintf (evH_file, "   "); // space for first vector of DVM
	    break;
	case 2:
	  fprintf (evH_file, "__ "); // underscore for second vector of DVM
	    break;
	default:
	    if ((loc + offset1) & 1)
		fprintf (evH_file, "__ ");
	    else
		fprintf (evH_file, "   ");
	}
    }
    else
      fprintf (evH_file, "   ");

}
/* ***************************************************************************** */
void EvH_Pattern::
OutputHfmPatternLabel (int loc, int X2cycle, ev_PT_patt_types pattern_memory, int OutputDivBy2Addr)
{
    ev_PT_patt_types mem_type = pattern_memory;
    if (start_loc_not_label) {
	int user_loc = offset1 + loc;
	    
	if (OutputDivBy2Addr) {
	    if (X2cycle == 1)
		user_loc *= 2;
	    else if (X2cycle == 2)
		user_loc = (user_loc * 2) + 1;
	}

	if (label_field_length == 18)
	    fprintf (evH_file, "%8d(%08X)", user_loc, user_loc);
	else
	    fprintf (evH_file, "%5d(%04X)", user_loc, user_loc);
	}
	else {
	    if (StartLabel == StopLabel) {
		int ActOffset = offset1 + loc;
		int real_offset = GetOffset (ActOffset);
		if (real_offset == 0)
		    fprintf (evH_file, "%s       ", EV_NS(StartLabel));
		else
		    fprintf (evH_file, "%s + %-3d ", EV_NS(StartLabel), real_offset);
		for (int s = start_length + 7; s < (label_field_length); s++)
		    fprintf (evH_file, " ");
	    }
	    else if (loc == 0) {
		fprintf (evH_file, "%s ", EV_NS(StartLabel));
		for (int s = start_length + 1; s < (label_field_length); s++)
		    fprintf (evH_file, " ");
	    }
	    else if ((loc == (number_of_vectors - 1)) && (!stop_loc_not_label)) {
		fprintf (evH_file, "%s ", EV_NS(StopLabel));
		for (int s = stop_length + 1; s < (label_field_length); s++)
		    fprintf (evH_file, " ");
	    }
	    else {
/****output label + offset here and modify the following ********/
		fprintf (evH_file, "%s + %-3d ", EV_NS(StartLabel), loc);
		for (int s = start_length + 7; s < (label_field_length); s++)
		    fprintf (evH_file, " ");
	    }
	}
}


/* ***************************************************************************** */
boolean EvH_Pattern::
IsMultiSegment ()
{
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, " This function has not been updated for UDIG.", NULL, __FILE__, __LINE__);
    return FALSE;
  
}



/* ***************************************************************************** */
boolean EvH_Pattern::
CreateSegmentPinLists ()
{
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, " This function has not been updated for UDIG.", NULL, __FILE__, __LINE__);
  return TRUE;

}


/* ***************************************************************************** */
boolean EvH_Pattern::
CreateSegmentPinGroup (EV_Pgid &NewPGroup, int segment)
{
  if (segment >= number_of_segments)
    return FALSE;

  int pin_num = 0;
  for (pin_num = 0; pin_num < segment_number_of_pins[segment]; pin_num++) {
    EV_Pgid pin = ((EV_Pgid) (segment_pin_list_array[segment][pin_num]));
    NewPGroup += pin;
  }
  return TRUE;
}


/* ***************************************************************************** */
int EvH_Pattern::
WriteVSegEn (int segment)
{
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, " This function has not been updated for UDIG.", NULL, __FILE__, __LINE__);
     return 0;
}



/* ***************************************************************************** */
void EvH_Pattern::
StoreSegEn ()
{
  int error = 0;
  segen2_data = (tr_read_int (TPA_0, SEGEN, ~0, &error) & EVr_SEGEN_DATA_MASK);
}


/* ***************************************************************************** */
void EvH_Pattern::
WriteSegEn ()
{
  tr_write_int (SEGEN, ~0, segen2_data | EVr_SEGEN_WRITE_BIT, TR_SECURITY_CODE);
}


/* ***************************************************************************** */
void EvH_Pattern::
GetHfmPinInfo (EV_Pgid &NewPGroup)
{
  // VX6 emulates DMM using TMM.  Use this to determine if DMM or TMM
  const int EVP_DMM_FATSPTR_MAP = 0xAA00;

  // Iterate thru the list of pins and get the pin information
  int error = 0;
  int tester_chan = 0;
  char pin_mode = 0;
  boolean ddr_mode = FALSE;
  int num_pins = 0;
  ev_SiteNumber site_num = EV_CURTP -> GetDisplayableSite ();
  for (num_pins = 0; num_pins < number_of_pins; num_pins++) {
    EV_Pgid pin_used = ((EV_Pgid)(pin_list_array[num_pins]));
    tester_chan = pin_used.GetTCNum (site_num);
    pin_mode = ((tr_read_int (TPA_0, TGMODE, ~tester_chan, &error) >> 10) & 0xF);  // tg mode
//     Update FX1 code here    
//     ddr_mode = (boolean)(((tr_read_int (TPA_0, PEDIFF, ~tester_chan, &error) >> 16) & 0x3) == 0x3);  // ddr mode for source sync
    // check if this is TMM or DMM
    if ((pin_mode & 0xE) == 0x8) { // TMM Mode
	int32 fatsptr = tr_read_int (TPA_0, FATSPTR, ~tester_chan, &error);
	if (((fatsptr >> 7) & 0xFFFF) == EVP_DMM_FATSPTR_MAP) { // Make it DMM
	    char new_pin_mode = 0xC | (pin_mode & 0x1);  // Get the MUX bit
	    pin_mode = new_pin_mode;
	}
    }

    // If DDR mode then check if mode2, mode3 or mode4.
    // If PEBIBBCT SS bit is set then mode3 or mode4
    // If mode3 or mode4, set the InvMode based on PEBIBBCT INV bit.
    boolean inv_mode = FALSE;
    if (ddr_mode == TRUE) {
//       Update FX1 code here      
// 	char ss_mode = (tr_read_int (TPA_0, PEBIBBCT, ~tester_chan, &error) & 0x7);  // source sync mode
// 	if ((ss_mode & 0x4) == 0x4) {  // mode3 or mode4
// 	    inv_mode = (boolean)((ss_mode & 0x2) == 0x2);
// 	}
// 	else { // mode2 so no swizzling.
// 	    ddr_mode = FALSE;
// 	}
    }

    // Set the flags accordingly.
    unsigned32 ss_flags = EVH_SS_NONE;
    if (ddr_mode) ss_flags |= EVH_SS_DDR_MODE;
    if (inv_mode) ss_flags |= EVH_SS_INV_MODE;
    
    HfmPins[num_pins].Chan = tester_chan;
    HfmPins[num_pins].MateChan = tester_chan + ((tester_chan & 0x1) ? -1 : 1);
    HfmPins[num_pins].PinMode = pin_mode; 
    HfmPins[num_pins].SSFlags = ss_flags;
    HfmPins[num_pins].TG1_Data = 0;
    HfmPins[num_pins].TG2_Data = 0;
    HfmPins[num_pins].TG3_Data = 0;
    HfmPins[num_pins].TG4_Data = 0;
    HfmPins[num_pins].MateBit3 = 0;
    HfmPins[num_pins].MateBit4 = 0;
    HfmPins[num_pins].MateBit5 = 0;
  }
  num_hfm_pins = num_pins;

  // Iterate thru HfmPins and see how many have mates in the list
  for (num_pins = 0; num_pins < num_hfm_pins; num_pins++) {
    if ((HfmPins[num_pins].SSFlags & EVH_MATE_IN_LIST) != EVH_MATE_IN_LIST) {
      // Need to find mating pin
      int mate_chan = HfmPins[num_pins].MateChan;
      for (int idx = 0; idx < num_hfm_pins; idx++) {
	if (mate_chan == HfmPins[idx].Chan) {
	  // Found mating pin in list so mark them both
	  HfmPins[idx].SSFlags |= EVH_MATE_IN_LIST;
	  HfmPins[num_pins].SSFlags |= EVH_MATE_IN_LIST;
	  break;
	}
      }
    }
  }

  // Lets make a new Pgid that has all the existing channels plus the channels
  // we need.
  int max_num_pins = num_hfm_pins;
  for (num_pins = 0; num_pins < max_num_pins; num_pins++) {
    if ((HfmPins[num_pins].SSFlags & EVH_MATE_IN_LIST) != EVH_MATE_IN_LIST) {
      // Add new pin to end of list
      int this_chan = HfmPins[num_pins].Chan;
      int other_chan = (this_chan & 1) ? (this_chan - 1) : (this_chan + 1);

      // If DDR mode then check if mode3 or mode4.
      // If PEBIBBCT SS bit is set then mode3 or mode4
      // If mode3 or mode4, set the INVMode based on PEBIBBCT INV bit.
      ddr_mode = (boolean)((HfmPins[num_pins].SSFlags & EVH_SS_DDR_MODE) == EVH_SS_DDR_MODE);
      boolean inv_mode = FALSE;
      if (ddr_mode == TRUE) {
// 	Update FX1 code here 	
// 	  char ss_mode = (tr_read_int (TPA_0, PEBIBBCT, ~other_chan, &error) & 0x7);  // source sync mode
// 	  if ((ss_mode & 0x4) == 0x4) {  // mode3 or mode4
// 	      inv_mode = (boolean)((ss_mode & 0x2) == 0x2);
// 	  }
      }

      // Set the flags acordingly.
      unsigned32 ss_flags = EVH_MATE_IN_LIST;
      if (ddr_mode) ss_flags |= EVH_SS_DDR_MODE;
      if (inv_mode) ss_flags |= EVH_SS_INV_MODE;
   
      EV_Pgid new_pgid;
      new_pgid.Allocate ();
      new_pgid += TCH(other_chan);
      NewPGroup += new_pgid;
      HfmPins[num_hfm_pins].Chan = other_chan;
      HfmPins[num_hfm_pins].MateChan = this_chan;
      HfmPins[num_hfm_pins].PinMode = HfmPins[num_pins].PinMode;
      HfmPins[num_hfm_pins].SSFlags = ss_flags;
      HfmPins[num_hfm_pins].TG1_Data = 0;
      HfmPins[num_hfm_pins].TG2_Data = 0;
      HfmPins[num_hfm_pins].TG3_Data = 0;
      HfmPins[num_hfm_pins].TG4_Data = 0;
      HfmPins[num_hfm_pins].MateBit3 = 0;
      HfmPins[num_hfm_pins].MateBit4 = 0;
      HfmPins[num_hfm_pins].MateBit5 = 0;
      num_hfm_pins++;
    }
  }

  // Create new pin list
  if (NewPGroup.Valid ())
    hfm_pin_list_array = NewPGroup.GetPinList (number_of_hfm_pins); 
}


/* ***************************************************************************** */
void EvH_Pattern::
DisplayHfmTgLabel (int tg_num, int X2Cycle)
{
  // if tg_num != 0 then need to add white space to align TG numbers
  char * white_space = new char[header_start_offset + 20];
  int aa = 0;
  if(X2Cycle != 2) {
    if (tg_num != 0) {
      for (aa = 0; aa < header_start_offset; aa++)
	white_space[aa] = ' ';
      white_space[aa] = '\0';
    }
    else {
      for (aa = 0; aa < 3; aa++)
	white_space[aa] = ' ';
      white_space[aa] = '\0';
      }
   }
  else {
    if (tg_num == 0) {
      for (aa = 0; aa < header_start_offset - label_field_length; aa++)
	white_space[aa] = ' ';
      white_space[aa] = '\0';
    }
    else if (tg_num == 3) {
      for (aa = 0; aa < header_start_offset - 2; aa++)
	white_space[aa] = ' ';
      for (; aa < header_start_offset; aa++)
	white_space[aa] = '_';
      white_space[aa] = '\0';
    }
    else {
      for (aa = 0; aa < header_start_offset; aa++)
	white_space[aa] = ' ';
      white_space[aa] = '\0';
    }     
  }

  fprintf (evH_file, "%s TG%d ", white_space, tg_num+1);

  delete []white_space;
}


/* ***************************************************************************** */
void EvH_Pattern::
GetNaData (char pin_mode, char vec_data, unsigned32 na_data, char &tg4_data)
{
  char shift_num = 0;
  switch (pin_mode) {
    case 0x8:  // TMM Mode
      shift_num = (vec_data & 0x38) >> 3;
      break;

  case 0x9: // TMM Mux Mode
    // vec_data is in the form VDB[5],VDA[4],VDA[3] for odd chan
    // or VDA[5],VDB[4],VDB[3] for even chan
    {     
      shift_num = vec_data & 0x7;
    }
    break;

  case 0xC:  // DMM Mode
  case 0xD:  // DMM Mux Mode
    {
      // Need bits 5, 2, 3 of vector data with bit 3 being LSB.
      shift_num = (vec_data & 0x8) >> 3;
      shift_num |= (vec_data & 0x4) >> 1;
      shift_num |= (vec_data & 0x20) >> 3;
    }
    break;

    default:
    break;
  };
  tg4_data = (na_data & (0x3 << (shift_num * 2))) >> (shift_num * 2);
}


/* ***************************************************************************** */
void EvH_Pattern::
GetTGData (int pin_number, int tg_num, char vec_data)
{
  // Need the TGENZT spec to check that the correct bits are 
  // being used for TGs.

  char pin_mode = HfmPins[pin_number].PinMode;
  boolean odd_chan = (boolean) (HfmPins[pin_number].Chan & 0x1);
  char tg1_data = 0;
  char tg2_data = 0;
  char tg3_data = 0;
  char tg4_data = 0;

  switch (pin_mode) {
  case 0x0:  // Normal Mode
  case 0x1:  // Normal Mux Mode
    {
      switch (tg_num) {
      case 0:  // TG1
	tg1_data = vec_data & 0x3;
	HfmPins[pin_number].TG1_Data = tg1_data;
	break;

      case 1:  // TG2
	tg2_data = vec_data & 0x3;
	HfmPins[pin_number].TG2_Data = tg2_data;
	break;

      case 2:  // TG3
	tg3_data = vec_data & 0x3;
	HfmPins[pin_number].TG3_Data = tg3_data;
	break;

      case 3:  // TG4
	tg4_data = vec_data & 0x3;
	HfmPins[pin_number].TG4_Data = tg4_data;
	break;

      default:
	break;
      }
    }
    break;

  case 0x8:  // QMM Mode
  case 0x9:  // QMM Mux Mode
    {
      switch (tg_num) {
      case 0:  // TG1
	  {  
	      if (odd_chan) {
		  tg1_data = vec_data & 0x1;
	      }
	      else {
		  tg1_data = vec_data & 0x1;
		  tg1_data |= (vec_data & 0x10) >> 3;
		  HfmPins[pin_number].MateBit4 = (vec_data & 0x10) >> 4;	    
	      }
	      HfmPins[pin_number].TG1_Data = tg1_data;
	  }
      break;

      case 1:  // TG2
	  {
	      if (odd_chan) {
		  tg2_data = (vec_data & 0x2) >> 1;
	      }
	      else {
		  tg2_data = (vec_data & 0x2) >> 1;
		  tg2_data |= (vec_data & 0x20) >> 4;
		  HfmPins[pin_number].MateBit5 = (vec_data & 0x20) >> 5;
	      }
	      HfmPins[pin_number].TG2_Data = tg2_data;
	  }
      break;

      case 2:  // TG3
	  {
	      if (odd_chan) {
		  tg3_data = (vec_data & 0x4) >> 2;
		  tg3_data |= (vec_data & 0x10) >> 3;
		  HfmPins[pin_number].MateBit4 = (vec_data & 0x10) >> 4;
	      }
	      else {
		  tg3_data = (vec_data & 0x4) >> 2;
	      }
	      HfmPins[pin_number].TG3_Data = tg3_data;
	  }
      break;

      case 3:  // TG4
	  {
	      if (odd_chan) {
		  tg4_data = (vec_data & 0x8) >> 3;
		  tg4_data |= (vec_data & 0x20) >> 4;
		  HfmPins[pin_number].MateBit5 = (vec_data & 0x20) >> 5;
	      }
	      else {
		  tg4_data = (vec_data & 0x8) >> 3;
	      }
	      HfmPins[pin_number].TG4_Data = tg4_data;
	  }
      break;

      default:
	break;
      }
    }
    break;

  case 0xC:  // TMM Mode
  case 0xD:  // TMM Mux Mode
    {
      switch (tg_num) {
      case 0:  // TG1
	tg1_data = (vec_data & 0x1);
	tg1_data |= (vec_data & 0x8) >> 2;
	HfmPins[pin_number].TG1_Data = tg1_data;
	break;

      case 1:  // TG2
	tg2_data = (vec_data & 0x2) >> 1;
	tg2_data |= (vec_data & 0x10) >> 3;
	HfmPins[pin_number].TG2_Data = tg2_data;
	break;

      case 2:  // TG3
	tg3_data = (vec_data & 0x4) >> 2;
	tg3_data |= (vec_data & 0x20) >> 4;
	HfmPins[pin_number].TG3_Data = tg3_data;
	break;

      case 3:  // TG4
	{
	  if (pin_mode == 0x8) { // TMM Mode
	  int error = 0;
	  unsigned32 na_data = (tr_read_int (TPA_0, FATSPTR, ~HfmPins[pin_number].Chan, &error) >> 7);
	  GetNaData (pin_mode, vec_data, na_data, tg4_data);
	  HfmPins[pin_number].TG4_Data = tg4_data;
	  }
	  else { // TMM Mux Mode
	    // want bits 3, 4, 5 of vec_data in mating bits
	    HfmPins[pin_number].MateBit3 = (vec_data & 0x8) >> 3;
	    HfmPins[pin_number].MateBit4 = (vec_data & 0x10) >> 4;
	    HfmPins[pin_number].MateBit5 = (vec_data & 0x20) >> 5;
	  }
	}
	break;

      default:
	break;
      }
    }
    break;


  default:
    break;

  }
}




/* ***************************************************************************** */
void EvH_Pattern::
ParseHfmVectorData (int vec_number)
{
  // split each vector data into TG data and display that data
  // tg_mode is the following:
  // 0 Normal
  // 1 QMM
  // 2 TMM
  // 3 DMM


  char vector_data = 0;

  // Go thru all pins that we got data for and get the TG data.
  for (int pin_number = 0; pin_number < number_of_hfm_pins; pin_number++) {
    vector_data = vectors[pin_number * vector_len + vec_number] & 0x3F;
    for (int tg_num = 0; tg_num < 4; tg_num++) {
      GetTGData (pin_number, tg_num, vector_data);
    }
  }

}


/* ***************************************************************************** */
int EvH_Pattern::
FindMateHfmPin (int mate_chan)
{
  int val = 0;
  for (int pin_number = 0; pin_number < num_hfm_pins; pin_number++) {
    if (mate_chan == HfmPins[pin_number].Chan) {
      val = pin_number;
      break;
    }
  }
  return val;

}


/* ***************************************************************************** */
void EvH_Pattern::
DisplayHfmVectorData (int tg_num, char period_ts)
{
  char new_period = (period_ts & 0xF) << 2;  // The upper 4 bits of the timeset.
  // Display TG Data
  for (int pin_number = 0; pin_number < number_of_pins; pin_number++) {
    char pin_mode = HfmPins[pin_number].PinMode;
    boolean odd_chan = (boolean) (HfmPins[pin_number].Chan & 0x1);
    boolean ddr_mode = (boolean) (HfmPins[pin_number].SSFlags & EVH_SS_DDR_MODE);
    int mate_pin_number = FindMateHfmPin (HfmPins[pin_number].MateChan);
    boolean inv_mode = (boolean) (HfmPins[pin_number].SSFlags & EVH_SS_INV_MODE);  // TRUE means drive channel mode4
    
    switch (pin_mode) {
    case 0x0:  // Normal Mode
    case 0x1:  // Normal Mux Mode
      {
	switch (tg_num) {
	case 0:  // TG1
	  fprintf (evH_file, "%02X ", HfmPins[pin_number].TG1_Data | new_period);
	  break;

	case 1:  // TG2
	  fprintf (evH_file, "%02X ", HfmPins[pin_number].TG2_Data | new_period);
	  break;

	case 2:  // TG3
	  fprintf (evH_file, "%02X ", HfmPins[pin_number].TG3_Data | new_period);
	  break;

	case 3:  // TG4
	  fprintf (evH_file, "%02X ", HfmPins[pin_number].TG4_Data | new_period);
	  break;

	default:
	  break;
	}
      }
    break;

    case 0x8:  // QMM Mode
    case 0x9:  // QMM Mux Mode
      {
	switch (tg_num) {
	case 0:  // TG1
	  {
	      if (ddr_mode) {
		  if (odd_chan) { 
		      char tg1_data = HfmPins[mate_pin_number].TG1_Data;
		      fprintf (evH_file, "%02X ", tg1_data | new_period);
		  }
		  else { 
		      if (inv_mode) { // even drive channel mode4
			  char tg1_data = HfmPins[mate_pin_number].TG1_Data;
			  tg1_data |= (HfmPins[pin_number].MateBit4 << 1);
			  fprintf (evH_file, "%02X ", tg1_data | new_period);
		      }
		      else {// source sync mode 3 even
			  fprintf (evH_file, "%02X ", HfmPins[pin_number].TG1_Data | new_period);
		      }
		  }
	      }
	      else {
		  if (odd_chan) {
		      char tg1_data = HfmPins[pin_number].TG1_Data;
		      tg1_data |= (HfmPins[mate_pin_number].MateBit4 << 1);
		      fprintf (evH_file, "%02X ", tg1_data | new_period);
		  }
		  else {
		      fprintf (evH_file, "%02X ", HfmPins[pin_number].TG1_Data | new_period);
		  }
	      }
	  }
	break;

	case 1:  // TG2
	    {
		if (ddr_mode) { 
		    if (odd_chan) { 
			char tg2_data = HfmPins[pin_number].TG2_Data;
			tg2_data |= (HfmPins[mate_pin_number].MateBit5 << 1);
			fprintf (evH_file, "%02X ", tg2_data | new_period);
		    }
		    else {  
			if (inv_mode) { // even drive channel mode4
			    fprintf (evH_file, "%02X ", HfmPins[pin_number].TG2_Data | new_period);
			}
			else {  // source sync mode3 even pin
			    char tg2_data = HfmPins[mate_pin_number].TG2_Data;
			    tg2_data |= (HfmPins[pin_number].MateBit5 << 1);
			    fprintf (evH_file, "%02X ", tg2_data | new_period);
			}
		    }
		}
		else {
		    if (odd_chan) {
			char tg2_data = HfmPins[pin_number].TG2_Data;
			tg2_data |= (HfmPins[mate_pin_number].MateBit5 << 1);
			fprintf (evH_file, "%02X ", tg2_data | new_period);
		    }
		    else {
			fprintf (evH_file, "%02X ", HfmPins[pin_number].TG2_Data | new_period);
		    }
		}
	    }
	break;

	case 2:  // TG3
	  {
	      if (ddr_mode) {
		  if  (odd_chan) { 
		      char tg3_data = HfmPins[mate_pin_number].TG3_Data;
		      tg3_data |= (HfmPins[pin_number].MateBit4 << 1);
		      fprintf (evH_file, "%02X ", tg3_data | new_period);
		  }
		  else { 
		      if (inv_mode) { // even drive channel mode4
			  fprintf (evH_file, "%02X ", HfmPins[mate_pin_number].TG3_Data | new_period);
		      }
		      else { // source sync mode3 even
			  char tg3_data = HfmPins[pin_number].TG3_Data;
			  tg3_data |= (HfmPins[mate_pin_number].MateBit4 << 1);
			  fprintf (evH_file, "%02X ", tg3_data | new_period);
		      }
		  }
	      }
	      else {
		  if (odd_chan) {
		      fprintf (evH_file, "%02X ", HfmPins[pin_number].TG3_Data | new_period);
		  }
		  else {
		      char tg3_data = HfmPins[pin_number].TG3_Data;
		      tg3_data |= (HfmPins[mate_pin_number].MateBit4 << 1);
		      fprintf (evH_file, "%02X ", tg3_data | new_period);
		  }
	      }
	  }
	break;

	case 3:  // TG4
	  {
	      if (ddr_mode) {
		  if (odd_chan) {
		      fprintf (evH_file, "%02X ", HfmPins[pin_number].TG4_Data | new_period);
		  }
		  else {
		      if (inv_mode) { // even drive channel
			  char tg4_data = HfmPins[pin_number].TG4_Data;
			  tg4_data |= (HfmPins[mate_pin_number].MateBit5 << 1);
			  fprintf (evH_file, "%02X ", tg4_data | new_period);
		      }
		      else // source sync mode3 even
			  fprintf (evH_file, "%02X ", HfmPins[mate_pin_number].TG4_Data | new_period);
		  }
	      }
	      else {
		  if (odd_chan) {
		      fprintf (evH_file, "%02X ", HfmPins[pin_number].TG4_Data | new_period);
		  }
		  else {
		      char tg4_data = HfmPins[pin_number].TG4_Data;
		      tg4_data |= (HfmPins[mate_pin_number].MateBit5 << 1);
		      fprintf (evH_file, "%02X ", tg4_data | new_period);
		  }
	      }
	  }
	break;

	default:
	  break;
	}
      }
    break;

    case 0xC:  // TMM Mode
    case 0xD:  // TMM Mux Mode
      {
	switch (tg_num) {
	case 0:  // TG1
	  fprintf(evH_file, "%02X ", HfmPins[pin_number].TG1_Data | new_period);
	  break;

	case 1:  // TG2
	  fprintf (evH_file, "%02X ", HfmPins[pin_number].TG2_Data | new_period);
	  break;

	case 2:  // TG3
	  fprintf (evH_file, "%02X ", HfmPins[pin_number].TG3_Data | new_period);
	  break;

	case 3:  // TG4
	  {
	    if (pin_mode == 0x8)  // TMM Mode
	      fprintf (evH_file, "%02X ", HfmPins[pin_number].TG4_Data | new_period);
	    else { // TMM Mux Mode
	      // Need to get tg4 data from both this pin and the mating vector data combined.
	      // vec_data is in the form VDA[3],VDB[5],VDA[4],VDB[3],VDA[5],VDB[4]
	      // the first 3 bits for the odd chan and the lower 3 bits for the even chan.
	      // For each pin, only need 3 bits from both pins vectors
	      // Change the order of the bits from MSB to LSB so the order is
	      // VDB[5],VDA[4], VDA[3] for the odd chan and VDA[5],VDB[4],VDB[3] for the even chan.
	      
	      char vec_data = HfmPins[mate_pin_number].MateBit3;
	      vec_data |= (HfmPins[mate_pin_number].MateBit4 << 1);
	      vec_data |= (HfmPins[pin_number].MateBit5 << 2);
	      
	      char tg4_data = 0;
	      int error = 0;
	      unsigned32 na_data = (tr_read_int (TPA_0, FATSPTR, ~HfmPins[pin_number].Chan, &error) >> 7);
	      GetNaData (pin_mode, vec_data, na_data, tg4_data);
	      fprintf (evH_file, "%02X ", tg4_data | new_period);
	    }
	  }
	  break;

	default:
	  break;
	}
      }
    break;


    default:
      break;

    }
  }
}


/* ***************************************************************************** */

void EvH_Pattern::
DisplayVectorData (int vec_number)
{
    for (int pin_number = 0; pin_number < number_of_pins; pin_number++)
	fprintf (evH_file, "%02X ", vectors[pin_number * vector_len + vec_number] & 0x3F);  
}



/* ***************************************************************************** */
void EvH_Pattern::
GetStartStopLoc (evh_memory memory_display)
{
    TR_DEBUG0 (HARDWARE_SUPPORT, BIT_2, FALSE, "GetStartStopLoc - Enter");
    Expr start_label (evH_db_com.tokens[2]);
    TR_DEBUG1 (HARDWARE_SUPPORT, BIT_3, FALSE, "label = %s", EV_NS(evH_db_com.tokens[2]));
    if ((strlen (evH_db_com.tokens[2]) != 0) && (start_label.GetFundementalType () == EXPR_REAL)) {
	pid2 = pid1 = EVr_PT_NO_PMID;
	offset2 = offset1 = start_label.GetIntValue ();
	TR_DEBUG1 (HARDWARE_SUPPORT, BIT_3, FALSE, "start label offset = %d", offset1);
	TR_DEBUG0 (HARDWARE_SUPPORT, BIT_3, FALSE, "before stop label");
	Expr stop_label (evH_db_com.tokens[3]);
	if (stop_label.GetFundementalType () == EXPR_REAL)
	    number_of_vectors = stop_label.GetIntValue (); /* If not a number, use number_of_vectors initialized to 1  */
	TR_DEBUG3 (HARDWARE_SUPPORT, BIT_1, FALSE, "after stop label, GetFundementalType() = %d, number_of_vectors = %d stop = %s",
		   stop_label.GetFundementalType (), number_of_vectors, EV_NS(evH_db_com.tokens[3]));
	start_loc_not_label = TRUE;
	stop_loc_not_label = TRUE;
	stop_length = strlen (evH_db_com.tokens[2]);
    }
    /* make a EV_Plid object from a pattern label name */
    if (pid1 == 0) {
	evh_vectors_error += evh_GetStartLoc (evH_db_com.tokens[2]);
	/* make a EV_Plid object from a pattern label name */
	evh_vectors_error += evh_GetStopLoc (evH_db_com.tokens[3], stop_loc_not_label);
	stop_length = strlen (evH_db_com.tokens[3]);
	
	// number of vectors or if in X2 mode, number of pairs of vectors
	number_of_vectors = offset2 - offset1 + 1;
    }
    display_vectors = GetNumDisplayVectors ();

    switch (memory_display) {
    case EVH_WCM:
	if (start_loc_not_label)
	    label_field_length = 11;
	else {
	    label_field_length = 7;    /* allow for max (" + ddd xxxxxxx: ") */
	    label_field_length += (stop_length > start_length) ? (stop_length) : (start_length);
	}

	header_start_offset = label_field_length + 3;

	break;
    case EVH_TSSM:
	if (start_loc_not_label)
	    label_field_length = 11;
	else {
	    label_field_length = 11;   /* allow for max ("Period: xx x: ", " + ddd x: ") */
	    label_field_length += (stop_length > start_length) ? (stop_length - 4) : (start_length - 4);	/*for strlen("Period: xx x: ", " + ddd x: ") */
	}
	header_start_offset = label_field_length + 4;
	break;
    case EVH_MARKERS:
    case EVH_SS_MARKERS:
	if (start_loc_not_label)
	    label_field_length = 11;
	else
	    label_field_length = stop_length;
	header_start_offset = label_field_length + 3;
	break;
    case EVH_DPM:
	if (start_loc_not_label)
	    label_field_length = 18;
	else {
	    if (stop_length > start_length)
		label_field_length = stop_length;
	    else
		label_field_length = start_length;
	    label_field_length += 7;   /*        allow for " + xxx " */
	}
	header_start_offset = label_field_length + 3;
	break;
    case EVH_RESPONSE_LOG:
    case EVH_ACTION_LOG:
    case EVH_PATTERN_LOG:
	/* continue into default after this*/
    default:
	if (start_loc_not_label)
	    label_field_length = 11;
	else {
	    if (stop_length > start_length)
		label_field_length = stop_length;
	    else
		label_field_length = start_length;
	    label_field_length += 7;   /*        allow for " + xxx " */
	}
	header_start_offset = label_field_length + 3;
    }
}
/* ***************************************************************************** */
void EvH_Pattern::
GetVectorData (ev_PT_patt_types pattern_memory, evh_memory memory_display, boolean GetPeriodMap)
{
    TR_DEBUG3 (HARDWARE_SUPPORT, BIT_2, FALSE, "GetVectorData, #vectors = %d, #pins = %d, pattern_memory = %d", number_of_vectors, number_of_pins, pattern_memory);
    ev_PT_pins (FALSE, pin_list_array, number_of_pins, EV_CURTP -> GetDisplayableSite ());	/* sets the order of return for vector data */

    int vector_size = 0;;
    ev_tpa_num tpa_used = ev_PG_GetTPAs (Pin_Group);
    float bytes_per_col_per_vec = 4;   /*default to 1 word/column  */
    int pat_offset = 0;

    if (pattern_memory == EVr_CPM || pattern_memory == EVr_DPM || pattern_memory == EVr_APG){
    X2present = evH_InX2Mode ();
    }
    int x2_mult = 1;
    int exec_mode = 0;

    // For CPM memory in X2 mode the start address is at twice that which is given.
    int pat_mem_offset = offset1;
    EV_PatternType memory_type;
    boolean StartLabelIsLabel = FALSE;
    boolean res = evH_GetPatMemoryType (memory_type, StartLabelIsLabel, TRUE, FALSE);

    if ((X2present) && (StartLabelIsLabel == FALSE))
      {

	if (pattern_memory == EVr_CPM || pattern_memory == EVr_DPM  || pattern_memory == EVr_PLOG || pattern_memory == EVr_FLOG)
	  x2_mult = 2;
      }	    

    switch (pattern_memory) {
    case EVr_EMM:
    case EVr_PSEL:
    case EVr_FLOG:
    case EVr_PLOG:
    case EVr_WTM:
        vector_len = number_of_vectors; 
	bytes_per_col_per_vec = 1;
	break;
    case EVr_CPM:
        if (X2present && (StartLabelIsLabel == FALSE))
	  pat_mem_offset *= 2;  // twice the given address.
    case EVr_DPM:
        vector_len = number_of_vectors * x2_mult;  
	bytes_per_col_per_vec = 1;
        break;
    default:
	break;

    }  /* end of switch */

    int num_col = 1;
    vector_size = vector_len * number_of_pins;
    num_col = number_of_pins;

    vectors = new char[vector_size + 3];	/*rpc truncates for non word data */

    evH_PT_get_flat (tpa_used, pid1, pattern_memory, pat_mem_offset, number_of_vectors*x2_mult, vectors, vector_size, vector_len, bytes_per_col_per_vec, num_col,"Pattern",exec_mode, TSINT_NUM);
           
    if (GetPeriodMap) {
	period_map = new char[number_of_vectors + 3];
	if (evH_get_fmt0_tpa () & TPA_1)
	    period_map_aux = new char[number_of_vectors + 3];
	evH_PT_get_flat (evH_get_fmt0_tpa (), pid1, EVr_PER_MAP, offset1, number_of_vectors, period_map, number_of_vectors,  number_of_vectors, 1, 1,"Period Map",exec_mode, TSINT_NUM);

    }

    if ((memory_display == EVH_CPM) || (memory_display == EVH_DPM) ||
	(memory_display == EVH_WCM) || (memory_display == EVH_TSSM) || (memory_display == EVH_MARKERS)) {
        wid_size = number_of_vectors*x2_mult;  // wid_size is in bytes. One byte per vector
	bytes_per_col_per_vec = 1;
	
	wid_memory = new int32[number_of_vectors*x2_mult];
	wid_memory_aux = new int32[number_of_vectors*x2_mult];
	vx_trigger = new int32[number_of_vectors*x2_mult];
	
	boolean wid_needs_updating = TRUE;
	if (pid1 <= 0) {
	    if ((memory_display == EVH_TSSM) || (memory_display == EVH_MARKERS)) {
		for (int i = 0; i < number_of_vectors; i++)
		wid_memory[i] = i + offset1;
		wid_needs_updating = FALSE;
	    }
	    else if (memory_display == EVH_CPM) {
		evH_PT_get_flat (evH_get_fmt0_tpa (), pid1, EVr_CPM_WID, pat_mem_offset, number_of_vectors*x2_mult, wid_memory, wid_size, wid_size, bytes_per_col_per_vec, 1,"CPM WID",exec_mode, TSINT_NUM);
		evH_PT_get_flat (evH_get_fmt0_tpa (), pid1, EVr_CPM_SYNC, pat_mem_offset, number_of_vectors*x2_mult, wid_memory_aux, wid_size, wid_size, bytes_per_col_per_vec, 1,"CPM WID",exec_mode, VSEG_NUM);
		evH_PT_get_flat (evH_get_fmt0_tpa (), pid1, EVr_CPM_VXTRIG, pat_mem_offset, number_of_vectors*x2_mult, vx_trigger, wid_size, wid_size, bytes_per_col_per_vec, 1,"CPM WID",exec_mode, VSEG_NUM);		
		wid_needs_updating = FALSE;
	    }
	    else if (memory_display == EVH_DPM) {
		evH_PT_get_flat (evH_get_fmt0_tpa (), pid1, EVr_DPM_WID, offset1, number_of_vectors*x2_mult, wid_memory, wid_size, wid_size, bytes_per_col_per_vec, 1, "DPM WID",exec_mode, TSINT_NUM);
		evH_PT_get_flat (evH_get_fmt0_tpa (), pid1, EVr_DPM_SYNC, offset1, number_of_vectors*x2_mult, wid_memory_aux, wid_size, wid_size, bytes_per_col_per_vec, 1, "DPM WID",exec_mode, VSEG_NUM);
		evH_PT_get_flat (evH_get_fmt0_tpa (), pid1, EVr_DPM_VXTRIG, offset1, number_of_vectors*x2_mult, vx_trigger, wid_size, wid_size, bytes_per_col_per_vec, 1, "DPM WID",exec_mode, VSEG_NUM);
		wid_needs_updating = FALSE;
	    }
	}
	if (wid_needs_updating) {
	    switch (pattern_memory) {
	    case EVr_DPM:
		evH_PT_get_flat (evH_get_fmt0_tpa (), pid1, EVr_DPM_WID, offset1, number_of_vectors*x2_mult, wid_memory, wid_size, wid_size, bytes_per_col_per_vec, 1, "DPM WID",exec_mode, TSINT_NUM);
		evH_PT_get_flat (evH_get_fmt0_tpa (), pid1, EVr_DPM_SYNC, offset1, number_of_vectors*x2_mult, wid_memory_aux, wid_size, wid_size, bytes_per_col_per_vec, 1, "DPM WID",exec_mode, VSEG_NUM);
		evH_PT_get_flat (evH_get_fmt0_tpa (), pid1, EVr_DPM_VXTRIG, offset1, number_of_vectors*x2_mult, vx_trigger, wid_size, wid_size, bytes_per_col_per_vec, 1, "DPM WID",exec_mode, VSEG_NUM);
		break;
	    case EVr_CPM:
		evH_PT_get_flat (evH_get_fmt0_tpa (), pid1, EVr_CPM_WID, pat_mem_offset, number_of_vectors*x2_mult, wid_memory, wid_size, wid_size, bytes_per_col_per_vec, 1, "CPM WID",exec_mode, TSINT_NUM);
		evH_PT_get_flat (evH_get_fmt0_tpa (), pid1, EVr_CPM_SYNC, pat_mem_offset, number_of_vectors*x2_mult, wid_memory_aux, wid_size, wid_size, bytes_per_col_per_vec, 1, "CPM WID",exec_mode, VSEG_NUM);
		evH_PT_get_flat (evH_get_fmt0_tpa (), pid1, EVr_CPM_VXTRIG, pat_mem_offset, number_of_vectors*x2_mult, vx_trigger, wid_size, wid_size, bytes_per_col_per_vec, 1,"CPM WID",exec_mode, VSEG_NUM);
		break;
	    default:
		fprintf (evH_file, "Invalid pattern type, %d\n\n", memory_type.GetPatternContent ());
	    }
	}
    }

}
/* ***************************************************************************** */
void EvH_Pattern::
GetHfmVectorData (ev_PT_patt_types pattern_memory, evh_memory memory_display, boolean GetPeriodMap)
{
    TR_DEBUG3 (HARDWARE_SUPPORT, BIT_2, FALSE, "GetHfmVectorData, #vectors = %d, #pins = %d, pattern_memory = %d", number_of_vectors, number_of_pins, pattern_memory);

    EV_Pgid NewPGroup;
    NewPGroup.Allocate ();
    NewPGroup += Pin_Group;
    GetHfmPinInfo (NewPGroup);

    ev_PT_pins (FALSE, hfm_pin_list_array, number_of_hfm_pins, EV_CURTP -> GetDisplayableSite ());	/* sets the order of return for vector data */

    int vector_size = 0;;
    ev_tpa_num tpa_used = ev_PG_GetTPAs (Pin_Group);
    float bytes_per_col_per_vec = 4;   /*default to 1 word/column  */
    int pat_offset = 0;

    if (pattern_memory == EVr_CPM || pattern_memory == EVr_DPM || pattern_memory == EVr_APG){
    X2present = evH_InX2Mode ();
    }
    int x2_mult = 1;
    int exec_mode = 0;

    // For CPM memory in X2 mode the start address is at twice that which is given.
    int pat_mem_offset = offset1;
    EV_PatternType memory_type;
    boolean StartLabelIsLabel = FALSE;
    boolean res = evH_GetPatMemoryType (memory_type, StartLabelIsLabel, TRUE, FALSE);
	    
    if ((X2present) && (StartLabelIsLabel == FALSE))
      {

	// the VX250 vector condenses two vector into one for X2 mode therefore
	// there is no multiplier for getting the number of vectors. In X2 mode
	// number_of_vectors is really the number of vector pairs.
	if (pattern_memory == EVr_CPM || pattern_memory == EVr_DPM  || pattern_memory == EVr_PLOG || pattern_memory == EVr_FLOG)
	  x2_mult = 2;
      }

    switch (pattern_memory) {
    case EVr_EMM:
    case EVr_PSEL:
    case EVr_FLOG:
    case EVr_PLOG:
    case EVr_WTM:
        vector_len = number_of_vectors; 
	bytes_per_col_per_vec = 1;
	break;
    case EVr_CPM:
      if (X2present && (StartLabelIsLabel == FALSE))
	  pat_mem_offset *= 2;  // twice the given address.
    case EVr_DPM:
        vector_len = number_of_vectors * x2_mult;  
	bytes_per_col_per_vec = 1;
        break;
    default:
	break;

    }  /* end of switch */

    int num_col = 1;
    vector_size = vector_len * number_of_hfm_pins;
    num_col = number_of_hfm_pins;

    vectors = new char[vector_size + 3];	/*rpc truncates for non word data */

    evH_PT_get_flat (tpa_used, pid1, pattern_memory, pat_mem_offset, number_of_vectors*x2_mult, vectors, vector_size, vector_len, bytes_per_col_per_vec, num_col,"Pattern",exec_mode, TSINT_NUM);
           
    if (GetPeriodMap) {
	period_map = new char[number_of_vectors + 3];
	if (evH_get_fmt0_tpa () & TPA_1)
	    period_map_aux = new char[number_of_vectors + 3];
	evH_PT_get_flat (evH_get_fmt0_tpa (), pid1, EVr_PER_MAP, offset1, number_of_vectors, period_map, number_of_vectors,  number_of_vectors, 1, 1,"Period Map",exec_mode, TSINT_NUM);

    }

    if ((memory_display == EVH_CPM) || (memory_display == EVH_DPM) ||
	(memory_display == EVH_WCM) || (memory_display == EVH_TSSM) || (memory_display == EVH_MARKERS)) {
        wid_size = number_of_vectors*x2_mult;  // wid_size is in bytes. One byte per vector
	bytes_per_col_per_vec = 1;
	
	wid_memory = new int32[number_of_vectors*x2_mult];
	wid_memory_aux = new int32[number_of_vectors*x2_mult];
	
	boolean wid_needs_updating = TRUE;
	if (pid1 <= 0) {
	    if ((memory_display == EVH_TSSM) || (memory_display == EVH_MARKERS)) {
		for (int i = 0; i < number_of_vectors; i++)
		wid_memory[i] = i + offset1;
		wid_needs_updating = FALSE;
	    }
	    else if (memory_display == EVH_CPM) {
		evH_PT_get_flat (evH_get_fmt0_tpa (), pid1, EVr_CPM_WID, pat_mem_offset, number_of_vectors*x2_mult, wid_memory, wid_size, wid_size, bytes_per_col_per_vec, 1,"CPM WID",exec_mode, TSINT_NUM);
		evH_PT_get_flat (evH_get_fmt0_tpa (), pid1, EVr_CPM_SYNC, pat_mem_offset, number_of_vectors*x2_mult, wid_memory_aux, wid_size, wid_size, bytes_per_col_per_vec, 1,"CPM WID",exec_mode, TSINT_NUM);
		wid_needs_updating = FALSE;
	    }
	    else if (memory_display == EVH_DPM) {
		evH_PT_get_flat (evH_get_fmt0_tpa (), pid1, EVr_DPM_WID, offset1, number_of_vectors*x2_mult, wid_memory, wid_size, wid_size, bytes_per_col_per_vec, 1, "DPM WID",exec_mode, TSINT_NUM);
		evH_PT_get_flat (evH_get_fmt0_tpa (), pid1, EVr_DPM_SYNC, offset1, number_of_vectors*x2_mult, wid_memory_aux, wid_size, wid_size, bytes_per_col_per_vec, 1, "DPM WID",exec_mode, TSINT_NUM);
		wid_needs_updating = FALSE;
	    }
	}
	if (wid_needs_updating) {
	    switch (pattern_memory) {
	    case EVr_DPM:
		evH_PT_get_flat (evH_get_fmt0_tpa (), pid1, EVr_DPM_WID, offset1, number_of_vectors*x2_mult, wid_memory, wid_size, wid_size, bytes_per_col_per_vec, 1, "DPM WID",exec_mode, TSINT_NUM);
		evH_PT_get_flat (evH_get_fmt0_tpa (), pid1, EVr_DPM_SYNC, offset1, number_of_vectors*x2_mult, wid_memory_aux, wid_size, wid_size, bytes_per_col_per_vec, 1, "DPM WID",exec_mode, TSINT_NUM);
		break;
	    case EVr_CPM:
		evH_PT_get_flat (evH_get_fmt0_tpa (), pid1, EVr_CPM_WID, pat_mem_offset, number_of_vectors*x2_mult, wid_memory, wid_size, wid_size, bytes_per_col_per_vec, 1, "CPM WID",exec_mode, TSINT_NUM);
		evH_PT_get_flat (evH_get_fmt0_tpa (), pid1, EVr_CPM_SYNC, pat_mem_offset, number_of_vectors*x2_mult, wid_memory_aux, wid_size, wid_size, bytes_per_col_per_vec, 1, "CPM WID",exec_mode, TSINT_NUM);
		break;
	    default:
		fprintf (evH_file, "Invalid pattern type, %d\n\n", memory_type.GetPatternContent ());
	    }
	}
    }

}


/* ***************************************************************************** */

EvH_CPM::EvH_CPM ()
{
    cpm_instruction = NULL;
    cpm_instruction_data = NULL;
    cpm_instruction_dpm_data = NULL;
    cpm_instruction_aux = NULL;
    cpm_instruction_data_aux = NULL;
    cpm_instruction_dpm_data_aux = NULL;
    cpm_instruction_apg_data = NULL;
    cpm_instruction_apg_data_aux = NULL;
    max_ntabs = 0;
    max_type_one_len = 0;
    max_type_three_len = 0;
}

/* ***************************************************************************** */
EvH_CPM::~EvH_CPM ()
{
    delete []cpm_instruction;
    delete []cpm_instruction_data;
    delete []cpm_instruction_dpm_data;
    delete []cpm_instruction_aux;
    delete []cpm_instruction_data_aux;
    delete []cpm_instruction_dpm_data_aux;
    delete cpm_instruction_apg_data;
    delete cpm_instruction_apg_data_aux;
    delete []cpm_instruction_action;
}


/* ***************************************************************************** */

char *EvH_CPM::
DecodeCPMTypeOne (int32 cpm_inst, EVH_CPM_UINS_DATA & uins_data)
{
    uins_data = EVH_CPM_NULL;
    for (int index = 0; index < MAX_CPM_TYPE_ONE; index++)
	if ((cpm_inst & cpm_type_one[index].mask) == cpm_type_one[index].inst) {
	    uins_data = cpm_type_one[index].uins_data;
	    return (cpm_type_one[index].name);
	}
    return (NULL);
}

/* ***************************************************************************** */

void EvH_CPM::
DisplayCPMInstruction (int32 cpm_instr_action, int32 cpm_instr, int32 cpm_instr_data, int32
		       cpm_instr_dpm_data, int16 cpm_instr_apg_data, int swc_data, boolean from_apg, boolean write_to_file)
{
  std::stringstream ui_buf;
  
  char ui_buf_action[MAX_UI_BUFFER_LEN];
  memset (ui_buf_action, 0, sizeof(ui_buf_action));
  int32 cpm_instr_action_code = (cpm_instr_action & 0xFFFFFF);
  
  if (TR_DEBUG (HARDWARE_SUPPORT, BIT_29, 0))
    cpm_instr = cpm_instr_data = cpm_instr_dpm_data = 0xFFFFFFFF;

  cpm_instr_apg_data = 0xFFFF;
  ui_buf << "  \t";
  EVH_CPM_UINS_DATA uins_data;

  char *type_one = DecodeCPMTypeOne (cpm_instr, uins_data);
  if (type_one) {
    std::stringstream type_one_ui_buf;           // used to calculate the max len of the data of  type one instr

    ui_buf << EV_NS(type_one) << "\t";

    switch (uins_data) {
    case EVH_CPM_LABEL:
    case EVH_CPM_RPT:
    case EVH_CPM_VALUE:
      type_one_ui_buf << (cpm_instr_data & 0xFFFF);
      break;

    case EVH_CPM_FLAG:
      type_one_ui_buf << "(";
      if (cpm_instr_data & 0x2) type_one_ui_buf << " F1 " << ((cpm_instr_data & 0x1) ? "ON" : "OFF") << " ";
      if (cpm_instr_data & 0x8) type_one_ui_buf << " F2 " << ((cpm_instr_data & 0x4) ? "ON" : "OFF") << " ";
      if (cpm_instr_data & 0x20) type_one_ui_buf << " F3 " << ((cpm_instr_data & 0x10) ? "ON" : "OFF") << " ";
      if (cpm_instr_data & 0x80) type_one_ui_buf << " NSTRST " << ((cpm_instr_data & 0x40) ? "ON" : "OFF") << " ";
      if (cpm_instr_data & 0x200) type_one_ui_buf << " CONT " << ((cpm_instr_data & 0x100) ? "ON" : "OFF") << " ";
      if (cpm_instr_data & 0x800) type_one_ui_buf << " GF " << ((cpm_instr_data & 0x400) ? "ON" : "OFF") << " ";
      if (cpm_instr_data & 0x2000) type_one_ui_buf << " SEQF " << ((cpm_instr_data & 0x1000) ? "ON" : "OFF") << " ";
      if (cpm_instr_data & 0x8000) type_one_ui_buf << " APGF " << ((cpm_instr_data & 0x4000) ? "ON" : "OFF") << " ";
      type_one_ui_buf << ")";
      break;

    case EVH_CPM_MODE:
      type_one_ui_buf << "(";
      if (cpm_instr_data & 0x20) type_one_ui_buf << " TCI " << ((cpm_instr_data & 0x10) ? "ON" : "OFF") << " ";
      if (cpm_instr_data & 0x200) type_one_ui_buf << " IFAIL " << ((cpm_instr_data & 0x100) ? "ON" : "OFF") << " ";
      type_one_ui_buf << ")";

      if (cpm_instr_data & 0x8000){
        ui_buf.str("");
        type_one_ui_buf.str("");
        ui_buf << " \t ";
        type_one_ui_buf << "STOP\t";
      }
      if (cpm_instr_data & 0x4000){
        ui_buf.str("");
        type_one_ui_buf.str("");
        ui_buf << " \t ";
        type_one_ui_buf << "STOP FAIL\t";
      }
      break;

    case EVH_CPM_COND:
      type_one_ui_buf << ((cpm_instr_data & 0x100) ? "!" : " ") << EV_NS(CPM_COND[cpm_instr_data & 0xF]);
      break;

    case EVH_CPM_NULL:
      break;
    }

    // calculate the max length of type one data
    if (max_type_one_len < type_one_ui_buf.str().length()) {
      max_type_one_len = type_one_ui_buf.str().length();
    } else {
      while(type_one_ui_buf.str().length() < max_type_one_len) type_one_ui_buf << " ";
    }

    // use max_type_one_len to print the type one data
    ui_buf << type_one_ui_buf.str();
  }
  char *type_two = DecodeCPMTypeTwo (cpm_instr);
  // print the type two instr to the ui buffer. 
  // earlier this thing was done in DecodeCPMTypeTwo().
  if (type_two) {
    ui_buf << EV_NS (type_two);
  }
    
  int cpm_instr_dpm = 0;

  std::stringstream type_three_ui_buf;
  
  if (cpm_instr_dpm_data & 0x80000000) {
      ui_buf << "\tLDA ";
      type_three_ui_buf << (cpm_instr_dpm_data & 0xFFFFFFF);
  }

  if (cpm_instr_dpm_data & 0x40000000)
    ui_buf << "\tSDP";

  if (cpm_instr_dpm_data & 0x20000000){
      ui_buf << "\tLLA ";
      type_three_ui_buf << (cpm_instr_dpm_data & 0xFFFFFFF);
  }

  // calculate the max length of type three data
  if (max_type_three_len < type_three_ui_buf.str().length()) {
    max_type_three_len = type_three_ui_buf.str().length();
  } else {
    while(type_three_ui_buf.str().length() < max_type_three_len) type_three_ui_buf << " ";
  }
  // use max_type_three_len to print the type three data
  ui_buf << type_three_ui_buf.str();
  
  if (swc_data & 0x3)
    ui_buf << "\tSWC" << EV_NS(evH_swc_sel[swc_data & 3]);

  char *type_four = NULL;

  //Action Bus
  strcat (ui_buf_action, (cpm_instr_action & 0x00000008)?" X " :" . ");
  strcat (ui_buf_action, (cpm_instr_action & 0x00000800)?"X " :". ");
  strcat (ui_buf_action, (cpm_instr_action & 0x00080000)?"X" :".");
  
  if (!type_one) ui_buf << "\t";
  if (!type_two) ui_buf << "\t";
  if (!type_four) ui_buf << "\t";

  // At this point ui_buf is complete and ready for printing
  std::string ui_buf_s{ui_buf.str()};

  int ntabs = std::count(ui_buf_s.begin(), ui_buf_s.end(), '\t');
  if (write_to_file == FALSE) {
    // this is the case when we are not displaying the data
    // calculate maximum no of tabs in the ui
    if (max_ntabs < ntabs) {
      max_ntabs = ntabs;
    }
  }
  else {
    // print the ui_buf data 
    fprintf(evH_file, "%s", ui_buf_s.c_str());

    if(from_apg == FALSE) {
      // insert tabs after the ui_buf
      for (int index = 0; index < max_ntabs - ntabs; index++) {
        fprintf (evH_file, "\t");
      }
      if (type_one || type_two || type_four || cpm_instr_dpm_data) {
        fprintf (evH_file, "%s     (0x%08X  0x%04X  0x%08X )", ui_buf_action, cpm_instr, cpm_instr_data, cpm_instr_dpm_data);
      }
    }
  }
}

/* ***************************************************************************** */
char *EvH_CPM::
DecodeCPMTypeTwo (int32 cpm_inst)
{
    char *TypeTwoPresent = NULL;
    static std::string type_two_ui_buf;

    std::stringstream s;
    for (int index = 0; index < MAX_CPM_TYPE_TWO; index++) {
        if ( ( (cpm_inst & cpm_type_two[index].mask) & cpm_type_two[index].inst ) == cpm_type_two[index].inst) {
            if(!TypeTwoPresent)
                s << "\t";
            s << EV_NS(TypeTwoPresent = cpm_type_two[index].name) << " ";
        }
    }
    type_two_ui_buf = s.str();
    return (TypeTwoPresent ? const_cast<char*>(type_two_ui_buf.c_str()) : TypeTwoPresent);
}


/* ***************************************************************************** */
void EvH_CPM::
GetInstructionData ()
{
    int32 ins_size = 0;

    int exec_mode = evH_InX2Mode ();
    int x2_mult = 1;
    int num_vectors = number_of_vectors;

    
    int total_vectors = number_of_vectors*x2_mult;

    ins_size = sizeof (int32) * total_vectors;
    cpm_instruction = new int32[total_vectors];
    cpm_instruction_data = new int16[total_vectors + 1];
    cpm_instruction_action = new int32[total_vectors];
    
    if (evH_get_fmt0_tpa () & TPA_1) {
	cpm_instruction_aux = new int32[total_vectors];
	cpm_instruction_data_aux = new int16[total_vectors + 1];
    }

    int pat_mem_offset = offset1;
    EV_PatternType memory_type;
    boolean StartLabelIsLabel = FALSE;
    boolean res = evH_GetPatMemoryType (memory_type, StartLabelIsLabel, TRUE, FALSE);
    if (exec_mode && (StartLabelIsLabel == TRUE)) { // divide label address by 2 for instruction address
      pat_mem_offset /= 2;
    }

    evH_PT_get_flat (evH_get_fmt0_tpa (), pid1, EVr_CPM_INST, pat_mem_offset, total_vectors, cpm_instruction, ins_size, ins_size, 4, 1, "CPM Instruction", 0, TSINT_NUM);
    evH_PT_get_flat (evH_get_fmt0_tpa (), pid1, EVr_CPM_DATA, pat_mem_offset, total_vectors, cpm_instruction_data, ins_size / 2, ins_size / 2, 2, 1, "CPM Ins Data",0, TSINT_NUM);
    evH_PT_get_flat (evH_get_fmt0_tpa (), pid1, EVr_CPM_ACTION, pat_mem_offset, total_vectors, cpm_instruction_action, ins_size, ins_size, 4, 1, "CPM Instruction Action",0, VSEG_NUM);
  
   
    cpm_instruction_dpm_data = new int[total_vectors];
    if (evH_get_fmt0_tpa () & TPA_1)
	cpm_instruction_dpm_data_aux = new int[total_vectors];

    evH_PT_get_flat (evH_get_fmt0_tpa (), pid1, EVr_DPACM, pat_mem_offset, total_vectors, cpm_instruction_dpm_data, ins_size, ins_size, 4, 1, "CPM Ins Data_1",0, TSINT_NUM);

}

/* ***************************************************************************** */
boolean EvH_CPM::
ModeDisplayData ()
{
  /* make a EV_Pgid from a pin group name */
  evh_vectors_error += evH_GetPinGroup (evH_db_com.tokens[1], Pin_Group, number_of_pins, &pin_list_array);

  // Check to see if we're multi segment or not.
  boolean multisegment = IsMultiSegment ();
  
  if ((multisegment == FALSE) || (DOMAIN_NUM >= 0)) {  
    if (EvH_Pattern::DISPLAY_MODE == EVH_DISPLAY_NORMAL)
      return DisplayData ();
    return HfmDisplayData ();
  }
  else { // multisegment so go thru each segment we have pins for.
    boolean result = FALSE;
    StoreSegEn ();  // Store current SEGEN
    // Go thru and display for all segments that have pins in them.
    multisegment = CreateSegmentPinLists ();   
    if (multisegment == TRUE) {
      for (int nseg = 0; nseg < number_of_segments; nseg++) {
	if (segment_number_of_pins[nseg] > 0) { // have pins in this segment to display
	  EV_Pgid SegGroup;
	  SegGroup.Deallocate ();
	  SegGroup.Allocate ();
	  CreateSegmentPinGroup (SegGroup, nseg);
      
	  // copy this segment data into original pin stuff
	  Pin_Group = SegGroup;
	  number_of_pins = segment_number_of_pins[nseg];
	  pin_list_array = segment_pin_list_array[nseg];

	  int vsegid = WriteVSegEn (nseg);
	  VSEG_NUM = vsegid;

          EVP_DomainId domainId(vsegid);

	  fprintf (evH_file, "\nSegment: %s\n", EV_NS( domainId.GetDomainName()));
	  if (EvH_Pattern::DISPLAY_MODE == EVH_DISPLAY_NORMAL)
	    result = DisplayData ();
	  else
	    result = HfmDisplayData ();
	}
      }
    }
    else { // cannot find segment information so just do origianl stuff
      if (EvH_Pattern::DISPLAY_MODE == EVH_DISPLAY_NORMAL)
	result =  DisplayData ();
      else
	result =  HfmDisplayData ();      
    }
    WriteSegEn ();  // put back SEGEN the way it originally was.
    return result;
  }
}


/* ***************************************************************************** */
boolean EvH_CPM::
HfmDisplayData ()
{
    int add_tg_space = 5; 
 
    GetStartStopLoc (EVH_CPM);
    TR_DEBUG2 (HARDWARE_SUPPORT, BIT_2, FALSE, "EvH_CPM, evh_vectors_error = %d, pid1 = %d", evh_vectors_error, pid1);
    if ((evh_vectors_error) || (!pid1))
	return (FALSE);		       /* at this point abort on error */
    
    int32 igins_data[PINS_PER_TPA + 1];  //maximum no of pins = 1024
    int32 igdat_data[PINS_PER_TPA + 1];
    int32 dpacm_data[PINS_PER_TPA + 1];
    int error , vec_number = 0;


    // Check to see if start was a label.
    // instr_loc is IGSTART address.
    // cpm_loc is CPMPTR address.
    // IN DVM cpm_loc is twice instr_loc.
    EV_PatternType memory_type;
    boolean StartLabelIsLabel = FALSE;
    boolean res = evH_GetPatMemoryType (memory_type, StartLabelIsLabel, TRUE, FALSE);
    int start_addr = 0;
    if (StartLabelIsLabel)  { // instructions are at half the pattern location.
      start_addr = evH_GetStartAddress (pid1);
      if (memory_type.GetDataRatio() >= EVP_ExecuteDVM)
	{
	  //Cpm pattern mode patterns only display correctly the display starts at an even vector
	  if ((start_addr+offset1) & 0x1)
	    {
	      offset1 -= 1;
	      number_of_vectors++;
	    }
	}
    }
    GetHfmVectorData (EVr_CPM, EVH_CPM, FALSE);  
    X2present = evH_InX2Mode ();
    
    GetInstructionData ();
    if (pid1 <= 0)
	fprintf (evH_file, "** Absolute tester address specified for CPM, data: vector data per pin in hex.\n");
    
    if (X2present) fprintf(evH_file, "   Period and Micro-instr are only displayed for user vector in the first half of tester period.\n");
    ts_pin = GetTsPin();
    if(domain_value)
	fprintf(evH_file, "\t DOMAIN set to  %d \n",DOMAIN_NUM);
    if(TSINT_NUM)
	fprintf(evH_file, "\t TSINT set to  %d \n",TSINT_NUM);
  
    (void) evH_gen_pin_header (evH_file, Pin_Group, header_start_offset + add_tg_space, 2, 0);	
    char * wid_memory_char = (char *)wid_memory;
    char * sync_memory = (char *)wid_memory_aux;

    int num_vecs = display_vectors;
    
    /* Calculate the max length that a ui is taking, don't display the data here.*/
    for (vec_number = 0; vec_number < num_vecs; vec_number++) {
	int swc_data = 0;
	tr_write_int(IGSTART, ~0, offset1 + vec_number, TR_SECURITY_CODE);
	igins_data[PINS_PER_TPA] = tr_read_int(TPA_0, _IGINS16, ts_pin, &error) ;
	igdat_data[PINS_PER_TPA] = tr_read_int(TPA_0, _IGDAT16, ts_pin, &error) ;		
	dpacm_data[PINS_PER_TPA] = tr_read_int(TPA_0, _DPACM16, ts_pin, &error);
	swc_data = ((wid_memory_char[vec_number]>>6) & 0x3);
	DisplayCPMInstruction (cpm_instruction_action[vec_number],igins_data[PINS_PER_TPA], igdat_data[PINS_PER_TPA], dpacm_data[PINS_PER_TPA], 0, swc_data, FALSE, FALSE);
    }
    // the max_type_three_len & max_type_one_len are introduced so that the placement
    // of the heading of registers IGINS IGDAT, DPACM is in line with the actual data.
   
    fprintf (evH_file, "  Period  Sync\tMicro-instr\t%-*s", max_type_one_len + max_type_three_len, "");
    for (int tab_index = 0; tab_index < max_ntabs - 3; tab_index++) 
	fprintf (evH_file, "\t");
    
    fprintf (evH_file, "(IGINS,      IGDAT,     DPACM,   ACTIONS ");
    fprintf (evH_file, ")\n");
    char mask = 0x80;	


    // Check to see if start was a label.
    // instr_loc is IGSTART address.
    // cpm_loc is CPMPTR address.
    // IN DVM cpm_loc is twice instr_loc.

    int instr_loc = 0;
    int cpm_loc = 0;

    if (StartLabelIsLabel)  { // instructions are at half the pattern location.
      instr_loc = start_addr + offset1;
      cpm_loc = start_addr + offset1;
      if (X2present) {
	instr_loc /= 2;
      }
    }
    else {
      instr_loc = offset1; // cpm instruction address
      cpm_loc = offset1;
      if (X2present) {
	cpm_loc *= 2;
      }
    }

    int cpm_vec_num = 0;  // the correct cpm vector number
    for (vec_number = 0; vec_number < num_vecs; vec_number++) {
	int X2cycle = 0;
	
	if ((pid1 <= 0) && X2present) X2cycle = 1;  //for absolute addresses, start with first cycle
	else X2cycle = X2present;

	if (TR_DEBUG (HARDWARE_SUPPORT, BIT_29, 0))
	    X2cycle = 1;	       /* BIT_29 also enable X2 patterns */

	ParseHfmVectorData (vec_number);

	int16 apg_instr_data = 0;
	int swc_data = 0;

	tr_write_int(IGSTART, ~0, instr_loc, TR_SECURITY_CODE); 
	tr_write_int(CPMPTR, ~0, cpm_loc, TR_SECURITY_CODE);
	igins_data[PINS_PER_TPA ] = tr_read_int(TPA_0, _IGINS16, ts_pin, &error) ;
	igdat_data[PINS_PER_TPA ] = tr_read_int(TPA_0, _IGDAT16, ts_pin, &error);		
	dpacm_data[PINS_PER_TPA ] = tr_read_int(TPA_0, _DPACM16, ts_pin, &error);
	
	// Each vector gets expanded into 4 TG values
	int tg_num = 0;
	for (tg_num = 0; tg_num < 4; tg_num++) {
	  if (tg_num == 0) {
	    int label_loc = cpm_vec_num;
	    if (StartLabelIsLabel)
	      label_loc = vec_number;
	    OutputHfmPatternLabel (label_loc, X2cycle, EVr_CPM);
	  }
	  DisplayHfmTgLabel (tg_num, X2cycle);
	  DisplayHfmVectorData (tg_num, wid_memory_char[vec_number]);
	  if (tg_num == 0) {
	    fprintf (evH_file, "  %02X", wid_memory_char[vec_number] & 0x3F);
	    swc_data = ((wid_memory_char[vec_number]>>6) & 0x3);
	    fprintf (evH_file, "     %02X", (sync_memory[vec_number]) & 0x3F);   /* Scope Sync Time Set Address */
	    DisplayCPMInstruction (cpm_instruction_action[vec_number],igins_data[PINS_PER_TPA], igdat_data[PINS_PER_TPA ], dpacm_data[PINS_PER_TPA ], 0, swc_data);
	  }
	  fprintf (evH_file, "\n");
	}

	if (evH_get_fmt0_tpa () & TPA_0) 
	{
	    if (X2cycle) {	      
		vec_number++;
		ParseHfmVectorData (vec_number);
	      	X2cycle = 2;
		for (tg_num = 0; tg_num < 4; tg_num++) {
		  if (tg_num == 0) {
		    int label_loc = cpm_vec_num;
		    if (StartLabelIsLabel)
		      label_loc = vec_number;
		    OutputHfmPatternLabel (label_loc, X2cycle, EVr_CPM);
		  }
		  DisplayHfmTgLabel (tg_num, X2cycle);
		  DisplayHfmVectorData (tg_num, wid_memory_char[vec_number]);
		  if (tg_num == 0) {
		    fprintf (evH_file, "  %02X", wid_memory_char[vec_number] & 0x3F);
		    swc_data = ((wid_memory_char[vec_number]>>6) & 0x3);
		    fprintf (evH_file, "     %02X", sync_memory[vec_number] & 0x3F);   /* Scope Sync Time Set Address */
		  }
		  fprintf (evH_file, "\n");      /* End of Line */
		}
	    }
	}
	instr_loc++;
	if (X2present)
	  cpm_loc += 2;
	else
	  cpm_loc ++;
	cpm_vec_num++;
	if ((mask = (mask >> 1) & 0x7F) == 0)
	    mask = 0x80;
    }//end of for (vec_number = 0; vec_number < num_vecs; vec_number++) 
    return (FALSE);
}

/* ***************************************************************************** */
boolean EvH_CPM::
DisplayData ()
{
    GetStartStopLoc (EVH_CPM);
    TR_DEBUG2 (HARDWARE_SUPPORT, BIT_2, FALSE, "EvH_CPM, evh_vectors_error = %d, pid1 = %d", evh_vectors_error, pid1);
    if ((evh_vectors_error) || (!pid1))
	return (FALSE);		       /* at this point abort on error */
    
    int32 igins_data[PINS_PER_TPA + 1];  //maximum no of pins = 1024
    int32 igdat_data[PINS_PER_TPA + 1];
    int32 dpacm_data[PINS_PER_TPA + 1];
    int error , vec_number = 0;

    EV_PatternType memory_type;
    boolean StartLabelIsLabel = FALSE;
    boolean res = evH_GetPatMemoryType (memory_type, StartLabelIsLabel, TRUE, FALSE);
    int start_addr = 0;
    if (StartLabelIsLabel)  { // instructions are at half the pattern location.
      start_addr = evH_GetStartAddress (pid1);
      if (memory_type.GetDataRatio() >= EVP_ExecuteDVM)
	{
	  //Cpm pattern mode patterns only display correctly the display starts at an even vector
	  if ((start_addr+offset1) & 0x1)
	    {
	      offset1 -= 1;
	      number_of_vectors++;
	    }
	}
    }

    GetVectorData (EVr_CPM, EVH_CPM, FALSE);  
    X2present = evH_InX2Mode ();

    GetInstructionData ();
    if (pid1 <= 0)
	fprintf (evH_file, "** Absolute tester address specified for CPM, data: vector data per pin in hex.\n");
    
    if (X2present) fprintf(evH_file, "   Period and Micro-instr are only displayed for user vector in the second half of tester period.\n");
    ts_pin = GetTsPin();
    if(domain_value)
	fprintf(evH_file, "\t DOMAIN set to  %d \n",DOMAIN_NUM);
    if(TSINT_NUM)
	fprintf(evH_file, "\t TSINT set to  %d \n",TSINT_NUM);
  
    (void) evH_gen_pin_header (evH_file, Pin_Group, header_start_offset, 2, 0);	
    char * wid_memory_char = (char *)wid_memory;
    char * sync_memory = (char *)wid_memory_aux;
    char * vxtri_memory = (char *) vx_trigger;
    int num_vecs = display_vectors;
    
    /* Calculate the max length that a ui is taking, don't display the data here.*/
    for (vec_number = 0; vec_number < num_vecs; vec_number++) {
	int swc_data = 0;
	tr_write_int(IGSTART, ~0, offset1 + vec_number, TR_SECURITY_CODE);
	igins_data[PINS_PER_TPA] = tr_read_int(TPA_0, _IGINS16, ts_pin, &error) ;
	igdat_data[PINS_PER_TPA] = tr_read_int(TPA_0, _IGDAT16, ts_pin, &error) ;		
	dpacm_data[PINS_PER_TPA] = tr_read_int(TPA_0, _DPACM16, ts_pin, &error);
	swc_data = ((wid_memory_char[vec_number]>>6) & 0x3);
	DisplayCPMInstruction (cpm_instruction_action[vec_number],igins_data[PINS_PER_TPA], igdat_data[PINS_PER_TPA], dpacm_data[PINS_PER_TPA], 0, swc_data, FALSE, FALSE);
    }
    // the max_type_three_len & max_type_one_len are introduced so that the placement
    // of the heading of registers IGINS IGDAT, DPACM is in line with the actual data.
    
    fprintf (evH_file, "  Period  Sync  VTrig\tMicro-instr\t%-*s", max_type_one_len + max_type_three_len, "");
    for (int tab_index = 0; tab_index < max_ntabs - 3; tab_index++) 
	fprintf (evH_file, "\t");
    
    fprintf (evH_file, "ACTIONS    (IGINS,      IGDAT,     DPACM  ");
    fprintf (evH_file, ")\n");
    int pg_size = 0;
    int *pg_nums = ev_PG_Get_Pin_List(Pin_Group, pg_size);

    for (int index = 0; index < ((pg_size - 1)*3 + header_start_offset + 1); index++)
      fprintf(evH_file, " ");
    fprintf (evH_file, "           RS     RS \t           \t%-*s", max_type_one_len + max_type_three_len, "");
    for (int tab_index = 0; tab_index < max_ntabs - 3; tab_index++)
      fprintf (evH_file, "\t");
    fprintf (evH_file, " 1 2 3");
    fprintf (evH_file, "\n");
    char mask = 0x80; 

    // Check to see if start was a label.
    // instr_loc is IGSTART address.
    // cpm_loc is CPMPTR address.
    // IN DVM cpm_loc is twice instr_loc.

    int instr_loc = 0;
    int cpm_loc = 0;

    if (StartLabelIsLabel)  { // instructions are at half the pattern location.
      instr_loc = start_addr + offset1;
      cpm_loc = start_addr + offset1;
      if (X2present) {
	instr_loc /= 2;
      }
    }
    else {
      instr_loc = offset1; // cpm instruction address
      cpm_loc = offset1;
      if (X2present) {
	cpm_loc *= 2;
      }
    }


    int cpm_vec_num = 0;  // the correct cpm vector number
    for (vec_number = 0; vec_number < num_vecs; vec_number++) {
	int X2cycle = 0;
	
	if ((pid1 <= 0) && X2present) X2cycle = 1;  //for absolute addresses, start with first cycle
	else X2cycle = X2present;

	if (TR_DEBUG (HARDWARE_SUPPORT, BIT_29, 0))
	    X2cycle = 1;	       /* BIT_29 also enable X2 patterns */

	int16 apg_instr_data = 0;
	int swc_data = 0;
        
	tr_write_int(IGSTART, ~0, instr_loc, TR_SECURITY_CODE); 
	tr_write_int(CPMPTR, ~0, cpm_loc, TR_SECURITY_CODE);
	igins_data[PINS_PER_TPA ] = tr_read_int(TPA_0, _IGINS16, ts_pin, &error) ;
	igdat_data[PINS_PER_TPA ] = tr_read_int(TPA_0, _IGDAT16, ts_pin, &error);		
	dpacm_data[PINS_PER_TPA ] = tr_read_int(TPA_0, _DPACM16, ts_pin, &error);
	
	int label_loc = cpm_vec_num;
	if (StartLabelIsLabel)
	  label_loc = vec_number;

	OutputPatternLabel (label_loc, X2cycle, EVr_CPM);
	DisplayVectorData (vec_number);
	fprintf (evH_file, "  %02X", wid_memory_char[vec_number] & 0x3F);
	swc_data = ((wid_memory_char[vec_number]>>6) & 0x3);
	fprintf (evH_file, "     %02X", ((sync_memory[vec_number]) & 0x88) >> 3);   /* Scope Sync Time Set Address display bit 7,3 */
	fprintf (evH_file, "     %02X", ((vxtri_memory[vec_number]  & 0x88) >> 3));  // VxTrigger bit   

	if (evH_get_fmt0_tpa () & TPA_0) 
	{
	    if (X2cycle) {	      
		fprintf (evH_file, "\n");	/* End of Data A: Line  */
	        vec_number++;
	      	X2cycle = 2;
		
		label_loc = cpm_vec_num;
		if (StartLabelIsLabel)
		  label_loc = vec_number;

		OutputPatternLabel (label_loc, X2cycle, EVr_CPM);
		DisplayVectorData (vec_number);
		fprintf (evH_file, "  %02X", wid_memory_char[vec_number] & 0x3F);
		swc_data = ((wid_memory_char[vec_number]>>6) & 0x3);
		fprintf (evH_file, "     %02X", ((sync_memory[vec_number]) & 0x88) >> 3);  /* Scope Sync Time Set Address display bit 7,3 */
		fprintf (evH_file, "     %02X", ((vxtri_memory[vec_number]  & 0x88) >> 3));  // VxTrigger bit 
	    }
	    DisplayCPMInstruction (cpm_instruction_action[vec_number],igins_data[PINS_PER_TPA], igdat_data[PINS_PER_TPA ], dpacm_data[PINS_PER_TPA ], 0, swc_data);
	}
	fprintf (evH_file, "\n");      /* End of Line */
	instr_loc++;
	if (X2present)
	  cpm_loc += 2;
	else
	  cpm_loc ++;
	cpm_vec_num++;
	if ((mask = (mask >> 1) & 0x7F) == 0)
	    mask = 0x80;
    }//end of for (vec_number = 0; vec_number < num_vecs; vec_number++) 
    return (FALSE);
}
/* ***************************************************************************** */

EvH_DPM::EvH_DPM ()
{
    dpm_instruction = NULL;
    dpm_instruction_aux = NULL;
}

/* ***************************************************************************** */
EvH_DPM::~EvH_DPM ()
{
    delete []dpm_instruction;
    delete []dpm_instruction_aux;
}


struct VX6_RepeatLookupT {
    unsigned16  RandomValue;                            /* Psuedo random value - forward lookup */
    unsigned16  ActualRepeat;                           /* User repeat value - reverse lookup */
};

#define EVm_NUM_REPEAT          2047           /* Number of repeats is (2 to the 11th) - 1 */
struct VX6_RepeatLookupT* RptLookup = NULL;

void ReadyRepeats ()
{
  // The algorithm is as follows:
  // 1) XNOR bit 0 and bit 2.  
  // 2) Left Shift 11 bit word
  // 3) Place the XNOR value in bit 10 of new word.
  
  if (RptLookup == NULL) {
    RptLookup = new struct VX6_RepeatLookupT[EVm_NUM_REPEAT];
    unsigned counter = 0;
    RptLookup[0].RandomValue = 0;
    RptLookup[0].ActualRepeat = 0;
    for (int ii = (EVm_NUM_REPEAT - 1); ii > 0; ii--) {
      
      // only want to shift 11 bits of the counter.
      unsigned bit0 = counter & BIT_0;
      unsigned bit2 = (counter & BIT_2) >> 2;
      unsigned bit10 = ((~(bit0 ^ bit2)) << 10) & BIT_10;
      counter >>= 1; // left shift the counter
      counter = ((counter & 0x3FF) | bit10) & 0x7FF; // OR pieces to create new counter
      
      RptLookup[ii].RandomValue = counter;
      RptLookup[counter].ActualRepeat = ii;
    }
  }
}


/* ***************************************************************************** */

int GetUserRepeat (int random_repeat)
{
  if ((random_repeat >= 0) && (random_repeat < EVm_NUM_REPEAT)) {
    ReadyRepeats ();
    return (int) RptLookup[random_repeat].ActualRepeat;
  }
  return 0;
}




/* ***************************************************************************** */
void 
DisplayDPMInstruction (int16 value)
{
    TR_DEBUG0 (HARDWARE_SUPPORT, BIT_2, FALSE, "Called int16 DPMInstruction");
    int rpt_count = 0;
    rpt_count = GetUserRepeat (value & 0x7FF) & 0x7FF;

    if (value & 0x800)
	fprintf (evH_file, "    \tSHD\t%5d\t(0x%03X)", rpt_count + 1, (value & 0xFFF));
    else if (value) {
	fprintf (evH_file, "    \tRPT\t%5d\t(0x%03X)", rpt_count + 1, value);
    }

    int16 value_temp = value;

}


/* ***************************************************************************** */
boolean EvH_DPM::
ModeDisplayData ()
{
  /* make a EV_Pgid from a pin group name */
  evh_vectors_error += evH_GetPinGroup (evH_db_com.tokens[1], Pin_Group, number_of_pins, &pin_list_array);

  // Check to see if we're multi segment or not.
  boolean multisegment = IsMultiSegment ();
  
  if ((multisegment == FALSE) || (DOMAIN_NUM >= 0)) { 
    if (EvH_Pattern::DISPLAY_MODE == EVH_DISPLAY_NORMAL)
      return DisplayData ();
    return HfmDisplayData ();
  }
  else { // multisegment so go thru each segment we have pins for.
    boolean result = FALSE;
    StoreSegEn ();  // Store current SEGEN
    // Go thru and display for all segments that have pins in them.
    multisegment = CreateSegmentPinLists ();   
    if (multisegment == TRUE) {
      for (int nseg = 0; nseg < number_of_segments; nseg++) {
	if (segment_number_of_pins[nseg] > 0) { // have pins in this segment to display
	  EV_Pgid SegGroup;
	  SegGroup.Deallocate ();
	  SegGroup.Allocate ();
	  CreateSegmentPinGroup (SegGroup, nseg);
      
	  // copy this segment data into original pin stuff
	  Pin_Group = SegGroup;
	  number_of_pins = segment_number_of_pins[nseg];
	  pin_list_array = segment_pin_list_array[nseg];

	  int vsegid = WriteVSegEn (nseg);  
          EVP_DomainId domainId(vsegid);

	  fprintf (evH_file, "\nSegment: %s\n", EV_NS( domainId.GetDomainName() ));
	  if (EvH_Pattern::DISPLAY_MODE == EVH_DISPLAY_NORMAL)
	    result = DisplayData ();
	  else
	    result = HfmDisplayData ();
	}
      }
    }
    else { // cannot find segment information so just do origianl stuff
      if (EvH_Pattern::DISPLAY_MODE == EVH_DISPLAY_NORMAL)
	result =  DisplayData ();
      else
	result =  HfmDisplayData ();      
    }
    WriteSegEn ();  // put back SEGEN the way it originally was.
    return result;
  }
}


/* ***************************************************************************** */
boolean EvH_DPM::
DisplayData ()
{
    GetStartStopLoc (EVH_DPM);
    TR_DEBUG2 (HARDWARE_SUPPORT, BIT_2, FALSE, "EvH_DPM, evh_vectors_error = %d, pid1 = %d", evh_vectors_error, pid1);
    if ((evh_vectors_error) || (!pid1))
	return (FALSE);		       /* at this point abort on error */
    
    if (pid1 <= 0) {
	int start_add = -1;
	int abs_address = -1;
	int pat_offset = -1;
	int pat_pid = pid1;
	pat_offset = abs_address = offset1;
	evh_GetPID (EVr_DPM, abs_address, pat_pid, start_add, pat_offset);

    }
    int32 error;

    EV_PatternType memory_type;
    boolean StartLabelIsLabel = FALSE;
    boolean res = evH_GetPatMemoryType (memory_type, StartLabelIsLabel, TRUE, FALSE);

    int addr = 0;
    if (StartLabelIsLabel)  { // instructions are at half the pattern location.
      addr = evH_GetStartAddress (pid1);
    }

    if (memory_type.GetDataRatio() >= EVP_ExecuteDVM)
      {
	//Dpm pattern mode patterns only display correctly the display starts at an even vector
	if ((addr+offset1) & 0x1)
	  {
	    offset1 -= 1;
	    number_of_vectors++;
	    //	    display_vectors+=2;
	  }
      }
      
    GetVectorData (EVr_DPM, EVH_DPM, FALSE);
    X2present = evH_InX2Mode ();
    
    if (pid1 <= 0) 
	fprintf (evH_file, "** Absolute tester address specified for DPM, data: vector data per pin in hex.\n");
    
    if (X2present) fprintf (evH_file, "   Period and Micro-instr are only displayed for user vector in the second half of tester period.\n");
    ts_pin = GetTsPin();
    if(domain_value)
	fprintf(evH_file, "\t DOMAIN set to  %d \n",DOMAIN_NUM);
    if(TSINT_NUM)
	fprintf(evH_file, "\t TSINT set to  %d \n",TSINT_NUM);
    /* Get Pin Name Info and Display Header */
    (void) evH_gen_pin_header (evH_file, Pin_Group, header_start_offset,2, 0);	
    fprintf (evH_file, "  Period  Sync  VTrig  \tMicro-instr\t(DPAIM)\n");
    int pg_size = 0;
    int *pg_nums = ev_PG_Get_Pin_List(Pin_Group, pg_size);

    for (int index = 0; index < ((pg_size - 1)*3 + header_start_offset + 1); index++)
      fprintf(evH_file, " ");
    fprintf (evH_file, "           RS     RS   \t           \t       \n");    
    //   fprintf (evH_file, "                                 RS     RS");
    fprintf (evH_file, "\n");    
    char * wid_memory_char = (char *)wid_memory;
    char * sync_memory_char = (char *)wid_memory_aux;
    char * vxtri_memory_char = (char *) vx_trigger;    
    char mask = 0x80;
    int num_vecs = display_vectors;
    int count = (num_vecs + 3 + (offset1 & 3)) / 4;
    TR_DEBUG0 (HARDWARE_SUPPORT, BIT_3, FALSE, "after evH_gen_pin_header()");
    int32 *dpaim0 = new int32[count];  
    int32 *dpaim1 = new int32[count];
    int16 *shorts = new int16[num_vecs];


    int32 save_ptr = tr_read_int(TPA_0,DPASTR ,0,&error);

    int ii = 0;
    for (ii = 0; ii < count; ii++){
	tr_write_int(DPASTR, ~0  ,offset1+addr, TR_SECURITY_CODE);	
	dpaim0[ii] = tr_read_int(TPA_0, _DPAIM016 ,ts_pin, &error);
	dpaim1[ii] = tr_read_int(TPA_0, _DPAIM116 ,ts_pin, &error);
	addr  += 4;
    }
    SWAP_4_BYTES_ARRAY(dpaim0, count);  // swap data in the buffer for endian issue
    SWAP_4_BYTES_ARRAY(dpaim1, count);  // swap data in the buffer for endian issue
	   
    char * char_ptr0 = (char *)dpaim0;
    char * char_ptr1 = (char *)dpaim1;
    char_ptr0 += (offset1 & 0x3); // update the start pointer to the proper vector
    char_ptr1 += (offset1 & 0x3); // update the start pointer to the proper vector
	   
    int num_micro_inst_vecs = num_vecs;
    if (num_vecs & 0x1)
      num_micro_inst_vecs++;

    for (ii = 0; ii < num_micro_inst_vecs; ii++) 
	shorts[ii] = ((int) *char_ptr0++ ) | ((((int) *char_ptr1++) <<6) & 0xFC0);
	
    
    tr_write_int(DPASTR, ~0 ,save_ptr,TR_SECURITY_CODE); //restore

    for (int vec_number = 0; vec_number < num_vecs; vec_number++) {
	int X2cycle = 0;
	if ((pid1 <= 0) && X2present) X2cycle = 1;  //for absolute addresses, start with first cycle
	else X2cycle = X2present;

	if (TR_DEBUG (HARDWARE_SUPPORT, BIT_29, 0))
	    X2cycle = 1;
	OutputPatternLabel (vec_number, X2cycle, EVr_DPM);
	DisplayVectorData (vec_number);
	fprintf (evH_file, "  %02X", wid_memory_char[vec_number] & 0x3F);
	fprintf (evH_file, "     %01X%01X", ((sync_memory_char[vec_number] & 0x20) >> 5),((sync_memory_char[vec_number] & 0x10) >> 4));
	fprintf (evH_file, "     %01X%01X", ((vxtri_memory_char[vec_number] & 0x20) >> 5),((vxtri_memory_char[vec_number] & 0x10) >> 4));	
	if (evH_get_fmt0_tpa () & TPA_0) {
	    if (X2cycle) {
	        fprintf (evH_file, "\n");
	        vec_number++;
		X2cycle = 2;
		OutputPatternLabel (vec_number, X2cycle, EVr_DPM);
		DisplayVectorData (vec_number);
		fprintf (evH_file, "  %02X", wid_memory_char[vec_number] & 0x3F);
		fprintf (evH_file, "     %01X%01X", ((sync_memory_char[vec_number] & 0x20) >> 5),((sync_memory_char[vec_number] & 0x10) >> 4));
		fprintf (evH_file, "     %01X%01X", ((vxtri_memory_char[vec_number] & 0x20) >> 5),((vxtri_memory_char[vec_number] & 0x10) >> 4));	    }	 
	    DisplayDPMInstruction(shorts[vec_number]);
	}
	fprintf (evH_file, "\n");      /* End of Line */
	if ((mask = (mask >> 1) & 0x7F) == 0)
	    mask = 0x80;
    }//end of for (int vec_number = 0; vec_number < num_vecs; vec_number++)
    delete [] dpaim0;
    delete [] dpaim1;
    delete [] shorts;
    return (FALSE);
}//end of VX6 boolean EvH_DPM::DisplayData ()


/* ***************************************************************************** */
boolean EvH_DPM::
HfmDisplayData ()
{
    int add_tg_space = 5;

    GetStartStopLoc (EVH_DPM);
    TR_DEBUG2 (HARDWARE_SUPPORT, BIT_2, FALSE, "EvH_DPM, evh_vectors_error = %d, pid1 = %d", evh_vectors_error, pid1);
    if ((evh_vectors_error) || (!pid1))
	return (FALSE);		       /* at this point abort on error */
    
    if (pid1 <= 0) {
	int start_add = -1;
	int abs_address = -1;
	int pat_offset = -1;
	int pat_pid = pid1;
	pat_offset = abs_address = offset1;
	evh_GetPID (EVr_DPM, abs_address, pat_pid, start_add, pat_offset);

    }
    int32 error;

    EV_PatternType memory_type;
    boolean StartLabelIsLabel = FALSE;
    boolean res = evH_GetPatMemoryType (memory_type, StartLabelIsLabel, TRUE, FALSE);

    int addr = 0;
    if (StartLabelIsLabel)  { // instructions are at half the pattern location.
      addr = evH_GetStartAddress (pid1);
    }

    
    if (memory_type.GetDataRatio() >= EVP_ExecuteDVM)
      {
	//Dpm pattern mode patterns only display correctly the display starts at an even vector
	if ((addr+offset1) & 0x1)
	  {
	    offset1 -= 1;
	    number_of_vectors++;
	    //	    display_vectors+=2;
	  }
      }
      
   
    GetHfmVectorData (EVr_DPM, EVH_DPM, FALSE);
    X2present = evH_InX2Mode ();
    
    if (pid1 <= 0) 
	fprintf (evH_file, "** Absolute tester address specified for DPM, data: vector data per pin in hex.\n");
    
    if (X2present) fprintf (evH_file, "   Period and Micro-instr are only displayed for user vector in the first half of tester period.\n");
    ts_pin = GetTsPin();
    if(domain_value)
	fprintf(evH_file, "\t DOMAIN set to  %d \n",DOMAIN_NUM);
    if(TSINT_NUM)
	fprintf(evH_file, "\t TSINT set to  %d \n",TSINT_NUM);
    /* Get Pin Name Info and Display Header */
    (void) evH_gen_pin_header (evH_file, Pin_Group, header_start_offset + add_tg_space, 2, 0);	
    fprintf (evH_file, "  Period  Sync  \tMicro-instr\t(DPAIM)\n");
    
    char * wid_memory_char = (char *)wid_memory;
    char * sync_memory_char = (char *)wid_memory_aux;
   
    char mask = 0x80;
    int num_vecs = display_vectors;
    int count = (num_vecs + 3 + (offset1 & 3)) / 4;
    TR_DEBUG0 (HARDWARE_SUPPORT, BIT_3, FALSE, "after evH_gen_pin_header()");
    int32 *dpaim0 = new int32[count];  
    int32 *dpaim1 = new int32[count];
    int16 *shorts = new int16[num_vecs];


    int32 save_ptr = tr_read_int(TPA_0,DPASTR ,0,&error);
    
    int ii = 0;
    for (ii = 0; ii < count; ii++){
	tr_write_int(DPASTR, ~0  ,offset1+addr, TR_SECURITY_CODE);	
	dpaim0[ii] = tr_read_int(TPA_0, _DPAIM016 ,ts_pin, &error);
	dpaim1[ii] = tr_read_int(TPA_0, _DPAIM116 ,ts_pin, &error);
	addr  += 4;
    }
    SWAP_4_BYTES_ARRAY(dpaim0, count);  // swap data in the buffer for endian issue
    SWAP_4_BYTES_ARRAY(dpaim1, count);  // swap data in the buffer for endian issue
	   
    char * char_ptr0 = (char *)dpaim0;
    char * char_ptr1 = (char *)dpaim1;
    char_ptr0 += (offset1 & 0x3); // update the start pointer to the proper vector
    char_ptr1 += (offset1 & 0x3); // update the start pointer to the proper vector
	   
    int num_micro_inst_vecs = num_vecs;
    if (num_vecs & 0x1)
      num_micro_inst_vecs++;

    for (ii = 0; ii < num_micro_inst_vecs; ii++) 
	shorts[ii] = ((int) *char_ptr0++ ) | ((((int) *char_ptr1++) <<6) & 0xFC0);

    tr_write_int(DPASTR, ~0 ,save_ptr,TR_SECURITY_CODE); //restore

    for (int vec_number = 0; vec_number < num_vecs; vec_number++) {
	int X2cycle = 0;
	if ((pid1 <= 0) && X2present) X2cycle = 1;  //for absolute addresses, start with first cycle
	else X2cycle = X2present;

	if (TR_DEBUG (HARDWARE_SUPPORT, BIT_29, 0))
	    X2cycle = 1;

	// Parse vector data into TG data.
	ParseHfmVectorData (vec_number);

	// Each vector gets expanded into 4 TG values
	int tg_num = 0;
	for (tg_num = 0; tg_num < 4; tg_num++) {
	  if (tg_num == 0) {
	    OutputHfmPatternLabel (vec_number, X2cycle, EVr_DPM);
	  }
	  DisplayHfmTgLabel (tg_num, X2cycle);
	  DisplayHfmVectorData (tg_num, wid_memory_char[vec_number]);
	  if (tg_num == 0) {
	    fprintf (evH_file, "  %02X", wid_memory_char[vec_number] & 0x3F);
	    fprintf (evH_file, "     %02X", sync_memory_char[vec_number] & 0x3F);
	    DisplayDPMInstruction(shorts[vec_number]);
	  }
	  fprintf (evH_file, "\n");
	}
	
	if (evH_get_fmt0_tpa () & TPA_0) {
	    if (X2cycle) {
	      vec_number++;
	      ParseHfmVectorData (vec_number);
	      X2cycle = 2;
	      for (tg_num = 0; tg_num < 4; tg_num++) {
		if (tg_num == 0) {
		  OutputHfmPatternLabel (vec_number, X2cycle, EVr_DPM);
		}
		DisplayHfmTgLabel (tg_num, X2cycle);
		DisplayHfmVectorData (tg_num, wid_memory_char[vec_number]);
		if (tg_num == 0) {
		  fprintf (evH_file, "  %02X", wid_memory_char[vec_number] & 0x3F);
		  fprintf (evH_file, "     %02X", sync_memory_char[vec_number] & 0x3F);
		}
		fprintf (evH_file, "\n");      /* End of Line */
	      }
	    }	
	  }
	  if ((mask = (mask >> 1) & 0x7F) == 0)
	    mask = 0x80;
    }//end of for (int vec_number = 0; vec_number < num_vecs; vec_number++)
    delete [] shorts;
    delete [] dpaim0;
    delete [] dpaim1;
    return (FALSE);
} //end of VX6 boolean EvH_DPM::HfmDisplayData ()


/* ***************************************************************************** */


/* ***************************************************************************** */
EvH_MARKERS::EvH_MARKERS ()
{
}
/* ***************************************************************************** */
EvH_MARKERS::~EvH_MARKERS ()
{
}
/* ***************************************************************************** */
static void 
EvH_dt_str (tr_float_t dt, char *buf)
{
    if (dt == -1)
	sprintf (buf, "         ");
    else
	sprintf (buf, "%9.3fnS", dt * 1E9);

}
/* ***************************************************************************** */

#define FATGxxEV_SHIFT 16
#define TGRG12EV_MASK 0xF
#define TGRG34EV_MASK 0xF
#define evH_TG1  0
#define evH_TG2  1
#define evH_TG3  2
#define evH_TG4  3
#define evH_TG13_EMR 0x40
#define evH_TG24_EMR 0x400000

static void 
EvH_output_markers (boolean drive, tr_float_t d1, tr_float_t d2, tr_float_t d3, tr_float_t d4, int tgr12ev_data, int tgr34ev_data)
{
    char buf[20];
    if (drive == TRUE) {	// Drive events
	EvH_dt_str (d1, buf);    
	fprintf (evH_file, "%15s%12s%1s", EV_NS(buf), EV_NS(evH_drive_event_name[evH_TG1][tgr12ev_data & TGRG12EV_MASK]),                     tgr12ev_data & evH_TG13_EMR ? "*" : " ");
	EvH_dt_str (d2, buf);							
	fprintf (evH_file, "%15s%12s%1s", EV_NS(buf), EV_NS(evH_drive_event_name[evH_TG2][(tgr12ev_data >> FATGxxEV_SHIFT) & TGRG12EV_MASK]), tgr12ev_data & evH_TG24_EMR ? "*" : " ");
	EvH_dt_str (d3, buf);							
	fprintf (evH_file, "%15s%12s%1s", EV_NS(buf), EV_NS(evH_drive_event_name[evH_TG3][tgr34ev_data & TGRG34EV_MASK]),                     tgr34ev_data & evH_TG13_EMR ? "*" : " ");
	EvH_dt_str (d4, buf);							
	fprintf (evH_file, "%15s%12s%1s", EV_NS(buf), EV_NS(evH_drive_event_name[evH_TG4][(tgr34ev_data >> FATGxxEV_SHIFT) & TGRG34EV_MASK]), tgr34ev_data & evH_TG24_EMR ? "*" : " ");
    }
    else {	// Response events
	EvH_dt_str (d1, buf);    
	fprintf (evH_file, "%15s%12s%1s", EV_NS(buf), EV_NS(evH_response_event_name[evH_TG1][tgr12ev_data & TGRG12EV_MASK]),                     tgr12ev_data & evH_TG13_EMR ? "*" : " ");
	EvH_dt_str (d2, buf);							
	fprintf (evH_file, "%15s%12s%1s", EV_NS(buf), EV_NS(evH_response_event_name[evH_TG2][(tgr12ev_data >> FATGxxEV_SHIFT) & TGRG12EV_MASK]), tgr12ev_data & evH_TG24_EMR ? "*" : " ");
	EvH_dt_str (d3, buf);							
	fprintf (evH_file, "%15s%12s%1s", EV_NS(buf), EV_NS(evH_response_event_name[evH_TG3][tgr34ev_data & TGRG34EV_MASK]),                     tgr34ev_data & evH_TG13_EMR ? "*" : " ");
	EvH_dt_str (d4, buf);							
	fprintf (evH_file, "%15s%12s%1s", EV_NS(buf), EV_NS(evH_response_event_name[evH_TG4][(tgr34ev_data >> FATGxxEV_SHIFT) & TGRG34EV_MASK]), tgr34ev_data & evH_TG24_EMR ? "*" : " ");
    }
}
/* ***************************************************************************** */
static void 
EvH_output_markers_hex (int tg1, int tg2, int tg3, int tg4, int fatg12ev_data, int fatg34ev_data)
{
    fprintf (evH_file, "\t  (0x%05X)  (0x%08X)", tg1, fatg12ev_data) ;
    fprintf (evH_file, "    (0x%05X)  (0x%08X)", tg2, fatg12ev_data);
    fprintf (evH_file, "    (0x%05X)  (0x%08X)", tg3, fatg34ev_data);
    fprintf (evH_file, "    (0x%05X)  (0x%08X)", tg4, fatg34ev_data);

}

/* ***************************************************************************** */
static int
EvH_read_executed_event (int ltsptr, EV_Pgid pin, reg_names ev_name)
{
    int error = 0;
    int tg_ev_data = (tr_read_int (TPA_0, ev_name, pin, &error));

    if(((tg_ev_data & evH_TG13_EMR) || (tg_ev_data & evH_TG24_EMR)) && (ltsptr < 64)) {
	tr_write_int (FATSPTR,  pin, (ltsptr + 64) | EVr_FATSPTR_WP, TR_SECURITY_CODE);
	int upper_bank_event =  tr_read_int (TPA_0, ev_name, pin, &error);
	tr_write_int (FATSPTR,  pin, ltsptr | EVr_FATSPTR_WP, TR_SECURITY_CODE);   // restore origitanl fatsptr

	if (tg_ev_data & evH_TG13_EMR) {
	    tg_ev_data = (tg_ev_data & ~TGRG12EV_MASK) | (upper_bank_event & TGRG12EV_MASK);   // replace event only from upper bank
	}
	if (tg_ev_data & evH_TG24_EMR) {
	    tg_ev_data = (tg_ev_data & ~(TGRG12EV_MASK << FATGxxEV_SHIFT)) | (upper_bank_event & (TGRG12EV_MASK << FATGxxEV_SHIFT)); // replace event only from upper bank
	}
    }
    return tg_ev_data;
}

/* ***************************************************************************** */
void EvH_MARKERS::
EvH_Display_marker_pins (int &pin, int &max_pin_name_len, int &X2cycle)
{
    switch (X2cycle) {		     
    case 1:
	if (number_of_pins < 1)
	    fprintf (evH_file, "  ");
	else
	    evH_OutputPinNames (pin, pin_list_array, max_pin_name_len);
	fprintf (evH_file, "   ");

	break;
    case 2:
	evH_OutputSpacesNText (max_pin_name_len - 1, "   ", 0);

	break;
    default:
	if (number_of_pins < 1)
	    fprintf (evH_file, "  ");
	else {
	    evH_OutputPinNames (pin, pin_list_array, max_pin_name_len);
	    fprintf (evH_file, "   ");
	}

    }
}



/* ***************************************************************************** */
boolean EvH_MARKERS::
DisplayData ()
{
  /* make a EV_Pgid from a pin group name */
  evh_vectors_error += evH_GetPinGroup (evH_db_com.tokens[1], Pin_Group, number_of_pins, &pin_list_array);

  // Check to see if we're multi segment or not.
  boolean multisegment = IsMultiSegment ();
  
  if ((multisegment == FALSE) || (DOMAIN_NUM >= 0)) { 
    return DisplaySegmentData ();
  }
  else { // multisegment so go thru each segment we have pins for.
    boolean result = FALSE;
    StoreSegEn ();  // Store current SEGEN
    // Go thru and display for all segments that have pins in them.
    multisegment = CreateSegmentPinLists ();   
    if (multisegment == TRUE) {
      for (int nseg = 0; nseg < number_of_segments; nseg++) {
	if (segment_number_of_pins[nseg] > 0) { // have pins in this segment to display
	  EV_Pgid SegGroup;
	  SegGroup.Deallocate ();
	  SegGroup.Allocate ();
	  CreateSegmentPinGroup (SegGroup, nseg);
      
	  // copy this segment data into original pin stuff
	  Pin_Group = SegGroup;
	  number_of_pins = segment_number_of_pins[nseg];
	  pin_list_array = segment_pin_list_array[nseg];

	  int vsegid = WriteVSegEn (nseg); 
          EVP_DomainId domainId(vsegid);
 
	  fprintf (evH_file, "\nSegment: %s\n", EV_NS( domainId.GetDomainName()));
	  result = DisplaySegmentData ();
	}
      }
    }
    else { // cannot find segment information so just do origianl stuff
      result = DisplaySegmentData ();
    }
    WriteSegEn ();  // put back SEGEN the way it originally was.
    return result;
  }
}



/* ***************************************************************************** */
boolean EvH_MARKERS::
DisplaySegmentData ()
{
    GetStartStopLoc (EVH_MARKERS);
    TR_DEBUG2 (HARDWARE_SUPPORT, BIT_2, FALSE, "EvH_MARKERS, evh_vectors_error = %d, pid1 = %d", evh_vectors_error, pid1);
    if ((evh_vectors_error) || (!pid1))
	return (FALSE);		       /* at this point abort on error */

    if (pid1 > 0)
	GetVectorData (EVr_ATTR, EVH_MARKERS, TRUE);	/* get timing map if label is specified */
    else {
	wid_memory = new int32[number_of_vectors];
	for (int i = 0; i < number_of_vectors; i++)
	    wid_memory[i] = i + offset1;
    }

    char *per_map = period_map;
    int max_pin_name_len = evh_MaxPinNameLen (number_of_pins, pin_list_array);
    fprintf (evH_file,"\nD = Drive markers ; R = Response markers; * = TG uses EMR mode;");
    for (int count = 0; count < number_of_vectors; count++) {
	fprintf (evH_file, "\nLocation: ");
	OutputPatternLabel (count);
	/* output period value */
	int FTset = 0, RTset = 0, PerTset=0;
	//int Tset8 = 0, Tset16 = 0;

	tr_float_t period = 0;
	if (pid1 > 0) PerTset = (*per_map++) & 0x3F;
	else PerTset = FTset = RTset = (offset1 + count);
	tr_write_int (TSPLTSA, ~0, PerTset, TR_SECURITY_CODE);

	{
	  fprintf (evH_file, "\n");
	  for (int tpa = 0; tpa <= 1; tpa++) {
	    int tpa_num = 1 << tpa;
	    TSPer = 0;
	    if (tpa_num & evH_get_fmt0_tpa ()) {

	      TSPer = tr_read_float ((tr_tpa_number) tpa_num, TSPER, fmt0_pin);

	      TR_DEBUG1 (HARDWARE_SUPPORT, BIT_3, FALSE, "TSPer = %f", TSPer);
	      fprintf (evH_file, "TPA# %d,  Period: %sS,  ts:%2d\n",  tpa, EV_NS(feng (TSPer, 7)), PerTset);
	    }
	  }
	}

	for (int space_count = 0; space_count < (max_pin_name_len + 6); space_count++)
	  fprintf (evH_file, " ");
   	fprintf (evH_file, "%12stg1 %2stg1-event %12stg2 %2stg2-event %12stg3 %2stg3-event %12stg4 %2stg4-event\n", 
		 EV_NS(EVH_SPACES), EV_NS(EVH_SPACES), EV_NS(EVH_SPACES), EV_NS(EVH_SPACES), 
                 EV_NS(EVH_SPACES), EV_NS(EVH_SPACES), EV_NS(EVH_SPACES), EV_NS(EVH_SPACES));
	
	tr_float_t tgd1_data, tgd2_data, tgd3_data, tgd4_data, tgr1_data, tgr2_data, tgr3_data, tgr4_data;
	
	int32 *vector = (int32 *) vectors; // should be of type EVr_ATTR so don't worry about cpm_vectors
	X2present = GetX2present (count, EVr_ATTR);

	for (int pin = 0; pin < number_of_pins; pin++) {	/* output markers for each pin */

	    int X2cycle = 0;
	    if (X2present)
		X2cycle = 1;

	    EvH_Display_marker_pins (pin, max_pin_name_len, X2cycle);	/* output pin name */

	 
	    /* Get timing values if a number has not been specified */
	    if (pid1 > 0) {
		FTset = ((vector[pin * number_of_vectors + count] & ATTR_ftmap_MASK) >> ATTR_ftmap_SHIFT) & 0x1F;

		RTset = FTset;
		/*if (X2present) {
		    Tset16 = FTset | 0x10;
		    Tset8 = FTset | 0x8;
		}*/
	    }
	    TR_DEBUG4 (HARDWARE_SUPPORT, BIT_3, FALSE, "pin = %d, pin_list_array[pin]= %d, FTset = %d, RTset = %d", pin, pin_list_array[pin], FTset, RTset);
	    tr_write_int (FATSPTR,  pin_list_array[pin], FTset | EVr_FATSPTR_WP, TR_SECURITY_CODE);
	
	    tr_write_int (TSPLTSA, ~0, PerTset, TR_SECURITY_CODE);
	    int error = 0;
	    tgd1_data = (tr_read_float (TPA_0, FATG1_DWC, pin_list_array[pin]));
	    tgd2_data = (tr_read_float (TPA_0, FATG2_DWC, pin_list_array[pin]));
	    tgd3_data = (tr_read_float (TPA_0, FATG3_DWC, pin_list_array[pin]));
	    tgd4_data = (tr_read_float (TPA_0, FATG4_DWC, pin_list_array[pin]));
	    int tgd12ev_data = EvH_read_executed_event (FTset, pin_list_array[pin], TGD12EV);
            int tgd34ev_data = EvH_read_executed_event (FTset, pin_list_array[pin], TGD34EV);

	    tgr1_data = (tr_read_float (TPA_0, FATG1_RWC, pin_list_array[pin]));
	    tgr2_data = (tr_read_float (TPA_0, FATG2_RWC, pin_list_array[pin]));
	    tgr3_data = (tr_read_float (TPA_0, FATG3_RWC, pin_list_array[pin]));
	    tgr4_data = (tr_read_float (TPA_0, FATG4_RWC, pin_list_array[pin]));	    
	    int tgr12ev_data =  EvH_read_executed_event (FTset, pin_list_array[pin], TGR12EV);
	    int tgr34ev_data =  EvH_read_executed_event (FTset, pin_list_array[pin], TGR34EV);

	    fprintf (evH_file, " D:");
	    EvH_output_markers (TRUE, tgd1_data, tgd2_data,tgd3_data ,tgd4_data ,tgd12ev_data, tgd34ev_data);
	    fprintf (evH_file, "\n");
	    for (int space_count = 0; space_count < (max_pin_name_len + 4); space_count++)
	      fprintf (evH_file, " ");
	    fprintf (evH_file, "R:");
	    EvH_output_markers (FALSE, tgr1_data, tgr2_data,tgr3_data ,tgr4_data ,tgr12ev_data, tgr34ev_data);
	    fprintf (evH_file, "\n");
	    
	    if(TR_DEBUG(HARDWARE_SUPPORT, BIT_9, 0)){ // Added to help HW stored states debugging
	      
	      int tg1 = (tr_read_int (TPA_0, TGD1, pin_list_array[pin], &error));
	      int tg2 = (tr_read_int (TPA_0, TGD2, pin_list_array[pin], &error));
	      int tg3 = (tr_read_int (TPA_0, TGD3, pin_list_array[pin], &error));
	      int tg4 = (tr_read_int (TPA_0, TGD4, pin_list_array[pin], &error));
	      int tg12 = (tr_read_int (TPA_0, TGD12EV, pin_list_array[pin], &error));
	      int tg34 = (tr_read_int (TPA_0, TGD34EV, pin_list_array[pin], &error));
	      EvH_output_markers_hex (tg1, tg2,tg3 ,tg4 ,tg12, tg34);
	      fprintf (evH_file, "\n");
	      tg1 = (tr_read_int (TPA_0, TGR1, pin_list_array[pin], &error));
	      tg2 = (tr_read_int (TPA_0, TGR2, pin_list_array[pin], &error));
	      tg3 = (tr_read_int (TPA_0, TGR3, pin_list_array[pin], &error));
	      tg4 = (tr_read_int (TPA_0, TGR4, pin_list_array[pin], &error));	      
	      tg12 = (tr_read_int (TPA_0, TGR12EV, pin_list_array[pin], &error));
	      tg34 = (tr_read_int (TPA_0, TGR34EV, pin_list_array[pin], &error));
	      EvH_output_markers_hex (tg1, tg2, tg3 ,tg4 ,tg12, tg34);
	      fprintf (evH_file, "\n");
	    
	    }

	}
	if (pid1 <= 0) {
	    PerTset++;
	    FTset++;
	    RTset++;
	}
    }
    return (FALSE);
}
/* ***************************************************************************** */
EvH_SS_MARKERS::EvH_SS_MARKERS ()
{
}
/* ***************************************************************************** */
EvH_SS_MARKERS::~EvH_SS_MARKERS ()
{
}
/* ***************************************************************************** */
boolean EvH_SS_MARKERS::
DisplayData ()
{
    return (FALSE);
}

/* ***************************************************************************** */
EvH_PAT_LOG::EvH_PAT_LOG ()
{
}

/* ***************************************************************************** */
EvH_PAT_LOG::~EvH_PAT_LOG ()
{
}

/* ***************************************************************************** */
void EvH_DisplayPinData(int count,int number_of_pins,char *vector, int vector_len, ev_PT_patt_types mem_type = EVr_CPM)
{
	for (int pin = 0; pin < number_of_pins; pin++) {
	    switch (mem_type){
	    case EVr_PLOG:
	       if(TR_DEBUG (HARDWARE_SUPPORT, BIT_11, FALSE)){
		  int data = (vector[(pin * vector_len) + count] >>6) & 0x3;
		  fprintf (evH_file, "%d.%02d ", (data & 0x3), ((vector[(pin * vector_len) + count]) & 0x3F));//print Pin Data in decimal
	        } else
		    fprintf (evH_file, "%02X ", (vector[(pin * vector_len) + count] ) & 0xFF);// Pin Data in Hex
	      break;	    
	    case EVr_FLOG:
		if(TR_DEBUG (HARDWARE_SUPPORT, BIT_11, FALSE)){
	    	    int data = (vector[(pin * vector_len) + count]);
		    fprintf (evH_file, "%02d ", ((vector[(pin * vector_len) + count]) & 0xF));
	        } else
	           fprintf (evH_file, "%X ", (vector[(pin * vector_len) + count] & 0xF));
		break;
	    default:
		fprintf (evH_file, "%d", (vector[(pin * vector_len) + count]) & 0x3);
	    }
	}
}



/* ***************************************************************************** */
boolean EvH_PAT_LOG::
DisplayData ()
{
  /* make a EV_Pgid from a pin group name */
  //evh_vectors_error += evH_GetPinGroup (evH_db_com.tokens[1], Pin_Group, number_of_pins, &pin_list_array);
  evh_vectors_error += evH_GetDigitalPinGroup (evH_db_com.tokens[1], Pin_Group, number_of_pins, pin_list_array);
  if( 0 == number_of_pins ) 
  {
    return TRUE;
  }

  // Check to see if we're multi segment or not.
  boolean multisegment = IsMultiSegment ();
  
  if ((multisegment == FALSE) || (DOMAIN_NUM >= 0)) { 
    return DisplaySegmentData ();
  }
  else { // multisegment so go thru each segment we have pins for.
    boolean result = FALSE;
    StoreSegEn ();  // Store current SEGEN
    // Go thru and display for all segments that have pins in them.
    multisegment = CreateSegmentPinLists ();   
    if (multisegment == TRUE) {
      for (int nseg = 0; nseg < number_of_segments; nseg++) {
	if (segment_number_of_pins[nseg] > 0) { // have pins in this segment to display
	  EV_Pgid SegGroup;
	  SegGroup.Deallocate ();
	  SegGroup.Allocate ();
	  CreateSegmentPinGroup (SegGroup, nseg);
      
	  // copy this segment data into original pin stuff
	  Pin_Group = SegGroup;
	  number_of_pins = segment_number_of_pins[nseg];
	  pin_list_array = segment_pin_list_array[nseg];

	  int vsegid = WriteVSegEn (nseg); 
          EVP_DomainId domainId(vsegid);
 
	  fprintf (evH_file, "\nSegment: %s\n", EV_NS( domainId.GetDomainName()));
	  result = DisplaySegmentData ();
	}
      }
    }
    else { // cannot find segment information so just do origianl stuff
      result = DisplaySegmentData ();
    }
    WriteSegEn ();  // put back SEGEN the way it originally was.
    return result;
  }
}

/* ***************************************************************************** */
boolean EvH_PAT_LOG::
DisplaySegmentData ()
{
    GetStartStopLoc (EVH_PATTERN_LOG);
    TR_DEBUG2 (HARDWARE_SUPPORT, BIT_2, FALSE, "EvH_PATTERN_LOG, evh_vectors_error = %d, pid1 = %d", evh_vectors_error, pid1);
    if ((evh_vectors_error) || (!pid1)) return (FALSE);		       /* at this point abort on error */

    int32 ins_size = sizeof (int32) * number_of_vectors ;
    int cpmald_data[PINS_PER_TPA + 1];  //maximum no of pins = 1024
    int dpmald_data[PINS_PER_TPA + 1];
    int fcntld_data[PINS_PER_TPA + 1];
    int rcntld_data[PINS_PER_TPA + 1];
    int sqstld_data[PINS_PER_TPA + 1];		

    GetVectorData (EVr_PLOG, EVH_PATTERN_LOG, FALSE);
    X2present = evH_InX2Mode ();

    fprintf (evH_file, "\tPattern Log data ");

    if (X2present) {
      fprintf (evH_file, "       Address is displayed as user-addr-in-decimal followed by user-addr-in-hex in parenthesis.\n");
      fprintf (evH_file, "       CPM LOG, DPM LOG, FAIL COUNTER  and PTSA log are based on tester cycle and not user cycle.\n");
    }

    int pin_spacing = 2;
    int32 error = 0;
    int pmdg_data = (tr_read_int( TPA_0, PMDG, 0, &error)>>8) & 0x1F;
    fprintf (evH_file, "Mode:  %s \n", dlog_mode[pmdg_data]);
    if (pmdg_data <=3) fprintf(evH_file, "%s",dlog_type[pmdg_data & 3]); // print info for DLOGA/DLOGB/DLOGC/DLOGD

    if(TR_DEBUG (HARDWARE_SUPPORT, BIT_11, FALSE)){
	pin_spacing = 4; // for output in decimal
	fprintf(evH_file, "Pin data is in decimal. \n");
	fprintf(evH_file, "       The format is: S.PP, where S is the Pattern Select (0=CPM, 1=DPM, 2=SPG, 3=APG), PP is pattern data. \n");
    }
    else
	fprintf(evH_file, "\n              Pin data is displayed in hex. \n");
 
    if(domain_value)    fprintf(evH_file, "\t DOMAIN set to  %d \n",DOMAIN_NUM);
    if(TSINT_NUM)       fprintf(evH_file, "\t TSINT set to  %d \n",TSINT_NUM);
    if(TSINT_NUM == -1) fprintf(evH_file, "\t TSINT set to  %d \n",TSINT_NUM);

    ts_pin = GetTsPin();
    switch (pmdg_data){
    case 0: //DLOGA No Pin Data to be displayed so no pin header
	fprintf (evH_file, "\n");
	fprintf(evH_file, "          ");
	break;
    case 1: //DLOGB	
    case 2: //DLOGC	
    case 3: //DLOGD	
	    (void) evH_gen_pin_header (evH_file, Pin_Group, header_start_offset, pin_spacing, 0); 
	break;
    default:
	break;
    }
    if (TSINT_NUM != -1) {
    if (pmdg_data == 2){ //DLOGC 
	fprintf (evH_file, "               TEST COUNTER          PAV            "); // No CPM/DPM Log, PTSA data and Scan shift count
	fprintf (evH_file, "\n");	
    }
    else{
	fprintf (evH_file, "        CPM LOG       DPM LOG     ");
	fprintf (evH_file, "       TEST COUNTER        TIME COUNTER       SEQTABLE LOG       PTSA LOG:PAV            SCAN SHIFT COUNT");
	fprintf (evH_file, "\n");
    }
    
    }
    else {
	fprintf (evH_file, "        CPM LOG       DPM LOG     ");
	fprintf (evH_file, "       TEST COUNTER        TIME COUNTER       SEQTABLE LOG       PTSA LOG:PAV            SCAN SHIFT COUNT");
	fprintf (evH_file, "\n");
    }
    
   
    TR_DEBUG0 (HARDWARE_SUPPORT, BIT_3, FALSE, "after evH_gen_pin_header()");
   for (int count = 0; count < number_of_vectors; count++) {
        int x2cycle = 1;
	OutputPatternLabel (count, x2cycle, EVr_PLOG);
        tr_write_int(LGPTR, pin_list_array[0], (offset1+count), TR_SECURITY_CODE); 
	
	char cpmald_data_flag = ' '; 
	char dpmald_data_flag = ' ';
	char fcntld_data_flag = ' ';
	char rcntld_data_flag = ' '; 
	char sqstld_data_flag = ' ';    	
	int max_tester_channel = 0;
	int min_tester_channel = 1024;
	cpmald_data[PINS_PER_TPA] = tr_read_int(TPA_0, CPMALD,ts_pin, &error) ;
	dpmald_data[PINS_PER_TPA] = tr_read_int(TPA_0, DPALD, ts_pin, &error);		
	fcntld_data[PINS_PER_TPA] = tr_read_int(TPA_0, FCNTLD,ts_pin, &error);
	rcntld_data[PINS_PER_TPA] = tr_read_int(TPA_0, RLCNTD,ts_pin, &error);
	sqstld_data[PINS_PER_TPA] = tr_read_int(TPA_0, SQSTLD,ts_pin, &error);
        int pin = 0;
	for (pin = 0; pin < number_of_pins; pin++){ 
	    cpmald_data[pin] = tr_read_int(TPA_0, CPMALD, pin_list_array[pin], &error) ;
	    dpmald_data[pin] = tr_read_int(TPA_0, DPALD,  pin_list_array[pin], &error);		
	    fcntld_data[pin] = tr_read_int(TPA_0, FCNTLD, pin_list_array[pin], &error);
	    rcntld_data[pin] = tr_read_int(TPA_0, RLCNTD, pin_list_array[pin], &error);
	    sqstld_data[pin] = tr_read_int(TPA_0, SQSTLD, pin_list_array[pin], &error);
	    EV_Pgid pgid = pin_list_array[pin];
	    int tester_channel = pgid.GetTCNum(EV_CURTP->GetDisplayableSite ());
	    if (tester_channel < min_tester_channel) min_tester_channel = tester_channel;
	    if (tester_channel > max_tester_channel) max_tester_channel = tester_channel;
	}

	for ( pin = 1; pin < number_of_pins; pin++){ 
	    if ((cpmald_data[0] & 0xFFF) != (cpmald_data[pin] & 0xFFF))	          cpmald_data_flag = '*';
	    if ((dpmald_data[0] & 0xFFFFFFF) != (dpmald_data[pin] & 0xFFFFFFF))	  dpmald_data_flag = '*';
	    if ((fcntld_data[0] & 0xFFFFFFFF) != (fcntld_data[pin] & 0xFFFFFFFF)) fcntld_data_flag = '*';
	    if ((rcntld_data[0] & 0xFFFFFFFF) != (rcntld_data[pin] & 0xFFFFFFFF)) rcntld_data_flag = '*';
	    if ((sqstld_data[0] & 0xFFFFFFFF) != (sqstld_data[pin] & 0xFFFFFFFF)) sqstld_data_flag = '*';
	}	      

	switch (pmdg_data){
	case 0: //DLOGA
	    break; // no need to print Pin Data since DLOGA has 0 bits source select, 0 bits pattern data
	case 1://DLOGB
	case 2://DLOGC
	case 3://DLOGD
	    EvH_DisplayPinData(count,number_of_pins, vectors, vector_len, EVr_PLOG); 
	    if (X2present) {
	        count++;
		x2cycle = 2;
		fprintf (evH_file, "\n");
		OutputPatternLabel (count, x2cycle, EVr_PLOG);
		EvH_DisplayPinData(count, number_of_pins, vectors, vector_len, EVr_PLOG); // should be EVr_PLOG so don't worry about cpm_vectors
	    }
	    break;
	default:
	    break;
	}
	if(TSINT_NUM != -1){
	    if (pmdg_data == 2){ //DLOGC.  No CPM/DPM Log, PTSA data and Scan shift count
		fprintf (evH_file, "  %12u(0x%08X)%c",fcntld_data[0], fcntld_data[0], fcntld_data_flag); // fail count log (Test Counter)
		fprintf (evH_file, "     %02d(0x%02X)", ((cpmald_data[0] >> 24) & 0xFF), ((cpmald_data[0] >> 24) & 0xFF)); //period accumulate value
		fprintf (evH_file, "\n");  	     
	    }
	    else{
		fprintf (evH_file, "  %5d(0x%03X)%c %5d(0x%07X)%c", (cpmald_data[PINS_PER_TPA] & 0xFFF), (cpmald_data[PINS_PER_TPA] & 0xFFF), cpmald_data_flag,
			 (dpmald_data[0] & 0xFFFFFFF), (dpmald_data[PINS_PER_TPA] & 0xFFFFFFF), dpmald_data_flag);
		fprintf (evH_file, " %6u(0x%08X)%c",fcntld_data[PINS_PER_TPA], fcntld_data[PINS_PER_TPA], fcntld_data_flag); // fail count log (Test Counter)
		fprintf (evH_file, " %6u(0x%08X)%c",rcntld_data[PINS_PER_TPA], rcntld_data[PINS_PER_TPA], rcntld_data_flag); // Real Time Count Log (Time Counter)
		fprintf (evH_file, " %6u(0x%03X)%c",(sqstld_data[PINS_PER_TPA]&0xFFF), (sqstld_data[PINS_PER_TPA]&0xFFF), sqstld_data_flag); // Sequence Table entries count Log	
		fprintf (evH_file, "        %2d(0x%02X):",((cpmald_data[PINS_PER_TPA] >> 18) & 0x3F), ((cpmald_data[PINS_PER_TPA] >> 18) & 0x3F)); //period timeset address
		fprintf (evH_file, "%02d(0x%02X)", ((cpmald_data[PINS_PER_TPA] >> 24) & 0xFF), ((cpmald_data[PINS_PER_TPA] >> 24) & 0xFF)); //period accumulate value
		fprintf (evH_file, "            %02d(0x%02X)", ((cpmald_data[PINS_PER_TPA] >> 12) & 0x3F), ((cpmald_data[PINS_PER_TPA] >> 12) & 0x3F)); //scan shift count                            
		fprintf (evH_file, "\n");
	    }
	}
	else {
	    int count_space = 0;
	    for (int tester_ch = (min_tester_channel & 0xFFFF0); tester_ch <= (max_tester_channel & 0xFFFF0); (tester_ch = tester_ch+16)){
		int tch_pgid = -1- tester_ch;
		
		cpmald_data[0] = tr_read_int(TPA_0, CPMALD, tch_pgid, &error);
		dpmald_data[0] = tr_read_int(TPA_0, DPALD, tch_pgid, &error);		
		fcntld_data[0] = tr_read_int(TPA_0, FCNTLD, tch_pgid, &error);
		if(count_space){
		for (int space_count = 0; space_count < ((3*(number_of_pins +5) - 1)); space_count++)
		    fprintf (evH_file, " ");}
		fprintf (evH_file, "  %5d(0x%03X) %5d(0x%07X)", (cpmald_data[0] & 0xFFF), (cpmald_data[0] & 0xFFF),
			 (dpmald_data[0] & 0xFFFFFFF), (dpmald_data[0] & 0xFFFFFFF));
		fprintf (evH_file, " %12u(0x%08X)",fcntld_data[0], fcntld_data[0]); // fail count log (Test Counter)
		fprintf (evH_file, " %6u(0x%08X)",rcntld_data[0], rcntld_data[0]);  // Real Time Count log (Test Counter)
		fprintf (evH_file, " %6u(0x%08X)",sqstld_data[0], sqstld_data[0]);  // Sequence Table entries count Log	
		fprintf (evH_file, "        %2d(0x%02X):",((cpmald_data[0] >> 18) & 0x3F), ((cpmald_data[0] >> 18) & 0x3F)); //period timeset address
		fprintf (evH_file, "%02d(0x%02X)", ((cpmald_data[0] >> 24) & 0xFF), ((cpmald_data[0] >> 24) & 0xFF)); //period accumulate value
		fprintf (evH_file, "            %02d(0x%02X)", ((cpmald_data[0] >> 12) & 0x3F), ((cpmald_data[0] >> 12) & 0x3F)); //scan shift count                            
		fprintf (evH_file, "\n");
		count_space++;
	    }	    
	}
	
    } // for (int count = 0; count < num_vecs; count++) 
    return (FALSE);

}// end of  boolean EvH_PAT_LOG:: DisplayData () for VX6

/* ***************************************************************************** */
EvH_PATTERN_SELECT::EvH_PATTERN_SELECT ()
{
}
/* ***************************************************************************** */
EvH_PATTERN_SELECT::~EvH_PATTERN_SELECT ()
{
}

/* ***************************************************************************** */
boolean EvH_PATTERN_SELECT::
DisplayData ()
{
  /* make a EV_Pgid from a pin group name */
  evh_vectors_error += evH_GetPinGroup (evH_db_com.tokens[1], Pin_Group, number_of_pins, &pin_list_array);

  // Check to see if we're multi segment or not.
  boolean multisegment = IsMultiSegment ();
  
  if ((multisegment == FALSE) || (DOMAIN_NUM >= 0)) {  
    return DisplaySegmentData ();
  }
  else { // multisegment so go thru each segment we have pins for.
    boolean result = FALSE;
    StoreSegEn ();  // Store current SEGEN
    // Go thru and display for all segments that have pins in them.
    multisegment = CreateSegmentPinLists ();   
    if (multisegment == TRUE) {
      for (int nseg = 0; nseg < number_of_segments; nseg++) {
	if (segment_number_of_pins[nseg] > 0) { // have pins in this segment to display
	  EV_Pgid SegGroup;
	  SegGroup.Deallocate ();
	  SegGroup.Allocate ();
	  CreateSegmentPinGroup (SegGroup, nseg);
      
	  // copy this segment data into original pin stuff
	  Pin_Group = SegGroup;
	  number_of_pins = segment_number_of_pins[nseg];
	  pin_list_array = segment_pin_list_array[nseg];

	  int vsegid = WriteVSegEn (nseg);  
          EVP_DomainId domainId(vsegid);

	  fprintf (evH_file, "\nSegment: %s\n", EV_NS( domainId.GetDomainName() ));
	  result = DisplaySegmentData ();
	}
      }
    }
    else { // cannot find segment information so just do origianl stuff
      result = DisplaySegmentData ();
    }
    WriteSegEn ();  // put back SEGEN the way it originally was.
    return result;
  } 
}

/* ***************************************************************************** */
boolean EvH_PATTERN_SELECT::
DisplaySegmentData ()
{
    GetStartStopLoc (EVH_PATTERN_SELECT);
    TR_DEBUG2 (HARDWARE_SUPPORT, BIT_2, FALSE, "EvH_PATTERN_SELECT, evh_vectors_error = %d, pid1 = %d", evh_vectors_error, pid1);
    if ((evh_vectors_error) || (!pid1))
    return (FALSE);            /* at this point abort on error */
 
    GetVectorData (EVr_CPM, EVH_CPM, FALSE);
    fprintf (evH_file, "   Pattern Select data: P => Pattern,C => CPM, D => DPM, A => APG, '-' => data not applicable\n");

    int vec_number = 0;
    X2present = evH_InX2Mode ();    
    
    TR_DEBUG0 (HARDWARE_SUPPORT, BIT_3, FALSE, "before evH_gen_pin_header()");

    (void) evH_gen_pin_header (evH_file, Pin_Group, header_start_offset, 0, 0);	
    fprintf (evH_file, " Period\n");
    TR_DEBUG0 (HARDWARE_SUPPORT, BIT_3, FALSE, "after evH_gen_pin_header()");
 
    /* output the contents of pat select data */
    char * wid_memory_char = (char *)wid_memory; 

    int X2cycle = 1;
    
    // VX6 has 1 set of Pattern Select bits for SVM and DVM
    // In SVM, 1 Pattern Select for 1 vector
    // In DVM, 1 Pattern Select for 2 vectors.
    int cpm_vec_num = 0;  // The correct cpm vector number
    for (int count = 0; count < number_of_vectors; count++) {
      OutputPatternLabel (cpm_vec_num, X2cycle);
      for (int pin = 0; pin < number_of_pins; pin++) {
       int data = (vectors[pin * vector_len + count] >> 6) & 0x3;
        fprintf (evH_file, "%c", evH_patsel[data & 0x3]);
      }
      fprintf (evH_file, "   %c  \n", evH_period_sel[(wid_memory_char[count] >> 6) & 0x3]);
      
      if (X2present) {
	if (count & 1) {
	  cpm_vec_num ++;  // only increment cpm_number for a pair of vectors.
	  X2cycle = 1;
	}
	else {
	  X2cycle = 2;
	}
	  
      }
      else
	cpm_vec_num ++;
    }// for (int count ....      
      return (FALSE);
}// end of EvH_PATTERN_SELECT::DisplayData

/* ***************************************************************************** */
EvH_FLOG::EvH_FLOG ()
{
}
/* ***************************************************************************** */
EvH_FLOG::~EvH_FLOG ()
{
}
	
/* ***************************************************************************** */
boolean EvH_FLOG::
DisplayData ()
{
  /* make a EV_Pgid from a pin group name */
  //evh_vectors_error += evH_GetPinGroup (evH_db_com.tokens[1], Pin_Group, number_of_pins, &pin_list_array);
  evh_vectors_error += evH_GetDigitalPinGroup (evH_db_com.tokens[1], Pin_Group, number_of_pins, pin_list_array);
  if( 0 == number_of_pins ) 
  {
    return TRUE;
  }  

  // Check to see if we're multi segment or not.
  boolean multisegment = IsMultiSegment ();
  
  if ((multisegment == FALSE) || (DOMAIN_NUM >= 0)) {   
    return DisplaySegmentData ();
  }
  else { // multisegment so go thru each segment we have pins for.
    boolean result = FALSE;
    StoreSegEn ();  // Store current SEGEN
    // Go thru and display for all segments that have pins in them.
    multisegment = CreateSegmentPinLists ();   
    if (multisegment == TRUE) {
      for (int nseg = 0; nseg < number_of_segments; nseg++) {
	if (segment_number_of_pins[nseg] > 0) { // have pins in this segment to display
	  EV_Pgid SegGroup;
	  SegGroup.Deallocate ();
	  SegGroup.Allocate ();
	  CreateSegmentPinGroup (SegGroup, nseg);
      
	  // copy this segment data into original pin stuff
	  Pin_Group = SegGroup;
	  number_of_pins = segment_number_of_pins[nseg];
	  pin_list_array = segment_pin_list_array[nseg];

	  int vsegid = WriteVSegEn (nseg); 
          EVP_DomainId domainId(vsegid);
 
	  fprintf (evH_file, "\nSegment: %s\n", EV_NS( domainId.GetDomainName() ));
	  result = DisplaySegmentData ();
	}
      }
    }
    else { // cannot find segment information so just do origianl stuff
      result = DisplaySegmentData ();
    }
    WriteSegEn ();  // put back SEGEN the way it originally was.
    return result;
  }
}


/* ***************************************************************************** */
boolean EvH_FLOG::
DisplaySegmentData ()
{
    GetStartStopLoc (EVH_RESPONSE_LOG);
    TR_DEBUG2 (HARDWARE_SUPPORT, BIT_2, FALSE, "EvH_FLOG, evh_vectors_error = %d, pid1 = %d", evh_vectors_error, pid1);
    if ((evh_vectors_error) || (!pid1))	return (FALSE);		       /* at this point abort on error */

    GetVectorData (EVr_FLOG, EVH_RESPONSE_LOG, FALSE);
    X2present = evH_InX2Mode ();

    int32 error;
    int pmdg_data = tr_read_int(TPA_0, PMDG, 0, &error);
    int mode = (pmdg_data >> 8) & 0x1F;
    fprintf (evH_file, "\tFail Log data Mode:  %s, ", dlog_mode[mode]);
    switch (mode){
    case 0: fprintf(evH_file,  "%s, %s. \n", (pmdg_data & 0x10) ? EV_NS("FOM") : EV_NS("NFOM"), (pmdg_data & 0x40) ? EV_NS("DVM") : EV_NS("SVM"));
	    break;
    case 1: 
    case 2: 
    case 3: fprintf(evH_file,  "%s, %s. \n", (pmdg_data & 0x10) ? EV_NS("FOM") : EV_NS("NFOM"), (pmdg_data & 0x40) ? EV_NS("DVM") : EV_NS("SVM"));
	    break;
    case 22: fprintf(evH_file, "%s, %s. \n", (pmdg_data & 0x10) ? EV_NS("FOM") : EV_NS("NFOM"), (pmdg_data & 0x40) ? EV_NS("DVM") : EV_NS("SVM"));
	    break;
    default: fprintf(evH_file, "Unknown Datalog Mode\n");
    }
    
    if (mode <=3) fprintf(evH_file, "%s",rlog_type[mode & 3]); // print info for DLOGA/DLOGB/DLOGC/DLOGD

    if(TR_DEBUG (HARDWARE_SUPPORT, BIT_11, FALSE)){
	fprintf(evH_file, "Pin data is displayed in decimal.\n");
	(void) evH_gen_pin_header (evH_file, Pin_Group, header_start_offset, 2);
    }
    else{
	fprintf(evH_file, "Pin data is displayed in hex. \n");
	(void) evH_gen_pin_header (evH_file, Pin_Group, header_start_offset, 1);
    }	

    /* output the contents of Fail log data */
    char *vector = (char *) vectors;  // vectors are of type EVr_PLOG

    for (int count = 0; count < number_of_vectors; count++) {
        int x2cycle = 1;
        OutputPatternLabel (count, x2cycle, EVr_FLOG);	
	EvH_DisplayPinData(count,number_of_pins, vector, vector_len, EVr_FLOG);
	fprintf(evH_file, "\n");
	if (X2present) {
	  count ++;
	  x2cycle = 2;
	  OutputPatternLabel (count, x2cycle, EVr_FLOG);	
	  EvH_DisplayPinData(count,number_of_pins, vector, vector_len, EVr_FLOG);
	  fprintf(evH_file, "\n");
	}
    }
    fprintf(evH_file, "\n");
    return (FALSE);
}

/* ***************************************************************************** */
EvH_ACTION_LOG::EvH_ACTION_LOG ()
{
}
/* ***************************************************************************** */
EvH_ACTION_LOG::~EvH_ACTION_LOG ()
{
}
	
/* ***************************************************************************** */
boolean EvH_ACTION_LOG::
DisplayData ()
{
  /* make a EV_Pgid from a pin group name */
  evh_vectors_error += evH_GetPinGroup (evH_db_com.tokens[1], Pin_Group, number_of_pins, &pin_list_array);

  // Check to see if we're multi segment or not.
  boolean multisegment = IsMultiSegment ();
  
  if ((multisegment == FALSE) || (DOMAIN_NUM >= 0)) {   
    return DisplaySegmentData ();
  }
  else { // multisegment so go thru each segment we have pins for.
    boolean result = FALSE;
    StoreSegEn ();  // Store current SEGEN
    // Go thru and display for all segments that have pins in them.
    multisegment = CreateSegmentPinLists ();   
    if (multisegment == TRUE) {
      for (int nseg = 0; nseg < number_of_segments; nseg++) {
	if (segment_number_of_pins[nseg] > 0) { // have pins in this segment to display
	  EV_Pgid SegGroup;
	  SegGroup.Deallocate ();
	  SegGroup.Allocate ();
	  CreateSegmentPinGroup (SegGroup, nseg);
      
	  // copy this segment data into original pin stuff
	  Pin_Group = SegGroup;
	  number_of_pins = segment_number_of_pins[nseg];
	  pin_list_array = segment_pin_list_array[nseg];

	  int vsegid = WriteVSegEn (nseg);  
          EVP_DomainId domainId(vsegid);

	  fprintf (evH_file, "\nSegment: %s\n", EV_NS( domainId.GetDomainName()));
	  result = DisplaySegmentData ();
	}
      }
    }
    else { // cannot find segment information so just do origianl stuff
      result = DisplaySegmentData ();
    }
    WriteSegEn ();  // put back SEGEN the way it originally was.
    return result;
  }
}


/* ***************************************************************************** */
boolean EvH_ACTION_LOG::
DisplaySegmentData ()
{
    GetStartStopLoc (EVH_ACTION_LOG);
    TR_DEBUG2 (HARDWARE_SUPPORT, BIT_2, FALSE, "EvH_ACTION_LOG, evh_vectors_error = %d, pid1 = %d", evh_vectors_error, pid1);
    if ((evh_vectors_error) || (!pid1))
	return (FALSE);		       /* at this point abort on error */

    int32 ins_size = 0;
    ins_size = sizeof (int32) * number_of_vectors;
    int *dpm_log_data = new int[number_of_vectors+1];
    int *fail_count_log_data = new int[number_of_vectors*2];

    evH_PT_get_flat (evH_get_fmt0_tpa (), pid1, EVr_DPM_LOG, offset1, number_of_vectors, dpm_log_data, ins_size+4, ins_size+4, 5, 1, "DPM LOG",0, TSINT_NUM);

    int X2ModeBit = 0;
    if (X2present = evH_InX2Mode ())
	X2ModeBit = 1;

    evH_PT_get_flat (evH_get_fmt0_tpa (), pid1, EVr_FAIL_COUNT, offset1, number_of_vectors, fail_count_log_data, ins_size, ins_size, 4, 2, "FAIL COUNT LOG",0, TSINT_NUM);
    
    GetVectorData (EVr_PLOG, EVH_ACTION_LOG, FALSE);
    int addr_data_filler=0;
    if (X2ModeBit==0) fprintf (evH_file, "   ACTION Log data: PatB,PatA => 0-3\n");
    if (X2present) {
	if (X2present) addr_data_filler = 7;  // space for tester address in HFM
	fprintf (evH_file, "   Address is displayed as user-addr-in-decimal followed by user-addr-in-hex in parenthesis, and tester-addr-in-decimal.\n");
	fprintf (evH_file, "   CPM LOG, DPM LOG, FAIL COUNT A/B and LTSA log are based on TSINT tester cycle and not user cycle.\n");
    }

    (void) evH_gen_pin_header (evH_file, Pin_Group, header_start_offset+addr_data_filler, 0, 0);
    fprintf (evH_file, "      ACTION      ENABLE  RESET      LTRIG         SYNC  CTMU \n");
    
    TR_DEBUG0 (HARDWARE_SUPPORT, BIT_3, FALSE, "after evH_gen_pin_header()");
    int num_vecs = number_of_vectors;
    tr_write_int (CBALL, ~0, 0xC, TR_SECURITY_CODE); // EXEC ON
    tr_write_int (LGPTR, ~0, 0, TR_SECURITY_CODE);
    for (int count = 0; count < num_vecs; count++) {
	OutputPatternLabel (count, X2ModeBit, EVr_PLOG, 1);
	
	int dpm_l = dpm_log_data[count+1] & 0xFFFFFF;
	int error = 0;
	unsigned32 ab_log = 0;
  // Update VX6 code here
	EvH_DisplayPinData(count,number_of_pins, vectors, vector_len); // should be EVr_PLOG so don't worry about cpm_vectors

	if (X2present) {
	    fprintf (evH_file, "\n");
	    OutputPatternLabel (count, X2ModeBit+1, EVr_PLOG, 1);
	    EvH_DisplayPinData(count,number_of_pins, vectors, vector_len); // should be EVr_PLOG so don't worry about cpm_vectors
	}

	//Action Data
	// Action is bits 0-5 & 8-13 & 16-19
	int new_ab_log = (ab_log & 0x3F) | ((ab_log & 0x3F00) >> 2) | ((ab_log & 0xF0000) >> 4) ;
	
	fprintf (evH_file, "  %5d(0x%04X) ", (new_ab_log & 0xFFFF), (new_ab_log & 0xFFFF));
	int reset_1 = (ab_log >> 20 ) & 0x1;
	int enable_1 = (ab_log >> 21 ) & 0x1;
	fprintf (evH_file, "	  %1d	 %1d   ",  enable_1, reset_1);
	
	//Trigger Data
	// bits 24-29.  bit 24 is sync trig.  bit  25 is ctmu trig.  other bits not used.
	unsigned trig_data = ((ab_log & 0x3F000000) >> 24);
	fprintf (evH_file, " %5d(0x%06X) ", (trig_data & 0x3F), (trig_data & 0x3F));
	int sync_1 = (ab_log >> 24 ) & 0x1;
	int ctmu_1 = (ab_log >> 25 ) & 0x1;
	fprintf (evH_file, "      %1d     %1d", sync_1, ctmu_1);
	
	fprintf (evH_file, "\n");
    }
    tr_write_int (CBALL, ~0, 0x8, TR_SECURITY_CODE);  // EXEC OFF
    delete []fail_count_log_data;
    delete []dpm_log_data;
    return FALSE;
}


/* ***************************************************************************** */

EvH_APG::EvH_APG ()
{
  apg_command = NULL;
}

/* ***************************************************************************** */
EvH_APG::~EvH_APG ()
{
  if(apg_command != NULL) {
    delete []apg_command;
    apg_command = NULL;
  }
}


/* ***************************************************************************** */
boolean EvH_APG::
DisplayData ()
{
  /* make a EV_Pgid from a pin group name */
  evh_vectors_error += evH_GetPinGroup (evH_db_com.tokens[1], Pin_Group, number_of_pins, &pin_list_array);

  // Check to see if we're multi segment or not.
  boolean multisegment = IsMultiSegment ();
  
  if ((multisegment == FALSE) || (DOMAIN_NUM >= 0)) {  
    return DisplaySegmentData ();
  }
  else { // multisegment so go thru each segment we have pins for.
    boolean result = FALSE;
    StoreSegEn ();  // Store current SEGEN
    // Go thru and display for all segments that have pins in them.
    multisegment = CreateSegmentPinLists ();   
    if (multisegment == TRUE) {
      for (int nseg = 0; nseg < number_of_segments; nseg++) {
	if (segment_number_of_pins[nseg] > 0) { // have pins in this segment to display
	  EV_Pgid SegGroup;
	  SegGroup.Deallocate ();
	  SegGroup.Allocate ();
	  CreateSegmentPinGroup (SegGroup, nseg);
      
	  // copy this segment data into original pin stuff
	  Pin_Group = SegGroup;
	  number_of_pins = segment_number_of_pins[nseg];
	  pin_list_array = segment_pin_list_array[nseg];

	  int vsegid = WriteVSegEn (nseg); 
          EVP_DomainId domainId(vsegid);
 
	  fprintf (evH_file, "\nSegment: %s\n", EV_NS( domainId.GetDomainName() ));
	  result = DisplaySegmentData ();
	}
      }
    }
    else { // cannot find segment information so just do origianl stuff
      result = DisplaySegmentData ();
    }
    WriteSegEn ();  // put back SEGEN the way it originally was.
    return result;
  }
}


/* ***************************************************************************** */
boolean EvH_APG::
DisplaySegmentData ()
{
    GetStartStopLoc (EVH_CPM);
    //TR_DEBUG2 (HARDWARE_SUPPORT, BIT_2, FALSE, "EvH_CPM, evh_vectors_error = %d, pid1 = %d", evh_vectors_error, pid1);
    //if ((evh_vectors_error) || (!pid1))
    //return (FALSE);		       /* at this point abort on error */

    GetAPGCommands ();

    GetVectorData (EVr_CPM, EVH_CPM, FALSE);
    GetInstructionData ();

/* Get Pin Name Info and Display Header */

    int vec_number = 0;
    X2present = evH_InX2Mode ();

    if (X2present) fprintf (evH_file, "   Period and Micro-instr are only displayed for user vector in the second half of tester period.\n");
    (void) evH_gen_pin_header (evH_file, Pin_Group, header_start_offset, 2, 0);	
    fprintf (evH_file," \t\tMicro-instr");
    fprintf (evH_file, "\n");
    

    int num_vecs = display_vectors;

    int16 * wid_memory_char = (int16 *)wid_memory;

    int apg_vec_number = 0;  // the correct apg vector number
    for (vec_number = 0; vec_number < num_vecs; vec_number++) {
	int X2cycle = 0;
	if ((pid1 <= 0) && X2present) X2cycle = 1;  //for absolute addresses, start with first cycle
	else X2cycle = X2present;

	if (TR_DEBUG (HARDWARE_SUPPORT, BIT_29, 0))
	    X2cycle = 1;	       /* BIT_29 also enable X2 patterns */
	int swc_data = 0;
	OutputPatternLabel (apg_vec_number, X2cycle);
	DisplayAPGCommand (vec_number, X2cycle);
	swc_data = ((wid_memory_char[vec_number]>>14) & 0x3);

	if (evH_get_fmt0_tpa () & TPA_0) {
	    if (X2cycle) {	      
		fprintf (evH_file, "\n");	/* End of Data A: Line  */
		vec_number++;
		X2cycle = 2;
		OutputPatternLabel (apg_vec_number, X2cycle);
		DisplayAPGCommand (vec_number, X2cycle);
		swc_data = ((wid_memory_char[vec_number]>>6) & 0x3);
	    }
	    DisplayCPMInstruction (cpm_instruction_action[apg_vec_number],cpm_instruction[apg_vec_number], cpm_instruction_data[apg_vec_number], cpm_instruction_dpm_data[apg_vec_number], 0, swc_data, TRUE);
	}
       	fprintf (evH_file, "\n");
	apg_vec_number++;
    }
    return (FALSE);
}


/* ***************************************************************************** */
void EvH_APG::
GetAPGCommands ()
{
    TR_DEBUG2 (HARDWARE_SUPPORT, BIT_2, FALSE, "GetAPGCommands, #vectors = %d, #pins = %d", number_of_vectors, number_of_pins);
    ev_PT_pins (FALSE, pin_list_array, number_of_pins, EV_CURTP -> GetDisplayableSite ());	/* sets the order of return for vector data */

    int num_col = number_of_pins;

    X2present = evH_InX2Mode ();
    
    // For CPM memory in X2 mode the start address is at twice that which is given.
    int pat_mem_offset = offset1;
    int x2_mult = 1;
    EV_PatternType memory_type;
    boolean StartLabelIsLabel = FALSE;
    boolean res = evH_GetPatMemoryType (memory_type, StartLabelIsLabel, TRUE, FALSE);

    if (X2present && (StartLabelIsLabel == FALSE)) {
	pat_mem_offset *= 2;  // twice the given address.
	x2_mult = 2;
    }

    // In VX6 mode apg commmands come back as int16.
    vector_len = number_of_vectors * x2_mult;
    int vector_size = number_of_vectors * number_of_pins * x2_mult;
    int bytes_per_col_per_vector = 2;
    int32 ins_size = sizeof (int16) * number_of_vectors * x2_mult;
    apg_command = new int16[vector_size]; 
 
    evH_PT_get_flat (evH_get_fmt0_tpa (), pid1, EVr_APG, pat_mem_offset, vector_len, apg_command, vector_size, ins_size, bytes_per_col_per_vector, num_col, "APG cmd",0, TSINT_NUM);

    /*****
      This section is to print out what is in the APG command for debug
      *****/
    
    /*****
    fprintf(stderr, "GetAPGCommands number_of_vectors=%d\n", number_of_vectors);
    for (int jp=0; jp<number_of_pins; jp++) {
      fprintf(stderr, "GetAPGCommands: APG[%d] = ",jp); //jp
      for (int zz=0; zz<number_of_vectors; zz++)
	fprintf(stderr, "0x%x ", apg_command[zz+(number_of_vectors*jp)]);
      fprintf(stderr, "\n");
    }
    ****/
}

/* ***************************************************************************** */

void EvH_APG::
DisplayAPGCommand (int vec_number, int X2cycle)
{
    for (int pin_number = 0; pin_number < number_of_pins; pin_number++) {
	switch (X2cycle) {
	  // One command per vector for DVM and SVM
	default:  
	  fprintf (evH_file, "%s ", EV_NS(ev_APG_cmd_output[apg_command[pin_number * vector_len + vec_number] & 0xff]));
	  break;
	}
    }
}

/* ***************************************************************************** */

const char *evh_get_pattern_type (int type, boolean end) 
{
    switch (reinterpret_cast<unsigned&>(type)) {
        case EVP_SEQ_CPM_PAT:  return (end ? "CPM  END" : "CPM     "); 
        case EVP_SEQ_CPMK_PAT: return (end ? "CPMK END" : "CPMK    "); 
        case EVP_SEQ_DPM_PAT:  return (end ? "DPM  END" : "DPM     "); 
        case EVP_SEQ_DPMOS:    return (end ? "DPMOS END" : "DPMOS   "); 
        case EVP_SEQ_KAP_PAT:  return (end ? "KAP  END" : "KAP     "); 
        case EVP_SEQ_ILDA:     return (end ? "ILDA END" : "ILDA    "); 
        default: return ("UNKNOWN ");
    }
}

/* ***************************************************************************** */

EvH_SEQ::EvH_SEQ ()
{
}

/* ***************************************************************************** */
EvH_SEQ::~EvH_SEQ ()
{
}

/* ***************************************************************************** */
boolean EvH_SEQ::
DisplayData ()
{
  /* make a EV_Pgid from a pin group name */
  evh_vectors_error += evH_GetPinGroup (evH_db_com.tokens[1], Pin_Group, number_of_pins, &pin_list_array);

  // Check to see if we're multi segment or not.
  boolean multisegment = IsMultiSegment ();
  
  if ((multisegment == FALSE) || (DOMAIN_NUM >= 0)) { 
    return DisplaySegmentData ();
  }
  else { // multisegment so go thru each segment we have pins for.
    boolean result = FALSE;
    StoreSegEn ();  // Store current SEGEN
    // Go thru and display for all segments that have pins in them.
    multisegment = CreateSegmentPinLists ();   
    if (multisegment == TRUE) {
      for (int nseg = 0; nseg < number_of_segments; nseg++) {
	if (segment_number_of_pins[nseg] > 0) { // have pins in this segment to display
	  EV_Pgid SegGroup;
	  SegGroup.Deallocate ();
	  SegGroup.Allocate ();
	  CreateSegmentPinGroup (SegGroup, nseg);
      
	  // copy this segment data into original pin stuff
	  Pin_Group = SegGroup;
	  number_of_pins = segment_number_of_pins[nseg];
	  pin_list_array = segment_pin_list_array[nseg];

	  int vsegid = WriteVSegEn (nseg);
          EVP_DomainId domainId(vsegid);
  
	  fprintf (evH_file, "\nSegment: %s\n", EV_NS( domainId.GetDomainName() ));
	  result = DisplaySegmentData ();
	}
      }
    }
    else { // cannot find segment information so just do origianl stuff
      result = DisplaySegmentData ();
    }
    WriteSegEn ();  // put back SEGEN the way it originally was.
    return result;
  }
}

/* ***************************************************************************** */
boolean EvH_SEQ::
DisplaySegmentData ()
{
    GetStartStopLoc (EVH_SEQ);
    TR_DEBUG2 (HARDWARE_SUPPORT, BIT_2, FALSE, "EvH_SEQ, evh_vectors_error = %d, pid1 = %d", evh_vectors_error, pid1);
    if ((evh_vectors_error) || (!pid1))
	return (FALSE);		       /* at this point abort on error */

    fprintf (evH_file,"\n");
    fprintf (evH_file,"   ADDR  TYPE/END   DPM START    DPM STOP   DPM COUNT   CPM START    CPM STOP  IF  PS  REG: SQSO    REG: SQSA   REG: SQCN \n");
    fprintf (evH_file,"-------  --------  ----------  ----------  ----------  ----------  ----------  --  --  ----------  ----------  ---------- \n");
    
    int addr = offset1 & 0x0FFFFFFC;
    for (int ii=0; ii<display_vectors; ii++) {
	tr_write_int (DPASTR, ~0, addr, TR_SECURITY_CODE);
	int error;
	int sqso_val = tr_read_int (TPA_0, SQSO, ~0, &error);
	int sqsa_val = tr_read_int (TPA_0, SQSA, ~0, &error);
	int sqcn_val = tr_read_int (TPA_0, SQCN, ~0, &error);

	boolean end   = (sqsa_val & 0x80000000) ? TRUE : FALSE;
	char ifail[6];
	(sqsa_val & 0x40000000) ? strcpy(ifail,"X"):strcpy(ifail," ");
		
	int type      = sqso_val & EVP_SEQ_TYPE_MASK;
	int dpm_st    = sqsa_val & EVP_SEQ_DPM_MASK;
	int dpm_sp    = sqso_val & EVP_SEQ_DPM_MASK;
	int dpm_count = sqcn_val;
	int cpm_sp    = sqcn_val >> 16;
	int cpm_st    = sqcn_val & EVP_SEQ_CPM_MASK;	
	switch (reinterpret_cast<unsigned&>(type)) {
            case EVP_SEQ_DPM_PAT:
            case EVP_SEQ_KAP_PAT:
            case EVP_SEQ_DPMOS:
		/* dpm */
		fprintf (evH_file,"%7d  %-11s %8d %11d %11d %11s %11s %3s %3s  0x%08X  0x%08X  0x%08X\n",
			 addr, EV_NS(evh_get_pattern_type (type, end)), dpm_st, dpm_sp, dpm_count,
			 EV_NS("N/A"), EV_NS("N/A"), ifail, EV_NS(" "), sqso_val, sqsa_val, sqcn_val);
		break;
	    case EVP_SEQ_CPM_PAT:
            case EVP_SEQ_CPMK_PAT:
		/* cpm */
		fprintf (evH_file,"%7d  %-11s %8d %11d %11s %11d %11d %3s %3d  0x%08X  0x%08X  0x%08X\n",
			 addr, EV_NS(evh_get_pattern_type (type, end)), dpm_st, dpm_sp, EV_NS("N/A"),
			 cpm_st, (cpm_sp & 0x3FFF), ifail, ((cpm_sp & 0xC000)>>14), sqso_val, sqsa_val, sqcn_val);
		break;	      
            case EVP_SEQ_ILDA:
		/* cpm */
		fprintf (evH_file,"%7d  %-11s %8d %11d %11s %11d %11d %3s %3s  0x%08X  0x%08X  0x%08X\n",
			 addr, EV_NS(evh_get_pattern_type (type, end)), dpm_st, dpm_sp, EV_NS("N/A"),
			 cpm_st, cpm_sp, ifail, EV_NS(" "), sqso_val, sqsa_val, sqcn_val);
		break;
            default:
		/* unknown pattern type */
		fprintf (evH_file,"%7d  %-11s %8d %11d %11d %11d %11d %3s %3s  0x%08X  0x%08X  0x%08X\n",
			 addr, EV_NS(evh_get_pattern_type (type, end)), 0, 0, 0, 
			 0, 0, EV_NS(" "), EV_NS(" "), sqso_val, sqsa_val, sqcn_val);
		break;

	}
	addr += 4;
    }
    fprintf (evH_file,"\n");
    return TRUE;
}
