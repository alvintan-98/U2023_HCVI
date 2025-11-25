/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: display_reg.c

    Created:  Ed McLaughlin,  Date: 2-10-89

    Purpose: Generate register displays for register manual generation. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	1-19-90 .MED. Fixed lint errors and cleaned up code.
	1-25-90 .MED. Added MM_DPS and MM_VI addr_types.
	4-9-90  .MED. Added MM_PPMU and MM_PER_HEAD addr_types.
	08-04-92 .JNN. modified display of DS registers for uniformity.
	10-02-92 .JNN. Converted to use C++ compiler.
	07-26-93 .JNN. Fixed display of fmt128 registers.  The register instance was being truncated.
	09-05-95 .vas. Fixed display of FMT000 registers for APS.  The register instance was being truncated.
        11-05-96 .vas. Added ADDRESS to BOARD keywords (SPR LTXtr08546)
        11-15-96 .vas. Corrected SWFA32 formatting (SPR LTXtr08546)
        11-27-96 .vas. Added register name alias DEFINE: keyword (SPR LTXtr08879)
        12-11-96 .vas. Corrected PostScript reg address (SPR LTXtr08407)
        04-01-97 .vas. Corrected repeated DATA: field problem in reg_manual format (SPR LTXtr08407)
        05-12-97 .vas. Revised register data field display in reg_manual format (SPR LTXtr08407)
        06-12-97  vas  Added all-pin-write/all-reg-write mods (SPR LTXtr11584)
        07-18-97  vas  Corrected error in Postscript version (SPR LTXtr12096)
        02-24-98  vas  Added suppression of reserved register display (SPR LTXtr15461)
        04-28-98  vas  Added Delta MTP support (SPR LTXsj20711)
        05-08-00  vas  Added Bytebus Address (SPR LTXun10959)
	08-02-00  vas  Corrected board name display truncation (SPR LTXun09607)

   ***************************************************************************** */
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <primitives.h>
#include <reg_dat.h>

int set_margin();
void list_address(FILE * device, struct tc * pnt);
void list_data(FILE * device, struct tc * pnt);
void cntl_key(FILE * device, char * line);
void text_list(FILE * device, struct tc * pnt, int cover);

#define INDENT_POINT 14         /* normal indent to 14 spaces or 1.25 inches */
#define BACK_SIDE_POINT 9       /* even pages indent to 9 spaces or 0.75 inches */
#define FULL_BUS_SIZE 32	/* data bus size */

struct data_pos_struct {
  int used[FULL_BUS_SIZE];			/* is this data used */
  char *line[FULL_BUS_SIZE];		/* pointer to data */
};

/* ***************************************************************************** */
/* File wide globals */
/* ***************************************************************************** */

static const char *title_str = "Title:";
static const char *board_str = "Board:";
static const char *offset_str = "Offset:";
static const char *date_str  = "Rev Date:";
static const char *date_now_str  = "Generated:";
static const char *name_str  = "Register:";
static const char *bd_add_str  = "Bd Addr:";
static const char *base_str  = "Base Address:";
static const char *bba_str  = "Bytebus Address:";
static const char *normal_pad = "                              ";	/* 2.5 inch normal pad */
static const char *secure_string = "** THIS REGISTER CAN BE WRITTEN BY A PRIVILEGED USER ONLY";
static const char *arw_string1 = "  When writing this register, all instances are written with a single write.";
static const char *arw_string2 = "  To write a single instance, prefix the register name with '_' (underscore).";
static const char *pseudo_string = "** enVision software PSEUDO register **";
static char my_buff[LINE_SIZE];					/* text buffer needed by text_list */
static const char *normal_line = ".....................................................................";
static const char *MM_head =  "REGISTER  FORMAT  LS    ADDR    DESCRIPTION";
static const char *MM_block = "-------- -------- -- ---------- -----------------------------------------";
static const char *NGM_head =  " REGISTER    FORMAT     ADDR    DESCRIPTION";
static const char *NGM_block = "----------- -------- ---------- -----------------------------------------";
static const char *DS_head =  "REGISTER   FORMAT       RW ADDR     BBA DESCRIPTION";
static const char *DS_block = "---------- ------------ -- -------- --- --------------------------------------";

static int bus_size_data;
static int twos_complement;
static int last_control;
static int top_control_display;
static int last_control_left;

int pad_offset;

extern int double_flag;
int size_data_bus;
int size_addr_bus;
extern boolean bitclear;  /* BITCLEAR keyword is set for this board */
extern int all_reg_write;      /* non-zero indicates 'all-register-write' exception flag */

extern char reg_name[];

/* *****************************************************************************
   Routine: page_header
   Purpose: Page header / footer routine.
   ***************************************************************************** */

void page_header(int cover)
{
  int index,save_bus_size {0};
  
  if (compact_flag && file_open)
    {
      save_bus_size = bus_size_data;
      bus_size_data = 0;
      set_margin();
      if (page_num != 0)
        {					/* process page footer */
          for (index = line_num; index < 64; index++)
            terminate_line (FILLER);
          if (post_script_flag)
            calc_horiz_line (0,69,LINE_TWO);
          else
            fprintf(device,"%s%s", EV_NS(pad),EV_NS(normal_line));
          terminate_line (FILLER);
          fprintf(device,"%s%10s ", EV_NS(pad),EV_NS(date_now_str));
          time_prt();
          if (full_manual)
            fprintf(device,"%42s %d", EV_NS("page"),page_num);
          else
            fprintf(device,"%42s.%d", EV_NS(board_name),page_num);
          terminate_line (FORM_FEED);
        }
    }
  line_num = BEGINING_LINE;		/* start at top of page */
  page_num++;				/* increment page number */
  if (compact_flag && file_open && (cover < 2))
    {					/* process page header */
      if (post_script_flag)
        post_top_page (page_num);
      set_margin();
      terminate_line (FILLER);
      fprintf (device,"%s%6s %-8s", EV_NS(pad),EV_NS(board_str),EV_NS(my_entry->board));
      if (cover || do_graph)
        fprintf (device,"%50s", EV_NS(my_entry->board_title));
      else
        fprintf (device,"%40s %s", EV_NS(name_str),EV_NS(my_entry->symbol));
      terminate_line (C_RETURN);
      terminate_line (FILLER);
      if (post_script_flag)
        calc_horiz_line (0,69,LINE_TWO);	/* draw a line this across top */
      else
        fprintf(device,"%s%s", EV_NS(pad),EV_NS(normal_line));
      terminate_line (FILLER);
      terminate_line (FILLER);
      bus_size_data = save_bus_size;
      set_margin();
    }
  if ((do_graph) && (post_script_flag)) /* need graphics include */
    {
      do_graph--;			/* decrement count flag */
      if (graphics_include())		/* call routine to include graphics into file */
        page_header(cover);		/* call this routine again */
    }
}

/* *****************************************************************************
   Routine: set_margin
   Purpose: Margin pad handler routine.
   ***************************************************************************** */

int set_margin()
{
  int indexer,indention,sizer;

  if (file_open)
    {
      strcpy (pad,normal_pad);		/* move it over by offset */
      indention = INDENT_POINT;		/* start with normal page */
      if (double_flag & file_open)	/* double sided pages */
        if ((page_num & 0x1) == 0)	/* if even page */
          indention = BACK_SIDE_POINT;	/* use back side indention */
    
      sizer = ((PAGE_WIDTH - indention - (INDENT_POINT - indention)) / 3);
      if ((sizer < bus_size_data) && (!post_script_flag))
        {				/* bus bigger than normal display */
          indexer = indention - ((bus_size_data - sizer) * 3);
	  if (indexer < 0) indexer = 0;		/* protection */
          indention = indexer;
        }
      if (post_script_flag)		/* output to postscript format */
        {
          pad[0] = '(';			/* input beginning of string */
          indention++;			/* bump indention to compensate */
        }
      pad[indention] = '\0';		/* terminate padding string */
      if (post_script_flag)		/* return size minux postscript's "(" */
        indention--;
      pad_offset = indention * 6;	/* for postscript routines */
      return(indention);		/* return indention value */
    }
  strcpy (pad,"  ");			/* display gets 2 spaces */
  return (2);
}

/* *****************************************************************************
   Routine: display_board_note
   Purpose: Main coversheet display routine.
   ***************************************************************************** */

void display_board_note()
{
  int ngm_board;
  char this_board[BOARD_NAME_SIZE];
  dir_entry * save_ptr;
  dir_entry * save_struct;
  char fmt_type[4];
  int arw_reg_found = 0;        /* non-zero if 'all_reg_write' register is found */
  
  fmt_type[3] = '\0';
  save_ptr = ll_getcp(reg_dir);	/* save pointer to present list position */
  save_struct = my_entry;		/* save pointer to present entry */
  bus_size_data = 0;
  set_margin();
  terminate_line (FILLER);
  page_header(1);			/* do page top and bottom headers */
  if (file_open && compact_flag)
    if ((page_num & 0x1) == 0)		/* if even page number */
      page_header(1);
  if (full_manual == 0)
    page_num = 1;			/* each board starts as page 1 */
  terminate_line (FILLER);
  terminate_line (FILLER);
  if (my_entry->bd_sys_bus_type > 1)
    ngm_board = 2;
  else if ((int)my_entry->pin_type < (int)MM_PIN)	/* NGM register */
    ngm_board = 1;
  else
    ngm_board = 0;
  if (ngm_board == 1)
    {
      fprintf (device,"%s%s", EV_NS(pad),EV_NS(NGM_head));
      terminate_line (C_RETURN);
      if (post_script_flag)
        {
          calc_horiz_line (0,11,LINE_ONE);	/* starting character # , character length, line width */
          calc_horiz_line (12,8,LINE_ONE);
          calc_horiz_line (21,10,LINE_ONE);
          calc_horiz_line (28,41,LINE_ONE);
        }
      else
        fprintf (device,"%s%s", EV_NS(pad),EV_NS(NGM_block));
    }
  else if (ngm_board == 0)
    {
      fprintf (device,"%s%s", EV_NS(pad),EV_NS(MM_head));
      terminate_line (C_RETURN);
      if (post_script_flag)
        {
          calc_horiz_line (0,8,LINE_ONE);	/* starting character # , character length, line width */
          calc_horiz_line (9,8,LINE_ONE);
          calc_horiz_line (18,2,LINE_ONE);
          calc_horiz_line (21,10,LINE_ONE);
          calc_horiz_line (28,41,LINE_ONE);
        }
      else
        fprintf (device,"%s%s", EV_NS(pad),EV_NS(MM_block));
    }
  else if (ngm_board == 2)
    {
      fprintf (device,"%s%s", EV_NS(pad),EV_NS(DS_head));
      terminate_line (C_RETURN);
      if (post_script_flag)
        {
          calc_horiz_line (0,10,LINE_ONE);	/* starting character # , character length, line width */
          calc_horiz_line (12,10,LINE_ONE);
          calc_horiz_line (23,2,LINE_ONE);
          calc_horiz_line (26,8,LINE_ONE);
          calc_horiz_line (34,41,LINE_ONE);
        }
      else
        fprintf (device,"%s%s", EV_NS(pad),EV_NS(DS_block));
    }
  terminate_line (FILLER);
  strcpy (this_board,my_entry->board);		/* what board are we doing? */
  while ((my_entry != NULL) && (strcmp (this_board,my_entry->board) == 0))	/* this register on board of entry */
    {
       if ((my_entry->pin_type == REG_DEF) && (!my_entry->display_def)) {  /* ignore display of reg alias if no board specified */
          my_entry=ll_next(reg_dir);	/* point to next element */
          continue;
       }

       if (my_entry->all_reg_wr) arw_reg_found = 1;  /* found an 'all-reg-write' register */

      setup_post_char (FONT_BOLD);
      if (ngm_board)
        fprintf(device,"%s%-10.10s ", EV_NS(pad),EV_NS(my_entry->symbol));	/* see terminate_line (COMPLETE) below */
      else
        fprintf(device,"%s%-8.8s ", EV_NS(pad),EV_NS(my_entry->symbol));	/* see terminate_line (COMPLETE) below */
      terminate_line (PARTIAL,0,FONT_NORM);
      if (((my_entry->base_add & PSEUDO_ADDR) == PSEUDO_ADDR) || ((my_entry->base_add & 0xFF000000) == DS_PSEUDO_ADDR) || ((my_entry->base_add & 0xFF000000) == HF_PSEUDO_ADDR))
        strcpy(fmt_type,"SWF");
      else
        strcpy(fmt_type,"FMT");

      if (my_entry->bd_sys_bus_type == 7) {  /* Fusion Digital Bus registers */

      switch (my_entry->pin_type) {
        case SWF0    :
        case FMT0    : fprintf (device,"%3s000-%03u  ", EV_NS(fmt_type),(my_entry->base_add & 0xFF8000) >> 15); break;

        case SWF1    :
        case MM_PIN  : fprintf (device,"%3s001-%03u  ", EV_NS(fmt_type),(my_entry->base_add & 0xFF8000) >> 15); break;

        case SWF2    :
        case FMT2    : fprintf (device,"%3s002-%03u  ", EV_NS(fmt_type),(my_entry->base_add & 0xFF8000) >> 15); break;

        case SWF4    :
        case FMT4    : fprintf (device,"%3s004-%03u  ", EV_NS(fmt_type),(my_entry->base_add & 0xFF8000) >> 15); break;

        case SWF8    :
        case FMT8    : fprintf (device,"%3s008-%03u  ", EV_NS(fmt_type),(my_entry->base_add & 0xFF8000) >> 15); break;

        case SWF16   :
        case FMT16   : fprintf (device,"%3s016-%03u  ", EV_NS(fmt_type),(my_entry->base_add & 0xFF8000) >> 15); break;

        case SWF32   :
        case FMT32   : fprintf (device,"%3s032-%03u  ", EV_NS(fmt_type),(my_entry->base_add & 0xFF8000) >> 15); break;

        case SWF64   :
        case FMT64   : fprintf(device,"%3s064-%03u  ", EV_NS(fmt_type),(my_entry->base_add & 0xFF8000) >> 15); break;

        case SWF128  :
	case FMT128  : fprintf(device,"%3s128-%03u  ", EV_NS(fmt_type),(my_entry->base_add & 0xFF8000) >> 15); break;

        case SWF256  :
        case FMT256  : fprintf(device,"%3s256-%03u  ", EV_NS(fmt_type),(my_entry->base_add & 0xFF8000) >> 15); break;

        case SWF512  :
        case FMT512  : fprintf(device,"%3s512-%03u  ", EV_NS(fmt_type),(my_entry->base_add & 0xFF8000) >> 15); break;

        case SWF1024 :
        case FMT1024 : fprintf(device,"%3s1024-%03u ", EV_NS(fmt_type),(my_entry->base_add & 0xFF8000) >> 15); break;

        case SWF2048 :
        case FMT2048 : fprintf(device,"%3s2048-%03u ", EV_NS(fmt_type),(my_entry->base_add & 0xFF8000) >> 15); break;

        case SWFA32  : fprintf(device,"SWFA32      "); break;
        case FMTA32  : fprintf(device,"FMTA32      "); break;
        case REG_DEF : fprintf(device,"            "); break;
        default:
          fprintf(device,"          ");
          break;
      }
      } else {

      switch (my_entry->pin_type) {
	case ONE_OF  : fprintf (device,"         $%05X",my_entry->base_add); break;
	case NGM_PIN : fprintf (device,"  PIN    $%05X",my_entry->base_add); break;
	case NGM_PMU : fprintf (device,"  PMU    $%05X",my_entry->base_add); break;
	case NGM_DPS : fprintf (device,"  DPS    $%05X",my_entry->base_add); break;
	case NGM_SLOT: fprintf (device,"  REP    $%05X",my_entry->base_add); break;
        case SWF1    :
        case MM_PIN  : if (ngm_board == 2) fprintf (device,"%3s001-%03u  ", EV_NS(fmt_type),(my_entry->base_add & 0xF8) >> 3);
                       else fprintf (device,"%3s01-%02u  ", EV_NS(fmt_type),(my_entry->base_add & 0xF8) >> 3);
                       break;
        case SWF4    :
        case FMT4    : if (ngm_board == 2) fprintf (device,"%3s004-%03u  ", EV_NS(fmt_type),(my_entry->base_add & 0x3C0) >> 6);
                       else fprintf (device,"%3s04-%02u  ", EV_NS(fmt_type),(my_entry->base_add & 0x3C0) >> 6);
                       break;
        case SWF8    :
        case FMT8    : if (ngm_board == 2) fprintf (device,"%3s008-%03u  ", EV_NS(fmt_type),(my_entry->base_add & 0x7C0) >> 6);
                       else fprintf (device,"%3s08-%02u  ", EV_NS(fmt_type),(my_entry->base_add & 0x7C0) >> 6);
                       break;
        case SWF16   :
        case FMT16   : if (ngm_board == 2) fprintf (device,"%3s016-%03u  ", EV_NS(fmt_type),(my_entry->base_add & 0xFC0) >> 6);
                       else fprintf (device,"%3s16-%02u  ", EV_NS(fmt_type),(my_entry->base_add & 0xFC0) >> 6);
                       break;
        case SWF32   :
        case FMT32   : if (ngm_board == 2) fprintf (device,"%3s032-%03u  ", EV_NS(fmt_type),(my_entry->base_add & 0x1FC0) >> 6);
                       else fprintf (device,"%3s32-%02u  ", EV_NS(fmt_type),(my_entry->base_add & 0x1FC0) >> 6);
                       break;
        case SWF64   :
        case FMT64   : if (ngm_board == 2) fprintf(device,"%3s064-%03u  ", EV_NS(fmt_type),(my_entry->base_add & 0x3FC0) >> 6);
                       else fprintf(device,"%3s64-%02u  ", EV_NS(fmt_type),(my_entry->base_add & 0x3FC0) >> 6);
                       break;
        case SWF128  :
	case FMT128  : fprintf(device,"%3s128-%03d  ", EV_NS(fmt_type),(my_entry->base_add & 0x7FC0) >> 6); break;
        case SWF256  :
        case FMT256  : if (my_entry->all_reg_wr) fprintf(device,"%3s0/256-%03u ", EV_NS(fmt_type),(my_entry->base_add >> 6) & 0x00000FFF);
	                   else fprintf(device,"%3s256-%03u  ", EV_NS(fmt_type),(my_entry->base_add >> 6) & 0x00000FFF);
                       break;
        case SWF0    :
        case FMT0    : if (ngm_board == 2) fprintf(device,"%3s000-%03u  ", EV_NS(fmt_type),(my_entry->base_add & 0xFFC0) >> 6);
                       else fprintf(device,"%3s0-%03u  ", EV_NS(fmt_type),(my_entry->base_add & 0x3FC0) >> 6);
                       break;
        case TPA     : if (ngm_board == 2) fprintf(device,"TPA-%03u     ",(my_entry->base_add & 0x7FC0) >> 6);
                       else fprintf(device,"TPA-%03u  ",(my_entry->base_add & 0x7FC0) >> 6);
                       break;
        case SWT     : if (ngm_board == 2) fprintf(device,"SWT-%03u     ",(my_entry->base_add & 0x7FC0) >> 6);
                       else fprintf(device,"SWT-%03u  ",(my_entry->base_add & 0x7FC0) >> 6);
                       break;
	case MM_PPMU:
	case MM_PER_HEAD:
        case MM_PMU:		/* MM_VI */
        case MM_DPS:		/* MM_DPS */
        case LTX_BUS :
          if (my_entry->base_add & 0x8000)
            fprintf(device,"TPA-%03u   ",(my_entry->base_add & 0x7FC0) >> 6);
          else
            fprintf(device,"LTX-%03u   ",(my_entry->base_add & 0x3FC0) >> 6); 
          break;
        case SWFA32  : fprintf(device,"SWFA32      "); break;
        case FMTA32  : fprintf(device,"FMTA32      "); break;
        case REG_DEF : fprintf(device,"            "); break;
        default:
          fprintf(device,"          ");
          break;
      }
      }

      if (ngm_board == 2)
        {
//          if (my_entry->base_add & 2) fprintf(device," S ");
//          else fprintf(device," L ");
           if (my_entry->pin_type == REG_DEF) {

              fprintf(device,"               - same as %s on board %s -", EV_NS(my_entry->base_reg), EV_NS(my_entry->board_name));
              
           } else {
              switch (my_entry->rd_wr)
              {
                 case 'R' :
                 fprintf(device," R  ");
                 break;
                 case 'W' :
                 fprintf(device,"  W ");
                 break;
                 default:
                 fprintf(device," RW ");
                 break;
              }
              if (((my_entry->base_add & PSEUDO_ADDR) == PSEUDO_ADDR) || ((my_entry->base_add & 0xFF000000) == DS_PSEUDO_ADDR) || ((my_entry->base_add & 0xFF000000) == HF_PSEUDO_ADDR))
              {
                 fprintf(device,"    xxxx");
              } else {
                 if (my_entry->pin_type == FMTA32)
                    fprintf(device,"%08X",(my_entry->bd_base_add + my_entry->offset));
                 else if (my_entry->pin_type == SWFA32)
                    fprintf(device,"    xxxx");
                 else
                    fprintf(device,"%08X",(my_entry->base_add));
              }
	      /* append "R" to address for reserved register address */
	      if (my_entry->reserved)
		  fprintf(device,"R");
	      else
		  fprintf(device," ");
           }
        }
      else if ((int)my_entry->pin_type >= (int)MM_PIN)
        {
          if (my_entry->base_add & 2) fprintf(device," S ");
          else fprintf(device," L ");
          if (((my_entry->base_add & PSEUDO_ADDR) == PSEUDO_ADDR) || ((my_entry->base_add & 0xFF000000) == DS_PSEUDO_ADDR) || ((my_entry->base_add & 0xFF000000) == HF_PSEUDO_ADDR))
          {
            fprintf(device,"     xxxx ");
          } else if (my_entry->base_add & ABSOLUTE_ADDR_MASK) {	/* greater than 16 bit address */
              fprintf(device," %08X",my_entry->base_add);
          } else {
            fprintf(device,"     %04X ",my_entry->base_add);
          }
        }

      if (my_entry->bba_reg_def)  /* display the Bytebus address */
	  fprintf (device,"%04X ", my_entry->bytebus_addr);
      else
	  fprintf (device,"     ");

      fprintf (device,"%s", EV_NS(my_entry->title));
      if (ngm_board)
        terminate_line(COMPLETE,pad_offset+72);	/* 72 divided by 6 must equal amount of chars in line marked above */
      else
        terminate_line(COMPLETE,pad_offset+54);	/* 54 divided by 6 must equal amount of chars in line marked above */
      if (compact_flag && file_open)
	if (line_num >= MAX_PAGE_SIZE)
          page_header(1);
      my_entry=ll_next(reg_dir);	/* point to next element */
    }
  ll_setcp (reg_dir, save_ptr);			/* restore list to previous state */
  my_entry = save_struct;			/* restore entry */
  free_board_note();				/* free previous board notes */
  load_board(my_entry->board,CN_NORMAL);	/* load board for notes */
  if (size_text((struct tc *)board_note_text))
    {
      terminate_line (FILLER);
      fprintf(device,"%sNotes:", EV_NS(pad));
      terminate_line (C_RETURN);
      terminate_line (FILLER);
      text_list(device,board_note_text,1);
    }
  free_board_note();					/* free dynamic memory */

  if (bitclear) {  /* output additional notes about bit field clear */
    fprintf(device,"%sThe data bit field column 'Reset' for this board indicates reset signals.", EV_NS(pad));
    terminate_line (C_RETURN);
    fprintf(device,"%sSymbols used are:", EV_NS(pad));
    terminate_line (C_RETURN);
    fprintf(device,"%s   U = PowerUp, S = System Reset, I = Initialize, B = Busy and '-' = none", EV_NS(pad));
    terminate_line (C_RETURN);
    terminate_line (FILLER);
  }

  if (arw_reg_found) {  /* output additional notes about 'all-reg-write' FMT */
    fprintf(device,"%sThis board contains registers that will have all instances of the register", EV_NS(pad));
    terminate_line (C_RETURN);
    fprintf(device,"%swritten with a single write. The register format code for these registers is", EV_NS(pad));
    terminate_line (C_RETURN);
    fprintf(device,"%sFMT0/XXX-XXX. A single instance of the register may be written by prefixing", EV_NS(pad));
    terminate_line (C_RETURN);
    fprintf(device,"%sthe register name with an '_' (underscore character)", EV_NS(pad));
    terminate_line (C_RETURN);
    terminate_line (FILLER);
  }

  if (compact_flag && file_open)
    page_header(0);
}

/* *****************************************************************************
   Routine: display_register
   Purpose: Main register display routine.
   ***************************************************************************** */

void display_register(FILE * device_local, char *display_code) 
{
  int indexer;
  int old_clone_index;
  int size_of_display;
  
  if (reg_array[clone_index].reserved) return;  /* ignore reserved registers */

  set_margin();
  twos_complement = 0;				/* start with no 2's comp */
  old_clone_index = clone_index;
  if (compact_flag == NO)
    page_header(0);				/* do page header */
  if (compact_flag && file_open)
    if ((line_num + STD_REG_SIZE + size_text((struct tc *)addr_text)) >= MAX_PAGE_SIZE)
      page_header(0);				/* do page header and new page */
  fprintf(device_local,"%s%s %-36s", EV_NS(pad),EV_NS(title_str),EV_NS(reg_name));
  fprintf(device_local,"%12s %s", EV_NS(date_str),EV_NS(rev_date));
  terminate_line (C_RETURN);
  my_entry->page_num = page_num;		/* load page number */
  
  for (indexer = 0; indexer < clone_count; indexer++)
    {
//       if (reg_array[indexer].reg_def) continue;  /* ignore register aliases */

      if (strchr(display_code,'I')!=0)
       if (strlen(reg_array[indexer].reg_id))	/* if register has been initialized */
	{
          if (indexer)
            if (compact_flag && file_open)
              if ((line_num + STD_REG_SIZE + size_text((struct tc *)addr_text)) >= MAX_PAGE_SIZE)
		page_header(0);		/* do page header and new page */
          terminate_line (FILLER);
          if ((my_entry->pin_type == FMTA32) || (my_entry->pin_type == SWFA32))
	    fprintf(device_local,"%s%s %-8s  %s ", EV_NS(pad),EV_NS(board_str),EV_NS(reg_array[indexer].board_name),EV_NS(bd_add_str));
          else
	    fprintf(device_local,"%s%s %-8s        %12s ", EV_NS(pad),EV_NS(board_str),EV_NS(reg_array[indexer].board_name),EV_NS(base_str));
          if (((reg_array[indexer].reg_number & PSEUDO_ADDR) == PSEUDO_ADDR) || ((my_entry->base_add & 0xFF000000) == DS_PSEUDO_ADDR) || ((my_entry->base_add & 0xFF000000) == HF_PSEUDO_ADDR)) 
	  {
            fprintf(device_local,"    xxxx    %12s ", EV_NS(name_str));
          } else {
	      if ((reg_array[indexer].reg_number & ABSOLUTE_ADDR_MASK) && (my_entry->bd_sys_bus_type < 2))
	      {
                 fprintf(device_local,"%08X   %12s ",  reg_array[indexer].reg_number, EV_NS(name_str));
              } else {
                 if (my_entry->pin_type == FMTA32)
                    fprintf(device_local,"%08X  %s %08X  %s ",  my_entry->bd_base_add, EV_NS(offset_str), my_entry->offset, EV_NS(name_str));
                 else if (my_entry->pin_type == SWFA32)
                    fprintf(device_local,"    xxxx    %12s ", EV_NS(name_str));
                 else if (my_entry->bd_sys_bus_type == 1)
                    fprintf(device_local,"%04X   %12s ",  (reg_array[indexer].reg_number & 0x0000FFFF), EV_NS(name_str));
                 else
                    fprintf(device_local,"%08X   %12s ",  reg_array[indexer].reg_number, EV_NS(name_str));
            }
          }
          terminate_line (PARTIAL,0,FONT_BOLD);
          fprintf(device_local,"%s", EV_NS(reg_array[indexer].reg_id));
          if (my_entry->secure_reg)	/* flag secure register */
            fprintf (device_local," **");
          terminate_line (COMPLETE,pad_offset+372);

          setup_post_char (FONT_NORM);		/* reset font to normal */

	  if (my_entry->bba_reg_def) {
	    // Bytebus register address was defined
             fprintf(device_local,"%s                     %s %04X  %s", EV_NS(pad),EV_NS(bba_str), my_entry->bytebus_addr, EV_NS(my_entry->bb_reg_name));
	     terminate_line (C_RETURN);
	  }
	}
      
      if ((strchr(display_code,'A')!=0) && (my_entry->bd_sys_bus_type < 2))
       if (strlen(reg_array[indexer].reg_id))	/* if register has been initialized */
        {
          clone_index = indexer;
          if (file_open)			/* center data display */
            bus_size_data = size_addr_bus;
          else
            bus_size_data = 0;
          terminate_line (FILLER);
          setup_post_char (FONT_ITALIC);		/* do italic font */
          fprintf(device_local,"%sAddress fields:", EV_NS(pad));  
          terminate_line (C_RETURN);
          setup_post_char (FONT_NORM);		/* do normal font */
          draw_box(device_local,size_addr_bus,addr_text,' ','A');
          bus_size_data = 0;
          set_margin();
          terminate_line (FILLER);
          list_address(device_local,addr_text);
        }
    }
  
  clone_index = old_clone_index;
  
  if(strchr(display_code,'D')!=0) {
    while (size_left(data_text))		/* until data is finished */
      {
        if (file_open)
            bus_size_data = size_data_bus;		/* communicate bus size to pad */
        else
            bus_size_data = 0;
        set_margin();
        size_of_display = get_data_size();
        if (file_open && compact_flag)
          if ((line_num + size_of_display) >= MAX_PAGE_SIZE)
            page_header(0);
        terminate_line (FILLER);
        setup_post_char (FONT_ITALIC);		/* do italic font */
        if (strlen(data_title))			/* if there's a valid data title */
          fprintf(device_local,"%s%s:", EV_NS(pad),EV_NS(data_title));
        else
          fprintf(device_local,"%sData fields:", EV_NS(pad));  
        terminate_line (C_RETURN);
        setup_post_char (FONT_NORM);		/* do normal font */
        draw_box(device_local,size_data_bus,data_text,'/','D');
        list_data(device_local,data_text);
        hold_text(data_text);			/* hold present state of text */
      }
    bus_size_data = 0;
    set_margin();
  }
  
  if(strchr(display_code,'N')!=0) {
    if (compact_flag && file_open)
      if ((line_num + NEAR_END) > MAX_PAGE_SIZE)
        page_header(0);
    terminate_line (FILLER);
    fprintf(device_local,"%sNotes:", EV_NS(pad));
    terminate_line (C_RETURN);
    terminate_line (FILLER);
    text_list(device_local,note_text,0);
    if((my_entry->reg_note != NULL)  && (my_entry->hw_exception_char != 'W'))
	fprintf(device_local,"		%s\n",my_entry->reg_note);
    if (my_entry->all_reg_wr) {   /* display register note for 'all-register-write' registers */
    terminate_line (FILLER);
    fprintf (device_local,"\n%s%s", EV_NS(pad), EV_NS(arw_string1));
    terminate_line (C_RETURN);
    fprintf (device_local,"%s%s", EV_NS(pad), EV_NS(arw_string2));
    terminate_line (C_RETURN);
    }
  }
  
  if(strchr(display_code,'H')!=0) {
    if (size_text((struct tc *)hist_text) > 0)
      {
        if (compact_flag && file_open)
          if ((line_num + NEAR_END) > MAX_PAGE_SIZE)
            page_header(0);
        terminate_line (FILLER);
        fprintf(device_local,"%sHistory:", EV_NS(pad));
        terminate_line (C_RETURN);
        terminate_line (FILLER);
        text_list(device_local,hist_text,0);
      }
  }

 

  if (compact_flag && file_open)
    if ((line_num < (MAX_PAGE_SIZE - NEAR_END)) && (line_num > BEGINING_LINE))
      {
        terminate_line (FILLER);
        terminate_line (FILLER);
      }
 if (file_open && (compact_flag == 0) && ff_flag)
   terminate_line (FORM_FEED);
}

/* *****************************************************************************
   Routine: exp_two
   Purpose: Integer version of exp2.
   ***************************************************************************** */

int exp_two(int power)		/* integer version of exp2 */
{
  int value;

  if ((power > 0) && (power < 31))
    {
      value = 1;
      value = value << power;
      return(value);		/* return result */
    }
  return(1);			/* default value */
}

/* *****************************************************************************
   Routine: list_address
   Purpose: Routine to list address field descriptions.
   ***************************************************************************** */

void list_address(FILE * device_local,struct tc * pnt)
{
  int ii,temp,elem_size,temp2;
  int	ll;
  char *line_local=NULL;
  char name_field[16];
  
  if ((((int)reg_array[clone_index].addr_type > (int)ONE_OF) && ((int)reg_array[clone_index].addr_type < (int)FMT0)) || size_text(addr_text)!=0)
    {
      fprintf(device_local,"%s      Name           Description", EV_NS(pad));
      terminate_line (C_RETURN);
      terminate_line (FILLER);
    }
  
  switch(reg_array[clone_index].addr_type) {
  case MM_PER_HEAD:
    fprintf(device_local,"%s      HD             Test head number 0 to 1", EV_NS(pad));
    terminate_line (C_RETURN);
    break;
  case MM_PPMU:
    fprintf(device_local,"%s      QUAD#          Quad number 0 to 3", EV_NS(pad));
    terminate_line (C_RETURN);
    break;
  case MM_PMU:		/* MM_VI */
    fprintf(device_local,"%s      PMU_#          VI number 0 to 3", EV_NS(pad));
    terminate_line (C_RETURN);
    break;
  case MM_DPS:		/* MM_DPS */
    fprintf(device_local,"%s      DPS_#          DPS number 0 to 7", EV_NS(pad));
    terminate_line (C_RETURN);
    break;
  case FMT64:		/* FMT64 */
  case FMT32:		/* FMT32 */
  case FMT16:		/* FMT16 */
  case FMT8:		/* FMT8 */
  case FMT4:		/* FMT4 */		/* MM GROUP */
    fprintf(device_local,"%s      GRP_#          Group number 0 to %d", EV_NS(pad),exp_two((int)LTX_BUS - (int)reg_array[clone_index].addr_type)-1);
    terminate_line (C_RETURN);
    break;
  case FMT128:		/* FMT128 */
    fprintf(device_local,"%s      GP #           Group number 0 to 1", EV_NS(pad));
    terminate_line (C_RETURN);
    break;
  case MM_PIN:		/* MM PIN */
    fprintf(device_local,"%s      PIN_#          PIN number 0 to 255", EV_NS(pad));
    terminate_line (C_RETURN);
    break;
  case NGM_SLOT:	/* NGM_SLOT */
    fprintf(device_local,"%s      REP_#          Replication number 0 to %d", EV_NS(pad),(reg_array[clone_index].slots_per_tpa-1));
    terminate_line (C_RETURN);
    break;
  case NGM_DPS:		/* NGM_DPS */
    fprintf(device_local,"%s      PS#            DPS number 0 to 3", EV_NS(pad));
    terminate_line (C_RETURN);
    break;
  case NGM_PMU:		/* NGM_PMU */
    fprintf(device_local,"%s      P#             PMU number 0 or 1", EV_NS(pad));
    terminate_line (C_RETURN);
    break;
  case NGM_PIN:		/* NGM_PIN */
    fprintf(device_local,"%s      PIN_#          PIN number from 0 to 127", EV_NS(pad));
    terminate_line (C_RETURN);
    break;
  case 0:		/* special */
  default:
    break;
  }		/* case */
  elem_size = size_text(pnt);
  for (ii=1;ii<=elem_size;ii++) {
    line_local = (char *)next_text(pnt);	
    for (temp=0; isalpha(line_local[temp]) == 0; temp++){}
    temp2 = temp;
    for (ll=0;line_local[temp2]!=' '&& line_local[temp2]!='\t';temp2++,ll++)
      name_field[ll] = text_toupper(line_local[temp2]);
    name_field[ll] = '\0';
    fprintf(device_local,"%s      %s", EV_NS(pad),EV_NS(name_field));
    for (; ll<15; ll++)
      fprintf(device_local," ");        
    for (;line_local[temp2] ==' ' || line_local[temp2]=='\t';)
      temp2++;
    fprintf(device_local,"%s", EV_NS((line_local+temp2)));
    terminate_line (C_RETURN);
  }
}

/* *****************************************************************************
   Routine: cntl_key
   Purpose: Routine to generate CONTROL display.
   ***************************************************************************** */

void cntl_key(FILE * device_local, char * line_arg)
{
  int temp ,temp2;
  int left, right, num_params, count;
  char *s_buff=NULL;
  char x_buff[MED_BUFF];
  
  num_params=sscanf(line_arg,"CONTROL: %d %d %d %19s_buff",&left,&right,&count,x_buff);
  
  if(num_params==4) 
    {
      if(left<right) {temp=left; left=right; right=temp;}		/* let left >= right */
      s_buff = str_cmp(line_arg,x_buff);
      
      if (post_script_flag && file_open)
        if (size_data_bus == FULL_BUS_SIZE)		/* if full data bus */
          ps_scale(0.8);			/* scale x coords to 80% */
      /* calculate the display location */
      if (post_script_flag)			/* display line */
        if (last_control_left != left)
          calc_cntl_line ((size_data_bus - last_control_left),top_control_display);
      
      fprintf(device_local,"%s", EV_NS(pad));			/* output pad */
      for(temp=(left+1); temp<size_data_bus; temp++)	/* output space */
	fprintf(device_local,"   ");
      if (post_script_flag)
        fprintf(device_local," ");
      else
        fprintf(device_local,"|");				/* output | */
      
      temp2=1;
      temp2= temp2 << (left-right); 
      for(;right<=left;++right) 
	{
	  if(temp2&count)
	    fprintf(device_local," 1");
	  else
	    fprintf(device_local," 0");
	  temp2 = temp2 >> 1; 
	  if(right<left)
	    fprintf(device_local," ");
	}
      fprintf(device_local," - %s", EV_NS(s_buff));	
      terminate_line (C_RETURN);
      last_control_left = left;
      if (post_script_flag && file_open)
        if (size_data_bus == FULL_BUS_SIZE)		/* if full data bus */
          ps_scale(1.0);			/* scale x coords to back to normal */
    } 
  else
    error();
  
}

/* *****************************************************************************
   Routine: lsb_key
   Purpose: Routine to generate LSB display.
   ***************************************************************************** */

void lsb_key(FILE * device_local,char * line_arg)
{
  int ii,temp,temp2,temp3;
  int left,right,num_params;
  float val,val2,val3;
  char x_buff[4][SMALL_BUFF];

  val2 = val3 = 0.0;
  num_params=sscanf(line_arg,"LSB: %19s %d %d %f %19s %f %19s %f %19s",x_buff[3],&left,&right,&val,x_buff[0],&val2,x_buff[1],&val3,x_buff[2]);
  if(num_params>4) {
    if(left<right) {temp=left; left=right; right=temp;}		/* let left >= right */
    if (post_script_flag && file_open)
      if (size_data_bus == FULL_BUS_SIZE)		/* if full data bus */
        ps_scale(0.8);			/* scale x coords to 80% */
    
    if(left>=size_data_bus) 
      printf("warning: the size of data bus smaller than LSB: specified.\n\n");
    ii=left;
    /* calculate the display location */
    if (post_script_flag)
      calc_ps_lsb((size_data_bus-(left+1)),(left-right+1));
    for(temp2=left-right+1; temp2>0; temp2--) {
      
      if (post_script_flag)
        fprintf(device_local,"(");			/* output start of string */
      else
        {
          fprintf(device_local,"%s", EV_NS(pad));		/* output pad */
          for(temp=(left+1); temp<size_data_bus; temp++)	/* output space */
        	fprintf(device_local,"   ");
      
          for(temp=0; temp<temp2; temp++) 
	    fprintf(device_local,"  |");		/* output | */
          fprintf(device_local,"_");
      
          for (temp3=ii-left; temp3>0; temp3--)
	    fprintf(device_local,"___");	
          ii++;
        }
      if ((temp2 == 1) && (twos_complement)) 
        {
          val = -val;	/* invert MSB */
          val2 = -val2;	/* invert MSB */
          val3 = -val3;	/* invert MSB */
        }
      if (num_params == 5)				/* normal LSB */
        fprintf(device_local,"%7s%s", EV_NS(feng(val,4)),EV_NS(x_buff[0]));	
      else
        if (num_params == 7)				/* dual range LSB */
          fprintf(device_local,"%7s%s / %7s%s", EV_NS(feng(val,4)),EV_NS(x_buff[0]),EV_NS(feng(val2,4)),EV_NS(x_buff[1]));	
      else
        if (num_params == 9)				/* triple range LSB */
          fprintf(device_local,"%7s%s / %7s%s / %7s%s", EV_NS(feng(val,4)),EV_NS(x_buff[0]),EV_NS(feng(val2,4)),EV_NS(x_buff[1]),EV_NS(feng(val3,4)),EV_NS(x_buff[2]));	
      terminate_line (COMPLETE,((size_data_bus-right+1)*-3),0);
      val *= 2;
      val2 *= 2;
      val3 *= 2;
    }
    if (post_script_flag && file_open)
      if (size_data_bus == FULL_BUS_SIZE)		/* if full data bus */
        ps_scale(1.0);			/* scale x coords to back to normal */
  } else
    error();
}

/* *****************************************************************************
   Routine: get_data_size
   Purpose: Routine to calculate size of data display for file compaction.
   ***************************************************************************** */

int get_data_size()
{
  int elem_size,ii,z,right,left,num_params,count,temp,the_size;
  char x_buff[SMALL_BUFF];
  char *line_local=NULL;
  int first_time = 1;
  
  last_control = -1;		/* initialize postscript display variables */
  last_control_left = -1;
  elem_size = size_left(data_text);
  the_size = 6;				/* draw_box size */
  for (ii=0;ii<elem_size;ii++)
    {
      line_local = (char *)next_text(data_text);	
      for (z=0; z < (int)DK_LAST; z++)
	if (strncmp(line_local, data_codes[z].key_code, 4) == 0) break;
      switch (data_codes[z].key_count)
        {
	case DK_CONTROL:	/* CONTROL: */
          num_params = sscanf(line_local,"CONTROL:%d %d %d %19s",&left,&right,&count,x_buff);
          if (num_params == 4) 
            {
              if (left < right) { temp = left; left = right; right = temp; }
              last_control = left;
              if (last_control_left == -1)
                last_control_left = left;
            }
	  the_size++;
	  break;
	case DK_LSB:		/* LSB: */
          if (sscanf(line_local,"LSB: %19s %d %d",x_buff,&left,&right) == 3)
            {
              if (left > right)
                the_size += (left - right +  1);
              else
                the_size += (right - left + 1);
            }
	  break;
	case DK_2SCOMP:		/* TWOSCOMP: */
          twos_complement = 1;
	  break;
	case DK_SECURE:		/* SECURE: */
          the_size += 2;
	  break;
	case DK_DATA:		/* DATA: */
	  return(the_size);	/* exit now */
	case DK_EXCEPT:		/* EXCEPTION: */
	case DK_RANGE:		/* RANGE: */
        case DK_RESET:		/* RESETREG: */
        case DK_CATCH:		/* CATCH: */
          break;
	case DK_LAST:
	default:		/* non key-word, normal text data */
	  if(sscanf(line_local,"%19s",x_buff) == 1) 
	    {
	      if (first_time)
		{
		  the_size += 3;
		  first_time = NO;
		}
	      the_size++;
	    }
        }
    }
  return (the_size);
}

/* *****************************************************************************
   Routine: list_data
   Purpose: Routine to list data field descriptions.
   ***************************************************************************** */

void list_data(FILE * device_local,struct tc * pnt)
{
  int temp,elem_size,ii,i;
  int left,right,num_params,not_first,zz;
  char *line_local=NULL;
  char clr_buff[SMALL_BUFF],x_buff[SMALL_BUFF];
  char name_field[SMALL_BUFF];
  int save_width,control_used;
  int secure_reg_local = 0;
  boolean write_protect = FALSE;/* TRUE = write protect directive was input */
  struct data_pos_struct data;	/* array of data pointers */
  boolean default_rw = TRUE;    /* TRUE = default R/W directive */
  boolean rd = FALSE;           /* TRUE = R(ead) set for bit field */
  boolean wr = FALSE;           /* TRUE = W(rite) set for bit field */
  boolean clear = FALSE;        /* TRUE = bit field clear condition was input */
  boolean display_key = TRUE;   /* TRUE = data field name was input */
  boolean blank_line = FALSE;   /* TRUE = blank DATA info line */

  not_first=NO;				/* set default value for display */
  control_used = 0;
  top_control_display = get_post_line();
  elem_size = size_left(pnt);		/* get size and point to first element */
  save_width = bus_size_data;
  bus_size_data = 0;
  for (ii=0; ii<FULL_BUS_SIZE; ii++)	/* clear data position array out */
    {
      data.used[ii] = 0;	/* unused state */
      data.line[ii] = NULL;	/* safe state */
    }
  for (ii=0;ii<elem_size;ii++) {				/* level 1 */
    write_protect = FALSE;				/* reset write protect bit */
    line_local = (char *)next_text(pnt);		/* get next line of text */
    for (zz=0; zz < (int)DK_LAST; zz++)
      if (strncmp(line_local, data_codes[zz].key_code, 4) == 0) break;
    
    switch (data_codes[zz].key_count) {		/* level 2 */
      
    case DK_CONTROL:		/* CONTROL: */
      if (!show_bitcl) {  /* do not display this data in the bit field reset report */
	bus_size_data = save_width;
	set_margin();
	cntl_key(device_local,line_local);
	control_used = 1;
	bus_size_data = 0;
      }
      break;
      
    case DK_LSB:		/* LSB: */
      if (!show_bitcl) {  /* do not display this data in the bit field reset report */
	bus_size_data = save_width;
	set_margin();
	lsb_key(device_local,line_local);
	bus_size_data = 0;
      }
      break;
    case DK_SECURE:		/* SECURE: */
      if (!show_bitcl)   /* do not display this data in the bit field reset report */
	secure_reg_local = 1;
      break;
    case DK_DATA:		/* DATA: */
      if (sscanf(line_local,"DATA: %1023s",data_title))
        strcpy(data_title,&line_local[6]);
      else
        data_title[0] = '\0';
      goto process;
    case DK_EXCEPT:		/* EXCEPTION: */
    case DK_2SCOMP:		/* TWOSCOMP: */
    case DK_RANGE:		/* RANGE: */
    case DK_RESET:		/* RESETREG: */
    case DK_CATCH:		/* CATCH */
      break;
    case DK_LAST:
    default:		/* non key-word, normal text data */
      right = 0;
      char type[25];
      num_params = sscanf(line_local,"SPECIFIC: %24s",type);
      if (num_params == 1)
	  break;

      num_params = sscanf(line_local,"%d %d",&left,&right);
      if (num_params == 0)	/* note or only register */
        {
          num_params = sscanf(line_local,"%19s %d %d",x_buff,&left,&right);
          if (num_params == 0)	/* blank space */
            break;
	  if ((num_params == 2) || (num_params == 3)) {
	    if ((x_buff[0] == 'p') || (x_buff[0] == 'P'))
	      break;
	  } else {
	    num_params = sscanf(line_local,"%19s %19s %d %d",x_buff,clr_buff,&left,&right);
	    if ((num_params == 4) || (num_params == 3)) {
	      if ((x_buff[0] == 'p') || (x_buff[0] == 'P'))
		break;
	    } else {
	      /* error */
              error();
	      break;
	    }
	  }
       }
      if(left<right) {temp=left; left=right; right=temp;}		/* let left >= right */
	  if(left > sizeof(data.used)/sizeof(*data.used)) return;
      data.used[left] = 1;
      data.line[left] = line_local;
      break;
    }					/* level 2 */
  }					/* level 1 */

  process:

  if (post_script_flag && control_used)
    {
      if (size_data_bus == FULL_BUS_SIZE)		/* if full data bus */
        ps_scale(0.8);			/* scale x coords to 80% */
      calc_cntl_line ((size_data_bus - last_control),top_control_display);
      control_used = 0;
      if (size_data_bus == FULL_BUS_SIZE)		/* if full data bus */
        ps_scale(1.0);			/* scale x coords back to normal */
    }
  for (ii=31; ii>=0; ii--)
   if (data.used[ii])
    {
      set_margin();
      line_local = data.line[ii];    /* get line pointer */
      if(sscanf(line_local,"%19s",x_buff) == 1) 
        {
          if(not_first==NO)
            {
              terminate_line (FILLER);
	      if (bitclear)
		fprintf(device_local,"%s  I/O Field      Reset  Description", EV_NS(pad));
	      else
		fprintf(device_local,"%s  I/O Field             Description", EV_NS(pad));
              terminate_line (C_RETURN);
              terminate_line (FILLER);
            }
          not_first = YES;
        }

      /* set some default flags */
      default_rw = TRUE;     /* R/W directive was not specified, set 'I/O' field to RW */
      clear = FALSE;         /* a bit field clear condition was not input */
      display_key = TRUE;    /* data field name was input */
      rd = FALSE;            /* R(ead) directive was not input */
      wr = FALSE;            /* W(rite) directive was not input */
      write_protect = FALSE; /* write protect R/W directive was not input */

      temp=0;
      while ((line_local[temp] == ' ') && (line_local[temp] != '\0' )) temp++; /* skip any leading spaces */

      if (line_local[temp] != '\0') {  /* found a character : R/W is an optional item and Clear signals are   */
	                         /* only for boards that have been designated with the BITCLEAR keyword */
	switch (line_local[temp]) {
	  case 'R':   /* read only */
	  case 'r':
	    default_rw = FALSE;    /* not default R/W directive */
	    rd = TRUE;   /* readable data field */
	    break;

	  case 'W':   /* write only */
	  case 'w':
	    default_rw = FALSE;    /* not default R/W directive */
	    wr = TRUE;   /* writeable data field */
	    break;

	  case 'P':   /* write protect */
	  case 'p':
	    default_rw = FALSE;    /* no default R/W directive on write protect bit */
	    write_protect = TRUE;
	    break;

	  default:
	    break;
	}

	/* finish the line for R/W/P */
	if (!default_rw) {  /* look for additional R/W */
	  temp++;
	  if (line_local[temp] != ' ') {
	    if ((line_local[temp] == 'R') || (line_local[temp] == 'r'))
	      rd = TRUE;   /* readable data field */
	    else
	      if ((line_local[temp] == 'W') || (line_local[temp] == 'w'))
		wr = TRUE;   /* writeable data field */
	    while ((line_local[temp] != ' ') && (line_local[temp] != '\0' )) temp++; /* skip over the additional char */

	  }
	  while ((line_local[temp] == ' ') && (line_local[temp] != '\0' )) temp++; /* skip any spaces */
	}

	if (line_local[temp] != '\0') {  /* found a character : check for Clear signal codes */
	  switch (line_local[temp]) {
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
	      clear = TRUE;        /* one or more bit field clear conditions was input */

	      i = 0;           /* copy the bit field clear codes to the temp buffer */
	      while ((line_local[temp] != ' ') && (line_local[temp] != '\0' )) {
		clr_buff[i++] = text_toupper(line_local[temp++]);
		//printf ("rdbu: sending data to clr_buff[%d] = %c\n", i, clr_buff[i]);
	      }
	      clr_buff[i] = '\0';
	      break;

	    default:
	      break;
	  }

	  /* assume Start/Stop bit position data follows */
	  num_params = sscanf (&line_local[temp], "%d %d %19s", &left, &right, x_buff);
	  switch (num_params) {
	    case 3:   /* "d d s "*/
	      break;
	    case 2:   /* "d d ", no s field */
	      display_key = FALSE;   /* no data field name was input */
	      break;
	    case 1:   /* "d" */
	      right=left;
	      num_params = sscanf(&line_local[temp], "%d %19s", &left, x_buff);
	      if (num_params == 1)
		display_key = FALSE;   /* no data field name was input */
	      break;
	  }
	}
      } else {  /* blank line */
	blank_line = TRUE;
	terminate_line (FILLER);  	/* this may need C_RETURN! */
      }

      if (!blank_line) {
	if (default_rw)
	  fprintf (device_local, "%s  RW  ", EV_NS(pad));
	else if (rd) 
	  fprintf (device_local, "%s  R   ", EV_NS(pad));
	else if (wr)
	  fprintf (device_local, "%s   W  ", EV_NS(pad));

	if (!display_key)   /* no data field name was supplied */
	  terminate_line (C_RETURN);

	for (; isalpha(line_local[temp]) == 0; temp++) {}  /* find next alpha character in the line */
	num_params = temp;
      
	if (write_protect) {	/* if write protect bit, convert data field name to lower case */
	  for (left=0;line_local[num_params]!=' '&&line_local[num_params]!='\t'&&line_local[num_params]!='\n'&&line_local[num_params]!='\0';num_params++,left++)
	    name_field[left] = text_tolower(line_local[num_params]);
	}
	else			/* otherwise convert data field name to upper case */
	{
	  for (left=0;line_local[num_params]!=' '&&line_local[num_params]!='\t'&&line_local[num_params]!='\n'&&line_local[num_params]!='\0';num_params++,left++)
	    name_field[left] = text_toupper(line_local[num_params]);
	}
	name_field[left] = '\0';
      
	if (!write_protect) {   /* if not write protect bit, then output the data field name */
	  fprintf (device_local,"%-10.10s", EV_NS(&name_field[0]));

	  if (bitclear) {   /* board requires the bit field clear info */
	    if (clear)
	      if (clr_buff[0] == '-')
		fprintf (device_local, "   -    ");  /* no reset signal for this field */
	      else
		fprintf (device_local, " %-4s   ", EV_NS(clr_buff));  /* output the signal(s) list */
	    else
	      fprintf (device_local, "   ?    ");  /* it was not supplied */
	  } else {
	    fprintf (device_local, "        ");  /* fill in with spaces */
	  }

	  for (; line_local[num_params]==' ' || line_local[num_params]=='\t';)
	    num_params++;	
	  fprintf (device_local, "%s", EV_NS(&line_local[num_params]));
          terminate_line (C_RETURN);
        }

      }
    }

  if (secure_reg_local) {
    terminate_line (FILLER);
    fprintf (device_local,"%s%s", EV_NS(pad), EV_NS(secure_string));
    terminate_line (C_RETURN);
  }

  if ((reg_array[clone_index].reg_number & PSEUDO_ADDR) == PSEUDO_ADDR) {
    terminate_line (FILLER);
    fprintf (device_local, "%s%s", EV_NS(pad), EV_NS(pseudo_string));
    terminate_line (C_RETURN);
  }
}

/* *****************************************************************************
   Routine: fix_post_chars
   Purpose: Filter to replace all Postscript control characters with their integer value.
   ***************************************************************************** */

char *fix_post_chars (char * pnt)
{
  char *my_ptr=NULL;
  char *local_ptr=NULL;

  local_ptr = pnt;			/* get internal pointer to array */
  my_ptr = (char *)my_buff;		/* get pointer to beginning of buffer */
  while ((*local_ptr != '\n') && (*local_ptr != '\0'))
    {
      switch (*local_ptr)
        {
          case '(' : strncpy (my_ptr,"\\050",4);	/* copy control chars */
                     my_ptr += 4;
                     break;
          case ')' : strncpy (my_ptr,"\\051",4);	/* copy control chars */
                     my_ptr += 4;
                     break;
          case '\\': strncpy (my_ptr,"\\134",4);	/* copy control chars */
                     my_ptr += 4;
                     break;
          case '`' : strncpy (my_ptr,"\\324",4);	/* copy control chars */
                     my_ptr += 4;
                     break;
          case '\'': strncpy (my_ptr,"\\325",4);	/* copy control chars */
                     my_ptr += 4;
                     break;
          default  : *my_ptr = *local_ptr;	/* copy normal char */
                     my_ptr++;
                     break;
        }
      local_ptr++;				/* increment pointer */
    }
  *my_ptr = '\0';				/* terminate line */
  return ((char *)my_buff);			/* return pointer to new buffer */ 

}

/* *****************************************************************************
   Routine: text_list
   Purpose: Display all text in block pointed to.
   ***************************************************************************** */

void text_list(FILE *device_local,struct tc * pnt,int cover)
{
  int i,n;
  char *text_ptr=NULL;
  
  n = size_text(pnt);
  for (i=1;i<=n;i++) 
    {
      text_ptr = (char *)next_text(pnt);
      if (post_script_flag)
        text_ptr = (char *)fix_post_chars(text_ptr);
      fprintf(device_local,"%s  %s", EV_NS(pad),EV_NS((char*)text_ptr));
      terminate_line (C_RETURN);
      if (compact_flag && file_open)
	if (line_num >= MAX_PAGE_SIZE)
	  page_header(cover);
    }
}

/* ***************************************************************************** */

/* *****************************************************************************
   Routine: display_reset
   Purpose: Per register display of bit field clear data.
   ***************************************************************************** */
void display_reset(FILE * device_local) 
{
  int indexer;
  int old_clone_index;
  int size_of_display;
  
  set_margin();
  twos_complement = 0;				/* start with no 2's comp */
  old_clone_index = clone_index;
  
  for (indexer = 0; indexer < clone_count; indexer++) {
    if (strlen(reg_array[indexer].reg_id)) {	/* if register has been initialized */
      if (bitclear && !post_script_flag) {
	fprintf (device_local,"\n");	/* normal carriage return */
	line_num++;			/* increment line number */
	if ((my_entry->pin_type == FMTA32) || (my_entry->pin_type == SWFA32))
	  fprintf(device_local,"%s%s %-8s  %s ", EV_NS(pad),EV_NS(board_str),EV_NS(reg_array[indexer].board_name),EV_NS(bd_add_str));
	else
	  fprintf(device_local,"%s%s %-8s        %12s ", EV_NS(pad),EV_NS(board_str),EV_NS(reg_array[indexer].board_name),EV_NS(base_str));
	if (((reg_array[indexer].reg_number & PSEUDO_ADDR) == PSEUDO_ADDR) || ((my_entry->base_add & 0xFF000000) == DS_PSEUDO_ADDR) || ((my_entry->base_add & 0xFF000000) == HF_PSEUDO_ADDR)) {
	  fprintf(device_local,"    xxxx    %12s ", EV_NS(name_str));
	} else {
	  if ((reg_array[indexer].reg_number & ABSOLUTE_ADDR_MASK) && (my_entry->bd_sys_bus_type < 2)) {
	    fprintf(device_local,"%08X   %12s ",  reg_array[indexer].reg_number, EV_NS(name_str));
	  } else {
	    if (my_entry->pin_type == FMTA32)
	      fprintf(device_local,"%08X  %s %08X  %s ",  my_entry->bd_base_add, EV_NS(offset_str), my_entry->offset, EV_NS(name_str));
	    else if (my_entry->pin_type == SWFA32)
	      fprintf(device_local,"    xxxx    %12s ", EV_NS(name_str));
	    else if (my_entry->bd_sys_bus_type == 1)
	      fprintf(device_local,"%04X   %12s ",  (reg_array[indexer].reg_number & 0x0000FFFF), EV_NS(name_str));
	    else
	      fprintf(device_local,"%08X   %12s ",  reg_array[indexer].reg_number, EV_NS(name_str));
	  }
	}
	fprintf(device_local,"%s", EV_NS(reg_array[indexer].reg_id));
	if (my_entry->secure_reg)	/* flag secure register */
	  fprintf (device_local," **");
	fprintf (device_local,"\n");	/* normal carriage return */
	line_num++;			/* increment line number */
      }
    }
  }
  
  clone_index = old_clone_index;
  
  if (bitclear && !post_script_flag)
    while (size_left(data_text)) {	/* until data are finished */
      if (file_open)
	bus_size_data = size_data_bus;		/* communicate bus size to pad */
      else
	bus_size_data = 0;
      set_margin();
      size_of_display = get_data_size();
      list_data(device_local,data_text);
      hold_text(data_text);	/* hold present state of text */
      fprintf (device_local,"\n");	/* normal carriage return */
      line_num++;			/* increment line number */
    }
}

