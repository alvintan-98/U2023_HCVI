/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: load_reg.c

    Created:  Ed McLaughlin,  Date 1-26-89

    Purpose:  
    Purpose: To get register data from register file and load them into
             data link.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	1-19-90 .MED. Fixed lint errors and cleaned up code.
	1-25-90 .MED. Added MM_DPS and MM_VI codes to addr_type.
	4-9-90  .MED. Added MM_PPMU and MM_PER_HEAD codes to addr_type.
	09-19-91 .JNN. Added 5 bus types for the Delta Series Systems (Analog_DS, Digital_DS & Power_DS, TPA_DS).
        08-04-92 .JNN. Fixed problem with DS FMT1's address not being properly calculated.
	08-20-92 .JNN. Added another DS bus for the TPAT1 test board. (TPA_Test_DS)
        02-23-93 .JNN. Added DS bus (format,instance) to address conversion for alias register descriptions.
        11-06-96 .vas. Added ADDRESS to BOARD keywords (SPR LTXtr08546)
        11-15-96 .vas. Revised FMTA32 to handle hex and decimal input for offset and size
        11-27-96  vas  Added register name alias DEFINE: keyword (SPR LTXtr08879)
        12-11-96  vas  Corrected default reg data size for FMTA32 registers (SPR LTXtr08407)
        05-06-97 .vas. Revised register data field display in reg_manual format (SPR LTXtr08407)
        02-24-98  vas  Added suppression of reserved register display (SPR LTXtr15461)
        04-28-98  vas  Added Delta MTP support (SPR LTXsj20711)
        05-05-00  vas  Added Bytebus Address (SPR LTXun10959)
        08-22-00  vas  Corrected missing FMT512/FMT1024/FMT2048 (SPR LTXun09607)
        08-30-01  vas  Added duplicate data keyword DUPDATA: (SPR LTXun18091)
        09-20-01  vas  Corrected pseudo data keyword DUPDATA: (SPR LTXun18091)
        01-30-02  vas  Corrected missing EXCEPTION: data (SPR LTXun19853)

   ***************************************************************************** */
#ifndef LINUX
#include <stdlib.h>
#endif

#include <ctype.h>
#include <stdio.h> 
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <reg_dat.h>
#include <dcvStd.hxx>

#define MM_DPS_CODE 0x2000
#define MM_PMU_CODE 0x3000
#define MM_PPMU_CODE 0x5000
#define MM_HD_CODE 0x7000
#define MAX_DIGITAL 32 

/* ***************************************************************************** */
/* File wide Globals */
/* ***************************************************************************** */

static int blank_line_flag;     /* 0: skip blank line, 1: keep blank line */
static int reg_count;
static int reg_found;
static int name_found;
static int addr_found;
static int data_found;
static int note_found;
static int board_note_flag;			/* the keyword "NOTE:" in load board area */
static int last_line_position;			/* file position variable */
static int last_dupline_position;		/* duplicate register data file position variable */

extern int dp_flag;
extern int ff_flag;
extern int f_position;
extern int line_no;
extern boolean global_read_reg;

extern boolean bitclear;

char bba_reg_name[REG_ID_SIZE];      // Bytebus register name
extern boolean bba_reg_def;
extern int bytebus_addr;
extern char data_dir[];

char data_title[LINE_SIZE];             /* title for data box */

char  rev_date[REG_ID_SIZE];		/* register revision date */
char  *data_file_name=NULL;

char  dupReg[REG_ID_SIZE];                  // Fields are a duplicate of this register

FILE  *rp;         /* Register data file pointer */
FILE  *drp;        /* Duplicate register data file pointer */

int diag_board_id;
int diag_variable_config;
extern char disp_command[];

/* Register data file control codes */

typedef enum {
  RG_REG,
  RG_NAME,
  RG_ADDR,
  RG_DATA,
  RG_NOTE,
  RG_HIST,
  RG_EOF,
  RG_FFON,
  RG_FFOFF,
  RG_DPON,
  RG_DPOFF,
  RG_ALIAS,
  RG_BUS,
  RG_GRAPHICS,
  RG_BOARDID,
  RG_VARCON,
  RG_DEFINE,
  RG_BBA,
  RG_DUPDATA,
  RG_Memory,
  RG_AltDataReg,
  RG_Increment,
  RG_AutoInc,
  RG_DIGITAL,
  RG_CHGRPREG,
  RG_GLOBALREAD,
  RG_LAST		/* must always be last element */
} reg_enums;

typedef enum {
  BD_BUS,
  BD_BOARD,
  BD_EOF,
  BD_REG,
  BD_NOTE,
  BD_REGCOUNT,
  BD_PER_TPA,
  BD_INHERIT,
  BD_GRAPHICS,
  BD_BUSTYPE,
  BD_NO_INCLUDE,
  BD_NO_DISPLAY,
  BD_ADDRESS,
  BD_DEFINE,
  BD_BITCLEAR,
  BD_DIGITAL,
  BD_HWPDEF,
  BD_LAST		/* must always be last element */
} board_enums;

typedef enum {
  NONE_ACTIVE,
  REG_ACTIVE,
  ADDR_ACTIVE,
  DATA_ACTIVE,
  DUPDATA_ACTIVE,
  NOTE_ACTIVE,
  HIST_ACTIVE
} key_word_enum;

struct rg_struct {
  reg_enums key_enum;
  const char *key_code;
};

struct bd_struct {
  board_enums key_enum;
  const char *key_code;
};

struct at_struct {
  addr_types key_enum;
  const char *key_code;
};

// struct dig_struct {
//   EVr_digital_types digital_enum;
//   char digital_type[TESTER_NAME_SIZE];
// };

dig_struct dig_search[15] =
{
  { EVr_DIGITAL_VX250,	 "VX250","PECHF" },
  { EVr_DIGITAL_VX500,	 "VX500","PECHF" },
  { EVr_DIGITAL_VX4,	 "VX4",  "PECVX" },
  { EVr_DIGITAL_VX5,	 "VX5",  "PECVX" },
  { EVr_DIGITAL_FX1,	 "FX1",  "PECFX" },
  { EVr_DIGITAL_HV,	 "HV",   "PECHV"},
  { EVr_DIGITAL_HS,	 "HS",   "PECHS" },
  { EVr_DIGITAL_HD,	 "HD",   "PECHD" },
  { EVr_DIGITAL_TR,	 "TR",   "TMRESPIN" },     // for TMBD_RESPIN register
  { EVr_DIGITAL_TMBDSYN, "TMBD", "TMBDSYNC" },
  { EVr_DIGITAL_ALL,     "ALL",  "ALLDIGITAL" }
};




/* ***************************************************************************** */
/* c-structs for lookup tables */
/* ***************************************************************************** */

rg_struct reg_codes[] = 
{
    { RG_REG,		"REG:" },
    { RG_NAME,		"NAME" },
    { RG_ADDR,		"ADDR" },
    { RG_DATA,		"DATA" },
    { RG_NOTE,		"NOTE" },
    { RG_HIST,		"HIST" },
    { RG_EOF,		"EOF:" },
    { RG_FFON,		"FFON" },
    { RG_FFOFF,	        "FFOF" },
    { RG_DPON,		"DPON" },
    { RG_DPOFF,         "DPOF" },
    { RG_ALIAS,         "ALIA" },
    { RG_BUS,		"BUS:" },
    { RG_GRAPHICS,	"GRAP" },
    { RG_BOARDID,       "BDID" },
    { RG_VARCON ,       "VCON" },
    { RG_DEFINE ,       "DEFI" },
    { RG_BBA ,          "BBA:" },
    { RG_DUPDATA,       "DUPD" },
    { RG_Memory,        "MEMO" },
    { RG_AltDataReg,    "ALTD" },
    { RG_Increment,     "INCR" },
    { RG_AutoInc,       "AUTO" },
    { RG_DIGITAL,       "DIGI" },
    { RG_CHGRPREG  ,    "CHGR" },
    { RG_GLOBALREAD,    "GLOB" },
    { RG_LAST,		"GEEK" }
};

bd_struct board_codes[] =
{
    { BD_BUS,		"BUS:" },
    { BD_BOARD,	        "BOAR" },
    { BD_EOF,		"EOF:" },
    { BD_REG,		"REG:" },
    { BD_NOTE,		"NOTE" },
    { BD_REGCOUNT,	"REGC" },
    { BD_PER_TPA,	"PERT" },
    { BD_INHERIT,	"INHE" },
    { BD_GRAPHICS,	"GRAP" },
    { BD_BUSTYPE,	"BUST" },
    { BD_NO_INCLUDE,	"NOIN" },
    { BD_NO_DISPLAY,	"NODI" },
    { BD_ADDRESS,   	"ADDR" },
    { BD_DEFINE ,       "DEFI" },
    { BD_BITCLEAR ,     "BITC" },
    { BD_DIGITAL ,      "DIGI" },
    { BD_HWPDEF ,       "HWPD" },
    { BD_LAST,		"GEEK" }
};

at_struct type_codes[] =
{
  { NGM_PIN,		"PIN" },
  { NGM_PMU,		"PMU" },
  { NGM_DPS,		"DPS" },
  { NGM_SLOT,		"REP" },
  { MM_PIN,		"OTL" }
};


// Local Functions

static void processMemoryReg(char* ln);
static void processAltDataReg(char* ln);
static void processIncrement(char* ln);
static void processAutoIncrement(char* ln);
static void processGlobalReg(char *ln,char *tester);


void copy_count();


/* *****************************************************************************
   Routine: load_line
   Purpose: To load next line from database file.
    1) skip all comment line
    2) skip blank line
    3) return data in "line[]" buffer

  return NULL (0), when  meet end of file or error.
  return 1, normal.
   ***************************************************************************** */

int load_line(FILE * fd)
{
   char buf_line[100];   memset( buf_line, 0, sizeof( buf_line ));
  int ii = 0;

  for(;;)
    {
      line_no++;
      if (fgets(line, LINE_SIZE, fd) == NULL) return 0;
      for (ii=0;line[ii]!='\0' && line[ii]!='!';ii++) {}
                                   /* check comment line & skip it */
      for (;line[ii]!=' '&&line[ii]!='\t'&&line[ii]!='\n'&&ii!=0;--ii) {}
      line[ii] = '\0';       
      if (sscanf(line,"%99s",buf_line) == 1) return 1;
      if ((blank_line_flag) && (line[0] != '!')) 
        {
          blank_line_flag=NO; 
          line[0] = ' '; line[1] = '\0';
          return 1;
        }
   }
}

/* *****************************************************************************
   Routine: load_board
   Purpose: To load board level data (found at top of database file) into memory.
   ***************************************************************************** */

int load_board(char * brd_name, control_process control_comm)
{
   char  dummy1[1024];                  memset( dummy1, 0, sizeof( dummy1 ));
   char  new_board[BOARD_NAME_SIZE];  memset( new_board, 0, sizeof( new_board ));
    int   ii = 0,zz = 0;
    int   index = 0,i_dummy = 0;
    reg_found=0;
    name_found=0;
    addr_found=0;
    data_found=0;
    note_found=0;
    clone_count = 1;
    sys_bus_type = 0;		/* default NGM bus */
    line_no = 0;       		/* initial line number */
    blank_line_flag = NO;
    board_note_flag = NO;
    if (!clone_board)		/* if this is the original */
      reg_count=0;
    base_address = 0;
    char hwp_default_str[255]; memset(hwp_default_str, 0, sizeof(hwp_default_str));
    bitclear = FALSE;           /* default to not require register bit field clear signal info */
    char file_name[255];
    int digital_type;
    sprintf(file_name,"%s/%s",data_dir,brd_name);
    data_file_name = file_name;

    //if ((data_file_name = tr_find_file (db_path,brd_name)) == NULL)
     // {
//	  printf("File: %s not found in path %s\n", EV_NS(brd_name),EV_NS(db_path));
//	  return (0);
 //     }

    rp = fopen(data_file_name,"r");

    if (rp==0) 
      { 
	  printf("File: open error on %s\n", EV_NS(data_file_name));
	  return (0);
      }
    if ((brd_name[strlen(brd_name) - 1] == 't') &&
	(brd_name[strlen(brd_name)] == 'b'))        /* XXXXtb vrs. XXXXbd */
      system_board = NO;
    else
      system_board = YES;
    a_board->digital_type = 0;

    for (;;) 
      {
	  last_line_position = (int)ftell(rp);    /* record position in file */
	  if (load_line(rp) == 0)
	    { fclose(rp); rp = 0; return 0; }
	  for (ii = 0; ii < (sizeof(board_codes)/sizeof(struct bd_struct)-1); ii++)
	    if ((strncmp(line, board_codes[ii].key_code, 4)) == 0)
	      break;
	  digital_type = 0;
	  switch(board_codes[ii].key_enum)
	    {
	      case BD_BUS:
		if((sscanf(line,"BUS: %d %d %s",&size_addr_bus,&size_data_bus,dummy1))!=2)
		  error();
		break;
	      case BD_BOARD:
		index = sscanf (line,"BOARD: %s %s %s %s %s %s %s %s %s %s",reg_array[0].board_name,reg_array[1].board_name,
				reg_array[2].board_name,reg_array[3].board_name,reg_array[4].board_name,reg_array[5].board_name,
				reg_array[6].board_name,reg_array[7].board_name,reg_array[8].board_name,reg_array[9].board_name);
		if ((index > 0) && (index < MAX_ALIAS))
		  clone_count = index;
		else
		  error();
		for (index = 0; index < clone_count; index++)
		  {            /* initialize the array */
		      str_toupper(reg_array[index].board_name);
		      *reg_array[index].reg_id = '\0';
		      reg_array[index].reg_number = 0;
		      reg_array[index].addr_type = ONE_OF;
		      reg_array[index].slots_per_tpa = 128;
		      reg_array[index].reg_def = FALSE;
                      *reg_array[index].hwp_def = '\0';
                      def_reg_array[index].board_def = FALSE;
		  }
		if (clone_board == 0)
		  strcpy (board_name,reg_array[0].board_name);  /* get master board name */
		break;
	      case BD_EOF:
		fclose(rp); rp = 0;
		return 0;
	      case BD_DEFINE:
	      case BD_REG:
		for (index = 0; index < MAX_ALIAS; index++)
		  if ((strncmp(reg_array[index].board_name, board_name, strlen(board_name))) == 0) 
		    break;
		if (index < MAX_ALIAS)
		  clone_index = index;
		else
		  clone_index = 0;
		return(1);
	      case BD_NOTE:
		board_note_flag = YES;
		break;
	      case BD_REGCOUNT:
		if (!clone_board)				/* not a cloned board */
		  if(sscanf(line,"REGCOUNT: %d",&reg_count)!=1)
		    error();
		break;
	      case BD_PER_TPA:
		index = sscanf(line,"PERTPA: %d %s",&i_dummy,dummy1);
		switch (index)
		  {
			case 1 :
				reg_array[0].slots_per_tpa = i_dummy;  /* PERTPA: x */
				break;
			case 2 :
				for (zz = 0; zz < clone_count; zz++)    /* PERTPA: x name */
				if (strncmp(reg_array[zz].board_name,dummy1,4) == 0)
					reg_array[zz].slots_per_tpa = i_dummy;
				break;
			default: error();
		  }
		break;
	      case BD_INHERIT:
		if(sscanf(line,"INHERIT: %s",new_board)!=1)
		  error();
		fclose(rp); rp = 0;     /* close this board */
		clone_board = 1;    /* set clone global variable */
		index = load_board (new_board, CN_NORMAL);  /* load new board */
		return (index);     /* return as reg_found */
	      case BD_GRAPHICS:
		if (sscanf(line,"GRAPHICS: %s",grap_file_name[do_graph]) == 1)
		  {
		      if (control_comm == CN_COPY_DB)	/* file copy routine */
			copy_file_over(grap_file_name[do_graph]);
		      else
			if (control_comm == CN_NORMAL)
			  do_graph++;		/* flag to tell page header to process graphics */
		  }
		break;
	      case BD_BUSTYPE:
		if (sscanf(line,"BUSTYPE: %s",dummy1))
		  {
		      switch(dummy1[0]) {
			case 'A':
			case 'a':		/* Analog_DS */
			  sys_bus_type = 2;
			  break;
			case 'D':
			case 'd':		/* Digital_DS */
			  sys_bus_type = 3;
			  break;
			case 'M':
			case 'm':		/* MicroMaster */
			  sys_bus_type = 1;
			  break;
			case 'P':
			case 'p':		/* Power_DS */
			  sys_bus_type = 4;
			  break;
			case 'T':
			case 't':		/* TPA_DS */
			  if ((dummy1[4] == 'T') || (dummy1[4] == 't')) /* TPA_TEST_DS */
			    sys_bus_type = 6;
			  else sys_bus_type = 5;
			  break;
			case 'F':
			case 'f':		/* Fusion_Digital */
			  sys_bus_type = 7;
			  break;
			default:		/* NGM */
			  sys_bus_type = 0;
			  break;
		      }	/* case */
		  }
		break;
	      case BD_NO_INCLUDE:
		return(-1);
	      case BD_NO_DISPLAY:
		if (control_comm == CN_NORMAL)	/* display process is normal */
		  {					/* clean up and get out */
		      reg_count = -1;
		      copy_count();
		      fclose(rp); rp = 0;
		      return(0);			/* exit like EOF */
		  }
		break;
	      case BD_ADDRESS:
		  if(sscanf(line,"ADDRESS: %x",&base_address)!=1)   //SPR 161389 
		    error();
		break;
	      case BD_BITCLEAR:
		bitclear = TRUE;
		break;
	      case BD_DIGITAL:
		int   i,j;
		char* p;
        char* l;
		p = strtok_r(line, " \t\n", &l);
		if (strcmp(p,"DIGITAL:")) { error(); }
		for(i =0;i<MAX_DIGITAL;i++){
		  p = strtok_r(0, " \t\n", &l);  if (!p) break;
		  for(j =0;i<no_elements(dig_search);j++){
		    if(strcmp(p,dig_search[j].digital_type) == 0){
		      digital_type |= dig_search[j].digital_enum;
		      break;
		    }
		  }
		}
		a_board->digital_type = digital_type;
		break;
		case BD_HWPDEF:
		hwp_default_str[0] = '\0';
		if(sscanf(line,"HWPDEF: %s",hwp_default_str)!=1) //SPR 161389
		  error();
		if (strlen(hwp_default_str) > 0)
		   strcpy(reg_array[0].hwp_def, hwp_default_str);
	     	break;
	     case BD_LAST:
	     default:
		if (sscanf(line,"%s",dummy1)) 
		  {
		      if (board_note_flag)
			{
			    blank_line_flag = YES;
			    save_text(board_note_text,line);
			}
		      else
			error();
		  }
		break;
	    }    /* switch */
      }        /* for */
}

/* *****************************************************************************
   Routine: load_dupdata
   Purpose: To load duplicate register data (found in database file) into memory.
            This data are for a register that has been defined to be an individual
            instance of a global register via the DUPDATA: keyword.
   ***************************************************************************** */

int load_dupdata(char * brd_name, char * base_reg)
{
    char dummy1[MED_BUFF];       memset( dummy1, 0, sizeof( dummy1 ));
    char dummy2[MED_BUFF];       memset( dummy2, 0, sizeof( dummy2 ));
    char bd_name[SMALL_BUFF];   memset( bd_name, 0, sizeof( bd_name ));
    char regdef_name[REG_ID_SIZE]; memset( regdef_name, 0, sizeof( regdef_name));
    int ii = 0;
    int index = 0;
    boolean bddef_found = FALSE;
    boolean first_regdef_found = FALSE;
    boolean regdef_found = FALSE;
    boolean datadef_found = FALSE;
    boolean error_found = FALSE;
    char file_name[255];
    sprintf(file_name,"%s/%s",data_dir,brd_name);
    data_file_name = file_name;

    //if ((data_file_name = tr_find_file (db_path,brd_name)) == NULL)
     // {
//	  printf("File: %s does not exist\n", EV_NS(brd_name));
//	  return (0);
 //     }

    drp = fopen(data_file_name,"r");

    if (drp==0) 
      { 
	  printf("File: %s does not exists\n", EV_NS(data_file_name));
	  return (0);
      }

    while (!first_regdef_found && !error_found) {
      last_dupline_position = (int)ftell(drp);    /* record position in file */
      if (load_line(drp) == 0) {
	error_found = TRUE;
	fclose(drp); drp = 0;
	fprintf (stderr, "ERROR in DUPDATA: Can't find %s register on board %s\n", EV_NS(base_reg), EV_NS(brd_name));
      }
      for (ii = 0; ii < (sizeof(board_codes)/sizeof(struct bd_struct)-1); ii++)
	if ((strncmp(line, board_codes[ii].key_code, 4)) == 0)
	  break;

      switch(board_codes[ii].key_enum) {
        case BD_BOARD:
	  index = sscanf (line,"BOARD: %19s", bd_name);
	  if ((strncmp(bd_name, brd_name, strlen(brd_name))) == 0)
	    bddef_found = TRUE;
	  break;
        case BD_REG:
	  if (bddef_found)
	    first_regdef_found = TRUE;
	  break;

	  //        case BD_LAST:
        case BD_EOF:
	  error_found = TRUE;
	  fclose(drp);  drp = 0; /* did not find the board or a register definition on the board */
	  fprintf (stderr, "ERROR in DUPDATA: Can't find %s register on board %s\n", EV_NS(base_reg), EV_NS(brd_name));
	  break;
      }
    }

    while (!datadef_found && !error_found) {
      for (ii = 0; ii < (sizeof(reg_codes)/sizeof(struct rg_struct)-1); ii++)
	if ((strncmp(line, reg_codes[ii].key_code, 4)) == 0)
	  break;

      switch(reg_codes[ii].key_enum) {
        case RG_REG:
	  /* find the specified register */
	  index = sscanf(line, "REG: %14s %79s %79s", regdef_name, dummy1, dummy2);
	  if (strcmp(regdef_name, base_reg) == 0)
	    regdef_found = TRUE;  	/* This the desired register, now find the DATA: */
	  break;
        case RG_DATA:
	  if (regdef_found) {
	    datadef_found = TRUE;
	    continue;
	  }
	  break;
      }

      last_dupline_position = (int)ftell(drp);    /* record position in file */
      if (load_line(drp) == 0) {
	error_found = TRUE;
	fclose(drp); drp = 0;
	fprintf (stderr, "ERROR in DUPDATA: Can't find %s register on board %s\n", EV_NS(base_reg), EV_NS(brd_name));
      }
    }
    return (1);
}

/* *****************************************************************************
   Routine: error
   Purpose: Error display routine.
   ***************************************************************************** */

void error()
{
  printf("ERROR.  FILE: %s LINE: %d %s\n", EV_NS(data_file_name ), line_no, EV_NS(line));
}

/* *****************************************************************************
   Routine: StrToAddr
   Purpose: Format String to Register Address
   ***************************************************************************** */

int StrToAddr(char * FmtStr, int index)
{
    int min = 0;
    int reg_cnt = 0;
    int char_index = 0;
    char fmt_dummy[MED_BUFF];   memset( fmt_dummy, 0, sizeof( fmt_dummy ));
    char reg_dummy[SMALL_BUFF]; memset( reg_dummy, 0, sizeof( reg_dummy ));
    char ls_dummy[SMALL_BUFF];  memset( ls_dummy,  0, sizeof( ls_dummy ));
    unsigned int ls_bit   = 0;
    unsigned int fmt_bits = 0;
    unsigned int reg_bits = 0;  
    
    if ((strncmp(FmtStr,"TPA",3) == 0) || (strncmp(FmtStr,"SWT",3) == 0))
      for (char_index=0;((char_index<7) && (FmtStr[char_index] != '\0'));char_index++) reg_array[index].reg_format[char_index]=FmtStr[char_index];
    else if ((strncmp(FmtStr,"FMT1024",7) == 0))
      for (char_index=0;((char_index<11) && (FmtStr[char_index] != '\0'));char_index++) reg_array[index].reg_format[char_index]=FmtStr[char_index];
    else 
      for (char_index=0;((char_index<10) && (FmtStr[char_index] != '\0'));char_index++) reg_array[index].reg_format[char_index]=FmtStr[char_index];

    for (;((char_index<16) && (FmtStr[char_index] != '\0'));char_index++) reg_array[index].reg_format[char_index]='\0';
    
    for (min=0; ((FmtStr[min]!='-') && (FmtStr[min]!='_') && (FmtStr[min]!=' ')&&(FmtStr[min]!='\0')); min++)
      fmt_dummy[min]=FmtStr[min];
    fmt_dummy[min]='\0';
    min++;
    for (reg_cnt=0; ((FmtStr[min]!='-')&&(FmtStr[min]!=' ')&&(FmtStr[min]!='\0')); reg_cnt++,min++)
      reg_dummy[reg_cnt]=FmtStr[min];
    reg_dummy[reg_cnt]='\0';
    min++;
    if ((strcmp(fmt_dummy,"FMTA32") == 0) || (strcmp(fmt_dummy,"SWFA32") == 0)) {
       // memory/register size
       for (reg_cnt=0; ((FmtStr[min]!='-')&&(FmtStr[min]!=' ')&&(FmtStr[min]!='\0')); reg_cnt++,min++)
          ls_dummy[reg_cnt]=FmtStr[min];
       ls_dummy[reg_cnt]='\0';

       reg_array[index].size = (int)strtol(ls_dummy, (char **)NULL, 0);
       if (reg_array[index].size == 0)
          reg_array[index].size = 4;  // defaults to 4 bytes

       ls_bit = 0x0000;            // not used for these reg formats
       min++;

       reg_bits = strtol(reg_dummy, (char **)NULL, 0);
       reg_array[index].offset = (int)reg_bits;

    } else {
       if (sys_bus_type == 1) {  // only Micromaster has short and long data words
          // long/short word selection
          if ((FmtStr[min]=='L')||(FmtStr[min]=='S'))
             ls_dummy[0]=FmtStr[min];
          else
             ls_dummy[0]='L';
          ls_dummy[1]='\0';
          if (ls_dummy[0] == 'S') {
             ls_bit = 0x0001;
             reg_array[index].size = 2;   // 16 bit register data
          } else {
             ls_bit = 0x0000;
             reg_array[index].size = 4;   // 32 bit register data
          }
       } else {
          ls_bit = 0x0000;
          reg_array[index].size = 4;   // 32 bit register data
       }

       min+=2;

       reg_bits = atoi(reg_dummy);
       reg_array[index].offset = 0;
    }
    switch (FmtStr[min])
      {
        case 'r':
        case 'R':
          /* Read only register */
          r_w_b = 'R';
          break;
        case 'w':
        case 'W':
          /* Write only register */
          r_w_b = 'W';
          break;
        default:
          /* Read/Write register */
          r_w_b = 'B';
          break;
      }
    
    if (sys_bus_type == 2)
      fmt_bits = (DS_ANALOG_BUS >> 2);
    else 
      if (sys_bus_type == 3)
        fmt_bits = (DS_DIGITAL_BUS >> 2);
      else
        if (sys_bus_type == 4)
          fmt_bits = (DS_POWER_BUS >> 2);
        else
          if (sys_bus_type == 5)
            fmt_bits = (DS_TPA_BUS >> 2);
          else
            if (sys_bus_type == 6)
              fmt_bits = (DS_TEST_BUS >> 2);
            else
	      if (sys_bus_type == 7)
		fmt_bits = (FUSION_DIGITAL);
	      else
		fmt_bits = 0;
    
    if ((sys_bus_type == 0) ||    /* NGM */
	(sys_bus_type == 1) ||    /* Micromaster */
	(sys_bus_type == 2) ||    /* Analog_DS */
	(sys_bus_type == 3) ||    /* Digital_DS */
	(sys_bus_type == 4) ||    /* Power_DS */
	(sys_bus_type == 5) ||    /* TPA_DS */
	(sys_bus_type == 6))      /* TAP_TEST_DS */
      {


    if (strcmp(fmt_dummy,"FMT000") == 0)
      {
          reg_array[index].addr_type = FMT0;
          fmt_bits |= 0x000B;
      }
    else
      if (strcmp(fmt_dummy,"FMT256") == 0)
        {
            reg_array[index].addr_type = FMT256;
            fmt_bits |= 0x000B;
        }
      else
        if (strcmp(fmt_dummy,"FMT004") == 0)
          {
              reg_array[index].addr_type = FMT4;
              fmt_bits |= 0x0001;
          }
        else
          if (strcmp(fmt_dummy,"FMT008") == 0)
            {
                reg_array[index].addr_type = FMT8;
                fmt_bits |= 0x0003;
            }
          else
            if (strcmp(fmt_dummy,"FMT016") == 0)
              {
                  reg_array[index].addr_type = FMT16;
                  fmt_bits |= 0x0005;
              }
            else
              if (strcmp(fmt_dummy,"FMT032") == 0)
                {
                    reg_array[index].addr_type = FMT32;
                    fmt_bits |= 0x0007;
                }
              else
                if (strcmp(fmt_dummy,"FMT064") == 0)
                  {
                      reg_array[index].addr_type = FMT64;
                      fmt_bits |= 0x0009;
                  }
                else
                  if (strcmp(fmt_dummy,"FMT128") == 0)
                    {
                        reg_array[index].addr_type = FMT128;
                        fmt_bits |= 0x000F;
                    }
                  else
                    if (strcmp(fmt_dummy,"TPA") == 0)
                      {
                          reg_array[index].addr_type = TPA;
                          fmt_bits |= 0x200D;
                      }
                    else
                      if (strcmp(fmt_dummy,"SWT") == 0)
                        {
                            reg_array[index].addr_type = SWT;
                            fmt_bits = 0x200D | (DS_PSEUDO_ADDR >> 2);
                        }
                      else
                        if (strcmp(fmt_dummy,"SWF000") == 0)
                          {
                              reg_array[index].addr_type = SWF0;
                              fmt_bits = 0x000B | (DS_PSEUDO_ADDR >> 2);
                          }
                        else
                          if (strcmp(fmt_dummy,"SWF256") == 0)
                            {
                                reg_array[index].addr_type = SWF256;
                                fmt_bits = 0x000B | (DS_PSEUDO_ADDR >> 2);
                            }
                          else
                            if (strcmp(fmt_dummy,"SWF004") == 0)
                              {
                                  reg_array[index].addr_type = SWF4;
                                  fmt_bits = 0x0001 | (DS_PSEUDO_ADDR >> 2);
                              }
                            else
                              if (strcmp(fmt_dummy,"SWF008") == 0)
                                {
                                    reg_array[index].addr_type = SWF8;
                                    fmt_bits = 0x0003 | (DS_PSEUDO_ADDR >> 2);
                                }
                              else
                                if (strcmp(fmt_dummy,"SWF016") == 0)
                                  {
                                      reg_array[index].addr_type = SWF16;
                                      fmt_bits = 0x0005 | (DS_PSEUDO_ADDR >> 2);
                                  }
                                else
                                  if (strcmp(fmt_dummy,"SWF032") == 0)
                                    {
                                        reg_array[index].addr_type = SWF32;
                                        fmt_bits = 0x0007 | (DS_PSEUDO_ADDR >> 2);
                                    }
                                  else
                                    if (strcmp(fmt_dummy,"SWF064") == 0)
                                      {
                                          reg_array[index].addr_type = SWF64;
                                          fmt_bits = 0x0009 | (DS_PSEUDO_ADDR >> 2);
                                      }
                                    else
                                      if (strcmp(fmt_dummy,"SWF128") == 0)
                                        {
                                            reg_array[index].addr_type = SWF128;
                                            fmt_bits = 0x000F | (DS_PSEUDO_ADDR >> 2);
                                        }
                                      else
                                        if (strcmp(fmt_dummy,"SWF001") == 0)
                                          {
                                              reg_array[index].addr_type = SWF1;
                                              fmt_bits = 0x0000 | (DS_PSEUDO_ADDR >> 2);
                                          }
                                        else
                                           if (strcmp(fmt_dummy,"FMTA32") == 0)
                                           {
                                              reg_array[index].addr_type = FMTA32;
                                              fmt_bits = 0x0000;
                                           }
                                           else
                                              if (strcmp(fmt_dummy,"SWFA32") == 0)
                                              {
                                                 reg_array[index].addr_type = SWFA32;
                                                 fmt_bits = 0x0000 | (DS_PSEUDO_ADDR >> 2);
                                              }
                                              else
                                              {
                                                 reg_array[index].addr_type = MM_PIN;
                                                 fmt_bits |= 0x0000;
                                              }
      } else if (sys_bus_type == 7)    /* Fusion_Digital */
	{


    if (strcmp(fmt_dummy,"FMT000") == 0)
      {
          reg_array[index].addr_type = FMT0;
          fmt_bits |= 0x4000;
      }
    else
      if (strcmp(fmt_dummy,"FMT256") == 0)
        {
            reg_array[index].addr_type = FMT256;
            fmt_bits |= 0x400;
        }
      else
        if (strcmp(fmt_dummy,"FMT004") == 0)
          {
              reg_array[index].addr_type = FMT4;
              fmt_bits |= 0x10;
          }
        else
          if (strcmp(fmt_dummy,"FMT008") == 0)
            {
                reg_array[index].addr_type = FMT8;
                fmt_bits |= 0x20;
            }
          else
            if (strcmp(fmt_dummy,"FMT016") == 0)
              {
                  reg_array[index].addr_type = FMT16;
                  fmt_bits |= 0x40;
              }
            else
              if (strcmp(fmt_dummy,"FMT032") == 0)
                {
                    reg_array[index].addr_type = FMT32;
                    fmt_bits |= 0x80;
                }
              else
                if (strcmp(fmt_dummy,"FMT064") == 0)
                  {
                      reg_array[index].addr_type = FMT64;
                      fmt_bits |= 0x100;
                  }
                else
                  if (strcmp(fmt_dummy,"FMT128") == 0)
                    {
                        reg_array[index].addr_type = FMT128;
                        fmt_bits |= 0x200;
                    }
                  else
                    if (strcmp(fmt_dummy,"FMT001") == 0)
                      {
                          reg_array[index].addr_type = FMT1;
                          fmt_bits |= 0x4;
                      }
                    else
                      if (strcmp(fmt_dummy,"FMT002") == 0)
                        {
                            reg_array[index].addr_type = FMT2;
                            fmt_bits |= 0x8;
                        }
                      else
                        if (strcmp(fmt_dummy,"SWF000") == 0)
                          {
                              reg_array[index].addr_type = SWF0;
                              fmt_bits = 0x4000 | (HF_PSEUDO_ADDR );
                          }
                        else
                          if (strcmp(fmt_dummy,"SWF256") == 0)
                            {
                                reg_array[index].addr_type = SWF256;
                                fmt_bits = 0x400 | (HF_PSEUDO_ADDR);
                            }
                          else
                            if (strcmp(fmt_dummy,"SWF004") == 0)
                              {
                                  reg_array[index].addr_type = SWF4;
                                  fmt_bits = 0x10 | (HF_PSEUDO_ADDR);
                              }
                            else
                              if (strcmp(fmt_dummy,"SWF008") == 0)
                                {
                                    reg_array[index].addr_type = SWF8;
                                    fmt_bits = 0x20 | (HF_PSEUDO_ADDR);
                                }
                              else
                                if (strcmp(fmt_dummy,"SWF016") == 0)
                                  {
                                      reg_array[index].addr_type = SWF16;
                                      fmt_bits = 0x40 | (HF_PSEUDO_ADDR);
                                  }
                                else
                                  if (strcmp(fmt_dummy,"SWF032") == 0)
                                    {
                                        reg_array[index].addr_type = SWF32;
                                        fmt_bits = 0x80 | (HF_PSEUDO_ADDR);
                                    }
                                  else
                                    if (strcmp(fmt_dummy,"SWF064") == 0)
                                      {
                                          reg_array[index].addr_type = SWF64;
                                          fmt_bits = 0x100 | (HF_PSEUDO_ADDR);
                                      }
                                    else
                                      if (strcmp(fmt_dummy,"SWF128") == 0)
                                        {
                                            reg_array[index].addr_type = SWF128;
                                            fmt_bits = 0x200 | (HF_PSEUDO_ADDR);
                                        }
                                      else
                                        if (strcmp(fmt_dummy,"SWF001") == 0)
                                          {
                                              reg_array[index].addr_type = SWF1;
                                              fmt_bits = 0x4 | (HF_PSEUDO_ADDR);
                                          }
					else
					  if (strcmp(fmt_dummy,"SWF002") == 0)
					    {
					      reg_array[index].addr_type = SWF2;
                                              fmt_bits = 0x8 | (HF_PSEUDO_ADDR);
					    }
					  else
					    if (strcmp(fmt_dummy,"FMTA32") == 0)
					      {
						reg_array[index].addr_type = FMTA32;
						fmt_bits = 0x0000;
					      }
					    else
                                              if (strcmp(fmt_dummy,"SWFA32") == 0)
						{
						  reg_array[index].addr_type = SWFA32;
						  fmt_bits = 0x0000 | (HF_PSEUDO_ADDR);
						}
					      else
						if (strcmp(fmt_dummy,"FMT512") == 0)
						  {
						    reg_array[index].addr_type = FMT512;
						    fmt_bits |= 0x800;
						  }
						else
						  if (strcmp(fmt_dummy,"FMT1024") == 0)
						    {
						      reg_array[index].addr_type = FMT1024;
						      fmt_bits |= 0x1000;
						    }
						  else
						    if (strcmp(fmt_dummy,"FMT2048") == 0)
						      {
							reg_array[index].addr_type = FMT2048;
							fmt_bits |= 0x2000;
						      }
						    else
						      if (strcmp(fmt_dummy,"SWF512") == 0)
							{
							  reg_array[index].addr_type = SWF512;
							  fmt_bits = 0x800 | (HF_PSEUDO_ADDR);
							}
						      else
							if (strcmp(fmt_dummy,"SWF1024") == 0)
							  {
							    reg_array[index].addr_type = SWF1024;
							    fmt_bits = 0x1000 | (HF_PSEUDO_ADDR);
							  }
							else
							  if (strcmp(fmt_dummy,"SWF2048") == 0)
							    {
							      reg_array[index].addr_type = SWF2048;
							      fmt_bits = 0x2000 | (HF_PSEUDO_ADDR);
							    }
	}  /* end of Fusion_Digital */

    if (sys_bus_type == 7)  /* Fusion_Digital */
      return ((int)((reg_bits << 15) | (fmt_bits)));
    else if ((reg_array[index].addr_type != MM_PIN) && (reg_array[index].addr_type != SWF1))
      return ((int)((reg_bits << 6) | (fmt_bits << 2) | (ls_bit << 1)));
    else return((int)((reg_bits << 3) | (fmt_bits << 2) | (ls_bit << 1)));
}



/* *****************************************************************************
   Routine: load_register
   Purpose: Routine to load next register into memory.
   ***************************************************************************** */

int load_register(control_process control_comm)
{
    int ii = 0,min = 0,max = 0;
    int index = 0;
    char dummy1[MED_BUFF];       memset( dummy1, 0, sizeof( dummy1 ));
    char dummy2[MED_BUFF];       memset( dummy2, 0, sizeof( dummy2 ));
    char dummy3[MED_BUFF];       memset( dummy3, 0, sizeof( dummy3 ));
    char DS_fmt[MED_BUFF];       memset( DS_fmt, 0, sizeof( DS_fmt ));
    char brd_name[SMALL_BUFF];   memset( brd_name, 0, sizeof( brd_name ));
    char reg_alias[REG_ID_SIZE]; memset( reg_alias, 0, sizeof( reg_alias ));
    char define_reg[REG_ID_SIZE];    // reg name to be defined
    memset( define_reg, 0, sizeof( define_reg ));
    char base_reg[REG_ID_SIZE];      // reg name on which to base a new reg name definition
    memset( base_reg, 0, sizeof( base_reg ));
    int skip_flag = 0;
    int reg_flag = 0;       /* initial set to 0, when "REG:" keyword occurs set to 1 */
    key_word_enum keyword_flag;   /* The keyword_flag is used to store the keyword
                                   * status for later process */
    keyword_flag = NONE_ACTIVE;
    reg_flag = 0;
    diag_board_id = 0;
    diag_variable_config = 0;
    *reg_name = '\0';
    *dupReg = 0;
    char buf_line[LINE_SIZE];   
    noMemoryReg = noAltDataReg = autoIncrement = increment = 0; 
    *dummy1 = '\0';
    *dummy2 = '\0';
    *dummy3 = '\0';
    
    memset(bba_reg_name, 0, sizeof(bba_reg_name));
    bba_reg_def = FALSE;
    bytebus_addr = 0;

    for (index = 0; index < clone_count; index++)
      {
	  *reg_array[index].reg_id = '\0';
	  reg_array[index].reg_number = 0; 
	  reg_array[index].addr_type = ONE_OF;
          reg_array[index].reg_def = FALSE;
          reg_array[index].reserved = FALSE;
          def_reg_array[index].board_def = FALSE;
      }
    strncpy (disp_command,"     ",5);
    disp_command[5] = '\0';
    reg_array[clone_index].duplicate_reg = 0;
    *reg_array[clone_index].dup_reg_id = '\0';
    strcpy(reg_array[clone_index].group_reg,"FIRST_REG");
    *a_reg.reg_note = '\0';
    for(;;) 
      {
	  for (ii=0; ii < (sizeof(reg_codes)/sizeof(struct rg_struct)-1); ii++)
	    if (strncmp(line, reg_codes[ii].key_code, 4) == 0)
	      break;
	 
	  
	  if (keyword_flag == DUPDATA_ACTIVE)  /* turn off duplicate register data flag at the end of DATA: */
	    if ((reg_codes[ii].key_enum != RG_LAST) && (reg_codes[ii].key_enum != RG_DATA)) {
	      keyword_flag = NONE_ACTIVE;
	      dp_flag = 1;  /* turn on data display */
	      fclose(drp); drp = 0;

	      /* switch back to the original board file */
	      last_line_position = (int)ftell(rp);    /* record position in file */
	      if (load_line(rp)==0) 
		{
		  copy_count();
		  fclose(rp); rp = 0;
		  return 0;
		}

	      /* find the next key word in the original board file */
	      for (ii=0; ii < (sizeof(reg_codes)/sizeof(struct rg_struct)-1); ii++)
		if (strncmp(line, reg_codes[ii].key_code, 4) == 0)
		  break;
	    }
	  if (reg_codes[ii].key_enum == RG_GLOBALREAD){
	    strcpy(buf_line,line);
        char* l;
	    char* p = strtok_r(buf_line, " \t\n", &l);
	    if (!(strncmp(p, "GLOBALREAD:",11) == 0))
	      ii = RG_LAST;
	  }

	  switch (reg_codes[ii].key_enum) 
	    {
	      case RG_REG:                /*      REG:         */
		switch (sys_bus_type)
		  {
		    case 2:
		    case 3:
		    case 4:
		    case 5:
		    case 6:
		    case 7:
		      for (min=0; min < MED_BUFF; min++) DS_fmt[min] = '\0';
		      index = sscanf(line, "REG: %79s %79s %79s", dummy1, DS_fmt, dummy2);
		      skip_flag = 0;
		      if (index == 3)				/* board specific register */
			if (strcmp(dummy2,board_name) != 0)	/* if it doesn't match this board */
			  skip_flag = 1;
		      if (skip_flag)
			break;
		      if (reg_flag) return(1);			/* if set from previous register */
		      if ((index > 1) && (!skip_flag))
			reg_flag = 1; 
		      else 
			if (!skip_flag) error();
		      f_position = last_line_position;
		      strcpy(reg_array[clone_index].reg_id,dummy1);

		      str_toupper(DS_fmt);
                      reg_array[clone_index].reg_number= StrToAddr(DS_fmt,clone_index);
                      reg_array[clone_index].bd_base_add = base_address;

		      if (dp_flag) disp_command[0] = 'I';
		      reg_found++;
		      if (reg_array[clone_index].reg_number !=0)
			addr_found++;
		      str_toupper(reg_array[clone_index].reg_id);
		      break;
		    default:
		      for (min = 0;(min<16);min++) reg_array[clone_index].reg_format[min]='\0';
		      index = sscanf(line, "REG: %s %x %s", dummy1, (unsigned int*)&min, dummy2);  //SPR 161389
		      skip_flag = 0;
		      if (index == 3)				/* board specific register */
			if (strcmp(dummy2,board_name) != 0)	/* if it doesn't match this board */
			  skip_flag = 1;
		      if (skip_flag)
			break;
		      if (reg_flag) return(1);			/* if set from previous register */
		      if ((index > 1) && (!skip_flag))
			reg_flag = 1; 
		      else 
			if (!skip_flag) error();
		      f_position = last_line_position;
		      strcpy(reg_array[clone_index].reg_id,dummy1);
		      reg_array[clone_index].reg_number = min;
                      if (sys_bus_type == 1) {  // only Micromaster has short and long data words
                         if (reg_array[clone_index].reg_number & 0x2)
                            reg_array[clone_index].size = 2;   // 16 bit register data
                         else
                            reg_array[clone_index].size = 4;   // 32 bit register data
                      }
		      if (dp_flag) disp_command[0] = 'I';
		      reg_found++;
		      if (reg_array[clone_index].reg_number !=0)
			addr_found++;
		      str_toupper(reg_array[clone_index].reg_id);
		      break;
		  }    /* switch (sys_bus_type) */
		break;
	      case RG_BOARDID:
		diag_board_id = 1;
		break;
	    case RG_CHGRPREG:
	      index = sscanf(line, "CHGRPREG: %79s %79s",dummy1, dummy2);
	      if(dummy2 != NULL)
		strcpy(reg_array[clone_index].group_reg,dummy2);
	      break;
	      case RG_VARCON:
		diag_variable_config = 1;
		break;
	      case RG_NAME:                /*      NAME:        */
		if (skip_flag)
                    break;
		if (sscanf(line, "NAME: %42s", reg_name)==1)
		  {
		      strncpy(reg_name, &line[6], MAX_NAME_SIZE);
		      name_found++; 
		  }
		else
		  error();
		break;

              case RG_Memory     : processMemoryReg(line); break;

              case RG_AltDataReg : processAltDataReg(line); break;

              case RG_Increment  : processIncrement(line); break;

              case RG_AutoInc    : processAutoIncrement(line); break;
	      case RG_GLOBALREAD :
		  {
		      index = sscanf(line, "GLOBALREAD: %79s %79s %79s",dummy1, dummy2, dummy3);
		      if(dummy1 != NULL){
			  
			  if(strcmp("ReadFirstInstancePerSystem",dummy1) == 0)
			      snprintf(a_reg.reg_note,sizeof(a_reg.reg_note),"A read of this global register will read the first instance of %s \n\t\tper all active segments and return the OR'd result.",dummy2);
			  else if(strcmp("ReadAllInstancePerSystem",dummy1) == 0)
			      snprintf(a_reg.reg_note,sizeof(a_reg.reg_note),"A read of this global register will read all instances of register(s) %s %s \n\t\tfor all active segments and return the OR'd result.",dummy2 ,dummy3);
			  else if(strcmp("ReadFirstInstancePerBoard", dummy1) == 0) 
			      snprintf(a_reg.reg_note,sizeof(a_reg.reg_note),"A read of this global register will read the first instance of register %s \n\t\tper PECFX card for all active segments and return the OR'd result.",dummy2);
		      }
		      if(global_read_reg){
			  processGlobalReg(line,a_board->tester);
			  break;
		      }
		      else
			  break;
		  }
	     case RG_ADDR:                /*      ADDRESS:      */
		if (skip_flag)
                    break;
		if (dp_flag) disp_command[1] = 'A';
		index = sscanf(line,"ADDRESS: %7s %19s",reg_array[clone_index].addr_field,brd_name);
		switch (sys_bus_type)
		  {
		    case 1:
		      for (ii=0; ii<clone_count; ii++)
			{			/* calculate MicroMaster FMT type */
			    if (reg_array[ii].reg_number & 0x4)
                              reg_array[ii].addr_type = (addr_types)(((reg_array[ii].reg_number & 0x38) >> 3) + (int)FMT4);
			    else
                              reg_array[ii].addr_type = MM_PIN;
			    switch(reg_array[ii].addr_type) {
			      case MM_PIN:		/* FMT1 */
				strcpy(reg_array[ii].addr_field,"PIN_#");
				break;
			      case FMT4 :		/* FMT4 */
			      case FMT8 :		/* FMT8 */
			      case FMT16:		/* FMT16 */
			      case FMT32:		/* FMT32 */
			      case FMT64:		/* FMT64 */
				strcpy(reg_array[ii].addr_field,"GRP_#");
				break;
			      case FMT128:	/* FMT128 */
				strcpy(reg_array[ii].addr_field,"GP");
				break;
			      case LTX_BUS:	/* LTX  / TPA */
				switch(reg_array[ii].reg_number & 0xF000) {
				  case MM_DPS_CODE:
				    reg_array[ii].addr_type = MM_DPS;	/* DDPS code */
				    strcpy(reg_array[ii].addr_field,"DPS_#");
				    break;
				  case MM_PMU_CODE:
				    reg_array[ii].addr_type = MM_PMU;	/* VI code */
				    strcpy(reg_array[ii].addr_field,"PMU_#");
				    break;
				  case MM_PPMU_CODE:
				    reg_array[ii].addr_type = MM_PPMU;	/* PAPR code */
				    strcpy(reg_array[ii].addr_field,"QUAD#");
				    break;
				  case MM_HD_CODE:
				    reg_array[ii].addr_type = MM_PER_HEAD;	/* one per test head code */
				    strcpy(reg_array[ii].addr_field,"HD");
				    break;
				  default:
				    reg_array[ii].addr_field[0] = '\0';
				    break;
				}
				break;
			      default:
				reg_array[ii].addr_field[0] = '\0';
				break;
			    }
			}
		      break;
		    case 2:
		    case 3:
		    case 4:
		    case 5:
		    case 6:
		    case 7:
		      for (ii=0; ii<clone_count; ii++)
			{			/* calculate MicroMaster FMT type */
			    switch(reg_array[ii].addr_type) {
			      case SWF1  :
			      case MM_PIN:		/* FMT1 */
				strcpy(reg_array[ii].addr_field,"PIN_#");
				break;
			      case SWF4 :
			      case SWF8 :
			      case SWF16:
			      case SWF32:
			      case SWF64:
			      case FMT4 :		/* FMT4 */
			      case FMT8 :		/* FMT8 */
			      case FMT16:		/* FMT16 */
			      case FMT32:		/* FMT32 */
			      case FMT64:		/* FMT64 */
				strcpy(reg_array[ii].addr_field,"GRP_#");
				break;
			      case SWF128:
			      case FMT128:	/* FMT128 */
				strcpy(reg_array[ii].addr_field,"GP");
				break;
			      default:
				reg_array[ii].addr_field[0] = '\0';
				break;
			    }
			}
		      break;
		    default:  /* NGM */
		      if (index > 0)
			{
			    if (index == 2)
			      {
				  for (ii=0; ii<clone_count; ii++)
				    if (strncmp (reg_array[ii].board_name,brd_name,4) == 0)
				      break;
				  min = ii;
				  max = ii + 1;
			      }
			    else
			      { min = 0; max = clone_count; }
			    for (ii=0; ii<(int)MM_PIN; ii++)
			      if (strncmp(reg_array[clone_index].addr_field,type_codes[ii].key_code,3)==0) break;
			    switch(type_codes[ii].key_enum)
			      {
				case NGM_PIN:    /* NGM PIN  */
				  for (index = min; index < max; index++)
				    {
					reg_array[index].addr_type = NGM_PIN;
					strcpy(reg_array[index].addr_field,"PIN_#");
				    }
				  break;
				case NGM_PMU:    /* NGM PMU */
				  for (index = min; index < max; index++)
				    {
					reg_array[index].addr_type = NGM_PMU;
					strcpy(reg_array[index].addr_field,"P#");
				    }
				  break;
				case NGM_DPS:    /* NGM DPS */
				  for (index = min; index < max; index++)
				    {
					reg_array[index].addr_type = NGM_DPS;
					strcpy(reg_array[index].addr_field,"PS#");
				    }
				  break;
				case NGM_SLOT:    /* NGM SLOT */
				  for (index = min; index < max; index++)
				    {
					reg_array[index].addr_type = NGM_SLOT;
					strcpy(reg_array[index].addr_field,"REP_#");
				    }
				  break;
				default:
				  error();
				  break;
			      }                
			}
		      break;
		  }    /* switch (sys_bus_type) */

		keyword_flag = ADDR_ACTIVE;
		break;
	      case RG_DATA:                /*      DATA:         */
		if (skip_flag)
		  break;
		if (keyword_flag == DUPDATA_ACTIVE) {
		  save_text(data_text, line);
		  break;
		}
		if (dp_flag) disp_command[2] = 'D';
		if (keyword_flag == DATA_ACTIVE)
		  save_text(data_text, line);
		else
		  {
		      data_found++;	/* only count first time */
		      data_title[0] = '\0';
		      if (sscanf(line,"DATA: %79s",dummy1) == 1)
			strcpy(data_title,&line[6]);
		  }
		keyword_flag = DATA_ACTIVE;
		break;
	      case RG_DUPDATA:                /*      DUPDATA:         */
		if (skip_flag)
		  break;
		dp_flag = 0;  /* turn off register data display */
		if (keyword_flag == DUPDATA_ACTIVE)
		  save_text(data_text, line);
		else
		  {
		      data_found++;	/* only count first time */
		      sscanf(line,"DUPDATA: %19s %14s", brd_name, base_reg);
                      strncpy(dupReg, base_reg, sizeof(dupReg));
		      load_dupdata(brd_name, base_reg);
		      reg_array[clone_index].duplicate_reg = 1;
		      strncpy(reg_array[clone_index].dup_reg_id, base_reg, sizeof(reg_array[clone_index].dup_reg_id));
		  }
		keyword_flag = DUPDATA_ACTIVE;
		break;
	      case RG_NOTE:                /*      NOTES:        */
		if (skip_flag)
		  break;
		note_found++;
		if (dp_flag) disp_command[3] = 'N';
		keyword_flag = NOTE_ACTIVE;
		break;
	      case RG_HIST:                /*      HISTORY:      */
		if (skip_flag)
		  break;
		if (sscanf(line,"HISTORY: %14s",rev_date) != 1)
		  *rev_date = '\0';
		if (dp_flag) disp_command[4] = 'H';
		blank_line_flag = NO;
		keyword_flag = HIST_ACTIVE;
		break;
	      case RG_EOF:                /*      EOF:          */
		copy_count();
		fclose(rp); rp = 0;
		return 0;
	      case RG_FFON:               /*      FFON:         */
		if (skip_flag)
		  break;
		ff_flag = 1;
		break;
	      case RG_FFOFF:               /*      FFOFF:        */
		if (skip_flag)
		  break;
		ff_flag = 0;
		break;
	      case RG_DPON:               /*      DPON:         */
		if (skip_flag)
		  break;
		dp_flag = 1;
		break;
	      case RG_DPOFF:              /*      DPOFF:        */
		if (skip_flag)
		  break;
		dp_flag = 0;
		break;
	      case RG_ALIAS:              /*      ALIAS:        */
		if (skip_flag)
		  break;
		switch (sys_bus_type)
		  {
		    case 2:
		    case 3:
		    case 4:
		    case 5:
		    case 6:
		    case 7:
		      for (min=0; min < MED_BUFF; min++) DS_fmt[min] = '\0';
		      if (sscanf(line, "ALIAS: %14s %79s %19s", reg_alias, DS_fmt, brd_name) == 3)
                        {
                            for (index = 0; index < clone_count; index++)
                              if (strncmp (reg_array[index].board_name,brd_name,strlen(brd_name)) == 0)
                                break;
                            if (index < clone_count)
                              {
                                  str_toupper(DS_fmt);
                                  reg_array[index].reg_number = StrToAddr(DS_fmt, index);
                                  reg_array[clone_index].bd_base_add = base_address;
                                  strcpy (reg_array[index].reg_id,reg_alias);
                                  str_toupper(reg_array[index].reg_id);
                              }
                        }
                      else error();
		      break;
		    default:
                      if (sscanf(line, "ALIAS: %14s %x %19s",reg_alias,(unsigned int*)&min,brd_name) == 3)  //SPR 161389 
                        {  
                            for (index = 0; index < clone_count; index++)
                              if (strncmp (reg_array[index].board_name,brd_name,strlen(brd_name)) == 0)
                                break;
                            if (index < clone_count)
                              {
                                  reg_array[index].reg_number = min;
                                  if (sys_bus_type == 1) {  // only Micromaster has short and long data words
                                     if (reg_array[index].reg_number & 0x2)
                                        reg_array[index].size = 2;   // 16 bit register data
                                     else
                                        reg_array[index].size = 4;   // 32 bit register data
                                  }
                                  strcpy (reg_array[index].reg_id,reg_alias);
                                  str_toupper(reg_array[index].reg_id);
                              }
                        }
                      else error();
		  }    /* switch (sys_bus_type) */
		break;
	      case RG_BUS:              /*      BUS:        */
		if (skip_flag)
		  break;
		if((sscanf(line,"BUS: %d %d %79s",&size_addr_bus,&size_data_bus,dummy1))!=2)
		  error();
		break;
	      case RG_GRAPHICS:		/* GRAPHICS: */
		if (skip_flag)
		  break;
		if (sscanf(line,"GRAPHICS: %42s",grap_file_name[do_graph]) == 1)
              {
		  if (control_comm == CN_COPY_DB)	/* file copy routine */
		    copy_file_over(grap_file_name[do_graph]);
		  else
		    if (control_comm == CN_NORMAL)
		      do_graph++;		/* flag to tell page header to process graphics */
              }
		break;
	      case RG_DEFINE:              /*      DEFINE:        */
		{
		   if (skip_flag)
                      break;
                   if (reg_flag) return(1);			/* if set from previous register */
                   int items = sscanf(line, "DEFINE: %14s %14s %15s", define_reg, base_reg, brd_name);
                   if ((items == 2) || (items == 3))
                   {
                      reg_array[clone_index].reg_def = TRUE;   /* register name is #define(d) */
                      reg_array[clone_index].addr_type = REG_DEF;

                      strcpy(reg_array[clone_index].reg_id, define_reg);
                      str_toupper(reg_array[clone_index].reg_id);

                      strcpy(def_reg_array[clone_index].base_reg, base_reg);
                      str_toupper(def_reg_array[clone_index].base_reg);

                      if (items == 3) {
                         def_reg_array[clone_index].board_def = TRUE;    /* board name for base register was input */
                         strcpy(def_reg_array[clone_index].board_name, brd_name);
                         str_toupper(def_reg_array[clone_index].board_name);
                      } else
                         def_reg_array[clone_index].board_def = FALSE;
                   }
                   save_text(data_text, (char*)" ");  /* dummy text to get DEFINE registers through 'sequencer()' */
                   reg_flag = 1; 
		}
		break;
	      case RG_BBA:              /*      BBA:        */
		{
		   if (skip_flag)
                      break;
                   int items = sscanf(line, "BBA: %x %14s", (unsigned int*)&bytebus_addr, bba_reg_name); //SPR 161389
                   if ((items == 1) || (items == 2))
                   {
                      bba_reg_def = TRUE;   /* Bytebus register address is defined */

                      if (items == 2)    /* optional register name for Bytebus register was input */
                         str_toupper(bba_reg_name);
                   }
		}
		break;
	      case RG_DIGITAL:
		int   i,j;
		char* p;
		reg_array[clone_index].digital_type = 0;
        char* l;
		p = strtok_r(line, " \t\n", &l);
		if (strcmp(p,"DIGITAL:")) { error(); }
		for(i =0;i<MAX_DIGITAL;i++){
		  p = strtok_r(0, " \t\n", &l);  if (!p) break;
		  for(j =0;i<no_elements(dig_search);j++){
		    if(strcmp(p,dig_search[j].digital_type) == 0){
		      reg_array[clone_index].digital_type |= dig_search[j].digital_enum;
		      break;
		    }
		  }
		}
		break;
	     
              case RG_LAST:
	      default:
                /*
                    if (skip_flag)
		  break;
                */
		switch(keyword_flag) 
		  {
		    case ADDR_ACTIVE:     /*  Process "ADDRESS:" field text  */
		      save_text(addr_text, line);
		      break;
		    case DATA_ACTIVE:     /*  Process "DATA:" field text  */
		      save_text(data_text, line);
		      /* search for RESERVED register address indication */
		      if ((strstr(line, "RESERVED") != NULL) || (strstr(line, "reserved") != NULL))
			  reg_array[clone_index].reserved = TRUE;
		      break;
		    case DUPDATA_ACTIVE:     /*  Process "DATA:" field text from other register */
		      save_text(data_text, line);
		      break;
		    case NOTE_ACTIVE:     /*  Process "NOTE:" field text  */
		      save_text(note_text, line);
		      blank_line_flag = YES;
		      break;
		    case HIST_ACTIVE:     /*  Process "HISTORY:" field text  */
		      /* if (line[1] != '\0') */
		      save_text(hist_text, line);
		      break;
		    default:    /* blank line */
		      break;
		  }
	    }

	  if (keyword_flag != DUPDATA_ACTIVE) {
	    last_line_position = (int)ftell(rp);    /* record position in file */
	    if (load_line(rp)==0) 
	      {
		copy_count();
		fclose(rp); rp = 0;
		return 0;
	      }
	  } else {
	    last_dupline_position = (int)ftell(drp);    /* record position in file */
	    if (load_line(drp)==0) 
	      {
		copy_count();
		fclose(drp); drp = 0;
		return 0;
	      }
	  }
      }
}


static void processMemoryReg(char* ln) {
int   i;
char* p;
char* l;

  p = strtok_r(ln, " \t\n", &l);

  if (strcmp(p, "MEMORY:")) {error(); return;}

  if (!increment) increment = 0;

  for (i = 0; i < no_elements(memoryReg); i++) {
    
    p = strtok_r(0, " \t\n", &l);  if (!p) break;

    memoryReg[noMemoryReg] = new char[strlen(p) + 1]; strcpy(memoryReg[noMemoryReg], p);
    
    noMemoryReg++;
    }
  }


static void processAltDataReg(char* ln) {
int   i;
char* p;
char* l;
  
  p = strtok_r(ln, " \t\n", &l);

  if (strcmp(p, "ALTDATAREG:")) {error(); return;}

  for (i = 0; i < no_elements(altDataReg); i++) {
    
    p = strtok_r(0, " \t\n", &l);  if (!p) break;

    altDataReg[noAltDataReg] = new char[strlen(p) + 1]; strcpy(altDataReg[noAltDataReg], p);
    
    noAltDataReg++;
    }
  }


static void processIncrement(char* ln) {
char* p;
char* endptr;
char* l;
  
  p = strtok_r(ln, " \t\n", &l);

  if (strcmp(p, "INCREMENT:")) {error(); return;}

  p = strtok_r(0, " \t\n", &l);  if (!p) {error(); return;}

  increment = strtol(p, &endptr, 10);
  }


static void processAutoIncrement(char* ln) {
char* p;
char* endptr;
char* l;
  
  p = strtok_r(ln, " \t\n", &l);

  if (strcmp(p, "AUTOINCREMENT:")) {error(); return;}

  p = strtok_r(0, " \t\n", &l);  if (!p) {error(); return;}

  autoIncrement = strtol(p, &endptr, 10);

  if (increment < autoIncrement) increment = autoIncrement;
  }

/***************************************************************************** */
static void processGlobalReg(char* ln,char *curr_tester)
{
  char* l;
  char* p = strtok_r(ln, " \t\n", &l);
  if (strcmp(p, "GLOBALREAD:")) {error(); return;}
  strcpy(global_read[global_index].reg_name,reg_array[clone_index].reg_id);
  p = strtok_r(0, " \t\n", &l);  if (!p) {error(); return;}
  strcpy(global_read[global_index].func_name,p);
  for (int i = 0; i < NUM_ALT_REG_NAMES  ; i++) {
    p = strtok_r(0, " \t\n", &l);
    if (p)
      strcpy(global_read[global_index].global_reg[i], p);
    else
      strcpy(global_read[global_index].global_reg[i],"FIRST_REG");
  }
  strcpy(global_read[global_index].tester,curr_tester);
  global_index++;
}

/* *****************************************************************************
   Routine: copy_count
   Purpose: Copy board data into link-list area.
   ***************************************************************************** */

void copy_count()
{
    if (a_board->data_stored == 0)
      {
          a_board->reg_count = reg_count;
          a_board->reg_found = reg_found;
          a_board->name_found=name_found;
          a_board->addr_found=addr_found;
          a_board->data_found=data_found;
          a_board->note_found=note_found;
          a_board->data_stored = 1;
      }
}

/* *****************************************************************************
   Routine: free_register
   Purpose: Routine to free memory used for register level text.
   ***************************************************************************** */
 
void free_register()
{
    free_text((struct tc *)addr_text);
    free_text((struct tc *)data_text);
    free_text((struct tc *)note_text);
    free_text((struct tc *)hist_text);
}
 
/* *****************************************************************************
   Routine: free_board_note
   Purpose: Routine to free memory used for board level notes.
   ***************************************************************************** */
 
void free_board_note()
{
    free_text(board_note_text);
    clone_board = 0;  /* turn off INHERIT flag */
}
 
/* *****************************************************************************
   Routine: init_register
   Purpose: Routine to initialize the text area pointers in heap.
   ***************************************************************************** */
 
void init_register()
{
    init_text((struct tc **)&board_note_text);
    init_text((struct tc **)&addr_text);
    init_text((struct tc **)&data_text);
    init_text((struct tc **)&note_text);
    init_text((struct tc **)&hist_text);
}

/* ***************************************************************************** */
