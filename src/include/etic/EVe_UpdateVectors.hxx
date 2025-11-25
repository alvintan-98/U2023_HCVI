#ifndef EVE_UPDATEVECTORS_HXX
#define EVE_UPDATEVECTORS_HXX
//
// Copyright (C) Trillium A Division of LTX 2000-04
//               ALL RIGHTS RESERVED
//
// Author: Siva Paramanandam 
// Module: EVe_UpdateVectors.hxx
// Created: February 17, 2004.
// Description:  ETIC to support Updating of a small number of 
//               vectors during run time.  WARNING: The updates
//	         made by this etic are 'transient'.  Calls to this 
//               should be followed immediately by a call to an
//               etic that intends to run the pattern and use it.
//               After that, the modified data may be there or it
//               may not. Plan accordingly when you call this etic 
//               again to update the same pattern.   
//                
// History:

#include <etic/BaseEtic.hxx>
#include <Multisite.hxx>
#include <ArrayId.hxx>
#include <Multi_Str.hxx>
#include <pattern_exec.hxx>
#include <mtplib/mtp_endian.hxx>

#define ev_UpdVec_TPASend 0x70
#define ev_UpdVec_TCSend 0x05

#define EVe_BufferSize 	1024
union ev_UpdVec_SiteRecord {
   struct {
       BITFIELD3(
         unsigned int Marker       : 7,  //Seven bits to mark this as a SiteRecord
         unsigned int SiteNum      : 9,  //Supports 256 sites (if we ever get there)
         unsigned int NumWords     : 16  //Suports up to 65K words of DataToProg
       )
   } Info;
   unsigned32 Word;

   //Constructor
   ev_UpdVec_SiteRecord(); 
   ev_UpdVec_SiteRecord(int m);
   //Services
   boolean IsTCSendMarker ();
   boolean IsTPASendMarker ();
   void Set(int s, int w);
};

class EVe_UpdateVectors : public EVe_BaseEtic {
public:
#if !TPA
    //Constructor 
    EVe_UpdateVectors( const EV_Pgid &load_pins,
                ev_multi_int32 start_addr,
                ev_multi_int32 load_addr,
                ev_multi_int32 num_vecs,
                VInt2dArray *data,
		EVe_TestPatternsStruct &exec_info,
		ev_multi_int32 *num_vecs_updated,
                boolean is_cpm_pat,
		boolean verbose,
		boolean is_apg_pat = false); 
#else
    void EntrySetup ();					/* setup before execution */
    void ExitService ();				/* clean back up after execution */

    boolean UpdateCPM_SingleVM();			/* These four routines are called */
    boolean UpdateCPM_DualVM();			        /* by Execute() as needed */
    boolean UpdateDPM_SingleVM();		
    boolean UpdateDPM_DualVM();	
    
    int32* GetDataToLoad (int32 site, int32 &NumWords); /* Communicates with TC to get LTSA Data */
    boolean CheckSites ();
#endif

private:
#if !TPA
    VInt2dArray    	        *DataToLoad;		/* Passes pointer to TriggerAfter(). Need to xfer data thru FIFO*/
#else
    void    	                *DataToLoad;		/* Data is allocated in TC. Can't really use in TPA*/
#endif
    EV_Pgid			LoadPins;		/* Pins to update */
    ev_multi_int32		StartAddr;		/* starting addr for pattern to update */
    ev_multi_int32		LoadAddr;		/* Location to begin vector updates. Adjusted for DVM */
    ev_multi_int32		NumVecs;	 	/* Number of vectors to modify. Adjusted for DVM */
    int32 		        NumPins;	 	/* Number of vectors to modify. Adjusted for DVM */
    ev_PackedSiteInfo		EnabledSites;		/* For running multiple sites */
    ev_multi_boolean		Results;		/* Pass / Fail per site */
    ev_multi_int32		*NumVecsUpdated;	/* used for error checking */
    boolean			IsX2Mode;	 	/* Are we in DVM mode? */ 
    boolean			IsCPMPatt;	 	/* Are we in DPM or CPM?  */ 
    EVe_TestPatternsStruct 	ExecObj;		/* Pattern execution information */
    boolean			Verbose;	 	/* Do we print Debug Messages? */ 
    volatile int		WritePtr;		/* Where TPA is writing to */
    volatile int		ReadPtr;		/* Where evtc has read from */
    volatile int		LastWritePtr;		/* Where TPA is done */
    volatile int 		Buff [EVe_BufferSize];	/* rotating buffer */
    volatile boolean		Abort;			/* if An error has occured  */
    volatile boolean            IsApgPattern;           /* The the pattern being modified has apg instructions */
    

    virtual void TriggerAfterHook() const;
// SKPY, Disable breakpoint and datalog.  Not appropriate. Need to remove.
//    virtual void FormatBreakAfter(char* buf, int buflen) const;
//    virtual void DataLog(FILE *, int) const;
    virtual const ev_multi_boolean &i_GetResult () const;
    virtual boolean AllSitesPassed() const;
    virtual ev_RTLS_types EticType() const;

    ETIC_DECLARATIONS(EVe_UpdateVectors);
};

#if !TPA

//Multi-site prototype
ev_multi_boolean  ev_update_vectors(
	int32 thread_index, 
	ev_multi_str data_to_load, 
        const EV_Plid &start_label, 
	const EV_Pgid &pins_to_update, 
	ev_multi_int32 &num_vectors_updated, 
        boolean verbose = FALSE,
        char FillAlias = '\0',
	ev_multi_int32 offset = 0
);

//Single-Site prototype
boolean  ev_update_vectors(
	int32 thread_index , 
	EV_String data_to_load,
	const EV_Plid &start_label,
	const EV_Pgid &pins_to_update,
	int32 &num_vectors_updated,
        boolean verbose = FALSE,
        char FillAlias = '\0',
	int32 offset = 0
);

//Support existing code
boolean  ev_update_vectors(
	int32 thread_index , 
        int32 row_in_thread,
	EV_String start_label,
	EV_String data_to_load,
	const evc_Pgid &pins_to_update,
	int32 &num_vectors_updated,
        boolean verbose = FALSE,
        char FillAlias = '\0',
	int32 offset = 0
);
				
#endif		/* #if !TPA */

#endif		/* ifndef EVE_UPDATEVECTORS_HXX */
