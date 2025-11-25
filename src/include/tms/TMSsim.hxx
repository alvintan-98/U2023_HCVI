#ifndef TMSSIM_HXX
#define TMSSIM_HXX

#define     TMS_SIM_DPRO_LITE   "dpro_lite.sim"
#define     TMS_SIM_DPRO        "dpro.sim"

enum ev_TMSSimType
{
    ev_TMSSimUnknown = -1,	    //wrong type 
    ev_TMSSimDPROLite = 0,          //DPRO Lite
    ev_TMSSimDPRO,                  //DPRO Heavy (FLMY)
    ev_TMSSimNrSims                 //number of different TMS simulators (must be last)
};

/* function prototypes */
int evC_InitTMSSim( ev_TMSSimType simulator_type, int instance );

#endif /* TMSSIM_HXX */
