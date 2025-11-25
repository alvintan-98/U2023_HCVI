#ifndef REG_DAT_H
#define REG_DAT_H
/******************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: reg_dat.h

    Created:  Ed McLaughlin,  Date 2-26-89

    Purpose: Global header file for most of RDBU. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	1-19-90 .MED. Added CATCH: data key for control of catch memory.
	4-9-90  .MED. Added MM_PPMU and MM_PER_HEAD address types.
	09-24-91 .jnn. Added FMT256 and corresponding SWF address types.
	08-20-92 .jnn. Added another DS bus for the TPAT1 test board.
        10-31-96 .vas. Added ADDRESS to BOARD keywords (SPR LTXtr08546)
        11-27-96 .vas. Added register name alias DEFINE: keyword (SPR LTXtr08879)
        04-01-97 .vas. Revised get_shift_count() and get_addr_mask() parameters to pass board name
        05-09-97  vas  Revised register data field display in reg_manual format (SPR LTXtr08407)
        06-03-97  vas  Added all-pin-write/all-reg-write mods (SPR LTXtr11584)
        08-27-97  Niro Added new variable in "struct range_struct" to store the Unit values of register.
		       (SPR LTXtr08276)
        02-24-98  vas  Added suppression of reserved register display (SPR LTXtr15461)
        04-28-98  vas  Added Delta MTP support (SPR LTXsj20711)
        05-04-00  vas  Added Bytebus Address (SPR LTXun10959)
        08-28-01  vas  Added duplicate data keyword DUPDATA: (SPR LTXun18091)

   ***************************************************************************** */


#include <LinkedList.hxx>
#include <tr_reg_bit_values.h>
#include <stdio.h>

/*****************************************************************************/
/* Defines for the tester address.                                           */
/*****************************************************************************/
#define TPA_LTX_BUS 0xd8000000
#define TPA_TRILLIUM_BUS 0xd0000000
#define TPA_BUS_MASK 0xF8000000
#define TESTER_BUS_ID_MASK 0x3c
#define LTX_BUS_MASK 0x34
#define ABSOLUTE_ADDR_MASK 0xFFFF0000
#define DS_TPA_BUS 0xd1000000
#define DS_ANALOG_BUS 0xd8000000
#define DS_DIGITAL_BUS 0xd0000000
#define DS_POWER_BUS 0x02000000
#define DS_PSEUDO_ADDR 0xd2000000
#define DS_TEST_BUS 0x04000000
#define FUSION_DIGITAL 0xE0000000
#define HF_PSEUDO_ADDR 0xd4000000

/*****************************************************************************/


#define  MAX_NAME_SIZE  43
#define  BOARD_NAME_SIZE 15
#define  CRATE_NAME_SIZE 10
#define  TESTER_NAME_SIZE 10
#define  MAX_REG_NAME_SIZE  43
#define  LINE_SIZE      1024
#define  LARG_BUFF      255
#define  MED_BUFF 80		/* medium sized buffer size */
#define  SMALL_BUFF 20		/* small sized buffer size */
#undef   YES
#define  YES            1
#undef   NO
#define  NO             0
#define  REG_ID_SIZE    15
#define  MAX_ALIAS 10           /* maximum amount of alias registers */
#define MAX_GRAP_FILE 10	/* amount of graphic files at one time */
#define NORMAL_EXIT 0		/* passing process exit */
#define FAILING_EXIT 1		/* normal error level */
#define ERROR_EXIT 2		/* catastrophic error level */
#define PSEUDO_ADDR 0xFFF00000	/* pseudo address upper word */
#define MAX_REG_NUM 4096        /* maximum number of registers defined in the system */


#define BEGINING_LINE    1	/* start of text on the page */
#define MAX_PAGE_SIZE   64	/* size of a page */
#define STD_REG_SIZE    13      /* standard reg address box size */
#define NEAR_END         5      /* margin near end of page */

#define MAX_RANGES	100
#define FULL_BUS_SIZE   32
#define HALF_BUS        FULL_BUS_SIZE/2
#define CHARS_PER_ROW    3
#define MAX_WIDTH_SIZE 100
#define PAGE_WIDTH      93      /* width of page */
#define NUM_ALT_REG_NAMES 8

struct dig_struct {
  EVr_digital_types digital_enum;
  char digital_type[TESTER_NAME_SIZE];
  char name_reg[25];
};

extern dig_struct dig_search[15];

typedef enum {					/* postscript character format controls */
  C_RETURN,		/* carriage return */
  PARTIAL,		/* switch to bold */
  COMPLETE,		/* switch to normal with carriage return */
  FILLER,		/* filler switch */
  FORM_FEED,		/* form feed switch */
  FONT_NORM,		/* normal font switch */
  FONT_BOLD,		/* bold font switch */
  FONT_ITALIC,		/* italic font switch */
  FILL_BLACK,		/* fill with black switch */
  FILL_GREY,		/* fill with grey switch */
  FILL_WHITE,		/* fill with white switch */
  FILL_SLASH,		/* fill with slash pattern switch */
  FILL_NONE,		/* fill with nothing switch */
  LINE_ONE,		/* single width line switch */
  LINE_TWO,		/* double width line switch */
  LINE_THREE,		/* triple width line switch */
  LINE_FOUR,		/* quad width line switch */
  PS_CLEAR,		/* clear all switch */
  FONT_BOLDIT  		/* bold - italic font switch */
} ps_line_codes;

typedef enum {			/* data keyword lookup */
  DK_CONTROL,
  DK_LSB,
  DK_EXCEPT,
  DK_2SCOMP,
  DK_RANGE,
  DK_SECURE,
  DK_DATA,
  DK_RESET,
  DK_CATCH,
  DK_DUPDATA,
  DK_SPECIFIC,
  DK_LAST 			/* this one must always be the last key */
} data_key_enum;

typedef enum {
  CN_NORMAL,			/* normal processes */
  CN_COPY_DB,			/* copy database process */
  CN_INCLUDE_GEN,		/* include generation process */
  CN_SELF_TEST, 			/* self test process */
  CN_ALL_TESTERS
} control_process;


// Address or Format type -- Note:  formatSortOrder table is indexed by these values, if
//                                  additions to this enum type are made, please modify 
//                                  table.

typedef enum {
				/* NGM address types */
  ONE_OF,			/* one per TPA */
  NGM_PIN,
  NGM_PMU,
  NGM_DPS,
  NGM_SLOT,
				/* Micromaster address types */
  MM_PIN,                       /* FMT1 */
  FMT1 = MM_PIN,
  MM_DPS,
  MM_PMU,
  MM_PPMU,
  MM_PER_HEAD,
  FMT2,
  FMT4,
  FMT8,
  FMT16,
  FMT32,
  FMT64,
  FMT0,
  LTX_BUS,
  FMT128,
  FMT256,
  FMT512,
  FMT1024,
  FMT2048,
  FMTA32,
  TPA, 
  SWF1,
  SWF2,
  SWF4,
  SWF8,
  SWF16,
  SWF32,
  SWF64,
  SWF0,
  SWF128,
  SWF256,
  SWF512,
  SWF1024,
  SWF2048,
  SWFA32,
  SWT,
  REG_DEF
 } addr_types;

struct data_key_struct {	/* data keyword lookup table */
  data_key_enum key_count;
  const char *key_code;
};

struct range_struct {
  double lsb;                   /* actual LSB value adjusted to D0 */
  double offset;                        /* base offset */
  double limit_lo;                      /* lower specification limit */
  double limit_hi;                      /* upper specification limit */
  double half_lsb;                      /* half lsb multiplier value */
  unsigned32 mask;                             /* mask word */
  unsigned32 flt_mask;                  /* bits used */
  char name[SMALL_BUFF];                /* lookup table keyword */
  char pc_name[MED_BUFF];               /* parameter checking routine */
  char dc_name[MED_BUFF];               /* dynamic config routine */
  /* 082797, Niro : Added new variable to store the Unit values of each register. */
  char unit_code[SMALL_BUFF];           /* unit code of the register */
};

struct mask_struct {
   char reg_name[MAX_REG_NAME_SIZE];
   int reg_fpga_min;
   int reg_fpga_max;
   unsigned int read_mask;
   unsigned int write_mask;
   signed int read_mask_board_digital;
   signed int write_mask_board_digital;
   signed int board_wr_bits_mask;
   int digital_type;
};

struct tx
{
    struct tx *next;
    struct tx *back;
    short size;
    char text[1];
};


struct tc {
struct tx *first;
struct tx *now;
struct tx *last;
struct tx *temp;
struct tx *stop;
short  n_items;
short  n_done;
short  n_count;
short  n_avals;

  void display(FILE* lu);

  int   size_text() {now = first; return n_items;}
  char* next_text();
  };

extern struct range_struct ranges[];
extern struct mask_struct  mask_reg[];

extern const char *DEF_LAST_REG;
extern const char *DEF_FIRST_REG;

extern struct data_key_struct data_codes[];

extern int line_num;			/* line number on output file */
extern int page_num;			/* page number on output file */
extern struct tc * addr_text;			/* HEAP pointer to address text */
extern struct tc * data_text;			/* HEAP pointer to data text */
extern struct tc * note_text;			/* HEAP pointer to reg note text */
extern struct tc * hist_text;			/* HEAP pointer to history text */
extern struct tc * board_note_text;		/* HEAP pointer to board note text */

extern int post_script_flag;		/* enable postscript file output flag */
extern int file_open;			/* variable to notify centering routines if printing to file */
extern int full_manual;		/* variable to notify page # display about single board files */
extern int secure_reg;			/* register security flag */
extern int do_graph;			/* graphics include flag */
extern int sys_bus_type;       		/* 0 for NGM bus, 1 for MicroMaster bus, 3 for Digital_DS, 
                                           2 for Analog_DS, 4 for Power_DS, 5 for TPA_DS */
extern char r_w_b;

extern char  grap_file_name[MAX_GRAP_FILE][MAX_REG_NAME_SIZE];
extern char  board_name[BOARD_NAME_SIZE];
extern char  reg_file[50];    /* selected register data file name */
extern char  pad[80];		/* display pad for centering */

extern char  line[LINE_SIZE];
extern unsigned char system_board;		/* system board vrs. test board */

extern FILE  *device;
extern char *db_path;  

extern unsigned int base_address;        /* board base address */

extern int   noMemoryReg;                 // Simple list of memory address registers
extern char* memoryReg[10];               // associated with this data register.

extern int   noAltDataReg;                // Simple list of alternative data registers
extern char* altDataReg[10];              // associated with this data register.

extern int   autoIncrement;               // autoincrement value if not zero
extern int   increment;

extern int compact_flag;

extern char reg_name[MAX_REG_NAME_SIZE];
extern char rev_date[REG_ID_SIZE];        /* register revision date */
extern int  size_addr_bus; 		  /* the width, in bits, of the address bus (Address 
                                             box size) */
extern int  size_data_bus; 		  /* the width, in bits, of the data bus. (Data 
                                             box size) */
extern char data_title[LINE_SIZE];        /* title for data box */
extern int  pad_offset;
extern int  ff_flag;

extern char dupReg[REG_ID_SIZE];          // Fields are the duplicate of this register

extern boolean show_bitcl;                /* TRUE = register bit field clear data 
                                             report command */
extern boolean bitclear;                  /* BITCLEAR keyword is set for this board */
extern FILE*   rp;
extern char current_tester[TESTER_NAME_SIZE];

extern void cache_register_ranges(FILE *);
extern void output_cached_data( void (*routine)(FILE *), FILE * );
extern void fill_in_defined_register_data();
extern const char *tester;


/* Register data area */

struct alias_struct
{
  	  char tester[TESTER_NAME_SIZE];	/* tester this board is defined for */
  	  char  board_name[BOARD_NAME_SIZE];	/* name of board as in boards.dat */
  	  char  reg_id[REG_ID_SIZE];		/* name of register */
  	  int   reg_number;			/* encoded base address of register */
  	  unsigned int  bd_base_add;		/* board base address */
  	  int   offset;		        	/* reg offset from base address of board */
  	  int   size;			        /* memory/register size (bytes) */
  	  addr_types addr_type;			/* type of address PIN, DPS, PMU, REP */
  	  char  addr_field[8];			/* string to store type into */
  	  int   slots_per_tpa;			/* amount of registers per TPA */
  	  char  reg_format[16];
  	  boolean reg_def;                      /* register #define'd flag */
  	  boolean reserved;                     /* register address reserved flag */
  	  int max_range_count;			/* count of ranges across all testers */
          int max_mask_count;
          int digital_type;                     /* contains the digital type infomations */
          char group_reg[REG_ID_SIZE];		/* name of group register */
          boolean duplicate_reg;               /* register #define as duplicate of parent register*/
          char dup_reg_id[REG_ID_SIZE];		/* name of duplicate register */
          char hwp_def[32];			/* name of exceptioned HWP register default */
};

// This contains the info saved in reg_test.h for DEFINE: register usage
struct saved_reg_struct
{
  char  reg_id[REG_ID_SIZE];		/* name of register */
  int   reg_number;			/* encoded base address of register */
  int   enum_value;                     /* contains the reg enum - generated when printing reg_test.h */
  int   max_items;       	        
  int   board_items;       	        
  int   read_mask;       	        
  int   write_mask;       	        
  char  board_name[BOARD_NAME_SIZE];
  char  reg_name[MAX_REG_NAME_SIZE];
};


extern struct alias_struct reg_array[MAX_ALIAS]; 	/* data for clones in array */
extern int clone_index;				/* index into reg_array */
extern int clone_count;				/* count of times board is cloned */
extern int clone_board;				/* clone flag */

struct define_reg_struct
{
  char  board_name[BOARD_NAME_SIZE];	/* name of board as in boards.dat */
  char  base_reg[REG_ID_SIZE];		/* name of register that this is an alias */
  char  tester[TESTER_NAME_SIZE];
  boolean board_def;                    /* board for base register flag */
};

extern struct define_reg_struct def_reg_array[MAX_ALIAS]; /* data for redefined register names */

class dir_entry 
{
  public:
    
    char board[BOARD_NAME_SIZE];		/* board name (board_name) */
    char symbol[REG_ID_SIZE];		        /* register name (reg_id) */
    char crate[CRATE_NAME_SIZE];		/* crate name (board.crate) */
    char title[MAX_NAME_SIZE];  		/* title (reg_name) */
    unsigned int  base_add;		        /* register address  (reg_number) */
    char eng_init[4];			        /* engineer initial (eng_init) */
    char dup_flag;			        /* duplicate flag 0:no; 1:duplicate. */
    addr_types pin_type;			/* address type "PIN","PMU", "DPS","SLOT" 
                                                   to be YES*/
    int        fmtSortKey;                      // Format Sort Key
    char addr_field[8];
    unsigned int read_mask;
    unsigned int write_mask;
    signed int read_mask_all_digital;
    signed int write_mask_all_digital;
    unsigned char select;
    unsigned char system_board;		        /* system board vrs. test board */
    int per_tpa;				/* amount of slots per TPA */
    int page_num;				/* page number of display */
    int secure_reg;			        /* is this a secure register */
    char disp_comm[7];			        /* display command characters */
    int file_position;			        /* begining of register in file */
    char board_title[80];			/* board description */
    int bd_sys_bus_type;                        /* type of data bus this board uses. */
    unsigned int bd_base_add;		        /* board base address */
    int offset;		        	        /* reg offset from base address of board */
    int size;			                /* memory/register size (bytes) */
    char rd_wr;                                 /* indicator of read/write or both */
    int all_reg_wr;                             /* indicator of 'all-reg-write' register */
    char format[16];                            
    boolean reg_def;                            /* register #define'd flag */
    char base_reg[REG_ID_SIZE];		        /* name of register for which this is an 
                                                   alias */
    char board_name[BOARD_NAME_SIZE];           /* name of board for above register */
    boolean display_def;                        /* display alias register data flag */
    boolean reserved;                           /* reserved register address flag */
    char bb_reg_name[REG_ID_SIZE];	        /* name of Bytebus register */
    int bytebus_addr;		                /* Bytebus address */
    boolean bba_reg_def;                        /* Bytebus reg defined flag */
    char  rev_date[REG_ID_SIZE];		/* register revision date */
    int digital_type;
    int duplicate_reg;
    char dup_reg_id[REG_ID_SIZE];		/* name of duplicate register */
    char group_reg[REG_ID_SIZE];		/* name of group  register */
    char reg_note[LARG_BUFF];
    char hw_exception_char;                     /* To store the exception information of register*/

    dir_entry * next;
    dir_entry * back;


  void  display(FILE* lu);
  char* getFormat();

  boolean getBaseAddress(unsigned& baseAddress);

private:

  void  dspHeading(FILE* lu);
  int   dspRegisterName(FILE* lu);
  void  getAddress(char* field);
  char* getFormat_A(const char* type);
  char* getFormat_B(const char* type);
  
  void dspTextList(struct tc* pnt);
  };


class llcbde
{
  public:
    
    dir_entry * first;
    dir_entry * last;
    dir_entry * current;
    int used;
};

extern llcbde * reg_dir;
extern llcbde * reg_cache;
extern dir_entry a_reg;
extern dir_entry * my_entry;

/*	Board data area		*/

extern int  n_boards;			/* number of board entries in the board list */

class board_data		/* structure of a board entry */
{
  public:

    char tester[TESTER_NAME_SIZE];
    char name[BOARD_NAME_SIZE];
    char crate[CRATE_NAME_SIZE];
    char eng[3];
    char description[80];
    int  reg_count;
    int  reg_found;
    int  name_found;
    int  addr_found;
    int  data_found;
    int  note_found;
    int  data_stored;
    int digital_type;
    unsigned char select;
    unsigned char system_board;
    board_data * next;
    board_data * back;
}; 

class llcbbd
{
  public:

    board_data * first;
    board_data * last;
    board_data * current;
    int used;
};

class cntl_data
{
	public:

	char tester[TESTER_NAME_SIZE];
};
struct global_read_struct
{
       char reg_name[MAX_REG_NAME_SIZE];
       char func_name[MAX_NAME_SIZE];
       char global_reg[NUM_ALT_REG_NAMES][REG_ID_SIZE];
       char  tester[TESTER_NAME_SIZE];
};
extern global_read_struct global_read[MAX_REG_NUM]; 
extern int global_index;

// keep track of registers with multiple ranges across multiple boards for register_names.h
class cached_register_ranges
{
	public:

  	char reg_id[REG_ID_SIZE];
	char board_name[BOARD_NAME_SIZE];
	char reg_name[MAX_REG_NAME_SIZE];
	char param_name[25];
  	int  range_count;
        int  mask_count;
	int use_cal;
	int dynamic_config_ex;
	int special_limits;
	int special_callback;
	int special_callback_1;
	int use_catch;
	int catch_mul;
	int twos_complement;
	int rw_flag;
	//int all_reg_write;
	unsigned int read_mask;
	unsigned int write_mask;
	unsigned32 wr_mask_bits;
	unsigned32 msb_bit_value;
	unsigned32 flt_mask;
	signed int read_mask_all_digital;
	signed int write_mask_all_digital;
  	int digital_type;
	signed int wr_mask_bits_all_digital;
	int secure_reg;
	int duplicate_reg;
	char dup_reg_id[REG_ID_SIZE];	
	int sys_bus_type;
	char sim_char;
	char hw_ex_char;
	char group_reg[REG_ID_SIZE];
        int  board_type;
	struct alias_struct reg_data;
  	struct range_struct range_data[MAX_RANGES];
  	struct mask_struct data_mask[MAX_RANGES];
	struct define_reg_struct def_reg;
};

extern board_data board;			/* area for making initial entries for list */
extern llcbbd * boards;	 /* thread to the linked list of board entries */
extern board_data * a_board;	/* working pointer to an entry in the list */

extern LinkedList<cached_register_ranges> *cached_rr_list;
extern LinkedList<cntl_data> *rdbu_cntl;
/* ========================================================================== */


EXTERN_CXX_FUNCTION( int include, ());
EXTERN_CXX_FUNCTION( int stage1_include, ());
EXTERN_CXX_FUNCTION( int gen_common_reg_file, ());
EXTERN_CXX_FUNCTION( void print_reg_global, ());
EXTERN_CXX_FUNCTION( int testreg, ());
EXTERN_CXX_FUNCTION( void cgen_header, ( FILE *of, const char *file));
EXTERN_CXX_FUNCTION( void file_header, ( FILE *of, const char *file ));
EXTERN_CXX_FUNCTION( int get_catch_divide, ( int add_type ));
EXTERN_CXX_FUNCTION( void set_proc_mode, ( control_process the_mode ));
EXTERN_CXX_FUNCTION( int get_proc_mode, ());
EXTERN_CXX_FUNCTION( FILE *open_output_file, (const char *file ));
EXTERN_CXX_FUNCTION( void sequencer , ( void (*routine)(FILE *), FILE *file_ptr ));
EXTERN_CXX_FUNCTION( void clear_enum, ());
EXTERN_CXX_FUNCTION( int dump_enums, ( FILE *of ));
EXTERN_CXX_FUNCTION( int clear_excepts, ());
EXTERN_CXX_FUNCTION( void reg_info_include, ( FILE *fp, const char *file ));
EXTERN_CXX_FUNCTION( void process_data_keys, ( int include_entry ));
EXTERN_CXX_FUNCTION( int enum_used, ( char *elem_name ));
EXTERN_CXX_FUNCTION( int find_enum, ( char *elem_name ));

EXTERN_CXX_FUNCTION( int load_board, ( char *brd_name, control_process control_comm));
EXTERN_CXX_FUNCTION( void load_boards, ( control_process control_comm));
EXTERN_CXX_FUNCTION( int load_register, ( control_process proc_control ));

EXTERN_CXX_FUNCTION( void * ll_init, ());
EXTERN_CXX_FUNCTION( dir_entry * ll_getcp, ( llcbde * p ));
EXTERN_CXX_FUNCTION( void ll_setcp, ( llcbde * p, dir_entry * ncp));
EXTERN_CXX_FUNCTION( void ll_data, ( llcbde * p, dir_entry * t));
EXTERN_CXX_FUNCTION( dir_entry * ll_top, ( llcbde * p ));
EXTERN_CXX_FUNCTION( dir_entry * ll_bot, ( llcbde * p ));
EXTERN_CXX_FUNCTION( int ll_size, ( llcbde * p ));
EXTERN_CXX_FUNCTION( dir_entry * ll_next, ( llcbde * p ));
EXTERN_CXX_FUNCTION( void ll_sort, ( llcbde * p , int os, int n, int st));

EXTERN_CXX_FUNCTION( board_data * ll_getcp, ( llcbbd * p ));
EXTERN_CXX_FUNCTION( void ll_setcp, ( llcbbd * p, board_data * ncp));
EXTERN_CXX_FUNCTION( void ll_data, ( llcbbd * p, board_data * t));
EXTERN_CXX_FUNCTION( board_data * ll_top, ( llcbbd * p ));
EXTERN_CXX_FUNCTION( board_data * ll_bot, ( llcbbd * p ));
EXTERN_CXX_FUNCTION( int ll_size, ( llcbbd * p ));
EXTERN_CXX_FUNCTION( board_data * ll_next, ( llcbbd * p ));
EXTERN_CXX_FUNCTION( void ll_sort, ( llcbbd * p , int os, int n, int st));

EXTERN_CXX_FUNCTION( int size_left, (struct tc *txc));
EXTERN_CXX_FUNCTION( void setup_post_char, (ps_line_codes mode));
EXTERN_CXX_FUNCTION( int size_text, (struct tc *txc));
EXTERN_CXX_FUNCTION( void draw_box, (FILE * device, int width, struct tc * pnt, char fill_c, char DA_flag));
EXTERN_CXX_FUNCTION( char text_toupper,(char theChar));
EXTERN_CXX_FUNCTION( char text_tolower,(char theChar));
EXTERN_CXX_FUNCTION( char *str_cmp, (char * str1, char * str2));
EXTERN_CXX_FUNCTION( int load_line, (FILE *));

EXTERN_CXX_FUNCTION( int command_used , ( const char *theFile, const char *command_name));
EXTERN_CXX_FUNCTION( int cover_sheet , ( const char *file_name ));
EXTERN_CXX_FUNCTION( void page_header , ( int cover ));

EXTERN_CXX_FUNCTION( void hold_text, (struct tc * txc));
EXTERN_CXX_FUNCTION( char *next_text, (struct tc * txc));
EXTERN_CXX_FUNCTION( void free_text, (struct tc * txc));
EXTERN_CXX_FUNCTION( void init_text, (struct tc ** txc));
EXTERN_CXX_FUNCTION( void save_text, (struct tc * txc, char * data));
EXTERN_CXX_FUNCTION( void free_register, ());
EXTERN_CXX_FUNCTION( void free_board_note, ());
EXTERN_CXX_FUNCTION( int map, ());
EXTERN_CXX_FUNCTION( void str_toupper, ( char *theChar));
EXTERN_CXX_FUNCTION( void str_tolower, ( char *theChar));
EXTERN_CXX_FUNCTION( void copy_file_over, (const char *the_file));
EXTERN_CXX_FUNCTION( void sel_a_board, (const char *bd_name));
EXTERN_CXX_FUNCTION( void deselect_all_boards, ());
EXTERN_CXX_FUNCTION( void select_all_boards, ());
EXTERN_CXX_FUNCTION( void display_board_note, ());
EXTERN_CXX_FUNCTION( void post_top_page , (int page_number));
EXTERN_CXX_FUNCTION( void set_database_path, (char *from_path,char *to_path));
EXTERN_CXX_FUNCTION( int init_ps_font, (int lib_file));
EXTERN_CXX_FUNCTION( void post_script_close , (int page_number));
EXTERN_CXX_FUNCTION( void ps_scale, (double factor));
EXTERN_CXX_FUNCTION( void calc_cntl_line, (int start, int top));
EXTERN_CXX_FUNCTION( void calc_vert_line, (int start, int length, int width));
EXTERN_CXX_FUNCTION( void calc_horiz_line, (int start, int length, int width));
EXTERN_CXX_FUNCTION( void calc_ps_rect, (int bus_width, int start, int fill));
EXTERN_CXX_FUNCTION( void calc_ps_lsb, (int start, int bus_width));
EXTERN_CXX_FUNCTION( void calc_address_lines, (int bus_width, int line_pos[4]));
EXTERN_CXX_FUNCTION( void calc_hash_lines, (int bus_width));
EXTERN_CXX_FUNCTION( int graphics_include, ());
EXTERN_CXX_FUNCTION( int get_post_line, ());
EXTERN_CXX_FUNCTION( void init_register, ());
EXTERN_CXX_FUNCTION( void post_script_open, ());
EXTERN_CXX_FUNCTION( int post_script, ());
EXTERN_CXX_FUNCTION( void terminate_line, (int line_code, int vector, int font));
EXTERN_CXX_FUNCTION( void terminate_line, (int line_code, int vector));
EXTERN_CXX_FUNCTION( void terminate_line, (int line_code));
EXTERN_CXX_FUNCTION( void display_register, (FILE * device, char *display_code));
EXTERN_CXX_FUNCTION( void error, ());
EXTERN_CXX_FUNCTION( int set_margin, ());
EXTERN_CXX_FUNCTION( char *time_str, ());
EXTERN_CXX_FUNCTION( void time_prt, ());

EXTERN_CXX_FUNCTION( int screen_file, ( const char *device_filename ));
EXTERN_CXX_FUNCTION( int get_map_flag, ( int add_type ));
EXTERN_CXX_FUNCTION( const char * get_format, ( int value));
EXTERN_CXX_FUNCTION( int get_max_items , ( int token ));
EXTERN_CXX_FUNCTION( int encodeFormat, (addr_types format));
EXTERN_CXX_FUNCTION( int get_shift_count, ( int add_type, char * bd_name ));
EXTERN_CXX_FUNCTION( int get_addr_mask, ( int add_type, char * bd_name ));
EXTERN_CXX_FUNCTION( void apply, ( int (*fun)(...), const char *fn));
EXTERN_CXX_FUNCTION( void bapply, ( int (*fun)(...), char *fn,control_process proc_control));
EXTERN_CXX_FUNCTION( void desel_all_boards, ());
EXTERN_CXX_FUNCTION( void sel_all_boards, ());
EXTERN_CXX_FUNCTION( void sel_sys_boards, ());
EXTERN_CXX_FUNCTION( void sel_bay_boards, ());
EXTERN_CXX_FUNCTION( int command_used , ( const char *theFile, const char *command_name));
EXTERN_CXX_FUNCTION( int cover_sheet , (const char *file_name ));

EXTERN_CXX_FUNCTION( void format, (char * sel_fmt));
EXTERN_CXX_FUNCTION( void display_bit_clear, (char *reg_filename));
EXTERN_CXX_FUNCTION( void display_reset, (FILE * device));

int  load_directory();
void list_address(FILE * device, struct tc * pnt);
int  get_data_size();
void list_data(FILE * device, struct tc * pnt);
int  twos_root(int value);
unsigned int getBaseAddr(dir_entry* p);


//#define no_elements(a) (sizeof(a)/sizeof(a[0]))

/* ========================================================================== */
#endif
