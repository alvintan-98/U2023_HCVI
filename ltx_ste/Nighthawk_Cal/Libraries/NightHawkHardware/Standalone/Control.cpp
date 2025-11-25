 

#include <vector>
#include <string>
#include "Control.h"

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
#include "rts_timer.h"

/******************************************************
 * New for running with TesterBus
 *****************************************************/ 
void  writeReg(unsigned long addr, unsigned long data) {
    RFDIAG.WriteNighthawkRegister(RF_BRICK_1, (unsigned)addr, (unsigned)data);
    TIME.Wait(10us);
}
void  readReg(unsigned long addr){

	unsigned long data= 0xffffffff & RFDIAG.ReadNighthawkRegister(RF_BRICK_1,addr);
    printf("Reading frm regAddr: 0x%02x ",addr);
    printf("RD=0x%04x\n", (0xffff & data));
}

