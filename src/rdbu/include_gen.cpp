/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: include_gen.c

    Created:  Mark Deome,  Date 11-9-89

    Purpose: Generate software include files for enVision hardware drivers. 
	include:
		register_names.h	Register enumeration file.
		reg_arrays.h		Register array definitions and support enumerations.
		reg_diagnostic.h	Register diagnostic enumeration file.
		reg_info.c		HWP data structure.	
		reg_limits.cxx		RTLS parameter checking limits structure.
	simulator:
		regsim.h		Register data structure.
		extreg.h		Exception register declaration.
	test_reg:
		reg_test.h		PCBB register data structure.
	verilog:
		regdef.v		VERILOG register address definitions.

    Coding and Maintenance Information:

    History:
	11-9-89 .MED. Disected this file from rdbu.c
	1-19-90 .MED. Added CATCH: keyword and added new HWP data to reg_info array.
	1-25-90 .MED. Added MM_DPS and MM_VI addr_types and address mask to reg_info.c.
	2-26-90 .MED. Fixed missing quote in reg_test.h generator.
	3-1-90  .MED. Added flag to tr_reg_names.h and reg_info.c for pin mapping control.
	3-9-90  .MED. Changed parameters for sp_limits pointer in reg_limits struct (tr_reg_names.h).
	3-26-90 .MED. Changed include of reg_parameter_limits.c to param_c_struct.h in reg_limits.cxx.
	4-12-90 .MED. Broke tr_reg_names.h into register_names.h and reg_arrays.h.
	6-1-90  .MED. Added range limit values to reg_info array for range changing protection.
        12-6-91 .TRK. Added functions to create register diagnostic header file.
        06-30-93 JNN  Fixed hwp ev_assert problem with pin number and fmt0 registers and added D50 support of one tpa for 512 pins.
	07-22-94 vas  Revised get_max_items() and get_map_flag() for FMT256 & SWF256 format registers
	12-12-94 mms  Make MM_PPMU registers mapped.
	3-17-95  vas  Added FMT256 to get_catch_divide()
	5-24-96  vas  Revised reg instance mask and shift values for FMT000 registers (only D100 has multiple instances)
        11-01-96 vas  Added ADDRESS to BOARD keywords (SPR LTXtr08546)
        11-22-96 vas  Added special callback routines to reg_limits.cxx (SPR LTXtr08856)
        11-27-96 vas  Added register name alias DEFINE: keyword (SPR LTXtr08879)
	01-07-97 dhj  LTXtr08959:  Added ifndef's for reg_diagnostic.h
	04-01-97 vas  Corrected TPATNT 'mask'/'shift count' and 'reg_base_addr' member for reg_info.c (SPR LTXtr08407)
        05-12-97 vas  Revised register data field display in reg_manual format (SPR LTXtr08407)
        06-12-97 vas  Added all-pin-write/all-reg-write mods (SPR LTXtr11584)
	07-29-97 MWS  Removed M_TPA code.
        08-27-97 Niro Added new variable "unit_code" in generated code of file "reg_limits.cxx" for
                      "struct reg_info_t" to store the Unit values of register.  (SPR LTXtr08276)
        09-03-97 Niro Modified "RANGE:" parser to expect additional unit code
                      along with low_limit and high_limit for parameter checking. (SPR LTXtr08276)
        01-07-98 vas  Added another special callback routine to reg_limits.cxx (SPR LTXtr14531)
        04-28-98 vas  Added Delta MTP support (SPR LTXsj20711)
        04-29-98 vas  Corrected addr mask/shift error: Delta MTP (SPR LTXsj20711)
        06-15-98 vas  Corrected FMT002 error: Delta MTP (SPR LTXsj21592)
        07-13-98 vas  Corrected all-reg-write reg name for reg_limits.cxx (SPR LTXsj22010)
        08-22-01 vas  Added duplicate data keyword DUPDATA: (SPR LTXun18091)
        09-20-01 vas  Revised 'get_max_items()' and "get_board_items() for 1024 max.
        02-18-02 hem  Added reg_constants.h 
	06-22-03 BB   Added a cache system to provide a mechanism to print values for all testers
			stage1_include prints out register_names for all testers.  Since this enum
			is used as an index into all of the other files, and ranges may be different
			for the same register on different testers, all the register info must be cached
			during the sequencer run to get the max range possible, then dumped out.  The 
			stage 3 files contain entries for the maximum set of registers, however registers
			that are not valid on the current tester are filled in with 0's.
    2011-09-28 LMullen Removed reg_constants.mod (never was a ".h")

   ***************************************************************************** */
#include <stdlib.h>


#include <stdio.h>
#include <string.h>
#include <reg_dat.h>
#include "drSymbolTable.hxx"
#include "include/dcvStd.hxx"


/* Tester bus addresses are moved to reg_dat.h */

#define BUFF_SIZE 20
#define MAX_ENUM_NAME 30
#define MAX_ENUM_ELEMENTS 60
#define MAX_ENUM 90
#define R_FLAG 1		/* bit 0 set for read */
#define W_FLAG 2		/* bit 1 set for write */

#define HWP_STRUCT_SIZE 144 /* size of reg_info_t struct in bytes */
#define PARAM_STRUCT_SIZE 40	/* size of reg_limits_t struct in bytes */

extern int MaxPins;
#define NGM_MAX_PIN 128		/* pins per TPA on NGM */
#define BASE_TESTER_ADDRESS 0xfc000000	/* base address of tester address space */
/* ***************************************************************************** */

static const char *def_head1 = {"struct reg_info_t"};
static const char *def_head2 = {" reg_info[]"};
static const char *def_head3 = {"struct reg_limits_t"};
static const char *def_head4 = {" reg_limits[]"};
static const char *def_head5 = {"#pragma once\n\n"};
static const char *def_head7 = {"\n#if defined(TPA)\n\n"};
static const char *def_head8 = {"\n#endif /* if defined(TPA) */\n\n"};
static const char *def_headB = {"#if !defined(REGISTER_NAMES_H)\n#define  REGISTER_NAMES_H\n\n"};
static const char *def_headC = {"#endif /* if !defined(REGISTER_NAMES_H) */\n"};
static const char *def_headD = def_head5;
static const char *def_headF = {"#if !defined(REG_RANGES_H)\n#define  REG_RANGES_H\n\n"};
static const char *def_headG = {"#endif /* if !defined(REG_RANGES_H) */\n"};
static const char *enum_head = {"typedef enum {"};
static saved_reg_struct saved_regs[MAX_REG_NUM];
const char *DEF_FIRST_REG = "FIRST_REG";
const char *DEF_LAST_REG  = "LAST_REG";
LinkedList<cached_register_ranges> *cached_rr_list = NULL;
extern int find_register(char *name);

#if 0 /* Moved to tr_typedefs - DVO 9/23/93 */
static const char *union_struct[] = {
  "typedef union {",
  "  int iv;",
  "  float fv;",
  "  int *ivp;",
  "  float *fvp;",
  "} ev_param_union_t;"
};
#endif

static const char *enum_type_info[] = {
  "enum ev_value_type {",
  "  EV_SP_INT,",
  "  EV_SP_FLOAT,",
  "  EV_SP_DOUBLE",
  "};"
};

static const char *param_info[] = {
  "    const char   *name;        /* name of register */",
  "    reg_names    registers;    /* For integrity checks */",
  "#if !defined(PHASE_EV_LIB)\n#if defined(__STDC__) || defined(C_PLUSPLUS)",
  "    tr_error_codes_t (*sp_limits)(ev_param_union_t value, reg_names *param, int32 unit);  /* limit check routine */",
  "    tr_error_codes_t (*sp_config)(int32 unit, ev_param_union_t value);                /* dynamic config routine */",
  "    tr_error_codes_t (*sp_func)(reg_names reg, int32 unit, ev_param_union_t value);              /* callback routine */",
  "    tr_error_codes_t (*sp_func_1)(reg_names reg, int32 unit, double value, ev_value_type type);  /* callback routine */",
  "#else\n    tr_error_codes_t (*sp_limits)();      /* limit check routine */",
  "    tr_error_codes_t (*sp_config)();      /* dynamic config routine */",
  "    tr_error_codes_t (*sp_func)();    /* callback routine */",
  "    tr_error_codes_t (*sp_func_1)();    /* callback routine */",
  "#endif /* if defined(__STDC__) || defined(C_PLUSPLUS) */\n#endif /* if !defined(PHASE_EV_LIB) */",
  "    int        error_code;   /* error code value */",
  "    float      min_limit;    /* lower spec limit */",
  "    float      max_limit;    /* upper spec limit */",
  /* 082797, Niro : Added new variable to store the Unit values of each register. */
  "    const char *unit_code;   /* unit code of the value measured */",
  "    int        modifier;     /* general purpose modifier */",
  "    EVt_reg_type_enum  format;      /* format information of register */"
};

static const char *cal_table_info[] = {
  "struct ev_cal_table_t {",
  "  tr_float_t cal_data2;        /* gain multiplication */",
  "  tr_float_t cal_data1;        /* offset plus 1/2 LSB */",
  "};",
  "struct ev_cal_table_m {",
  "  float64 cal_A;",
  "  float64 cal_B;",
  "  float64 cal_C;",
  "};"
};

typedef struct member_format {
	const char *type;	
	const char *name;
	const char *comment;
	const char *default_value;
	int size;
} member_format;

static const char *reg_routine_define = 
	"#if defined(__STDC__) || defined(__cplusplus)\n"
	"#define HWP_REG_PROTO( name , args ) name args\n"
	"#else /* ! defined(__STDC__) || defined(__cplusplus) */ \n"
	"#define HWP_REG_PROTO( name , args ) name ()\n"
	"#endif /* defined(__STDC__) || defined(__cplusplus) */ \n";

static member_format hwp_info[] = {
  { "const char *%s",	
	"name",	
	"name of the register" , 
	"",
	sizeof(char *)
  },
  //  { "HWP_REG_PROTO( void (*%s), (reg_names reg, int32 pin, int32 value) )", 
  //	"write_routine", 
  //	"write routine pointer", 
  //	"0",
  //	sizeof(int32 (*)())
  //  },
  //  { "HWP_REG_PROTO( int32 (*%s), (reg_names reg, int32 pin) )", 
  //	"read_routine", 
  //	"read routine pointer" , 
  //	"0",
  //	sizeof(int32 (*)())
  //  },
  { "int32 %s", 
	"mapped", 
	"flag to identify mapped registers" , 
	"0",
	sizeof(int32)
  },
  { "int32 %s", 
	"catch_off", 
	"offset into catch memory array" , 
	"0",
	sizeof(int32)
  },
  { "unsigned32 %s", 
	"wp_bits", 
	"write protect bits" , 
	"0",
	sizeof(unsigned32)
  },
  { "int32  %s", 
	"regformat", 
	"Format of this register" , 
	"0",
	sizeof(int32)
  },
  { "int32  %s", 
	"elements", 
	"number of instances of this register" , 
	"0",
	sizeof(int32)
  },
  { "unsigned32 %s",
	"write_mask", 
	"write mask bits" , 
	"0",
	sizeof(unsigned32)
  },
  { "HWP_REG_PROTO( int32 (*%s), (reg_names reg,int32 pin,tr_float_t value, int32 range) )",
	"write_cal", 
	"pointer to write cal routine" , 
	"0",
	sizeof(int32 (*)())
  },
  { "HWP_REG_PROTO( tr_float_t (*%s), (reg_names reg, int32 pin, int32 value, int32 range) )", 
	"read_cal", 
	"pointer to read cal routine" , 
	"0",
	sizeof(int32 (*)())
  },
  { "HWP_REG_PROTO( int32 (*%s), (struct ev_cal_table_t *ct, int32 pin, int32 range) )", 
	"load_cal", 
	"points to the cal table load routine" , 
	"0",
	sizeof(int32 (*)())
  },
  { "int32 %s", 
	"cal_index", 
	"index into cal tables for config" , 
	"0",
	sizeof(int32)
  },
  { "struct ev_cal_table_t %s", 
	"wr_default_cal", 
	"uncalibrated values" ,
	"{ 0.0, 0.0 }",
	2 * sizeof(tr_float_t)	/* this is struct ev_cal_table_t */
  },
  { "struct ev_cal_table_t %s", 
	"rd_default_cal", 
	"uncalibrated values",
	"{ 0.0, 0.0 }",
	2 * sizeof(tr_float_t)	/* this is struct ev_cal_table_t */
  },
  { "unsigned32 %s", 
	"reg_base_addr", 
	"base address of register",
	"0",
	sizeof(unsigned32)
  },
 { "int32 %s", 
	"size", 
	"register/memory size" ,
	"0",
	sizeof(int32)
  },
 { "int32 %s", 
	"addr_shift", 
	"left shift instance alignment" ,
	"0",
	sizeof(int32)
  },

  { "int32 %s", 
	"addr_mask", 
	"pre shift instance mask" ,
	"0",
	sizeof(int32)
  },
  { "unsigned32 %s", 
	"sign_bit", 
	"2's complement sign bit" ,
	"0",
	sizeof(int32)
  },
  { "unsigned32 %s", 
	"extend_bits", 
	"sign extension bits" ,
	"0",
	sizeof(int32)
  },
  { "int32 %s", 
	"secure_reg", 
	"is this a secure reg or not" ,
	"0",
	sizeof(int32)
  },
  { "unsigned32 %s", 
	"debug_flags", 
	"debug flags for future use" ,
	"0",
	sizeof(unsigned32)
  },
  { "tr_float_t %s", 
	"min_limit", 
	"minimum range switch limit" ,
	"0",
	sizeof(tr_float_t)
  },
  { "tr_float_t %s", 
	"max_limit", 
	"minimum range switch limit" ,
	"0",
	sizeof(tr_float_t)
  },
  { "tr_float_t %s", 
	"half_lsb_mul", 
	"multiplier for half LSB calculation" ,
	"0",
	sizeof(tr_float_t)
  },
  { "int32 %s", 
	"catch_divide", 
	"division for catch alignment" ,
	"0",
	sizeof(int32)
  },
  //  { "HWP_REG_PROTO( void (*%s), (reg_names reg, int32 pin, int32 value) )", 
  //	"normal_write_routine", 
  //	"normal write routine pointer" ,
  //	"0",
  //	sizeof(int32(*)())
  //  },
  //  { "HWP_REG_PROTO( void (*%s), (reg_names reg, int32 pin, int32 value) )", 
  //	"SS_write_routine", 
  //	"write routine for Stored states" ,
  //	"0",
  //	sizeof(int32(*)())
  //  },
  { "HWP_REG_PROTO( void (*%s), (reg_names reg) )", 
	"config_routine", 
	"routine to setup R/W routine address tables" ,
	"0",
	sizeof(int32(*)())
  },
  { "EVt_reg_type_enum %s",	
	"format",	
	"format of the register" , 
	"0",
	sizeof(int)
  },
  { "reg_names %s", 
	"registers", 
	"For integrity checks" ,
	"0",
	sizeof(int)	/* this better be the size of an enum */
  },
   { "reg_names %s", 
	"group_register", 
	"For identify group" ,
	"0",
	sizeof(int)	/* this better be the size of an enum */
  },
 
  { NULL, NULL, NULL , NULL, 0}
};

static const char *reg_lim_funcs[] = {
  "reg_names ev_name_to_reg_name(const char *name)",
  "{",
  "  int ii;",
  "  if (name == NULL)",
  "    return(FIRST_REG);",
  "  for (ii = FIRST_REG; ii < EVp_PARAM_END; ii++)",
  "    if (strcmp(name, reg_limits[(reg_names)ii].name) == 0)",
  "      return((reg_names)ii);",
  "  return(FIRST_REG);                                    /* token not found */",
  "}\n",
  "const char *ev_reg_name_to_name(reg_names reg)",
  "{",
  "  if (((int)reg <(int) FIRST_REG) || ((int)reg >= (int)EVp_PARAM_END))",
  "    return(\"UNKNOWN\");",
  "  return((char *)reg_limits[reg].name);",
  "}\n",
};


const char *reg_test1 = {"         Register  Board      Base  Ix Max     Read    Write   Type"};
const char *reg_test2 = {"             Name   Name   Address             Mask     Mask"};
const char *reg_global1 = {"/*      GlobalReg              GlobalRegReadRule        AltReg1      AltReg2      AltReg3       AltReg4      AltReg5      AltReg6       AltReg7       AltReg8 "};
const char *reg_global2 = {"       ----------     -----------------------------   ----------   ----------   ----------     ----------    ----------   ----------   ----------   ---------- */"};


struct range_struct ranges[MAX_RANGES];
struct mask_struct  mask_reg[MAX_RANGES];

class Except {
    public:
	int count;
	char *name;
	Except *prev;
};

Except *except_start = NULL;
 
struct enum_strct {
  char name[MAX_ENUM_NAME];
  char previous[MAX_ENUM_NAME];
  char elements[MAX_ENUM_ELEMENTS][MAX_ENUM_NAME];
  int count;
} enums[MAX_ENUM];

/* ***************************************************************************** */
/* File wide Globals */
/* ***************************************************************************** */

char conf_enum[MAX_ENUM_NAME];
char conf_enum_elem[MAX_ENUM_NAME];
char old_conf_enum[MAX_ENUM_NAME];
char old_conf_enum_elem[MAX_ENUM_NAME];
char sim_char;
char hw_ex_char;
char param_name[25];		/* limits parameter name */
int duplicate_reg ;
int enum_count;
int use_cal;
int sim_counter = 1;
int catch_offset = 4;     /* start catch memory at 4 to reserve 'catch_offset' of 0 for "not catch" flag */
int last_catch_value = 0;
int dynamic_config_ex;
int reg_counter,special_limits,special_callback,special_callback_1,use_catch,catch_mul;
int range_count,twos_complement;
int mask_count;
unsigned int  write_mask;	         /* keep write mask for "test_reg" */
unsigned int  read_mask;		/* keep read mask for "test_reg" */
signed int write_mask_all_digital;		/* keep write mask for all digital */
signed int read_mask_all_digital;		/* keep read mask for all digital*/
signed int wr_mask_bits_all_digital;
int  rw_flag;			/* when set, bit 0: read, bit 1: write */
unsigned32 wr_mask_bits, msb_bit_value, flt_mask;	/* write mask bit word */
control_process proc_mode;	/* control process mode */
int all_reg_write;        /* non-zero sets 'all-register-write' exception flag */
char hw_exception_char;
int line_no;
extern char *data_file_name;
extern char reg_name[];
extern boolean global_read_reg;

/* ***************************************************************************** */
/* function declarations */
/* ***************************************************************************** */

void print_sim1(FILE *), print_inc5( FILE * );
void print_sim2(FILE *), print_inc6( FILE * );
void print_inc3(FILE *), print_inc4(FILE *), print_veril(FILE *);
void print_regtest(FILE *);
void print_sim0(FILE *), print_inc8(FILE *), print_inc9(FILE *);
void reg_diag_info_include( FILE *fp, const char *file );
static void writeHashTable(FILE* fp);
static void diagRegBody();
static void mkdiagRegInfo_hxx(int noRegisters);
static void diag_print_reg_body_entry(FILE *rtf);
static void insert(char* sym, int i);
static bool findSymbol(char* name);
static void expandTable();
static unsigned hashStr(char* name);



/* ***************************************************************************** */
/* c_struct initialization */
/* ***************************************************************************** */

struct data_key_struct data_codes[] =
{
  {DK_CONTROL,  "CONT"},
  {DK_LSB,	"LSB:"},
  {DK_EXCEPT,	"EXCE"},
  {DK_2SCOMP,	"TWOS"},
  {DK_RANGE,	"RANG"},
  {DK_SECURE,	"SECU"},
  {DK_DATA,	"DATA"},
  {DK_RESET,	"RESE"},
  {DK_CATCH,	"CATC"},
  {DK_DUPDATA,	"DUPD"},
  {DK_SPECIFIC,	"SPEC"},
  {DK_LAST,	"GEEK"},
};

/* *****************************************************************************
   Routine: get_format
   Purpose: To get format of registers for reg_limits and reg_info
   ***************************************************************************** */

const char *get_format(int value)
{
  switch(value)
  {
    case FMT0:	
    case SWF0:
      return("EVt_FMT0");
    case SWF1:		
    case FMT1:
      return("EVt_FMT1");
    case SWF2:	
    case FMT2:
      return("EVt_FMT2");
    case SWF4:		
    case FMT4:
      return("EVt_FMT4");
    case SWF8:	
    case FMT8:
      return("EVt_FMT8");
    case SWF16:		
    case FMT16:
      return("EVt_FMT16");
    case SWF32:	
    case FMT32:
      return("EVt_FMT32");
    case SWF64:		
    case FMT64:
      return("EVt_FMT64");
    case SWF128:
    case FMT128:
      return("EVt_FMT128");
    case SWF256:
    case FMT256:
      return("EVt_FMT256");
    case SWF512:
    case FMT512:
      return("EVt_FMT512");
    case SWF1024:
    case FMT1024:
      return("EVt_FMT1024");
    case SWF2048:
    case FMT2048:
      return("EVt_FMT2048");
    case TPA:
      return("EVt_FMTTPA");
    case SWT:
      return("EVt_FMTSWT");
    
    default: return("EVt_INVALID_REG");		/* no shifting needed */
  }
}

/* *****************************************************************************
   Routine: set_proc_mode
   Purpose: set value of file opening process mode.
   ***************************************************************************** */

void set_proc_mode( control_process the_mode )
{
  proc_mode = the_mode;
}

/* *****************************************************************************
   Routine: get_proc_mode
   Purpose: return value of file opening process mode.
   ***************************************************************************** */

int get_proc_mode()
{
  return((int)proc_mode);
}

/* *****************************************************************************
   Routine: open_output_file
   Purpose: Open file and check for file error.
   ***************************************************************************** */

FILE *open_output_file(const char *file )
{
  FILE *temp;
  char file_name[MED_BUFF];

  if (proc_mode == CN_SELF_TEST)
    sprintf(file_name,"/tmp/%s.test_rdbu", EV_NS(file));	/* need to modify name */
  else
    strcpy(file_name,file);
  temp = fopen(file_name,"w");
  if (temp == NULL)
    {
      printf ("Error - could not open %s for writing! Aborting program\n", EV_NS(file_name));
      exit(ERROR_EXIT);
    }
  return (temp);
}

/* *****************************************************************************
   Routine: cgen_header
   Purpose: Warning message for all computer generated files.
   ***************************************************************************** */

void cgen_header( FILE *of, const char *file)
{
  fprintf(of,"/* ******************************************************************\n");
  fprintf(of," FILENAME: %s\n", EV_NS(file));
  fprintf(of," ********************************************************************\n");
  fprintf(of," WARNING: This file is automatically generated by the RDBU utility.\n");
  fprintf(of," Do not make changes to this file as it will be remade at build time.\n");
  fprintf(of," ******************************************************************** */\n");
}

/* *****************************************************************************
   Routine: file_header
   Purpose: Generic file header information for include files.
   ***************************************************************************** */

void file_header( FILE *of, const char *)
{
  fprintf(of,"#include <stdio.h>\n");
  fprintf(of,"#include <c_varieties.h>\n");	/* added the definitions for EXTERN_FUNCTION() */
  fprintf(of,"#include <tr_typedefs.h>\n\n");
}

/* *****************************************************************************
   Routine: dead_header
   Purpose: Special file header information for include files that are not enclusive.
   ***************************************************************************** */

void dead_header( FILE *, const char *)
{
}

void
output_cached_data(void (*routine)(FILE *), FILE *fp )
{
	cached_register_ranges *crr = cached_rr_list->top();
	cached_register_ranges *crr1 = cached_rr_list->top();
	int n = cached_rr_list->size();
	int i;
	LinkedList<cached_register_ranges> *def_list1 = new LinkedList<cached_register_ranges>();
	LinkedList<cached_register_ranges> *save_list1_ptr = def_list1;
	for(i = 0; i < cached_rr_list->size(); i++ )
	{
	 
	  def_list1->append(crr1);
	  crr1 = cached_rr_list->next();
	}

        crr = cached_rr_list->top();
	for( i = 0; i < n; i++ )
	{
		// restore the current range_count
		range_count = crr->range_count +1;
                // mask_count = crr->mask_count;
		strcpy(board_name,crr->board_name);
		strcpy(reg_name,crr->reg_name);

		// restore reg_array
		strcpy(reg_array[clone_index].tester,crr->reg_data.tester);
		strcpy(reg_array[clone_index].board_name,crr->reg_data.board_name);
		strcpy(reg_array[clone_index].reg_id,crr->reg_id);  // use this one since reg_data.reg_id could be the base reg if this is a reg_def
		reg_array[clone_index].reg_number = crr->reg_data.reg_number;
		reg_array[clone_index].bd_base_add = crr->reg_data.bd_base_add;
		reg_array[clone_index].offset = crr->reg_data.offset;
		reg_array[clone_index].size = crr->reg_data.size;
		reg_array[clone_index].addr_type = crr->reg_data.addr_type;
		strncpy(reg_array[clone_index].addr_field,crr->reg_data.addr_field,8);
		reg_array[clone_index].slots_per_tpa = crr->reg_data.slots_per_tpa;
		strncpy(reg_array[clone_index].reg_format,crr->reg_data.reg_format,16);
		reg_array[clone_index].reg_def = crr->reg_data.reg_def;
		reg_array[clone_index].reserved = crr->reg_data.reserved;
		reg_array[clone_index].max_range_count = crr->reg_data.max_range_count;
// 		reg_array[clone_index].max_mask_count  = crr->reg_data.max_mask_count;
		strcpy(reg_array[clone_index].hwp_def, crr->reg_data.hwp_def);

		// for the current tester only, save the range data
		if(current_tester[0] != 0)
	   	if( strcmp(reg_array[clone_index].tester,current_tester) == 0)
	   	{
		   for(int j = 0; j < range_count; j++)
		   {
			   ::ranges[j].lsb = crr->range_data[j].lsb;
			   ::ranges[j].offset = crr->range_data[j].offset;
			   ::ranges[j].limit_lo = crr->range_data[j].limit_lo;
			   ::ranges[j].limit_hi = crr->range_data[j].limit_hi;
			   ::ranges[j].half_lsb = crr->range_data[j].half_lsb;
			   ::ranges[j].flt_mask = crr->range_data[j].flt_mask;
			   ::ranges[j].mask = crr->range_data[j].mask;
			   strncpy(::ranges[j].name,crr->range_data[j].name,SMALL_BUFF);
			   strncpy(::ranges[j].pc_name,crr->range_data[j].pc_name,MED_BUFF);
			   strncpy(::ranges[j].dc_name,crr->range_data[j].dc_name,MED_BUFF);
			   strncpy(::ranges[j].unit_code,crr->range_data[j].unit_code,SMALL_BUFF);
		   }
		   mask_count = crr->mask_count;
		   reg_array[clone_index].max_mask_count  = crr->reg_data.max_mask_count;
		   for(int j = 0; j <= mask_count; j++)
		   {
		     mask_reg[j].read_mask_board_digital = crr->data_mask[j].read_mask_board_digital;
		     mask_reg[j].write_mask_board_digital= crr->data_mask[j].write_mask_board_digital;
		     mask_reg[j].board_wr_bits_mask = crr->data_mask[j].board_wr_bits_mask;
		     mask_reg[j].digital_type = crr->data_mask[j].digital_type;
		     strcpy(mask_reg[j].reg_name,crr->data_mask[j].reg_name);
		     mask_reg[j].reg_fpga_min = crr->data_mask[j].reg_fpga_min;
		     mask_reg[j].reg_fpga_max = crr->data_mask[j].reg_fpga_max;

		   }

		   // restore read and write mask
		   read_mask = crr->read_mask;
		   write_mask = crr->write_mask;
		   wr_mask_bits = crr->wr_mask_bits;
		   read_mask_all_digital = crr->read_mask_all_digital;
		   write_mask_all_digital = crr->write_mask_all_digital;
		   wr_mask_bits_all_digital = crr->wr_mask_bits_all_digital;
		   reg_array[clone_index].duplicate_reg = crr->reg_data.duplicate_reg;
		   strcpy(reg_array[clone_index].dup_reg_id,crr->reg_data.dup_reg_id);
		   reg_array[clone_index].digital_type = crr->reg_data.digital_type;
		   if(reg_array[clone_index].duplicate_reg){
		     def_list1 = save_list1_ptr;
		     crr1= def_list1->top();
		     for(int ii = 0; ii <def_list1->size() ; ii++ ){
		       if( strcmp(reg_array[clone_index].dup_reg_id,crr1->reg_id) == 0) {// found it
			 reg_array[clone_index].digital_type = crr1->reg_data.digital_type;
			 break;
		       }
		       crr1 = def_list1->next();
		     }
		   }
		   strcpy(board_name,crr->reg_data.board_name);
		   strcpy(param_name,crr->param_name);
		   sim_char = crr->sim_char;
		   msb_bit_value = crr->msb_bit_value;
		   flt_mask = crr->flt_mask;
		   secure_reg = crr->secure_reg;
		   strcpy(reg_array[clone_index].group_reg,crr->reg_data.group_reg);
		   hw_ex_char = crr->hw_ex_char;
		   sys_bus_type = crr->sys_bus_type;
		   use_cal = crr->use_cal;
		   dynamic_config_ex = crr->dynamic_config_ex;
		   special_limits = crr->special_limits;
		   special_callback = crr->special_callback;
		   special_callback_1 = crr->special_callback_1;
		   use_catch = crr->use_catch;
		   catch_mul = crr->catch_mul;
		   twos_complement = crr->twos_complement;
		   rw_flag = crr->rw_flag;
		   //all_reg_write = crr->all_reg_write;


	   	}

		// if its a defined register, then restore def_reg_array
		if( reg_array[clone_index].reg_def )
		{
			strcpy(def_reg_array[clone_index].board_name,crr->def_reg.board_name);
			strcpy(def_reg_array[clone_index].base_reg,crr->def_reg.base_reg);
			strcpy(def_reg_array[clone_index].tester,crr->def_reg.tester);
		}



		routine(fp);

		crr = cached_rr_list->next();
	}
}

void print_register_names(FILE *fp)
{
        if((strcmp(reg_array[clone_index].tester,current_tester) == 0))
	{
	  fprintf(fp,"   %s,\n", EV_NS(reg_array[clone_index].reg_id));		/* use proper name */
	  for( int ii = 1; ii <= reg_array[clone_index].max_range_count; ii++ )
	  {
	    fprintf(fp,"   R%02d%s,\n", ii,EV_NS(reg_array[clone_index].reg_id));	/* make name unique */

	  }
	}
	else{
	  fprintf(fp,"   X_%s,\n", EV_NS(reg_array[clone_index].reg_id));		/* use proper name */
	  for( int ii = 1; ii <= reg_array[clone_index].max_range_count; ii++ )
	  {
	    fprintf(fp,"   X_R%02d%s,\n", ii,EV_NS(reg_array[clone_index].reg_id));	/* make name unique */

	  }
	}
}

/* *****************************************************************************
   Routine: reg_name_gen
   Purpose: generation of register_names.h
   ***************************************************************************** */

void reg_name_gen( FILE *fp3, const char *file ) 
{
  fprintf(fp3,"%s", EV_NS(def_headB));
  cgen_header(fp3,file);			/* put warning at top of file */
  file_header(fp3,file);

// since we are doing all testers in this file, we don't need #defines anymore
//  sequencer (print_inc9,fp3);			/* build register #defines */

  fprintf(fp3,"\n%s\n", EV_NS(enum_head));
  fprintf(fp3,"   %s,\n", EV_NS(DEF_FIRST_REG));

  // allocate space for the range cache
  cached_rr_list = new LinkedList<cached_register_ranges>();

  sequencer (cache_register_ranges,fp3);			/* build register enumeration */
						/* process footer */
  output_cached_data( print_register_names, fp3 );

  fprintf(fp3,"   %s\n} reg_names;\n\n", EV_NS(DEF_LAST_REG));
  fprintf(fp3,"%s", EV_NS(def_headC));
  fclose(fp3);
}

/* *****************************************************************************
   Routine: tr_range_include
   Purpose: generation of reg_ranges.hxx
   ***************************************************************************** */

void reg_range_include( FILE *fp3, const char *file )
{

  fprintf(fp3,"%s", EV_NS(def_headF));
  cgen_header(fp3,file);			/* put warning at top of file */
  file_header(fp3,file);
  fprintf(fp3,"#include <register_names.h>\n");
  fprintf(fp3,"#include <tr_error_codes.h>\n\n");
  fprintf(fp3,"#include <RegHandler.hxx>\n\n");
  fprintf(fp3,"#define TPA_LTX_BUS 	0x%08X\n",TPA_LTX_BUS);
  fprintf(fp3,"#define TPA_TRILLIUM_BUS 0x%08X\n\n",TPA_TRILLIUM_BUS);


  clear_enum();					/* reset the enum */
  fprintf(fp3,"%s", EV_NS(def_head7));			/* if defined() statement */
  sequencer(print_inc8,fp3);			/* get limit definitions */
  fprintf(fp3,"%s", EV_NS(def_head8));			/* if defined() statement */


  clear_enum();					/* reset the enum */
  sequencer(print_inc5,fp3);			/* get range enums */
  dump_enums(fp3);				/* dump enumerations to file */

  clear_enum();					/* reset the enum */
  sequencer(print_inc6,fp3);			/* get config enums */
  dump_enums(fp3);				/* dump enumerations to file */

  fprintf(fp3,"%s", EV_NS(def_headG));			/* if defined() statement */

  fclose(fp3);
}

/* *****************************************************************************
   Routine: tr_reg_include
   Purpose: generation of reg_arrays.h (stage1 file)
   ***************************************************************************** */

void tr_reg_include( FILE *fp3, const char *file )
{
  int ii;
  int total_size;

  fprintf(fp3,"%s", EV_NS(def_head5));
  cgen_header(fp3,file);			/* put warning at top of file */
  file_header(fp3,file);
  fprintf(fp3,"#include <register_names.h>\n");
  fprintf(fp3,"#include <tr_error_codes.h>\n\n");
  fprintf(fp3,"#include <tr_reg_bit_values.h>\n\n");
  fprintf(fp3,"#include <RegHandler.hxx>\n\n");
  fprintf(fp3,"#define TPA_LTX_BUS 	0x%08X\n",TPA_LTX_BUS);
  fprintf(fp3,"#define TPA_TRILLIUM_BUS 0x%08X\n\n",TPA_TRILLIUM_BUS);

  /**** printing structure for reg_info ****/

  fprintf(fp3,"%s\n", EV_NS(def_head7));	

  for ( ii = 0; ii < sizeof(cal_table_info)/sizeof(char *); ii++)
    fprintf(fp3,"%s\n", EV_NS(cal_table_info[ii]));

  fprintf(fp3,"%s\n", EV_NS(reg_routine_define)); /* macro that defines prototype */

  fprintf(fp3,"#define FIRST_REG_ENTRY ");
  fprintf(fp3,"/* Macro for the first reg_info entry */ ");
  fprintf(fp3," { \"%s\", \\\n", EV_NS(DEF_FIRST_REG));
  for (ii = 1; hwp_info[ii+1].type != NULL; ii++) { /* next to the last is reg_names */
    if (*(hwp_info[ii].default_value) != '{') { /* not a structure, cast it */
      fprintf(fp3,"\t( ");
      fprintf(fp3,hwp_info[ii].type, " ");
      fprintf(fp3,") %s ,  ", EV_NS(hwp_info[ii].default_value));
    } else fprintf(fp3, "        %s ,", EV_NS(hwp_info[ii].default_value));
    fprintf(fp3,"/* %s */ \\\n", EV_NS(hwp_info[ii].name));
  }
  fprintf(fp3," %s  } \n", EV_NS(DEF_FIRST_REG));

  total_size = 0;
  fprintf(fp3,"\n%s {\n", EV_NS(def_head1));
  for (ii = 0; hwp_info[ii].type != NULL; ii++) {
    fprintf(fp3,"\t");
    fprintf(fp3, hwp_info[ii].type, hwp_info[ii].name);
    fprintf(fp3,";\t/*%s*/\n", EV_NS(hwp_info[ii].comment));
    total_size += hwp_info[ii].size;
  }
  if (total_size == HWP_STRUCT_SIZE) {
     fprintf(fp3, "};\n\n");
  } else if (total_size < HWP_STRUCT_SIZE) {
    fprintf(fp3, "\tchar dummy_pad[%d]; \t/*%s*/\n};\n\n", 
		HWP_STRUCT_SIZE - total_size,
		EV_NS("pad the structure to power of 2 boundary"));
  } else if (total_size > HWP_STRUCT_SIZE) {
    fprintf(stderr,"ERROR! size of hwp_info is too big !!! %d > %d\n\n",
	total_size, HWP_STRUCT_SIZE);
    exit(ERROR_EXIT);
  }
  
  fprintf(fp3,"\nextern %s%s;\n%s", EV_NS(def_head1),EV_NS(def_head2),EV_NS(def_head8));
#if 0
  for (ii = 0; ii < (sizeof(union_struct)/sizeof(char *)); ii++)
    fprintf(fp3,"%s\n", EV_NS(union_struct[ii]));
#endif
  for (ii = 0; ii < (sizeof(enum_type_info)/sizeof(char *)); ii++)
    fprintf(fp3,"%s\n", EV_NS(enum_type_info[ii]));
  fprintf(fp3,"\n%s {\n", EV_NS(def_head3));
  for (ii = 0; ii < (sizeof(param_info)/sizeof(char *)); ii++)
    fprintf(fp3,"%s\n", EV_NS(param_info[ii]));
  fprintf(fp3,"};\n");
  fprintf(fp3,"\nextern %s%s;\n", EV_NS(def_head3),EV_NS(def_head4));
  fclose(fp3);
}


/* *****************************************************************************
   Routine: reg_limits_include
   Purpose: Generation of reg_limits.cxx
   ***************************************************************************** */

void reg_limits_include( FILE *fp4, const char *file )
{
  int ii;

  fprintf(fp4,"%s", "");
  cgen_header(fp4,file);				/* put warning at top of file */
  file_header(fp4,file);
  fprintf(fp4,"#if !defined(C_PLUSPLUS)\n#define C_PLUSPLUS=1\n#endif\n");
  fprintf(fp4,"#include <string.h>\n");
  fprintf(fp4,"#include <reg_arrays.h>\n");
  fprintf(fp4,"#include <tr_error_codes.h>\n");
  fprintf(fp4,"#include <param_enums.h>\n");
  fprintf(fp4,"#include <tester_config.h>\n\n");
  fprintf(fp4,"  tr_error_codes_t evP_std_float(ev_param_union_t value, reg_names *param, int32 unit);\n");
  fprintf(fp4,"  tr_error_codes_t evP_std_int(ev_param_union_t value, reg_names *param, int32 unit);\n");

  sequencer (print_inc4,fp4);		/* get reg_limits.cxx external defs */
  fprintf(fp4,"\n#if defined(PHASE_EV_LIB)\n"); 
  /* 082797, Niro : Added "ii" for "unit_code variable of the structure. */
  /* c++0x and beyond do not allow narrowing conversion (double to float) inside {}, so explicitly cast to float */
  fprintf(fp4,"#define EVx_SELECT(aa,bb,cc,dd,ee,ff,gg,hh,ii,jj,kk,ll) {aa,(reg_names)bb,gg,float(hh),float(ii),jj,kk,(EVt_reg_type_enum)ll}\n#else\n");
  /* 082797, Niro : Added "ii" for "unit_code variable of the structure. */
  fprintf(fp4,"#define EVx_SELECT(aa,bb,cc,dd,ee,ff,gg,hh,ii,jj,kk,ll) {aa,(reg_names)bb,cc,dd,ee,ff,gg,float(hh),float(ii),jj,kk,(EVt_reg_type_enum)ll}\n#endif\n\n");
  clear_excepts();			/* clear out expection routine names */
  fprintf(fp4,"\n%s%s =\n {\n", EV_NS(def_head3),EV_NS(def_head4));
  /* 082797, Niro : Added NULL as for "unit_code" variable of the structure. */
  fprintf(fp4," EVx_SELECT(\"FIRST_REG\", FIRST_REG, evP_std_int, NULL, NULL, NULL, EVe_BAD_REG_NAME, %e, %e, NULL ,0 ,EVt_INVALID_REG),\n",TR_MIN_PARAM_LIMIT, TR_MAX_PARAM_LIMIT);

  // allocate space for the range cache
  cached_rr_list = new LinkedList<cached_register_ranges>();

  sequencer (cache_register_ranges,fp4);			

  fill_in_defined_register_data();

  output_cached_data( print_inc3, fp4 ); /* get c-struct data */
						/* process footer */
  /* 082797, Niro : Added NULL as for "unit_code" variable of the structure. */
  fprintf(fp4," EVx_SELECT(\"LAST_REG\", LAST_REG, evP_std_int, NULL, NULL, NULL, EVe_BAD_REG_NAME, %e, %e, NULL ,0,EVt_INVALID_REG),\n",TR_MIN_PARAM_LIMIT, TR_MAX_PARAM_LIMIT);
  fprintf(fp4,"#include <param_c_struct.h>\n");
  fprintf(fp4,"};\n\n");

  for (ii = 0; ii < sizeof(reg_lim_funcs) / sizeof(char *); ii++)
      fprintf(fp4,"%s\n", EV_NS(reg_lim_funcs[ii]));

  fprintf(fp4,"%s", "");
  fclose(fp4);
}

/* *****************************************************************************
   Routine: stage1_include
   Purpose: generate register_names.h, reg_arrays.h 
   ***************************************************************************** */

int stage1_include()
{
  const char *file_name0 = "ALL_register_names.h";
  const char *file_name1 = "reg_arrays.h";
  FILE *of0, *of1;
  
  of0 = open_output_file(file_name0);		/* open files */
  of1 = open_output_file(file_name1);

  reg_name_gen(of0,file_name0);			/* generate register_names.h */
  tr_reg_include(of1,file_name1);		/* generate reg_arrays.h */
  return 0;
}

/* *****************************************************************************
   Routine: include
   Purpose: Entry and exit for reg_info.c, and 
	    reg_limits.cxx include file generation.
   ***************************************************************************** */

int include()
{
  const char *file_name0 = "register_names.h";
  const char *file_name1 = "reg_ranges.hxx";
  const char *file_name2 = "reg_info.cxx";
  const char *file_name3 = "reg_limits.cxx";
  const char *file_name4 = "reg_diagnostic.h";
  
  FILE *of0 = open_output_file(file_name0);
  FILE *of1 = open_output_file(file_name1);
  FILE *of2 = open_output_file(file_name2);
  FILE *of3 = open_output_file(file_name3);
  FILE *of4 = open_output_file(file_name4);

  diagRegBody();                                // Generate register table for diagnostics
  reg_range_include(of1,file_name1);		/* generate reg_ranges.hxx */
  reg_info_include(of2,file_name2);		/* generate reg_info.c */
  reg_limits_include(of3,file_name3);		/* generate reg_limits.cxx */
  reg_diag_info_include( of4, file_name4 );     /* diagnostic register reg_diagnostic.h */
  reg_name_gen(of0,file_name0);			/* generate register_names.h */
  return 0;
}

/* *****************************************************************************
   Routine: clear_enum
   Purpose: This routine zeros the global enumeration structure for use by the 
            next function.
   ***************************************************************************** */

void clear_enum()
{
  int ii,zz;

  for (ii = 0; ii < MAX_ENUM; ii++)		/* for every enumeration */
    {
      enums[ii].name[0] = '\0';		/* zero name field */
      enums[ii].previous[0] = '\0';		/* zero previous field */
      enums[ii].count = 0;			/* zero count field */
      for (zz = 0; zz < MAX_ENUM_ELEMENTS; zz++)
        enums[ii].elements[zz][0] = '\0';	/* zero each element field */
    }
  enum_count = 0;				/* zero enumeration count */
  conf_enum[0] = '\0';				/* clear global variables */
  conf_enum_elem[0] = '\0';			/* clear global variables */
  old_conf_enum[0] = '\0';			/* clear global variables */
  old_conf_enum_elem[0] = '\0';			/* clear global variables */
}

/* *****************************************************************************
   Routine: find_enum
   Purpose: This routine finds the enum name in the array or the end of the array.
   ***************************************************************************** */

int find_enum( char *enum_name )
{
  int ii;

  for (ii = 0; ii < MAX_ENUM; ii++)
    if ((enums[ii].count == 0) || (strcmp(enum_name,enums[ii].name) == 0))
      return(ii);			/* if match or end of used enums, return value */
  return(-1);				/* error condition */
}

/* *****************************************************************************
   Routine: add_enum
   Purpose: This routine will add or check an enumeration element.
   ***************************************************************************** */

void add_enum( char *enum_name, char *element_name )
{
  int ii,e_num;

  e_num = find_enum(enum_name);
  if (e_num >= enum_count)		/* if this is a new enumeration */
    {
      enum_count++;
      strcpy(enums[e_num].name,enum_name);		/* log enumeration name */
      strcpy(enums[e_num].previous,element_name);	/* log use of element */
      strcpy(enums[e_num].elements[0],element_name);	/* log element */
      enums[e_num].count = 1;				/* log element count */
      return;
    }
  for (ii = 0; ii < MAX_ENUM_ELEMENTS; ii++)
    if ((enums[e_num].count <= ii) || (strcmp(element_name,enums[e_num].elements[ii]) == 0))
      {
        if (enums[e_num].count <= ii)			/* new element */
          {
             strcpy(enums[e_num].elements[ii],element_name);
             enums[e_num].count++;			/* increment count */
          }
        else
          if (ii > 0)				/* if not first element */
            if (strcmp(enums[e_num].previous,enums[e_num].elements[ii-1]) != 0)
              printf("WARNING: RESETREG enumeration out of order in data area before [%s.%d]\n", EV_NS(data_file_name),line_no);
        strcpy(enums[e_num].previous,element_name);
        conf_enum[0] = '\0';			/* reset variables */
        conf_enum_elem[0] = '\0';		/* reset variables */
        break;					/* stop for loop */
      }
}

/* *****************************************************************************
   Routine: dump_enums
   Purpose: This routine dumps the enumerations to file.
   ***************************************************************************** */

int dump_enums( FILE *of )
{
  int ii,zz;

  for (ii = 0; ii < enum_count; ii++)
    {
      fprintf(of,"\ntypedef enum {\n");
      for (zz = 0; zz < enums[ii].count; zz++)
      {
         fprintf(of,"  %s%c\n", 
                 EV_NS(enums[ii].elements[zz]),
                 (zz < enums[ii].count-1 ? ',' : ' '));
      }
      fprintf(of,"} %s;\n", EV_NS(enums[ii].name));
    }
  return 0;
}

/* *****************************************************************************
   Routine: enum_used
   Purpose: Finds if an element is used within defined enumerations.
   ***************************************************************************** */

int enum_used( char *elem_name )
{
  int ii,zz;

  for (ii = 0; ii < enum_count; ii++)
    for (zz = 0; zz < enums[ii].count; zz++)
      if (strcmp(elem_name,enums[ii].elements[zz]) == 0)	/* name used */
        return(1);
  return(0);
}

/* *****************************************************************************
   Routine: get_addr_mask
   Purpose: To get the address instance mask for the present register.
   ***************************************************************************** */

int get_addr_mask( int add_type, char *local_board_name )
{

  if (sys_bus_type == 7) {  /* Fusion_Digital_Bus */

  switch(add_type) {
    case SWF1:
    case FMT1    : return(0xFFF);  /* FMT1 */
    case SWF2:
    case FMT2    : return(0xFFE);  /* FMT2 */
    case SWF4:
    case FMT4    : return(0xFFC);  /* FMT4 */
    case SWF8:
    case FMT8    : return(0xFF8);  /* FMT8 */
    case SWF16:
    case FMT16   : return(0xFF0);  /* FMT16 */
    case SWF32:
    case FMT32   : return(0xFE0);  /* FMT32 */
    case SWF64:
    case FMT64   : return(0xFC0);  /* FMT64 */
    case SWF128:
    case FMT128  : return(0xF80);  /* FMT128 */
    case SWF256: 
    case FMT256  : return(0xF00);  /* FMT256 */
    case SWF512: 
    case FMT512  : return(0xE00);  /* FMT512 */
    case SWF1024: 
    case FMT1024 : return(0xC00);  /* FMT1024 */
    case SWF2048: 
    case FMT2048 : return(0x800);  /* FMT2048 */
    default: return(0x00);	/* no masking needed - so mask everything */
  }
  } else {

  switch(add_type) {
    case TPA:
    case SWT:
    case MM_PER_HEAD:
    case NGM_PMU : return(0x01);		/* NGM_PMU */
    case NGM_PIN :				/* NGM_PIN */
    case NGM_SLOT:				/* NGM_SLOT */
    case SWF1:
    case MM_PIN  : return(MaxPins-1);	/* FMT1 */
    case SWF4:
    case FMT4    : return(MaxPins-4);	/* FMT4 */
    case SWF8:
    case FMT8    : return(MaxPins-8);	/* FMT8 */
    case SWF16:
    case FMT16   : return(MaxPins-16);	/* FMT16 */
    case SWF32:
    case FMT32   : return(MaxPins-32);	/* FMT32 */
    case SWF64:
    case FMT64   : return(MaxPins-64);	/* FMT64 */
    case SWF128:
    case FMT128  : return(MaxPins-128);	/* FMT128 */
    case FMT256:
    case SWF256:
    case SWF0    : return(MaxPins - 256);
    case MM_DPS  : return(0x07);		/* MM_DPS */
    case MM_PPMU :				/* MM PAPR */
    case NGM_DPS :				/* NGM_DPS */
    case MM_PMU  : return(MaxPins-64);	/* MM_VI */
    case FMTA32:
        if (!strcmp(local_board_name, "TPATNT")) return (0x01);      /* up to two TPATNTs */
    default: return(0x00);	/* no masking needed - so mask everything */
  }
  }
}

/* *****************************************************************************
   Routine: get_right_shift_count
   Purpose: To get the shift right count of the present register's address type.
   ***************************************************************************** */

int get_right_shift_count( int add_type )
{
  switch(add_type) {
    case SWF2:
    case FMT2   : return(1);		/* FMT2 */
    case SWF4:
    case FMT4   : return(2);		/* FMT4 */
    case SWF8:
    case FMT8   : return(3);		/* FMT8 */
    case SWF16:
    case FMT16  : return(4);		/* FMT16 */
    case SWF32:
    case FMT32  : return(5);		/* FMT32 */
    case SWF64:
    case MM_PMU :
    case MM_PPMU:
    case FMT64  : return(6);		/* FMT64 */
    case SWF128:
    case FMT128 : return(7);		/* FMT128 */
    case FMT256:
    case SWF256:
    case FMT0:
    case SWF0    : return(8);
    default: return(0);		/* no shifting needed */
  }
}

/* *****************************************************************************
   Routine: get_catch_divide
   Purpose: Get the divider needed for catch memory alignment.
   ***************************************************************************** */

int get_catch_divide( int add_type )
{
  switch(add_type) {
    case SWF2:
    case FMT2   : return(2);		/* FMT2 */
    case SWF4:
    case FMT4   : return(4);		/* FMT4 */
    case SWF8:
    case FMT8   : return(8);		/* FMT8 */
    case SWF16:
    case FMT16  : return(16);		/* FMT16 */
    case SWF32:
    case FMT32  : return(32);		/* FMT32 */
    case SWF64:
    case FMT64  : 			/* FMT64 */
    case MM_PPMU:
    case MM_PMU : return (64);
    case SWF128:
    case FMT128 : return(128); 		/* FMT128 */
    case FMT256 : return(256); 		/* FMT256 */
    default: return(1);		/* no shifting needed */
  }
}
/* *****************************************************************************
   Routine: get_shift_count
   Purpose: To get the shift left count of the present register's address type.
   ***************************************************************************** */

int get_shift_count( int add_type, char *local_board_name )
{
  if (sys_bus_type == 7) {  /* Fusion_Digital_Bus */

  switch(add_type) {
    case SWF1:
    case FMT1:
    case SWF2:
    case FMT2:
    case SWF4:
    case FMT4:
    case SWF8:
    case FMT8:
    case SWF16:
    case FMT16:
    case SWF32:
    case FMT32:
    case SWF64:
    case FMT64:
    case SWF128:
    case FMT128:
    case SWF256:
    case FMT256:
    case SWF512:
    case FMT512:
    case SWF1024:
    case FMT1024:
    case SWF2048:
    case FMT2048 : return (3);
    default: return(0);		/* no shifting needed */
  }
  } else {
  switch(add_type) {
    case SWF1:
    case SWF4:
    case SWF8:
    case SWF16:
    case SWF32:
    case SWF64:
    case SWF128:
    case MM_PIN : 			/* FMT1 */
    case FMT4   : 			/* FMT4 */
    case FMT8   :			/* FMT8 */
    case FMT16  : 			/* FMT16 */
    case FMT32  : 			/* FMT32 */
    case FMT64  :			/* FMT64 */
    case FMT128 : return (8);		/* FMT128 */
    case MM_PER_HEAD:
    case MM_DPS : return (9);
    case MM_PPMU:
    case MM_PMU : return (3);
    case SWT:
    case TPA: return (27);
    case SWF256:
    case FMT256:
    case SWF0: return (8);
    case FMTA32:
        if (!strcmp(local_board_name, "TPATNT")) return (29);      /* for TPATNT board multiple instances */
    default: return(0);		/* no shifting needed */
  }
  }
}

/* *****************************************************************************
   Routine: get_map_flag
   Purpose: To get the whether a register needs pin mapping or not.
   ***************************************************************************** */

int get_map_flag( int add_type )
{
  switch(add_type) {
    case MM_DPS :
    case MM_PMU :
    case SWF1   :
    case SWF2   : 			/* FMT2 */
    case SWF4   : 			/* FMT4 */
    case SWF8   :			/* FMT8 */
    case SWF16  : 			/* FMT16 */
    case SWF32  : 			/* FMT32 */
    case SWF64  : 			/* FMT64 */
    case SWF128 :              		/* FMT128 */
    case SWF256 :              		/* FMT256 */
    case MM_PIN : 			/* FMT1 */
    case FMT2   : 			/* FMT2 */
    case FMT4   : 			/* FMT4 */
    case FMT8   :			/* FMT8 */
    case FMT16  : 			/* FMT16 */
    case FMT32  : 			/* FMT32 */
    case FMT64  : 			/* FMT64 */
    case FMT128 :		        /* FMT128 */
    case FMT256 : return (1);		/* FMT256 */
    default: return(0);		/* no mapping needed */
  }
}

// cache up the important register data
// this routine is used to build a cache of all the registers across multiple testers
// the data for the register defined in the current tester is kept, but range information
// across all testers is stored to get a max size.  
void cache_register_ranges(FILE *)
{
    if (range_count) range_count--;	/* decrement count to get amount of entries */

    	cached_register_ranges* crr = new cached_register_ranges();
	cached_register_ranges *cache_ptr = cached_rr_list->top();
	// first see if we have already cached this register
	int n = cached_rr_list->size();
	for( int i = 0; i < n; i++ )
	{
		if( strcmp(reg_array[clone_index].reg_id,cache_ptr->reg_id) == 0) // found it
		{
			//printf("CACHE HIT %s, range_count %d  tester %s current max_range_count %d\n",
				//	cache_ptr->reg_id, range_count, reg_array[clone_index].tester, reg_array[clone_index].max_range_count);
			// save the max range count across all testers
			if( cache_ptr->reg_data.max_range_count < range_count ) cache_ptr->reg_data.max_range_count = range_count;
// 			if( cache_ptr->reg_data.max_mask_count  <  mask_count )  cache_ptr->reg_data.max_mask_count = mask_count;
			// for the current tester only, save the current range count
			if(current_tester[0] != 0)
	   		if( strcmp(reg_array[clone_index].tester,current_tester) == 0)
	   		{
			  if( cache_ptr->reg_data.max_mask_count  <  mask_count )  cache_ptr->reg_data.max_mask_count = mask_count;
				//printf("Updating cached register info for current tester %s\n",current_tester);
				if(! reg_array[clone_index].reg_def )
				{
					cache_ptr->range_count = range_count;
					cache_ptr->mask_count = mask_count;
					// copy the reg_array data
					strcpy(cache_ptr->reg_data.tester,reg_array[clone_index].tester);
					strcpy(cache_ptr->reg_data.board_name,reg_array[clone_index].board_name);
					strcpy(cache_ptr->board_name,board_name);
					strcpy(cache_ptr->reg_name,reg_name);
					strcpy(cache_ptr->param_name,param_name);
					cache_ptr->reg_data.reg_number = reg_array[clone_index].reg_number;
					cache_ptr->reg_data.bd_base_add = reg_array[clone_index].bd_base_add;
					cache_ptr->reg_data.offset = reg_array[clone_index].offset;
					cache_ptr->reg_data.size = reg_array[clone_index].size;
					cache_ptr->reg_data.addr_type = reg_array[clone_index].addr_type;
					strncpy(cache_ptr->reg_data.addr_field,reg_array[clone_index].addr_field,8);
					cache_ptr->reg_data.slots_per_tpa = reg_array[clone_index].slots_per_tpa;
					strncpy(cache_ptr->reg_data.reg_format,reg_array[clone_index].reg_format,16);
					cache_ptr->reg_data.reg_def = reg_array[clone_index].reg_def;
					cache_ptr->reg_data.reserved = reg_array[clone_index].reserved;

					// get the read and write masks
					cache_ptr->read_mask = read_mask;
					cache_ptr->write_mask = write_mask;
					cache_ptr->wr_mask_bits = wr_mask_bits;
					cache_ptr->read_mask_all_digital = read_mask_all_digital;
					cache_ptr->write_mask_all_digital = write_mask_all_digital;
					cache_ptr->reg_data.digital_type = reg_array[clone_index].digital_type;
					cache_ptr->wr_mask_bits_all_digital = wr_mask_bits_all_digital;
					cache_ptr->sim_char = sim_char;
					cache_ptr->msb_bit_value = msb_bit_value;
					cache_ptr->flt_mask = flt_mask;
					cache_ptr->secure_reg = secure_reg;
					strcpy(cache_ptr->reg_data.group_reg,reg_array[clone_index].group_reg);
					cache_ptr->reg_data.duplicate_reg = reg_array[clone_index].duplicate_reg;
					strcpy(cache_ptr->reg_data.dup_reg_id,reg_array[clone_index].dup_reg_id);
					cache_ptr->hw_ex_char = hw_ex_char;
					cache_ptr->sys_bus_type = sys_bus_type;
					cache_ptr->use_cal = use_cal;
					cache_ptr->dynamic_config_ex = dynamic_config_ex;
					cache_ptr->special_limits = special_limits;
					cache_ptr->special_callback = special_callback;
					cache_ptr->special_callback_1 = special_callback_1;
					cache_ptr->use_catch = use_catch;
					cache_ptr->catch_mul = catch_mul;
					cache_ptr->twos_complement = twos_complement;
					cache_ptr->rw_flag = rw_flag;
					//cache_ptr->all_reg_write = all_reg_write;
					strcpy(cache_ptr->reg_data.hwp_def, reg_array[0].hwp_def);

					for(int j = 0; j <= range_count; j++)
					{
					   cache_ptr->range_data[j].lsb = ::ranges[j].lsb;
					   cache_ptr->range_data[j].offset = ::ranges[j].offset;
					   cache_ptr->range_data[j].limit_lo = ::ranges[j].limit_lo;
					   cache_ptr->range_data[j].limit_hi = ::ranges[j].limit_hi;
					   cache_ptr->range_data[j].half_lsb = ::ranges[j].half_lsb;
					   cache_ptr->range_data[j].flt_mask = ::ranges[j].flt_mask;
					   cache_ptr->range_data[j].mask = ::ranges[j].mask;
					   strncpy(cache_ptr->range_data[j].name,::ranges[j].name,SMALL_BUFF);
					   strncpy(cache_ptr->range_data[j].pc_name,::ranges[j].pc_name,MED_BUFF);
					   strncpy(cache_ptr->range_data[j].dc_name,::ranges[j].dc_name,MED_BUFF);
					   strncpy(cache_ptr->range_data[j].unit_code,::ranges[j].unit_code,SMALL_BUFF);
					}
					
					for(int j = 0; j <= mask_count; j++)
				        {
					    cache_ptr->data_mask[j].read_mask_board_digital  = mask_reg[j].read_mask_board_digital;
					    cache_ptr->data_mask[j].write_mask_board_digital = mask_reg[j].write_mask_board_digital;
					    cache_ptr->data_mask[j].board_wr_bits_mask     = mask_reg[j].board_wr_bits_mask;
					    cache_ptr->data_mask[j].digital_type           = mask_reg[j].digital_type;
					    strcpy(cache_ptr->data_mask[j].reg_name,mask_reg[j].reg_name);
					    cache_ptr->data_mask[j].reg_fpga_min = mask_reg[j].reg_fpga_min;
					    cache_ptr->data_mask[j].reg_fpga_max = mask_reg[j].reg_fpga_max;
				        }
			       
				}
				else
				{
					strcpy(cache_ptr->reg_data.tester,reg_array[clone_index].tester);
					cache_ptr->reg_data.reg_def = reg_array[clone_index].reg_def;
					cache_ptr->reg_data.addr_type = reg_array[clone_index].addr_type;
					strcpy(cache_ptr->reg_data.board_name,def_reg_array[clone_index].board_name);
					strcpy(cache_ptr->def_reg.board_name,def_reg_array[clone_index].board_name);
					strcpy(cache_ptr->def_reg.base_reg,def_reg_array[clone_index].base_reg);
					strcpy(cache_ptr->def_reg.tester,def_reg_array[clone_index].tester);
					cache_ptr->def_reg.board_def = def_reg_array[clone_index].board_def;
				}
			}
			//else
				//printf("not current tester: %s != %s\n",cache_ptr->reg_data.tester,current_tester);
			return;
		}
		cache_ptr = cached_rr_list->next();
	}
	//printf("NEW ENTRY %s, range_count %d  tester %s current max_range_count %d current_tester %s\n",
	//		reg_array[clone_index].reg_id, range_count, reg_array[clone_index].tester, reg_array[clone_index].max_range_count,current_tester);
	// no, so make a new entry
	
	strcpy(crr->reg_id,reg_array[clone_index].reg_id);
	strcpy(crr->reg_data.tester,reg_array[clone_index].tester);
	crr->reg_data.reg_def = reg_array[clone_index].reg_def;

	if(! crr->reg_data.reg_def )
	{
		crr->range_count = range_count;
		crr->mask_count = mask_count;
		strcpy(crr->board_name,board_name);
		// save the read and write masks
		crr->read_mask = read_mask;
		crr->write_mask = write_mask;
		crr->wr_mask_bits = wr_mask_bits;
		crr->read_mask_all_digital = read_mask_all_digital;
		crr->write_mask_all_digital = write_mask_all_digital;
		crr->wr_mask_bits_all_digital = wr_mask_bits_all_digital;
		crr->reg_data.digital_type = reg_array[clone_index].digital_type;
		crr->sim_char = sim_char;
		crr->msb_bit_value = msb_bit_value;
		crr->flt_mask = flt_mask;
		crr->secure_reg = secure_reg;
		strcpy(crr->reg_data.group_reg,reg_array[clone_index].group_reg);
		crr->reg_data.duplicate_reg = reg_array[clone_index].duplicate_reg;
		strcpy(crr->reg_data.dup_reg_id,reg_array[clone_index].dup_reg_id);
		crr->hw_ex_char = hw_ex_char;
		crr->sys_bus_type = sys_bus_type;
		crr->use_cal = use_cal;
		crr->dynamic_config_ex = dynamic_config_ex;
		crr->special_limits = special_limits;
		crr->special_callback = special_callback;
		crr->special_callback_1 = special_callback_1;
		crr->use_catch = use_catch;
		crr->catch_mul = catch_mul;
		crr->twos_complement = twos_complement;
		crr->rw_flag = rw_flag;
		//crr->all_reg_write = all_reg_write;
		// copy the reg_array data
		
		strcpy(crr->reg_data.board_name,reg_array[clone_index].board_name);
		strcpy(crr->reg_data.reg_id,reg_array[clone_index].reg_id);
		strcpy(crr->reg_name,reg_name);
		strcpy(crr->param_name,param_name);
		crr->reg_data.reg_number = reg_array[clone_index].reg_number;
		crr->reg_data.bd_base_add = reg_array[clone_index].bd_base_add;
		crr->reg_data.offset = reg_array[clone_index].offset;
		crr->reg_data.size = reg_array[clone_index].size;
		crr->reg_data.addr_type = reg_array[clone_index].addr_type;
		strncpy(crr->reg_data.addr_field,reg_array[clone_index].addr_field,8);
		crr->reg_data.slots_per_tpa = reg_array[clone_index].slots_per_tpa;
		strncpy(crr->reg_data.reg_format,reg_array[clone_index].reg_format,16);
		crr->reg_data.reserved = reg_array[clone_index].reserved;
		crr->reg_data.max_range_count = range_count;
		// crr->reg_data.max_mask_count = mask_count;
		strcpy(crr->reg_data.hwp_def,reg_array[0].hwp_def);

		// for the current tester only, save the range data
		if(current_tester[0] != 0){
		   if( strcmp(reg_array[clone_index].tester,current_tester) == 0)
		   {
			   for(int j = 0; j <= range_count; j++)
			   {
				   crr->range_data[j].lsb = ::ranges[j].lsb;
				   crr->range_data[j].offset = ::ranges[j].offset;
				   crr->range_data[j].limit_lo = ::ranges[j].limit_lo;
				   crr->range_data[j].limit_hi = ::ranges[j].limit_hi;
				   crr->range_data[j].half_lsb = ::ranges[j].half_lsb;
				   crr->range_data[j].flt_mask  = ::ranges[j].flt_mask;
				   crr->range_data[j].mask = ::ranges[j].mask;
				   strncpy(crr->range_data[j].name,::ranges[j].name,SMALL_BUFF);
				   strncpy(crr->range_data[j].pc_name,::ranges[j].pc_name,MED_BUFF);
				   strncpy(crr->range_data[j].dc_name,::ranges[j].dc_name,MED_BUFF);
				   strncpy(crr->range_data[j].unit_code,::ranges[j].unit_code,SMALL_BUFF);
			   }
		   }
		}
		if(current_tester[0] != 0){
		   if( strcmp(reg_array[clone_index].tester,current_tester) == 0)
		   {
		     crr->reg_data.max_mask_count = mask_count;
			   for(int j = 0; j <= mask_count; j++)
			   {
			     crr->data_mask[j].read_mask_board_digital  = mask_reg[j].read_mask_board_digital;
			     crr->data_mask[j].write_mask_board_digital = mask_reg[j].write_mask_board_digital;
			     crr->data_mask[j].board_wr_bits_mask     = mask_reg[j].board_wr_bits_mask;
			     crr->data_mask[j].digital_type           = mask_reg[j].digital_type;
			     strcpy(crr->data_mask[j].reg_name,mask_reg[j].reg_name);
			     crr->data_mask[j].reg_fpga_min = mask_reg[j].reg_fpga_min;
			     crr->data_mask[j].reg_fpga_max = mask_reg[j].reg_fpga_max;
				        
			   }
		   }
		}
	}
	else	// its a defined register so save the define info
    	{
		strcpy(crr->def_reg.board_name,def_reg_array[clone_index].board_name);
		strcpy(crr->def_reg.base_reg,def_reg_array[clone_index].base_reg);
		strcpy(crr->def_reg.tester,def_reg_array[clone_index].tester);
		crr->def_reg.board_def = def_reg_array[clone_index].board_def;
		crr->reg_data.addr_type = reg_array[clone_index].addr_type;
		strcpy(crr->reg_data.board_name,def_reg_array[clone_index].board_name);


	
        }

    // save it
    cached_rr_list->append(crr);
	
}

// now run through the cache list and if a register is marked as defined,
// then look for the real register that it's defined to be and get that data
// so we can use that data when dumping out the file
void fill_in_defined_register_data()
{
	LinkedList<cached_register_ranges> *def_list = new LinkedList<cached_register_ranges>();
	cached_register_ranges *cache_ptr = cached_rr_list->top();
	int i = 0;
	for( i = 0; i < cached_rr_list->size(); i++ )
	{
		if(cache_ptr->reg_data.reg_def == TRUE)
			def_list->append(cache_ptr);

		cache_ptr = cached_rr_list->next();
	}

	cache_ptr = def_list->top();
	cached_register_ranges *cptr = NULL;
	for( i = 0; i < def_list->size(); i++ )
	{
		cptr = cached_rr_list->top();
		for( int j = 0; j < cached_rr_list->size(); j++ )
		{
			if(strcmp(cache_ptr->def_reg.base_reg,cptr->reg_data.reg_id) == 0)
			{
				if(strcmp(cache_ptr->def_reg.tester,cptr->reg_data.tester) == 0)
				{
					// save the real register data in reg_data for this defined register
					cache_ptr->range_count = cptr->range_count;
					// save the read and write masks
					cache_ptr->read_mask = cptr->read_mask;
					cache_ptr->write_mask = cptr->write_mask;
					cache_ptr->wr_mask_bits = cptr->wr_mask_bits;
					cache_ptr->read_mask_all_digital = cptr->read_mask_all_digital;
					cache_ptr->write_mask_all_digital = cptr->write_mask_all_digital;
					cache_ptr->wr_mask_bits_all_digital = cptr->wr_mask_bits_all_digital;
					cache_ptr->sim_char = cptr->sim_char;
					cache_ptr->msb_bit_value = cptr->msb_bit_value;
					cache_ptr->flt_mask = cptr->flt_mask;
					cache_ptr->secure_reg = cptr->secure_reg;
					strcpy(cache_ptr->reg_data.group_reg,cptr->reg_data.group_reg);
					cache_ptr->reg_data.duplicate_reg = cptr->reg_data.duplicate_reg;
					strcpy(cache_ptr->reg_data.dup_reg_id,cptr->reg_data.dup_reg_id);
					cache_ptr->hw_ex_char = cptr->hw_ex_char;
					cache_ptr->sys_bus_type = cptr->sys_bus_type;
					cache_ptr->use_cal = cptr->use_cal;
					cache_ptr->dynamic_config_ex = cptr->dynamic_config_ex;
					cache_ptr->special_limits = cptr->special_limits;
					cache_ptr->special_callback = cptr->special_callback;
					cache_ptr->special_callback_1 = cptr->special_callback_1;
					cache_ptr->use_catch = cptr->use_catch;
					cache_ptr->catch_mul = cptr->catch_mul;
					cache_ptr->twos_complement = cptr->twos_complement;
					cache_ptr->rw_flag = cptr->rw_flag;
					//cache_ptr->all_reg_write = cptr->all_reg_write;

					// copy the reg_array data
					for(int k = 0; k <= cptr->range_count; k++)
					{
					   cache_ptr->range_data[k].lsb = cptr->range_data[k].lsb;
					   cache_ptr->range_data[k].offset = cptr->range_data[k].offset;
					   cache_ptr->range_data[k].limit_lo = cptr->range_data[k].limit_lo;
					   cache_ptr->range_data[k].limit_hi = cptr->range_data[k].limit_hi;
					   cache_ptr->range_data[k].half_lsb = cptr->range_data[k].half_lsb;
					   cache_ptr->range_data[k].flt_mask = cptr->range_data[k].flt_mask;
					   cache_ptr->range_data[k].mask = cptr->range_data[k].mask;
					   strncpy(cache_ptr->range_data[k].name,cptr->range_data[k].name,SMALL_BUFF);
					   strncpy(cache_ptr->range_data[k].pc_name,cptr->range_data[k].pc_name,MED_BUFF);
					   strncpy(cache_ptr->range_data[k].dc_name,cptr->range_data[k].dc_name,MED_BUFF);
					   strncpy(cache_ptr->range_data[k].unit_code,cptr->range_data[k].unit_code,SMALL_BUFF);
					}
					for(int k = 0; k <= cptr->mask_count; k++)
					{
					   cache_ptr->data_mask[k].read_mask_board_digital  = cptr->data_mask[k].read_mask_board_digital;
					   cache_ptr->data_mask[k].write_mask_board_digital = cptr->data_mask[k].write_mask_board_digital;
					   cache_ptr->data_mask[k].board_wr_bits_mask = cptr->data_mask[k].board_wr_bits_mask;
					   cache_ptr->data_mask[k].digital_type = cptr->data_mask[k].digital_type;
					}
				
					strcpy(cache_ptr->reg_data.tester,cptr->reg_data.tester);
					strcpy(cache_ptr->reg_data.reg_id,cptr->reg_data.reg_id); // save the base reg id
					strcpy(cache_ptr->reg_data.board_name,cptr->reg_data.board_name);
					strcpy(cache_ptr->reg_name,cptr->reg_name);
					strcpy(cache_ptr->param_name,cptr->param_name);
					cache_ptr->reg_data.reg_number = cptr->reg_data.reg_number;
					cache_ptr->reg_data.bd_base_add = cptr->reg_data.bd_base_add;
					cache_ptr->reg_data.offset = cptr->reg_data.offset;
					cache_ptr->reg_data.size = cptr->reg_data.size;
					cache_ptr->reg_data.addr_type = cptr->reg_data.addr_type;
					cache_ptr->reg_data.digital_type = cptr->reg_data.digital_type;
					strncpy(cache_ptr->reg_data.addr_field,cptr->reg_data.addr_field,8);
					cache_ptr->reg_data.slots_per_tpa = cptr->reg_data.slots_per_tpa;
					strncpy(cache_ptr->reg_data.reg_format,cptr->reg_data.reg_format,16);
					cache_ptr->reg_data.reserved = cptr->reg_data.reserved;
					cache_ptr->reg_data.max_range_count = cptr->reg_data.max_range_count;
					break;
				}
			}
			cptr = cached_rr_list->next();
		}

		cache_ptr = def_list->next();
	}
}


/* *****************************************************************************
   Routine: print_inc3
   Purpose: Per register limits c_struct generation for reg_limits.cxx
   ***************************************************************************** */

void print_inc3( FILE *fp4 )
{
  int ii;
  char xbuff[SMALL_BUFF];
  char zbuff[SMALL_BUFF];
  char tbuff[SMALL_BUFF];
  char vbuff[SMALL_BUFF];
  /* 082797, Niro : Added "ubuff" for storing the "unit_code" of the register. */
  char ubuff[SMALL_BUFF];
  char ybuff[BUFF_SIZE];

  if (param_name[0] == '\0')			/* no parameter name given */
    snprintf(ybuff,sizeof(ybuff),"\"%s\",                 ", EV_NS(reg_array[clone_index].reg_id));
  else
    snprintf(ybuff,sizeof(ybuff),"\"%s\",                 ", EV_NS(param_name));
  ybuff[BUFF_SIZE-1] = '\0';			/* terminate the string */

  boolean valid_reg = (strcmp(reg_array[clone_index].tester,current_tester) == 0);

  if (range_count) range_count--;	/* decrement count to get amount of entries */

  for (ii = 0; ii <= reg_array[clone_index].max_range_count; ii++)
    {
      fprintf(fp4," EVx_SELECT(%s", EV_NS(ybuff));

      if (ii)			/* if not first time through */
      {
	
	if(!valid_reg )
	   fprintf(fp4," X_R%02d%-15s", ii,EV_NS(reg_array[clone_index].reg_id));
	else
	  fprintf(fp4," R%02d%-15s", ii,EV_NS(reg_array[clone_index].reg_id));
      }
      
      else
      {
	if(!valid_reg )
        fprintf(fp4,"X_%-18s", EV_NS(reg_array[clone_index].reg_id));
	else
	  fprintf(fp4," %-18s", EV_NS(reg_array[clone_index].reg_id));
      }

      if( ( ii > range_count ) || !valid_reg )
      {
          fprintf(fp4,", evP_std_int, NULL, NULL, NULL, EVe_BAD_REG_NAME, %e, %e, NULL,0,EVt_INVALID_REG ),\n",TR_MIN_PARAM_LIMIT, TR_MAX_PARAM_LIMIT);
      }
      else
      {


      if (strlen(::ranges[ii].pc_name))
        strcpy(xbuff,::ranges[ii].pc_name);
      else
        if ((ii) || (special_limits == 0))	/* no special limits routine */
           strcpy(xbuff,"evP_std_float");
        else 
           sprintf(xbuff,"evP_%s", EV_NS(reg_array[clone_index].reg_id));

      if (strlen(::ranges[ii].dc_name))
        strcpy(zbuff,::ranges[ii].dc_name);
      else
        if ((ii) || (dynamic_config_ex == 0))	/* no dynamic config routine */
           strcpy(zbuff,"NULL");
        else
           sprintf(zbuff,"evD_%s", EV_NS(reg_array[clone_index].reg_id));

      if ((ii) || (special_callback == 0))	/* no special callback routine */
         strcpy(tbuff,"NULL");
      else
         sprintf(tbuff,"evC_%s", EV_NS(reg_array[clone_index].reg_id));

      if ((ii) || (special_callback_1 == 0))	/* no special callback routine 1 (i.e. paramater type: double) */
         strcpy(vbuff,"NULL");
      else
         sprintf(vbuff,"evC_%s", EV_NS(reg_array[clone_index].reg_id));

      /* 082797, Niro : Fill "ubuff" with the unit code for storing into structure. */
      if (strlen(::ranges[ii].unit_code))
        snprintf(ubuff,sizeof(ubuff),"\"%s\"", EV_NS(::ranges[ii].unit_code));
      else
        strcpy(ubuff,"NULL");

      /* 082797, Niro : Added "ubuff" for printing the "unit_code" of the register. */
      fprintf(fp4,", %-20s, %-20s, %-20s, %-20s, EVe_LIMIT_ERROR, %16.12e, %16.12e, %s ,0,%s ),\n", 
        EV_NS(xbuff),EV_NS(zbuff),EV_NS(tbuff),EV_NS(vbuff),::ranges[ii].limit_lo,::ranges[ii].limit_hi, EV_NS(ubuff),EV_NS(get_format(reg_array[clone_index].addr_type)));
      }
    }
}

/* *****************************************************************************
   Routine: check_excepts
   Purpose: Routine to check for exception routines and add new ones to list.
   ***************************************************************************** */

int check_excepts( char *name )
{
  Except *tmp;
  Except *ptr = except_start;
  int size = strlen(name) - 1;

  while (ptr != NULL)
    {
      if (strncmp(name,ptr->name, strlen(name)) == 0)		/* match */
        return(0);
      ptr = ptr->prev;
    }
  tmp = except_start;
  except_start = new Except();
  except_start->name = new char[size+2];
  strcpy(except_start->name,name);
  except_start->prev = tmp;
  if (tmp != NULL)
    except_start->count = tmp->count + 1;
  else
    except_start->count = 1;
  return(1);
}

/* *****************************************************************************
   Routine: clear_excepts
   Purpose: Routine to clear exception routine link list.
   ***************************************************************************** */

int clear_excepts()
{
  Except *tmp;

  while (except_start != NULL)
    {
       tmp = except_start;
       except_start = tmp->prev;
       delete (tmp->name);
       delete (tmp);
    }
  return 0;
}

/* *****************************************************************************
   Routine: print_inc4
   Purpose: Per register limit exception declaration generation for reg_limits.cxx
   ***************************************************************************** */

void print_inc4( FILE *fp4 )
{
  int ii;

  if (special_limits)			/* if special register limit exceptions */
    fprintf(fp4,"  tr_error_codes_t evP_%s(ev_param_union_t value, reg_names *param, int32 unit);\n", EV_NS(reg_array[clone_index].reg_id));
  if (dynamic_config_ex)		/* if special dynamic config exceptions */
    fprintf(fp4,"  tr_error_codes_t evD_%s(int32 unit, ev_param_union_t value);\n", EV_NS(reg_array[clone_index].reg_id));
  if (special_callback)		/* if special TC exception callback */
    fprintf(fp4,"  tr_error_codes_t evC_%s(reg_names reg, int32 unit, ev_param_union_t value);\n", EV_NS(reg_array[clone_index].reg_id));
  if (special_callback_1)		/* if special TC exception callback (double) */
    fprintf(fp4,"  tr_error_codes_t evC_%s(reg_names reg, int32 unit, double value, ev_value_type type);\n", EV_NS(reg_array[clone_index].reg_id));
  for (ii = 0; ii < range_count; ii++)
    {
      if (strlen(::ranges[ii].pc_name))
        if (check_excepts(::ranges[ii].pc_name))
          fprintf(fp4,"  tr_error_codes_t %s(ev_param_union_t value, reg_names *param, int32 unit);\n", EV_NS(::ranges[ii].pc_name));
      if (strlen(::ranges[ii].dc_name))
        if (check_excepts(::ranges[ii].dc_name))
          fprintf(fp4,"  tr_error_codes_t %s(int32 unit, ev_param_union_t value);\n", EV_NS(::ranges[ii].dc_name));
    }
}

/* *****************************************************************************
   Routine: print_inc5
   Purpose: Per register RANGE enumeration generator for reg_arrays.h
   ***************************************************************************** */

void print_inc5( FILE * )
{
  int ii;
  char dummy[MAX_ENUM];
  char enum_name[MAX_ENUM];
 
  // for current tester only
  if( strcmp( reg_array[clone_index].tester, current_tester ) == 0)
  {
  if (range_count > 1)				/* if RANGE: control used */
    {
      int enum_counter = 0;
      sprintf(enum_name,"evR_%s_enum", EV_NS(reg_array[clone_index].reg_id));
      for (ii = 0; ii < range_count; ii++)	/* for each range element */
        {
          sprintf(dummy,"EV_%2.2s_%s", EV_NS(reg_array[clone_index].reg_id),EV_NS(::ranges[ii].name));
          if (!enum_used(dummy))		/* if enum is unique */
	  {
	    enum_counter++;
            add_enum(enum_name,dummy);		/* then add it to array */
	  }
	  
        }
      
      sprintf(dummy,"EV_%2.2s_MAX_INDEX", EV_NS(reg_array[clone_index].reg_id));      
      if (!enum_used(dummy)){			/* if enum is unique */
	add_enum(enum_name,dummy);		/* then add it to array */
      }else{
	if (enum_counter){
	  sprintf(dummy,"EV_%s_MAX_INDEX", EV_NS(reg_array[clone_index].reg_id));
	  add_enum(enum_name,dummy);
	}
      }
	
    }  
  }
}    
 
/* *****************************************************************************
   Routine: print_inc6
   Purpose: Per register RESETREG enumeration generator for reg_arrays.h
   ***************************************************************************** */

void print_inc6( FILE * )
{
  // current tester only
  if( strcmp( reg_array[clone_index].tester,current_tester) == 0)
  {
  if ((strlen(conf_enum)) && (strlen(conf_enum_elem)))
    add_enum(conf_enum,conf_enum_elem);		/* add this to enum array */
  }
}


/* *****************************************************************************
   Routine: print_inc8
   Purpose: limit definitions for RTTS lookup tables
   ***************************************************************************** */

void print_inc8( FILE *fp3 )
{
  int ii;
  char dummy[MAX_ENUM];
  char enum_name[MAX_ENUM];

  // current tester only
  if( strcmp( reg_array[clone_index].tester,current_tester) == 0)
  {
  if (range_count > 1)				/* if RANGE: control used */
    {
      sprintf(enum_name,"evR_%s_enum", EV_NS(reg_array[clone_index].reg_id));
      for (ii = 0; ii < range_count; ii++)	/* for each range element */
        if (::ranges[ii].limit_lo != TR_MIN_PARAM_LIMIT)
          {
            sprintf(dummy,"EV_%2.2s_%s", EV_NS(reg_array[clone_index].reg_id),EV_NS(::ranges[ii].name));
            if (!enum_used(dummy))		/* if enum is unique */
              {
                add_enum(enum_name,dummy);
                if (-::ranges[ii].limit_lo != ::ranges[ii].limit_hi)	/* if not absolute window */
                  fprintf(fp3,"#define %s_L %16.12e\n", EV_NS(dummy),::ranges[ii].limit_lo);
                fprintf(fp3,"#define %s_H %16.12e\n", EV_NS(dummy),::ranges[ii].limit_hi);
              }
          }  
    }
  }
}

/* *****************************************************************************
   Routine: map
   Purpose: Dummy stub for board map routine that was never implemented.
   ***************************************************************************** */

int map()
{
  printf("Map not implemented.\n");
  return 0;
}

/* *****************************************************************************
   Routine: sequencer
   Purpose: Routine to sequence through data base and call print file routine
            for each register found. This routine uses the board list and not
            the register list thus the registers are done by their order in the
            file.
   ***************************************************************************** */

void sequencer ( void (*routine)(FILE *), FILE *file_ptr )
{
  int ii,file_index,inc_flag;
  char save_hw_x {'\0'};
  char save_id[SMALL_BUFF];
  char except_id[SMALL_BUFF];
  char tmp[REG_ID_SIZE];
  reg_dir = (llcbde *)ll_init();
  
  a_board = ll_top(boards);
  for (ii = 0; ii < n_boards; ii++)	/* sequence through all boards */
    {
      //printf("Sequencer processing board: %s\n",a_board->name);

      file_index = load_board (a_board->name,CN_INCLUDE_GEN);	/* open board file */
      
      while (file_index > 0)				/* for each register */
        {
	  reg_array[clone_index].digital_type = a_board->digital_type ;
          file_index = load_register(CN_INCLUDE_GEN);	/* get register data */
	  // load current tester
	  strcpy(reg_array[clone_index].tester,a_board->tester);
	  if(reg_array[clone_index].reg_def == TRUE)
	  	strcpy(def_reg_array[clone_index].tester,a_board->tester);
          inc_flag = 1;					/* start with 1 for first time thru */
          while (size_left(data_text))			/* while data is left in array */
            {
              strcpy(save_id,reg_array[clone_index].reg_id);	/* save present value of reg_id */
              if (inc_flag > 1)				/* if not first time thru make name unique */
                {
                snprintf(tmp,sizeof(tmp),"%s%d",EV_NS(reg_array[clone_index].reg_id),inc_flag-1);
                strcpy(reg_array[clone_index].reg_id, tmp);
                }
              process_data_keys(inc_flag++);		/* get control info from data */


	      if (all_reg_write) {   /* special processing for 'all-register-write' register exception */
		save_hw_x = hw_ex_char;  /* save the user's HW exception code and force HW */
		switch (hw_ex_char) {
		  case 'r':
		  case 'R':
		    hw_ex_char = 'B';
		    break;

		  case 'x':
		    hw_ex_char = 'W';
		    break;

		  default:  /* 'w', 'W', 'b' or 'B' */
		    break;
		}
	      }

              routine (file_ptr);			/* call user's routine */

	      if (all_reg_write) {
		hw_ex_char = save_hw_x;  /* restore the user's HW exception code */
		except_id[0] = '_';  /* construct single instance register name */
		strcpy(&except_id[1], reg_array[clone_index].reg_id);
		strcpy(reg_array[clone_index].reg_id, except_id);

		if (param_name[0] != '\0') {
		    except_id[0] = '_';  /* construct single instance param name */
		    strcpy(&except_id[1], param_name);
		    strcpy(param_name, except_id);
		}
		
		routine (file_ptr);			/* call user's routine the second time */
	      }

              strcpy(reg_array[clone_index].reg_id,save_id);	/* restore present value of reg_id */
              hold_text(data_text);			/* hold present state of text */
            }
          free_register();				/* free data space */
        }
      free_board_note();				/* free board space */
      a_board = ll_next(boards);	/* get board name */
    }
}

/* *****************************************************************************
   Routine: testreg
   Purpose: Entry and exit to the PCBB include file generator (reg_test.h).
   ***************************************************************************** */

int testreg()
{
  FILE *rtf;
  const char *filename = "reg_test.h";
  
  rtf = open_output_file(filename);
  cgen_header(rtf,filename);				/* put warning at top of file */
  dead_header(rtf,filename);
  fprintf(rtf,"\n/*\n%s\n%s\n*/\n", EV_NS(reg_test1),EV_NS(reg_test2));
  reg_counter = 1;

  // allocate space for the range cache
  cached_rr_list = new LinkedList<cached_register_ranges>();

  sequencer (cache_register_ranges,rtf);		/* call sequencer routine */

  fill_in_defined_register_data();

  output_cached_data(print_regtest,rtf );
  
 // sequencer (output_defines,rtf);		/* call sequencer routine */

  
  fclose (rtf);				/* close include file */
  print_reg_global();
  return 0;
}

/* *****************************************************************************
   Routine: get_max_items
   Purpose: To return the amount of instances per TPA of the present register.
   ***************************************************************************** */

int get_max_items ( int token )
{
  switch(token) {
    case NGM_PIN : return (NGM_MAX_PIN);	/* NGM_PIN */
    case MM_PER_HEAD:
    case TPA:return (1);     /* Fusion tester need only 1 TPAT*/
    case SWT:return (1);
    case NGM_PMU : return (2);			/* NGM_PMU */
    case NGM_DPS : return (4);			/* NGM_DPS */
    case NGM_SLOT: return (reg_array[clone_index].slots_per_tpa);    /* NGM_SLOT */
    case SWF1:
    case MM_PIN  : return (MaxPins);		/* FMT1 */
    case SWF2:
    case FMT2    : return (MaxPins/2);	/* FMT2 */
    case SWF4:
    case FMT4    : return (MaxPins/4);	/* FMT4 */
    case SWF8:
    case FMT8    : return (MaxPins/8);	/* FMT8 */
    case SWF16:
    case FMT16   : return (MaxPins/16);	/* FMT16 */
    case SWF32:
    case FMT32   : return (MaxPins/32);	/* FMT32 */
    case SWF64:
    case FMT64   : return (MaxPins/64);	/* FMT64 */
    case SWF128:
    case FMT128  : return (MaxPins/128);	/* FMT128 */
    case MM_DPS  : return (8);			/* MM_DPS */
    case MM_PPMU :
    case MM_PMU  : return (MaxPins/64);	/* MM_VI */
    case SWF256:
    case FMT256  : return (MaxPins/256);	/* FMT256 */
    case SWF512:
    case FMT512  : return (MaxPins/512);	/* FMT512 */
    case SWF1024:                               /* current MaxPins is 1024 */
    case FMT1024:
    default: return(1);				/* 1 per TPA */
  }
}

/* *****************************************************************************
   Routine: get_board_items
   Purpose: To return the amount of instances per board of the present register.
   ***************************************************************************** */

int get_board_items ( int token )
{
  int sp_tpa = reg_array[clone_index].slots_per_tpa;

  switch (token) {
    case NGM_PIN : return (NGM_MAX_PIN/sp_tpa);		/* NGM_PIN */
    case NGM_PMU : return (2);				/* NGM_PMU */
    case NGM_DPS : return (2);				/* NGM_DPS */
    case MM_DPS  : return (2);				/* MM_DPS */
    case SWF1:
    case MM_PIN  : return (MaxPins/sp_tpa);		/* FMT001 */
    case SWF2:
    case FMT2    : return (MaxPins/(sp_tpa*2));	/* FMT2 */
    case SWF4:
    case FMT4    : return (MaxPins/(sp_tpa*4));	/* FMT4 */
    case SWF8:
    case FMT8    : return (MaxPins/(sp_tpa*8));	/* FMT8 */
    case SWF16:
    case FMT16   : return (MaxPins/(sp_tpa*16));	/* FMT16 */
    case SWF32:
    case FMT32   : return (MaxPins/(sp_tpa*32));	/* FMT32 */
    case SWF64:
    case FMT64   : return (MaxPins/(sp_tpa*64));	/* FMT64 */
    case SWF128:
    case FMT128  : return (MaxPins/(sp_tpa*128));	/* FMT128 */
    case SWF256:
    case FMT256  : return (MaxPins/(sp_tpa*256));	/* FMT256 */
    case SWF512:
    case FMT512  : return (MaxPins/(sp_tpa*512));	/* FMT512 */
    case SWF1024:
    case FMT1024 : return (MaxPins/(sp_tpa*1024));	/* FMT1024 */
    default: return (1);	/* 1 per board */
  }
}

/* *****************************************************************************
   Routine: print_regtest
   Purpose: Per register c_struct generator for reg_test.h
   ***************************************************************************** */
// NOTE reg_test.h is included by HardwareGlobals.cxx and becomes the table of
// enum's for ExprEnumList  -BB 9/2003
void print_regtest ( FILE *rtf )
{
  int ii,str_size,zz;
 
  if (range_count) range_count--;       /* decrement count to get amount of entries */
 
  saved_regs[reg_counter].max_items = get_max_items (reg_array[clone_index].addr_type);         /* get max instances of register */
  saved_regs[reg_counter].board_items = get_board_items (reg_array[clone_index].addr_type);     /* get instances per board */
  strcpy(saved_regs[reg_counter].reg_id,reg_array[clone_index].reg_id);
  strcpy(saved_regs[reg_counter].board_name,board_name);
  saved_regs[reg_counter].enum_value = reg_counter;
  saved_regs[reg_counter].reg_number = reg_array[clone_index].reg_number;
  saved_regs[reg_counter].read_mask = read_mask;
  saved_regs[reg_counter].write_mask = write_mask;
  strcpy(saved_regs[reg_counter].reg_name, reg_name);
  boolean valid_reg = ( strcmp(reg_array[clone_index].tester,current_tester) == 0);
  for (ii = 0; ii <= reg_array[clone_index].max_range_count; ii++)/* if normal then one time through */
    {
      if (ii == 0)
	{
	  fprintf(rtf," {\"%s\",", EV_NS(saved_regs[reg_counter].reg_id));
	  str_size = strlen (saved_regs[reg_counter].reg_id);
	  str_size =  20 - str_size;
	  for (zz = 0; zz < str_size; zz++)             /* align spacing in file */
	    fprintf(rtf," ");
	  if(valid_reg){
	    fprintf(rtf,"\"%4s\",0x%06X,%3d,%3d,%3d,0x%06x,0x%06x,\"%s\"},\n",
		    EV_NS(saved_regs[reg_counter].board_name),saved_regs[reg_counter].reg_number,saved_regs[reg_counter].enum_value,
		    saved_regs[reg_counter].max_items,saved_regs[reg_counter].board_items,saved_regs[reg_counter].read_mask,
		    saved_regs[reg_counter].write_mask,EV_NS(saved_regs[reg_counter].reg_name));
	  }
	  else
	    {
	      saved_regs[reg_counter].reg_number           =   0 ;	   
	      fprintf(rtf,"\"%4s\",0x%06X,%3d,%3d,%3d,0x%06x,0x%06x,\"%s\"},\n",
		      EV_NS(saved_regs[reg_counter].board_name),saved_regs[reg_counter].reg_number,saved_regs[reg_counter].enum_value,
		      saved_regs[reg_counter].max_items,saved_regs[reg_counter].board_items,saved_regs[reg_counter].read_mask,
		      saved_regs[reg_counter].write_mask,EV_NS(saved_regs[reg_counter].reg_name));
	      
	    }
	}
      reg_counter++;
    }
}
/* *****************************************************************************
   Routine: print_reg_global
   Purpose: Per register c_struct generator for reg_global.h for global Read registers
   FX1 tester
   ***************************************************************************** */
void print_reg_global ()
{
  int ii,index,file_index;
  FILE *rtf1;
  const char *filename1 = "reg_global.h";
  global_read_reg = TRUE;
  char xbuff[MAX_NAME_SIZE];
  a_board = ll_top(boards);
  for (ii = 0; ii < n_boards; ii++)	/* sequence through all boards */
  {
	  
    file_index = load_board (a_board->name,CN_INCLUDE_GEN);	/* open board file */
    while (file_index > 0)				/* for each register */
    {
      file_index = load_register(CN_INCLUDE_GEN);	/* get register data */
      free_register();				/* free data space */
    }
    free_board_note();				/* free board space */
    a_board = ll_next(boards);	/* get board name */
  }
  global_read_reg = FALSE;
  rtf1 = open_output_file(filename1);
  cgen_header(rtf1,filename1);				/* put warning at top of file */
  dead_header(rtf1,filename1);
  fprintf(rtf1,"\n%s\n%s\n", EV_NS(reg_global1),EV_NS(reg_global2));

  boolean not_last_line = FALSE;
  for ( index =0 ;index <global_index ;index++){
    if(strcmp(global_read[index].tester,current_tester) == 0)
    {
      if(not_last_line)
	fprintf(rtf1," },\n");
      snprintf(xbuff,sizeof(xbuff),"ev_%s",EV_NS(global_read[index].func_name));
      fprintf(rtf1,"%s {  %10s, %30s","   ",global_read[index].reg_name,EV_NS(xbuff));
      for ( ii=0; ii< NUM_ALT_REG_NAMES ;ii++)
	fprintf(rtf1,",  %11s",global_read[index].global_reg[ii]);
      not_last_line = TRUE;
    }
  }
  if(not_last_line)
    fprintf(rtf1," }\n");
  fclose (rtf1);			/* close include file */

}

/* *****************************************************************************
   Routine: simulator
   Purpose: Entry and exit for register simulator include file generation
            (regsim.h and extreg.h).
   ***************************************************************************** */

int simulator()
{
  FILE *rsf;
  const char *file_1 = "extreg.h";
  const char *file_2 = "regsim.h";
  
  rsf = open_output_file(file_1);
  cgen_header(rsf,file_1);			/* put warning at top of file */
  file_header(rsf,file_1);
  
  fprintf (rsf,"EXTERN_FUNCTION (  int32 read_std, (int32 a, int32 b) );\n");
  fprintf (rsf,"EXTERN_FUNCTION (  int32 write_std, (int32 a, int32 b, int32 c) );\n");

  sequencer (print_sim0,rsf);		/* call sequencer routine */

  fprintf (rsf,"\nstruct reg {\n");
  fprintf (rsf,"  int32 reg_name;\n");
  fprintf (rsf,"  int32 max_items;\n");
  fprintf (rsf,"  int32 index;\n");
  fprintf (rsf,"  int32 (*read_f)(int32 a, int32 b);\n");
  fprintf (rsf,"  int32 (*write_f)(int32 a, int32 b, int32 c);\n");
  fprintf (rsf,"  int32 (*extend_f)();\n");
  fprintf (rsf,"  unsigned32 read_mask;\n");
  fprintf (rsf,"  unsigned32 write_mask;\n");
  fprintf (rsf,"  unsigned32 mask_bits;\n");
  fprintf (rsf,"  int32 addr_mask;\n");
  fprintf (rsf,"  int32 addr_shift;\n");
  fprintf (rsf,"};\n");
  fprintf (rsf,"\nextern struct reg simreg [];\n");
  fclose (rsf);				/* close include file */


  rsf = open_output_file(file_2);		/* open include file */
  cgen_header(rsf,file_2);			/* put warning at top of file */
  file_header(rsf,file_2);
  fprintf (rsf,"EXTERN_FUNCTION ( int32 read_std, ());\n");
  fprintf (rsf,"EXTERN_FUNCTION ( int32 write_std, ());\n");
  sequencer (print_sim1,rsf);		/* call sequencer routine */
  
  fprintf (rsf,"\nextern \"C\" {\n");
  fprintf (rsf,"struct reg {\n\n");
  fprintf (rsf,"  int32 reg_name;\n");
  fprintf (rsf,"  int32 max_items;\n");
  fprintf (rsf,"  int32 index;\n");
  fprintf (rsf,"  int32 (*read_f)();\n");
  fprintf (rsf,"  int32 (*write_f)();\n");
  fprintf (rsf,"  int32 (*extend_f)();\n");
  fprintf (rsf,"  unsigned32 read_mask;\n");
  fprintf (rsf,"  unsigned32 write_mask;\n");
  fprintf (rsf,"  unsigned32 mask_bits;\n");
  fprintf (rsf,"  int32 addr_mask;\n");
  fprintf (rsf,"  int32 addr_shift;\n");
  fprintf (rsf,"} simreg [] = {\n");
  fprintf (rsf,"   // SPR141405 - hardcoded timestamp to avoid timestamp-only updates.\n");
  fprintf (rsf,"   { FIRST_REG, /*timestamp*/1332112331, 0, 0, 0, 0, 0x0, 0x0, 0x0, 0, 0 },\n");

  // allocate space for the range cache
  cached_rr_list = new LinkedList<cached_register_ranges>();


  sequencer (cache_register_ranges,rsf);		/* call sequencer routine */

  fill_in_defined_register_data();

  output_cached_data(print_sim2,rsf );

  fprintf (rsf,"   { LAST_REG, 1, %d, 0, 0, 0, 0x0, 0x0, 0x0, 0, 0 }\n",sim_counter);
  fprintf (rsf,"};\n");
  fprintf (rsf,"}  // extern \"C\"\n"); 
  fclose (rsf);				/* close include file */
  return 0;
}

/* *****************************************************************************
   Routine: print_sim0
   Purpose: Per register simulator exception declaration for extreg.h
   ***************************************************************************** */

void print_sim0 ( FILE *rsf )
{
  if( strcmp( reg_array[clone_index].tester,current_tester) == 0)
  {
  if (sim_char == 'R' || sim_char == 'B')	/* read routine needed */
    if (clone_board == 0)			/* not the clone */
      fprintf (rsf,"EXTERN_FUNCTION ( int32 read_%s, (int32 a, int32 b) );\n", EV_NS(reg_array[clone_index].reg_id));
  if (sim_char == 'W' || sim_char == 'B')	/* write routine needed */
    if (clone_board == 0)			/* not the clone */
      fprintf (rsf,"EXTERN_FUNCTION ( int32 write_%s, (int32 a, int32 b, int32 c) );\n", EV_NS(reg_array[clone_index].reg_id));
  }
}

/* *****************************************************************************
   Routine: print_sim1
   Purpose: Per register simulator exception declaration for regsim.h
   ***************************************************************************** */

void print_sim1 ( FILE *rsf )
{
  if( strcmp( reg_array[clone_index].tester,current_tester) == 0)
  {
  if (sim_char == 'R' || sim_char == 'B')	/* read routine needed */
    if (clone_board == 0)			/* not the clone */
      fprintf (rsf,"EXTERN_FUNCTION ( int32 read_%s, () );\n", EV_NS(reg_array[clone_index].reg_id));
  if (sim_char == 'W' || sim_char == 'B')	/* write routine needed */
    if (clone_board == 0)			/* not the clone */
      fprintf (rsf,"EXTERN_FUNCTION ( int32 write_%s, () );\n", EV_NS(reg_array[clone_index].reg_id));
  }
}

/* *****************************************************************************
   Routine: print_sim2
   Purpose: Per register c_struct generation for regsim.h
   ***************************************************************************** */

void print_sim2 ( FILE *rsf )
{
  int ii,max_items;
  const char *std_rd  = "read_std                   "; 
  const char *std_wr  = "write_std                  ";
  char rd_str[30];
  char wr_str[30];
  

  boolean valid_reg = ( strcmp(reg_array[clone_index].tester,current_tester) == 0);
  int max_range_count = reg_array[clone_index].max_range_count;

  strcpy (rd_str,std_rd);
  strcpy (wr_str,std_wr);

  if (range_count) range_count--;	/* decrement count to get amount of entries */

  max_items = get_max_items (reg_array[clone_index].addr_type);	/* get max instances of register */

  // handle defines so that we use the "real" registers routines (base reg)
  char *name = NULL;
  if( reg_array[clone_index].reg_def)
	  name = def_reg_array[clone_index].base_reg;
  else if( clone_board )
	  name = reg_array[0].reg_id;
  else
	  name = reg_array[clone_index].reg_id;

  if (sim_char == 'R' || sim_char == 'B')
    {
	strcpy (&rd_str[5],name);
    }
  else
    strcpy (&rd_str[5],"std");
  if (sim_char == 'W' || sim_char == 'B')
    {
	strcpy (&wr_str[6],name);
    }
  else
    strcpy (&wr_str[6],"std");
  for (ii = 0; ii <= max_range_count; ii++)/* if normal then one time through */
    {
      if (ii)
      {
	if(valid_reg)
	  fprintf(rsf,"   { R%02d%-17s, ", ii,EV_NS(reg_array[clone_index].reg_id));
	else
	  fprintf(rsf,"   { X_R%02d%-17s, ", ii,EV_NS(reg_array[clone_index].reg_id));
      }
      
      else
      {
	if(valid_reg)
        fprintf(rsf,"   { %-20s, ", EV_NS(reg_array[clone_index].reg_id));
	else
	  fprintf(rsf,"   { X_%-20s, ", EV_NS(reg_array[clone_index].reg_id));  
      }
      
      if( ii > range_count || !valid_reg)
      fprintf(rsf,"%d, %d, %s, %s, 0, 0x%x, 0x%x, 0x%x, %d, %d },\n", 
	      0,0,EV_NS("NULL"),EV_NS("NULL"),0,0,0,0,0);
      else
      fprintf(rsf,"%5d, %5d, %-20s, %-20s, 0, 0x%08x, 0x%08x, 0x%08x, %3d, %d },\n", 
              max_items,sim_counter,EV_NS(rd_str),EV_NS(wr_str),read_mask,write_mask,wr_mask_bits,
              get_addr_mask(reg_array[clone_index].addr_type, reg_array[clone_index].board_name),
              get_right_shift_count(reg_array[clone_index].addr_type));
    }
  sim_counter += max_items * (max_range_count + 1);			/* increment counter */
}

/* *****************************************************************************
   Routine: verilog
   Purpose: entry and exit to regdef.v include generator.
   ***************************************************************************** */

// NOT USED 9/2003

int verilog()
{
  FILE *vfp;
  const char *filename="regdef.v"; 
  
  vfp = open_output_file(filename);
  cgen_header(vfp,filename);			/* put warning at top of file */
  dead_header(vfp,filename);
  sequencer (print_veril,vfp);
  fclose(vfp);
  return 0;
}

/* *****************************************************************************
   Routine: print_veril
   Purpose: Per register generator for regdef.v
   ***************************************************************************** */

void print_veril( FILE *file_device )
{
  fprintf(file_device,"     `define  %-23s  19\'h%x+Board_num\n", EV_NS(reg_array[clone_index].reg_id),reg_array[clone_index].reg_number);
}

/* *****************************************************************************
   Routine: rw_mask
   Purpose: Generate read and write mask words from bit positions.
   ***************************************************************************** */
 
void rw_mask( int rw_flag_local, int RW_FLAG, int t, int r, unsigned int *rw_a_mask )
{
  int j,k;
 
  if (rw_flag_local & RW_FLAG) 
    {				/* bit 0, read flag. bit 1, read flag */
      k=1;
      for (j=1; j<t; j++) 
        {
          k=k<<1;
          k++;
        }
      k=k<<r;
      *rw_a_mask=*rw_a_mask | k;
    }
}
 
/* *****************************************************************************
   Routine: two_exp
   Purpose: integer version of exp2.
   ***************************************************************************** */
 
unsigned32 two_exp ( int bit )
{
  unsigned32 value = 1;
 
  if (bit < 0) bit = 0;			/* protection */
  if (bit > 31) bit = 31;		/* protection */
  value = value << bit;			/* shift to proper bit high */
  return (value);			/* and return it */
}

/* *****************************************************************************
   Routine: init_data_controls
   Purpose: To init data global variables to known state.
   ***************************************************************************** */

void init_data_controls( int include_entry )
{
  int ii;

  twos_complement = 0;			/* no twos complement */
  sim_char = 'x';			/* init simulator control char */
  if ((range_count < 0) || (range_count > MAX_RANGES))
    range_count = 98;
  for (ii = 0; ii < range_count+1; ii++)
    {
      ::ranges[ii].offset = 0.0;		/* no offset */
      ::ranges[ii].lsb = 1e-15;	/* very low gain */
      ::ranges[ii].half_lsb = -0.5;
      ::ranges[ii].flt_mask = 0x00000000;
      ::ranges[ii].limit_lo = TR_MIN_PARAM_LIMIT;
      ::ranges[ii].limit_hi = TR_MAX_PARAM_LIMIT;
      ::ranges[ii].mask = 0xFFFFFFFF;	/* all ones */
      ::ranges[ii].name[0] = '\0';
      ::ranges[ii].pc_name[0] = '\0';
      ::ranges[ii].dc_name[0] = '\0';
      /* 082797, Niro : Initialize new element of array "ranges". */
      ::ranges[ii].unit_code[0] = '\0';
    }
  for (ii = 0; ii < mask_count+1; ii++)
    {
      mask_reg[ii].reg_name[0] = '\0';
      mask_reg[ii].reg_fpga_min = 0;
      mask_reg[ii].reg_fpga_max = 0;
      mask_reg[ii].write_mask_board_digital = 0;
      mask_reg[ii].read_mask_board_digital  = 0;
      mask_reg[ii].board_wr_bits_mask       = 0;
      mask_reg[ii].digital_type             = 0xff;
    }
  mask_count = 0;
  range_count = 0;			/* start with zero */
  param_name[0] = '\0';
  read_mask=0;
  write_mask=0;
  wr_mask_bits=0;
  write_mask_all_digital = 0xffffffff;
  read_mask_all_digital = 0xffffffff;
  wr_mask_bits_all_digital =0xffffffff;
  use_catch = 0;			/* do not use by default */
  hw_ex_char = 'x';			/* and no exceptions by default */
  hw_exception_char = 'x';		/* and no exceptions by default */
  use_cal = 0;				/* no calibration by default */
  catch_mul = 1;			/* and no multiplication factor */
  if (include_entry < 2)
    {
      secure_reg = 0;		/* not normally a secure register */
      special_limits = 0;	/* normally no special limit exceptions */
      special_callback = 0;
      special_callback_1 = 0;
      dynamic_config_ex = 0;
      all_reg_write = 0;        /* normally not all-register-write */
      conf_enum[0] = '\0';
      conf_enum_elem[0] = '\0';
    }
}

/* *****************************************************************************
   Routine: data_error
   Purpose: Error message routine for data processing.
   ***************************************************************************** */

void data_error( char *local_line )
{
  fprintf(stderr,"ERROR.  FILE: %s  - [ %s ]\n", EV_NS(data_file_name ), EV_NS(local_line));
}

/* *****************************************************************************
   Routine: process_data_keys
   Purpose: To process all keywords found within the data portion of the database.
   ***************************************************************************** */

void process_data_keys( int include_entry )
{
  int  aa,ii,nn,zz,tt,loop,multiplier;
  int  ll,rr,pp,num_params,reset_reg_done;
  int  local_msb_bit,local_lsb_bit;
  char s_char[3][SMALL_BUFF];
  char func_names[2][MED_BUFF];
  char *line_inner=NULL;
  double lsbx,offx,lim_lo,lim_hi;
  boolean wr_protect;               /* write protect data field line */
  unsigned int local_write_mask = 0;
  unsigned int local_read_mask = 0;
  unsigned int local_wr_bits_mask = 0 ;
  
  init_data_controls(include_entry);		/* init all the data global variables */
  ll = 0; rr = 0;
  int jj = 0;
  flt_mask = 0x00000000;
  local_lsb_bit = 31;
  local_msb_bit = 0;
  if (include_entry < 2)
    reset_reg_done = 0;				/* reset register flag off */
  nn = size_left(data_text);
  for (ii=0; ii<nn; ii++) {		/* level 1 */
    rw_flag = 0;
    line_inner = (char *)next_text(data_text);
    // char type[25];
    for (zz = 0; zz < (int)DK_LAST; zz++)
      if (strncmp(line_inner, data_codes[zz].key_code, 4) == 0) break;
    switch(data_codes[zz].key_count) {		/* level 2 */
      case DK_EXCEPT:  	/* EXCEPTION:  */
        num_params = sscanf (line_inner,"EXCEPTION: %19s %19s %19s",s_char[0],s_char[1],s_char[2]);
        for (aa = 0; aa < num_params; aa++)
          switch (s_char[aa][0]) {
            case 'c':
            case 'C':			/* calibration routine needed */
              use_cal = 1;
              break;
            case 'h':
            case 'H':			/* Hardware R/W exception */
              hw_ex_char = s_char[aa][1];
	      hw_exception_char = s_char[aa][1];
              break;
            case 's':
            case 'S':			/* SIM R/W exception */
              sim_char = s_char[aa][1];
              break;
            case 'p':
            case 'P':			/* RTLS parameter checking exception */
              special_limits = 1;
              break;
            case 'd':
            case 'D':
              dynamic_config_ex = 1;
              break;
            case 't':
            case 'T':
              special_callback = 1;
              break;
            case 'f':
            case 'F':
              special_callback_1 = 1;
              break;
            case 'a':
            case 'A':
              all_reg_write = 1;
              break;
            default:
              fprintf(stderr,"Warning: unknown exception %s - [%s . %d]\n", EV_NS(s_char[aa]),EV_NS(data_file_name),line_no);
              break;
          }		/* case */
        break;
      case DK_2SCOMP:  	/* TWOS  */
        twos_complement = 1;			/* flag sign extension processing needed */
        msb_bit_value = two_exp(local_msb_bit);	/* put msb value into global variable */
        break;
      case DK_RANGE:  	/* RANG  */
        /* 082797, Niro : Modified to expect additional Unit code along with low/high limit values. */
        /* num_params = sscanf (line_inner,"RANGE: %s %d %d %lf %lf %lf %lf %s %s %s",s_char[0],&ll,&rr,&lsbx,&offx,&lim_lo,&lim_hi,s_char[1],func_names[0],func_names[1]); */
        num_params = sscanf (line_inner,"RANGE: %19s %d %d %lf %lf %lf %lf %19s %19s %79s %79s",s_char[0],&ll,&rr,&lsbx,&offx,&lim_lo,&lim_hi,s_char[2],s_char[1],func_names[0],func_names[1]);
        if (num_params > 4)
          {
            if (ll<rr) {tt=ll; ll=rr; rr=tt;}		/* make l>=r */
            ::ranges[range_count].mask = (two_exp(ll) - 1) & (~(two_exp(rr) - 1));	/* get mask word */
	    strcpy (::ranges[range_count].name,s_char[0]);		/* get keyword for lookup table */
            ::ranges[range_count].half_lsb = (float)two_exp(rr) / 2;	/* one-half lsb multiplier value */
            ::ranges[range_count].flt_mask = ~((((two_exp(ll) - 1) - two_exp(rr)) + 1) | two_exp(ll));
            ::ranges[range_count].lsb = lsbx / (::ranges[range_count].half_lsb * 2);	/* actual lsb is adjusted to D0 */
            ::ranges[range_count].half_lsb *= -1;			/* invert it for run-time calculation */
	    ::ranges[range_count].offset = offx;
            if (num_params > 6)					/* get parameter limits */
              {
                ::ranges[range_count].limit_lo = lim_lo;
                ::ranges[range_count].limit_hi = lim_hi;
                /* 082797, Niro : Set the unit_code for the register. */
                if (strlen(s_char[2]) && strcmp(s_char[2], "NULL"))
                  strcpy(::ranges[range_count].unit_code, s_char[2]);
              }
	    /* 090397, Niro : Modified the condition for additional argument 'unit_code'. */
            if (num_params > 8)
              strcpy(param_name,s_char[1]);		/* copy parameter name into global */
            if (num_params > 9)			/* param_check or dynamic config name */
              for (loop = 0; loop < num_params-9; loop++)
                {
                  if (func_names[loop][2] == 'D')		/* evD (dynamic_config) */
                    strcpy(::ranges[range_count].dc_name,func_names[loop]);
                  else
                    if (func_names[loop][2] == 'P')		/* evP (parameter checking) */
                      strcpy(::ranges[range_count].pc_name,func_names[loop]);
                  else
                    {
                      fprintf(stderr," WARNING! Unknown function extension %s in %s\n", EV_NS(func_names[loop]),EV_NS(data_file_name));
                      fprintf(stderr,"          %s\n", EV_NS(line_inner));
                    }
                }
	    range_count++;
	  }
        else
          data_error(line_inner);				/* flag user of bogus RANGE line */
        break;
      case DK_SECURE:  	/* SECU  */
        secure_reg = 1;			/* mark this register as secure from non-priviledged user */
        break;
      case DK_CONTROL:	/* CONT */
      case DK_DATA:	/* DATA */
	write_mask_all_digital = write_mask_all_digital & local_write_mask;
	read_mask_all_digital = read_mask_all_digital & local_read_mask;
	wr_mask_bits_all_digital =wr_mask_bits_all_digital & local_wr_bits_mask;
	local_write_mask = 0;
        local_read_mask = 0;
        local_wr_bits_mask = 0 ;   
        break;
      case DK_DUPDATA:	/* DUPDATA */
	break;
      case DK_RESET:	/* RESE */
        if (include_entry)		/* if making include files */
          {
            a_reg.read_mask = read_mask;
            a_reg.write_mask = write_mask;
	    a_reg.read_mask_all_digital = read_mask_all_digital;
	    a_reg.write_mask_all_digital = write_mask_all_digital;
            strcpy(conf_enum,old_conf_enum);		/* move old one into new one */
            strcpy(conf_enum_elem,old_conf_enum_elem);	/* move old one into new one */
            sscanf(line_inner,"RESETREG: %s %s",old_conf_enum,old_conf_enum_elem);
            if ((include_entry > 1) || (reset_reg_done))
              return;
            else
              reset_reg_done = 1;
          }
        break;
      case DK_CATCH:	/* CATC */
        if (include_entry < 2)		/* only process the first instance of register */
          {
            num_params = sscanf(line_inner,"CATCH: %d",&multiplier);
            use_catch = 1;			/* flag use of read catch */
            catch_mul = multiplier;		/* catch memory multiplier */
          }
        break;
      case DK_LSB:  	/* LSB:  */
        pp = sscanf (line_inner,"LSB: %s %d %d %lf %s %lf %s",s_char[0],&ll,&rr,&lsbx,s_char[1],&offx,s_char[2]);
	flt_mask = ~((((two_exp(ll) - 1) - two_exp(rr)) + 1) | two_exp(ll));
	::ranges[0].flt_mask = ~((((two_exp(ll) - 1) - two_exp(rr)) + 1) | two_exp(ll));
	break;
     case DK_SPECIFIC:
       {
       char* p;
       char* l;
       p = strtok_r(line_inner, " \t\n", &l);
       if (strcmp(p,"SPECIFIC:")) { error(); }
       for(int n =0; n < no_elements(dig_search); n++){
	 p = strtok_r(0, " \t\n", &l);  if (!p) break;
	 // char past[512];
	 if (  p ) {
	   int i=0;
	   int j=0;
	   int k=0;
	   int l=0;
	   char board_c[20];
	   char reg[20];
	   char regfpga_min[20];
	   char regfpga_max[20];
	   int fpga = 0;
	   memset(board_c, 0, sizeof(board_c));
	   memset(reg, 0, sizeof(reg));
	   memset(regfpga_min, 0, sizeof(regfpga_min));
	   memset(regfpga_max, 0, sizeof(regfpga_max));
	   while (( p[i] != ':') && ( p[i] != '\0')) {
	     board_c[i] = p[i];
	     i++;
	   }
	   if( p[i] == ':'){
	     i++;
	     while (( p[i] != ',') && ( p[i] != '\0')) {
	       reg[j] = p[i];
	       i++;
	       j++;
	     }
	     if (( p[i] == ',') && ( p[i] != '\0')) {
	       i++;
	       while ( (p[i] != ':') && (p[i] != '\0') ) {
		 regfpga_min[k] = p[i];
		 i++;
		 k++;
	       }
	       if (atoi(regfpga_min) == 0) { printf("Error - invalid Min Rev in 'SPECIFIC:' %s \n", line_inner);}
	     }
	     if ( (p[i] == ':') && (p[i] != '\0') ) {
	       i++;
	       while (p[i] != '\0') {
		 regfpga_max[l] = p[i];
		 i++;
	         l++;
	       }
	     }
	   }
	 int save_mask_count = -1;
	 for(int m =0; m < no_elements(dig_search); m++){
	   if(strcmp(board_c,dig_search[m].name_reg) == 0){
	     mask_reg[mask_count].digital_type = dig_search[m].digital_enum;
	     mask_reg[mask_count].write_mask_board_digital = local_write_mask;
	     mask_reg[mask_count].read_mask_board_digital  = local_read_mask;
	     mask_reg[mask_count].board_wr_bits_mask       = local_wr_bits_mask;
	     strcpy(mask_reg[mask_count].reg_name,reg);
	     mask_reg[mask_count].reg_fpga_min = atoi(regfpga_min);
	     mask_reg[mask_count].reg_fpga_max = atoi(regfpga_max);
	     mask_count++;
	     save_mask_count = mask_count;
	     break;
	   }
	 }
	 if (save_mask_count == -1)
	    { printf("Error - invalid data in 'SPECIFIC:' %s \n", line_inner);}
	 }
        }
       }
    break; 
      case DK_LAST:
      default:
        ll=0;
        rr=0;
        rw_flag = R_FLAG | W_FLAG;
	wr_protect = FALSE;

	int char_ptr = 0;
 
	while ((line_inner[char_ptr] == ' ') && (line_inner[char_ptr] != '\0' )) char_ptr++; /* skip any leading spaces */

	if (line_inner[char_ptr] != '\0') {  /* found a character : R/W is an optional item and Clear signals are   */
	                               /* only for boards that have been designated with the BITCLEAR keyword */
	  switch (line_inner[char_ptr]) {
	    case 'R':   /* read only */
	    case 'r':
	      rw_flag = R_FLAG;
	      char_ptr++;   /* skip over the char */
	      while ((line_inner[char_ptr] == ' ') && (line_inner[char_ptr] != '\0' )) char_ptr++; /* skip any following spaces */
	      break;

	    case 'W':   /* write only */
	    case 'w':
	      rw_flag = W_FLAG;
	      char_ptr++;   /* skip over the char */
	      while ((line_inner[char_ptr] == ' ') && (line_inner[char_ptr] != '\0' )) char_ptr++; /* skip any following spaces */
	      break;

	    case 'P':   /* write protect */
	    case 'p':
	      rw_flag = W_FLAG;
	      wr_protect = TRUE;
	      char_ptr++;   /* skip over the char */
	      while ((line_inner[char_ptr] == ' ') && (line_inner[char_ptr] != '\0' )) char_ptr++; /* skip any following spaces */
	      break;

	    default:
	      break;
	  }

	  if (line_inner[char_ptr] != '\0') {  /* found a character : check for Clear signal codes */
	    switch (line_inner[char_ptr]) {
	      case 'U':   /* cleared by Power Up Reset */
	      case 'u':
	      case 'S':   /* cleared by System Reset */
	      case 's':
	      case 'I':   /* cleared by Initialize */
	      case 'i':
	      case 'B':   /* cleared by Busy */
	      case 'b':
	      case '-':   /* not cleared */
	      case 'c':   /* PC Pin Electronics Clear (PCLR) */
	      case 'C':
		while ((line_inner[char_ptr] != ' ') && (line_inner[char_ptr] != '\0' )) {  /* skip over the bit field clear codes */
		  char_ptr++;
		}
		break;

	      default:
		break;
	    }

	    /* assume Start/Stop bit position data follows */
	    num_params = sscanf (&line_inner[char_ptr], "%d %d %s", &ll, &rr, s_char[2]);
	    switch (num_params) {
	      case 3:   /* "d d s "*/
	      case 2:   /* "d d ", no s field */
		break;
	      case 1:   /* "d" */
		rr = ll;
		break;
	    }
	    if (wr_protect) {
	      wr_mask_bits = wr_mask_bits | two_exp(ll);  	/* add bit to write protect word */
	      local_wr_bits_mask = local_wr_bits_mask | two_exp(ll);
	      wr_protect = FALSE;
	    }
	  }
	} else {  /* blank line */
	  rw_flag = 0;
	}
    }  					/* r level 2 */
    if (ll<rr) {tt=ll; ll=rr; rr=tt;}  		/* make l>=r */
    tt=ll-rr+1;  				/* get number of bit */
    if (ll > local_msb_bit)  		/* if greater bit value */
      local_msb_bit =  ll;  		/* record it */
    if (rr < local_lsb_bit)  		/* if lesser bit value */
      local_lsb_bit = rr;  		/* record it */
    msb_bit_value = two_exp(local_msb_bit);	/* put msb value into global variable */
    rw_mask(rw_flag, R_FLAG, tt, rr, &read_mask);
    rw_mask(rw_flag, W_FLAG, tt, rr, &write_mask);
    rw_mask(rw_flag, R_FLAG, tt, rr, &local_read_mask);
    rw_mask(rw_flag, W_FLAG, tt, rr, &local_write_mask);
   }
  if (reset_reg_done)
    {
      strcpy(conf_enum,old_conf_enum);  		/* move old one into new one */
      strcpy(conf_enum_elem,old_conf_enum_elem);  /* move old one into new one */
    }

  if (mask_count == 0)
    {
      mask_reg[mask_count].write_mask_board_digital = local_write_mask;
      mask_reg[mask_count].read_mask_board_digital  = local_read_mask;
      mask_reg[mask_count].board_wr_bits_mask       = local_wr_bits_mask;
      mask_reg[mask_count].digital_type = 0xff;
    }

  if(mask_count > 0)
    mask_count = mask_count -1;

  write_mask_all_digital = write_mask_all_digital & local_write_mask;
  read_mask_all_digital = read_mask_all_digital & local_read_mask;
  wr_mask_bits_all_digital =wr_mask_bits_all_digital & local_wr_bits_mask;

  a_reg.read_mask = read_mask;
  a_reg.write_mask = write_mask;
  a_reg.write_mask_all_digital = write_mask_all_digital;
  a_reg.read_mask_all_digital = read_mask_all_digital;
}


/* *****************************************************************************
   Routine: void diag_print_reg_info_entry( FILE *rtf )
   Purpose: To print register information into a header file that will drive a 
            database driven register diagnostic.

   ***************************************************************************** */

void diag_print_reg_info_entry( FILE *rtf )
{

  int max_items,format,ii,str_size,zz,board_items;
  if (range_count) range_count--;	/* decrement count to get amount of entries */

  format    = encodeFormat( reg_array[clone_index].addr_type);          /* get register format */
  max_items = get_max_items (reg_array[clone_index].addr_type);		/* get max instances of register */
  board_items = get_board_items (reg_array[clone_index].addr_type);	/* get instances per board */
  boolean valid_reg = (strcmp(reg_array[clone_index].tester,current_tester) == 0);  // register is in current tester
  for (ii = 0; ii <= reg_array[clone_index].max_range_count; ii++)/* if normal then one time through */
    {
      if (ii == 0)
        {
 
	  if(valid_reg) {
	  for (int jj = 0; jj <= reg_array[clone_index].max_mask_count; jj++)/* if normal then one time through */
	    {
	  extern int diag_board_id;
	  extern int diag_variable_config;
          fprintf(rtf," {\"%s\",", EV_NS(reg_array[clone_index].reg_id));
          str_size = strlen (reg_array[clone_index].reg_id);
          str_size =  20 - str_size;
          for (zz = 0; zz < str_size; zz++)		/* align spacing in file */
	    fprintf(rtf," ");

          fprintf(rtf,"\"%4s\",0x%06X,%3d,%3d,%3d,%3d,0x%06x,0x%06x,\"%s\",", 
		  EV_NS(board_name),reg_array[clone_index].reg_number,reg_counter,format,max_items,board_items,read_mask,write_mask,EV_NS(reg_name));

	  fprintf(rtf," %2d, %6d,",
		  get_shift_count(reg_array[clone_index].addr_type, reg_array[clone_index].board_name),
		  get_addr_mask(reg_array[clone_index].addr_type, reg_array[clone_index].board_name));
	 
	  fprintf( rtf  , "0x%X , %d , %d , 0x%06x, 0x%06x, 0x%06x,0x%06x, 0x%06x, 0x%06x, 0x%06x ,0x%06x, \"%s\", %d, %d",wr_mask_bits, diag_board_id, diag_variable_config,read_mask_all_digital, write_mask_all_digital,wr_mask_bits_all_digital, reg_array[clone_index].digital_type, mask_reg[jj].read_mask_board_digital, mask_reg[jj].write_mask_board_digital,mask_reg[jj].board_wr_bits_mask, mask_reg[jj].digital_type,EV_NS(mask_reg[jj].reg_name),mask_reg[jj].reg_fpga_min,mask_reg[jj].reg_fpga_max );
	  fprintf( rtf , ",\"%s\" }, \n ",EV_NS(reg_array[clone_index].group_reg));
	    }
	  }
	  else {
	  fprintf(rtf," {\"%s\",", EV_NS(reg_array[clone_index].reg_id));
          str_size = strlen (reg_array[clone_index].reg_id);
          str_size =  20 - str_size;
          for (zz = 0; zz < str_size; zz++)		/* align spacing in file */
	    fprintf(rtf," ");
	  fprintf(rtf,"\"%s\",0x%x,%d,%d,%d,%d,0x%x,0x%x,\"%s\",", "NULL",0,0,0,0,0,0,0,"NULL");
	  fprintf(rtf," %d, %d,",0,0);
	  fprintf( rtf  , "0x%X , %d , %d,0x%X ,0x%X ,0x%X, 0x%X ,0x%X, 0x%06x, 0x%06x , 0x%06x, \"%s\", %d, %d",0, 0, 0, 0, 0, 0 ,0, 0, 0, 0, 0,"",0,0 );
	  fprintf( rtf , ",\"%s\" }, \n ",EV_NS(reg_array[clone_index].group_reg));
	  }
	}
      reg_counter++;
    }
}

/* *****************************************************************************
   Routine: void reg_diag_info_include( FILE *fp, char *file )
   Purpose: To generate the initial file header info, then sequence through the 
            register database, then attach the footer information.

   ***************************************************************************** */

void reg_diag_info_include( FILE *fp, const char *file )
{
    reg_counter = 1;
   
    fprintf(fp,"%s", EV_NS(def_headD));
    file_header(fp,file);
    cgen_header(fp,file);	
    fprintf( fp, "\n\n\n" );


    fprintf( fp, "struct DiagRegStruct\n");
    fprintf( fp, "{\n" );
    fprintf( fp, "char          symbol[16];\n" );
    fprintf( fp, "char          board[15];\n" );
    fprintf( fp, "uint32_t      base;\n" );
    fprintf( fp, "short         index;\n" );
    fprintf( fp, "short         format;\n" );
    fprintf( fp, "short         max_item; \n" );
    fprintf( fp, "int           reg_per_board;\n" );
    fprintf( fp, "uint32_t      read_mask;\n" );
    fprintf( fp, "uint32_t      write_mask;\n" );
    fprintf( fp, "const char *  info;\n" );
    fprintf( fp, "int           addr_shift;\n");
    fprintf( fp, "int           addr_mask;\n");
    fprintf( fp, "uint32_t      wr_protect_bits;\n" );
    fprintf( fp, "int           board_id;\n");
    fprintf( fp, "int           var_config;\n");
    fprintf( fp, "uint32_t      write_mask_all_digital;\n" );
    fprintf( fp, "uint32_t      read_mask_all_digital;\n" );
    fprintf( fp, "uint32_t      wr_mask_bits_all_digital;\n" );
    fprintf( fp, "int           digital_type;\n");
    fprintf( fp, "uint32_t      read_mask_specific_digital;\n" );
    fprintf( fp, "uint32_t      write_mask_specific_digital;\n" );
    fprintf( fp, "uint32_t      specific_wr_protect_bits;\n" );
    fprintf( fp, "int           digital_specific;\n");
    fprintf( fp, "char          regname[50];\n");
    fprintf( fp, "int           regfpga_min;\n");
    fprintf( fp, "int           regfpga_max;\n");   
    fprintf( fp, "const char *  group_reg;\n");
    fprintf( fp, "};\n\n\n" );
    
    fprintf( fp, "static struct DiagRegStruct DiagInfo[] =\n" );
    fprintf( fp, "{\n" );

    // allocate space for the range cache
    cached_rr_list = new LinkedList<cached_register_ranges>();

    sequencer (cache_register_ranges,fp);	/* Register database info gets generated here */

    fill_in_defined_register_data();

    output_cached_data(diag_print_reg_info_entry,fp );

    fprintf( fp, "};  \n\n\n" );
    fprintf( fp, "const int DiagInfoSize = { (sizeof DiagInfo) / sizeof(DiagInfo[0]) } ;\n" ); /* gens number of regs */
    fclose(fp);

}


// Iterator start function (next is in header file)

const char* sub[] = {
"const DiagRegInfo* DiagRegInfoIterator::startLoop() ",
"                        {p = &diagRegInfo[0]; end = &diagRegInfo[NoRegisters]; return p;}",
};



struct Characteristic {
unsigned maxEntries;
unsigned threshold;
};


static Characteristic characteristics[] = {
                                    {   3,    2}, {   7,    3}, {  13,    7}, { 31,    18}, 
                                    {  61,   36}, { 127,   76}, { 251,  150}, {509,   305},
                                    {1021,  612}, {2039, 1223}, {4093, 2455}, {8191, 4914}
                                    };

struct HashNode {
char name[SymbolNameLng];
int  x;
};


struct HashTableDescriptor {
unsigned  index;
unsigned  noEntries;
unsigned  threshold;
unsigned  maxEntries;
HashNode* table;

  void open() {
    noEntries  = 0; index = 8; maxEntries = characteristics[index].maxEntries; 
    threshold  = characteristics[index].threshold;
    
    table = new HashNode[maxEntries]; memset(table, 0, sizeof(HashNode) * maxEntries);
    }
};


static HashTableDescriptor desc;



/* *****************************************************************************
   Routine: void reg_diag_info_include( FILE *fp, char *file )
   Purpose: To generate the initial file header info, then sequence through the 
            register database, then attach the footer information.

   ***************************************************************************** */

unsigned infoX;
unsigned infoEnumValue;

static void diagRegBody() {
const char* file = "diagRegInfo.cxx";
FILE* fp   = open_output_file(file);
int   i;

  infoEnumValue = 1; infoX = 0; desc.open();
   
  fprintf(fp,"// Register Table for Diagnostics\n");
  cgen_header(fp,file);	
  fprintf(fp, "\n\n\n" );

  fprintf(fp, "#include <%s_diagRegInfo.hxx>\n",tester);
  fprintf(fp, "#include <string.h>\n");
  fprintf(fp, "\n\n");
  
  fprintf(fp, "static const DiagRegInfo diagRegInfo[] = {\n" );

  // allocate space for the range cache
  cached_rr_list = new LinkedList<cached_register_ranges>();

  sequencer(cache_register_ranges, fp); // Register database info gets generated here

  fill_in_defined_register_data();

  output_cached_data(diag_print_reg_body_entry, fp  );


  fprintf(fp, "  };\n\n\n" );

  writeHashTable(fp);

  for (i = 0; i < no_elements(sub); i++) fprintf(fp, "%s\n", sub[i]);

  fclose(fp); mkdiagRegInfo_hxx(infoX);
  }


const char* findTxt[] = {
"static void cpLower(const char* src, char* dst) {",
"char  ch;",
"int   i;",
"",
"  for (i = 0; *src && i < SymbolNameLng - 1; i++) ",
"                 {ch = *src++; if ('A' <= ch && ch <= 'Z') ch += 'a' - 'A'; *dst++ = ch;}",
"  *dst = 0;",
"  }",
"",
"",
"static unsigned hashStr(const char* name) {",
"unsigned h = 0;",
"unsigned k;",
"char     ch;",
"",
"  while ((ch = *name++) != 0) {",
"",
"    h = (h << 4) + ch;",
"",
"    if (h & 0xf0000000) {k = h >> 28; h = (h ^ k) & 0x0fffffff;}",
"    }",
"",
"  return h % maxEntries;",
"  }",
"",
"",
"// Find symbol with name returns true with reference to symbol.",
"",
"boolean findRegInfo(const char* name, const DiagRegInfo*& sym) {",
"unsigned           i;",
"char               nm[SymbolNameLng];",
"const DiagRegInfo* p;",
"",
"  cpLower(name, nm);",
"",
"  for (i = hashStr(nm); (p = hashTable[i]); i = (i + 1) % maxEntries) {",
"",
"    if (!strcasecmp(p->name, name)) {sym = p; return TRUE;}",
"    }",
"",
"  return FALSE;",
"  }",
"",
"",
"// Find register and return register identifier (reg_names) or 0 (FIRST_REG)",
"",
"reg_names findRegId(const char* registerName) {",
"const DiagRegInfo* p;",
"",
"  return findRegInfo(registerName, p) ? p->regId : FIRST_REG;",
"  }"
};


// Write out hash table and find function

static void writeHashTable(FILE* fp) {
HashNode* table = desc.table;
int       i;
int       offset;
HashNode* node;

  fprintf(fp, "static const DiagRegInfo* hashTable[] = {");

  for (i = 0; i < desc.maxEntries; i++) {
    node = &table[i];   
    
    fprintf(fp, "%s", i % 4 ? " " : "\n  ");

    if (*node->name) {
      
      offset = node->x < 10 ? 2 : node->x < 100 ? 1 : 0;

      fprintf(fp, "&diagRegInfo[%i],%*s", node->x, offset, "");
      }
    else fprintf(fp, "0,                ");
    }
  
  fprintf(fp, "%s};\n\n\n", i % 4 ? "\n  " : "");

  fprintf(fp, "enum {maxEntries = %i};\n\n\n", desc.maxEntries);

  for (i = 0; i < no_elements(findTxt); i++) fprintf(fp, "%s\n", findTxt[i]);

  fprintf(fp, "\n\n");
  }



// Copy and update diagRegInfo.hxx file
// Update with number of registers as an enum

static void mkdiagRegInfo_hxx(int noRegisters) {
FILE* lu;
FILE* fp;
char  stg[256];
bool  found = false;

  lu = fopen("diagRegInfo.txt", "r");        
  
  if (!lu) {
    printf("Error - could not open diagRegInfo.txt for reading! Aborting program\n");
    exit(ERROR_EXIT);
    }

  fp = open_output_file("diagRegInfo.hxx");  if (!fp) return;

  while (fgets(stg, sizeof(stg), lu)) {

    if (!found && !strncmp("enum", stg, 4)) 
                 {found = true; fprintf(fp, "enum {NoRegisters = %i};\n", noRegisters);}

    else fputs(stg, fp);
    }

  fclose(lu); fclose(fp);
  }



/* *****************************************************************************
   Routine: void diag_print_reg_body_entry( FILE *rtf )
   Purpose: To print register information into a header file that will drive a 
            database driven register diagnostic.

   ***************************************************************************** */

void diag_print_reg_body_entry(FILE *rtf) {
int   format, max_items, board_items;
char* name;
int   i;
int   offset;


  if (range_count) range_count--;	      /* decrement count to get amount of entries */

  /* get format and max instances of register */

  format    = encodeFormat( reg_array[clone_index].addr_type);
  max_items = get_max_items(reg_array[clone_index].addr_type);

  /* get instances per board */

  board_items = get_board_items(reg_array[clone_index].addr_type);	
  
  for (i = 0; i <= reg_array[clone_index].max_range_count; i++) {        /* if normal then one time through */
    
    if (i == 0) {                                     // Output once, but count all in range
  
      name = reg_array[clone_index].reg_id; insert(name, infoX); infoX++;
  
      offset = SymbolNameLng - strlen(name);
  
      fprintf(rtf, "  {\"%s\",%*s", EV_NS(name), offset, "");
  
      offset = 7 - strlen(EV_NS(board_name));
  
      fprintf(rtf, "\"%4s\",%*s", EV_NS(board_name), offset, "");
  
      fprintf(rtf, "0x%08x, (reg_names) %3d, %4d, %4d, %4d, 0x%08x, 0x%08x, ", 
              reg_array[clone_index].reg_number, infoEnumValue, format, max_items,
              board_items, read_mask, write_mask
              );
  
      extern int diag_board_id;
      extern int diag_variable_config;
  
      fprintf(rtf,"%2d, %6d, ",
              get_shift_count(reg_array[clone_index].addr_type, 
                                                           reg_array[clone_index].board_name),
              get_addr_mask(reg_array[clone_index].addr_type, 
                                                            reg_array[clone_index].board_name)
              );
      
      fprintf(rtf, "0x%08x, %5d, %5d,  0x%08x,   0x%08x,  0x%08x,0x%08x, ", wr_mask_bits, diag_board_id, diag_variable_config,read_mask_all_digital,write_mask_all_digital,wr_mask_bits_all_digital,reg_array[clone_index].digital_type );
  
      fprintf(rtf, "\"%s\",\"%s\" },\n", EV_NS(reg_array[clone_index].group_reg),EV_NS(reg_name));
      }

    infoEnumValue++;                                      // Count for every one in the range
    }
  }



// Encode Format 0 through 2048 as an integer

int encodeFormat(addr_types format) {

  switch(format) {
    case SWF0       :
    case FMT0       : return 0;
    
    case SWF1       :
    case FMT1       : return 1;
    
    case SWF2       :
    case FMT2       : return 2;
    
    case SWF4       :
    case FMT4       : return 4;
    
    case SWF8       :
    case FMT8       : return 8;
    
    case SWF16      :
    case FMT16      : return 16;
    
    case SWF32      :
    case FMT32      : return 32;
    
    case SWF64      :
    case FMT64      : return 64;
    
    case SWF128     :
    case FMT128     : return 128;

    case SWF256     :
    case FMT256     : return 256;
    
    case SWF512     :
    case FMT512     : return 512;
    
    case SWF1024    :
    case FMT1024    : return 1024;

    case SWF2048    :
    case FMT2048    : return 2048;
    
    default         : return -1;
    }
  }


// Writes symbol to file

static void insert(char* sym, int x) {
unsigned i;
unsigned lng = strlen(sym);
char     name[SymbolNameLng];

  if (lng > sizeof(desc.table[0].name)) {
    printf("Error - Register symbol, %s, too long.  Aborting program\n", sym);
    exit(ERROR_EXIT);
    }

  cpLower(sym, name);

  if (findSymbol(name)) printf("Warning -- register %s in hash table multiple times", sym);

  if (desc.noEntries > desc.threshold) expandTable();

  for (i = ::hashStr(name); *desc.table[i].name; i = (i + 1) % desc.maxEntries) ;

  strcpy(desc.table[i].name, name); desc.table[i].x = x; desc.noEntries++;
  }



static bool findSymbol(char* name) {
int i;

  for (i = ::hashStr(name); *desc.table[i].name; i = (i + 1) % desc.maxEntries)
                                     if (!strcasecmp(desc.table[i].name, name)) return true;
  return false;
  }



static void expandTable() {
unsigned  i;
unsigned  midPoint = desc.maxEntries;
HashNode* oldTable = desc.table;
HashNode* table;
HashNode* node;
unsigned  maxEntries;

  desc.index++; desc.noEntries = 0;
  
  desc.maxEntries = maxEntries = characteristics[desc.index].maxEntries; 
  
  desc.threshold  = characteristics[desc.index].threshold; 
  
  desc.table = table = new HashNode[maxEntries]; 
  
  memset(table, 0, sizeof(HashNode) * maxEntries);
  
  for (i = 0; i < midPoint; i++) 
                      {node = &oldTable[i];   if (*node->name) insert(node->name, node->x);}

  delete [] oldTable;
  }

  

static unsigned hashStr(char* name) {
unsigned h = 0;
unsigned k;
char     ch;

  while ((ch = *name++) != 0) {
    
    h = (h << 4) + ch;

    if (h & 0xf0000000) {k = h >> 28; h = (h ^ k) & 0x0fffffff;}
    }

  return h % desc.maxEntries;
  }


