/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: rdbu.c

    Created:  Ed McLaughlin,  Date: Unknown

    Purpose: main module for RDBU (Register Data Base Utility). 
      RDBU has the following commands:

	At entry command line:
		rdbu database <from directory> <to directory>
			copy database and include files to target area.
		rdbu include
			generate tr_reg_names.h, reg_info.c, & reg_limits.cxx.
		rdbu simulator
			generate regsim.h & extreg.h.
		rdbu pcbb
			generate reg_test.h.
		rdbu verilog
			generate regdef.v.
		rdbu manual
			generate reg_manual
			  defaults: 	post_script on
					double_sided pages on
					file compaction on
					all system boards selected

		rdbu text
		        generates a reg_manual in
			ascii format.
                        
                rdbu dr_symbols
                        generates a symbol table for use by the diagnostic read/write tool
                        
                rdbu byRegManual
                        generates a register manual sorted by register name.
			
	At RDBU> prompt: Configuration commands.
		file		output to file.
		display		output to screen.
		post_script	output to file in Postscript format.
		double		output margins in double sided page format.
		compact		compact output display.
		step		step through registers one at a time.

		all		select all boards.
		none		deselect all boards.
		system		select all system level boards.
		bay		select all test bay boards.
		crate		select registers by crate name.
		board		select registers by board name.
		name		select register by register name.
 		number		select register by address.

	At RDBU> prompt: Commands.
		exit		exit program.
		quit		exit program.
		registers	generate register manual.
		index		generate register index.
		status		generate database status report.
		include		see above.
		simulator	see above.
		pcbb		see above.
		verilog		see above.
		format		generate reg format usage report.
		bitclear	generate reg bit field clear signal report.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	11-9-89 .MED. Disected include file generation out and put into include_gen.c
	1-19-90 .MED. Made pass through for lint failures and cleanup of code.
	2-16-90 .MED. Added copy of TSTD board in database mode.
	10-08-92 .JNN. Modified to comply with other module changes
        made for C++ compiler.
        03-05-93 .JNN. Fixed aliased register format display.
        11-04-96 .vas. Added ADDRESS to BOARD keywords (SPR LTXtr08546)
        11-27-96 vas  Added register name alias DEFINE: keyword (SPR LTXtr08879)
        12-13-96 vas  Revised for support short data registers on MM only (SPR LTXtr08407)
        05-12-97 vas  Revised register data field display in reg_manual format (SPR LTXtr08407)
        06-12-97 vas  Added all-pin-write/all-reg-write mods (SPR LTXtr11584)
        02-24-98 vas  Added suppression of reserved register display (SPR LTXtr15461)
        06-15-98 vas  Corrected 'format' command error: Delta MTP (SPR LTXsj21592)
        05-04-00  vas  Added Bytebus Address (SPR LTXun10959)
        08-28-01  vas  Added duplicate data keyword DUPDATA: (SPR LTXun18091)
	06-22-03 BB added stage1_include()

   ***************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <primitives.h>
#include "EV_String.hxx"
#include "rdb_writeByRegMan.hxx"
#include "rdb_writeDrSymbols.hxx"

/* ***************************************************************************** */
/* Global variables 								 */
/* ***************************************************************************** */

int line_num = 0;                   /* line number on output file */
int page_num = 0;                   /* page number on output file */
const char *tester = "";
struct tc * addr_text = NULL;          /* HEAP pointer to address text */
struct tc * data_text = NULL;          /* HEAP pointer to data text */
struct tc * note_text = NULL;          /* HEAP pointer to reg note text */
struct tc * hist_text = NULL;          /* HEAP pointer to history text */
struct tc * board_note_text = NULL;    /* HEAP pointer to board note text */

int post_script_flag = 0;           /* enable postscript file output flag */
int file_open = 0;                  /* variable to notify centering routines if printing to file */
int full_manual = 0;                /* variable to notify page # display about single board files */
int secure_reg = 0;                 /* register security flag */
int do_graph = 0;                   /* graphics include flag */
int sys_bus_type = 0;               /* board system bus type */
char r_w_b = '\0';
boolean short_regs = FALSE;     /* default to long register data only (Delta Series) */
boolean global_read_reg = FALSE; /* default to FALSE */

char  grap_file_name[MAX_GRAP_FILE][MAX_REG_NAME_SIZE];
char  board_name[BOARD_NAME_SIZE] = "";
char  reg_file[50] = "";    /* selected register data file name */
char  pad[80] = "";          /* display pad for centering */

char  line[LINE_SIZE] = "";
unsigned char system_board = '\0';             /* system board vrs. test board */

FILE  *device = NULL;
char *db_path=NULL;
char current_tester[TESTER_NAME_SIZE] = "";
struct global_read_struct global_read[MAX_REG_NUM];
int global_index = 0;

struct alias_struct reg_array[MAX_ALIAS];       /* data for clones in array */
int clone_index = 0;                                /* index into reg_array */
int clone_count = 0;                                /* count of times board is cloned */
int clone_board = 0;                                /* clone flag */

struct define_reg_struct def_reg_array[MAX_ALIAS]; /* data for redefined register names */

llcbde * reg_dir = NULL;
llcbde * reg_cache = NULL;
dir_entry a_reg;
dir_entry * my_entry = NULL;

LinkedList<cntl_data> *rdbu_cntl = NULL;
llcbbd * boards = NULL;      /* thread to the linked list of board entries */
board_data * a_board = NULL;     /* working pointer to an entry in the list */
board_data board;                 /* area for making initial entries for list */
int  n_boards = 0;                  /* number of board entries in the board list */
unsigned int base_address = 0;     /* board base address */
boolean bitclear = FALSE;               /* TRUE = register bit field clear signals are required */
extern FILE *rp;
boolean show_bitcl = FALSE;     /* TRUE = register bit field clear data report */
extern int all_reg_write;       /* non-zero for 'all-reg-write' register */
extern char hw_exception_char;
extern char bba_reg_name[];      // Bytebus register name
boolean bba_reg_def = FALSE;
int bytebus_addr = 0;
void load_control();

/* ***************************************************************************** */
/* File wide defines */
/* ***************************************************************************** */

#define  CMDS_ARRAY_SIZE 29	/* the size of command table */
#define  WT_NAME 20		/* weight of NAME (reg_id) for status report */
#define  WT_BASE 20		/* weight of "base address for status report */
#define  WT_DATA 40		/* weight of DATA field for status report */
#define  WT_NOTE 20		/* weight of NOTE filed for status report */
#define  DIFF_OVERHEAD 12	/* character overhead on diff command */


/* ***************************************************************************** */
/* File wide globals */
/* ***************************************************************************** */

const char *status_head1={"!   Board    Eng.  # of   Reg's  Base     Data   With   Status"};
const char *status_head2={"!   Names    Int.  Reg's  Names  Address  Field  Notes     %"};
const char *index_head = {"! Register        Board  Address   Eng."};
const char *format_head1 = {"! Register   \tBoard\tAddress\t  Format"};
const char *format_head2 = {"! -------- \t-----\t--------  ----------"};

char  reg_name[MAX_REG_NAME_SIZE] = "";
int   noMemoryReg                 = 0;
char* memoryReg[10];
int   noAltDataReg                = 0;
char* altDataReg[10];
int   autoIncrement               = 0;
int   increment                   = 0;


char  disp_command[85] = "";  /* Display command characters */
char  data_dir[LINE_SIZE] = "";
char  cmd_line[255] = "";
char  cmd_arg0[MAX_REG_NAME_SIZE] = "";    /* store command arguments */
char  cmd_arg1[LINE_SIZE] = "";
char  cmd_arg2[LINE_SIZE] = "";
char  dir_path[LINE_SIZE] = "";

int  step_flag = 0;
int  run_index_flag = 0;
int  do_cover_sheet = 0;		/* cover_sheet: YES/NO */
int  dsp_file_flag = 0;		/* display:NO, file:YES */
int  cmd_reg_file = 0;
int  arg_number = 0;		/* indicate the number of command arguments */
int   dp_flag = 0;                  /* This is the display flag. The DPOFF: command
                                   will shut the displaying functions off until
                                   the next DPON: command is generated. */
int   ff_flag = 0;                  /* This is Form Feed flag. default FFON (1)
                                 * FFON set it to be 1, FFOFF set it to be 0 */
int   compact_flag = 0;             /* If display to file is to be compacted to use
                                   the least amount of paper. */
int   double_flag = 0;              /* double sided pages flag */
int   f_position = 0;               /* file position variable */

int  MaxPins = 0;

FILE *fp1 = NULL;



// Format sort order parameter -- Indexed by addr_type, update when addr_type is changed.

const int formatSortOrder[] = {30, 31, 32, 33, 34,  2, 35, 36, 37, 38,  4,  6,  8, 10, 
                               12, 14,  0, 39, 16, 18, 20, 22, 24, 40, 41, 63, 65, 67, 
                               69, 71, 73, 75, 61, 77, 79, 81, 83, 85, 50, 51, 52
                               };



/* ***************************************************************************** */
/* Routine declarations */
/* ***************************************************************************** */

extern void enter_1key_mode();
extern void exit_1key_mode();

int find_register( char *reg_name );
int disp_config_change( const char *message );
void generate_testfiles();

int load_dir();
int help(), file(), display(), step_display(); 
int verilog(), simulator (), compact();
int crater(), name();
int number(), registers(char *);
int status(char *), indexr(char *);
int double_side();


/* ***************************************************************************** */
/* command line structure */
/* ***************************************************************************** */

struct c_str
{
  const char *name;				/* the keyword of a command */
  int  (*fun)(...);
  unsigned char select;			/* 1: select, 0: non select */
  const char *sel_filename;
  int  min_arg;				/* the minimum arguments in command line */
  int  max_arg;
  int  length;				/* required minimum characters for a command */
};

struct c_str cmds[] =
{
  { "help",      (int (*)(...)) help,                0,0,            1,2,1 },    /*  0 */
  { "file",      (int (*)(...)) file,                0,0,            1,2,1 },    /*  1 */
  { "display",   (int (*)(...)) display,             0,0,            1,2,2 },    /*  2 */
  { "step",      (int (*)(...)) step_display,        0,0,            1,2,3 },    /*  3 */
  { "all",       (int (*)(...)) sel_all_boards,      0,0,            1,2,1 },    /*  4 */
  { "none",      (int (*)(...)) desel_all_boards,    0,0,            1,2,2 },    /*  5 */
  { "board",     (int (*)(...)) sel_a_board,         0,cmd_arg1,     1,3,2 },    /*  6 */
  { "crate",     (int (*)(...)) crater,              0,0,            1,3,2 },    /*  7 */
  { "name",      (int (*)(...)) name,                0,0,            1,3,2 },    /*  8 */
  { "number",    (int (*)(...)) number,              0,0,            1,3,2 },    /*  9 */
  { "registers", (int (*)(...)) registers,           1,"reg_manual", 1,2,1 },    /* 10 */
  { "status",    (int (*)(...)) status,              0,"reg_stat",   1,2,3 },    /* 11 */
  { "index",     (int (*)(...)) indexr,              0,"reg_index",  1,2,3 },    /* 12 */
  { "include",   (int (*)(...)) include,             0,0,            1,2,3 },
  { "pcbb",      (int (*)(...)) testreg,             0,0,            1,2,2 },
  { "map",       (int (*)(...)) ::map,               1,"crate_map",  1,2,1 },   //	conflicts with std::map
  { "exit",      (int (*)(...)) ::exit,                0,0,            1,2,1 },
  { "quit",      (int (*)(...)) ::exit,                0,0,            1,2,1 },
  { "verilog",   (int (*)(...)) verilog,             0,0,            1,2,1 },
  { "simulator", (int (*)(...)) simulator,           0,0,            1,2,2 },
  { "compact",   (int (*)(...)) compact,             0,0,            1,2,2 },
  { "system",    (int (*)(...)) sel_sys_boards,      0,0,            1,2,2 },
  { "bay",       (int (*)(...)) sel_bay_boards,      0,0,            1,2,2 },
  { "double",    (int (*)(...)) double_side,         0,0,            1,2,2 },
  { "post",      (int (*)(...)) post_script,         0,0,            1,2,1 },
  { "format",    (int (*)(...)) format,              0,cmd_arg1,     1,3,2 },
  { "bitclear",  (int (*)(...)) display_bit_clear,   0,"bitcl_list", 1,3,2 },
  { "stage1_include",   (int (*)(...)) stage1_include,  0,0,	     1,2,3 },
  { "print_reg_global",   (int (*)(...)) print_reg_global,  0,0,    2,2,3 },
  { "gen_common_reg_file",   (int (*)(...)) gen_common_reg_file,  0,0,2,2,3 }
};

/* ***************************************************************************** */


/* *****************************************************************************
   Routine: commands
   Purpose: Routine to execute user's command.
   ***************************************************************************** */

int commands( int n )
{
    cmd_reg_file = NO;
    if (cmds[n].min_arg<=arg_number && cmds[n].max_arg>=arg_number)
      {
	  if (cmds[n].select) 		/* is this register display ? */
	    apply((int (*)(...))cmds[n].fun,cmds[n].sel_filename);   /*   cmds[n].fun; */
	  else
	    if (cmds[n].sel_filename == 0)
	      cmds[n].fun();
	    else
	      cmds[n].fun(cmds[n].sel_filename);
      }
    else 
      {
	  printf("\n%s: Wrong command argument\n\n", EV_NS(cmd_line));
	  help();
      }
    return(0);
}


/* *****************************************************************************
   Routine: read_init_file
   Purpose: Read a configuration file to initialize tester-specific global variables.
   ***************************************************************************** */

void 
read_init_file ()
{
   if( !tester ) tester = current_tester;
    char buf[255] = "";
    snprintf(buf,sizeof(buf),"%s/%s_rdbu.init",data_dir,tester);

    FILE *fin = fopen (buf, "r");
    if (fin == NULL) {
	printf ("Can't open %s for reading!\n", EV_NS(buf));
	exit(1);
    }

    /* File is ASCII, each line is of the format: NAME VALUE where NAME is the name of a special
       (initializable) variable (there are only a few of these - all listed below). VALUE (taken as
       the string starting with the next non-blank character and extending to the end of the line
       is what NAME should be initialized to. Any '#' and all remaining characters on that line are
       ignored, as are blank lines. */

    char input_line[200 /* arbitrary */ ];	/* line read from file */
    int line_number = 0;

    while (fgets (input_line, sizeof (input_line), fin) != NULL) {	/* Read each line */
	line_number++;
	int char_index = 0;
	for (char_index = 0; input_line[char_index]; char_index++)	/* Blank out comments (if
									   any) */
	    if (input_line[char_index] == '#')
		input_line[char_index] = '\0';

	/* get past white space */
	char_index = 0;
	while ((input_line[char_index] == ' ') || (input_line[char_index] == '\t'))
	    char_index++;
	if ((input_line[char_index] == '\0') || (input_line[char_index] == '\n'))
	    continue;		       /* blank line */

	char name[200];
	int name_index = 0;
	int keep_looping = 1;
	while (keep_looping) {
	    switch (input_line[char_index]) {
	    case ' ':
	    case '\t':
		keep_looping = 0;
		break;
	    case '\0':
	    case '\n':
		printf ("Error in reading %s: line %d is incomplete (has no value)\n", EV_NS(buf), line_number);
		exit (1);
	    default:
		name[name_index++] = input_line[char_index];
		break;
	    }
	    char_index++;
	}			       /* while */
	name[name_index] = '\0';

	/* No scan past white space to next field. */
	while ((input_line[char_index] == ' ') || (input_line[char_index] == '\t'))
	    char_index++;

	/* Treat the rest of the input line as the value field. */
	const char *value = &input_line[char_index];


	/* No decode the variable name and assign the value. */
	if (strcmp (name, "MaxPins") == 0) {
	    MaxPins = atoi (value);
	    if (MaxPins == 0) {
		printf ("Illegal value for %s in %s - value of %s (line %d)\n", EV_NS(name), EV_NS(buf), EV_NS(value), line_number);
		exit (0);
	    }
	}			       /* if MaxPins */
/* Add else if strcmp ( name , "AnotherName")... here to initialize other variables. */

    }				       /* while fgets  -- read each line */
    fclose (fin);
}				       /* read_init_file() */



/* *****************************************************************************
   Routine: init_main
   Purpose: Routine to initialize global variables upon entry into program.
   ***************************************************************************** */

int init_main( int the_argc, const char* the_argv[] )
{
   memset( grap_file_name, 0, sizeof( grap_file_name ));
   memset( board_name, 0, sizeof( board_name ));
   memset( reg_file, 0, sizeof( reg_file ));
   memset( pad, 0, sizeof( pad ));
   memset( line, 0, sizeof( line ));

   memset( reg_array, 0, sizeof( reg_array ));
   memset( def_reg_array, 0, sizeof( def_reg_array ));

   memset( reg_name, 0, sizeof( reg_name ));
   memset( disp_command, 0, sizeof( disp_command ));
   memset( cmd_line, 0, sizeof( cmd_line ));
   memset( cmd_arg0, 0, sizeof( cmd_arg0 ));
   memset( cmd_arg1, 0, sizeof( cmd_arg1 ));
   memset( cmd_arg2, 0, sizeof( cmd_arg2 ));

    //db_path = getenv("RDBU_PATH");		/* get our lookup path */
    //printf(">>RDBU_PATH = %s\n",db_path);
    //if (db_path == NULL)
    //{
     //     db_path = ".";			/* default to user area */
      //    fprintf(stderr," unable to get RDBU_PATH from system. Using user's area as path.\n");
    //}
   

    set_proc_mode(CN_NORMAL);	/* log normal process mode to include generation */
    step_flag = YES;			/* step display */
    compact_flag = ~0;			/* file compaction */
    double_flag = 0;			/* no double-sided pages */
    post_script_flag = 0;			/* no postscript output */
    ff_flag = YES;			/* form feeds */
    dp_flag = YES;			/* displays on */
    run_index_flag = NO;			/* no indexing */
    dsp_file_flag = NO;			/* display to stdout */
    clone_count = 1;			/* normal register clone setup */
    clone_index = 0;
    clone_board = 0;
    full_manual = 0;			/* partial manual enabled */
    do_graph = 0;				/* no graphics include files yet */
    do_cover_sheet = YES;			/* add board cover sheet */
    page_num = 0;
    reg_dir = NULL;
    boards = (llcbbd *)ll_init();


    // Due to FX1 tester type in the LINTEL project
    bool found = false;
    int  cmd   = 0;
    int path_given = 0;
    for( int ii = 1; !found && ( ii < the_argc ); ii++ )
    {
       if( strcmp( the_argv[ii], "-t" ) == 0 ) // found -t is given
       {
          ii++;
          if( ii < the_argc )
          {
             strcpy( current_tester, the_argv[ii] );
             tester = the_argv[ii];
          }
       }
       else
       {
          if( cmd < 1 )
          {
             if( access( the_argv[ii], R_OK ) == 0 )
             {
                strcpy( data_dir, the_argv[ii] );
                path_given = 1;
             }
             else
             {
                strcpy( cmd_arg0, the_argv[ii] );
                cmd++;
             }
          }
          else if( cmd < 2 ) strcpy( cmd_arg0, the_argv[ii] );
          else if( cmd < 3 ) strcpy( cmd_arg1, the_argv[ii] );
          else if( cmd < 4 ) strcpy( cmd_arg2, the_argv[ii] );
          cmd++;
       }
    }
    if( path_given == 0 )
       strcpy( data_dir, dir_path );
    
    arg_number = cmd;

    MaxPins = 0;			/* An obviously wrong value! Relying on
						read_init_file() to establish
						the correct value. */
    // do this in stage 3
    //read_init_file ();

    init_register();			/* initialize link list */


    return(path_given);
}


/* *****************************************************************************
   Routine: load_directory
   Purpose: Routine to load registers from file to link-list and then sort.
   ***************************************************************************** */

int load_directory()
{
    if (reg_dir == NULL)			/* has not been done before */
      {
	  reg_dir = (llcbde *)ll_init();
	  select_all_boards();
	  bapply((int(*)(...))load_dir,NULL, CN_NORMAL); 		/* load each board into reg link list */
	  deselect_all_boards();
	  my_entry = ll_top(reg_dir);
	  ll_sort(reg_dir,0,BOARD_NAME_SIZE+REG_ID_SIZE,5);	/* sort by register */
      }
    return(0);
}


/* *****************************************************************************
   Routine: process_command
   Purpose: Routine to check and process user's command.
   ***************************************************************************** */

int process_command(int enable_help)		/* process command line */
{
    int i,n;

    str_toupper(cmd_arg1);
    str_tolower(cmd_arg0);
    n=strlen(cmd_arg0);
    for (i=0; i<CMDS_ARRAY_SIZE; i++)
      {
	  if(cmds[i].length <= n)
	    if (strncmp(cmds[i].name,cmd_arg0,n) ==0)
	      {
		  commands(i);
		  break;
	      }
      }
    if (i>=CMDS_ARRAY_SIZE)
      {
	  if (enable_help)
	    {
		printf("\n%s: Command not found. Available commands are:\n\n", EV_NS(cmd_line));
		help();
	    }
	  else
	    printf(" Type in \"rdbu help\" for help\n");
      }
    return(0);
}


/* *****************************************************************************
   Routine: generate_manual
   Purpose: routine to generate register manual and TOC from calling command line.
   ***************************************************************************** */

int generate_manual( boolean Text = FALSE )
{
    if ( ! Text ) // Generate a PostScript Register Manual
	{
	    post_script();			/* enable postscript to file */
	    double_side();			/* double sided pages */
	    arg_number = 2;			/* reset argument number to defeat help */
	    strcpy(cmd_arg0,"reg");		/* load command for registers */
	    disp_config_change("Generating register manual to file reg_manual");
	    process_command(0);			/* create register manual */
	    return(0);
	}
    else
	{
	    file();
	    arg_number = 2;			/* reset argument number to defeat help */
	    strcpy(cmd_arg0,"reg");		/* load command for registers */
	    disp_config_change("Generating register manual to file reg_manual");
	    process_command(0);			/* create register manual */
	    return(0);
	}
}


/* *****************************************************************************
   Routine: rdbu
   Purpose: Main entry into RDBU program.
   ***************************************************************************** */

int main( int argc, const char *argv[] )
{
    tester = getenv("TESTER");
    if( tester != NULL )
	    strncpy(current_tester,tester, 10);
    else
	    current_tester[0] = 0;

    EV_String rdbu_path1( getenv( "RDBU_PATH" ));
    int       length       = rdbu_path1.length();
    bool      done_finding = false;
    int       rdbu_at      = -10;
    int       rdbu_index   = 0;
    while( !rdbu_path1.isEmpty() && !done_finding )
    {  // grep the path that is in the build
       EV_String temp_path( rdbu_path1 );
       // find the next "/rdbu_data"
       rdbu_at = temp_path.locate( "/rdbu_data", rdbu_at + 10 );
       if( rdbu_at >= 0 ) // if found the next /rdbu_data
       {  // strip off all other path and see if the path really accessable, if
          // so set dir_path to the path.  If not, find the next path with
          // /rdbu_data.  Do this until accessable path is found or
          // stop when no more path in the environment variable.
          rdbu_index = temp_path.locate( ':', length - rdbu_at, 1 );
          if( rdbu_index >= 0 )
             temp_path.removeHead( rdbu_index + 1 );
          rdbu_index = temp_path.locate( ':' );
          if( rdbu_index >= 0 )
             temp_path.truncate( rdbu_index );
          if( access( temp_path.getSafeString(), R_OK ) == 0 )
          {
             done_finding = true;
             sprintf( dir_path, "%s", temp_path.getSafeString() );
          }
          else if( rdbu_at + 18 > length ) done_finding = true;
       }
       else done_finding = true;
    }

    if( argc >= 1 )
      {						/* process input command line */
         int path_given = init_main( argc, argv );  				/* set initial values to flags */
         if(( path_given == 0 ) && !dir_path[0])
         {
            fprintf( stderr,
                     "ERROR! Using default data directory path, unable to "
                     "access rdbu.cntl\nERROR! Please specify data directory "
                     "path as the first argument\n   Default data directory "
                     "path is %s\n", rdbu_path1.getSafeString() );
            process_command( 1 );
            fflush( stdout );
            exit( ERROR_EXIT );
         }

	  if (strncmp(cmd_arg0,"test",4) == 0)	/* self tests */
	    generate_testfiles();

    	  // open the control file
    	  load_control();

        if((( argc == 2 ) && ( path_given == 1 )) ||
           (( argc == 1 ) && ( path_given == 0 ))) // interractive mode
	  {
	    printf("Type \"help\" for RDBU commands\n\n");
	    fflush ( stdout ); /* to make wrapper work 8-30-93 VG */
	    load_boards(CN_NORMAL); 		/* load boards from boards.dat file */
	    ll_sort(boards,0,BOARD_NAME_SIZE,0);	/* sort boards alphabetically */
	    load_directory();		/* load dir entry */ 
	    
	    for (;;)
	      {
		  printf("RDBU> ");		/* print output prompt */
		  fflush ( stdout ); /* to make wrapper work 8-30-93 VG */
		  cmd_arg1[0]='\0';		/* init the command strings */
		  cmd_arg2[0]='\0';
		  fgets(cmd_line, sizeof(cmd_line), stdin );		/* get the command line */
		  arg_number=sscanf(cmd_line,"%42s %1023s %1023s",cmd_arg0, cmd_arg1, cmd_arg2);
		  process_command(1);		/* process the commands */
		  fflush ( stdout ); /* to make wrapper work 8-30-93 VG */
	      }
	  }
	  else if (strncmp(cmd_arg0,"stage1_inc",10) == 0) /* stage 1 header files */
	  // done in stage 1
	  {
		load_boards(CN_ALL_TESTERS);
			
                ll_sort(boards,0,BOARD_NAME_SIZE,0);	/* sort boards alphabetically */
                select_all_boards();
                file();
                ll_sort(boards,0,BOARD_NAME_SIZE,0);
                process_command(0);			/* process the command */
	  }
	  // done in stage 1
          else if (strncmp(cmd_arg0,"datab",5) == 0)	/* copying database files */
          {
                set_database_path(cmd_arg1,cmd_arg2);	/* set up path */
                load_boards(CN_COPY_DB);		/* cause copy of database files */
                copy_file_over("rdbu_post_header");	/* get the Postscript proloque file */
                copy_file_over("TSTD");		/* get display test board */
                select_all_boards();		/* enable all boards */
                bapply((int(*)(...))load_dir,NULL,CN_COPY_DB);	/* check for graphic include files */
          }
	  else   // stage 3 processing
	  {
		  read_init_file();
	  
	    // done in stage 3
	    if (strncmp(cmd_arg0,"manua",5) == 0)	/* creating postscript register manual */
	    {
                load_boards(CN_NORMAL); 			/* load boards from boards.dat file */
                ll_sort(boards,0,BOARD_NAME_SIZE,0);	/* sort boards alphabetically */
		load_directory();			/* load dir entry */ 
		sel_sys_boards();			/* want system registers only */
		generate_manual();
	    }
          
	  // done in stage 3
          else if (strncmp(cmd_arg0,"text",4) == 0)	/* creating acsii text register manual */
            {
                load_boards(CN_NORMAL); 			/* load boards from boards.dat file */
                ll_sort(boards,0,BOARD_NAME_SIZE,0);	/* sort boards alphabetically */
                load_directory();			/* load dir entry */ 
                sel_sys_boards();			/* want system registers only */
                generate_manual( TRUE );
            }

	    else if (strncmp(cmd_arg0,"gen_common",10) == 0) gen_common_reg_file();
	  else if (strncmp(cmd_arg0,"print_reg",9) == 0) print_reg_global();  
          else if (strcmp(cmd_arg0, "byRegManual") == 0) writeByRegMan();

          else if (strcmp(cmd_arg0, "dr_symbols") == 0) writeDrSymbols();

          else  if( strcmp(cmd_arg0, "include") == 0)
            {
                load_boards(CN_ALL_TESTERS); 		/* load boards from boards.dat file */
                ll_sort(boards,0,BOARD_NAME_SIZE,0);	/* sort boards alphabetically */
                select_all_boards();
                file();
                ll_sort(boards,0,BOARD_NAME_SIZE,0);
                process_command(0);			/* process the command */
            }
          else  if( strcmp(cmd_arg0, "simulator") == 0)
            {
                load_boards(CN_ALL_TESTERS); 		/* load boards from boards.dat file */
                ll_sort(boards,0,BOARD_NAME_SIZE,0);	/* sort boards alphabetically */
                select_all_boards();
                file();
                ll_sort(boards,0,BOARD_NAME_SIZE,0);
                process_command(0);			/* process the command */
            }
          else  if( strcmp(cmd_arg0, "pcbb") == 0)
            {
                load_boards(CN_ALL_TESTERS); 		/* load boards from boards.dat file */
                ll_sort(boards,0,BOARD_NAME_SIZE,0);	/* sort boards alphabetically */
                select_all_boards();
                file();
                ll_sort(boards,0,BOARD_NAME_SIZE,0);
                process_command(0);			/* process the command */
            }

          else 
            {
                load_boards(CN_NORMAL); 		/* load boards from boards.dat file */
                ll_sort(boards,0,BOARD_NAME_SIZE,0);	/* sort boards alphabetically */
                select_all_boards();
                file();
                ll_sort(boards,0,BOARD_NAME_SIZE,0);
                process_command(0);			/* process the command */
            }
	  
	  }
          exit(NORMAL_EXIT);			/* and exit the program */
      }

//    return 0;    //this return is unreachable.
}


/* *****************************************************************************
   Routine: generate_testfiles
   Purpose: Generate include files and register manual using test data base
   	    files (TSTI for include and TSTD for displays).
   ***************************************************************************** */

void generate_testfiles()
{
  load_boards(CN_SELF_TEST); 		/* load test boards only */
  ll_sort(boards,0,BOARD_NAME_SIZE,0);	/* sort boards alphabetically */
  load_directory();		/* load dir entry */ 
  desel_all_boards();		/* start with none */
  sel_a_board("TSTI");		/* select include test board */
  set_proc_mode(CN_SELF_TEST);	/* log self test process to include generation */
  file();			/* output to file */
  stage1_include();		/* generate stage 1 include files */
  include();			/* generate HWP include files */
  simulator();			/* generate register simulator files */
  verilog();			/* generate verilog file */
  testreg();			/* generate PCBB file */
  desel_all_boards();
  sel_a_board("TSTD");		/* select display test board */
  generate_manual();		/* generate reg_manual */
  exit(NORMAL_EXIT);
}


/* *****************************************************************************
   Routine: help
   Purpose: Show user available commands.
   ***************************************************************************** */

int help()
{
  printf("help        displays this list\n");
  printf("exit        terminate the RDBU program.\n");
  printf("quit        terminate the RDBU program.\n");
  printf("\n      I/O Mode Setup Commands:\n\n");
  printf("file        set I/O mode for RDBU to write to files\n");
  printf("step        toggle to set the step display on or off (default on)\n");
  printf("display     set I/O mode for RDBU to write to screen (default)\n");
  printf("compact     toggle to set compaction of the register display to file (default on)\n");
  printf("double      toggle to select double sided page format or not (default off)\n");
  printf("post        toggle to select file output in postscript format (default off)\n");
  printf("\n      Register Selection Commands:\n\n");
  printf("all         generators process all registers\n");
  printf("system      generators process system registers\n");
  printf("bay         generators process test bay registers\n");
  printf("none        clears register selection: generators process no registers (default)\n");
  printf("board xxxx  generators process all registers on xxx\n");
  printf("crate x     generators process all registers in crate x\n");
  printf("name xxx    generators process a register named xxx\n");
  printf("number nnn  generators process a register with address nnn\n");
  printf("\n      Display/File Generator Commands:\n\n");
  printf("registers x generate register display for all selected registers (reg manual)\n");
  printf("            with command argument for \"ADINH\" options (default: ADINH)\n"); 
  printf("status      generate statistics on the completeness of the database\n");
  printf("index       generate the register index report\n");
  printf("stage1_include     generate the tester independent register files for enVision \n");
  printf("gen_common_reg_file generate the VX6 and FX1 common register file \n");
  printf("print_reg_global  generate the global register file \n");
  printf("include     generate the register files for enVision (#include & .cxx files)\n");
  printf("pcbb        generate the reg_test file for the board bring-up utility\n");
  printf("verilog     generate the regdef.v file for Verilog simulator\n");
  printf("simulator   generate the include file for the register simulator\n");
  printf("format xxx  generate a list of format codes and addresses for format name xxx\n");
  printf("bitclear    generate a list of register and bit field clear signal information\n");
  return(0);
}


/* *****************************************************************************
   Routine: disp_config_change
   Purpose: Display config change to user.
   ***************************************************************************** */

int disp_config_change( const char *message )
{
  if (get_proc_mode() == (int)CN_NORMAL)	/* normal processing */
    fprintf(stderr,"    [ %s ]\n", EV_NS(message));
  return(0);
}


/* *****************************************************************************
   Routine: file
   Purpose: Force display output to file.
   ***************************************************************************** */

int file()
{
  dsp_file_flag = YES;
  disp_config_change("Output going to file");
  page_num = 0;
  return(0);
}


/* *****************************************************************************
   Routine: display
   Purpose: Force display output to stdout (screen).
   ***************************************************************************** */

int display()
{
  dsp_file_flag = NO;
  disp_config_change("Output going to screen");
  page_num = 0;
  return(0);
}


/* *****************************************************************************
   Routine: step display
   Purpose: Enable / disable interface to user to step through register displays.
   ***************************************************************************** */

int step_display()
{
  step_flag = ~step_flag;
  if(step_flag==YES)
    disp_config_change("Display register step ON");
  else
    disp_config_change("Display register step OFF");
  return(0);
}


/* *****************************************************************************
   Routine: double_side
   Purpose: Enable / disable double sided pages margin in register manual.
   ***************************************************************************** */

int double_side()
{
  double_flag = ~double_flag;
  if(double_flag)
    disp_config_change("Double sided page manual ON");
  else
    disp_config_change("Double sided page manual OFF");
  return(0);
}


/* *****************************************************************************
   Routine: post_script
   Purpose: Enable / disable register manual generation in Postscript format.
   ***************************************************************************** */

int post_script()
{
  post_script_flag = ~post_script_flag;
  if(post_script_flag)
    {
      if (init_ps_font(1))		/* if all fonts were found */
        disp_config_change("Postscript output selected");
      else
        {
          disp_config_change("Returning to ASCII output");
          post_script_flag = 0;
        }
    }
  else
    disp_config_change("ASCII output selected");
  if (post_script_flag)		/* force output to file */
    file();
  return(0);
}


/* *****************************************************************************
   Routine: compact
   Purpose: Enable / disable register manual compaction.
   ***************************************************************************** */

int compact()
{
  compact_flag = ~compact_flag;
  if(compact_flag)
    disp_config_change("Display compaction to register file on");
  else
    disp_config_change("Display compaction to register file off");
  return(0);
}


/* *****************************************************************************
   Routine: crater
   Purpose: Find and mark registers by crate name.
   ***************************************************************************** */

int crater()
{
  int i,n;
  
  my_entry = ll_top(reg_dir);
  n=ll_size(reg_dir);
  for (i=1;i<n;i++)
    {
      if ( strcmp(cmd_arg1, my_entry->crate) == 0)   
	my_entry->select = YES;
      my_entry = ll_next(reg_dir);
    }
  return(0);
}


/* *****************************************************************************
   Routine: find_register
   Purpose: Routine to lookup register in link-list by name.
   ***************************************************************************** */

int find_register( char *reg_name_local )
{
  int i,n;
  
  my_entry = ll_top(reg_dir);
  n=ll_size(reg_dir);
  for(i=0; i<n; i++) 
    {
      if (strcmp(reg_name_local, my_entry->symbol)==0)
      {
	//printf("Found register : %s matches %s\n",reg_name_local,my_entry->symbol);
	return(1);				/* register found */
      }
      my_entry = ll_next(reg_dir);
    }
  return (0);					/* register not found */
}


/* *****************************************************************************
   Routine: name
   Purpose: Find and mark a register by register name.
   ***************************************************************************** */

int name()
{
  if (find_register(cmd_arg1))
    my_entry->select = YES;
  do_cover_sheet = NO;	/* turn off cover_sheet routine */
  return(0);
}


/* *****************************************************************************
   Routine: number
   Purpose: Find and mark a register by register number.
   ***************************************************************************** */

int number()
{
  int i,n;
  unsigned int m;
  
  sscanf(cmd_arg1,"%x",&m);  //SPR 161389
  my_entry = ll_top(reg_dir);
  n=ll_size(reg_dir);
  for(i=0; i<n; i++) 
    {
      if (m== my_entry->base_add)
	my_entry->select=YES;
      my_entry = ll_next(reg_dir);
    }
  do_cover_sheet = NO;	/* turn off cover_sheet routine */
  return(0);
}


/* *****************************************************************************
   Routine: coversheet
   Purpose: Per board entry into board coversheet routines.
   ***************************************************************************** */

int cover_sheet ( const char *file_name )        /* output file name */
{
  int cont;
  
  if (do_cover_sheet)				/* if cover_sheet requested */
    {
      screen_file(file_name);			/* make display decision */
      display_board_note();			/* display our data */
      if ((dsp_file_flag==NO) && (step_flag==YES))	/* interface with user */
        {
          printf ("\nPress \"Esc\" or \"e\" to exit, \"Others\" to next > ");
          enter_1key_mode();
          cont = getc (stdin);
          exit_1key_mode();
          printf ("\n\n");
          if (cont == 'e' || cont == '\033')
            return (1);
        }
      if((ff_flag==YES) && (compact_flag == 0))
        fprintf(device,"\f");
    }
  else do_cover_sheet = YES;			/* turn cover_sheet back on */
  return (0);
}


/* *****************************************************************************
   Routine: registers
   Purpose: Per register entry into register display routines.
   ***************************************************************************** */

int registers( char *reg_filename)
{
  int c;
  
  if (clone_board) return 0;
  screen_file(reg_filename);
  if(strlen(cmd_arg1)==0)
    display_register(device,disp_command);
  else
    display_register(device,cmd_arg1);
  if (dsp_file_flag==NO) {
    
    if (step_flag==YES) {
      printf("\nPress \"Esc\" or \"e\" to exit, \"Others\" to next > ");
      /*			one_key_init();	*/	/* initial to one key input */
      enter_1key_mode();
      c=getc(stdin);
      exit_1key_mode(); 
      /*			one_key_rest(); */		/* retore to normal */
      printf("\n\n");
      if (c== 'e' || c=='') 
	return 1;
    }
    return 0;
  }
  return 0;
}


/* *****************************************************************************
   Routine: status
   Purpose: Database status generator for management.
   ***************************************************************************** */

static struct {
    addr_types Type;
    const char *Name;
} evFmtDisp[] = {
    { FMT1,	"FMT1" },
    { FMT2,	"FMT2" },
    { FMT4,	"FMT4" },
    { FMT8,	"FMT8" },
    { FMT16,	"FMT16" },
    { FMT32,	"FMT32" },
    { FMT64,	"FMT64" },
    { FMT128,	"FMT128" },
    { FMT256,	"FMT256" },
    { FMT512,	"FMT512" },
    { FMT1024,	"FMT1024" },
    { FMT2048,	"FMT2048" },
    { FMT0,	"FMT0" }
};


int status( char *status_filename)
{
    int i,t;
    int status_value;
    int system_stat = 0;
    int testbay_stat = 0;
    int system_count = 0;
    int testbay_count = 0;

    screen_file(status_filename);
    a_board = ll_top(boards);
    fprintf(device,"!   DATE:      %s  \n\n", EV_NS(time_str()));
    fprintf(device,"%s\n%s\n\n", EV_NS(status_head1),EV_NS(status_head2));
    int NumRegs = 0;

    for(i=0; i<n_boards; i++)
      { 
	  if (a_board->reg_count < 0) 			/* ignore software test board */
	    {
		fprintf(device,"%2d. %-6s   %s   ", (i+1),EV_NS(a_board->name),EV_NS(a_board->eng));
		fprintf(device,"%4d   %4d   %4d     %4d   %4d     N/A\n",0,0,0,0,0);
	    }
	  else
	    {
		t = 100;
		if (a_board->reg_count) 
		  t=a_board->reg_count;
		NumRegs += a_board->reg_found;
		status_value = (WT_NAME*a_board->reg_found + WT_BASE*a_board->addr_found + WT_DATA*a_board->data_found + WT_NOTE*a_board->note_found)/t;

		fprintf(device,"%2d. %-6s   %s   ", (i+1),EV_NS(a_board->name),EV_NS(a_board->eng));
		fprintf(device,"%4d   %4d   %4d     %4d   %4d   %4d%%",
			a_board->reg_count,a_board->reg_found,a_board->addr_found,
			a_board->data_found,a_board->note_found,status_value);
		if(status_value>100)
		  {
		      fprintf(device,"    *** warning: over 100%%");
		      status_value = 100;
		  }
		fprintf(device,"\n");
		if (a_board->name[4] == 't')
		  {
		      testbay_stat += status_value;
		      testbay_count++;
		  }
		else
		  {
		      system_stat += status_value;
		      system_count++;
		  }
	    }		/* else (if a_board->reg_count < 0) */
	  a_board = ll_next(boards);
      }		/* for each board */
    if (system_stat)
      system_stat /= system_count;
    if (testbay_stat)
      testbay_stat /= testbay_count;
    fprintf (device,"\n");
    if (system_count)
      fprintf (device,"      **      SYSTEM BOARDS are %3d%% complete!     **\n",system_stat);
    if (testbay_count)
      fprintf (device,"      **     TESTBAY BOARDS are %3d%% complete!     **\n",testbay_stat);
    printf("\n"); 

    int FmtCount[REG_DEF];
    memset (FmtCount, char (0), sizeof (FmtCount));
 
    my_entry = ll_top(reg_dir);
    int num_reg = ll_size(reg_dir);
    int num_counted = 0;
    int ii = 0;
    for(ii=0; ii < num_reg; ii++) {
	int atype = my_entry -> pin_type;
	if ((atype >= 0) && (atype < REG_DEF)) {
	    FmtCount[atype]++;
	    num_counted++;
	}
      	my_entry = ll_next(reg_dir);
    }
    fprintf (device, "Register Format usage counts. All registers = %d (%d).\n", num_counted, NumRegs);
    for (ii = 0; ii < sizeof (evFmtDisp) / sizeof (evFmtDisp[0]); ii++)
	fprintf (device, "    %-8s: %d\n", evFmtDisp[ii].Name, FmtCount[evFmtDisp[ii].Type]);

    return(0);
}


void run_index()
{
    dir_entry * cmp_entry;
    int reg_num;
    int my_cnt;
    int cmp_cnt;

    reg_num = ll_size(reg_dir);
    
    if(run_index_flag==NO)
      {
	run_index_flag = YES;

	my_entry = ll_top(reg_dir);
	for (my_cnt = 0; my_cnt < reg_num; my_cnt++)
	  {
	      cmp_entry = ll_top(reg_dir);
	      for (cmp_cnt = 0; cmp_cnt < reg_num; cmp_cnt++)
		{
		    if (cmp_cnt != my_cnt)
		      if(strcmp(cmp_entry->symbol,my_entry->symbol)==0)
			my_entry->dup_flag = YES;
		    cmp_entry = cmp_entry->next;
		}
	      my_entry = my_entry->next;
	  }
    }
}


/* *****************************************************************************
   Routine: indexr
   Purpose: Index display generation.
   ***************************************************************************** */

int indexr( char *index_filename)
     
{
    int reg_num;
    int my_cnt;

    screen_file(index_filename);
    run_index();

    reg_num = ll_size(reg_dir);
    my_entry = ll_top(reg_dir);

    fprintf(device,"! DATE:      %s  \n\n", EV_NS(time_str()));
    fprintf(device,"%s\n\n", EV_NS(index_head));

    for (my_cnt = 0; my_cnt < reg_num; my_cnt++)
      { 
	  if(my_entry->select == YES)
	    {
		fprintf(device,"  %-15s %-6s $%-8X %s", EV_NS(my_entry->symbol),
			EV_NS(my_entry->board),my_entry->base_add,EV_NS(my_entry->eng_init)); 
		if(my_entry->dup_flag==YES)
		  fprintf(device,"    DUPLICATE REGISTER ***");
		fprintf(device,"\n");
	    }
	  my_entry = ll_next(reg_dir);
      } 
    fprintf(device,"\n");
    fclose(fp1); fp1 = 0;
    return(0);
}


/* *****************************************************************************
   Routine: format
   Purpose: format display generation.
   ***************************************************************************** */

void format ( char * sel_fmt)
{
    dir_entry * fmt_entry;

    ll_sort(reg_dir,0,0,4);
    run_index();

    printf("! DATE:      %s  \n\n", EV_NS(time_str()));
    printf("%s\n", EV_NS(format_head1));
    printf("%s\n", EV_NS(format_head2));

    fmt_entry = ll_top(reg_dir);

    while (fmt_entry != NULL)
      {
	  if (fmt_entry->select)
	    if ((strncmp(sel_fmt,fmt_entry->format,6) == 0)
		|| (((strncmp(sel_fmt,"TPA",3) == 0) || (strncmp(sel_fmt,"SWT",3) == 0)) &&
		    (strncmp(sel_fmt,fmt_entry->format,3) == 0))
		|| (strncmp(sel_fmt,"ALL",3) == 0))
	      {
		  if (fmt_entry->bd_sys_bus_type == 7)  /* FUSION Digital Bus */
		      printf("  %-11s\t%-6s\t%08x  %s", EV_NS(fmt_entry->symbol),
			 EV_NS(fmt_entry->board),(fmt_entry->base_add & 0x00FFFFFF),EV_NS(fmt_entry->format));
		  else
		      printf("  %-11s\t%-6s\t%04x\t %s", EV_NS(fmt_entry->symbol),
			 EV_NS(fmt_entry->board),(fmt_entry->base_add & 0x0000FFFF),EV_NS(fmt_entry->format));
		  if(fmt_entry->dup_flag==YES)
		    printf("\t*** DUPLICATE REGISTER ***");
		  printf("\n");
	      }
	  fmt_entry = ll_next(reg_dir);
      }
    printf("\n");
    ll_sort(reg_dir,0,BOARD_NAME_SIZE+REG_ID_SIZE,5);
}


/* *****************************************************************************
   Routine: display_bit_clear
   Purpose: Per register display of bit field clear data.
   ***************************************************************************** */

void display_bit_clear (char *reg_filename)
{
    int ii,size,board_loaded {0};
    int not_first_time;
    char save_board[BOARD_NAME_SIZE];

    show_bitcl = TRUE;           /* set bit field reset report mode */
    screen_file(reg_filename);
    strcpy (save_board,"xxxx");				/* init save board */
    not_first_time = 0;					/* start of loop */
    do_graph = 0;						/* start with graphics off */
    my_entry = ll_top(reg_dir);    	/* point to first board in list */
    size = ll_size(reg_dir);
    for (ii  =0; ii < size; ii++) {			/* loop on all boards in list */
      a_board = ll_top(boards);
      while ((strncmp(a_board->name,my_entry->board,5) != 0) && (a_board != NULL))
	a_board = ll_next(boards);
	  
      if ((my_entry->select == YES) && (!my_entry->reg_def))  { /* is it a selected board (and not an alias register)? */
	if (strcmp(save_board,my_entry->board) != 0) {	/* board has changed */
	  board_loaded  = 0;			/* force load of next board */
	}
	if (board_loaded == 0) {		/* if board isn't loaded */
	  if (not_first_time) {
	    fclose (rp); rp = 0;       			/* close output file */
	    free_board_note();			/* free dynamic memory */
	  }
	  else not_first_time = 1;			/* don't do these again */
	  board_loaded = load_board(my_entry->board,CN_NORMAL);    	/* found it, load header */
	  strcpy(save_board,my_entry->board);	/* save this for compare */
	}
	rewind(rp);					/* get to beginning of file */
	fseek(rp,my_entry->file_position,SEEK_SET);	/* move to this register */
	board_loaded = load_line(rp);			/* ready for load_register */
	board_loaded = load_register(CN_NORMAL);	/* get all our data */
	display_reset(device);
	free_register();				/* free up dynamic memory */
      }
      my_entry = ll_next(reg_dir); 	/* point to next */
    }
    fclose(fp1); fp1 = 0;
    show_bitcl = FALSE;           /* reset bit field reset report mode */
}


/* *****************************************************************************
   Routine: load_dir
   Purpose: Routine to transfer register info from global variables to link-list.
   ***************************************************************************** */

int load_dir() {

    strncpy(a_reg.board, a_board->name, BOARD_NAME_SIZE);
    strncpy(a_reg.symbol, reg_array[clone_index].reg_id, 15);
    strncpy(a_reg.title, reg_name, MAX_NAME_SIZE);
    a_reg.base_add=reg_array[clone_index].reg_number;
    strncpy(a_reg.eng_init, a_board->eng, 3);
    strncpy(a_reg.crate, a_board->crate, 10);
    a_reg.dup_flag =NO;
    a_reg.pin_type = reg_array[clone_index].addr_type;
    a_reg.fmtSortKey = formatSortOrder[a_reg.pin_type];
    a_reg.per_tpa = reg_array[clone_index].slots_per_tpa;
    strncpy(a_reg.disp_comm, disp_command, sizeof(a_reg.disp_comm));
    strncpy(a_reg.addr_field, reg_array[clone_index].addr_field, 8);
    a_reg.select=NO;
    a_reg.system_board = system_board;
    a_reg.page_num = 0;		/* init at zero */
    strcpy(a_reg.board_title, a_board->description);
    a_reg.file_position = f_position;	/* file position variable */
    process_data_keys(0);
    a_reg.secure_reg = secure_reg;
    a_reg.bd_sys_bus_type = sys_bus_type;
    a_reg.bd_base_add = reg_array[clone_index].bd_base_add;
    a_reg.offset = reg_array[clone_index].offset;
    a_reg.size = reg_array[clone_index].size;
    a_reg.rd_wr = r_w_b;
    a_reg.all_reg_wr = all_reg_write;
    strcpy(a_reg.format, reg_array[clone_index].reg_format);
    a_reg.hw_exception_char = hw_exception_char;
    a_reg.reg_def = reg_array[clone_index].reg_def;
    strcpy(a_reg.base_reg, def_reg_array[clone_index].base_reg);
    strcpy(a_reg.board_name, def_reg_array[clone_index].board_name);
    strcpy(a_reg.bb_reg_name, bba_reg_name);
    a_reg.bytebus_addr = bytebus_addr;
    a_reg.bba_reg_def = bba_reg_def;
    a_reg.display_def = def_reg_array[clone_index].board_def;
    a_reg.reserved = reg_array[clone_index].reserved;
    strcpy(a_reg.rev_date, rev_date);

    ll_bot(reg_dir);
    ll_data(reg_dir, &a_reg);
    return(0);
}


/* *****************************************************************************
   Routine: command_used
   Purpose: Check if the present command is a perticular command.
   ***************************************************************************** */

int command_used ( const char *theFile, const char *command_name)
{
  int ii,nn;

  nn = strlen (command_name);
  for (ii=0; ii<CMDS_ARRAY_SIZE; ii++) 
    {
      if(cmds[ii].length <= nn)
        if (strncmp(cmds[ii].name,command_name,nn) == 0)
          {
            if (strncmp (theFile,cmds[ii].sel_filename,6) == 0)
              return (1);
            break;
          }
    }
  return (0);
}


/* *****************************************************************************
   Routine: screen_file
   Purpose: This routine is used to set the output device to be a file or stdout.
   ***************************************************************************** */

int screen_file( const char *device_filename )
{
    if (cmd_reg_file==NO)
      if(dsp_file_flag==YES)
	{
	    fp1 = open_output_file(device_filename);
	    device = fp1; 
	    file_open = 1;
	    if (post_script_flag)
	      if (command_used (device_filename,"registers"))
		post_script_open ();
	}
      else
	{
	    device = stdout;
	    file_open = 0;
	}
    cmd_reg_file=YES;
    return(0);
}


/*-------------------------------------------
        tr_fail_assert()
  -------------------------------------------*/
 /* Supply a local version of this error handler. For most of
        Trillium software, a version of this routine is used
        from the runtime library. However, this program is
        built before the runtime library, therefore a local
        version is required.
        DVO - 12/7/89
*/

void
tr_fail_assert ( const char *assertion, const char *filename, int linenumber)
{
    fprintf (stderr, "Internal error: Failed assert(%s) on line %d of %s.\n", 
             EV_NS(assertion), linenumber, EV_NS(filename));
    exit (1);
}				/* tr_fail_assert() */



// load the control file which contains conrol info
// data is put into the rdbu_cntl linked list
void load_control()
{
  FILE *fp = NULL;
  char *file = NULL;
  const char *file_name = "rdbu.cntl";
  char buf1[32];
  char buf2[32];
  char buf3[255];
  int lix;
  
  rdbu_cntl =  new LinkedList<cntl_data>(); 

  snprintf(buf3,sizeof(buf3),"%s/%s",data_dir,file_name);

  //if ((file = tr_find_file (db_path,file_name)) == NULL)
  //{
//	fprintf(stderr," ERROR! unable to find %s\n", EV_NS(file_name));
//	fprintf(stderr," searched %s\n", EV_NS(db_path));
//	fprintf(stderr," exiting program!\n");
//	exit(ERROR_EXIT);
 // }
  fp = fopen(buf3,"r");

  if( fp != NULL )
  {
    while (load_line(fp))
    {
      if (sscanf (line,"%31s %31s %n",buf1,buf2,&lix) == 2)
      {
  	   cntl_data *data = new cntl_data();
	   if( strcmp(buf1,"Tester") == 0)
	       strcpy(data->tester,buf2);

	   rdbu_cntl->append(data);
      }
      else
	      fprintf(stderr," Line format error on rdbu.cntl, expecting 2 tokens\n");
    }
  }
  else 
  {
	fprintf(stderr," ERROR! unable to open %s\n", EV_NS(buf3));
	fprintf(stderr,"ERROR! First argument should be data dir path:   %s\n",EV_NS(dir_path));
	fprintf(stderr,"Command:   rdbu %s %s\n",EV_NS(dir_path),EV_NS(data_dir));
	fprintf(stderr," exiting program!\n");
	exit(ERROR_EXIT);
  }
}
