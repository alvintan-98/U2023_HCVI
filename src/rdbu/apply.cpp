/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: apply.c

    Created:  Ed McLaughlin,  Date: March 1989

    Purpose: To sequence through link-list, load all data for each register, and
             then call routine specified in command line. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	1-19-90 .MED. Made pass through for lint failures and code cleanup.
	10-02-92 .JNN. Converted to use C++ compiler.
        11-27-96 .vas. Added register name alias DEFINE: keyword (SPR LTXtr08879)
        08-28-01  vas  Added duplicate data keyword DUPDATA: (SPR LTXun18091)

   ***************************************************************************** */
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <reg_dat.h>


extern FILE *rp;
extern FILE *fp1;

void apply(int (*fun)(...),const char *fn)
// fun() is the process to apply to the register data
// of the selected boards.  fn is the output file name.
{
    int ii,size,board_loaded {0},stat,save_graph;
    int not_first_time;
    char save_board[BOARD_NAME_SIZE];
    
    strcpy (save_board,"xxxx");				/* init save board */
    not_first_time = 0;					/* start of loop */
    do_graph = 0;						/* start with graphics off */
    my_entry = ll_top(reg_dir);    	/* point to first board in list */
    size = ll_size(reg_dir);
    page_num = 0;
    for (ii  =0; ii < size; ii++) 			/* loop on all boards in list */
      {
	  a_board = ll_top(boards);
	  while ((strncmp(a_board->name,my_entry->board,5) != 0) && (a_board != NULL))
	    a_board = ll_next(boards);
	  
	  if ((my_entry->select == YES) && (!my_entry->reg_def)) /* is it a selected board (and not an alias register)? */
	    {
		if (strcmp(save_board,my_entry->board) != 0)	/* board has changed */
		  {
		      if (command_used (fn,"registers"))	/* is this the register display? */
				if (cover_sheet (fn))  			/* process cover sheet */
				  return;
		      board_loaded  = 0;			/* force load of next board */
		  }
		if (board_loaded == 0)			/* if board isn't loaded */
		  {								/* then load it */
			  save_graph = do_graph;			/* grab present condition of graphics switch */
			  if (not_first_time)
				{
				  if(rp != 0) { fclose(rp); rp = 0;	}		/* close output file */
				  free_board_note();			/* free dynamic memory */
				}
			  else not_first_time = 1;			/* don't do these again */
			  board_loaded = load_board(my_entry->board,CN_NORMAL);    	/* found it, load header */
			  strcpy(save_board,my_entry->board);	/* save this for compare */
			  do_graph = save_graph;			/* restore condition of graphics switch */
		  }
		rewind(rp);				/* get to beginning of file */
		fseek(rp,my_entry->file_position,SEEK_SET);	/* move to this register */
		board_loaded = load_line(rp);			/* ready for load_register */
		board_loaded = load_register(CN_NORMAL);	/* get all our data */
		stat = fun(fn);				/* process the command */
		free_register();				/* free up dynamic memory */
		if (stat == 1)				/* routine wants an exit */
		  return;
	    }
	  my_entry = ll_next(reg_dir); 	/* point to next */
      }
    if (command_used (fn,"registers"))
      {
	  page_header(2);					/* put last footer in */
	  if (post_script_flag)				/* need to close up post_script */
	    post_script_close(page_num-1);
	  }
	if(fp1) { fclose(fp1); fp1 = 0; }
}
