#ifndef EVE_DIGITALSEND_HXX
#define EVE_DIGITALSEND_HXX
/*
   Copyright (C) by LTX 1999 ALL RIGHTS RESERVED
  
   Author: Mark Deome
   Module: EVe_DigitalSend.hxx
   Created: Jan 19, 1999.
   Description:
*/

#include <etic/BaseEtic.hxx>
#include <STSupport.hxx>


class evc_ArrayId;


class EVe_DigitalSend : public EVe_BaseEtic {
public:
    enum EVe_DSStatus {
	NoStatus =	0x0,
 	DataValid = 	0x1,
	MultiValued =	0x2,
	DataIsInt =	0x4,

	LoadNeeded =	0x20,
	ResetCpm =	0x40,

	DataOnly =      0x100,
	RatioEnable =   0x200,
	LoadDpmData = 	0x400
    };
#if !TPA
    EVe_DigitalSend (const evs_digital_send_cache &, int pid, boolean data_only);
#endif
    boolean GetResult () const;
    void SetStatus (int bits);
    void ResetStatus (int bits);

private:
    EVe_DSStatus Stat;
    int NumPoints;
    int CachedPid;
    int NumStrobes;
    int NumCpmLocs;
    volatile int Pid;
    volatile int Vsegid;
    int CpmPid;
    int CpmOffs;
    int WFPid;
    int WFOffs;
    volatile EVs_SendDataCommT Comm;
    evs_digital_send_cache Info;		/* User information in cache struct */
    
    virtual void TriggerAfterHook() const;
#if TPA   
    void ProcessCpmReset ();
    boolean ProcessStrobes ();
    boolean ProcessCpmLocs ();
    boolean ProcessData ();
#endif

    ETIC_DECLARATIONS(EVe_DigitalSend);
};

///////////////////////////////////////////////////////////////////
// Declarations for the PatLdr base class and its derivations
///////////////////////////////////////////////////////////////////

// Create a translation structure for VX500 for DSP Send Data and End bits.
// for VX500 3 vectors are packed into 1 byte.  VX500 only cares
// about the data bit and an end bit so only need 2 bits per vector.
// Since VX500 has a 6 bit length byte, can put 3 vectors in a byte.
// 4 bytes make up a word (32 bits) which is written to the register.
// The register word should end up looking like the following:
// |x|x|E2|D2|E1|D1|E0|D0|x|x|E5|D5|E4|D4|E3|D3|x|x|E8|D8|E7|D7|E6|D6|x|x|E11|D11|E10|D10|E9|D9|

static struct {
    unsigned32 Data1;
    unsigned32 End;
} DSPSendBitLookup[] = {
    {   0x1000000,      0x2000000 },
    {   0x4000000,      0x8000000 },
    {   0x10000000,     0x20000000 },
    {   0x10000,        0x20000 },
    {   0x40000,        0x80000 },
    {   0x100000,       0x200000 },
    {   0x100,          0x200 },
    {   0x400,          0x800 },
    {   0x1000,         0x2000 },
    {   0x1,            0x2 },
    {   0x4,            0x8 },
    {   0x10,           0x20 }
};

////////////////////////////////////////////////////////////////////////////////
// class evS_PatLdr
//
// The abstract base class from which all DSP Send pattern loaders are derived.
//
////////////////////////////////////////////////////////////////////////////////
class evS_PatLdr {
 public:
  virtual ~evS_PatLdr() {}
  virtual void Init (int t_pin, int ptr, EVP_ExecutionMode) = 0;
  virtual void Write (unsigned8 Data) = 0;
  virtual void Finish (int start, int rate) = 0;
};

// Derived class for FX1 and FX-HV.  These are programmed identically
class evS_PatLdr_FX1 : public evS_PatLdr {
 protected:
  union {
    int Word;
    unsigned8 Data[4];
  } xx;

  int Byte;
  int TPin;
  int Ptr;
  int VecCnt;
  EVP_ExecutionMode ExecMode;
  int * SendBit;
public:
  evS_PatLdr_FX1(void);
  ~evS_PatLdr_FX1();
  virtual void Init (int t_pin, int ptr, EVP_ExecutionMode);
  virtual void Write (unsigned8 Data);
  virtual void Finish (int start, int rate);
};

// Derived class for FX2 and FXHS.  Supports 4/8 Patgen mode
class evS_PatLdr_FX2 : public evS_PatLdr {
 protected:
  static int SendBit4[24];
  static int SendBit8[24];
  int SendWord;
  int Byte;
  int TPin;
  int Ptr;
  int VecCnt;
  EVP_ExecutionMode ExecMode;
  boolean Patgen8Mode;
  const int * SendBit;
  int SendBitSize;
  int PtrInc;
  int RateWord(int rate);
  int CountWord(int count);
public:
  evS_PatLdr_FX2(boolean pg8mode);
  ~evS_PatLdr_FX2();
  virtual void Init (int t_pin, int ptr, EVP_ExecutionMode);
  virtual void Write (unsigned8 Data);
  virtual void Finish (int start, int rate);
};


class EVe_DigitalSendData : public EVe_BaseEtic {
public:
    enum EVe_DSStatus {
	NoStatus =	0x0,
 	DataValid = 	0x1,
	MultiValued =	0x2,
	DataIsInt =	0x4,

	LoadNeeded =	0x20,
	ResetCpm =	0x40,

	DataOnly =      0x100,
	RatioEnable =   0x200,
	LoadDpmData =	0x400
    };
#if !TPA
    EVe_DigitalSendData (const evs_digital_send_data &, int );
#endif
    int  GetPid();
    int  GetDpmAddr();
    int  GetDpmLgth();
    void SetStatus (int bits);

private:
    EVe_DSStatus Stat;
    int NumPoints;
    int CachedPid;
    volatile int Pid;
    volatile int Vsegid;
    volatile int DpmAddr;
    volatile int DpmLgth;
    volatile EVs_SendDataCommT Comm;
    evs_digital_send_data Info;		/* User information in data struct */
    volatile int MuxWidth;              /* x1, x2, or x4 mux width.  x1 = no mux */
    void GetMuxPins(int * pins, int t_pin);
    
    virtual void TriggerAfterHook() const;
#if TPA   
    boolean ProcessData ();
#endif

    ETIC_DECLARATIONS(EVe_DigitalSendData);
};

enum  EVe_DSMode {
	DSNoIncr = 0,	// no increment with the data
	DSUserIncr, 	// increment because the user wants to
	DSAutoIncr	// no strobes specified in pattern so apply increment to all (VX3/VX4)
};		 	// or none (VX125/VX250). This enables autoincrement to use the ratio

class EVe_DigitalSendStrobe : public EVe_BaseEtic {
public:
    enum EVe_DSStatus {
	NoStatus =	0x0,
	HoldOnly =      0x100,
	HoldIncr =      0x200
    };
#if !TPA
    EVe_DigitalSendStrobe ( EV_Pgid pgid, unsigned int cpmLoc, int cpmPid, int range, int threadReloadId, int startAddr, EVe_DSMode incrStrobe = DSNoIncr, int vsegid = 0 );
#endif

private:
    EVe_DSStatus Stat;
    int 	PatIndex;
    EV_Pgid	Pins;
    unsigned int CpmLoc;
    int		CpmPid;
    int 	Range;
    int 	ThreadReloadId;
    int		StartAddr;
    EVe_DSMode  Increment;
    volatile int Vsegid;
    
#if !TPA   
#else
#endif

    ETIC_DECLARATIONS(EVe_DigitalSendStrobe);
};

class EVe_DigitalSendClearCPM : public EVe_BaseEtic {
public:

#if !TPA
    EVe_DigitalSendClearCPM ( EV_Pgid pgid, EVP_ExecutionMode execMode, int startAddr, int cpmPid, int range, int threadReloadId, int vsegid = 0 );
#endif

private:
    EV_Pgid	Pins;
    int 	CpmPid;
    int 	StartAddr;
    int		Range;
    EVP_ExecutionMode ExecMode;
    volatile int Vsegid;
    int      	ThreadReloadId;
    
#if !TPA   
#else
#endif

    ETIC_DECLARATIONS(EVe_DigitalSendClearCPM);
};

class EVe_DigitalSendSelect : public EVe_BaseEtic {
public:
#if !TPA
    EVe_DigitalSendSelect ( int pgid, int cpmPid, int cpmOffs, int dpmPid, int vsegid = 0 ); 
#endif

private:
    int  Pins;
    int  CpmPid;
    int  CpmOffs;
    int  DpmPid;
    volatile int Vsegid;
    
#if !TPA   
#else
#endif

    ETIC_DECLARATIONS(EVe_DigitalSendSelect);
};


#if !TPA

boolean digital_send_data (	
	const EV_Pgid &pgid, 		/* Pins to load send pattern to */
	char *segmentName,		/* Name to assign the DPM segment */
	evc_ArrayId &arr,		/* Array with send waveform information in it */
	int word_size,			/* number of bits the serial stream represents */
	evS_DigOrientation direction,	/* Data orientation, MSB first (evS_MSBFirst) or LSB first (evS_LSBFirst) */
	int ratio, 			/* CPM pattern rate to sample rate ratio, one or greater */
	char *waveformCell = NULL );	/* Waveform table & cell string */

void eve_exec_digital_send (evs_digital_send_cache &cache, int pid, boolean data_only);

void eve_exec_digital_data (evs_digital_send_data &data, int &pid, int &dpmAddr, int &dpmLgth, int vsegid = 0 );

void eve_exec_digital_select ( int cpmPid, int cpmOffs, int dpmPid, int vsegid = 0 ) ;

#endif

#endif		/* #ifndef EVE_DIGITALSEND_HXX */
