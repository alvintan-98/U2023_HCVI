/*******************************************************/
/* file: Xilinxports.cpp                               */
/* abstract:  This file contains the routines to       */
/*            output values on the JTAG ports, to read */
/*            the TDO bit, and to read a byte of data  */
/*            from the prom                            */
/*                                                     */
/*******************************************************/
#include "Xilinxports.h"
/*#include "prgispx.h"*/

#include <stdio.h>
#include "Util.h"

//amargary (3 June 2008)
//CSCDPIN96CardImp causes many unnecessary dependencies on 
//DMD software, while DPIN96 registers "read" and "write" functions
//are enough
//#include "DPIN96CardImp.h"

#include "DPIN96RegRW.h"

#include "Util.h"
#include "CDPIN96RegDef.h"
#include "UtilImpl.h"
#include "testerbus/hwaccess/RegisterBus.h"

using namespace std;
using namespace csc;
using namespace LTXC;

//#define A_BI_JTAG_CSR 0x01E0 mk
extern FILE *in;

typedef union	        rBiJtagCSR {
// unsigned long	        value;
  csc::UINT32             value;
//32_to_64 porting
// unsigned long in struct BitString changed to csc::UINT32
 struct BitString {
     csc::UINT32	csr_tms:1;
     csc::UINT32	csr_tck:1;
     csc::UINT32	csr_tdi:1;
     csc::UINT32	dummy_03:1;
     csc::UINT32	csr_en_out:1;
     csc::UINT32	dummy_05:1;
     csc::UINT32	dummy_06:1;
     csc::UINT32	csr_en_drive:1;
     csc::UINT32	csr_tdo:1;
     csc::UINT32	dummy_09:1;
     csc::UINT32	dummy_10:1;
     csc::UINT32	dummy_11:1;
     csc::UINT32	dummy_12:1;
     csc::UINT32	dummy_13:1;
     csc::UINT32	dummy_14:1;
     csc::UINT32	dummy_15:1;
     csc::UINT32	dummy_16:1;
     csc::UINT32	dummy_17:1;
     csc::UINT32	dummy_18:1;
     csc::UINT32	dummy_19:1;
     csc::UINT32	dummy_20:1;
     csc::UINT32	dummy_21:1;
     csc::UINT32	dummy_22:1;
     csc::UINT32	dummy_23:1;
     csc::UINT32	dummy_24:1;
     csc::UINT32	dummy_25:1;
     csc::UINT32	dummy_26:1;
     csc::UINT32	dummy_27:1;
     csc::UINT32	dummy_28:1;
     csc::UINT32	dummy_29:1;
     csc::UINT32	dummy_30:1;
     csc::UINT32	dummy_31:1;
 }bits;
} tBiJtagCSR;

static tBiJtagCSR	        Jtag_CSR;

/*BYTE *xsvf_data=0;*/

//CSCDPIN96CardImp *pDPIN96;
/* if in debugging mode, then just set the variables */
void setPort(short p,short val, Core::RegisterBus & dmdBus)
{

    if (p==TMS) {
        Jtag_CSR.bits.csr_tms = (unsigned char) val;
    }

    if (p==TDI) {
        Jtag_CSR.bits.csr_tdi = (unsigned char) val;
    }

    if (p==TCK) {
        Jtag_CSR.bits.csr_tck = (unsigned char) val;
	writeDPIN96Reg(dmdBus, 0, A_BI_JTAG_CSR, Jtag_CSR.value);
    }

}


/* toggle tck LH */
void pulseClock(Core::RegisterBus & dmdBus)
{
    setPort(TCK, 0, dmdBus);  /* set the TCK port to low  */
    setPort(TCK, 1, dmdBus);  /* set the TCK port to high */

}


/* read in a byte of data from the prom */
void readByte(unsigned char *data)
{
    /* pretend reading using a file */
    fscanf(in,"%c",data);
    /**data=*xsvf_data++;*/
}

/* read the TDO bit from port */
unsigned char readTDOBit(Core::RegisterBus & dmdBus)
{
    csc::UINT32 data;
    readDPIN96Reg( dmdBus, 0, A_BI_JTAG_CSR, data);
    if(data & 0x100){
	return((unsigned char) 1);
    }
    return( (unsigned char) 0 );

}


/* Wait at least the specified number of microsec.                           */
/* Use a timer if possible; otherwise estimate the number of instructions    */
/* necessary to be run based on the microcontroller speed.  For this example */
/* we pulse the TCK port a number of times based on the processor speed.     */
void waitTime(long microsec, Core::RegisterBus & dmdBus)
{

#   if 0 // Original code
    static long tckCyclesPerMicrosec    = 1;
    long        tckCycles   		= microsec * tckCyclesPerMicrosec;
    long        i;

    /* For systems with TCK rates >= 1 MHz;  This implementation is fine. */
    for ( i = 0; i < tckCycles; ++i ) {
        pulseClock();
    }
#   endif

    //////////////////////////////////////////////////////////////////
    //  The minimum clock resolution is 10 usec. 
    //////////////////////////////////////////////////////////////////
     setPort(TCK, 0, dmdBus);
    if (microsec < 10) microsec = 10;
    CSCUtilImpl::DMD_wait(1.0e-6 * microsec);

}
