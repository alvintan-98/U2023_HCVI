#include <vxWorks.h>
#include <mv2600.h>
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <dllLib.h>
#include <drv/pci/pciIomapLib.h>
#include <usrLib.h>
#include <ioLib.h>
#include <taskLib.h>
 
#include <wdLib.h>
#include <sysLib.h>

class evAMCC5933
{
	public:
		UINT32 OutMailbox[4];
		UINT32 InMailbox[4];
		UINT32 FIFO;
		UINT32 MWAR;
		UINT32 MWTC;
		UINT32 MRAR;
		UINT32 MRTC;
		UINT32 MBEF;
		UINT32 INTCSR;
		UINT32 MCSR;

		UINT32 FIFO_Ptr;
		UINT32 FIFO_CountLeft;

		evAMCC5933(int bus, int devno);
		~evAMCC5933();

		void Reset();
		UINT32 Read(UINT32 addr);
		void Write(UINT32 addr, UINT32 val);
		void Write_RMW(UINT32 addr, UINT32 val);
		void Write_RMW_Off(UINT32 addr, UINT32 val);
		void Status();
		UINT32 SetReadFIFO(UINT32 *ptr, UINT32 size);
		UINT32 WaitOnFIFO(UINT32 val); // val = ticks to wait if 0, blocks
		void ResetFIFO();
		void MailBoxInterrupt(int On);
		void FIFOInterrupt(int On);
		UINT32 GetMailBoxInterrupt();
		UINT32 GetFIFOInterrupt();
};

#define evCPCI_BUS_NUMBER       1
#define evHUGO_DEVICE_NUMER     0xF

