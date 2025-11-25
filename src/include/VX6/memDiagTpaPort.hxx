/***************************************************************************

	Copyright (C) Trillium A Division of LTX 1988. All rights reserved.

	wrsysmemory.cxx
        
	Created: John Nixon 3/17/94 & rrvt in 2000

	Purpose: Defines the data structure used to communicate between the MemoryDiagInTPA 
                 rtts and the WRMemDiag Test Method and other diagnostics.
                
                 The rtts MemoryDiagInTPA function is not in the Ev_Exec process so the
                 constructor is located in Ev_Exec and there are no other member functions.
	         
                 3/20/00 -- based on rtts compiled version, customized for variable length
                            data transfers.

	History:


***************************************************************************/


#ifndef memDiagTpaPort_hxx
#define memDiagTpaPort_hxx


#include "packet.h"
#include "register_names.h"

    
enum {FailArraySize = 1024};


typedef struct packet_t Packet;




// memDiagArgsTpa is the data structure sent to the tpa to specify what is to be done by 
// the memDiagInTPA function there.  It is used for input as well as output.

// *** NOTE: the Pat field must be last to facilitate shorter arrays for calls that do not
// ***       require the whole pattern array

struct memDiagArgsTpa {

enum UseMode {MemDiag = 0, PatternLoad = 1, MemDiagHD = 2, PatternLoadHD = 3};  // Must be a single bit

int32     Sel;                        // Indicates memory reference type
int32     uniqueValue;                // Value used in computation of value written to each 
                                      // memory location when AllPin is False.
struct {
unsigned int     pin  : 16;           // Pin number to read or write when AllPin false
UseMode useMode       :  2;           // Specifies how tpa code is to be used (and by 
                                      // implication how it is implemented)
unsigned int write         :  1;           // Write when TRUE, else read
unsigned int allPin        :  1;           // Write to all pin memories (BIALL register) if true
unsigned int frmt_0        :  1;           // data register is format 0 when true
unsigned int autoIncrement :  1;           // Use hardware to increment address when true
unsigned int simulateErrors:  1;           // Simulate errors when true
unsigned int fullTest      :  1;           // Major Carry when false, Full when true
}         bits;                       // Collection of single bits.

int32     firstVectorAddress;         // First vector address
int32     endVectorAddress;           // End (last + 1) vector word address
int32     noVectPerWord;              // amount to increment address
int32     majorCarrySpan;             // when Major Carry mode, span of memory centered on 
                                      // integral powers of two to test (plus one)


reg_names addressRegister;            // Register that contains address in memory
int32     addressRegProtectBits;      // Write Protect bit for address register
                                      // memory where write or read will take place.
reg_names dataRegister;               // Register in which data is placed
int32     writeProtectBits;           // Write Protect Bits for register to which data is 
                                      // written
int32     mask;                       // Mask used with data

int32     LoopCount;                  // Number of times the operations are to be done

int32     noDataElements;             // No of pattern elements to transmit from Pat below

std::string     BdName;            //for now it is used to know if this is Hsio board.

int32     Pat[FailArraySize];         // Contains pattern (when not computed)

  memDiagArgsTpa();                // Constructor located in wrsysmemory.cxx
  };


typedef struct {
int32 failValue;                      // Data read from register
int32 expected;                       // Process and masked data used in comparison
int32 failAddr;                       // Address of failure
int32 failPin;                        // Pin number for the read
} FailDesc;



typedef struct {
int32     returned;                   // value returned from memDiagInTPA in tpa_server
int32     Tests;                      // Number of tests performed
int32     Fails;                      // Number of failures detected

int32     noEntries;                  // Number of entries in desc array
FailDesc  desc[FailArraySize];        // The following arrays contain failure data
} MemoryRslts;


// curSizeofMemStruct computes the size of the structure needed in a transfer based on the
// number of elements in the Pattern (i.e. Pat field) array.

#define curSizeofMemStruct(noPatterns) \
                              (sizeof(memDiagArgsTpa) + (noPatterns - FailArraySize) * 4)


#if defined(TPA)

  // memDiagInTPA runs in the tpa_server (either simulated or the real thing).  It is 
  // called from the "handler" function defined in wrsysmemory.cxx.  The handler is called
  // from the "request handler" of the tpa which appears to release the request message
  // when the handler returns.  The handler is responsible for allocating the response
  // message so the memDiagInTPA can deposits its findings directly in the response.

  // NOTE:  memDiagInTPA, the underlying tpa server function does not work correctly for 
  //        Double Vector Mode (for at least the CPM Memory).

  int32 memDiagInTPA(void* SndMsg, void* RspMsg);

#endif



#if defined(PHASE_EXEC_LIB) || defined(PHASE_EXEC_TOOLS)

// Create the class to create a new packet.  Use getMsgPtr to get a pointer to message body
// to use in sending a request to tpa.  Use rpc (Remote Procedure Call) to send message and
// wait for response.  Response is returned as a pointer to the MemoryRslts structure.
// Use releaseRspMsg when the response is no longer needed.  Be aware that the pointer to
// the MemoryRslts structure is no longer usable after releaseRspMsg is called.
//
// The size of the request message is determined by the rpc function using the Sel field of
// memDiagArgsTpa above.  Should any additional values be defined for Sel, the 
// computation must be verified to still be correct (or it must be corrected!).
//
// Note: the message body (mem) for the request is available for the lifetime of an instance 
// of this class (i.e. an object of this class).  This was necessary due to the interleaving
// of copies to this data structure and other remote procedure calls to the tpa.  Thus the
// actual packet for making the transmission is not allocated until the rpc call and the
// data is copied into the packet at that time.  Fortunately in most cases, the data is only
// a few words (i.e. 19 - 51 longs).

// The tpa number does not appear to be needed in the tpa server at this time.  It remains
// defined in this class only for historical reasons.

// One shot calls of rpc at the end of a function do not require a call to releaseRspMsg as 
// the destructor also releases the response message.  Calling releaseRspMsg multiple times
// will do no harm.

// NOTE:  memDiagInTPA, the underlying tpa server function does not work correctly for 
//        Double Vector Mode (for at least the CPM Memory).

class memDiagTpaPort {

memDiagArgsTpa mem;
Packet*           rcvPkt;

public:

  memDiagTpaPort() {rcvPkt = 0;}
 ~memDiagTpaPort();

  // Set memory to value from min address to max address using register, reg.
  // Only five memories are supported at time of writing: DPAIM0, DPAIM1, DPACM, IGINS, 
  // IGDAT.

  void               set(int32 val, reg_names reg, int32 firstWordAddr, int32 endWordAddr);

  memDiagArgsTpa* getArgsPtr() {return &mem;}

  int                rpc(MemoryRslts** rspMsg);

  void               releaseRspMsg();
  };

#endif
#endif

