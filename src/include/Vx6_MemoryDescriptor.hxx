#if !defined(VX6_MEMORY_DESCRIPTOR_HXX)
#define VX6_MEMORY_DESCRIPTOR_HXX

#if defined (TPA)

#if !defined(MEMORY_DESCRIPTOR_HXX)
#include <MemoryDescriptor.hxx>
#endif

/* ***************************************************************************** */

#include <mtplib/mtp_endian.hxx>
#include <byteswap.h>

union EV_RegHolder {
    struct {
	BITFIELD2 (
	reg_names Reg	: 16,
	unsigned32 Pin	: 16
	)
    } HW;
    unsigned int HardWare;
    int Word;

    static void UpdateNumTsintUsed ();
};

/* ***************************************************************************** */

enum EVf_ExitStatus {
    EVf_Done 		= 0xFFFFFFFF,		/* Done with fail collection */
    EVf_Error		= 0xFFFFFFFE,		/* Encountered an error or reset was hit */
    EVf_NextExec	= 0xFFFFFFFD,		/* Need to execute again to get more fails */
    EVf_NextRefCont	= 0xFFFFFFFC,		/* Continuation of Next Reference pin execution */
    EVf_NextRef		= 0xFFFFFFFB,		/* Next Reference Pin failure */
    EVf_FailPinFull	= 0xFFFFFFFA,		/* PEC with MemAlg Pin is full */
    EVf_FailPinCached	= 0xFFFFFFF9,		/* Cached MemAlg Fails so run normal */
    EVf_PecFull		= 0xFFFFFFF8		/* Return so HW MTO mode can run. */
};




const int EV_MAX_APFDAT_WORDS = 128;  // 4K by 32 bits = 128 words
const int EV_MAX_FLMY_FAILS_PER_WORD = 32;  // 32 bits per read of FLMYTCBD


class EV_VX6_PinRec;
class EV_VX6_PECRec;
class EV_VX6_FLMCache;

class EV_VX6_PECRec {
    public:
  	EV_VX6_PECRec (int32 channel, int32 num_words, EV_VX6_FLMCache &cache);
	~EV_VX6_PECRec ();

	EV_VX6_PinRec *AddPin (int32 bit, int32 t_pin, int32 site);
  	void ReadForcedFailCount (int fail_index, int Pin, int32 &fail_count, int32 &fail_code);
  	void ReadForcedFailCountX2 (int fail_index, int Pin, int32 &fail_count, int32 &fail_code);
  	void CachePinFailIndexes (boolean PecInFlmyMode);
  	boolean CacheForcedFailData (int fail_pin);
  	boolean CacheForcedFailDataX2 (int fail_pin);
  	void SetForcedFailPinPec(int fail_pin); 

	boolean GetEnable () const;
  	boolean GetFull ();
  	void AddPin (const EV_VX6_PinRec &);
	int32 GetChan () const;
	int32 NumPins () const;
	EV_VX6_PinRec **GetPinInfo () const;
  	


    private:
	struct {
	    unsigned32 Chan 	: 12;
	    boolean Enabled	: 1;
	    unsigned32 NumPins	: 5;
	    unsigned32 NumFPins	: 5;
	    unsigned32 NumWords : 7;
	    unsigned32 Spare	: 2;
	} xx;
  	struct {
    	    int32 Count;
	    int32 Code;
	} ForcedFailData[1024];
	EV_VX6_FLMCache &Cache;		/* parent */
  	int32 LastFailIndex;		// This PECs Last Fail Index
  	int32 LastUsedIndex;		// This PECs last index used for finding fails
  	boolean HasForcedFailPin;	// Has the forced fail pin on this board
  	unsigned16 FPinBit; 	       	// PEC Pin Bit of Forced Fail Pin
  	int32 FPinLoc;			// PEC Pin Location of Forced Fail Pin
  	int ForcedFailDataCount;	// Number of fails in cache.
  	int ForcedFailDataIndex; 	// Current FailIndexCache index.
  	unsigned32 FLMYTCBD_ADDR;	// Absolute address of register for this PEC.
  	unsigned32 FAILSD8_ADDR1;	// Absolute address of register for this PEC.
  	unsigned32 FAILSD8_ADDR2;	// Absolute address of register for this PEC upper 8 channels.
  	unsigned32 FCNTLD_ADDR;		// Absolute address of register for this PEC.
  	VIntPtrArray PinRecs;		/* In compressed form */
	VIntPtrArray HWPinRecs;		/* Sorted by hardware slot */
	VIntPtrArray FPinRecs;		/* Only the records of failing pins */
  	
	

	EV_VX6_PECRec (const EV_VX6_PECRec &);
	EV_VX6_PECRec &operator = (const EV_VX6_PECRec &);
};
inline int32 EV_VX6_PECRec::GetChan () const			{ return xx.Chan; }
inline int32 EV_VX6_PECRec::NumPins () const			{ return xx.NumPins; }
inline boolean EV_VX6_PECRec::GetEnable () const		{ return xx.Enabled; }
inline EV_VX6_PinRec **EV_VX6_PECRec::GetPinInfo () const	{ return (EV_VX6_PinRec **) PinRecs.GetArray (); };


class EV_VX6_PinRec {
    public:
	EV_VX6_PinRec (int32 bit, int32 t_pin, int32 site, EV_VX6_PECRec &rec);
	~EV_VX6_PinRec ();

	void SetFailPin ();
	void SetEna (boolean ena);
	boolean GetEnable () const;
	int32 GetBit () const;
	int32 GetChan () const;
	int32 GetSite () const;
	EV_VX6_PECRec &GetPEC () const;
	boolean GetFailWordBit (unsigned32 fail_data, int start_bit, int &fail_bit);
  	int32 GetFailIndexX2 (boolean is_start_count, int32 last_index);	// returns the index found where pin had a fail.
	void CachePinFailIndexes (int word_count);
  

    private:
	struct {
	    boolean Enabled	: 1;
	    boolean FailPin	: 1;
	    unsigned32 Site	: 5;
	    unsigned32 Chan	: 12;
	    unsigned32 Bit 	: 13;
	} xx;
	EV_VX6_PECRec &PEC;
	int32 PrevForcedFailIndex;	// Last index found where pin had a fail
  	unsigned32 APFDAT_ADDR;		// Absolute register address for this pin.
	unsigned32 FailCache[EV_MAX_APFDAT_WORDS]; 	// Holds 32 bits of fails for the pin.

	EV_VX6_PinRec (const EV_VX6_PinRec &);
	EV_VX6_PinRec &operator = (const EV_VX6_PinRec &);
};
inline int32 EV_VX6_PinRec::GetBit () const		{ return xx.Bit; }
inline int32 EV_VX6_PinRec::GetChan () const		{ return xx.Chan; }
inline int32 EV_VX6_PinRec::GetSite () const		{ return xx.Site; }
inline boolean EV_VX6_PinRec::GetEnable () const	{ return xx.Enabled; }
inline void EV_VX6_PinRec::SetEna (boolean ena)		{ xx.Enabled = ena; }
inline EV_VX6_PECRec &EV_VX6_PinRec::GetPEC () const	{ return PEC; }
inline void EV_VX6_PinRec::SetFailPin ()		{ xx.FailPin = TRUE; }

class EV_VX6_FLMCache : public EV_BaseTSCache {
    public:
	EV_VX6_FLMCache (int mem_id);
	virtual ~EV_VX6_FLMCache ();

	void GenCache (int32 pins, int num_pins, int fail_pin);
	void Zap ();

 	// void TestPins (int32 pgid);
	EV_VX6_PinRec *AddPin (int32 bit, int32 t_pin, int32 site);

  	boolean GetForcedFailPecFull ();  // returns if the PEC with the forced fail is full
  	boolean CacheForcedFailData ();
	boolean CacheForcedFailDataX2 ();
	boolean CachePinFailIndexes ();
  	boolean SetForcedFailPinPec ();	


    private:
 	int32 FPinNum;		// Forced Fail Pin
  	int32 FPinCount;	// Fail Count on Forced Fail Pin
  	int32 FPinCode;		// Fail Code on Forced Fail Pin
  	unsigned32 LastFailCount;	// lowest fail count of the last fail across PECs
  	unsigned32 StartFailCount;	// Start count of block to check for fails
  	unsigned32 EndFailCount;	// End count of block to check for fails.
 	boolean FailPinPecInFlmy;	// TRUE if PEC is in FLMY mode, FALSE if PEC in LOGD mode.
 	boolean FailPinCountsCached;	// TRUE if Fail Counts have been cached
  	boolean ForceFailCacheFull;     // TRUE if Forced Fails only filled PEC
  	boolean GetMoreFailCache;	// TRUE if need to cache more forced fails.
  	boolean MoreFailsFromRef;	// TRUE if PECs were full and need to get rest of fails
    	int32 MemId;
  	int32 NumWords;
	int32 NumPins;
	int16 NumPECs;
	int16 NumFPECs;
	VIntPtrArray PECRecs;	//	 Keeps the records in order of pins 
  	VIntPtrArray HWPECRecs;	//	 Keeps the records in order of hardware 	
	VIntPtrArray FPECRecs;	//	 Only the records of failing pins
 	VIntPtrArray PinRecs;	


	EV_VX6_FLMCache (const EV_VX6_FLMCache &);
	EV_VX6_FLMCache &operator = (const EV_VX6_FLMCache &);
};

#endif /* #if defined (TPA) */
#endif /* #if !defined(VX6_MEMORY_DESCRIPTOR_HXX) */
