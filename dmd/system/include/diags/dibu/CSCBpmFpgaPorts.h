/*******************************************************/
/* file: CSCBpmFpgaPorts.h                             */
/* Original Name: Xilinxports.h                        */
/* abstract:  This file contains extern declarations   */
/*            for providing stimulus to the JTAG ports.*/
/*******************************************************/

#ifndef Xilinxports_dot_h
#define Xilinxports_dot_h

/* these constants are used to send the appropriate ports to setPort */
/* they should be enumerated types, but some of the microcontroller  */
/* compilers don't like enumerated types */
#define TCK (short) 0
#define TMS (short) 1
#define TDI (short) 2

//class CSC::Services::BPMSpiInterfaceImp;
/* set the port "p" (TCK, TMS, or TDI) to val (0 or 1) */
extern void setPort(unsigned long module, short p,short val,
                        CSC::Services::BPMSpiInterfaceImp * pDIBUSpi);

/* read the TDO bit and store it in val */
extern unsigned char readTDOBit(unsigned long module,
                        CSC::Services::BPMSpiInterfaceImp * pDIBUSpi);

/* make clock go down->up->down*/
extern void pulseClock(unsigned long module,
                        CSC::Services::BPMSpiInterfaceImp * pDIBUSpi);

/* read the next byte of data from the xsvf file */
extern void readByte(unsigned char *data);

extern void waitTime(unsigned long module, long microsec,
                        CSC::Services::BPMSpiInterfaceImp * pDIBUSpi);

#endif
