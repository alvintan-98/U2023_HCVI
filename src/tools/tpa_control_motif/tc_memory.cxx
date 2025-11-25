
#include <stdlib.h>
#include <tpa_control.hxx>

unsigned long *memory_offset = (unsigned long *) tpa_addr;

const int max_line = 25;	/* maximum number of lines displayed */
const int max_col = 120;	/* maximum number of columns displayed */

const int line_length = 64;	/* this is a fixed number for all lines */

char display_line[max_line*max_col + 30];
char old_display_line[max_line*max_col + 30];
char *current_str = NULL;
char *memory_display_str = &(display_line[0]);

#define MEMORY_FILL_STRING current_str = &(display_line[strlen(display_line)]); sprintf

static char
convert_to_char(unsigned char ch)
{
	if (ch < 0x20 || ch > 176) { /* if it is not visible */
		return('.');
	} else return ch;
}

static void
print_heading(int col)
{
	switch(col) {
	    case 2:
		MEMORY_FILL_STRING(current_str,"%-15s%-24s%-24s\n","ADDRESS",
			"0x00000000","0x00000008");
		break;
	    case 4:
	    default:
		MEMORY_FILL_STRING(current_str,"%-15s%-12s%-12s%-12s%-12s\n","ADDRESS",
			"0x00000000","0x00000004","0x00000008","0x0000000C");
		break;
	}
	MEMORY_FILL_STRING(current_str,"===============================================================\n");
}


static void
print_empty()
{
	print_heading(4);
	for(int cnt = 0; cnt < 16; cnt++) {
		MEMORY_FILL_STRING(current_str,"0x%08x     %-12s%-12s%-12s%-12s\n",cnt*16,
			"No data","No data","No data","No data");
	}
}

void
print_ASCII(unsigned char *ptr)
{
	print_heading(4);
	for(int cnt = 0; cnt < 16; cnt++) {
		MEMORY_FILL_STRING(current_str,"0x%08x     ",((unsigned long) ptr - (unsigned long) tpa_addr));
		for(int char_cnt = 0; char_cnt < 4; char_cnt++) {
			MEMORY_FILL_STRING(current_str,"%2c%2c%2c%2c    ",
				convert_to_char(*(ptr)), 
				convert_to_char(*(ptr+1)), 
				convert_to_char(*(ptr+2)), 
				convert_to_char(*(ptr+3)));
				ptr += 4;
		}
		MEMORY_FILL_STRING(current_str,"\n");
	}
}


void
print_float(float *ptr)
{
	print_heading(4);
	ptr = (float *) ((unsigned long) ptr & 0xFFFFFFFC); /* keep the address on a long word boundary */
	for(int cnt = 0; cnt < 16; cnt++) {
		MEMORY_FILL_STRING(current_str,"0x%08x     %-12.3e%-12.3e%-12.3e%-12.3e\n",
			((unsigned long) ptr - (unsigned long) tpa_addr),
			*(ptr), *(ptr+1), *(ptr+2), *(ptr+3));
		ptr += 4;
	}
}

void
print_double(double *ptr)
{
	print_heading(2);
	ptr = (double *) ((unsigned long) ptr & 0xFFFFFFFC); /* keep the address on a long word boundary */
	for(int cnt = 0; cnt < 16; cnt++) {
		MEMORY_FILL_STRING(current_str,"0x%08x     %-24.8e%-24.8e\n",
			((unsigned long) ptr - (unsigned long) tpa_addr),
			*(ptr), *(ptr+1));
		ptr += 2;
	}
}

void
print_hex(unsigned long *ptr)
{
	print_heading(4);
	ptr = (unsigned long *) ((unsigned long) ptr & 0xFFFFFFFC); /* keep the address on a long word boundary */
	for(int cnt = 0; cnt < 16; cnt++) {
		MEMORY_FILL_STRING(current_str,"0x%08x     0x%08x  0x%08x  0x%08x  0x%08x  \n",
			((unsigned long) ptr - (unsigned long) tpa_addr),
			*(ptr), *(ptr+1), *(ptr+2), *(ptr+3));
		ptr += 4;
	}
}

unsigned long *
get_hex(int pos)
{
	/* get the address of the location associated with the cursor position */
	pos -= (2 * line_length); /* header */
	unsigned long *offset = memory_offset;
	int line_cnt = pos/line_length;
	offset += (line_cnt * 4);
	pos = pos % line_length;
	pos -= 15; /* address tag */
	for(int lcnt = 0; lcnt < 4 && pos > 0; lcnt++) {
		pos -= 12;
		if (pos < 0) {
			break;
		}
		offset++;
	}
	if (((unsigned long) offset - (unsigned long)memory_offset) >= 0x100) {
		offset = memory_offset;
	}
	DEBUG_PRINT(stderr,"offset = %08X %08x\n", offset, (offset -  memory_offset));
	return(offset);
}


void
update_memory_display()
{
	DEBUG_PRINT(stderr,"update_memory_display() : memory_display_modify=%d\n",memory_display_modify);
	if (memory_display_modify) { /* in the middle of a modification */
		return;
	}
	memory_display_no_mod = 1;
	XmTextPosition insert_pos = XmTextGetInsertionPosition(memory_display_text);

	current_str = &(display_line[0]);
	*current_str = '\0';
	if (memory_offset == NULL) memory_offset = (unsigned long *) tpa_addr;
	if (drivers_valid) {
	    switch(current_display_type) {
		case DISPLAY_ASCII:
			print_ASCII((unsigned char *) memory_offset);
			break;
		case DISPLAY_FLOAT:
			print_float((float *) memory_offset);
			break;
		case DISPLAY_DOUBLE:
			print_double((double *) memory_offset);
			break;
		case DISPLAY_HEX:
		default:
			print_hex((unsigned long *) memory_offset);
			break;
	    }
	} else {
	    print_empty();
	}
	XmTextReplace(memory_display_text, (XmTextPosition) 0, 
		XmTextGetLastPosition(memory_display_text), display_line);

	XmTextPosition left_pos = 0;
	XmTextPosition right_pos = 0;
	int end_of_line = strlen(display_line);
	XmTextSetHighlight(memory_display_text, 0, end_of_line, XmHIGHLIGHT_NORMAL);
	while(end_of_line > 0) {
		for(left_pos = right_pos;
			display_line[left_pos] == old_display_line[left_pos] && end_of_line-- >=0; 
			left_pos++) {
			old_display_line[left_pos] = display_line[left_pos];
		}
		for(right_pos = left_pos; 
			display_line[right_pos] != old_display_line[right_pos] && end_of_line-- >=0; 
			right_pos++) {
			old_display_line[right_pos] = display_line[right_pos];
		}
		if (right_pos != left_pos) {
			XmTextSetHighlight(memory_display_text, left_pos, right_pos, XmHIGHLIGHT_SELECTED);
		}
	}
		
	XmTextSetInsertionPosition(memory_display_text, insert_pos);
	memory_display_no_mod = 0;
	XFlush(XtDisplay(AppShell));
}

void
memory_display_set_offset(unsigned long offset)
{
	memory_offset = ((unsigned long *) ((unsigned long) tpa_addr + offset));
	update_memory_display();
}

void
memory_display_page_up()
{
	memory_offset = ((unsigned long *) ((unsigned long) memory_offset - 0x100));
	if (memory_offset < (unsigned long *) tpa_addr) {
		memory_offset = (unsigned long *) tpa_addr;
	}
	update_memory_display();
}

void
memory_display_page_down()
{
	memory_offset = ((unsigned long *) ((unsigned long) memory_offset + 0x100));
	update_memory_display();
}

void
memory_display_set_data(void *ptr)
{
	if (drivers_valid) {
	    switch(current_display_type) {
		case DISPLAY_ASCII:
			{
			*((unsigned char *)memory_offset) = *((unsigned char *) ptr);
			}
			break;
		case DISPLAY_FLOAT:
			{
			float tmp_float = (float) atof((char *) ptr);
			*((float *)memory_offset) = tmp_float;
			}
			break;
		case DISPLAY_DOUBLE:
			{
			*((double *)memory_offset) = atof((char *) ptr);
			}
			break;
		case DISPLAY_HEX:
		default:
			*((unsigned long *)memory_offset) = strtoul((char *) ptr, 0, NULL);
			break;
	    }
	    update_memory_display();
	}
}
