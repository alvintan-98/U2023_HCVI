#include <evClk.hxx>
#include <intLib.h>
#include <time.h>
#include <iv.h>
#include "mv2600.h"
#include "dllLib.h"
//#include <drv/pci/pciIomapLib.h>
#include <ravenMpic.h>
#include <stdio.h>

volatile UINT32  evClkTickVal = 0;

void
evClkTick(...)
{
	evClkTickVal+=1;
}

extern "C" { IMPORT void             sysPciRead32 (UINT32, UINT32 *); }
extern "C" { IMPORT void             sysPciWrite32 (UINT32, UINT32); }
 

static UINT32 evFreqReg = 0x007de290;
static UINT32 evAlreadyConnected = 0;

void
evInitClk()
{
	evClkTickVal = 0;
	UINT32 value;
	if (evAlreadyConnected) return;
	sysPciRead32 (MPIC_ADDR (MPIC_TIMER_FREQ_REG), &evFreqReg);
	if (value == 0) {
		sysPciWrite32(MPIC_ADDR (MPIC_TIMER_FREQ_REG), 0x007de290); // 8.25 MHz
	}

	if (intConnect(INUM_TO_IVEC(INT_VEC_IRQ0 + (0x00 + TIMER_INTERRUPT_BASE)), evClkTick, 0) == ERROR) {
		printf("Connect Fail \n");
	}
	if (intEnable((0x00 + TIMER_INTERRUPT_BASE)) == ERROR) {
		printf("Init Fail\n");
	}

        sysPciRead32 (MPIC_ADDR (MPIC_TIMER0_VEC_PRI_REG), &value);
        value = value & 0xfff0ffff;
        value = value | 0x00090000;
        sysPciWrite32 (MPIC_ADDR (MPIC_TIMER0_VEC_PRI_REG), value);
 
        sysPciWrite32 (MPIC_ADDR (MPIC_TIMER0_DEST_REG), 0x00000001);
        sysPciWrite32 (MPIC_ADDR (MPIC_TIMER0_BASE_CT_REG), evFreqReg); // 1 seconds

	evAlreadyConnected = 1;
}


void
evGetClk(UINT32 *sec , UINT32 *nsec)
{
	UINT32 old_sec = evClkTickVal;
	UINT32 value = 0;

	sysPciRead32(MPIC_ADDR (MPIC_TIMER0_CUR_CNT_REG),&value);
	*nsec = ((evFreqReg) - value) * (1000000000/evFreqReg);
	*sec = evClkTickVal;
	if (old_sec != *sec) {
		sysPciRead32(MPIC_ADDR (MPIC_TIMER0_CUR_CNT_REG),&value);
		*nsec = ((evFreqReg)  - value) * (1000000000/evFreqReg);
	}
}

double
evGetClk()
{
	UINT32 value = 0;
	UINT32 old_sec = evClkTickVal;
	sysPciRead32(MPIC_ADDR (MPIC_TIMER0_CUR_CNT_REG),&value);
	double sec = (double) evClkTickVal + (1.0E-9 * ((double) (((evFreqReg) - value) * (1000000000/evFreqReg))));
	if (old_sec != evClkTickVal) {
		sysPciRead32(MPIC_ADDR (MPIC_TIMER0_CUR_CNT_REG),&value);
		sec = (double) evClkTickVal + (1.0E-9 * ((double) (((evFreqReg) - value) * (1000000000/evFreqReg))));
	}
	return(sec);
}
