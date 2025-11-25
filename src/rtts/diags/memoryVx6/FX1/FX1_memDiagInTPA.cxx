/*********************************************************************************/
/*                                                                               */
/*  Program:   tpa_server.cfe tpa_server.                                        */
/*  Created:   10-29-93                                                          */
/*  Author:    John Nixon                                                        */
/*  Module:    memDiagInTPA.cxx                                                  */
/*                                                                               */
/*  History:                                                                     */
/*  10-29-93 -JNN- Created to speed up memory testing.                           */
/*  01-11-94 -AL-  Seperated Write and Read routine to speed up testing time     */
/*  01-25-94 -AL-  Created switch (args->addressRegister)                        */
/*  03-23-94 -JNN- Modified to use actual addresses for TPA FORCE.               */
/*  04-01-94 -AL-  Set up separate cpap pipe for D50 and D100                    */
/*  11-13-95 -VAS- Revised 'tr_read_int()' to use dummy error pointer, not NULL	 */
/*  11-16-95 -VAS- Revised to use correct TPA instance for 'tr_read_int()' 	 */
/*  06-17-97  vas  Revised for improved register R/W handling (SPR LTXtr11584)   */
/*  10-19-04  htc  Cloned for VX6/FX1                                            */
/*  10-07-11  armkhach  SPR 138315 Fix simulator case                            */
/*										 */
/*********************************************************************************/


#include "DiagHwAccess.hxx"

#include <diagAFive.hxx>
#include <diagDecrement.hxx>
#include <diagFiveA.hxx>
#include <diagIncrement.hxx>
#include <diagNotPrime13.hxx>
#include <diagPrime13.hxx>
#include <tpa_context.h>
#include <stdio.h>
#include <string.h>
#include <testerbus/manager/TesterBusIf.h>        // for Core::TesterBusIf
#include "cosmlib/numeric/Random.h"

#define SimulateHardwareErrors 1

const int32    AddrMask = 0xFFFFFFFC;
               
               
static int32   fails;                       // Number of errors found by tests
static int32   noEntries;

  static int     simAddr;                   // simulated address register
  static int     simAuto;                   // When true simulate autoincrement
  static boolean allPinWriteSim;            // all pin write when true;
  static int     noWords[1024];             // number of words in memory
  static int*    simMem[1024];              // Simulated memory, only good for diagnostics
  static int     simRegister;               // Simulated register for use with indirect ptrs
  static int     noGenErrors;               // Number of generated errors
  static boolean simulateErrors;

  #define setSimAutoIncrement(a) (simAuto = a)
  #define setSimAddr(a)          (simAddr = a)
  #define wrtSimMem(p, a)        wrtSimMemFn(p, simRegister & ~(a))
  #define rdSimMem(p)            (simRegister = rdSimMemFn(p))

  static void initSimMem(int pin, int noWrds, boolean write, boolean allPinWrite);
  static void wrtSimMemFn(int pin, int a);
  static int  rdSimMemFn(int pin);

// Local Functions

static void            OnePat(                  memDiagArgsTpa* args, MemoryRslts* rslts);
static void       VertSelPatLS(  int32 handle, memDiagArgsTpa* args, MemoryRslts* rslts);
static void            SelPat(                  memDiagArgsTpa* args, MemoryRslts* rslts);
static void       VertIncrPatLS( int32 handle, memDiagArgsTpa* args, MemoryRslts* rslts);
static void             IncrPat(                 memDiagArgsTpa* args, MemoryRslts* rslts);
static void       VertDecrPatLS( int32 handle, memDiagArgsTpa* args, MemoryRslts* rslts);
static void             DecrPat(                 memDiagArgsTpa* args, MemoryRslts* rslts);
static void       IgnVectIncrPat(              memDiagArgsTpa* args, MemoryRslts* rslts);
static void       IgnVectDecrPat(              memDiagArgsTpa* args, MemoryRslts* rslts);
static void             CompPat(                     memDiagArgsTpa* args, MemoryRslts* rslts);
static void       DecompressTest(              memDiagArgsTpa* args, MemoryRslts* rslts); 
static void       decompressWriteMemory(DecompressType* dt,
                                           memDiagArgsTpa* args, MemoryRslts* rslts);
static void       readCmpr(int selCode, memDiagArgsTpa* args, MemoryRslts* rslts);

static int32      multipleFields(memDiagArgsTpa* args);      // returns handle to be used
static void       setFields(int32 handle, int32& noFields, int32& mask, int32& shift);
static unsigned32 getRegPtr(reg_names reg_name, int32 instance, std::string BdName);
static int32*     getRegPtrsim(reg_names reg_name, int32 instance);



// Public function to write to or read memory from tester
// Memory is written or read according to fields in SndMsg.

int32 memDiagInTPA(void* SndMsg, void* RspMsg) {
memDiagArgsTpa* args    = (memDiagArgsTpa*) SndMsg;
MemoryRslts*       rslts   = (MemoryRslts*)       RspMsg;
boolean            allPins = args->bits.write && args->bits.allPin;
int32              handle;
//int32              RdRslt;
int                cnt;
int origEndVectorAddress;

  if(LTXC::Core::TesterBusIf().isSimMode()) {
     
    origEndVectorAddress = args->endVectorAddress;
      
    cnt = args->endVectorAddress - args->firstVectorAddress;
    
//    if (cnt > 5000) args->endVectorAddress = args->firstVectorAddress + 5000;

    initSimMem(args->bits.pin, args->endVectorAddress, args->bits.write,
                                                     args->bits.allPin | args->bits.frmt_0);
    simulateErrors = args->bits.simulateErrors;
  }

  if (allPins) evReg.Write(CBALL, 0, 3);

  noEntries = fails = 0; 

  for (cnt = 0; cnt < args->LoopCount; cnt++) {

    if (ev_tpa_pause_flag) return 0;

    if (args->bits.autoIncrement) {
      
      evReg.Write(args->addressRegister, args->bits.pin,
                                    args->firstVectorAddress | args->addressRegProtectBits);

      setAutoIncInTpa(); 

      if(LTXC::Core::TesterBusIf().isSimMode())
      {
        setSimAddr(args->firstVectorAddress / args->noVectPerWord);
      }
    }

    if(LTXC::Core::TesterBusIf().isSimMode())
    {
      setSimAutoIncrement(args->bits.autoIncrement);
    }

    // Note: If any new cases are added to this list, the size of the message computation
    //       in wrsysmemory.cxx (function rpc) must be verified to still be correct (or it
    //       must be corrected!).

    switch (args->Sel) {
      
      case    1 : OnePat(args, rslts); break;
          
      case    2 : case  3:  case  4:  case  5:  case  6:  case  7:  case  8:  case  9:
      case   10 : case 11:  case 12:  case 13:  case 14:  case 15:  case 16:  case 17:
      case   18 : case 19:  case 20:  case 21:  case 22:  case 23:  case 24:  case 25:
      case   26 : case 27:  case 28:  case 29:  case 30:  case 31:  case 32:
           
                  handle = multipleFields(args); 
                  
                  if (handle) VertSelPatLS(handle, args, rslts);
           
                  else SelPat(args, rslts);
           
                  break;
           
      case   33 : handle = multipleFields(args);
           
                  if (handle) VertIncrPatLS(handle, args, rslts);
                  
                  else IncrPat(args, rslts);
           
                  break;
           
      case   34 : handle = multipleFields(args);
           
                  if (handle) VertDecrPatLS(handle, args, rslts);
                  
                  else DecrPat(args, rslts);
           
                  break;
           
      case   35 : IgnVectIncrPat(args, rslts); break;
           
      case   36 : IgnVectDecrPat(args, rslts); break;
          
      case  100 : case 101: case 102: case 103: case 104: case  105: 

                  DecompressTest(args, rslts); break;

      case 1024 : CompPat(args, rslts); break;        //  using the Pat for the pattern
      }
    }
  
  if(LTXC::Core::TesterBusIf().isSimMode())
  {
    args->endVectorAddress = origEndVectorAddress;
  }

  
  rslts->Tests = (args->endVectorAddress - args->firstVectorAddress) / args->noVectPerWord;

  rslts->Fails = fails; rslts->noEntries = noEntries; 
  
  clrAutoIncInTpa();

  if(LTXC::Core::TesterBusIf().isSimMode())
  {
    setSimAutoIncrement(0);
  }

  if (allPins) evReg.Write(CBALL, 0, 2);

  return rslts->Tests != 0 && fails == 0;
  }


static inline void setErr(MemoryRslts* rslts, int32 v, int32 adr, int32 pin, int32 exp) {
  
  if (noEntries < FailArraySize) {
   
    rslts->desc[noEntries].failValue = v;     rslts->desc[noEntries].failAddr = adr;
    rslts->desc[noEntries].failPin   = pin;   rslts->desc[noEntries].expected = exp;

    noEntries++;
    }

  fails++;
  }


// The ValueFn functions called need a seed value.  The seed value is initialized outside of
// the loop by the caller of ValueFn, but is otherwise not changed by the caller.

typedef int32 (*ValueFn)(int32& seed, int32 unique, memDiagArgsTpa* args, 
                                                     int32 fields, int32 shift, int32 mask);


static inline void writeMemory(int32 handle, memDiagArgsTpa* args, ValueFn valueFn) {
int    pin        = args->bits.pin;
int32* addressRegsim;
int32* dataRegsim;
unsigned32 addressReg;
unsigned32 dataReg;

  if(LTXC::Core::TesterBusIf().isSimMode())
  {
    addressRegsim = getRegPtrsim(args->addressRegister, pin);
    dataRegsim    = getRegPtrsim(args->dataRegister,    pin);
  }
  else
  {
    addressReg = getRegPtr(args->addressRegister, pin, args->BdName);
    dataReg    = getRegPtr(args->dataRegister,    pin, args->BdName);
  }

int32  unique     = args->uniqueValue;
int32  fields;
int32  shift;
int32  mask;
int32  adr;
int    seed = args->firstVectorAddress;
int32  val;

  setFields(handle, fields, mask, shift);

  if (args->bits.autoIncrement) {

    for (adr = seed; adr < args->endVectorAddress; adr += args->noVectPerWord) {

      if (ev_tpa_pause_flag) return;

      val = valueFn(seed, unique, args, fields, shift, mask) & args->mask; 

//      *dataReg = val | args->writeProtectBits; wrtSimMem(pin, args->writeProtectBits);  //old style
      if(!LTXC::Core::TesterBusIf().isSimMode())
      {
        EVr_PT_WRITE (args->dataRegister, pin, dataReg, (unsigned int) (val | args->writeProtectBits));
      }
      else
      {
        *dataRegsim = val | args->writeProtectBits; wrtSimMem(pin, args->writeProtectBits);
      }
    }
  }

  else {

    for (adr = seed; adr < args->endVectorAddress; adr += args->noVectPerWord) {

      if (ev_tpa_pause_flag) return;

//      *addressReg =  adr | args->addressRegProtectBits; setSimAddr(adr/args->noVectPerWord);
      if(!LTXC::Core::TesterBusIf().isSimMode())
      {
        EVr_PT_WRITE (args->addressRegister, pin, addressReg, (unsigned int)(adr | args->addressRegProtectBits));
      }
      else
      {
        *addressRegsim =  adr | args->addressRegProtectBits; setSimAddr(adr/args->noVectPerWord);
      }

      val = valueFn(seed, unique, args, fields, shift, mask) & args->mask; 
      
//      *dataReg = val | args->writeProtectBits; wrtSimMem(pin, args->writeProtectBits);
      if(!LTXC::Core::TesterBusIf().isSimMode())
      {
        EVr_PT_WRITE (args->dataRegister, pin, dataReg, (unsigned int) (val | args->writeProtectBits));
      }
      else
      {
        *dataRegsim = val | args->writeProtectBits; wrtSimMem(pin, args->writeProtectBits);
      }

    }
  }
}



static inline void readMemory(int32 handle, memDiagArgsTpa* args, ValueFn valueFn, 
                                                                       MemoryRslts* rslts) {
int    pin        = args->bits.pin;
int32* addressRegsim;
int32* dataRegsim;
unsigned32 addressReg;
unsigned32 dataReg;

  if(LTXC::Core::TesterBusIf().isSimMode())
  {
    addressRegsim = getRegPtrsim(args->addressRegister, pin);
    dataRegsim    = getRegPtrsim(args->dataRegister,    pin);
  }
  else
  {
    addressReg = getRegPtr(args->addressRegister, pin, args->BdName);
    dataReg    = getRegPtr(args->dataRegister,    pin, args->BdName);
  }

int32  unique     = args->uniqueValue;
int32  fields;
int32  shift;
int32  mask;
int32  adr;
int    seed = args->firstVectorAddress;
unsigned int  val;
int32  expectedVal;

  setFields(handle, fields, mask, shift);

  if (args->bits.autoIncrement) {

    for (adr = seed; adr < args->endVectorAddress; adr += args->noVectPerWord) {
      
      if (ev_tpa_pause_flag) return;

//      rdSimMem(pin); val = *dataReg & args->mask; 
      if(!LTXC::Core::TesterBusIf().isSimMode())
      {
        val = EVr_PT_READ (args->dataRegister, pin, dataReg);
      }
      else
      {
        rdSimMem(pin); val = *dataRegsim & args->mask;
      }

      expectedVal = valueFn(seed, unique, args, fields, shift, mask) & args->mask;

      if (expectedVal != (val & args->mask)) 
        setErr(rslts, val, adr, args->bits.pin, expectedVal);
      }
    }
  
  else {

    for (adr = seed; adr < args->endVectorAddress; adr += args->noVectPerWord) {

      if (ev_tpa_pause_flag) return;

//      *addressReg = adr | args->addressRegProtectBits; setSimAddr(adr/args->noVectPerWord);
      if(!LTXC::Core::TesterBusIf().isSimMode())
      {
        EVr_PT_WRITE (args->addressRegister, pin, addressReg, (unsigned int)(adr | args->addressRegProtectBits));
        val = EVr_PT_READ (args->dataRegister, pin, dataReg);
      }
      else
      {
        *addressRegsim = adr | args->addressRegProtectBits; setSimAddr(adr/args->noVectPerWord);
        rdSimMem(pin); val = *dataRegsim & args->mask;
      }

      expectedVal = valueFn(seed, unique, args, fields, shift, mask) & args->mask;

      if (expectedVal != (val & args->mask)) 
        setErr(rslts, val, adr, args->bits.pin, expectedVal);
      }
    }
  }


// Compute the current value of seed based on the current address

typedef int32 (*SeedFn)(int32 address, memDiagArgsTpa* args, int32 fields);





static inline void readMajorCarryMemory(int32 handle, memDiagArgsTpa* args, 
                                       ValueFn valueFn, SeedFn seedFn, MemoryRslts* rslts) {
int      pin        = args->bits.pin;
int32* addressRegsim;
int32* dataRegsim;
unsigned32 addressReg;
unsigned32 dataReg;

  if(LTXC::Core::TesterBusIf().isSimMode())
  {
    addressRegsim = getRegPtrsim(args->addressRegister, pin);
    dataRegsim    = getRegPtrsim(args->dataRegister,    pin);
  }
  else
  {
    addressReg = getRegPtr(args->addressRegister, pin, args->BdName);
    dataReg    = getRegPtr(args->dataRegister,    pin, args->BdName);
  }

int32    unique     = args->uniqueValue;
int32    fields;
int32    shift;
int32    mask;
unsigned address;
unsigned adr;
unsigned delta = args->majorCarrySpan / 2;
unsigned nextAddr;
unsigned firstAddr;
int      seed;
unsigned int  val;
int32    expectedVal;
int      i;

  setFields(handle, fields, mask, shift);

  if (!delta) delta = 16 * args->noVectPerWord;

  if (args->bits.autoIncrement) {

    for (address = args->firstVectorAddress + delta, nextAddr = 1; 
                                    address <= args->endVectorAddress; address = nextAddr) {
      firstAddr = address - delta;

//      *addressReg = firstAddr | args->addressRegProtectBits;
      if(!LTXC::Core::TesterBusIf().isSimMode())
      {
        EVr_PT_WRITE (args->addressRegister, pin, addressReg, (unsigned int)(firstAddr | args->addressRegProtectBits));
      }
      else
      {
        *addressRegsim = firstAddr | args->addressRegProtectBits; setSimAddr(firstAddr/args->noVectPerWord);
      }

      for (adr = firstAddr; adr <= address + delta && adr < args->endVectorAddress; 
                                                               adr += args->noVectPerWord) {
        if (ev_tpa_pause_flag) return;
  
//        rdSimMem(pin); val = *dataReg & args->mask; 
        if(!LTXC::Core::TesterBusIf().isSimMode())
        {
          val = EVr_PT_READ (args->dataRegister, pin, dataReg);
        }
        else
        {
          rdSimMem(pin);  val = *dataRegsim & args->mask;
        }

        seed        = seedFn(adr, args, fields);

        expectedVal = valueFn(seed, unique, args, fields, shift, mask) & args->mask;
  
        if (expectedVal != (val & args->mask) )
          setErr(rslts, val, adr, args->bits.pin, expectedVal);
        }

      for (i = 0; nextAddr <= address + delta && i < 31; i++) nextAddr <<= 1;
      }
    }
  
  else {

    for (address = args->firstVectorAddress + delta, nextAddr = 1; 
                                    address <= args->endVectorAddress; address = nextAddr) {

      for (adr = address - delta; adr <= address + delta && adr < args->endVectorAddress; 
                                                               adr += args->noVectPerWord) {
        if (ev_tpa_pause_flag) return;
  
//        *addressReg = adr | args->addressRegProtectBits; 
        if(!LTXC::Core::TesterBusIf().isSimMode())
        {
          EVr_PT_WRITE (args->addressRegister, pin, addressReg, (unsigned int)(adr | args->addressRegProtectBits));
        }
        else
        {
          *addressRegsim = adr | args->addressRegProtectBits; setSimAddr(adr/args->noVectPerWord); 
        }

//        rdSimMem(pin); val = *dataReg & args->mask; 
        if(!LTXC::Core::TesterBusIf().isSimMode())
        {
          val = EVr_PT_READ (args->dataRegister, pin, dataReg);
        }
        else
        {
          rdSimMem(pin); val = *dataRegsim & args->mask;
        }
        seed        = seedFn(adr, args, fields);

        expectedVal = valueFn(seed, unique, args, fields, shift, mask) & args->mask;
  
        if (expectedVal != ( val & args->mask)) 
          setErr(rslts, val, adr, args->bits.pin, expectedVal);
        }

      for (i = 0; nextAddr <= address && i < 31; i++) nextAddr <<= 1;
      }
    }
  }



// Write or compare all 32 bits of first element of pattern array in args in/with all memory 
// locations

static int32 WrData;

static inline int32 onePatFn(int32& /*seed*/, int32 /*unique*/, memDiagArgsTpa* /*args*/,
			     int32 /*fields*/, int32 /*shift*/, int32 /*mask*/)
                                                                            {return WrData;}

static int32 onePatSeedFn(int32 address, memDiagArgsTpa* /*args*/, int32 /*fields*/) 
                                                                           {return address;}


static void OnePat(memDiagArgsTpa * args, MemoryRslts* rslts) {

  WrData = args->Pat[0];

  if      (args->bits.write)    writeMemory(0, args, onePatFn);
  else if (args->bits.fullTest) readMemory( 0, args, onePatFn, rslts);
  else                 readMajorCarryMemory(0, args, onePatFn, onePatSeedFn, rslts);
  }


// Write or compare left most bits (number of bits equal to one field width) in first Sel
// entries of pattern array in args to/with fields in each 32 bit word in memory, the fields
// being accessed in left to right order.

static inline int32 vertSelPatLsFn(int32& seed, int32 unique, memDiagArgsTpa* args, 
                                                    int32 fields, int32 shift, int32 mask) {
int32 Wr_Data = 0;
int   fld;

  for (fld = 0; fld < fields; fld++, seed++)
        Wr_Data |= (args->Pat[(seed + unique) % args->Sel] & mask) << (32 - shift*(fld + 1));

  return Wr_Data;
  }

static int32 byFieldsSeedFn(int32 address, memDiagArgsTpa* args, int32 fields) {
  
  address = (address - args->firstVectorAddress) / args->noVectPerWord;

  return address * fields + args->firstVectorAddress;
  }


static void VertSelPatLS(int32 handle, memDiagArgsTpa* args, MemoryRslts* rslts) {

  if      (args->bits.write)    writeMemory(handle, args, vertSelPatLsFn);
  else if (args->bits.fullTest) readMemory( handle, args, vertSelPatLsFn, rslts);
  else                 readMajorCarryMemory(handle, args, vertSelPatLsFn, 
                                                                     byFieldsSeedFn, rslts);
  }


// Write or compare the whole 32 bits in first Sel entries of pattern array in args to/with 
// the 32 bit words in memory.

static inline int32 selPatFn(int32& seed, int32 unique, memDiagArgsTpa* args, 
                     int32, int32, int32) {return args->Pat[(seed++ + unique) % args->Sel];}


static int32 incrByPatSeedFn(int32 address, memDiagArgsTpa* args, int32 /*fields*/) {
  
  return (address - args->firstVectorAddress) / args->noVectPerWord + 
                                                                   args->firstVectorAddress;
  }


static void SelPat(memDiagArgsTpa* args, MemoryRslts* rslts) {

  if      (args->bits.write)    writeMemory(0, args, selPatFn);
  else if (args->bits.fullTest) readMemory( 0, args, selPatFn, rslts);
  else                 readMajorCarryMemory(0, args, selPatFn, incrByPatSeedFn, rslts);
  }


// Write or compare an incrementing value in the fields of the memory in left to right,
// lower address to higher address order.

static inline int32 vertIncrPatLsFn(int32& seed, int32 unique, memDiagArgsTpa* /*args*/, 
                                                    int32 fields, int32 shift, int32 mask) {
int32 Wr_Data = 0;
int   fld;

  for (fld = 0; fld < fields; fld++, seed++)
                            Wr_Data |= ((seed + unique) & mask) << (32 - shift * (fld  + 1));
  return Wr_Data;
  }


static void VertIncrPatLS(int32 handle, memDiagArgsTpa* args, MemoryRslts* rslts) {

  if      (args->bits.write)    writeMemory(handle, args, vertIncrPatLsFn);
  else if (args->bits.fullTest) readMemory( handle, args, vertIncrPatLsFn, rslts);
  else                 readMajorCarryMemory(handle, args, vertIncrPatLsFn, 
                                                                     byFieldsSeedFn, rslts);
  }


//  upper and lower 16 bit incrementing pattern

static inline int32 incrPatFn(int32& seed, int32 unique, memDiagArgsTpa*, 
                                                                      int32, int32, int32) {
int32 v = seed + unique; seed++;

  return (v << 16) | (v & 0x0000FFFFF);
  }


static void IncrPat(memDiagArgsTpa* args, MemoryRslts* rslts) {

  if      (args->bits.write)    writeMemory(0, args, incrPatFn);
  else if (args->bits.fullTest) readMemory( 0, args, incrPatFn, rslts);
  else                 readMajorCarryMemory(0, args, incrPatFn, incrByPatSeedFn, rslts);
  }


static inline int32 vertDecrPatLSFn(int32& seed, int32 unique, memDiagArgsTpa* /*args*/, 
                                                    int32 fields, int32 shift, int32 mask) {
int32 Wr_Data = 0;
int   fld;

  for (fld = 0; fld < fields; fld++, seed++) 
                            Wr_Data |= (~(seed + unique) & mask) << (32 - shift * (fld + 1));
  return Wr_Data;
  }


static void VertDecrPatLS(int32 handle, memDiagArgsTpa* args, MemoryRslts* rslts) {

  if      (args->bits.write)    writeMemory(handle, args, vertDecrPatLSFn);
  else if (args->bits.fullTest) readMemory( handle, args, vertDecrPatLSFn, rslts);
  else                 readMajorCarryMemory(handle, args, vertDecrPatLSFn, 
                                                                     byFieldsSeedFn, rslts);
  }


typedef struct {
reg_names reg;
int32     noFields;
int32     mask;
int32     shift;
} FieldDesc;


// There are two uses for the memory reading and writing.  One of the uses is to load actual
// patterns.  There may be no difference in the Vx6.  Any memory not represented in this 
// table does not have multiple fields in the register.

// Note:  Is it a good idea to perform a field mask with fewer bits than the whole field?

FieldDesc fieldDescDiag[] = {{FIRST_REG},
                             {APGINS,     2, 0xffff, 16},
                             {_APGINS4,   2, 0xffff, 16},
                             {FACPM,      4,   0xff,  8},
                             {TSCLTSA,    4,   0xff,  8},
                             {_TSCLTSA16, 4,   0xff,  8},
                             {CTCCON,     4,   0xff,  8},
                             {DPAIM0,     4,   0x3f,  8},
                             {_DPAIM016,  4,   0x3f,  8},
                             {DPAIM1,     4,   0x3f,  8},
                             {_DPAIM116,  4,   0x3f,  8},
                             {FADPM,      4,   0x3f,  8},
                             {DPREC,      4,   0x3f,  8},
                             {TSDLTSA,    4,   0x1f,  8},
                             {_TSDLTSA16, 4,   0x1f,  8}
};


FieldDesc fieldDescLoad[] = {{FIRST_REG},
                             {APGINS,     2, 0xffff, 16},
                             {_APGINS4,   2, 0xffff, 16},
                             {FACPM,      4,   0xff,  8},
                             {TSCLTSA,    4,   0xff,  8},
                             {_TSCLTSA16, 4,   0xff,  8},
                             {CTCCON,     4,   0xff,  8},
                             {DPAIM0,     4,   0x3f,  8},
                             {_DPAIM016,  4,   0x3f,  8},
                             {DPAIM1,     4,   0x3f,  8},
                             {_DPAIM116,  4,   0x3f,  8},
                             {FADPM,      4,   0x3f,  8},
                             {DPREC,      4,   0x3f,  8},
                             {TSDLTSA,    4,   0x1f,  8},
                             {_TSDLTSA16, 4,   0x1f,  8}
                             };


FieldDesc fieldDescDiagHD[] = {{FIRST_REG},
                             {APGINS,     2, 0xffff, 16},
                             {_APGINS4,   2, 0xffff, 16},
                             {FACPM,      4,   0xc7,  8},
                             {TSCLTSA,    4,   0xff,  8},
                             {_TSCLTSA16, 4,   0xff,  8},
                             {CTCCON,     4,   0xff,  8},
                             {DPAIM0,     4,   0x3f,  8},
                             {_DPAIM016,  4,   0x3f,  8},
                             {DPAIM1,     4,   0x3f,  8},
                             {_DPAIM116,  4,   0x3f,  8},
                             {FADPM,      4,   0x07,  4},
                             {DPREC,      4,   0x3f,  8},
                             {TSDLTSA,    4,   0x1f,  8},
                             {_TSDLTSA16, 4,   0x1f,  8}
};


FieldDesc fieldDescLoadHD[] = {{FIRST_REG},
                             {APGINS,     2, 0xffff, 16},
                             {_APGINS4,   2, 0xffff, 16},
                             {FACPM,      4,   0xc7,  8},
                             {TSCLTSA,    4,   0xff,  8},
                             {_TSCLTSA16, 4,   0xff,  8},
                             {CTCCON,     4,   0xff,  8},
                             {DPAIM0,     4,   0x3f,  8},
                             {_DPAIM016,  4,   0x3f,  8},
                             {DPAIM1,     4,   0x3f,  8},
                             {_DPAIM116,  4,   0x3f,  8},
                             {FADPM,      8,   0x07,  4},
                             {DPREC,      4,   0x3f,  8},
                             {TSDLTSA,    4,   0x1f,  8},
                             {_TSDLTSA16, 4,   0x1f,  8}
                             };


typedef struct {
int16 useMode;
int16 i;
} Handle;

typedef union {
Handle h;
int32  val;
} UHandle;


static int32 multipleFields(memDiagArgsTpa* args) {
FieldDesc* tbl;
UHandle    uHdl;
int16      i;
reg_names  reg = args->dataRegister;

  uHdl.h.useMode = args->bits.useMode;

  switch (args->bits.useMode){
     case memDiagArgsTpa::PatternLoad:   tbl = fieldDescLoad; break;
     case memDiagArgsTpa::PatternLoadHD: tbl = fieldDescLoadHD; break;
     default: tbl = fieldDescDiag; break;
  }

  for (i = 1; i < no_elements(fieldDescDiag); i++) 
                                     if (tbl[i].reg == reg) {uHdl.h.i = i; return uHdl.val;}
  return 0;
  }


static void setFields(int32 handle, int32& noFields, int32& mask, int32& shift) {
UHandle    uHdl;
int16      i;
FieldDesc* tbl;
FieldDesc* f;

  uHdl.val = handle; i = uHdl.h.i;

  switch (uHdl.h.useMode){
     case memDiagArgsTpa::PatternLoad:   tbl = fieldDescLoad; break;
     case memDiagArgsTpa::PatternLoadHD: tbl = fieldDescLoadHD; break;
     default: tbl = fieldDescDiag; break;
  }

  if (0 < i && i < no_elements(fieldDescDiag)) {
    
    f = &tbl[i]; noFields = f->noFields; mask = f->mask; shift = f->shift; return;
    }

  noFields = 0; mask = -1; shift = 0;
  }


static inline int32 decrPatFn(int32& seed, int32 unique, memDiagArgsTpa*, 
                                                                      int32, int32, int32) {
int32 v = seed + unique; seed++;
  
  return (~v << 16) | (~v & 0x0000FFFFF);
  }



//  upper and lower 16 bit decrementing pattern

static void DecrPat(memDiagArgsTpa* args, MemoryRslts* rslts) {

  if      (args->bits.write)    writeMemory(0, args, decrPatFn);
  else if (args->bits.fullTest) readMemory( 0, args, decrPatFn, rslts);
  else                 readMajorCarryMemory(0, args, decrPatFn, incrByPatSeedFn, rslts);
  }


static inline int32 ignVectIncrPatFn(int32& seed, int32 unique, memDiagArgsTpa*, 
                                              int32, int32, int32) {return seed++ + unique;}



static void IgnVectIncrPat(memDiagArgsTpa* args, MemoryRslts* rslts) {

  if      (args->bits.write)    writeMemory(0, args, ignVectIncrPatFn);
  else if (args->bits.fullTest) readMemory( 0, args, ignVectIncrPatFn, rslts);
  else                 readMajorCarryMemory(0, args, ignVectIncrPatFn, 
                                                                    incrByPatSeedFn, rslts);
  }


static inline int32 ignVectDecrPatFn(int32& seed, int32 unique, memDiagArgsTpa*, 
                                           int32, int32, int32) {return ~(seed++ + unique);}



static void IgnVectDecrPat(memDiagArgsTpa* args, MemoryRslts* rslts) {

  if      (args->bits.write)    writeMemory(0, 0, ignVectDecrPatFn);
  else if (args->bits.fullTest) readMemory( 0, 0, ignVectDecrPatFn, rslts);
  else                 readMajorCarryMemory(0, 0, ignVectDecrPatFn, incrByPatSeedFn, rslts);
  }


static inline int32 compPatFn(int32& seed, int32 /*unique*/, memDiagArgsTpa* args, 
                                int32, int32, int32) {return args->Pat[seed++ % args->Sel];}



//  1024x32 pattern buffer write/read

static void CompPat(memDiagArgsTpa* args, MemoryRslts* rslts) {

  if      (args->bits.write)    writeMemory(0, args, compPatFn);
  else if (args->bits.fullTest) readMemory( 0, args, compPatFn, rslts);
  else                 readMajorCarryMemory(0, args, compPatFn, incrByPatSeedFn, rslts);
  }


static unsigned32 getRegPtr(reg_names reg_name, int32 instance, std::string  BdName) {
  unsigned32  addr =0x0;

  if (BdName.compare("HSIO") ==0){
    EVr_PT_CALC_ADDR_HSIO(addr, reg_name, instance);
    return (unsigned32) (addr & AddrMask);
  }

  EVr_PT_CALC_ADDR(addr, reg_name, instance);    

  return (unsigned32) (addr & AddrMask);
}



DecompressType* dt[] = {&diagAFive,      &diagDecrement, &diagFiveA, &diagIncrement,
                        &diagNotPrime13, &diagPrime13
                        };



static void DecompressTest(memDiagArgsTpa* args, MemoryRslts* rslts) {
int            test = args->Sel % 100;
  
  if (args->dataRegister != FADPM) {fails = 1; return;}

  if (args->bits.write) decompressWriteMemory(dt[test], args, rslts);

  else                  dt[test]->readCompare(args, rslts);
  }


static void decompressWriteMemory(DecompressType* dt1,
                                              memDiagArgsTpa* args, MemoryRslts* /*rslts*/) {
DiagDecompress* p;
unsigned        pin;
TPAPinIterator   iter(cxt->init_dcl_pins);
boolean         notReload = dt1->noCompressedBlocks() > 1;
boolean         first;

  evReg.Write(CBALL, 0, 0xa);

  DiagDecompress::clearApgins();

  DiagDecompress::set(args->firstVectorAddress);

  for (pin = iter.Start(); pin != TR_NULL_PIN; pin = iter.Next()) dt1->loadLiteralTable(pin);

  for (p = dt1->startLoop(), first = true; p; p = dt1->nextNode(), first = false) {
    
    if (notReload || first)
      for (pin = iter.Start(); pin != TR_NULL_PIN; pin = iter.Next()) p->load(pin);

    else 
      for (pin = iter.Start(); pin != TR_NULL_PIN; pin = iter.Next()) p->reload(pin);

    DiagDecompress::execute();
    }
  }


void DiagIncrement::readCompare(memDiagArgsTpa* args, MemoryRslts* rslts) {
int handle;

  handle = multipleFields(args); args->Sel = 33;

  if (handle) {
    if (args->bits.fullTest) 
                    readMemory(handle, args, vertIncrPatLsFn,                 rslts);
    else  readMajorCarryMemory(handle, args, vertIncrPatLsFn, byFieldsSeedFn, rslts);
    }

  else {
    if (args->bits.fullTest) readMemory(0, args, incrPatFn,                  rslts);
    else           readMajorCarryMemory(0, args, incrPatFn, incrByPatSeedFn, rslts);
    }
  }


void DiagDecrement::readCompare(memDiagArgsTpa* args, MemoryRslts* rslts) {
int handle;

  handle = multipleFields(args); args->Sel = 33;

  if (handle) {
    if (args->bits.fullTest) 
                    readMemory(handle, args, vertDecrPatLSFn,                 rslts);
    else  readMajorCarryMemory(handle, args, vertDecrPatLSFn, byFieldsSeedFn, rslts);
    }

  else {
    if (args->bits.fullTest) readMemory(0, args, decrPatFn,                  rslts);
    else           readMajorCarryMemory(0, args, decrPatFn, incrByPatSeedFn, rslts);
    }
  }



void DiagAFive::readCompare(memDiagArgsTpa* args, MemoryRslts* rslts) 
                                                                {readCmpr( 2, args, rslts);}


void DiagFiveA::readCompare(memDiagArgsTpa* args, MemoryRslts* rslts) 
                                                                {readCmpr( 2, args, rslts);}


void DiagNotPrime13::readCompare(memDiagArgsTpa* args, MemoryRslts* rslts) 
                                                                {readCmpr(13, args, rslts);}


void DiagPrime13::readCompare(memDiagArgsTpa* args, MemoryRslts* rslts) 
                                                                {readCmpr(13, args, rslts);}


static void readCmpr(int selCode, memDiagArgsTpa* args, MemoryRslts* rslts) {
int handle;

  handle = multipleFields(args); args->Sel = selCode;

  if (handle) {
    if (args->bits.fullTest) 
                    readMemory(handle, args, vertSelPatLsFn,                 rslts);
    else  readMajorCarryMemory(handle, args, vertSelPatLsFn, byFieldsSeedFn, rslts);
    }

  else {
    if (args->bits.fullTest) readMemory(0, args, selPatFn,                  rslts);
    else           readMajorCarryMemory(0, args, selPatFn, incrByPatSeedFn, rslts);
    }
  }



int mumble;


static void initSimMem(int pin, int noWrds, boolean write, boolean allPinWrite) {
//static int initialized = 0;

  if (write) allPinWriteSim = allPinWrite;       if (allPinWriteSim) pin = 0;

  if (pin < 0 || 1024 <= pin) pin = 1023;

  //if (!initialized) {srand48(56543451); initialized = 1;}

  if (noWrds > noWords[pin]) {
    if (simMem[pin]) {delete [] simMem[pin]; simMem[pin] = 0;}

    simMem[pin] = new int[noWrds]; noWords[pin] = simMem[pin] ? noWrds : 0;
    }

  }


static void wrtSimMemFn(int pin, int a) {
int adr = simAddr;

  if (allPinWriteSim) pin = 0;

  if (adr < noWords[pin]) simMem[pin][adr] = a;

  if (simAuto) simAddr++;
  }


static int  rdSimMemFn(int pin) {
int           adr = simAddr;
int           word;
unsigned int rv;

  if (allPinWriteSim) pin = 0;

  if (adr < noWords[pin]) word = simMem[pin][adr];

  if (simAuto) simAddr++;

  if (simulateErrors) {
  
    double result;
    LTXC::Cosmos::drand48_r(&result);

    rv = (unsigned int) (result * 524287);

    if (1313 <= rv && rv <= 1315) {noGenErrors++; word += noGenErrors;}
    }

  return word;
  }

static int32* getRegPtrsim(reg_names reg_name, int32 instance) {
reg_info_t  p    = reg_info[reg_name];
unsigned32  addr = p.reg_base_addr + ((instance & p.addr_mask) << p.addr_shift);

return (&simRegister);
  }
