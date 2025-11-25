/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: post_script.c

    Created:  Mark Deome,  Date 9/9/89

    Purpose: Routines to handle output in Postscript format.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	1-19-90 .MED. Fixed lint errors and cleaned up code.

   ***************************************************************************** */
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <reg_dat.h>

#define MAX_FONT 41
#define LOCAL_LINE_SIZE 512
#define FONT_WIDTH 6			/* amount of pixels for font width */
#define FONT_HEIGHT 11			/* amount of pixels for font height */
#define BUS_BIT_WIDTH 3*FONT_WIDTH	/* each bit takes three characters */
#define BOX_VERT_OFFSET 4		/* amount of vertical pixels to adjust box by */
#define CNTL_H_OFFSET 15		/* control display horizontal offset */
#define CNTL_V_OFFSET 26		/* control display vertical offset */
#define LSB_H_OFFSET 15			/* lsb display horizontal offset */
#define LSB_V_OFFSET 8			/* lsb display vertical offset */
#define ADDR_V_OFFSET 17		/* address box display vertical offset */
#define HASH_MARK_HEIGHT 7		/* height of hex hash marks */
#define BLACK_PATT 0			/* black pattern number */
#define GREY_PATT 4			/* grey pattern number */
#define WHITE_PATT 7			/* white pattern number */
#define SLASH_PATT 13			/* slash pattern number */
#define NONE_PATT 15			/* empty pattern number */


char local_line[LOCAL_LINE_SIZE];
int init_ps_font();
int get_font(const char * the_font, int f_size);
void ps_scale(double factor);
int post_script_close(), post_top_page();
int setup_post_char(), terminate_line();
int ps_line(), ps_rect(), graphics_include();
int string_in(const char * token);
int font_type_not_used(char * the_font);

const char *post1_head = "FMENDPAGE";
const char *post2_head = "%%Page:";
const char *post3_head = "FMBEGINPAGE";
const char *two_pc = "%%";
extern char data_dir[];

int post_line;
double scale_factor;
int grap_font[MAX_FONT];
struct lib_font_struct {
  int size;
  int used;
  char name[30];
} lib_font[MAX_FONT];

/* *****************************************************************************
   Routine: ps_scale
   Purpose: Set or reset scale Postscript scale factor.
   ***************************************************************************** */

void ps_scale(double factor)
{
  if (factor == 1.0)			/* restoring to 1 */
    {
      fprintf(device,"%g 1 scale\n",(1/scale_factor));
      setup_post_char(FONT_NORM);	/* normal width chars */
    }
  else
    {
      fprintf(device,"%g 1 scale\n",factor);
      setup_post_char(FONT_BOLD);	/* turn bold on to get normal width chars */
    }
  scale_factor = factor;
}

/* *****************************************************************************
   Routine: get_pad_width
   Purpose: Routine to get margin width with scaleing adjustment.
   ***************************************************************************** */

int get_pad_width()
{
  int width;

  width = (strlen(pad) - 1) * FONT_WIDTH;
  width = (int)((width/scale_factor) + 0.05);			/* adjust for scale */
  return(width);
}

/* *****************************************************************************
   Routine: get_post_line
   Purpose: Routine to access local variable post_line from outside.
   ***************************************************************************** */

int get_post_line()
{
  return (post_line);
}

/* *****************************************************************************
   Routine: post_script_close
   Purpose: Routine to output postscript commands before close of file.
   ***************************************************************************** */

void post_script_close (int page_number)
{
  int ii;

  fprintf (device,"FMENDPAGE\n");
  fprintf (device,"%sTrailer\n", EV_NS(two_pc));
  fprintf (device,"%sPages: %d -1\n", EV_NS(two_pc),page_number);
  fprintf (device,"%sDocumentFonts: Courier\n", EV_NS(two_pc));
  for (ii = 1; ii < MAX_FONT; ii++)
    if (lib_font[ii].used)
      fprintf(device,"%s+ %s\n", EV_NS(two_pc),EV_NS(lib_font[ii].name));
}

/* *****************************************************************************
   Routine: post_top_page
   Purpose: Routine to handle page breaks in Postscript file.
   ***************************************************************************** */

void post_top_page (int page_number)
{
  if (page_num != 1)
    fprintf (device,"%s\n", EV_NS(post1_head));
  fprintf (device,"%s \"%d\" %d\n%s\n", EV_NS(post2_head),page_number,page_number,EV_NS(post3_head));
  setup_post_char (PS_CLEAR);		/* clear postscript to known state */
  post_line = 722;			/* start at top of page */
}

/* *****************************************************************************
   Routine: ps_line
   Purpose: Routine to draw a line in Postscript file.
   ***************************************************************************** */

void ps_line (int left, int top, int right, int bottom)
{
  fprintf (device,"%d. %d. %d. %d. 2 L\n",left,top,right,bottom);
  fprintf (device,"N\n");		/* generate stroke */
}

/* *****************************************************************************
   Routine: ps_rect
   Purpose: Routine to draw a rectangle in Postscript file.
   ***************************************************************************** */

void ps_rect (int left, int top, int right, int bottom, int fill)
{
  fprintf (device,"%d. %d. %d. %d. R\n",left,top,right,bottom);
  setup_post_char((ps_line_codes)fill);		/* set internal fill */
  setup_post_char(FILL_BLACK);		/* set border fill */
  fprintf (device,"N\n");		/* generate stroke */
}

/* *****************************************************************************
   Routine: calc_ps_rect
   Purpose: Routine to draw Draw_box rectangles in Postscript.
   ***************************************************************************** */

void calc_ps_rect (int bus_width, int start, int fill)
{
  int left,right,top,bottom;

  left = get_pad_width() + FONT_WIDTH/2 + (start * FONT_WIDTH);
  top = post_line + BOX_VERT_OFFSET;
  right = left + (bus_width * BUS_BIT_WIDTH);
  bottom = top - FONT_HEIGHT*2;
  ps_rect (left,top,right,bottom,fill);
//  return (right);
}

/* *****************************************************************************
   Routine: calc_horiz_line
   Purpose: Routine to draw horizontal Drawbox lines in Postscript.
   ***************************************************************************** */

void calc_horiz_line (int start, int length, int width)
{
  int left,right,top;

  left = get_pad_width() + (start * FONT_WIDTH);
  top = post_line + BOX_VERT_OFFSET;
  right = left + (length * FONT_WIDTH);
  if (width != (int)LINE_ONE)
    setup_post_char((ps_line_codes)width);
  ps_line (left,top,right,top);
  if (width != (int)LINE_ONE)
    setup_post_char(LINE_ONE);
}

/* *****************************************************************************
   Routine: calc_cntl_line
   Purpose: Routine to draw lines for CONTROL display in Postscript.
   ***************************************************************************** */

void calc_cntl_line (int start,int top)
{
  int left;

  left = get_pad_width() + (start * BUS_BIT_WIDTH) - CNTL_H_OFFSET;
  ps_line (left,(post_line + FONT_HEIGHT),left,(top + CNTL_V_OFFSET));
}

/* *****************************************************************************
   Routine: calc_ps_lsb
   Purpose: Routine to draw "L" lines for LSB display.
   ***************************************************************************** */

void calc_ps_lsb (int start, int bus_width)
{
  int left,right,top,bottom,ii;

  left = get_pad_width() + (start * BUS_BIT_WIDTH) + LSB_H_OFFSET;
  right = left + (bus_width * BUS_BIT_WIDTH) - FONT_WIDTH;
  top = post_line + LSB_V_OFFSET;
  bottom = top - ((bus_width - 1) * FONT_HEIGHT) - FONT_WIDTH;
  for (ii = 0; ii < bus_width; ii++)
    {
      fprintf (device,"%d. %d. %d. %d. %d. %d 3 L\n",left,top,left,bottom,right,bottom);
      fprintf (device,"N\n");		/* generate stroke */
      left += BUS_BIT_WIDTH;			/* move over 3 spaces */
      bottom += FONT_HEIGHT;			/* move up one line */
    }
}

/* *****************************************************************************
   Routine: calc_address_lines
   Purpose: Routine to calculate and draw Address box line breaks.
   ***************************************************************************** */

void calc_address_lines (int bus_width, int line_pos[4])
{
  int left,top,bottom,ii;

  top = post_line + ADDR_V_OFFSET;
  bottom = post_line - BUS_BIT_WIDTH;
  left = get_pad_width() + FONT_WIDTH/2;
  ps_line (left,top,left,bottom);			/* draw left most line */
  for (ii = 16; ii < bus_width; ii++)			/* align to 16 bit address bus */
    left += BUS_BIT_WIDTH;				/* move over 3 spaces */
  left += ((16 - line_pos[3]) * BUS_BIT_WIDTH);		/* move over to next line */
  ps_line (left,top,left,bottom);			/* draw next line */
  left += ((line_pos[3] - line_pos[2]) * BUS_BIT_WIDTH);	/* move over to next line */
  ps_line (left,top,left,bottom);			/* draw next line */
  left += ((line_pos[2] - line_pos[1]) * BUS_BIT_WIDTH);	/* move over to next line */
  ps_line (left,top,left,bottom);			/* draw next line */
  left += ((line_pos[1] - line_pos[0]) * BUS_BIT_WIDTH);	/* move over to next line */
  ps_line (left,top,left,bottom);			/* draw next line */
  left += (line_pos[0] * BUS_BIT_WIDTH);		/* move over to next line */
  ps_line (left,top,left,bottom);			/* draw next line */
}

/* *****************************************************************************
   Routine: calc_hash_lines
   Purpose: Routine to calculate and draw hexidecimal hash marks.
   ***************************************************************************** */

void calc_hash_lines (int bus_width)
{
  int left,top,bottom,ii;

  top = post_line - BUS_BIT_WIDTH;
  bottom = top - HASH_MARK_HEIGHT;
  left = get_pad_width() + FONT_WIDTH/2;
  ps_line (left,top,left,bottom);		/* do left most line */
  if (bus_width % 4)
    {
      for (ii = 0; ii < (bus_width % 4); ii++)	/* adjust to mod 4 boundry */
        left += BUS_BIT_WIDTH;			/* move over 3 spaces */
      ps_line (left,top,left,bottom);		/* do another line here */
    }
  for (ii = 0; ii < (bus_width / 4); ii++)
    {
      left += BUS_BIT_WIDTH*4;			/* move over 12 spaces */
      ps_line (left,top,left,bottom);		/* do another line here */
    }
}

/* *****************************************************************************
   Routine: setup_post_char
   Purpose: Routine to set Font and line characteristics.
   ***************************************************************************** */

void setup_post_char(ps_line_codes mode)
{
  if (post_script_flag)
    {
      switch (mode)
        {
          case FONT_NORM  : fprintf (device,"%d F\n",get_font("Courier",10)); break;
          case FONT_BOLD  : fprintf (device,"%d F\n",get_font("Courier-Bold",10)); break;
          case FONT_ITALIC: fprintf (device,"%d F\n",get_font("Courier-Oblique",10)); break;
          case FONT_BOLDIT: fprintf (device,"%d F\n",get_font("Courier-BoldOblique",10)); break;
          case FILL_BLACK : fprintf (device,"%d X\n",BLACK_PATT); break;
          case FILL_GREY  : fprintf (device,"%d X\nV\n",GREY_PATT); break;
          case FILL_WHITE : fprintf (device,"%d X\nV\n",WHITE_PATT); break;
          case FILL_SLASH : fprintf (device,"%d X\nV\n",SLASH_PATT); break;
          case FILL_NONE  : fprintf (device,"%d X\nV\n",NONE_PATT); break;
          case LINE_ONE   : fprintf (device,"0 H\n"); break;
          case LINE_TWO   : fprintf (device,"1 H\n"); break;
          case LINE_THREE : fprintf (device,"2 H\n"); break;
          case LINE_FOUR  : fprintf (device,"3 H\n"); break;
          case PS_CLEAR   : setup_post_char (LINE_ONE);
                            setup_post_char (FILL_WHITE);
                            setup_post_char (FONT_NORM); 
                            setup_post_char (FILL_BLACK); break;
          default         : break;
        }
    }
}

/* *****************************************************************************
   Routine: terminate_line
   Purpose: This routine is used to count the display lines and to generate proper 
            line termination for normal ASCII or postscript output file generation.
   ***************************************************************************** */

void terminate_line(int line_code)
{
  switch (line_code)
    {
      case FORM_FEED:		/* output form_feed */
        {
          if (post_script_flag == 0)
            fprintf (device,"\f");	/* formfeed character */
          terminate_line (C_RETURN);
          break;
        }
      case C_RETURN:		/* end of this line */
        {
          if (post_script_flag)
            {
              fprintf (device,") %zd. %d. T\n",(get_pad_width() - ((strlen(pad) - 1) * FONT_WIDTH)),post_line);
              post_line -= FONT_HEIGHT;
            }
          else
            fprintf (device,"\n");	/* normal carriage return */
          line_num++;			/* increment line number */
          break;
        }
      case FILLER:		/* blank line */
        {
          if (post_script_flag)
            post_line -= FONT_HEIGHT;
          else
            fprintf (device,"\n");	/* normal carriage return */
          line_num++;			/* increment line number */
          break;
        }
      default: break;
    }
}
 
void terminate_line(int line_code, int vector)
{
  switch (line_code)
    {
      case COMPLETE:		/* complete partial line */
        {
          if (post_script_flag)
            {
              if (vector < 0)		/* automatic calculation */
                vector = get_pad_width() - (vector * FONT_WIDTH);
              fprintf (device,") %d. %d. T\n",vector,post_line);
              post_line -= FONT_HEIGHT;
            }
          else
            fprintf (device,"\n");	/* normal carriage return */
          line_num++;			/* increment line number */
           break;
        }
      default: break;
    }
}
 
void terminate_line(int line_code, int vector, int font)
{
  switch (line_code)
    {
      case PARTIAL:		/* write out partial line and then set new characteristics */
        {
          if (post_script_flag)
            {
              if (vector < 0)		/* automatic calculation */
                vector = get_pad_width() - (vector * FONT_WIDTH);
              fprintf (device,") %d. %d. T\n",vector,post_line);
              setup_post_char ((ps_line_codes)font);	/* setup next characteristics */
              fprintf (device,"(");	/* start next line */
            }
          break;
        }
      case COMPLETE:		/* complete partial line */
        {
          if (post_script_flag)
            {
              if (vector < 0)		/* automatic calculation */
                vector = get_pad_width() - (vector * FONT_WIDTH);
              fprintf (device,") %d. %d. T\n",vector,post_line);
              post_line -= FONT_HEIGHT;
            }
          else
            fprintf (device,"\n");	/* normal carriage return */
          line_num++;			/* increment line number */
           break;
        }
      default: break;
    }
}
 
/* *****************************************************************************
   Routine: next_line
   Purpose: Get next line with content from file.
   ***************************************************************************** */

int next_line(FILE * file)
{
  char buf_line[LOCAL_LINE_SIZE];
  int i;
 
  for(;;)
    {
      if (fgets(local_line, LOCAL_LINE_SIZE, file) == NULL) return(0);
      for (i=0;local_line[i]!='\0' && local_line[i]!='!';i++) {}
      for (; local_line[i] != ' ' && local_line[i] != '\n' && local_line[i] != '\n' && i != 0; --i) {}
      local_line[i] = '\0';
      if (sscanf(local_line,"%s",buf_line) == 1) return(1);
   }
}
 
/* *****************************************************************************
   Routine: grab_until
   Purpose: Transfer data from file to r_file until line with token in it.
   ***************************************************************************** */

void grab_until(FILE * file, const char * token, FILE * r_file)
{
  int f_num;
 
  while (next_line(file))
    {
      if (string_in(token))		/* match our token */
        return;
      if ((strlen(local_line) < 5) && (string_in("F")) && (sscanf(local_line,"%d F",&f_num) == 1))
	  {
		if(f_num > sizeof(grap_font)/sizeof(*grap_font)) return;
		fprintf(r_file,"%d F\n",grap_font[f_num]);
	  }
      else
        fprintf(r_file,"%s\n", EV_NS(local_line));
    }
}   
 
/* *****************************************************************************
   Routine: trash_until
   Purpose: Search through file until token is found.
   ***************************************************************************** */
 
int trash_until(FILE * file, const char * token)
{
  int lix,size;
 
  size = strlen(token) - 1;                /* get size of token string */
  while (next_line(file))
    for (lix = 0; local_line[lix] != '\0' && local_line[lix] != '\n'; lix++)
      if (local_line[lix] == token[0])        /* if char matches token's first char */
        if (strncmp(token,&local_line[lix],size) == 0)
          return(lix);
  return(-1);
}   
 
/* *****************************************************************************
   Routine: graphics_include
   Purpose: Include single paged FrameMaker file into register manual.
   ***************************************************************************** */

int graphics_include()
{
  char *file_name=NULL;
  FILE *gf;

  if (!init_ps_font(0))			/* calculate fonts */
    return(0);
  //db_path = getenv("RDBU_PATH");
  //if (db_path == NULL)
  //  return(0);
  char file_buf[255];
  sprintf(file_buf,"%s/%s",data_dir,grap_file_name[do_graph]);
  file_name = file_buf;
  //if ((file_name = tr_find_file(db_path,grap_file_name[do_graph])) == NULL)
   // {
    //  printf("Error! Could not find %s\n", EV_NS(grap_file_name[do_graph]));
     // return(0);
    //}
  gf = fopen(file_name,"r");		/* open drawing file */
  if (gf == NULL)
    return(0);
  trash_until(gf,"FMBEGINPAGE");	/* find beginning of graphics */
  trash_until(gf,"FMBEGINPAGE");	/* this token is in the file twice */
  grab_until(gf,"FMENDPAGE",device);	/* transfer the drawing */
  fclose(gf);				/* close the drawing file */
  fprintf(device,"0 X\n");		/* clear fills for footer */
  fprintf(device,"0 F\n");		/* reset font for footer */
  return(1);				/* return success */
}

/* *****************************************************************************
   Routine: string_in
   Purpose: Check for the use of a specified string in the local_line string.
   ***************************************************************************** */

int string_in(const char * token)
{
  int lix,size;

  size = strlen(token) - 1;                     /* get size of token string */
  for (lix = 0; local_line[lix] != '\0' && local_line[lix] != '\n'; lix++)
    if (local_line[lix] == token[0])  /* if char matches token's first char */
      if (strncmp(token,&local_line[lix],size) == 0)
        return(1);                      /* string found */
  return(0);                            /* string not found */
}

/* *****************************************************************************
   Routine: init_ps_font
   Purpose: Initialize the internal font data structure with the declared fonts
            found in rdbu_post_header.
   ***************************************************************************** */

int init_ps_font(int lib_file)
{
  char *file_name=NULL;
  char the_file[30];
  char fontname[30];
  FILE *gf;
  int ii,fnum,fsize;

  if (lib_file)				/* if doing the library file */
    strcpy(the_file,"rdbu_post_header");
  else
    strcpy(the_file,grap_file_name[do_graph]);	/* use the graphics file */
  //db_path = getenv("RDBU_PATH");
  //if (db_path == NULL)
  //  return(0);
  char file_buf[255];
  sprintf(file_buf,"%s/%s",data_dir,the_file);
  file_name = file_buf;
  //if ((file_name = tr_find_file(db_path,the_file)) == NULL)
   // {
    //  printf("Error! Could not find %s\n", EV_NS(the_file));
     // return(0);
    //}
  gf = fopen(file_name,"r");		/* open the file */
  if (gf == NULL)
    return(0);
  for (ii = 0; ii < MAX_FONT; ii++)
    {					/* init our tables */
      if (lib_file)
        {
          lib_font[ii].used = 0;
          lib_font[ii].size = 24;
          strcpy(lib_font[ii].name,"Courier");
        }
      else
        grap_font[ii] = 0;
    }
  lib_font[0].used = 0;
  trash_until(gf,"BeginSetup");		/* find beginning of graphics */
  while ((next_line(gf)) && (!string_in("EndSetup")))	/* while in the setup */
    {
      if (string_in("FMDEFINEFONT"))
        if (sscanf(local_line,"%d %d. /%29s",&fnum,&fsize,fontname) == 3)
          if ((fnum >= 0) && (fnum < MAX_FONT))
            {
              if (lib_file)
                {
                  lib_font[fnum].size = fsize;
                  strcpy(lib_font[fnum].name,fontname);
                }
              else
               for (ii = 0; ii < MAX_FONT; ii++)
                 if ((fsize == lib_font[ii].size) && (strcmp(fontname,lib_font[ii].name) == 0))
                   {
                     grap_font[fnum] = ii;
                     if (font_type_not_used(fontname))
                       lib_font[ii].used = 1;
                   }
            }
    }
  fclose(gf);
  scale_factor = 1.0;			/* init the scaling factor */
  return(1);
}

/* *****************************************************************************
   Routine: font_type_not_used
   Purpose: Check if a specific font type has been used yet.
   ***************************************************************************** */

int font_type_not_used(char * the_font)
{
  int ii;

  for (ii = 0; ii < MAX_FONT; ii++)
    if ((lib_font[ii].used) && (strcmp(lib_font[ii].name,the_font) == 0))
      return(0);
  return(1);
}

/* *****************************************************************************
   Routine: get_font
   Purpose: Lookup and mark as used a specific font and size.
   ***************************************************************************** */

int get_font(const char * the_font, int f_size)
{
  int ii;

  for (ii = 0; ii < MAX_FONT; ii++)
    if ((lib_font[ii].size == f_size) && (strcmp(lib_font[ii].name,the_font) == 0))
      {
        if (font_type_not_used(lib_font[ii].name))
          lib_font[ii].used = 1;
        return(ii);
      }
  lib_font[0].used = 1;
  return(0);
}
