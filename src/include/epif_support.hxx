#ifndef EPIF_SUPPORT_HXX
#define EPIF_SUPPORT_HXX

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                                                                                                            //
//  The eV_epif_support class is used to provide the register interface to the EPIF.  This is intended to be temporary until  //
//  the register data base (RDBU) can handle EPIF registers.                                                                  //
//                                                                                                                            //
//  IMPORTANT NOTE: The member functions are intended to make access to the peripheral registers of the EPIF as easy as       //
//                  possible.  To do this, there is code to allow 16 bit access to 8 bit (odd) addresses, without getting     //
//                  a bus error.  There is also code to allow 8 bit access to 16 bit addresses, but return the least          //
//                  significant byte.  This works very well for the peripheral registers which use data bits <7:0>, but       //
//                  will access the wrong byte if used to access the even (bits <15:8>) bytes of memory.                      //
//                                                                                                                            //
//  Public member functions                                                                                                   //
//                                                                                                                            //
//    read8                               Reads and returns the 8 bit data from the EPIF for the specified register and       //
//                                        instance.                                                                           //
//                                                                                                                            //
//    write8                              Writes the 8 bit data to the specified register and instance.                       //
//                                                                                                                            //
//    read16                              Reads and returns the 16 bit data from the EPIF for the specified register and      //
//                                        instance.                                                                           //
//                                                                                                                            //
//    write16                             Writes the 16 bit data to the specified register and instance.                      //
//                                                                                                                            //
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef EPIF_PRIMITIVES_HXX
#include <epif_primitives.hxx>
#endif

const int instance_spacing = 0x8000;  // This is the address spacing between multiple instances of a register.

// The following are the names for the EPIF registers.  Many of the registers have multiple instances.  For those registers,
// the address values given are for instance (channel) 0.

// Serial Registers
const unsigned32 SEMR1A  = 0x100001;
const unsigned32 SEMR2A  = 0x100001;
const unsigned32 SESRA   = 0x100003;
const unsigned32 SECSRA  = 0x100003;
const unsigned32 SECRA   = 0x100005;
const unsigned32 SERBA   = 0x100007;
const unsigned32 SETBA   = 0x100007;
const unsigned32 SEIPCR  = 0x100009;
const unsigned32 SEACR   = 0x100009;
const unsigned32 SEISR   = 0x10000B;
const unsigned32 SEIMR   = 0x10000B;
const unsigned32 SECUR   = 0x10000D;
const unsigned32 SECTUR  = 0x10000D;
const unsigned32 SECLR   = 0x10000F;
const unsigned32 SECTLR  = 0x10000F;
const unsigned32 SEMR1B  = 0x100011;
const unsigned32 SEMR2B  = 0x100011;
const unsigned32 SESRB   = 0x100013;
const unsigned32 SECSRB  = 0x100013;
const unsigned32 SECRB   = 0x100015;
const unsigned32 SERBB   = 0x100017;
const unsigned32 SETBB   = 0x100017;
const unsigned32 SEIVR   = 0x100019;
const unsigned32 SEIPRU  = 0x10001B;
const unsigned32 SEOPCR  = 0x10001B;
const unsigned32 SESTCC  = 0x10001D;
const unsigned32 SEOPSR  = 0x10001D;
const unsigned32 SESPCC  = 0x10001F;
const unsigned32 SEOPRR  = 0x10001F;

// GPIB Registers
const unsigned32 GPDIR   = 0x120001;
const unsigned32 GPCDOR  = 0x120001;
const unsigned32 GPISR1  = 0x120003;
const unsigned32 GPIMR1  = 0x120003;
const unsigned32 GPISR2  = 0x120005;
const unsigned32 GPIMR2  = 0x120005;
const unsigned32 GPSPSR  = 0x120007;
const unsigned32 GPSPMR  = 0x120007;
const unsigned32 GPADSR  = 0x120009;
const unsigned32 GPADMR  = 0x120009;
const unsigned32 GPCPTR  = 0x12000B;
const unsigned32 GPAUXMR = 0x12000B;
const unsigned32 GPADR0  = 0x12000D;
const unsigned32 GPADR   = 0x12000D;
const unsigned32 GPADR1  = 0x12000F;
const unsigned32 GPEOSR  = 0x12000F;

// Parallel Interface/Timer Registers
const unsigned32 PTPGCR  = 0x148001;
const unsigned32 PTPSRR  = 0x148003;
const unsigned32 PTPADDR = 0x148005;
const unsigned32 PTPBDDR = 0x148007;
const unsigned32 PTPCDDR = 0x148009;
const unsigned32 PTPIVR  = 0x14800B;
const unsigned32 PTPACR  = 0x14800D;
const unsigned32 PTPBCR  = 0x14800F;
const unsigned32 PTPADR  = 0x148011;
const unsigned32 PTPBDR  = 0x148013;
const unsigned32 PTPAAR  = 0x148015;
const unsigned32 PTPBAR  = 0x148017;
const unsigned32 PTPCDR  = 0x148019;
const unsigned32 PTPSR   = 0x14801B;
const unsigned32 PTTCR   = 0x148021;
const unsigned32 PTTIVR  = 0x148023;
const unsigned32 PTCPRH  = 0x148027;
const unsigned32 PTCPRM  = 0x148029;
const unsigned32 PTCPRL  = 0x14802B;
const unsigned32 PTCNTRH = 0x14802F;
const unsigned32 PTCNTRM = 0x148031;
const unsigned32 PTCNTRL = 0x148033;
const unsigned32 PTTSR   = 0x148035;

// PHIF Registers
const unsigned32 PHISTS  = 0x150000;
const unsigned32 PHIACK  = 0x150000;
const unsigned32 PHIMSK  = 0x150002;
const unsigned32 PHCCON  = 0x150004;
const unsigned32 PHCSTS  = 0x150006;
const unsigned32 PHBOUT  = 0x150008;
const unsigned32 PHCOUT  = 0x15000A;
const unsigned32 PHMOUT  = 0x15000C;
const unsigned32 PHMIN   = 0x15000E;
const unsigned32 PHIVR   = 0x150010;

// Interrupt Registers
const unsigned32 INSACK  = 0x160000;
const unsigned32 INPEND  = 0x168000;
const unsigned32 INVTVI  = 0x168004;
const unsigned32 INVIE   = 0x168010;
const unsigned32 INVIVR  = 0x168012;

// High Resolution Timer Registers
const unsigned32 HTCON   = 0x170000;
const unsigned32 HTPTU   = 0x170002;
const unsigned32 HTPTM   = 0x170004;
const unsigned32 HTPTL   = 0x170006;
const unsigned32 HTSSTP  = 0x170008;
const unsigned32 HTLTU   = 0x17000A;
const unsigned32 HTLTM   = 0x17000C;
const unsigned32 HTLTL   = 0x17000E;

// EEPROM Registers
const unsigned32 EEWEN   = 0x181001;
const unsigned32 EEBID3  = 0x180001;
const unsigned32 EEBID2  = 0x180003;
const unsigned32 EEBID1  = 0x180005;
const unsigned32 EEBID0  = 0x180007;


class eV_epif_support
  { // eV_epif_support
    public:
      inline                   eV_epif_support  (void) {};  // constructor
      inline                   ~eV_epif_support (void) {};  // destructor
      
			       
      inline static unsigned16 read16  (unsigned32 name, int instance)
                                       {return (eV_epif::read16 ((name + (instance * instance_spacing)) & 0xFFFFFFFE));}
      inline static void       write16 (unsigned32 name, int instance, unsigned16 value)
                                       {eV_epif::write16 (((name + (instance * instance_spacing)) & 0xFFFFFFFE), value);}
  };// eV_epif_support

#endif
