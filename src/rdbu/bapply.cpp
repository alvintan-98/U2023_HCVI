/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File:

    Created: Ed McLaughlin   Date: 2-10-89

    Purpose:  This program applies the specified method (fun()) to the
              set of selected boards.  It expects the formats of all 
              the board files to be syntactically correct.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	2/9/90 .MED. Changed copy_command over to process_control enum.
	10-02-92 .JNN. Converted to use C++ compiler.

   ***************************************************************************** */
#include <stdio.h>
#include <reg_dat.h>

void bapply(int (*fun)(...),char * /* fn */,control_process proc_control)
// int (*fun)();       /* fun() is the process to apply to the register data */
// char *fn;           /* of the selected boards.  fn is the output file name. */
// control_process proc_control;	/* process type control flag */
{
 int ii,loaded,stat;

 a_board = ll_top(boards);			/* point to first board in list */
 for (ii = 1; ii <= n_boards; ii++)		/* loop on all boards in list */
   {
     if (a_board->select != 0)			/* is it a selected board? */
       {
         loaded = load_board(a_board->name,proc_control);   	/* found one, load header */
         while (loaded)               		/* load data for a register */
           {                           		/* EOF == 0,  Data != 0 */
             loaded = load_register(proc_control);
             if (proc_control == CN_NORMAL)
               stat = fun(); 	            	/* process the register data */
             else stat = 0;
             free_register();
	     if (stat == 1)
               return;
           }                            	/* loop till EOF */
         free_board_note();
       }
     a_board = ll_next(boards); 	/* point to next board */
   }
}
