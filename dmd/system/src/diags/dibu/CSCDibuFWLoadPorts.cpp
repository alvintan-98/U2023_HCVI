/*******************************************************/
/* file: Xilinxports.cpp                               */
/* abstract:  This file contains the routines to       */
/*            output values on the JTAG ports, to read */
/*            the TDO bit, and to read a byte of data  */
/*            from the prom                            */
/*                                                     */
/*******************************************************/
/*#include "prgispx.h"*/

#include <stdio.h>
#include "Util.h"
#include "DIBUCardImp.h"
#include "Util.h"
#include "DIBURegDef.h"
#include "UtilImpl.h"

#include "CSCDibuFWLoadLenval.h"
#include "CSCDibuFWLoadMicro.h"
#include "CSCDibuFWLoadPorts.h"

extern int	        fpga_chip;

using namespace std;
using namespace csc;
using namespace CSC;
using namespace CSC::Services;
using namespace CSC::Services::Dibu;

//#define A_BI_JTAG_CSR 0x01E0 mk
extern FILE *in;

typedef union	        rBiJtagCSR {
// unsigned long	        value;
  csc::UINT32             value;
//32_to_64 porting
// unsigned long in struct BitString changed to csc::UINT32
 struct BitString {
     csc::UINT32	csr_tck:1;
     csc::UINT32	csr_tms:1;
     csc::UINT32	csr_tdi:1;
     csc::UINT32	csr_tdo:1;
     csc::UINT32	csr_en_out:1;
     csc::UINT32	csr_en_drive:1;
     csc::UINT32	dummy_06:1;
     csc::UINT32	dummy_07:1;
     csc::UINT32	dummy_08:1;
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
void setPort(short p,short val, DIBUCardImp * pDIBU)
{

    if (p==TMS) {
        Jtag_CSR.bits.csr_tms = (unsigned char) val;
    }

    if (p==TDI) {
        Jtag_CSR.bits.csr_tdi = (unsigned char) val;
    }

    if (p==TCK) {
        Jtag_CSR.bits.csr_tck = (unsigned char) val;
        if (fpga_chip == DEVICE_TYPE_IC) {
	   pDIBU->writeReg(DibuIcJtagCsrAdrs, Jtag_CSR.value);
	}
	else {
	   pDIBU->writeReg(DibuBiJtagCsrAdrs, Jtag_CSR.value);
	}
    }

}


/* toggle tck LH */
void pulseClock(DIBUCardImp * pDIBU)
{
    setPort(TCK, 0, pDIBU);  /* set the TCK port to low  */
    setPort(TCK, 1, pDIBU);  /* set the TCK port to high */

}


/* read in a byte of data from the prom */
void readByte(unsigned char *data)
{
    /* pretend reading using a file */
    fscanf(in,"%c",data);
    /**data=*xsvf_data++;*/
}

/* read the TDO bit from port */
unsigned char readTDOBit(DIBUCardImp * pDIBU)
{
    csc::UINT32 data;

    if (fpga_chip == DEVICE_TYPE_IC) {
       pDIBU->readReg(DibuIcJtagCsrAdrs, data);
    }
    else {
       pDIBU->readReg(DibuBiJtagCsrAdrs, data);
    }
    if(data & 0x08){
	return((unsigned char) 1);
    }
    return( (unsigned char) 0 );

}


/* Wait at least the specified number of microsec.                           */
/* Use a timer if possible; otherwise estimate the number of instructions    */
/* necessary to be run based on the microcontroller speed.  For this example */
/* we pulse the TCK port a number of times based on the processor speed.     */
void waitTime(long microsec, DIBUCardImp * pDIBU)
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
     setPort(TCK, 0, pDIBU);
    if (microsec < 10) microsec = 10;
    CSCUtilImpl::DMD_wait(1.0e-6 * microsec);

}
