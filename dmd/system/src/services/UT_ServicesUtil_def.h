#ifndef _UT_SERVICES_UTIL_DEF_H_
#define _UT_SERVICES_UTIL_DEF_H_

#define DPIN128CHANNEL_COUNT    128     // Number of channels=128  
#define DPS16CHANNEL_COUNT       30     // Number of logical channels = 30  
#define DPS16CHANNEL_PHY_COUNT   16
#define DPIN96CHANNEL_COUNT      96     // Number of chnnaels= 96  
#define VIS16CHANNEL_COUNT       24     // Number of logical channels = 24 
#define VIS16CHANNEL_PHY_COUNT   16
#define MULTIWAVECHANNEL_COUNT    8     // Number of channels = 8
#define DIBUCHANNEL_COUNT       256     // Number of channel= 246 

#define DPIN96UserSignalMapStart 4096
#define RESOURCE_ID             0x00010000  // from left to right: 1. Instrument Type=0x0001 for DPIN128; 0x00-Module=0, Slot=0; 0x00-Board#=0 
#define RES_MODILE              0       // Module where we locate the resource 
#define RES_SLOT                1       // Slot where we locate the resource 
#define SITE                    0       // The only site=0

#endif // end of _UT_SERVICES_UTIL_DEF_H_
