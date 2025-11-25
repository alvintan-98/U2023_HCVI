
// File Name:  ev_TM_ap.cxx
// Author   : Son Tran
// Date     : 08/01/2004
//
//    2006-03-09 Michael Holman
//        - SPR:106748 Add ev_AP_TM::Connect_Local() & ev_AP_TM::Connect_Remote().

#include <ev_TM_ap.hxx>
#include <ev_ActionPacket.hxx>
#include <global_opcodes.h>
#include <include/ap_fcttab.h>
#include <include/ap_ap_const.h>
#include <evIterator.hxx>
#include <tpa_context.h>
#include <rtts_macros.h>

#include <mtplib/mtp_endian.hxx>
#include <byteswap.h>


/****************************************************************************************
				Static Definitions
****************************************************************************************/

ev_AP_TM DCRefAP;
ev_TM_Id ev_AP_TM::TMInfo[EV_MAX_AP_CTR];
DC_DATA  ev_AP_TM::DCData[EV_MAX_AP_CHAN + 1];

/* Contructor */
ev_AP_TM::ev_AP_TM(): AP(), Flags(0), CurChan(0)
{
    DC_DataInit();
}

//This method initializes DC(DCRef, DCTest) data
void ev_AP_TM::DC_DataInit()
{
    for(int i = 0; i <= EV_MAX_AP_CHAN; i++)
    {
        DCData[i].fm          = NEITHER;
        DCData[i].mm          = NEITHER;
        DCData[i].clamp_vmax  = TR_NO_FLOAT;
        DCData[i].clamp_vmin  = TR_NO_FLOAT;
        DCData[i].clamp_imax  = TR_NO_FLOAT;
        DCData[i].force_rng   = TR_NO_FLOAT;
        DCData[i].force_val   = TR_NO_FLOAT;
        DCData[i].meas_rng    = TR_NO_FLOAT;
        DCData[i].high_lim    = TR_NO_FLOAT;
        DCData[i].low_lim     = TR_NO_FLOAT;
        DCData[i].pin         = -1;
        DCData[i].chan        = 0;
    }
}

/*
boolean ev_AP_TM::IsAllValSpecified(unsigned short chan)
{
    if(ValidChan(chan))
    {
        return (F_SPECIFIED(DCData[chan].force_rng) && F_SPECIFIED(DCData[chan].force_val) &&
                (F_SPECIFIED(DCData[chan].clamp_imax) || (F_SPECIFIED(DCData[chan].clamp_vmax) && F_SPECIFIED(DCData[chan].clamp_vmin))));
    }
    return FALSE;
}
*/

/*
 * If the below method to use, another method (e.g. CompareToLimits()) needs
 * to create to read the result of the limit comparing back
 */
/*
void ev_AP_TM::Measurement(unsigned short ch, unsigned short Average, boolean CompareToLimits)
{
    ev_FunctionPacket *ptr;
    unsigned short option = 0;
    
    option = AP_M_INTO;
    if(Average > 0)
    {
        ptr = new ev_FunctionPacket (AP_MS_VBL_AVG,2);
        option |= AP_M_AVERAGE;
        ptr->Add(0,option);
        ptr->Add(1,Average);
    }   
    else
    {
        ptr = new ev_FunctionPacket (AP_MS_VBL_SNG,1);
        if (CompareToLimits)
            option |= AP_M_LMT | AP_M_LCL_LMT;
        ptr->Add(0,option);
    }
    AP.Add(ptr);
}
*/


//This function fills up the info for all AP controllers
void ev_AP_TM::InitApLocations (ev_TM_Id *tm_info)
{
    for(int i = 0; i <  EV_MAX_AP_CTR; i++)
    {   
        if (tm_info[i].Valid ()) 
        {
            TMInfo[i] = tm_info[i];
            TMInfo[i].BaseAddr = (TMInfo[i].BaseAddr - TM_VME_ADDR) + TM_ADDR;
            TMInfo[i].CrateAddr = (unsigned int) (CR_ADDR + (unsigned int)(0x2000 * TMInfo[i].Crate));
        }
    }
}

