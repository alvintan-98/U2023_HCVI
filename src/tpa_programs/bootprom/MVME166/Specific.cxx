#define SPECIFIC_CXX_SCCS "@(#) 2/24/95 8.6 Specific.cxx LTX"
/* Define the Board specific routines */
/* Mei-Mei Su */

#include <stdio.h>
#include <BootProm.hxx>

void
usleep(unsigned int usec)
{
	unsigned long val = 0x0600ul;
	VMEChip2Ptr->Timer2Counter = 0;
	TimerTickFlag = 1;
	VMEChip2Ptr->Timer2Compare = usec;
	/* Start the timer */
	val = 0x00000600ul;
	 VMEChip2Ptr->BoardControl = VMEChip2Ptr->BoardControl | val;
	val = 0x00000100ul;
	 VMEChip2Ptr->BoardControl = VMEChip2Ptr->BoardControl | val;
        while(TimerTickFlag && !control_c_flag);
}
	
unsigned int
sleep(unsigned int seconds) 
{
	usleep(seconds * (1000000));
	return(seconds);
}


unsigned long
CheckSRAM()
{
	unsigned long Sum = SRAM_CHECKSUM;
	if (Sum != SRAM_MemoryPtr->CheckSum) {
		printf("SRAM area is corrupted %08x != %08x (%08X) Setting SRAM to Zero\n",
			Sum,
			SRAM_MemoryPtr->CheckSum,
			&(SRAM_MemoryPtr->CheckSum));
		unsigned long *ptr = (unsigned long *) SRAM_ConfMemoryPtr;
		for(int cnt = 0; cnt < ((sizeof(SRAM_ConfMemory))/4); cnt++)  {
			*ptr++ = 0ul;
		}
		Sum = SRAM_CHECKSUM;
		SRAM_MemoryPtr->CheckSum = Sum;
		printf("Setting new checksum to %08X\n", Sum);
	}

	return(Sum);
}

static int _memory_peek_flag = 0;
int
memory_peek(void * ptr)
{
        BusErrorFlag = 0;       /* initiallize the flag */
        SetBusErrorInterrupt();
        *((unsigned long *) ptr) = 0;
        for(_memory_peek_flag = 0; _memory_peek_flag < 1000; _memory_peek_flag++
);
        ResetBusErrorInterrupt();
        return(BusErrorFlag);
}


void
boot_reset()
{
	unsigned long *ptr = (unsigned long *) 0xfff40104;
	unsigned long val = 0x80;
	*ptr |= val;
}
