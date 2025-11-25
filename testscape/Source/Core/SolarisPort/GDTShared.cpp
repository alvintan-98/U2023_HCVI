/*
 * Copyright (c) 2002 StepTech Inc.
 * All Rights Reserved
 */
#include <stdio.h>
#include "GDTShared.h"
#include "Source/Core/SolarisPort/TraceMessage.h"
//#include "SharedPatternData.h"
//#include "../../IDrivers/DynamicDigital/Include/DdpCommon.h"
//#include "DdpPinList.h"
#include "../ISharedMemory.h"


//#include "../IDriversRes.h"
//#include "../StepBusIo.h"
//#include "DdpDIDriver.h"
//#include "DdpAIDriver.h"
//#include "DdpLIDriver.h"
//#include "DdpVCDExport.h"
//#include "DdpPinList.h"


#include <ctype.h>



void* SharedPinMapData::m_start;
pinMap_Info* SharedPinMapData::PinInfo;
//unsigned int * SharedPinMapData::availMem;
//void ** SharedPinMapData::next_mem;
//chanToSlotPinMap *SharedPinMapData::chan_map;
PMapInfo* SharedPinMapData::PMap=NULL;
bool SharedPinMapData::debug=false;

void SharedPinMapData::SetSharedMemoryPtr(void *ptr)
{
char buf[1024];

    m_start =  ptr;
    if(!ptr)
        return;
    PMap=(PMapInfo*)m_start;
    if(!PMap->MapIsLoaded){
//SPR102604        sprintf(buf,"Frm GDT SetSharedMemoryPtr: Pin Map Is Not Loaded PMap=%lx ",PMap);
//SPR102604        StiTraceForEnvision(buf);
        return;
    }

//SPR102604    sprintf(buf,"Frm GDT SetSharedMemoryPtr: Map Is Loaded PMap=%lx \n",PMap);
//SPR102604    sprintf(&buf[strlen(buf)],"     n_pins=%d n_instr=%d n_sites=%d n_pin_groups=%d first_pin_group=%lx",
//SPR102604                 PMap->n_pins,PMap->n_instr,PMap->n_sites,PMap->n_pin_groups,PMap->first_pin_group);
//SPR102604    StiTraceForEnvision(buf);


}

int SharedPinMapData::GetSharedMemorySize(void)
{
    int size= EV_MAX_POSSIBLE_PINS * ev_MaxResourceType * sizeof(unsigned short);
    size+=EV_MAX_POSSIBLE_PINS*GDT_MAX_SITES *sizeof(unsigned short);
    size+=EV_MAX_POSSIBLE_PINS*sizeof(unsigned short);
    size+=EV_MAX_POSSIBLE_PINS*GDT_MAX_NAME_LEN;
    size+=sizeof( pinMap_Info);
    size+=sizeof(chanToSlotPinMap[MAX_MAPS]);
    size+=32000;//Extra for any overhead.
    return size;
}

void SharedPinMapData::AttachSharedMemory(	bool showErrors )
{
    int size = GetSharedMemorySize();
    char mmsg[100];
    sprintf(mmsg,"Size of PinMap shared memory is %d\n",size);
    void* ptr = sharedMemory.GetMemoryPointer(MEM_ID_PIN_MAP);

    if (!ptr) {
        // First call, have to allocate and initialize shared memory
        ptr = sharedMemory.CreateMemory(MEM_NAME_PIN_MAP, MEM_ID_PIN_MAP, size);
        if (!ptr) 
        {
            // could not create shared memory or memory already created
            ptr = sharedMemory.AttachMemory(MEM_NAME_PIN_MAP, MEM_ID_PIN_MAP, FALSE);
        }
    } 

    if ( ! ptr && showErrors ) {
        char msg[100];
        sprintf(msg, "Pin Map shared memory could not be created or attached, error code %d\n", sharedMemory.GetErrorType(MEM_ID_PIN_MAP));
        StiTraceForEnvision (msg);
    }

    int actualSize = sharedMemory.GetMemorySize(MEM_ID_PIN_MAP);
    // Actual size can be zero if attaching to existing segment on WIN32
    // this should not be a problem

    if (actualSize < size && actualSize) {
        // The existing segment is less than needed
        sharedMemory.DeleteMemory(MEM_ID_PIN_MAP); // attempt to remove the segment
        ptr = sharedMemory.CreateMemory(MEM_NAME_PIN_MAP, MEM_ID_PIN_MAP, size);
        if ( ! ptr || sharedMemory.GetMemorySize(MEM_ID_PIN_MAP) < size) {
			if ( showErrors )
			{
				ptr = NULL;
				char msg[100];
				sprintf(msg, "Failed to expand Pin Map shared memory.\n");
				StiTraceForEnvision (msg);
			}
        } 
    }
    SetSharedMemoryPtr(ptr);
}
void SharedPinMapData::InitializeSharedMemory(void)
{
unsigned int *temp;
char buf[1024];

    PinInfo=NULL;

    if (!m_start)
	return ;
    PMap=(PMapInfo *)m_start;

    PinInfo=(pinMap_Info *)m_start;


    PMap->MapIsLoaded=0;

    PinInfo->MapIsLoaded=0;
    PinInfo->PgidToIpinTableSize=0;
    PinInfo->IpinToSiteTableSize=0;
    PinInfo->VectorTableSize=0;

    PinInfo->PgidToIpinTable=NULL;
    PinInfo->IpinToSiteTable=NULL;
    PinInfo->VectorTable=NULL;
    PinInfo->PinNameTable=NULL;

    ParseCFGFile(NULL);
    
}
char buf[100];
static char cfgfilename[1024]={"default.cfg"};
STISTATUS processCFG(const char *cfgname, const char *driverId,CHANNEL_MAP *map,unsigned int*num);
STISTATUS SharedPinMapData::ParseCFGFile(char *cfgname)
{
unsigned int num_chans;
char buf[1000];


    if(cfgname)
        strcpy(cfgfilename,cfgname);

    if(!PMap){
        sprintf(buf,"Frm GDT: Processing cfg file. PMap not initialized yet..will wait till later");
        StiTraceForEnvision(buf);
        return STISTATUS_WARNING;
    }
 
//SPR102604    sprintf(buf,"Frm GDT Parsing CFG filename: %s\n",cfgfilename);
//SPR102604    StiTraceForEnvision(buf);

    if(processCFG(cfgfilename,"ovi",PMap->chanToSlotPin[OVI_MAP].map,&num_chans)==STISTATUS_OK){
        strcpy(PMap->chanToSlotPin[0].name,"ovi");
        PMap->chanToSlotPin[0].num_chans=num_chans;

    }
    else{
//SPR102604        sprintf(buf,"Frm GDT: Parse of cfg file failed");
//SPR102604        StiTraceForEnvision(buf);
        return(STISTATUS_ERROR);
    }

    if(processCFG(cfgfilename,"vi16",PMap->chanToSlotPin[VI16_MAP].map,&num_chans)==STISTATUS_OK){
        strcpy(PMap->chanToSlotPin[1].name,"vi16");
        PMap->chanToSlotPin[1].num_chans=num_chans;
    }
    else{
        sprintf(buf,"Frm GDT: Parse of cfg file for vi16 failed");
        StiTraceForEnvision(buf);
        return(STISTATUS_ERROR);
    }

    if(processCFG(cfgfilename,"ppvi",PMap->chanToSlotPin[PPVI_MAP].map,&num_chans)==STISTATUS_OK){
        strcpy(PMap->chanToSlotPin[2].name,"ppvi");
        PMap->chanToSlotPin[2].num_chans=num_chans;
    }
    else{
        sprintf(buf,"Frm GDT: Parse of cfg file for ppvi failed");
        StiTraceForEnvision(buf);
        return(STISTATUS_ERROR);
    }

    if(processCFG(cfgfilename,"fcs",PMap->chanToSlotPin[FCS_MAP].map,&num_chans)==STISTATUS_OK){
        strcpy(PMap->chanToSlotPin[3].name,"fcs");
        PMap->chanToSlotPin[3].num_chans=num_chans;
    }
    else{
        sprintf(buf,"Frm GDT: Parse of cfg file for fcs failed");
        StiTraceForEnvision(buf);
        return(STISTATUS_ERROR);
    }

    if(processCFG(cfgfilename,"dig",PMap->chanToSlotPin[DIG_MAP].map,&num_chans)==STISTATUS_OK){
        strcpy(PMap->chanToSlotPin[4].name,"dig");
        PMap->chanToSlotPin[4].num_chans=num_chans;
    }
    else{
        sprintf(buf,"Frm GDT: Parse of cfg file for dig failed");
        StiTraceForEnvision(buf);
        return(STISTATUS_ERROR);
    }

    if(processCFG(cfgfilename,"awg",PMap->chanToSlotPin[AWG_MAP].map,&num_chans)==STISTATUS_OK){
        strcpy(PMap->chanToSlotPin[5].name,"awg");
        PMap->chanToSlotPin[5].num_chans=num_chans;
    }
    else{
        sprintf(buf,"Frm GDT: Parse of cfg file for awg failed");
        StiTraceForEnvision(buf);
        return(STISTATUS_ERROR);
    }

    if(processCFG(cfgfilename,"dighs",PMap->chanToSlotPin[DIGHS_MAP].map,&num_chans)==STISTATUS_OK){
        strcpy(PMap->chanToSlotPin[6].name,"dighs");
        PMap->chanToSlotPin[6].num_chans=num_chans;
    }
    else{
        sprintf(buf,"Frm GDT: Parse of cfg file for dighs failed");
        StiTraceForEnvision(buf);
        return(STISTATUS_ERROR);
    }

    if(processCFG(cfgfilename,"awghs",PMap->chanToSlotPin[AWGHS_MAP].map,&num_chans)==STISTATUS_OK){
        strcpy(PMap->chanToSlotPin[7].name,"awghs");
        PMap->chanToSlotPin[7].num_chans=num_chans;
    }
    else{
        sprintf(buf,"Frm GDT: Parse of cfg file for awghs failed");
        StiTraceForEnvision(buf);
        return(STISTATUS_ERROR);
    }

    if(processCFG(cfgfilename,"dighr",PMap->chanToSlotPin[DIGHR_MAP].map,&num_chans)==STISTATUS_OK){
        strcpy(PMap->chanToSlotPin[8].name,"dighr");
        PMap->chanToSlotPin[8].num_chans=num_chans;
    }
    else{
        sprintf(buf,"Frm GDT: Parse of cfg file for dighr failed");
        StiTraceForEnvision(buf);
        return(STISTATUS_ERROR);
    }

    if(processCFG(cfgfilename,"awghr",PMap->chanToSlotPin[AWGHR_MAP].map,&num_chans)==STISTATUS_OK){
        strcpy(PMap->chanToSlotPin[9].name,"awghr");
        PMap->chanToSlotPin[9].num_chans=num_chans;
    }
    else{
        sprintf(buf,"Frm GDT: Parse of cfg file for awghr failed");
        StiTraceForEnvision(buf);
        return(STISTATUS_ERROR);
    }

    if(processCFG(cfgfilename,"hvvi",PMap->chanToSlotPin[HVVI_MAP].map,&num_chans)==STISTATUS_OK){
        strcpy(PMap->chanToSlotPin[10].name,"hvvi");
        PMap->chanToSlotPin[10].num_chans=num_chans;
    }
    else{
        sprintf(buf,"Frm GDT: Parse of cfg file for hvvi failed");
        StiTraceForEnvision(buf);
        return(STISTATUS_ERROR);
    }
    
    return(STISTATUS_OK);


}
STISTATUS processCFG(const char *cfgname, const char *driverId,CHANNEL_MAP *map,unsigned int *num)
{
FILE * pf = NULL;
unsigned short bp;
char string[1024];
char buffer[64];
unsigned short pnpb;
unsigned short board[128];
unsigned short bnum;
unsigned short b,p,l;
char * dummy;
char * temp;

    if ( ( pf = fopen (cfgname, "r") ) == NULL )
    {
        return STISTATUS_ERROR;
    }

    while (!feof(pf))
    {
        if ( fgets (string, 1024, pf) == NULL )
        {
            fclose (pf);
            return STISTATUS_ERROR;
        }

        bp=strlen(driverId);
            
        if(strncmp(driverId,string,bp)!=0)//Search for "driverId" entry in file
            continue;

        temp=&string[bp];
        pnpb=strtol(temp,&dummy,0); //Get number of pins per board
        if ( pnpb == 0 || pnpb > 64 )
        {
            fclose (pf);
            return STISTATUS_ERROR;
        }
        

        bnum = 0;

        while ( true )
        {
            board[bnum] = 0;
            temp=dummy;
            board[bnum]=strtol(temp,&dummy,0);//get a slot number
            if(!board[bnum]){
                    fclose (pf);
                    return STISTATUS_ERROR;
            }
   
            if (*dummy =='\0' || *dummy =='\n')
            {

                l = 0;

                for ( b = 0; b < bnum+1; b++ )
                    for ( p = 0; p < pnpb; p++ )
                    {
                        map[l].slot = board[b];
                        map[l].pin = p+1;
                        l++;
                    }
 
                *num=l;
		fclose(pf);
                return STISTATUS_OK;//BOB(l);
            
            }
            bnum++;
        }

        printf ("***************** YOU SHOULD NOT BE HERE!!!! ***************************\n");
        fclose (pf);
        return STISTATUS_ERROR;
    }

    fclose (pf);
    return STISTATUS_ERROR;

}


