// File Name:  ev_TM_ap.hxx
// Author   : Son Tran
// Date     : 08/01/2004

//    2006-03-09 Michael Holman
//        - SPR:106748 Add ev_AP_TM members Connect_Local(), Connect_Remote(),
//          Disconnect()

#ifndef EV_TM_AP_HXX
#define EV_TM_AP_HXX


#include <ev_ActionPacket.hxx>
#include <ev_TM_dps.hxx>
#include <global_opcodes.h>
#include <evx_include/tester_resource.h>
#include <tr_typedefs.h>
#include <rtts_macros.h>
#include <include/ap_status_page.h>

/*   Flags  */
#define ev_AP_HasValidData 0x00000001

// Hardware constraints 
#define  EV_AP_ICC_MAX         31.25e-3
#define  EV_AP_ICC_MIN        -31.25e-3
#define  EV_AP_ICC_CUTOFF      999.9e-6  /* Used to specify hardware constraint for a single AP board */
#define  EV_AP_VOLTAGE_CUTOFF  32        /* Used to calculate AP parameter check values */
#define  EV_AP_VOLTAGE_MAX     63.9999999
#define  EV_AP_VOLTAGE_MIN    -63.9999999

#define EV_MAX_AP_CHAN   96 // Max ap chan in PackageTools
#define EV_MAX_AP_CTR    4  // 96/24(24 chans per controllers) = 4 controllers

typedef ev_DpsIV FORCEMODE;  
typedef ev_DpsIV MEASUREMODE;
    
typedef struct{
    FORCEMODE       fm;         //force mode
    MEASUREMODE     mm;         //measure mode
    float           clamp_vmax;
    float           clamp_vmin;
    float           clamp_imax;
    float           force_rng;
    float           low_lim;
    float           high_lim;
    float           meas_rng;
    float           force_val;
    int32           pin;
    unsigned short  chan;
}DC_DATA;

    
class ev_AP_TM
{
    public:

        ev_AP_TM();
        //DCRef, DCTest methods
        void DC_SetChan      (unsigned short chan){CurChan = chan;}
        void DC_DataInit();
        static boolean ValidAP(int32 AP)
        {
            return ((AP >= ev_FIRST_AP) && (AP <= ev_LAST_AP));
        }
        static unsigned short GetChannel (unsigned short ap)
        {
            return ((unsigned short) (ap - ev_FIRST_AP + 1));
        }   
        void Discon();

        void Disconnect() { Discon(); } // alias for syntactic consistancy
        //Misc methods
        void SetFlag (unsigned int bits) { Flags |= bits; }
        boolean IsFlag (unsigned int bits) { return ((Flags & bits) == bits); }        
        static void InitApLocations (ev_TM_Id *tm_info);

private:
        
        static ev_TM_Id     TMInfo[EV_MAX_AP_CTR];
        unsigned short      CurChan; 
	ev_ActionPacket     AP;
        unsigned int       Flags;
        static DC_DATA      DCData[EV_MAX_AP_CHAN + 1];
        boolean             ValidChan(unsigned short chan){return((chan >= 1) && (chan <= EV_MAX_AP_CHAN));}
        boolean             ValidVForce(float val){return ((val >= EV_AP_VOLTAGE_MIN) && (val <= EV_AP_VOLTAGE_MAX));}
        boolean             ValidIForce(float val){return ((val >= EV_AP_ICC_MIN) && (val <= EV_AP_ICC_MAX));}
        boolean             IsInVCutoff(float val){return ((val >= -EV_AP_VOLTAGE_CUTOFF) && (val <= EV_AP_VOLTAGE_CUTOFF));}
        boolean             IsInICutoff(float val){return ((val >= -EV_AP_ICC_CUTOFF) && (val <= EV_AP_ICC_CUTOFF));}
        boolean             IsAllValSpecified(unsigned short chan);
        
};

extern ev_AP_TM DCRefAP;

#endif
