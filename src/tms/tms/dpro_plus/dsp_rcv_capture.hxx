/*
**  dsp_rcv_capture.hxx
**
**  Copyright 6/2001   LTX Corp
**
**  Created by Bryon Daly
**
*/


#ifndef DSPRCVCAPTURE_HXX
#define DSPRCVCAPTURE_HXX

#include    <stdio.h>
#include    "include/ltx_std.h"
#include    <tms/dsp_supp_compiler.h>
#include    <tms/dpro_typedefs.h>
#include    <tms/dpro_compiler.h>


// Note: add 1 to these to get A1 and B1, the "alt" banks
#define DPRO_ADRC_A             0  // address controller A  (A0)
#define DPRO_ADRC_B             2  // address controller B  (B0)

#define DPRO_UNALLOCATED_SET    0
#define DPRO_SET_A_LOW          1
#define DPRO_SET_A_HIGH         2
#define DPRO_SET_B_LOW          4
#define DPRO_SET_B_HIGH         8

#define DPRO_LOW_SET_RANGE      0   // 0-63 range (or equivalent for higher dpro banks)
#define DPRO_HIGH_SET_RANGE     1   // 64-127 range (or equivalent for higher dpro banks)

#define DPRO_DATAC_LOW          0
#define DPRO_DATAC_HIGH         1

/*
** A capture mem can be shared by 2 serial captures, so in that case the second capture
** is placed starting at the memory's halfway point. 
*/
#define DPRO_LOWER_HALF_CMEM    0  // use start of capture memory (0-64K)
#define DPRO_UPPER_HALF_CMEM    1  // use upper half of capture memory (64K-128K)


// this is from CPMEXT.MemorySize(), but I need a const for declarations below
#define CPM_MEM_SIZE 0x4000

// use these to select whether to do a full CPM clear in resetPrepState()/resetCPM()
#define FULL_RESET   TRUE
#define FAST_RESET   FALSE


//#define DEBUG_PREP_MSG

#ifdef DEBUG_PREP_MSG
#define DBG_PREP(x)  x
#else  /* DEBUG_PREP_MSG */
#define DBG_PREP(x)  /* (x) */
#endif /* DEBUG_PREP_MSG */


//#define DEBUG_CAPT_MSG

#ifdef DEBUG_CAPT_MSG
#define DBG_CAPT(x)  x
#else  /* DEBUG_CAPT_MSG */
#define DBG_CAPT(x)  /* (x) */
#endif /* DEBUG_CAPT_MSG */


/*
** Structures
*/
/*
** At a given CPM address (which we use as a key to which captures to execute),
** there can be several captures associated with it, from multisite on the same
** capture to a different capture altogether on a different dpro channel.  (In
** either case I'll refer to these individual captures as capture sites.)
** So for a given prepared setup, we make a linked list of all the unique key
** addresses, and for each key address, we make a linked list of pointers to all
** the capture structs associated with that key.
** When the pattern runs and that address is hit, we get an interrupt with that
** value.   The interrupt handler searches the key list for the matching key
** value and then for every capture on the capture site list, it downloads the
** corresponding hardware capture memories into those captures.
** For more speed at capture time, each key in CPM_KEY_LIST should be unique
** so that the handler can search for just the first instance of it to get all the
** associated captures.
*/

// contains a pointed to a capture struct and a link to the next capture site 
// associated with the same key
typedef struct capture_site_struct
    {
    PtrCaptObj pCapture;
    capture_site_struct *pNextCapSite;
    } CAPTURE_SITE;


// contains the address key to match on and a ptr list to the corresponding capture objs
typedef struct cpm_key_struct
    {
    LWORD Key;  // CPM address/key for the following captures

    DspRcvLocType KeyType;

    LWORD numCapSites;
    CAPTURE_SITE *CapSiteHead;  // list of capture sites to do at this key

    cpm_key_struct *pNextCapKey;
    } CPM_KEY;


// chain of key structs - one for every different bank switch and end location address
// that we are currently prepared for
typedef struct cpm_key_list_struct
    {
    LWORD numKeys;
    CPM_KEY *KeyHead;
    } CPM_KEY_LIST;


typedef struct prepared_state_struct
    {
    boolean PrepareDone;     // user has successfully executed a prepare statement
    boolean NeedRePrepare;   // marks prepare needs to be redone at DSP_Rcv_run_seq_thread time 

    PtrDproPG pChanAPG;
    PtrDproPG pChanBPG;

    ThreadPinGroupCapt *PrepareCapList;

    WORD allocated_chans;  // which channels (A and/or B) are currently allocated

    WORD numLowASites;     // number of pg sites using 0-63 set on chan A
    WORD LowASites[2];     // pg site number (up to 2 for serial) alloc'd for this capture

    WORD numHighASites;    // number of pg sites using 64-127 set on chan A
    WORD HighASites[2];    // pg site number (up to 2 for serial) alloc'd for this capture

    WORD numLowBSites;     // number of pg sites using 0-63 set on chan B
    WORD LowBSites[2];     // pg site number (up to 2 for serial) alloc'd for this capture

    WORD numHighBSites;    // number of pg sites using 64-127 set on chan B
    WORD HighBSites[2];    // pg site number (up to 2 for serial) alloc'd for this capture

    CPM_KEY_LIST PreparedKeys;
    } PREPARED_STATE;


/*
** Globals
*/
extern boolean dspRcvMode;  // declaration located in evBoardStuff.cxx
extern PREPARED_STATE cur_state;
extern WORD dpro_bank;

extern LWORD CPMLocs[CPM_MEM_SIZE];
extern INT CPMData[CPM_MEM_SIZE];
extern ev_DPRO_CPMControl CPMCtrl[CPM_MEM_SIZE];

extern LWORD CPMLocs_in_use[CPM_MEM_SIZE];
extern LWORD Total_CPMLocs_in_use;


/*
** Prototypes
*/
boolean PrepareThreadCaptures(ThreadPinGroupCapt *pThrdCaptures, evt_TMSActionPacket &rplyPkt, boolean strict_setup);
VOID clearCPM(VOID);
void resetCPM(boolean full_reset);
void resetSelections(void);
void resetPrepState(boolean full_reset);
CPM_KEY *addCPMKey(LWORD newkey, DspRcvLocType keytype, PtrCaptObj pCapt, evt_TMSActionPacket &rplyPkt);
void removeCPMKeyList(void);
CPM_KEY *findCPMKey(LWORD tgtKey, CPM_KEY *keylist);
CAPTURE_SITE *findCaptureSite(PtrCaptObj tgtCapt, CAPTURE_SITE *caplist);
void dumpCPMKeyList(void);

void ReturnStatus(evt_TMSActionPacket &rplyPkt, int funcNum, ev_DSP_Rcv_status status, const char *pStatusMsg);

#endif /* DSPRCVCAPTURE_HXX */




