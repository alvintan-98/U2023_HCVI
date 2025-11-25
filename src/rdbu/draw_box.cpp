/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: draw_box.c

    Created:  Ed McLaughlin,  Date 2-10-89

    Purpose: To generate display address and data boxes for register manual
             generator. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	1-25-90 .MED. Added MM_DPS and MM_VI addr_types.
	4-9-90  .MED. Added MM_PPMU and MM_PER_HEAD addr_types.
       05-07-97 .vas. Revised register data field display in reg_manual format (SPR LTXtr08407)

   ***************************************************************************** */
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <reg_dat.h>

#define END_MINUS_1 3*FULL_BUS_SIZE-1
#define END_MINUS_2 END_MINUS_1-1

char bord[] = "+-----------------------------------------------------------------------------------------------+";
char xbord[] = "+-----------+-----------+-----------+-----------+-----------+-----------+-----------+-----------+";
char cent[] = "|                                                                                               |";
char border[MAX_WIDTH_SIZE];
char xborder[MAX_WIDTH_SIZE];
char center[MAX_WIDTH_SIZE];
char add_upper[] = "|   Crate   |        Function       | I|      Pin/Item      |";
char fmt0_upper[] = "|           Pin         |   Register   |ID|LS|  |";	/* FMT1 */
char fmt1_upper[] = "|     Group       |  Register |     ID    |LS|  |";	/* FMT4 */
char fmt2_upper[] = "|    Group     |   Register   |     ID    |LS|  |";	/* FMT8 */
char fmt3_upper[] = "|   Group   |    Register     |     ID    |LS|  |";	/* FMT16 */
char fmt4_upper[] = "|  Group |      Register      |     ID    |LS|  |";	/* FMT32 */
char fmt5_upper[] = "|Group|        Register       |     ID    |LS|  |";	/* FMT64 */
char fmt6_upper[] = "|Crate|        Register       |     ID    |LS|  |";	/* FMT0 */
char fmt7_upper[] = "|LT|         Register         |     ID    |LS|  |";	/* LTX & TPA */
char fmt8_upper[] = "|Gr|         Register         |     ID    |LS|  |";	/* FMT128 */
char type_RW[] = "RW";
char vert_line = '\0';
char cross_bar = '\0';
char fill_in   = '\0';
     
void display_type(int width);
     
void draw_box(FILE * device_local, int width, struct tc * pnt, char fill_c, char DA_flag)
/* FILE *device_local; */
/* int width; */		/* the width of the box (bits, not characters) */
/* int pnt; */		/* thread to the list of box description text lines */
/* char fill_c; */		/* the box background fill character */
/* char DA_flag; */   	/* data field 'D',or address field */
{
  int  ix = 0, temp = 0, middle = 0 , zz = 0, xx = 0;
  int  left = 0, right = 0, lx = 0, rx = 0;
  char name[SMALL_BUFF];  memset( name, 0, sizeof( name ));
  char s_char[MED_BUFF];  memset( s_char, 0, sizeof( s_char ));
  char *line_local=NULL;
  char type[SMALL_BUFF];  memset( type, 0, sizeof( type ));
  int  nn = 0, n_fields = 0, lefty = 0, ii = 0, default_data = 0;
  int full_data_bus = 0;	/* is the data bus equal to 32 bits */
  int line_pos[4];		/* address line position array */
  memset( line_pos, 0, sizeof( line_pos ));
  int absolute = 0;		/* address is an absolute number */

  /* calculate the index of buffer where box will beginning to draw (ie. the beginning of MSB. */
  ix = (FULL_BUS_SIZE * CHARS_PER_ROW) - (width * CHARS_PER_ROW);	
				 
  strcpy (border,bord);
  strcpy (center,cent);
  strcpy (xborder,xbord);
  if (post_script_flag)
    { vert_line = ' '; cross_bar = ' '; fill_in = ' '; }
  else
    { vert_line = '|'; cross_bar = '+'; fill_in = fill_c; }

  center[ix] = vert_line;
  border[ix] = cross_bar;
  xborder[ix] = cross_bar;

  if (DA_flag == 'D')				/* data box call */
    {
      if ((width == FULL_BUS_SIZE) && (file_open))
        full_data_bus = 1;			/* 32 bit data bus */
      if (post_script_flag)
        {
          if (full_data_bus)
            ps_scale(0.8);			/* scale x coord to 80% */
          calc_ps_rect(width,0,FILL_GREY);	/* generate our box */
          calc_hash_lines (width);		/* generate hex hash lines */
        }
      for (temp = ix + 1; temp < FULL_BUS_SIZE * CHARS_PER_ROW; temp++) 
	{					/* data call */
	  center[temp] = fill_in;		/* fill desired character to center */
	  border[temp] = '-';
	}
    } 
  else 
    {						/* address call */
      
      /* Output the field name of the addressing format above the addressing box */
      
      if (width > 16) {
        width = 16;
        absolute = 1;
        ix = (FULL_BUS_SIZE * CHARS_PER_ROW) - (width * CHARS_PER_ROW);	
      }
      fprintf(device_local, "%s", EV_NS(pad));		/* center display */
      line_pos[0] = 1;
      line_pos[1] = 2;
      line_pos[2] = 6;
      switch (reg_array[clone_index].addr_type) {
        case MM_PIN:					/* FMT1 */
          fprintf(device_local,"%s", EV_NS(fmt0_upper));
          line_pos[2] = 3; 
          line_pos[3] = 8; 
          break;
        case FMT4: 				/* FMT4 */
          fprintf(device_local,"%s", EV_NS(fmt1_upper));
          line_pos[3] = 10; 
          break;
        case FMT8: 				/* FMT8 */
          fprintf(device_local,"%s", EV_NS(fmt2_upper));
          line_pos[3] = 11; 
          break;
        case FMT16: 				/* FMT16 */
          fprintf(device_local,"%s", EV_NS(fmt3_upper));
          line_pos[3] = 12; 
          break;
        case FMT32: 				/* FMT32 */
          fprintf(device_local,"%s", EV_NS(fmt4_upper));
          line_pos[3] = 13; 
          break;
        case FMT64: 				/* FMT64 */
          fprintf(device_local,"%s", EV_NS(fmt5_upper));
          line_pos[3] = 14; 
          break;
        case FMT0: 				/* FMT0 */
          fprintf(device_local,"%s", EV_NS(fmt6_upper));
          line_pos[3] = 14; 
          break;
	case MM_PPMU:
	case MM_PER_HEAD:
        case MM_DPS:
        case MM_PMU:
        case LTX_BUS:				/* LTX & TPA */
          fprintf(device_local,"%s", EV_NS(fmt7_upper));
          line_pos[3] = 15; 
          break;
        case FMT128:				/* FMT128 */
          fprintf(device_local,"%s", EV_NS(fmt8_upper));
          line_pos[3] = 15; 
          break;
        default: 				/* NGM register */
          fprintf(device_local,"%s", EV_NS(add_upper));
          line_pos[0] = 7;
          line_pos[1] = 8;
          line_pos[2] = 16;
          line_pos[3] = 16;
      }
      terminate_line (C_RETURN);
      if (post_script_flag)
        {
          calc_ps_rect(width,0,FILL_WHITE);	/* generate our box */
          calc_address_lines(width,line_pos);	/* generate the vertical lines */
          calc_hash_lines (width);		/* generate hex hash lines */
        }
      
      /* Calculation the binary number and put into addressing box */
      
      xx = 1;					/* set the LSB to be 1 */
      xx = xx << width - 1;			/* shift (width-1) bits to the MSB */
      zz = 2;					/* offset to fill binary number */

      /* the page cannot handle anything > 16 bits, so leave the upper half off */
      absolute = reg_array[clone_index].reg_number & ~ABSOLUTE_ADDR_MASK;

      for (temp = ix + 1; temp < FULL_BUS_SIZE * CHARS_PER_ROW; temp++) 
	{
	  if (zz == CHARS_PER_ROW)  {
	    {	/* 3 space for 1 bit */
	      zz = 0;
	      if (xx & absolute) /* find out the address bit to be 0 or 1 */
	  	  center[temp] = '1';
	      else
		center[temp] = '0';
	      xx = xx >> 1;
	    } 
	  } else {
	    center[temp] = ' ';
          }
	  zz++;
	  border[temp] = '-';
	  display_type(width);
	}
      for (ii = 0; ii < 4; ii++)
        {
          center[ix + (width - line_pos[ii]) * CHARS_PER_ROW] = vert_line;		/* fill "|" on center */
          border[ix + (width - line_pos[ii]) * CHARS_PER_ROW] = cross_bar;		/* fill "+" on border */
        }
      border[ix + (width - HALF_BUS) * CHARS_PER_ROW] = cross_bar;        /* fill "+" on border for "function" */
      center[ix + (width - HALF_BUS) * CHARS_PER_ROW] = vert_line;        /* fill "|" on center for "function" */
    }
  n_fields = size_left(pnt);			/* get the number of item in the data
				 		* link, ie. how many lines data */
  for (nn = 1; nn <= n_fields; nn++) 
    {
      default_data = 0;				/* don't want to process anything but default data */
      line_local = (char *) next_text(pnt);		/* get a line from data link
					 	* and put it into buffer "line". */
      
      for (zz = 0; zz < (int)DK_LAST; zz++)
	if (strncmp(line_local, data_codes[zz].key_code, 4) == 0)
	  break;
      
      switch (data_codes[zz].key_count) 		/* process data field */
	{
	case DK_CONTROL:	/* CONT: */
	case DK_EXCEPT:		/* EXCEPTION: */
	case DK_2SCOMP:		/* TWOS */
	case DK_RANGE:		/* RANG */
	case DK_SECURE:		/* SECU */
        case DK_RESET:		/* RESE */
        case DK_CATCH:		/* CATC */
	  break;
	case DK_LSB:		/* LSB: */
	  sscanf(line_local, "LSB: %19s %d %d %d %79s", name, &left, &right, &temp, s_char);
	  break;
	case DK_DATA:		/* DATA */
	  nn = n_fields+1;	/* cause exit of this portion */
          break;
	case DK_LAST:
	default:	/* normal text data */
          default_data = 1;	/* enable processing of data */

	  int char_ptr = 0;
	  boolean write_prot = FALSE;
	  while ((line_local[char_ptr] == ' ') && (line_local[char_ptr] != '\0' )) char_ptr++; /* skip any leading spaces */

	  if (line_local[char_ptr] != '\0') {  /* found a character : R/W is an optional item and Clear signals are   */
	                               /* only for boards that have been designated with the BITCLEAR keyword */
	    switch (line_local[char_ptr]) {
	      case 'R':   /* read only */
	      case 'r':
		char_ptr++;   /* skip over the char */
		while ((line_local[char_ptr] == ' ') && (line_local[char_ptr] != '\0' )) char_ptr++; /* skip any following spaces */
		break;

	      case 'W':   /* write only */
	      case 'w':
		char_ptr++;   /* skip over the char */
		while ((line_local[char_ptr] == ' ') && (line_local[char_ptr] != '\0' )) char_ptr++; /* skip any following spaces */
		break;

	      case 'P':   /* write protect */
	      case 'p':
		write_prot = TRUE;
		char_ptr++;   /* skip over the char */
		while ((line_local[char_ptr] == ' ') && (line_local[char_ptr] != '\0' )) char_ptr++; /* skip any following spaces */
		break;

	      default:
		break;
	    }

	    if (line_local[char_ptr] != '\0') {  /* found a character : check for Clear signal codes */
	      switch (line_local[char_ptr]) {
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
		  while ((line_local[char_ptr] != ' ') && (line_local[char_ptr] != '\0' )) {  /* skip over the bit field clear codes */
		    char_ptr++;
		  }
		  break;

	        default:
		  break;
	      }

	      /* assume Start/Stop bit position data follows */
	      temp = sscanf (&line_local[char_ptr], "%d %d %19s", &left, &right, name);
	      switch (temp) {
	        case 3:   /* "d d s "*/
		  if (write_prot)
		    str_tolower(name);
		  else
		    str_toupper(name);
		  break;

	        case 2:   /* "d d ", no s field */
		  strcpy(name, type_RW);
		  break;

	        case 1:   /* "d" */
		  temp = sscanf (&line_local[char_ptr], "%d %19s", &left, name);
		  switch (temp) {
		    case 2:       /* one bit position + field name */
		      right = left;
		      if (write_prot)
			str_tolower(name);
		      else
			str_toupper(name);
		      break;

		    case 1:       /* one bit position, no field name */
		      right = left;
		      strcpy(name, type_RW);
		      break;

		    default:
		      break;
		  }
	        default:
		  break;
	      }
	    }
	  } else {  /* blank line */

	  }
	  break;
	}
      /* scan "line" buffer to parsing line information, like bit number name etc. */
      
      /* str_toupper(name); */
      if (default_data)			/* if valid data to be processed */
        {
          ii = strlen(name);	/* get the length of name in order to put into drawing box */
      
          if (left < right) 
            { temp = left; left = right; right = temp; }

          lx = ((FULL_BUS_SIZE-1) * CHARS_PER_ROW) - (left * CHARS_PER_ROW);	/* calculate the index of upper boundary */
          rx = (FULL_BUS_SIZE * CHARS_PER_ROW) - (right * CHARS_PER_ROW);	/* calculate the index of lower boundary */
	  if ( lx < 0 ) lx = 0;
	  if ( rx < 0 ) rx = 0;
      
          for (zz = lx; zz < rx; zz++) {
	    center[zz] = ' ';
	  }
      
          temp = (left - right) * CHARS_PER_ROW + 2;		/* get the space of display field */
          if (ii > temp)
	    ii = temp;				/* ii:the length of strings, temp:the space of
					 * display field */
      
      /* if the length of string bigger than the space of display field, truncate the display string */
      
          middle = (temp - ii) / 2 + 1;		/* calculate the center pointer of display */
      
          strncpy(&center[lx + middle], name, ii);
          if (post_script_flag)
            {
              lefty = lx - ((FULL_BUS_SIZE - width) * CHARS_PER_ROW);
              calc_ps_rect ((left-right)+1,lefty,FILL_WHITE);
            }
          center[lx] = vert_line;
          border[lx] = cross_bar;
          center[rx] = vert_line;
          border[rx] = cross_bar;
        }
    }
  
  if (post_script_flag)
    terminate_line (FILLER);
  else
    {
      fprintf(device_local, "%s%s", EV_NS(pad), EV_NS(&border[ix]));
      terminate_line (C_RETURN);
    }
  fprintf(device_local, "%s%s", EV_NS(pad), EV_NS(&center[ix]));
  terminate_line (C_RETURN);
  if (post_script_flag)
    terminate_line (FILLER);
  else
    {
      fprintf(device_local, "%s%s", EV_NS(pad), EV_NS(&xborder[ix]));
      terminate_line (C_RETURN);
    }
  
  if ((full_data_bus == 0) || (post_script_flag))
    fprintf(device_local,"%s", EV_NS(pad));
  for (temp = width - 1; temp >= 0; temp--)
    fprintf(device_local, " %2d", temp);
  terminate_line (C_RETURN);
  if (full_data_bus && post_script_flag)
    ps_scale(1.0);		/* return scale to normal setting */
}

/* *****************************************************************************
   Routine: twos_root
   Purpose: return root 2 version of input integer.
   ***************************************************************************** */

int twos_root(int value)
{
  int index = 0;
  
  while ((value != 1) && (index < 8))
    {
      index++;	/* increment counter */
      value /= 2;	/* divide by 2 */
    }
  return (index);
}


/* *****************************************************************************
   Routine: display_type
   Purpose: Add the address type display to the drawn box.
   ***************************************************************************** */

void display_type(int width)
{
  int temp = 0,lx = 0,rx = 0,ii = 0,middle = 0,zz = 0,lefty = 0;
  int left = 0;
  int right = 0;

  switch (reg_array[clone_index].addr_type) {
    case NGM_PIN:	/* NGM_PIN */
      left = 6;
      break;
    case NGM_PMU:	/* NGM_PMU */
      break;
    case NGM_DPS:	/* NGM_DPS */
      left = 1;
      break;
    case NGM_SLOT:	/* NGM_SLOT */
      left = twos_root(reg_array[clone_index].slots_per_tpa) - 1;
      break;
    case MM_PIN:	/* MM PIN */
      left = 15;
      right = 8;
      break;
    case FMT4:		/* FMT4 */
      left = 15;
      right = 10;
      break;
    case FMT8:		/* FMT8 */
      left = 15;
      right = 11;
      break;
    case FMT16:		/* FMT16 */
      left = 15;
      right = 12;
      break;
    case FMT32:		/* FMT32 */
      left = 15;
      right = 13;
      break;
    case FMT64:		/* FMT64 */
      left = 15;
      right = 14;
      break;
    case FMT128:	/* FMT128 */
      left = 15;
      right = 15;
      break;
    case MM_DPS:	/* MM_DPS */
      left = 11;
      right = 9;
      break;
    case MM_PPMU:
    case MM_PMU:	/* MM_VI */
      left = 10;
      right = 9;
      break;
    case MM_PER_HEAD:	/* MM_VI */
      left = 9;
      right = 9;
      break;
    case FMT0:		/* FMT0 */
    default:
      return;
    }
  
  /*
   * if (left<right) { temp=left;left=right;right=temp; }  *//* make left>=right i.e. exchange left & right when
				   * left<right
				   */
  lx = ((FULL_BUS_SIZE-1) * CHARS_PER_ROW) - (left * CHARS_PER_ROW);/* caculate the index of upper boundary */
  rx = (FULL_BUS_SIZE * CHARS_PER_ROW) - (right * CHARS_PER_ROW);/* caculate the index of lower boundary */
  
  for (zz = lx; zz < rx; zz++) {
    center[zz] = ' ';
  }
  
  ii = strlen(reg_array[clone_index].addr_field);
  temp = (left - right) * CHARS_PER_ROW + 2;	/* get the space of display field */
  if (ii > temp)
    ii = temp;		/* ii:the length of strings, temp:the space of
			 * display field */
  
  /*
   * if the length of string bigger than the space of display field,
   * truncate the display string
   */
  
  middle = (temp - ii) / 2 + 1;	/* calculate the center pointer of display */
  
  //strncpy(&center[lx + middle], reg_array[clone_index].addr_field, ii);
  memcpy(&center[lx + middle], reg_array[clone_index].addr_field, ii);

  if (post_script_flag)
    {
      lefty = lx - ((FULL_BUS_SIZE - width) * CHARS_PER_ROW);
      calc_ps_rect ((left-right)+1,lefty,FILL_WHITE);
    }
  center[lx] = vert_line;
  border[lx] = cross_bar;
  center[rx] = vert_line;
  border[rx] = cross_bar;
}

/* ***************************************************************************** */
