/* History:
 *         01-15-01  vas        Revised pin loop channel variable from unsigned16 to
 *                              unsigned32 (SPR LTXun14997)
 *
 *    2006-03-09 Michael Holman
 *        - SPR:106749 Modify ev_CPS_TM members Connect(), Connect_Local(), Connect_Remote().
*/

#include <ev_TM_cps.hxx>
#include <rtts_macros.h>
#include <tpa_context.h>
#include <evIterator.hxx> 
#include <ev_ActionPacket.hxx>
#include <global_opcodes.h>
#include <tr_err_msg.h>

#define EV_WARN0(xx,file,lineno,yy,fmt) { fprintf (stdout, "%s.%d: ",file,lineno); fprintf(stdout,fmt);}
#define EV_WARN1(xx,file,lineno,yy,fmt,var) { fprintf (stdout, "%s.%d: ",file,lineno); fprintf(stdout,fmt,var);}
/* The DPS code is used by MakeCpsSet function to make a CPS and DPS set for efficiency */
#include <ev_TM_dps.hxx>

#include <mtplib/mtp_endian.hxx>
#include <byteswap.h>

/****************************************************************************************
				Static Definitions
****************************************************************************************/

ev_TM_Id  ev_CPS_TM::TMInfo;
const int ev_CPS_TM::FirstCps = CPS1;
const int ev_CPS_TM::LastCps  = CPS32;
const int ev_CPS_TM::FirstECps= ECPS13;
const int ev_CPS_TM::LastECps = ECPS16;
const int ev_CPS_TM::FirstPps = PPS1;
const int ev_CPS_TM::LastPps  = PPS32;
const int ev_CPS_TM::NumCps   = CPS32 - CPS1 + 1;
boolean   ev_CPS_TM::SentActive   = FALSE;

/****************************************************************************************
				Member Functions
****************************************************************************************/

ev_CPS_TM::
ev_CPS_TM () : AP (), Storage (), Flags (0)
    {
    init_sw_seq_cache();
}

  /************************************************************************
   * The Set* functions are used to specify the destination CPS channels  *
   * this packet is intended for.  The Set* function must be first in     *
   * every packet sent, except for the ReadStatus and Activate/Deactivate *
   * functions as they are global functions.                              *
   ************************************************************************/


void ev_CPS_TM::
SetSet (unsigned int ChannelSet)
{
    if (ChannelSet) {
	ev_FunctionPacket *ptr = new ev_FunctionPacket (PPS_CH_SET, 2);
	ptr->Add (0, (unsigned short) PPS_MAX_CHAN);
	ptr->Add (1, ChannelSet);
	AP.Add (ptr);
    }
}

  /************************************************************************
   * Parallel and Independent are used to indicate which CPS's are to used
   * in parallel as a composite power supply and which will be used as a
   * simple 5A supply.  The Parallel/Independent action is performed on the
   * CPS channels specified in the Set* function.
   ************************************************************************/

void ev_CPS_TM::
Parallel (int ecps_set)
{
    ev_FunctionPacket *ptr = new ev_FunctionPacket (PPS_CONN_GROUP, 3);
    ptr->Add (0, (unsigned short) PPS_ON_ALL_CHAN);
    ptr->Add (1, (unsigned short) PPS_AS_PARALLEL);
    ptr->Add (2, ecps_set);
    AP.Add (ptr);
    SetFlag (ev_CPS_HasValidData);
}

void ev_CPS_TM::
Independent (int ecps_set)
{
    ev_FunctionPacket *ptr = new ev_FunctionPacket (PPS_CONN_GROUP, 3);
    ptr->Add (0, (unsigned short) PPS_ON_ALL_CHAN);
    ptr->Add (1, (unsigned short) PPS_AS_INDEPENDENT);
    ptr->Add (2, ecps_set);
    AP.Add (ptr);
    SetFlag (ev_CPS_HasValidData);
}

  /************************************************************************
   * The Wait function causes the CPS driver to simply delay the action
   * packet processing for the specified time.  This is used to build
   * one action packet where multiple would've been required because
   * delays were required between functions (settling, wait for relay, etc.)
   ************************************************************************/


/*
*  routine to initialize the software power sequence cache.
*/
void ev_CPS_TM::
init_sw_seq_cache() {
 
    pshdr.valid = 0;
    for (int i = 0; i < PPS_MAX_CHAN; i++)
    {
        pshdr.row[i].pin = -1; /* Initialize pin with a negative number
                                  because pin would never be a negative number
                                */
        pshdr.row[i].chanset    = 0;
        pshdr.row[i].valid      = 0;
        pshdr.row[i].step_delay = 0.0;
        pshdr.row[i].step_size  = TR_NO_FLOAT;
        pshdr.row[i].target_v   = TR_NO_FLOAT;
    }
}


  /************************************************************************
   * ForceSeqVoltage is used to set the cps target voltage level when doing
   * power sequencing.  Save the value for later use when a power sequence  
   * trigger command is issued.                           
   ************************************************************************/

  /***********************************************************************
   * Send is used to execute the commands that have been built up in the
   * ev_CPS_TM object.  Returns TRUE if executed ok and FALSE on error.
   ***********************************************************************/

boolean ev_CPS_TM::
Send ()
{
    if (!TMInfo.Valid ()) return FALSE;

    if (IsFlag (ev_CPS_HasValidData))
        return (AP.Send (TMInfo));
    else
        return TRUE;
}
/****************************************************************************************
				Static Member Functions
****************************************************************************************/

void ev_CPS_TM::
ActivateHead (int /*head*/)
{
/*
    if (!TMInfo.Valid ()) return;

    ev_ActionPacket SetHead;
    ev_FunctionPacket *ptr = new ev_FunctionPacket (TM_SET_ACTIVE_HEAD, 1);
    ptr->Add (0, (unsigned short) (head + 1));
    SetHead.Add (ptr);
    if (SetHead.Send (TMInfo))
	SentActive = TRUE;
*/
}


unsigned int ev_CPS_TM::
MakeParallelSet (int Channel, int NumParallel)
{
    unsigned int channelset = 0;
    for (int ii = 0; ii < NumParallel; ii++)
	channelset |= 1 << ((Channel - 1) + ii);
    return channelset;
}

void ev_CPS_TM::
InitCpsLocations (ev_TM_Id *tm_info)
{
    if (tm_info[0].Valid ()) {
	TMInfo = tm_info[0];
	TMInfo.BaseAddr = (TMInfo.BaseAddr - TM_VME_ADDR) + TM_ADDR;
	TMInfo.CrateAddr = (unsigned int) (CR_ADDR + (unsigned int)(0x2000 * TMInfo.Crate));
    }
}

void ev_CPS_TM::
SetupCpsChannels (int *ecps_set)
{
    if (!TMInfo.Valid ()) return;

//    if (!SentActive)
	ActivateHead (cxt -> test_head);

    /* Clear all parallel/independent information on the PPS Controller (make all CPS's ind.) */
    ev_CPS_TM ClearParInfo;
    ClearParInfo.SetSet (0xffffffff);
    ClearParInfo.Independent (*ecps_set);
    ClearParInfo.Send ();

    /* Setup all parallel situations */
    for (int ii = 0; ii < EV_DIM (cxt -> CompositeCps); ii++) {
	if (cxt -> CompositeCps[ii] > 1) {
	    unsigned int parallelset = MakeParallelSet (ii + 1, cxt -> CompositeCps[ii]);
	    ev_CPS_TM Parallels;
	    Parallels.SetSet (parallelset);
	    Parallels.Parallel (*ecps_set);
	    Parallels.Send ();
	    /* Bump index so not to fault PPS controller */
	    ii += cxt -> CompositeCps[ii] - 1;
	}
    }
}
