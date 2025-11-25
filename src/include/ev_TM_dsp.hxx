// File Name:  ev_TM_dsp.hxx
// Author   : Son Tran
// Date     : 09/01/2005

#ifndef EV_TM_DSP_HXX
#define EV_TM_DSP_HXX

#include <stdio.h>
#include "mtplib/mtp_boolean.h"
#include <evx_include/tester_resource.h>


#define FIRST_SMS    SMS1
#define LAST_SMS     SMS16

#define FIRST_DIGHR  DIGHR1
#define LAST_DIGHR   DIGHR64

#define FIRST_DIGHS  DIGHS1
#define LAST_DIGHS   DIGHS48

#define FIRST_DIGHSB DIGHSB1
#define LAST_DIGHSB  DIGHSB48

#define FIRST_AWGHR  AWGHR1
#define LAST_AWGHR   AWGHR64

#define FIRST_AWGHS  AWGHS1
#define LAST_AWGHS   AWGHS48

#define FIRST_AWGHSB AWGHSB1
#define LAST_AWGHSB  AWGHSB48

#define MAX_SMS_CHAN   LAST_SMS - FIRST_SMS + 1
#define MAX_DIGHR_CHAN LAST_DIGHR - FIRST_DIGHR + 1
#define MAX_DIGHS_CHAN LAST_DIGHS - FIRST_DIGHS  + 1
#define MAX_DIGHSB_CHAN LAST_DIGHSB - FIRST_DIGHSB + 1
#define MAX_AWGHR_CHAN LAST_AWGHR - FIRST_AWGHR + 1
#define MAX_AWGHS_CHAN LAST_AWGHS - FIRST_AWGHS + 1
#define MAX_AWGHSB_CHAN LAST_AWGHSB - FIRST_AWGHSB + 1

typedef struct{
    unsigned short sms_list[MAX_SMS_CHAN];
    unsigned short sms_count;
    unsigned short dighr_list[MAX_DIGHR_CHAN];
    unsigned short dighr_count;
    unsigned short dighs_list[MAX_DIGHS_CHAN];
    unsigned short dighs_count;
    unsigned short dighsb_list[MAX_DIGHSB_CHAN];
    unsigned short dighsb_count;
    unsigned short awghr_list[MAX_AWGHR_CHAN];
    unsigned short awghr_count;
    unsigned short awghs_list[MAX_AWGHS_CHAN];
    unsigned short awghs_count;
    unsigned short awghsb_list[MAX_AWGHSB_CHAN];
    unsigned short awghsb_count;

    int sms_pin_index_list[MAX_SMS_CHAN];
    int sms_site_list[MAX_SMS_CHAN];
    int dighr_pin_index_list[MAX_DIGHR_CHAN];
    int dighr_site_list[MAX_DIGHR_CHAN];
    int dighs_pin_index_list[MAX_DIGHS_CHAN];
    int dighs_site_list[MAX_DIGHS_CHAN];
    int dighsb_pin_index_list[MAX_DIGHSB_CHAN];
    int dighsb_site_list[MAX_DIGHSB_CHAN];
    int awghr_pin_index_list[MAX_AWGHR_CHAN];
    int awghr_site_list[MAX_AWGHR_CHAN];
    int awghs_pin_index_list[MAX_AWGHS_CHAN];
    int awghs_site_list[MAX_AWGHS_CHAN];
    int awghsb_pin_index_list[MAX_AWGHSB_CHAN];
    int awghsb_site_list[MAX_AWGHSB_CHAN];
}DSP_LISTS;

class ev_DSP_TM
{

public:
    ev_DSP_TM();
    static boolean ValidSMS(int chan){return (chan >= FIRST_SMS && chan <= LAST_SMS);}
    static boolean ValidDIGHR(int chan){return (chan >= FIRST_DIGHR && chan <= LAST_DIGHR);}
    static boolean ValidDIGHS(int chan){return (chan >= FIRST_DIGHS && chan <= LAST_DIGHS);}
    static boolean ValidDIGHSB(int chan){return (chan >= FIRST_DIGHSB && chan <= LAST_DIGHSB);}
    static boolean ValidAWGHR(int chan){return (chan >= FIRST_AWGHR && chan <= LAST_AWGHR);}
    static boolean ValidAWGHS(int chan){return (chan >= FIRST_AWGHS && chan <= LAST_AWGHS);}
    static boolean ValidAWGHSB(int chan){return (chan >= FIRST_AWGHSB && chan <= LAST_AWGHSB);}

    static unsigned short GetSMSChan(int chan){return (chan - FIRST_SMS + 1);}
    static unsigned short GetDIGHRChan(int chan){return (chan - FIRST_DIGHR + 1);}
    static unsigned short GetDIGHSChan(int chan){return (chan - FIRST_DIGHS + 1);}
    static unsigned short GetDIGHSBChan(int chan){return (chan - FIRST_DIGHSB + 1);}
    static unsigned short GetAWGHRChan(int chan){return (chan - FIRST_AWGHR + 1);}
    static unsigned short GetAWGHSChan(int chan){return (chan - FIRST_AWGHS + 1);}
    static unsigned short GetAWGHSBChan(int chan){return (chan - FIRST_AWGHSB + 1);}
    static unsigned short GetSMSCount(){return dsp_lists.sms_count;}
    static unsigned short GetAWGHRCount(){return dsp_lists.awghr_count;}
    static unsigned short GetAWGHSCount(){return dsp_lists.awghs_count;}
    static unsigned short GetAWGHSBCount(){return dsp_lists.awghsb_count;}
    static unsigned short GetDIGHRCount(){return dsp_lists.dighr_count;}
    static unsigned short GetDIGHSCount(){return dsp_lists.dighs_count;}
    static unsigned short GetDIGHSBCount(){return dsp_lists.dighsb_count;}
    static unsigned short* GetSMSList(){return dsp_lists.sms_list;}
    static unsigned short* GetAWGHRList(){return dsp_lists.awghr_list;}
    static unsigned short* GetAWGHSList(){return dsp_lists.awghs_list;}
    static unsigned short* GetAWGHSBList(){return dsp_lists.awghsb_list;}
    static unsigned short* GetDIGHRList(){return dsp_lists.dighr_list;}
    static unsigned short* GetDIGHSList(){return dsp_lists.dighs_list;}
    static unsigned short* GetDIGHSBList(){return dsp_lists.dighsb_list;}
    static void ResetLists();
    static int GetSMSPinIndex(unsigned short chan_index){return dsp_lists.sms_pin_index_list[chan_index];}
    static int GetSMSSite(unsigned short chan_index){return dsp_lists.sms_site_list[chan_index];}
    static int GetDIGHSPinIndex(unsigned short chan_index){return dsp_lists.dighs_pin_index_list[chan_index];}
    static int GetDIGHSSite(unsigned short chan_index){return dsp_lists.dighs_site_list[chan_index];}
    static int GetDIGHRPinIndex(unsigned short chan_index){return dsp_lists.dighr_pin_index_list[chan_index];}
    static int GetDIGHRSite(unsigned short chan_index){return dsp_lists.dighr_site_list[chan_index];}
    static int GetDIGHSBPinIndex(unsigned short chan_index){return dsp_lists.dighsb_pin_index_list[chan_index];}
    static int GetDIGHSBSite(unsigned short chan_index){return dsp_lists.dighsb_site_list[chan_index];}
    static int GetAWGHSPinIndex(unsigned short chan_index){return dsp_lists.awghs_pin_index_list[chan_index];}
    static int GetAWGHSSite(unsigned short chan_index){return dsp_lists.awghs_site_list[chan_index];}
    static int GetAWGHRPinIndex(unsigned short chan_index){return dsp_lists.awghr_pin_index_list[chan_index];}
    static int GetAWGHRSite(unsigned short chan_index){return dsp_lists.awghr_site_list[chan_index];}
    static int GetAWGHSBPinIndex(unsigned short chan_index){return dsp_lists.awghsb_pin_index_list[chan_index];}
    static int GetAWGHSBSite(unsigned short chan_index){return dsp_lists.awghsb_site_list[chan_index];}

    static int GetSMSeVChan(unsigned short chan){return FIRST_SMS + chan - 1;}
    static int GetDIGHReVChan(unsigned short chan){return FIRST_DIGHR + chan - 1;}
    static int GetDIGHSeVChan(unsigned short chan){return FIRST_DIGHS + chan - 1;}
    static int GetDIGHSBeVChan(unsigned short chan){return FIRST_DIGHSB + chan - 1;}
    static int GetAWGHReVChan(unsigned short chan){return FIRST_AWGHR + chan - 1;}
    static int GetAWGHSeVChan(unsigned short chan){return FIRST_AWGHS + chan - 1;}
    static int GetAWGHSBeVChan(unsigned short chan){return FIRST_AWGHSB + chan - 1;}

    static int GetNumberOfPins(){return NumberOfPins;}
private:
    static DSP_LISTS dsp_lists;
    static int NumberOfPins;
};

extern ev_DSP_TM dsp;
#endif


