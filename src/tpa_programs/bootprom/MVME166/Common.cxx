#define COMMON_CXX_SCCS "@(#) 2/21/95 8.3 Common.cxx LTX"

#include <stdlib.h>
#include <stdio.h>
#include <BootProm.hxx>
#include <force_trap.h>

void
top_of_screen()
{
	printf("[1;1H\n");
	for(int cnt = 0; cnt < 30; cnt++) {
		printf("\n");
	}
	printf("[2J");
	printf("[1;1H\n");
}




void
reset_mux()
{
	long *reset_addr_digital = (long *) 0xD10080F4; /* WARNING!! this is a pit fall if address ever change */
	long *bid_addr_digital = (long *) 0xD1008074; /* WARNING!! this is a pit fall if address ever change */
	long *reset_addr_analog = (long *) 0xD90080F4; /* WARNING!! this is a pit fall if address ever change */
	long *bid_addr_analog = (long *) 0xD9008074; /* WARNING!! this is a pit fall if address ever change */

	unsigned long return_flag = 0;

	/* must be changed whenever the address change */

	boot_routine(VSB_PEEK,&reset_addr_digital, &return_flag);
	/* process digital bus */
	if (return_flag) {
		return_flag = *bid_addr_digital & (unsigned long) 0xFF000000;
		if (return_flag == 0x5B000000) { /* this is for the original TPAT */
			*reset_addr_digital = 0x00000000;
		} else { /* this is for the TPAT1 or later */
			/* turn off both head, disable Mux, mask interrupts turn off execute bit */
			*reset_addr_digital = 0x00020F84;
		} 
	}

	/* process analog bus */
	return_flag = 0;
	boot_routine(VSB_PEEK,&reset_addr_analog, &return_flag);
	if (return_flag) {
		return_flag = *bid_addr_analog & (unsigned long) 0xFF000000;
		if ( (return_flag == 0x5A000000) || (return_flag == 0x5B000000) ) { /* this is for the original TPAL or TPAT */
			*reset_addr_analog = 0x00000000;
		} else if (return_flag == 0x9F000000) { /* this is for the TPAT1 */
			/* turn off both head, disable Mux, mask interrupts turn off execute bit */
			*reset_addr_analog = 0x00020F84;
		} /* otherwise do nothing */
	}


}


unsigned long 
CheckSum(unsigned long *ptr, int cnt)
{	/* cnt is the number of unsigned long pointed to */
 
	volatile unsigned long Sum;
	Sum = 0;
        for(; cnt > 0 && ptr != (unsigned long *) 0; cnt-- ) {
		Sum = Sum + *(ptr++);
        }
	Sum = ~Sum;
        if (!Sum) {
                Sum = (unsigned long) &ptr;
        }
	return(Sum);
}

int
ev_get_str( char *str, int n)
{
	int cnt;
	int non_ch = 0;
	for(cnt = 0 ;n > 0; n--) {
		if ((*str = getchar()) == '\n' || *str == 0x0D) {
			return(n);
		} if (*str == 8) {
			if (cnt && !non_ch) {
				cnt--;
				str--;
			} else if (non_ch) {
				non_ch--;
			}
		} else if (*str == 'x' || *str == '+' || *str == '-' || (*str <= '9' && *str >= '0') || 
				*str == 'X' || (*str <= 'f' && *str >= 'a') || (*str <= 'F' && *str >= 'A')) {
			cnt++;
			non_ch = 0;
			str++;
		} else non_ch++;
	}
	*str='\n';
	return(n);
}

unsigned long
ev_get_long( unsigned long old )
{
	unsigned long value;
	char line[100];
	
	ev_get_str(line,100);
	if (line[0] == '\n') {
		return(old);
	}
	if (line[0] == '-') {
		value = strtoul(&(line[1]),(char **) NULL, 0);
		if (value) {
			return(old - value );
		} else return(old - 4);
	}
	if (line[0] == '+') {
		value = strtoul(&(line[1]),(char **) NULL, 0);
		if (value) {
			return(value + old);
		} else return(old + 4);
	}
	value = strtoul(line,(char **) NULL, 0);
	return(value);
}

void
do_control_c()
{
	unsigned long addr;
	char choice;

	top_of_screen();

	printf("BOOT PROM RS232 CONTROL:\n");
	printf("	0)	exit to monitor.\n");
	printf("	1)	run a program at a specific address.\n");
	
	printf(">>>> type the number of the command to perform:");
	choice = getchar();
	switch(choice) {
		case '0'	:	
			exit(0);
			break;
		case '1'	:
			printf("\n\nEnter the address to go to: ");
			addr = ev_get_long(0);
			if (addr) {
				go_address = addr;
			} else exit(0);
			break;
		default	:
			break;
	}
	top_of_screen();
	control_c_flag = 0;
}


