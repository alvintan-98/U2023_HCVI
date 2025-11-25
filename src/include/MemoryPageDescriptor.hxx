#if !defined(MEMORY_PAGE_DESCRIPTOR_HXX)
#define MEMORY_PAGE_DESCRIPTOR_HXX

//
// Copyright (C) Trillium A Division of LTX 1996-97
//               ALL RIGHTS RESERVED
//
// Author:       Jim Panopulos
// Module:       MemoryPageDescriptor.hxx
// Created:      Dec 02, 2005
// Description:  
//
// History:

#include <dev/VirtArray.h>
#include <tr_typedefs.h>

const unsigned32 EVFM_LOG_DATA_FLG = 0x80000000;  	// Flag to show data is log data
const unsigned32 EVFM_PAG_SELECTION_FLG = 0x40000000;   // Flag to show data is page selection
const unsigned32 EVFM_RC_MEMALG_FLG     = 0x80000000;   // Flag to show RegCap data is MEMALG
const unsigned32 EVFM_RC_FLOG_FLG       = 0x00000000;   // Flag to show RegCap data is FLOG

/* ***************************************************************************** */
/* The EV_BaseTSCache class is just used to allow containment and deletion from
   where the object is stored. The tester specific version will be defined elsewhere and
   the creation of the objects and stuffing into the tp_rec_t class will be done
   there. If the parent class gets destructed, it will delete the contents using
   the virtual descructor. */

class EV_BaseTSCache {
    public:
	EV_BaseTSCache (int id = 0);				/* Allowed only as a placeholder */
	virtual ~EV_BaseTSCache ();
	int GetId () const;
    private:
	int Id;			/* Used by derived class to check for typing */

	EV_BaseTSCache (const EV_BaseTSCache &);		/* Disable this method */
	EV_BaseTSCache &operator = (const EV_BaseTSCache &);	/* Disable this method */
};

class EV_BaseTSCachePtr {
    public:
	EV_BaseTSCachePtr ();
	EV_BaseTSCachePtr (const EV_BaseTSCachePtr &);
	~EV_BaseTSCachePtr ();

	EV_BaseTSCachePtr &operator = (const EV_BaseTSCachePtr &);
	boolean DeletePtr ();
    private:
	EV_BaseTSCache *Ptr;
};

class EV_BaseTSArray {
    public:
	EV_BaseTSArray (int resize = 1);
	EV_BaseTSArray (const EV_BaseTSArray &);		/* disables the copy, don't use */
	~EV_BaseTSArray ();

	EV_BaseTSArray &operator = (const EV_BaseTSArray &);	/* disables the copy, don't use */
	EV_BaseTSCache &operator [] (int index);
	const EV_BaseTSCache &operator [] (int index) const;

	EV_BaseTSCache **GetArray ();
    private:
	VIntPtrArray Storage;
};


/* MemoryPageDescriptor is an object that describes how MTO will setup the 
   page definitions for a specific memory descriptor.
   This will hold how a page is defined and what page selections are needed
   to test the memory defined in the MemoryDescriptor.
*/
class EV_MemoryPageDescriptor : public EV_BaseTSCache {
public:	
    EV_MemoryPageDescriptor ();  
    EV_MemoryPageDescriptor (int mem_id, int tot_x, int tot_y, int tot_z, boolean is_dvm);
    virtual ~EV_MemoryPageDescriptor ();
    EV_MemoryPageDescriptor &operator =  (const EV_MemoryPageDescriptor &other);

    



private:
    void CreatePageDefinition ();  // Create page definition and page selection arrays.
    
    int MemId;		// MemoryDescriptor ID.
    boolean IsDVM;	// TRUE if this is for DVM use.
    unsigned32 TotX;	// Total number of X bus
    unsigned32 TotY;	// Total number of Y bus
    unsigned32 TotZ;	// Total number of Z bus    
    unsigned32 PageX; 	// X defined in page.
    unsigned32 PageY;	// Y defined in page.
    unsigned32 NumPageXBits;  // number of X bits in the page.
    unsigned32 NumPageYBits;  // number of Y bits in the page.
    VIntArray XPageAddrArray;   // XPage address indexed by 12bit log address.
    VIntArray YPageAddrArray;   // YPage address indexed by 12bit log address.
    VIntArray XPageDataArray;	  // XPage address indexed by 4bit data
    VIntArray YPageDataArray;   // YPage address indexed by 4bit data.
    VIntArray XSelArray;	// Page selection of X indexed by page selection of xyz.
    VIntArray YSelArray;	// Page selection of Y indexed by page selection of xyz.
    VIntArray ZSelArray;	// Page selection of Z indexed by page selection of xyz.
    unsigned32 TotalPageSelections;	// Total number of page selections needed.

};


/************************************************************************************/
/***  RegCap Burst Read Data Structures  ********************************************/  
/************************************************************************************/
#define EV_PEC_LOOKUPS_ID        (0x00010000)
#define EV_REGCAP_INFO_ID        (0x00020000)
#define EV_REGCAPTOPEC_LOOKUP_ID (0x00030000)
#define EV_RC_STATEMACHINE_1_ID  (0)
#define EV_RC_STATEMACHINE_8_ID  (1)
#define EV_RC_STATEMACHINE_16_ID (2)
#define EV_RC_STATEMACHINE_24_ID (3)
#define EV_RC_STATEMACHINE_32_ID (4)

class EV_PECLookups
{
 private:
  void Clear(void);
  EV_PECLookups (const EV_PECLookups &);
  EV_PECLookups &operator = (const EV_PECLookups &);
 public:
  unsigned32 ID;
  unsigned32 PecSite[32];
  unsigned32 PecPin[32];

  void ReInit(void)    { Clear(); };
  EV_PECLookups(void)  { Clear(); };
  ~EV_PECLookups()     {          };
};

class EV_RegCapInfo
{
 private:
  void Clear(void);
  EV_RegCapInfo (const EV_RegCapInfo &);
  EV_RegCapInfo &operator = (const EV_RegCapInfo &);
 public:
  unsigned32 ID;
  unsigned32 PECmsk;
  unsigned32 CapCont;
  unsigned32 BufSz[32];
  unsigned32 SmID[32];

  EV_RegCapInfo(void)  { Clear(); };
  ~EV_RegCapInfo()     {          };
  void ReInit(void)    { Clear(); };
};

class EV_RegCapToPECLookup
{
 private:
  void Clear(void);
  EV_RegCapToPECLookup (const EV_RegCapToPECLookup &);
  EV_RegCapToPECLookup &operator = (const EV_RegCapToPECLookup &);
 public:
  unsigned32 ID;
  unsigned32 Lookup[32];

  EV_RegCapToPECLookup(void)  { Clear(); };
  ~EV_RegCapToPECLookup()     {          };
  void ReInit(void)           { Clear(); };
};


/************************************************************************************/
/************************************************************************************/
/************************************************************************************/
/************************************************************************************/
/*********************** TPA CODE ***************************************************/
/************************************************************************************/
/************************************************************************************/

#if defined (PHASE_TPA)

#include <tpa_test_context.h>
#include <tester_config.h>



enum EVfm_ExitStatus {
    EVfm_Done 		= 0xFFFFFFFF,		/* Done with fail collection */
    EVfm_Error		= 0xFFFFFFFE,		/* Encountered an error or reset was hit */
    EVfm_ExecuteAgain   = 0xFFFFFFFD		/* Execute Setup */
};


class EV_MTO_PinRec;
class EV_MTO_PECRec;
class EV_MTO_FLMCache;

class EV_MTO_FLMCache : public EV_BaseTSCache {
public:
    EV_MTO_FLMCache (int mem_id);
    virtual ~EV_MTO_FLMCache ();

    void Zap ();

    void GenCache (int32 pins, int num_pins);
 
    EV_MTO_PinRec *AddPin (int32 bit, int32 t_pin, int32 site);

    
    // SetupFirstExectuion is called to setup the logs to HW MTO mode.
    // It returns TRUE if setup was successful.


private:
    int32 MemId;
    int32 NumWords;		// num words to transfer at a time to evtc.
    int32 NumPins;
    int16 NumPECs;
    int16 NumFPECs;
    EV_MemoryPageDescriptor *PageDesc;  // MemoryPageDescriptor for this Flmy.
    unsigned32 FailChannels;	// Holds which channels of PECs failed.
    boolean UsedFailChan[PINS_PER_PATI]; // TRUE if this channel already logged.
    unsigned32 PatgenChan;	// which patgen channel is logging fails 0-3 are valid.
    unsigned32 CurrentPageSelection; // Keeps track of what selection index FLMY is on
    VIntPtrArray PECRecs;	//	 Keeps the records in order of pins 
    VIntPtrArray HWPECRecs;	//	 Keeps the records in order of hardware 	
    VIntPtrArray FPECRecs;	//	 Only the records of failing pins
    VIntPtrArray PinRecs;	

    EV_MTO_FLMCache (const EV_MTO_FLMCache &);
    EV_MTO_FLMCache &operator = (const EV_MTO_FLMCache &);


};



class EV_MTO_PECRec {
public:
    EV_MTO_PECRec (int32 channel, int32 num_words, EV_MTO_FLMCache &cache);
    ~EV_MTO_PECRec ();

    EV_MTO_PinRec *AddPin (int32 bit, int32 t_pin, int32 site);

    boolean GetEnable () const;
    void AddPin (const EV_MTO_PinRec &);
    int32 GetChan () const;
    int32 NumPins () const;
    EV_MTO_PinRec **GetPinInfo () const;
  	
private:
    struct {
	unsigned32 Chan 	: 12;
	unsigned int Enabled	: 1;
	unsigned32 NumPins	: 5;
	unsigned32 NumFPins	: 5;
	unsigned32 NumWords : 7;
	unsigned32 Spare	: 2;
    } xx;
    EV_MTO_FLMCache &Cache;		/* parent */
    VIntPtrArray PinRecs;		/* In compressed form */
    VIntPtrArray HWPinRecs;		/* Sorted by hardware slot */
    VIntPtrArray FPinRecs;		/* Only the records of failing pins */
  	
	

    EV_MTO_PECRec (const EV_MTO_PECRec &);
    EV_MTO_PECRec &operator = (const EV_MTO_PECRec &);
};

inline boolean EV_MTO_PECRec::GetEnable () const		{ return xx.Enabled; }
inline int32 EV_MTO_PECRec::GetChan () const			{ return xx.Chan; }
inline int32 EV_MTO_PECRec::NumPins () const			{ return xx.NumPins; }
inline EV_MTO_PinRec **EV_MTO_PECRec::GetPinInfo () const	{ return (EV_MTO_PinRec **) PinRecs.GetArray (); };


class EV_MTO_PinRec {
public:
    EV_MTO_PinRec (int32 bit, int32 t_pin, int32 site, int32 num_words, EV_MTO_PECRec &rec);
    ~EV_MTO_PinRec ();

    void SetFailPin ();
    void SetEna (boolean ena);
    boolean GetEnable () const;
    int32 GetBit () const;
    int32 GetChan () const;
    int32 GetSite () const;
    EV_MTO_PECRec &GetPEC () const;

  
private:
    struct {
	unsigned int Enabled	: 1;
	unsigned int FailPin	: 1;
	unsigned32 Site	: 5;
	unsigned32 Chan	: 12;
	unsigned32 Bit 	: 13;
    } xx;
    int32 NumWords;	// num words to transfer at a time to evtc.
    EV_MTO_PECRec &PEC;

    EV_MTO_PinRec (const EV_MTO_PinRec &);
    EV_MTO_PinRec &operator = (const EV_MTO_PinRec &);
};

inline void EV_MTO_PinRec::SetFailPin ()		{ xx.FailPin = TRUE; }
inline void EV_MTO_PinRec::SetEna (boolean ena)		{ xx.Enabled = ena; }
inline boolean EV_MTO_PinRec::GetEnable () const	{ return xx.Enabled; }
inline int32 EV_MTO_PinRec::GetBit () const		{ return xx.Bit; }
inline int32 EV_MTO_PinRec::GetChan () const		{ return xx.Chan; }
inline int32 EV_MTO_PinRec::GetSite () const		{ return xx.Site; }
inline EV_MTO_PECRec &EV_MTO_PinRec::GetPEC () const	{ return PEC; }

/******************************************************************************************************
 ******************************************************************************************************
 *****************************************************************************************************/



class EV_REGCAP_PinRec;
class EV_REGCAP_PECRec;
class EV_REGCAP_FLMCache;

class EV_REGCAP_FLMCache : public EV_BaseTSCache {
 public:
  EV_REGCAP_FLMCache (int mem_id);
  virtual ~EV_REGCAP_FLMCache ();

  void Zap ();

  void GenCache (int32 pins, int num_pins);
 
  EV_REGCAP_PinRec *AddPin (int32 bit, int32 t_pin, int32 site);

    
  // SetupFirstExectuion is called to setup the logs to HW REGCAP mode.
  // It returns TRUE if setup was successful.

 private:
  int32 MemId;
  const int32 NumWords;		// num words to transfer at a time to evtc.
  int32 NumPins;
  int16 NumPECs;
  int16 NumFPECs;
  unsigned32 FailChannels;	// Holds which channels of PECs failed.
  boolean UsedFailChan[PINS_PER_PATI]; // TRUE if this channel already logged.
  unsigned32 PatgenChan;	// which patgen channel is logging fails 0-3 are valid.
  VIntPtrArray PECRecs;		//	 Keeps the records in order of pins 
  VIntPtrArray HWPECRecs;	//	 Keeps the records in order of hardware 	
  VIntPtrArray FPECRecs;	//	 Only the records of failing pins
  VIntPtrArray PinRecs;	

  EV_REGCAP_FLMCache (const EV_REGCAP_FLMCache &);
  EV_REGCAP_FLMCache &operator = (const EV_REGCAP_FLMCache &);


};

typedef struct
{
  unsigned32 sca_num;
  unsigned32 fail_data;
} EV_DTable;

typedef struct
{
  unsigned32 rc_mask;  // Regcap data mask
  unsigned32 hw_pin;   // HW channel 0..15 within a PEC
} EV_REGCAP_Lookup;

class EV_REGCAP_PECRec {
public:


    EV_REGCAP_PECRec (int32 channel, int32 num_words, EV_REGCAP_FLMCache &cache);
    ~EV_REGCAP_PECRec ();

    EV_REGCAP_PinRec *AddPin (int32 bit, int32 t_pin, int32 site);

    boolean GetEnable () const;
    void AddPin (const EV_REGCAP_PinRec &);
    int32 GetChan () const;
    int32 NumPins () const;
    unsigned32 StateMachineID (void) const;
    EV_REGCAP_PinRec **GetPinInfo () const;
  	
private:
    struct {
	unsigned32 Chan     : 12;
	unsigned int Enabled	: 1;
	unsigned32 NumPins  : 6;
	unsigned32 NumFPins : 6;
	unsigned32 NumWords : 7;
    } xx;
    unsigned32 HWPecNum;
    EV_REGCAP_FLMCache &Cache;	  /* parent */
    VIntPtrArray PinRecs;	 /* In compressed form */
    VIntPtrArray HWPinRecs;	 /* Sorted by hardware slot */
    VIntPtrArray FPinRecs;	 /* Only the records of failing pins */
    unsigned32            * RegCaPMemPtr;
    int (*SmPtr)(unsigned32 * mem, EV_DTable * dtable, unsigned32 & memalgID, unsigned32 rcMemSz);
    unsigned32 SmID;
    EV_REGCAP_Lookup  * RCLookup;  /* Map hw channels to regcap error data */
    unsigned32         NumRCChan;  /* Number of hw channels contributing to regcap error data */
    unsigned32         MemAlg;     /* Most recently recorded MemAlg */
    unsigned32         StartVector;
    boolean            IsFx2;      /* A flag indicating whether this Pec is an FX2 or FXHS */

    EV_REGCAP_PECRec (const EV_REGCAP_PECRec &);
    EV_REGCAP_PECRec &operator = (const EV_REGCAP_PECRec &);
};

inline boolean EV_REGCAP_PECRec::GetEnable () const		{ return xx.Enabled; }
inline int32 EV_REGCAP_PECRec::GetChan () const			{ return xx.Chan;    }
inline int32 EV_REGCAP_PECRec::NumPins () const			{ return xx.NumPins; }
inline unsigned32 EV_REGCAP_PECRec::StateMachineID() const      { return SmID;       }
inline EV_REGCAP_PinRec **EV_REGCAP_PECRec::GetPinInfo () const	{ return (EV_REGCAP_PinRec **) PinRecs.GetArray (); };


class EV_REGCAP_PinRec {
public:
    EV_REGCAP_PinRec (int32 bit, int32 t_pin, int32 site, int32 num_words, EV_REGCAP_PECRec &rec);
    ~EV_REGCAP_PinRec ();

    void SetFailPin ();
    void SetEna (boolean ena);
    boolean GetEnable () const;
    int32 GetBit () const;
    int32 GetChan () const;
    int32 GetSite () const;
    EV_REGCAP_PECRec &GetPEC () const;
    void SetRCIdx(int idx);
    int  GetRCIdx(void);

  
private:
    struct {
	unsigned int Enabled	: 1;
	unsigned int FailPin	: 1;
	unsigned32 Site	: 5;
	unsigned32 Chan	: 12;
	unsigned32 Bit 	: 13;
    } xx;
    int32 NumWords;	// num words to transfer at a time to evtc.
    EV_REGCAP_PECRec &PEC;
    int32 RegCapChIdx;  // the regcap channel #

    EV_REGCAP_PinRec (const EV_REGCAP_PinRec &);
    EV_REGCAP_PinRec &operator = (const EV_REGCAP_PinRec &);
};

inline void EV_REGCAP_PinRec::SetFailPin ()		{ xx.FailPin = TRUE; }
inline void EV_REGCAP_PinRec::SetEna (boolean ena)		{ xx.Enabled = ena; }
inline boolean EV_REGCAP_PinRec::GetEnable () const	{ return xx.Enabled; }
inline int32 EV_REGCAP_PinRec::GetBit () const		{ return xx.Bit; }
inline int32 EV_REGCAP_PinRec::GetChan () const		{ return xx.Chan; }
inline int32 EV_REGCAP_PinRec::GetSite () const		{ return xx.Site; }
inline EV_REGCAP_PECRec &EV_REGCAP_PinRec::GetPEC () const	{ return PEC; }
inline void EV_REGCAP_PinRec::SetRCIdx(int idx)         { RegCapChIdx = idx;  };
inline int  EV_REGCAP_PinRec::GetRCIdx(void)            { return RegCapChIdx; };

#endif // #if defined (PHASE_TPA)
#endif /* #if !defined(MEMORY_PAGE_DESCRIPTOR_HXX) */
 
