/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: load_boards.c

    Created:  Ed McLaughlin,  Date 2-10-89

    Purpose:  This program is part of the register data base utility.
     It load the contents of the 'boards.dat' file. Each entry (line)
     is loaded in to the 'board' struct. Each instance of a board is
     threaded onto a list, using the link_list utility.  The list is
     sorted by board name.

    File syntax:
     Comment lines start with a '!'.
     Each data line has 3 fields, engineers initials, board name, and 
     board description.  
     The initials are 2 upper case characters.
     The board name is always 4 upper characters.
     The board description is free form text, 60 characters max.


    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	1-9-90 .MED. Added system copy of database files for "rdbu database" command.
	1-19-90 .MED. Fixed lint error and cleaned up code.
	10-08-92 .JNN. Modified to support the C++ compiler.
        08-28-01  vas  Added duplicate data keyword DUPDATA: (SPR LTXun18091)
        12-08-96 .vas. Revised for support short data registers on MM only (SPR LTXtr08407)

   ***************************************************************************** */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <reg_dat.h>
#include <signal.h>

#define MAX_BUFFER 400

char to_file_path[MAX_BUFFER];
char from_file_path[MAX_BUFFER];

extern char cmd_arg1[];
extern int line_no;
extern FILE *rp;
extern boolean short_regs;             /* enable short data register read/write primitives */
extern char data_dir[];
extern char current_tester[];

/* ***************************************************************************** */
/* ***************************************************************************** */

void lb_error(char * file, const char * message)
{
  fprintf(stderr,"ERROR - %s [%s.%d]\n", EV_NS(message),EV_NS(file),line_no);
}

/* *****************************************************************************
   Routine: load_boards
   Purpose: To open board selection file (boards.dat) and load board names,
	    descriptions, crate, and responsible engineer's initials into
	    the board link list (board pointer). This routine will also copy
	    the individual board files to the target area via the "rdbu database"
 	    command. This is used by the SAD system only.
   ***************************************************************************** */

void load_boards(control_process proc_control)
{
    char unix_command[MAX_BUFFER];
    char buff1[MAX_BUFFER/2];
    char buff2[MAX_BUFFER/2];
    char buff3[MAX_BUFFER/2];
    int file_error,lix;
    char *file_area=NULL;
    char *buf = NULL;
    boolean done = 0;
    boolean first = 1;
    char file_name[255] = "\0";
    char str2[] = "_boards.dat";

    while (!done)
    {

      if(( proc_control == CN_ALL_TESTERS ) || ( proc_control == CN_COPY_DB ))
      {
	cntl_data *cd = NULL;
	if(first) 
	{
	  cd = rdbu_cntl->top();
	  first = 0;
	}
	else
	  cd = rdbu_cntl->next();

	if( cd == NULL ) break;


        buf = cd->tester;
      }
      else
      {
        buf = current_tester; //getenv("TESTER");   
      }

      strcpy(board.tester,buf);

      sprintf(file_name,"%s%s",buf,str2);
      file_area = file_name;
      //strcpy(file_name,buf);
      //strcat(file_name,str2);    


    if (proc_control == CN_COPY_DB)		/* if processing the database */
      {
	  snprintf(unix_command,sizeof(unix_command),"%s/%s", EV_NS(to_file_path),EV_NS(file_name));
	  if (!(rp = fopen(unix_command,"r")))	/* error opening file */
	    {
		fprintf(stderr,"CRITICAL ERROR: unable to open %s\n", EV_NS(unix_command));
		fprintf(stderr,"exiting program!\n");
		exit(ERROR_EXIT);
	    }
      }
    else  // load up the data from the boards file
      {
	      sprintf(file_name,"%s/%s%s",data_dir,buf,str2);
	  //if ((file_area = tr_find_file (db_path,file_name)) == NULL)
	   // {
	//	fprintf(stderr," ERROR! unable to find %s\n", EV_NS(file_name));
	//	fprintf(stderr," searched %s\n", EV_NS(db_path));
	//	fprintf(stderr," exiting program!\n");
	//	exit(ERROR_EXIT);
	 //   }
printf("OPENING FILE %s\n",file_area);
	  rp = fopen(file_area,"r");
      }

    board.data_stored = 0;
    if (proc_control == CN_SELF_TEST)		/* loading self test boards */
      {
	  strcpy(board.eng,"MD");
	  strcpy(board.crate,"M");
	  board.system_board = NO;
	  board.select = '=';
	  strcpy(board.name,"TSTI");
	  strcpy(board.description,"Include test registers");
	  ll_data(boards,&board);
	  strcpy(board.name,"TSTD");
	  strcpy(board.description,"Display test registers");
	  ll_data(boards,&board);
	  n_boards = ll_size(boards);
	  fclose(rp); rp = 0;
	  return;
      }
    line_no = 0;
    while (load_line(rp))
      {
	  if (sscanf (line,"%199s %199s %199s %n",buff1,buff2,buff3,&lix) == 3)
	    {
		/* check sizes and copy strings to board structure */
		if (strlen(buff1) < sizeof(board.eng)) strcpy(board.eng,buff1); else lb_error(file_area,"Engineer initials too long");
		if (strlen(buff2) < sizeof(board.crate)) strcpy(board.crate,buff2); else lb_error(file_area,"Crate name too long");
		if (strlen(buff3) < sizeof(board.name)) strcpy(board.name,buff3); else lb_error(file_area,"Board name too long");
		str_toupper (board.eng);		/* make fields upper case */
		str_toupper (board.crate);
		str_toupper (board.name);
		if (board.name[4] == 't')		/* if test bay board */
		  board.system_board = NO;
		else
		  board.system_board = YES;		/* system level board */

                if (strcmp(board.name, "ABIT") == 0)    /* key short registers to MM ABIT board */
                   short_regs = TRUE;

		board.select = '=';
		if(lix > sizeof(line)/sizeof(*line)) return;
		if (strlen(&line[lix]) < sizeof(board.description))
		  strcpy(board.description,&line[lix]);
		else
		  lb_error(file_area,"description too long");
//		board.description[strlen(board.description)-1] = '\0';	/* remove CR */
		ll_data(boards,&board);
		if (proc_control == CN_COPY_DB)	/* if copying database files to target area */
		  {
		      /* create copy command */
		      snprintf(unix_command,sizeof(unix_command),"cp -p %s/%s %s/.", EV_NS(from_file_path),EV_NS(board.name),EV_NS(to_file_path));


             
              file_error = system(unix_command);
		      

              if (!file_error)
			{				/* if copy succeeded, un-write protect file */
			    snprintf(unix_command,sizeof(unix_command),"chmod +w %s/%s", EV_NS(to_file_path),EV_NS(board.name));
                file_error = system(unix_command);
			}
		  }		/* if proc_control == CN_COPY_DB */
	    }		/* if sscanf == 3 */
	    else
	      lb_error(file_area,"Bad line format");
      }			/* while load_line() */
    n_boards = ll_size(boards);
    fclose(rp); rp = 0;

    if(!(( proc_control == CN_ALL_TESTERS ) || (proc_control == CN_COPY_DB ))) break;


    } // !done
}

/* *****************************************************************************
   Routine: copy_file_over
   Purpose: To copy a required graphics input file over to target area.
   ***************************************************************************** */

void copy_file_over(const char * the_file)
{
  char unix_command[MAX_BUFFER];
  int file_error;

  snprintf(unix_command,sizeof(unix_command),"cp -p %s/%s %s/.", EV_NS(from_file_path),EV_NS(the_file),EV_NS(to_file_path));
  file_error = system(unix_command);
  if (!file_error)			/* if copy worked then un-write protect file */
    {
      snprintf(unix_command,sizeof(unix_command),"chmod +w %s/%s", EV_NS(to_file_path),EV_NS(the_file));
      file_error = system(unix_command);
    }
}

/* *****************************************************************************
   Routine: set_database_path
   Purpose: Routine to define the from and to database paths for copying the
	    database files during the SAD build.
   ***************************************************************************** */

void set_database_path(char * from_path,char * to_path)
{
  if ((from_path[0] != '\0') && (to_path[0] != '\0'))	/* not NULL paths */
    {
      if ((strlen(from_path) >= sizeof(from_file_path)) || (strlen(to_path) >= sizeof(to_file_path)))
        {
          fprintf(stderr,"Database from or to path too long .. exiting program!\n");
          exit(ERROR_EXIT);
        }
      strcpy(from_file_path,from_path);			/* get from path */
      strcpy(to_file_path,to_path);			/* get to path */
    }
  else
    {
      printf("Correct usage is \"rdbu database <from path> <to path>\"\n");
      exit(FAILING_EXIT);
    }
}

/* *****************************************************************************
   Routine: select_sys_boards
   Purpose: Routine to select all system boards in the board link-list.
   ***************************************************************************** */

void select_sys_boards()
{
  int ii;

  a_board = ll_top(boards);
  for (ii=1;ii<=n_boards;ii++)
    {
      if (a_board->system_board)
        a_board->select = 1;
      else
        a_board->select = 0;
      a_board = ll_next(boards);
    }
  full_manual = 1;
}

/* *****************************************************************************
   Routine: sel_sys_boards
   Purpose: Routine to select all system registers in the register link-list.
   ***************************************************************************** */

void sel_sys_boards()
{
  int ii,size;

  my_entry = ll_top(reg_dir);
  size=ll_size(reg_dir);
  for (ii=0; ii<size; ii++) 
    {
      if (my_entry->system_board)
        my_entry->select=YES;
      else
        my_entry->select=NO;
      my_entry = ll_next(reg_dir);
    }
  select_sys_boards();
}

/* *****************************************************************************
   Routine:
   Purpose: Routine to select all testbay boards in the board link-list.
   ***************************************************************************** */

void select_bay_boards()
{
  int ii;

  a_board = ll_top(boards);
  for (ii=1;ii<=n_boards;ii++)
    {
      if (a_board->system_board)
        a_board->select = 0;
      else
        a_board->select = 1;
      a_board = ll_next(boards);
    }
  full_manual = 1;
}

/* *****************************************************************************
   Routine: sel_bay_boards
   Purpose: Routine to select all testbay registers in the register link-list.
   ***************************************************************************** */

void sel_bay_boards()
{
    int ii,size;

    my_entry = ll_top(reg_dir);
    size=ll_size(reg_dir);
    for (ii=0; ii<size; ii++) 
      {
	  if (my_entry->system_board)
	    my_entry->select=NO;
	  else
	    my_entry->select=YES;
	  my_entry = ll_next(reg_dir);
      }
    select_bay_boards();
}

/* *****************************************************************************
   Routine: select_all_boards
   Purpose: Routine to select all boards in the board link-list.
   ***************************************************************************** */

void select_all_boards()
{
    int ii;

    a_board = ll_top(boards);
    for (ii=1;ii<=n_boards;ii++)
      {
	  a_board->select = 1;
	  a_board = ll_next(boards);
      }
    full_manual = 1;
}

/* *****************************************************************************
   Routine: sel_all_boards
   Purpose: Routine to select all registers in the register link-list.
   ***************************************************************************** */

void sel_all_boards()
{
    int ii,size;

    my_entry = ll_top(reg_dir);
    size=ll_size(reg_dir);
    for (ii=0; ii<size; ii++) 
      {
	  my_entry->select=YES;
	  my_entry = ll_next(reg_dir);
      }
    select_all_boards();
}

/* *****************************************************************************
   Routine: deselect_all_boards
   Purpose: Routine to de-select all boards in the board link-list.
   ***************************************************************************** */

void deselect_all_boards()
{
    int ii;

    a_board = ll_top(boards);
    for (ii=1;ii<=n_boards;ii++)
      {
	  a_board->select = 0;
	  a_board = ll_next(boards);
      }
    full_manual = 0;
}

/* *****************************************************************************
   Routine: desel_all_boards
   Purpose: Routine to de-select all registers in the register link-list.
   ***************************************************************************** */

void desel_all_boards()
{
    int ii,size;

    my_entry = ll_top(reg_dir);
    size=ll_size(reg_dir);
    for (ii=0; ii<size; ii++) 
      {
	  my_entry->select=NO;
	  my_entry = ll_next(reg_dir);
      }
    deselect_all_boards();
}

/* *****************************************************************************
   Routine: select_a_board
   Purpose: Routine to mark a specified board in the board link-list.
   ***************************************************************************** */

int select_a_board(const char * bd_name)
{
    int ii;

    deselect_all_boards();
    a_board = ll_top(boards);
    for (ii=1;ii<=n_boards;ii++)
      {
	  if ( strncmp( bd_name, a_board->name, BOARD_NAME_SIZE ) == 0)   
	    {
		a_board->select = 1;
		return(0);
	    }
	  a_board = ll_next(boards);
      }
    fprintf(stderr,"\nBoard: %s cannot be found \n\n", EV_NS(bd_name));
    return(1);
}

/* *****************************************************************************
   Routine: sel_a_board
   Purpose: Routine to mark all registers of a specified board in register link-list.
   ***************************************************************************** */

void sel_a_board(const char * bd_name)
{
    int ii,size;

    desel_all_boards();
    my_entry = ll_top(reg_dir);
    size=ll_size(reg_dir);
    for (ii=0; ii<size; ii++) 
      {
	  if ((strcmp(cmd_arg1,my_entry->board)==0) || (strcmp(bd_name,my_entry->board)==0))
	    my_entry->select=YES;
	  my_entry = ll_next(reg_dir);
      }
    select_a_board(bd_name);
}

/* *****************************************************************************
   Routine: post_script_open
   Purpose: Routine to open the FrameMaker Postscript Prologue and put it at top
            of output file.
   ***************************************************************************** */

void post_script_open()
{
    const char *post_file = "rdbu_post_header";
    char file_name[255];
    FILE *postf;
    char buff[LINE_SIZE];

    sprintf(file_name,"%s/%s",data_dir,post_file);
    //if ((post_file = tr_find_file (db_path,post_file)) == NULL)
     // {
//	  fprintf(stderr," ERROR! unable to find postscript header file (rdbu_post_header)\n");
//	  fprintf(stderr," searched %s\n", EV_NS(db_path));
//	  fprintf(stderr," disabling postscript output.");
//	  post_script();  			/* disable postscript flag */
//	  return;
 //     }
    //postf = fopen (post_file,"r");
    postf = fopen (file_name,"r");

    if (postf == NULL)			/* file error */
      {
	  fprintf(stderr,"Unable to open %s .. exiting program!\n", EV_NS(post_file));
	  exit(ERROR_EXIT);
      }

    if (fgets(buff,LINE_SIZE,postf) != NULL)	/* get postcript print character */
      fputs(buff,device);

    while (fgets(buff,LINE_SIZE,postf) != NULL)
      fputs(buff,device);
}
