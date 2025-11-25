#include <evAMCC.hxx>
#include <pipeDrv.h>
#include <selectLib.h>
#include <string.h>

static char *FIFO_PipeName = "/pipe/FIFOpipe";
static int FIFO_PipeFd = -1;

evAMCC5933::
evAMCC5933(int bus, int devno)
{
	UINT32 base = 0;
	pciConfigInLong(bus, devno, 0, PCI_CFG_BASE_ADDRESS_0, (int *) &base);


	for(int cnt = 0; cnt < sizeof(OutMailbox)/sizeof(UINT32); cnt++) {
		OutMailbox[cnt] = base;
		base = base + sizeof(UINT32);
	}
	for(cnt = 0; cnt < sizeof(InMailbox)/sizeof(UINT32); cnt++) {
		InMailbox[cnt] = base;
		base = base + sizeof(UINT32);
	}

	FIFO = base;
	base = base + sizeof(UINT32);
	MWAR = base;
	base = base + sizeof(UINT32);
	MWTC = base;
	base = base + sizeof(UINT32);
	MRAR = base;
	base = base + sizeof(UINT32);
	MRTC = base;
	base = base + sizeof(UINT32);
	MBEF = base;
	base = base + sizeof(UINT32);
	INTCSR = base;
	base = base + sizeof(UINT32);
	MCSR = base;


	if (FIFO_PipeFd < 0) {
		pipeDevCreate(FIFO_PipeName, 10,100);
		FIFO_PipeFd = open(FIFO_PipeName, O_RDWR, 0777);
	}
		
}

evAMCC5933::
~evAMCC5933()
{
}

UINT32 evAMCC5933::
Read(UINT32 addr)
{
	return sysPciInLong(addr);
}

void evAMCC5933::
Write(UINT32 addr, UINT32 val)
{
	sysPciOutLong(addr, val);
}


void evAMCC5933::
Write_RMW(UINT32 addr, UINT32 val)
{
	UINT32 Val = sysPciInLong(addr);
	Val |= val;
	sysPciOutLong(addr, Val);
}


void evAMCC5933::
Write_RMW_Off(UINT32 addr, UINT32 val)
{
	UINT32 Val = sysPciInLong(addr);
	Val &= ~val;
	sysPciOutLong(addr, Val);
}


void evAMCC5933::
Status()
{
	printf("AMCC 5933 base address of 0x%08X\n", OutMailbox[0]);
	UINT32 mcsr = Read(MCSR);
	UINT32 mwar = Read(MWAR);
	UINT32 mwtc = Read(MWTC);
	UINT32 mrar = Read(MRAR);
	UINT32 mrtc = Read(MRTC);
	UINT32 intcsr = Read(INTCSR);
	UINT32 mbef = Read(MBEF);

	printf("\tMaster Control/Status Register = \t0x%08X\n", mcsr);
	printf("\t\tTransfer Count Enabled is    \t%s\n", (mcsr & 0x1000000 ? "TRUE" : "FALSE"));
	printf("\t\tWrite FIFO Transfer Count is \t%s zeros\n", (mcsr & 0x80 ? "ALL" : "NOT ALL"));
	printf("\t\tRead  FIFO Transfer Count is \t%s zeros\n", (mcsr & 0x40 ? "ALL" : "NOT ALL"));
	printf("\t\tWrite FIFO is                \t%s\n", (mcsr & 0x20 ? "EMPTY" : "NOT EMPTY"));
	printf("\t\tWrite FIFO have 4+ spaces is \t%s\n", (mcsr & 0x10 ? "TRUE" : "FALSE"));
	printf("\t\tWrite FIFO is                \t%s\n", (mcsr & 0x08 ? "FULL" : "NOT FULL"));
	printf("\t\tRead  FIFO is                \t%s\n", (mcsr & 0x04 ? "EMPTY" : "NOT EMPTY"));
	printf("\t\tRead  FIFO have 4+ spaces is \t%s\n", (mcsr & 0x02 ? "TRUE" : "FALSE"));
	printf("\t\tRead  FIFO is                \t%s\n", (mcsr & 0x01 ? "FULL" : "NOT FULL"));

	
        {
                printf("\tMaster Write Address Register = \t0x%08X\n", mwar);
                printf("\t\tWrite Transfer Address is    \t0x%08X\n", (mwar & 0xFFFFFFFC));
                printf("\t\tWrite Transfer Count Register\t0x%08X\n", mwtc);
                printf("\t\tWrite Transfer Count is      \t%-5d bytes or %-4d words\n", (mwtc & 0x07FFFFFF), (mwtc & 0x07FFFFFF)/4);
        }
        {
                printf("\tMaster Read Address Register = \t0x%08X\n", mrar);
                printf("\t\tRead Transfer Address is     \t0x%08X\n", (mrar & 0xFFFFFFFC));
                printf("\t\tRead Transfer Count Register = \t0x%08X\n", mrtc);
                printf("\t\tRead Transfer Count is       \t%-5d bytes or %-4d words\n", (mrtc & 0x07FFFFFF), (mrtc & 0x07FFFFFF)/4);
        }
        {
                printf("\tInterrupt Control/Status  =    \t0x%08X\n", intcsr);
                printf("\t\tFIFO and Endian Control =    \t%02X\n", (intcsr & 0xFF000000 >> 24));
                printf("\t\tInterrupt is                 \t%s\n", (intcsr & 0x00800000 ? "Asserted" : "Not Asserted"));
                printf("\t\tTarget Abort is              \t%s\n", (intcsr & 0x00200000 ? "TRUE" : "FALSE"));
                printf("\t\tMaster Abort is              \t%s\n", (intcsr & 0x00100000 ? "TRUE" : "FALSE"));
                printf("\t\tRead Transfer Complete is    \t%s\n", (intcsr & 0x00080000 ? "TRUE" : "FALSE"));
                printf("\t\tWrite Transfer Complete is   \t%s\n", (intcsr & 0x00040000 ? "TRUE" : "FALSE"));
                printf("\t\tIncoming Mailbox is          \t%s\n", (intcsr & 0x00020000 ? "TRUE" : "FALSE"));
                printf("\t\tOutgoing Mailbox is          \t%s\n", (intcsr & 0x00010000 ? "TRUE" : "FALSE"));
                printf("\t\tRead Transfer Interrupt is   \t%s\n", (intcsr & 0x00008000 ? "Enabled" : "Not Enabled"));
                printf("\t\tWrite Transfer Interrupt is  \t%s\n", (intcsr & 0x00004000 ? "Enabled" : "Not Enabled"));
                printf("\t\tIncoming Mailbox Interrupt is\t%s\n", (intcsr & 0x00001000 ? "Enabled" : "Not Enabled"));
                printf("\t\tOutgoing Mailbox Interrupt is\t%s\n", (intcsr & 0x00000010 ? "Enabled" : "Not Enabled"));
                printf("\t\tMailbox Status is            \t0x%08x\n", mbef);
	
        }
 
}


void evAMCC5933::
Reset()
{
	FIFO_Ptr = 0;
	FIFO_CountLeft = 0;
	Write(MWTC, 0); // Clear fifo transfer count
	Write_RMW(MCSR, 0x0E000000); // reset mailbox, fifo, add-on bus
	Write_RMW_Off(MCSR, 0x00002200); // FIFO will request PCI bus with just one word

}

UINT32 evAMCC5933::
SetReadFIFO(UINT32 *ptr, UINT32 size)
{
	if (ptr != NULL) {
		FIFO_CountLeft = size;
		FIFO_Ptr = (UINT32) ptr;
		Write(MWTC, 0); // Clear fifo transfer count
		Write_RMW_Off(MCSR, 0x400); // disable Read Transfer
		Write_RMW(MCSR, 0x04000000); // reset fifo status
		Write(MWAR, (UINT32) ptr +  (UINT32) PCI2DRAM_BASE_ADRS); // PCI read memory is PCI2DRAM_BASE_ADRS off 
		size = (size * sizeof(UINT32)) &  0x3ffffff;// 0x3ffffff is the max byte count
		Write(MWTC, size);
		Write_RMW(MCSR, 0x400); // enable  Read Transfer
		if (FIFO_PipeFd >= 0) {
			ioctl(FIFO_PipeFd, FIOFLUSH, 0);
			FIFOInterrupt(1);
		}
	} else {
		FIFO_CountLeft = 0;
		FIFO_Ptr = 0;
		Write(MWTC, 0); // Clear fifo transfer count
		Write_RMW(MCSR, 0x04000000); // reset fifo status
	}
	return(FIFO_Ptr);
}


UINT32 evAMCC5933::
WaitOnFIFO(UINT32 tick)
{
	volatile UINT32 count = Read(MWTC);
	struct fd_set readFd;
	int width;
	struct timeval wtime;
	wtime.tv_sec = 0;
	wtime.tv_usec = tick * 2;
	if (FIFO_PipeFd  >= 0) {
		FD_ZERO(&readFd);
		FD_SET(FIFO_PipeFd, &readFd);
	}
	int Waitcnt = 10;
	while((count && Waitcnt)) {
		char line[20];
		if (FIFO_PipeFd  >= 0) {
			width = FIFO_PipeFd + 1;
			int err = select(width, &readFd, NULL, NULL, &wtime);
			FD_ZERO(&readFd);
			count = Read(MWTC);
			if (err == ERROR ) printf("HAD ERROR %d %d %d\n", count, tick, err);
		} else {
			for(volatile int cnt = 0; cnt <100; cnt++);
		}
		count = Read(MWTC);
		Waitcnt--;
	}
	return count;
}

void evAMCC5933::
ResetFIFO()
{
	FIFO_CountLeft = 0;
	FIFO_Ptr = 0;
	FIFOInterrupt(0);
	Write(MWTC, 0); // Clear fifo transfer count
	Write_RMW(MCSR, 0x04000000); // reset fifo status
	if (FIFO_PipeFd >= 0) {
		write(FIFO_PipeFd,"RESET", 5);
		write(FIFO_PipeFd,"RESET", 5);
		ioctl(FIFO_PipeFd, FIOFLUSH, 0);
	}
}

void evAMCC5933::
FIFOInterrupt(int On)
{
	if (On && FIFO_PipeFd >= 0) {
		Write_RMW(INTCSR, 0x40000);
		Write_RMW(INTCSR, 0x44000);
	} else {
		Write_RMW(INTCSR, 0x40000);
		Write_RMW_Off(INTCSR, 0x4000);
	}
}


void evAMCC5933::
MailBoxInterrupt(int On)
{
	if (On) {
		Write_RMW(INTCSR, 0x31F1F);
	} else {
		Write_RMW(INTCSR, 0x30000);
		Write_RMW_Off(INTCSR, 0x1F1F);
	}
}

UINT32 evAMCC5933::
GetFIFOInterrupt()
{
	if (FIFO_PipeFd >= 0) {
		FIFOInterrupt(0);
		write(FIFO_PipeFd, "GOT", 3);
	}
}

UINT32 evAMCC5933::
GetMailBoxInterrupt()
{
	UINT32 return_val = 0;
	volatile UINT32 mbfe = Read(MBEF);
	volatile UINT32 mailbox = 0;
	if (mbfe & 0xF0000000) {
		mailbox = Read(InMailbox[3]);
	} else if (mbfe & 0x0F000000) {
		mailbox = Read(InMailbox[2]);
	} else if (mbfe & 0x00F00000) {
		mailbox = Read(InMailbox[1]);
	} else if (mbfe & 0x000F0000) {
		mailbox = Read(InMailbox[0]);
	}
	return_val =  mbfe;
	return(return_val);
}
