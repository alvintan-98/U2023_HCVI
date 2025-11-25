#ifndef GLBIF_SUPPORT_HXX
#define GLBIF_SUPPORT_HXX

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                                                                                                            //
//  The eV_glbif_support class is used to provide the register interface to the GLBIF.  This is intended to be temporary until  //
//  the register data base (RDBU) can handle GLBIF registers.                                                                  //
//                                                                                                                            //
//  IMPORTANT NOTE: The member functions are intended to make access to the peripheral registers of the GLBIF as easy as       //
//                  possible.  To do this, there is code to allow 16 bit access to 8 bit (odd) addresses, without getting     //
//                  a bus error.  There is also code to allow 8 bit access to 16 bit addresses, but return the least          //
//                  significant byte.  This works very well for the peripheral registers which use data bits <7:0>, but       //
//                  will access the wrong byte if used to access the even (bits <15:8>) bytes of memory.                      //
//                                                                                                                            //
//  Public member functions                                                                                                   //
//                                                                                                                            //
//    read8                               Reads and returns the 8 bit data from the GLBIF for the specified register and       //
//                                        instance.                                                                           //
//                                                                                                                            //
//    write8                              Writes the 8 bit data to the specified register and instance.                       //
//                                                                                                                            //
//    read16                              Reads and returns the 16 bit data from the GLBIF for the specified register and      //
//                                        instance.                                                                           //
//                                                                                                                            //
//    write16                             Writes the 16 bit data to the specified register and instance.                      //
//                                                                                                                            //
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef GLBIF_PRIMITIVES_HXX
#include <glbif_primitives.hxx>
#endif

const int instance_spacing = 0x8000;  // This is the address spacing between multiple instances of a register.


// The following are the names for the GLBIF registers.  Many of the registers have multiple instances.  For those registers,
// the address values given are for instance (channel) 0.

// GLBIF vme address 0xC0C00000 - 0xC1FFFFFF
// The following are the names for the GLBIF registers.  The addresses shown
// are offsets from the GLBIF base vme address of 0xC0DE0000.  These addresses
// are on 16-bit boundries.  This means that read/writes using the given
// addresses should be done on a 16-bit basis.  If you use 8-bit read/write
// operations you must increase these addresses by one.
// Note: The following GPIB registers are the from the UPD7210 register set.

const unsigned32 GLBIF_Base_Address = 0xC0DE0000;
const unsigned32 GLBIF_Max_Address  = 0xC0DFFFFF;

const unsigned32 GPIB0_Base = 0x6000;  // Base Address of GPIB Port 0
const unsigned32 GPIB1_Base = 0x8000;  // Base Address of GPIB Port 0
const unsigned32 GPIB2_Base = 0xA000;  // Base Address of GPIB Port 0

//The following are for 9914 mode registers
// addressing 8 bit words only
const unsigned32 GP9914ISR0   = 0x0001;
const unsigned32 GP9914IMR0   = 0x0001;
const unsigned32 GP9914ISR1   = 0x0003;
const unsigned32 GP9914IMR1   = 0x0003;
const unsigned32 GP9914ADSR   = 0x0005;
const unsigned32 GP9914ACCR   = 0x0005;
const unsigned32 GP9914BSR    = 0x0007;
const unsigned32 GP9914AUXCR  = 0x0007;
const unsigned32 GP9914ISR2   = 0x0009;
const unsigned32 GP9914ADR    = 0x0009;
const unsigned32 GP9914SPMR   = 0x000B;
const unsigned32 GP9914SPSR   = 0x000B;
const unsigned32 GP9914CPTR   = 0x000D;
const unsigned32 GP9914PPR    = 0x000D;
const unsigned32 GP9914DIR    = 0x000F;
const unsigned32 GP9914CDOR   = 0x000F;

//The following are the hidden registers
//These valuse are actually written to the 9914GPACCR register.
const unsigned8 ICR9914      = 0x20;
const unsigned8 ACCRA9914    = 0x80;
const unsigned8 ACCRB9914    = 0xA0;
const unsigned8 ACCRE9914    = 0xC0;
const unsigned8 ACCRF9914    = 0xD0;
const unsigned8 ACCRI9914    = 0xE0;



// 24-bit counter/timer
const unsigned32 GNULL  = 0;
const unsigned32 G24TCR = 0xE004;  // 24bit timer control register
const unsigned32 G24PL  = 0xE000;  // 24bit counter preload - low
const unsigned32 G24PH  = 0xE002;  // 24bit counter preload - high

// 48-bit counter/timer
const unsigned32 G48TCR   = 0xE00E;  // 48bit timer control register
const unsigned32 G48PL    = 0xE008;  // 48 bit counter preload - high
const unsigned32 G48PM    = 0xE00A;  // 48 bit counter preload - mid
const unsigned32 G48PH    = 0xE00C;  // 48 bit counter preload - low


// PHIF
const unsigned32 PH0STS = 0x1018;  // PHIF Port 0 status Rd only
const unsigned32 PH0MOD = 0x1016;  // PHIF Port 0 mode
const unsigned32 PH0BIN = 0x1010;  // PHIF Port 0 bin register
const unsigned32 PH0CAT = 0x1012;  // PHIF Port 0 category register
const unsigned32 PH0CAP = 0x1014;  // PHIF Port 0 timing capacitor control
const unsigned32 PH0INT = 0x1020;  // PHIF Port 0 Interrupt Control

const unsigned32 PH1STS = 0x2018;  // PHIF Port 1 status Rd only
const unsigned32 PH1MOD = 0x2016;  // PHIF Port 1 mode
const unsigned32 PH1BIN = 0x2010;  // PHIF Port 1 bin register
const unsigned32 PH1CAT = 0x2012;  // PHIF Port 1 category register
const unsigned32 PH1CAP = 0x2014;  // PHIF Port 1 timing capacitor control
const unsigned32 PH1INT = 0x2020;  // PHIF port 2 Interrupt Control


const unsigned32 PH0TEST = 0x1000;  // PHIF Port 0 test register
  /*
const unsigned32 PH0LSB  = 0x1002;  // PHIF Port 0 LSB
const unsigned32 PH0CAPS = 0x1004;  // PHIF Port 0 CPASEL
const unsigned32 PH0TAEE = 0x1006;  // PHIF Port 0 test head A EEPROM bus
const unsigned32 PH0TASB = 0x1008;  // PHIF Port 0 test head A serial bus
const unsigned32 PH0EXTR = 0x100A;  // PHIF Port 0 extended mode readback
*/
const unsigned32 PH1TEST = 0x2000;  // PHIF Port 1 test register
/*
const unsigned32 PH1LSB  = 0x2002;  // PHIF Port 1 LSB
const unsigned32 PH1CAPS = 0x2004;  // PHIF Port 1 CPASEL
const unsigned32 PH1TAEE = 0x2006;  // PHIF Port 1 test head B EEPROM bus
const unsigned32 PH1TASB = 0x2008;  // PHIF Port 1 test head B serial bus
const unsigned32 PH1EXTR = 0x200A;  // PHIF Port 1 extended mode readback
*/

// GLBIF 
const unsigned32 GLBIFID = 0xE02E;  // GLBIF Board ID ( 0x6DB6)

// Interrupt Masking Registers
const unsigned32 IMSKT   = 0x4000;  // Socket Adapter Switch Interrupt mask
const unsigned32 IMSKG   = 0x4012;  // GPIB Interupt Mask
//const unsigned32 IMSKC   = 0x4014;  // GPIB Counter INTR Mask
const unsigned32 IMAKP   = 0x4016;  // PHIF INTR Mask
const unsigned32 IMTMR   = 0x4014;  // Timer Interrupt mask
const unsigned32 IMSKE   = 0x4018;  // EBUS Cable fault mask
const unsigned32 IMSKL   = 0x401A;  // LBUS INTR & NMSKINT Mask
const unsigned32 IMPWR   = 0x401C;  // Test Head Power interupt mask
const unsigned32 IMDMA   = 0x402A;  // DMA interupt mask
const unsigned32 IMCLR   = 0x4002;  // Cooler interrupt mask
const unsigned32 ITEST   = 0x402E;  // Interrupt Test Register

const unsigned32 TMVEC   = 0x4026;  // TM Vector Polarity/Mask
const unsigned32 VMERQ   = 0x4022;  // VME Bus request level select
const unsigned32 GLUET   = 0x4004;  // Glue test
const unsigned32 EEBUS   = 0x400C;  // Local EEPROM bus control
const unsigned32 EEDEN   = 0x402C;  // Local EEPROM EN/Data

const unsigned32 INTCL   = 0x4044;  // Per Head Data Port Interrupt Control
const unsigned32 IRQEN   = 0x4030;  // IRQ 4 enable 
const unsigned32 INTST   = 0x1022;  // Hd1 Parallel port status register




class eV_glbif_support
{ // eV_glbif_support
   public:
      inline                   eV_glbif_support  (void) {};  // constructor
      inline                   ~eV_glbif_support (void) {};  // destructor
        
      inline static unsigned8  read8   (unsigned32 name)
      {return (eV_glbif::read8( name ) );}
      
      inline static void       write8  (unsigned32 name, unsigned8 value)
      {eV_glbif::write8( name, value );}
      
      inline static unsigned16 read16  (unsigned32 name )
      {return (eV_glbif::read16( name ));}
         
      inline static void       write16 (unsigned32 name, unsigned16 value)
      {eV_glbif::write16( name, value );}
      
};// eV_glbif_support


#endif
