/*
 * Copyright (c) 2002 StepTech Inc.
 * All Rights Reserved
 */

//-----------------------------------------------------------------------------
// Support for storing pin maps in drivers
// 
//-----------------------------------------------------------------------------

#ifndef GDT_SHARED_H
#define GDT_SHARED_H
//#include "../../IDrivers/DynamicDigital/Include/DdpAssert.h"
//#include "../../IDrivers/DynamicDigital/Include/DdpCommon.h"


#include "extm_common.h"
#include "include/tr_typedefs.h"


#define GDT_MAX_SITES 16
#define GDT_MAX_NAME_LEN 100


enum instr_maps
{
    OVI_MAP,
    VI16_MAP,
    PPVI_MAP,
    FCS_MAP,
    DIG_MAP,
    AWG_MAP,
    DIGHS_MAP,
    AWGHS_MAP,
    DIGHR_MAP,
    AWGHR_MAP,
    HVVI_MAP,
    MAX_MAPS
};
    


typedef struct{
    char name[10];
    unsigned int num_chans;
    CHANNEL_MAP map[MAX_CHANS];
}ChanMap;

typedef struct {
    unsigned int  MapIsLoaded;
    unsigned int  n_pins;
    unsigned int  n_instr;
    unsigned int  n_sites;
    unsigned int  n_pin_groups;
    unsigned int  first_pin_group;
    unsigned int  active_sites;
    ChanMap        chanToSlotPin[MAX_MAPS];
    unsigned int  PgidToIpinTableSize;
    unsigned int  IpinToSiteTableSize;
    unsigned int  VectorTableSize;

    unsigned short PgidToIpinTable[EV_MAX_POSSIBLE_PINS][ev_MaxResourceType];
    unsigned short IpinToSiteTable[EV_MAX_POSSIBLE_PINS][GDT_MAX_SITES];
    unsigned short VectorTable[EV_MAX_POSSIBLE_PINS];
    char           PinNameTable[EV_MAX_POSSIBLE_PINS][GDT_MAX_NAME_LEN];

}PMapInfo;

typedef struct {
    unsigned int MapIsLoaded;
    unsigned int n_pins;
    unsigned int n_instr;
    unsigned int n_sites;
    unsigned int n_pin_groups;
    unsigned int first_pin_group;
    unsigned int active_sites;

    unsigned int PgidToIpinTableSize;
    unsigned int IpinToSiteTableSize;
    unsigned int VectorTableSize;

    unsigned short * PgidToIpinTable;
    unsigned short * IpinToSiteTable;
    unsigned short * VectorTable;
    char **           PinNameTable;

}pinMap_Info;

typedef struct{
    char ** name;
    unsigned int *num_chans;
    CHANNEL_MAP map[MAX_CHANS];
}chanToSlotPinMap;

class SharedPinMapData;

class IDRIVERS_API SharedPinMapData {
public:
	SharedPinMapData() {}
	~SharedPinMapData() {}

        static void SetDebug(void){debug=true;}
	static void SetSharedMemoryPtr(void *ptr);
	static int GetSharedMemorySize(void);							//Done
	static void AttachSharedMemory(	bool showErrors = true );		//Done
	static void InitializeSharedMemory(void);



        static void Setn_pins(unsigned int n_pins){if(PMap)PMap->n_pins=n_pins;}
        static void Setn_instr(unsigned int n_instr){if(PMap)PMap->n_instr=n_instr;}
        static void Setn_sites(unsigned int n_sites){if(PMap)PMap->n_sites=n_sites;}
        static void Setn_pin_groups(unsigned int n_pin_groups){
                                   if(PMap)PMap->n_pin_groups=n_pin_groups;}
        static void Setfirst_pin_group(unsigned int first_pin_group){
                                   if(PMap)PMap->first_pin_group=first_pin_group;}
        static void Setactive_sites(unsigned int active_sites){
                                   if(PMap)PMap->active_sites=active_sites;}

        static STISTATUS ParseCFGFile(char *);

        static int GetNumPins(){return PMap->n_pins;}
        static unsigned int GetNumSites(void){return PMap->n_sites;}
        static bool IsSiteActive(unsigned int site){
                                if(PMap->active_sites & 1<<site)
                                    return true;
                                else
                                    return false;
	                        }
        static void SetActiveSites(unsigned int);
        static void GetPinName(unsigned int pgid, char * name){
                    strcpy(name,PMap->PinNameTable[pgid]);
                    return;
	}
        static bool IsPinGroup(unsigned int);

        static bool IsInstrument(unsigned short pgid, ev_TesterResourceType res){
                    if(PMap->PgidToIpinTable[pgid][res] !=65535)
                        return true;
                    else
                        return false;
	}
     
        static unsigned int GetMaxChans(instr_maps map){if(PMap)return PMap->chanToSlotPin[map].num_chans; return 0; }
        static unsigned short GetChanSlot(unsigned int chan, instr_maps map)
            {if(PMap)return PMap->chanToSlotPin[map].map[chan].slot;else return 0;}
        static unsigned short GetChanPin(unsigned int chan, instr_maps map){if(PMap)return PMap->chanToSlotPin[map].map[chan].pin; return 0;}

private:
	static void * m_start;

        
        static pinMap_Info *PinInfo;
        static PMapInfo *PMap;
        static bool debug;

};


#endif //GDT_SHARED_H
