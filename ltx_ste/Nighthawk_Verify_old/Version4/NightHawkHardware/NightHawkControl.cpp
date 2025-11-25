#include "UnisonDiag.h"

#include <vector>
#include <string>
#include "NightHawkControl.h"
#include "InterfaceSwitcher.h"


#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>
#include <sys/select.h>
#include <sys/mman.h>
#include <sys/ioctl.h>
#include <malloc.h>
#include <unistd.h>
#include <signal.h>
#include <errno.h>
#include <pthread.h>
#include <string.h>
#include <sys/param.h>

/******************************************************
 * New for running with TesterBus
 *****************************************************/
static unsigned myBrick=RF_BRICK_1;

unsigned readRegData(unsigned  long reg, unsigned simData) {

    return (readRegValue(reg));
}

void  writeReg(unsigned long addr, unsigned long data) {

//TIME.StartTimer();
    RFDIAG.WriteNighthawkRegister(RF_BRICK_1, (unsigned)addr, (unsigned)data);
    TIME.Wait(10us);
//printf("    Write Time = %f us\n", TIME.StopTimer().GetScalarValue()/1us);
}

void  readReg(unsigned long addr) {
   // printf("Reading frm regAddr: 0x%02x ",addr);
   // printf("RD=0x%04x\n", 0xffffffff & RFDIAG.ReadRegister(myBrick,addr));
}

unsigned long readRegValue(unsigned long addr) {
 
    unsigned long data= 0xffffffff & RFDIAG.ReadNighthawkRegister(RF_BRICK_1,addr);
	return data;
}

