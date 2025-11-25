#ifndef EV_TM_CPS_HXX
#define EV_TM_CPS_HXX


#include <ev_ActionPacket.hxx>
#include <global_opcodes.h>
#include <dev/VirtArray.h>
#include <Pgid.hxx>
#include <include/pps.h>
#include <include/pps_fcttab.h>
#include <include/pps_opcodes.h>
#include <include/pps_status_page.h>
#include "include/pps_opcodes.h"
#include "include/ltx_std.h"

#include <tr_typedefs.h>

/*
*  Structures for supporting software power sequence operation.
*/
typedef struct {
        unsigned32   chanset;               /* the channel */
        unsigned32   valid;              /* valid flags for current_v, step_size, and step_delay */
        float32      target_v;           /* the target voltage we are stepping to */
        float32      step_size;          /* step size (positive number) for each step */
        float32      step_delay;         /* delay in seconds to be applied after every step */
        int          pin;                /* this variable is to keep track of channels that belong
                                          * to the same pin.
                                          */
                                                                                   
} PPS_SW_SEQ_CACHE;

typedef struct {
        int     valid;        /* mask of physical channels which are valid */
        PPS_SW_SEQ_CACHE  row[PPS_MAX_CHAN];   /* ordered list of channels to power sequence */
        
} PPS_SW_SEQ_CACHE_HDR;



/*   Flags  */
#define ev_CPS_HasValidData 0x00000001
#define ev_CPS_SeqExecAbort 0x00000002 
/* #define ev_CPS_          0x00000004 */
/* #define ev_CPS_          0x00000008 */

#define PPS_MAX_AVERAGE      32768
#define PPS_MAX_DELAY        0.5e-3 /* 0.5ms */

/*   ev_CPS_TM class  */

/* LAS - in the process of changing unsigned short's to unsigned16's and unsigned int's to unsigned32's */

class ev_CPS_TM {
    public:
        enum Force_Mode
        {
            VOLTAGE_MODE,
            CURRENT_MODE
        };
	ev_CPS_TM ();
	void SetSet (unsigned int ChannelSet);
	void Parallel (int ecps_set);
	void Independent (int ecps_set);
	void Gate (unsigned short *gate);
	void GateOffHiZ ();
	boolean Send ();
        void SetFlag (unsigned int bits) { Flags |= bits; }
	boolean IsFlag (unsigned int bits) { return ((Flags & bits) == bits); }
	static void ActivateHead (int head);
	static int MakeCpsList (const EV_Pgid &Pgid, unsigned short *ChannelList);
	static unsigned int MakeParallelSet (int Channel, int NumParallel);
	static void InitCpsLocations (ev_TM_Id *tm_info);
	static void SetupCpsChannels (int *ecps_set);
	static int ValidCps (const int Cps) 
		{ return ((((Cps >= FirstCps) && (Cps <= LastCps)) || 
			   ((Cps >= FirstECps) && (Cps <= LastECps)) || 
			((Cps >= FirstPps) && (Cps <= LastPps))) ? 1 : 0 ); }
	static int ValidEcps (const int Cps) 
		{ return ( ((Cps >= FirstECps) && (Cps <= LastECps)) ? 1 : 0 ); }
	static unsigned short GetChannel (unsigned short Cps)
		{ return ((unsigned short) (((Cps >= FirstCps) && (Cps <= LastCps)) ? 
					    (Cps - FirstCps + 1) :
			 (((Cps >= FirstECps) && (Cps <= LastECps)) ? 
			                    (Cps - FirstECps + 12 + 1) : (Cps - FirstPps + 1)))); }
 
	
        static const int FirstCps;
	static const int LastCps;
	static const int FirstECps;
	static const int LastECps;
	static const int FirstPps;
	static const int LastPps;
	static const int NumCps;
	static boolean SentActive;

    private:
	ev_ActionPacket AP;
	VIntArray Storage;
	unsigned int Flags;
        static ev_TM_Id TMInfo;
        PPS_SW_SEQ_CACHE_HDR  pshdr;
        void init_sw_seq_cache();  
};

#endif  // EV_TM_CPS_HXX
