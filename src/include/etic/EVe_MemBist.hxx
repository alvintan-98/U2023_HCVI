#ifndef EVE_MEMBIST_HXX
#define EVE_MEMBIST_HXX
//
// Copyright (C) Trillium A Division of LTX 1996-97
//               ALL RIGHTS RESERVED
//
// Author: Siva Paramanandam 
// Module: EVe_MemBist.hxx
// Created: February 17, 2004.
// Description:  ETIC to support interim Memory BIST solution for
//               Fusion.
//
// History:

#include <etic/BaseEtic.hxx>
#include <Multisite.hxx>
#include <pattern_exec.hxx>
#include <ArrayId.hxx>
#include <mtplib/mtp_endian.hxx>
#include <byteswap.h>


//Declarations Available to both TPA and TC.

#define EVe_BufferSize 	1024
#define evM_DebugMarker 0xF5
#define evM_SiteMarker 0xA5
#define evM_MAX_SITES 	16
#define evM_MAX_SITES_MASK 0xFFFF
#define evM_NumLogFailPatVecs 8
#define evM_NumLogFailKALVecs 24 

enum evM_EarlyTermInfo {
  BEGIN_TermValues = 0xFFFFFFC0,
  evM_NOTerm,
  evM_MbistDoneTerm,
  evM_BitMapTerm,
  evM_TimeOutTerm,
  END_TermValues
};

union evM_SiteRecord {
   struct {
       BITFIELD4(
         unsigned int SiteMarker   : 8,  //Eight bits to mark this as a SiteRecord
         unsigned int SiteNum      : 4,  //Supports 16 sites (if we ever get there)
         unsigned int NumPins      : 10, //Supports 1024 data pins. (controllers in parallel)
         unsigned int WordsPerPin  : 10  //Suports up to 32K fail bits (1024 words of data, 32bits each)
       )
   } Info;
   unsigned32 Word;

   //Constructor
   evM_SiteRecord();
   evM_SiteRecord(int m);
   //Services
   boolean IsMarker ();
   boolean IsDebugMarker ();
   void Set(int p, int w, int s);
};


struct evM_SlogRec {
  int32 Phase;
  int32 Cycle;
  int32 Bitpos;

   //Constructor
   evM_SlogRec ();
};

class  evM_SlogInfo {
  private:

  VIntPtrArray Arr;
  int32 NumEntries;

  public:
   //Constructor
    evM_SlogInfo ();
    ~evM_SlogInfo ();

   //For Building the Lookup. All of these functions return updated NumEntries
   int32 AddEntry(int32 Cycle, int32 Phase, int32 Bitpos); //Add a record
   int32 GetNumEntries(); //Return number of records 
   int32 Zap(); //Delete all records and return to construction state.
   
   const evM_SlogRec *operator [] (int32 n); //Returns the Nth record by reference for reading only
                                              //Use AddEntry() to modify an SlogRec.
  
};

class EVe_MemBist : public EVe_BaseEtic {
public:
#if !TPA
    EVe_MemBist (//EVO_Thread *thread,
                const EV_Pgid &data_pin,
                const EV_Pgid &fail_pin,
                const EV_Pgid &done_pin,
		int32 entry_pid,
		int32 entry_offs,
		int32 entry_vec,
                int32 num_fail_bits,
                int32 stop_on_count,
		tr_float_t time_out,
		EVe_TestPatternsStruct &exec_info,
		ev_ArrayId *results,
                ev_multi_int32 &results_counts,
                ev_multi_int32 &return_status,
                boolean msb_first,
                boolean debug_enable
                );


#else
    void EntrySetup ();					/* setup before execution */
    void ExitService ();				/* clean back up after execution */
    boolean CheckSites ();
#endif

private:
#if !TPA
//    EVO_Thread			*Thread;		/* Which thread is used */
#else
//    void			*Thread;
#endif
    EV_Pgid			DataPins;		/* Output pin */
    EV_Pgid			FailPins;		/* Bit to identify fail exists on DataPin*/
    EV_Pgid			DonePins;		/* Bit to identify BIST done */
    int32			EntryPID;		/* Pattern Id for passing allocated SeqT loc for re-entry */
    int32			EntryOffs;		/* Offset of pattern for re-entry */
    int32			EntryVec;		/* Vector Offset into pattern for re-entry */
    int32			NumFailBits;		/* Number of Fail cycles to read from logs each pass */
    int32			StopOnCount;		/* Number of Cycles executed before pattern aborts */
    ev_ArrayId       		*Arr;			/* Where to put it back to */
    boolean       		MSBFirst;		/* How to put it back */
    ev_multi_int32		ArrCounts;		/* Counts of data being returned per site.*/
    ev_multi_int32		Status;		        /* Return a EV_MBistResult enum value per site.*/
    EVe_TestPatternsStruct 	ExecObj;		/* Pattern execution information */
    boolean			DebugEnable;		/* Enables passing of Debug packets from TPA*/
    ev_PackedSiteInfo		EnabledSites;		/* For running multiple sites */
    tr_float_t			TimeOut;		/* Timeout after this amount of collection */
    ev_multi_boolean		Results;		/* Pass / Fail per site */
    EVe_TestPatternsResult 	Returns;
    volatile int		WritePtr;		/* Where TPA is writing to */
    volatile int		ReadPtr;		/* Where Ev_exec has read from */
    volatile int		LastWritePtr;		/* Where Ev_exec is done */
    volatile int 		Buff [EVe_BufferSize];	/* rotating buffer */
    volatile boolean		Abort;			/* if Fail Logging limit is reached */
    

    virtual void TriggerAfterHook() const;
    virtual void FormatBreakAfter(char* buf, int buflen) const;
    virtual void DataLog(FILE *, int) const;
    virtual void UpdateTestSummary() const;
    virtual const ev_multi_boolean &i_GetResult () const;
    virtual boolean AllSitesPassed() const;
    virtual ev_RTLS_types EticType() const;

    ETIC_DECLARATIONS(EVe_MemBist);
};

#endif		/* ifndef EVE_MEMBIST_HXX */
