#include <errno.h>
//#include <ieeefp.h>
#include <math.h>

#include "AwgHs/AwgHs.h"
#include "AwgHs/GAwgHs.h"
#include "AwgHs/AwgHsIDriver.h"
#include "AwgHs/AwgHsBoard.h"
#include "AwgHsIntf.h"
#include "GDTShared.h"

#define GDT_AWGHS_MAX_CHANS 2*6*4
#define GDT_AWGHS_MAX_SLOTS 84

AWGHS_FILTER lastFilterStatusChan[GDT_AWGHS_MAX_CHANS]={AWGHS_FILTER_LAST_ENUM};
AWGHS_FILTER lastFilterStatusPin[1024]={AWGHS_FILTER_LAST_ENUM};

AWGHS_RANGE lastRangeStatusChan[GDT_AWGHS_MAX_CHANS]={AWGHS_RANGE_LAST_ENUM};
AWGHS_RANGE lastRangeStatusPin[1024]={AWGHS_RANGE_LAST_ENUM};

AWGHS_OFFSET_REF lastReferenceStatus=AWGHS_OFFSET_REF_LAST_ENUM;

AWGHS_CONN_TYPE lastConnStatus=AWGHS_CONN_LAST_ENUM;
bool lastSysCoaxStatus=false;
bool lastUsrCoaxStatus=false;

AWGHS_CONN_TYPE lastConnStatusPin[1024]={AWGHS_CONN_LAST_ENUM};
AWGHS_CONN_TYPE lastConnStatusChan[GDT_AWGHS_MAX_CHANS]={AWGHS_CONN_LAST_ENUM};
bool lastSysCoaxStatusPin[1024]={false};
bool lastSysCoaxStatusChan[GDT_AWGHS_MAX_CHANS]={false};
bool lastUsrCoaxStatusPin[1024]={false};
bool lastUsrCoaxStatusChan[GDT_AWGHS_MAX_CHANS]={false};

AWGHS_CLKSEL lastClkSelStatus=AWGHS_CLKSEL_LAST_ENUM;

AWGHS_CLKSEL lastClkRefStatusPin[1024]={AWGHS_CLKSEL_LAST_ENUM};
AWGHS_CLKSEL lastClkRefStatusChan[GDT_AWGHS_MAX_CHANS]={AWGHS_CLKSEL_LAST_ENUM};

int lastFilterIndex=-1;
int lastRangeIndex=-1;
int lastReferenceIndex=-1;
int lastConnectIndex=-1;
int lastClkSelIndex=-1;
int lastClkRefIndex=-1;


float lastReferenceOffset=0;

StiAwgHs awghs;
AwgHsHardwareStatus* hs;
AwgHsHardwareStatus* sshs[GDT_AWGHS_MAX_SLOTS]={NULL};
ComboColor pinColor[1024]={COMBO_YELLOW}; 
GDTPinInfo lastFilterDisplay;
GDTPinInfo lastRangeDisplay;
GDTPinInfo lastConnDisplay;
GDTPinInfo lastClkRefDisplay;


Relay *outputRelays[8];

ComboBox *myFilterCombo=NULL;
ComboBox *myRangeCombo=NULL;
ComboBox *myReferenceCombo=NULL;
ComboBox *myConnectCombo=NULL;
ComboBox *myClkSelCombo=NULL;
ComboBox *myClkRefCombo=NULL;
ComboBox *myPinCombo=NULL;

unsigned short current_pgid=65535;
CHANNEL_MAP awghs_valid_chans[GDT_AWGHS_MAX_CHANS];
GDTPinInfo myPin;

void getAwgHsStoredState(void)
{
    printf("Entering GETAWGHSSTOREDSTATE\n");
    for(int slot=0; slot<GDT_AWGHS_MAX_SLOTS; slot++)
    {
        if(awghs.IsAwgHs(slot)){
            hs= ((StiAwgHsBoard*)awghs.GetBoard(slot))->GetHs();
            printf("In getAwgHsStoredState: Found board in slot=%d\n",slot);
            if(sshs[slot]==NULL)
                sshs[slot]=(AwgHsHardwareStatus*)malloc(sizeof(AwgHsHardwareStatus));
            memcpy(sshs[slot],hs,sizeof(AwgHsHardwareStatus));
        }
    }
}
///////////FILTER CONTROL
void PopulateFilterCombo(ComboBox *mc)
{
    myFilterCombo=mc;
    mc->appendToPullDown("22 MHZ");
    mc->appendToPullDown("10 MHZ");
    mc->appendToPullDown("Wideband");
    mc->appendToPullDown("NONE");
    mc->insertInPullDown();
}
#ifdef BOB
int getFilterStatus(void)
{
    hs = ((StiAwgHsBoard*)awghs.GetBoard(slot))->GetHs();
    if(hs->channelStatus[chan].filter==lastFilterStatus)
        return -1;

    lastFilterStatus=hs->channelStatus[chan].filter;
    return(hs->channelStatus[0].filter);
}
#endif

int getFilterPinStatus(GDTPinInfo pin)
{
unsigned short slot,StiPin;
unsigned long site;
unsigned short n_sites=SharedPinMapData::GetNumSites();
bool first_site=true,ret_minus_one=true,change_color=false, text_black=true;
ComboColor cc;
AWGHS_FILTER lf,ret;

    
    if( (lastFilterDisplay.type !=pin.type) ||
        (lastFilterDisplay.num!=pin.num) ){
            ret_minus_one=false;
            lastFilterDisplay=pin;
    }
    if(pin.type==GDT_PIN){
        lf=lastFilterStatusPin[pin.num];
        for(site=0; site<GDT_MAX_SITES; site++){
            if(SharedPinMapData::IsSiteActive(site)){
                slot=SharedPinMapData::GetPinSlot(pin.num, AWGHS_MAP, site);
                if(slot){
                    StiPin=SharedPinMapData::GetPinPin(pin.num, AWGHS_MAP, site);
                    hs = ((StiAwgHsBoard*)awghs.GetBoard(slot))->GetHs();
                    if(hs->channelStatus[StiPin-1].filter !=sshs[slot]->channelStatus[StiPin-1].filter){
                        text_black=false;
                        ret_minus_one=false;
                    }
                    if(first_site){
                        first_site=false;
                        if(hs->channelStatus[StiPin-1].filter!=lf){
                            lastFilterStatusPin[pin.num]=hs->channelStatus[StiPin-1].filter;
                            ret_minus_one=false;
                        }
                    }
                    else if(hs->channelStatus[StiPin-1].filter!=lastFilterStatusPin[pin.num])
                        change_color=true;     
                }
            }
        }
        ret=lastFilterStatusPin[pin.num];
        if(change_color)
            myFilterCombo->paintBoxGray();
        else
            myFilterCombo->paintBoxYellow();

        if(text_black)
            myFilterCombo->paintTextBlack();
        else
            myFilterCombo->paintTextRed();
    }

    else if(pin.type==GDT_CHAN)
    {
        slot=SharedPinMapData::GetChanSlot(pin.num, AWGHS_MAP);
        if(slot){
            StiPin=SharedPinMapData::GetChanPin(pin.num, AWGHS_MAP);
            hs = ((StiAwgHsBoard*)awghs.GetBoard(slot))->GetHs();
            if(hs->channelStatus[StiPin-1].filter!=lastFilterStatusChan[pin.num]){
                ret_minus_one=false;
                lastFilterStatusChan[pin.num]=hs->channelStatus[StiPin-1].filter;
            }
            myFilterCombo->paintBoxYellow();
            if(lastFilterStatusChan[pin.num] !=sshs[slot]->channelStatus[StiPin-1].filter)
                myFilterCombo->paintTextRed();
            else
                myFilterCombo->paintTextBlack();
            ret=lastFilterStatusChan[pin.num];
        }
    }



    if(ret_minus_one)
        return -1;

    return ret;

}
void writeNewFilter(int index)
{
AWGHS_FILTER filter=(AWGHS_FILTER)index;

    if(awghs.SetFilter(slot,chan+1,filter)==STISTATUS_ERROR)
        printf("FILTER ERROR\n");
//    lastFilterStatus=AWGHS_FILTER_LAST_ENUM;//Force new status
   
}
void writePinNewFilter(int index,GDTPinInfo pin)
{
AWGHS_FILTER filter=(AWGHS_FILTER)index;
unsigned long site;
unsigned short slot,StiPin,n_sites=SharedPinMapData::GetNumSites();

    if(pin.type==GDT_PIN){
        for(site=0; site<GDT_MAX_SITES; site++){
            if(SharedPinMapData::IsSiteActive(site)){
                slot=SharedPinMapData::GetPinSlot(pin.num, AWGHS_MAP, site);
                StiPin=SharedPinMapData::GetPinPin(pin.num, AWGHS_MAP, site);
                if(awghs.SetFilter(slot,StiPin,filter)==STISTATUS_ERROR)
                    printf("FILTER ERROR\n");
                lastFilterStatusPin[pin.num]=AWGHS_FILTER_LAST_ENUM;//Force new status
            }
        }
    }
    else if(pin.type==GDT_CHAN){
        slot=SharedPinMapData::GetChanSlot(pin.num, AWGHS_MAP);
        if(slot){
            StiPin=SharedPinMapData::GetChanPin(pin.num, AWGHS_MAP);
            if(awghs.SetFilter(slot,StiPin,filter)==STISTATUS_ERROR)
                printf("FILTER ERROR\n");
            else
                lastFilterStatusChan[pin.num]=AWGHS_FILTER_LAST_ENUM;//Force new status
        }
    }
   
}
///////////////RANGE CONTROL
////////////////////////////////
void PopulateRangeCombo(ComboBox *mc)
{
    myRangeCombo=mc;
    mc->appendToPullDown("V1");
    mc->appendToPullDown("mv250");
    mc->appendToPullDown("NONE");
    mc->insertInPullDown();
}
int getRangeStatus(GDTPinInfo pin)
{
unsigned short slot,StiPin;
unsigned long site;
unsigned short n_sites=SharedPinMapData::GetNumSites();
bool first_site=true,ret_minus_one=true,change_color=false, text_black=true;
ComboColor cc;
AWGHS_RANGE lf,ret;

    
    if( (lastRangeDisplay.type !=pin.type) ||
        (lastRangeDisplay.num!=pin.num) ){
            ret_minus_one=false;
            lastRangeDisplay=pin;
    }
    if(pin.type==GDT_PIN){
        lf=lastRangeStatusPin[pin.num];
        for(site=0; site<GDT_MAX_SITES; site++){
            if(SharedPinMapData::IsSiteActive(site)){
                slot=SharedPinMapData::GetPinSlot(pin.num, AWGHS_MAP, site);
                if(slot){
                    StiPin=SharedPinMapData::GetPinPin(pin.num, AWGHS_MAP, site);
                    hs = ((StiAwgHsBoard*)awghs.GetBoard(slot))->GetHs();
                    if(hs->channelStatus[StiPin-1].range !=sshs[slot]->channelStatus[StiPin-1].range){
                        text_black=false;
                        ret_minus_one=false;
                    }
                    if(first_site){
                        first_site=false;
                        if(hs->channelStatus[StiPin-1].range!=lf){
                            lastRangeStatusPin[pin.num]=hs->channelStatus[StiPin-1].range;
                            ret_minus_one=false;
                        }
                    }
                    else if(hs->channelStatus[StiPin-1].range!=lastRangeStatusPin[pin.num])
                        change_color=true;     
                }
            }
        }
        ret=lastRangeStatusPin[pin.num];
        if(change_color)
            myRangeCombo->paintBoxGray();
        else
            myRangeCombo->paintBoxYellow();

        if(text_black)
            myRangeCombo->paintTextBlack();
        else
            myRangeCombo->paintTextRed();
    }

    else if(pin.type==GDT_CHAN)
    {
        slot=SharedPinMapData::GetChanSlot(pin.num, AWGHS_MAP);
        if(slot){
            StiPin=SharedPinMapData::GetChanPin(pin.num, AWGHS_MAP);
            hs = ((StiAwgHsBoard*)awghs.GetBoard(slot))->GetHs();
            if(hs->channelStatus[StiPin-1].range!=lastRangeStatusChan[pin.num]){
                ret_minus_one=false;
                lastRangeStatusChan[pin.num]=hs->channelStatus[StiPin-1].range;
            }
            myRangeCombo->paintBoxYellow();
            if(lastRangeStatusChan[pin.num] !=sshs[slot]->channelStatus[StiPin-1].range)
                myRangeCombo->paintTextRed();
            else
                myRangeCombo->paintTextBlack();
            ret=lastRangeStatusChan[pin.num];
        }
    }



    if(ret_minus_one)
        return -1;

    return ret;

}
#ifdef BOB
void writeNewRange(int index)
{
AWGHS_RANGE range=(AWGHS_RANGE)index;

    if(awghs.SetRange(slot,chan+1,range)==STISTATUS_ERROR)
        printf("RANGE ERROR\n");
    lastRangeStatus=AWGHS_RANGE_LAST_ENUM;//Force new status

}
#endif
void writeNewRange(int index,GDTPinInfo pin)
{
AWGHS_RANGE range=(AWGHS_RANGE)index;
unsigned long site;
unsigned short slot,StiPin,n_sites=SharedPinMapData::GetNumSites();

    if(pin.type==GDT_PIN){
        for(site=0; site<GDT_MAX_SITES; site++){
            if(SharedPinMapData::IsSiteActive(site)){
                slot=SharedPinMapData::GetPinSlot(pin.num, AWGHS_MAP, site);
                StiPin=SharedPinMapData::GetPinPin(pin.num, AWGHS_MAP, site);
                if(awghs.SetRange(slot,StiPin,range)==STISTATUS_ERROR)
                    printf("RANGE ERROR\n");
                lastRangeStatusPin[pin.num]=AWGHS_RANGE_LAST_ENUM;//Force new status
            }
        }
    }
    else if(pin.type==GDT_CHAN){
        slot=SharedPinMapData::GetChanSlot(pin.num, AWGHS_MAP);
        if(slot){
            StiPin=SharedPinMapData::GetChanPin(pin.num, AWGHS_MAP);
            if(awghs.SetRange(slot,StiPin,range)==STISTATUS_ERROR)
                printf("RANGE ERROR\n");
            else
                lastRangeStatusChan[pin.num]=AWGHS_RANGE_LAST_ENUM;//Force new status
        }
    }
   
}
///////////REFERENCE CONTROL
////////////////////////////////
void PopulateReferenceCombo(ComboBox *mc)
{
    myReferenceCombo=mc;
    mc->appendToPullDown("LOCAL");
    mc->appendToPullDown("GND");
    mc->appendToPullDown("DUT A");
    mc->appendToPullDown("DUT B");
    mc->appendToPullDown("NONE");
    mc->insertInPullDown();
}
int getReferenceStatus()
{
float offset,units_offset;;
char buff[100];
char units[10];

    hs = ((StiAwgHsBoard*)awghs.GetBoard(slot))->GetHs();
    units_offset=offset=hs->channelStatus[chan].offset;

    if(hs->channelStatus[chan].reference==lastReferenceStatus)
    {
        if (lastReferenceStatus != AWGHS_OFFSET_REF_LOCAL)
            return -1;
        else if(offset==lastReferenceOffset)
            return -1;
        else
        {
            if((fabs(offset)>=1)||(offset==0) )
                strcpy(units,"v");
            else if(fabs(offset)<.001){
                strcpy(units,"uv");
                units_offset*=1000000;
            }
            else{
                strcpy(units,"mv");
                units_offset*=1000;
            }
                
            sprintf(buff,"%f\n",units_offset);
            strcat(buff,units);
            myReferenceCombo->writeText(buff);
            lastReferenceOffset=offset;
            return -1;
        }
    }
    if (hs->channelStatus[chan].reference == AWGHS_OFFSET_REF_LOCAL)
    {
        if((fabs(offset)>=1)||(offset==0) )
            strcpy(units,"v");
        else if(fabs(offset)<.001){
            strcpy(units,"uv");
            units_offset*=1000000;
        }
        else{
            strcpy(units,"mv");
            units_offset*=1000;
        }
                
        sprintf(buff,"%f\n",units_offset);
        strcat(buff,units);
        myReferenceCombo->writeText(buff);
        lastReferenceOffset=offset;
    }
    else if (lastReferenceStatus==AWGHS_OFFSET_REF_LOCAL)
        myReferenceCombo->hideText();

    lastReferenceStatus=hs->channelStatus[chan].reference;
    return(hs->channelStatus[0].reference);
}
void writeNewReference(int index)
{
AWGHS_OFFSET_REF ref=(AWGHS_OFFSET_REF)index;

    if(awghs.SetOffsetReference(slot,chan+1,ref)==STISTATUS_ERROR)
        printf("REFERENCE ERROR\n");
//    lastReferenceStatus=AWGHS_OFFSET_REF_LAST_ENUM;//Force new status
//BOB?????    myReferenceCombo->setIndex(getFilterStatus());
}
void validateReference(char * str, char * ebuf)
{
int len,i,j=0;
float val=1.2345;
char *end=NULL;
char buf[100];

    val=strtod(str,&end);
    if(val==0 &&(str==end))
    {
        strcpy(ebuf,"*CONVERT ERR*");
        return;
    }

    if(end)
    {
        if(len=strlen(end))
        {
            for(i=0; i<len;i++)
            {
                if(!isspace(end[i]))
                    buf[j++]=tolower(end[i]);
            }
            buf[j]='\0';
            if(!strcmp(buf,"uv"))
                val/=1000000;
            else if (!strcmp(buf,"mv"))
                val/=1000;
            else if(strcmp(buf,"v"))
            {
                strcpy(ebuf,"*UNITS ERR*");
                return;
            }
        }
    }

    if(fabs(val)> 1.5){
        strcpy(ebuf,"*RANGE ERR*");
        return;
    }
    if(awghs.SetOffset(slot,chan+1,(float)val)==STISTATUS_ERROR)
    {
        strcpy(ebuf,"*DRIVER ERR*");
        return;
    }
    lastReferenceOffset=val;
    strcpy(ebuf,"OK");
    return ;
}
////////CONNECT CONTROL///////
////////////////////////////////
void PopulateConnectCombo(ComboBox *mc)
{
    myConnectCombo=mc;
    mc->appendToPullDown("OUT A SE+");
    mc->appendToPullDown("OUT A SE-");
    mc->appendToPullDown("OUT A BAL");
    mc->appendToPullDown("OUT B SE+");
    mc->appendToPullDown("OUT B SE-");
    mc->appendToPullDown("OUT B BAL");
    mc->appendToPullDown("ABUS SE+");
    mc->appendToPullDown("ABUS SE-");
    mc->appendToPullDown("ABUS BAL");   mc->appendToPullDown("CAL");
    mc->appendToPullDown("CAL");
    mc->appendToPullDown("CAL");
    mc->appendToPullDown("SYS COAX");
    mc->appendToPullDown("USER COAX");
    mc->appendToPullDown("NONE");
    mc->insertInPullDown();
}
/* Need to return -1 so that ComboBox will not update. Otherwise, while
 *  user is holding down new combo box setting, the update status will
 * change his selection
*/
int getConnectStatus(GDTPinInfo pin)
{
unsigned short slot,StiPin;
unsigned long site;
unsigned short n_sites=SharedPinMapData::GetNumSites();
bool first_site=true,ret_minus_one=true,change_color=false, text_black=true;
ComboColor cc;
AWGHS_CONN_TYPE lconnection,ret, switch_conn;
bool lsys, lusr;
int i;


    if( (lastConnDisplay.type !=pin.type) ||
        (lastConnDisplay.num!=pin.num) ){
            ret_minus_one=false;
            lastConnDisplay=pin;
    }
    if(pin.type==GDT_PIN){
        lconnection=lastConnStatusPin[pin.num];
        lsys=lastSysCoaxStatusPin[pin.num];
        lusr=lastUsrCoaxStatusPin[pin.num];
        for(site=0; site<GDT_MAX_SITES; site++){
            if(SharedPinMapData::IsSiteActive(site)){
                slot=SharedPinMapData::GetPinSlot(pin.num, AWGHS_MAP, site);
                if(slot){
                    StiPin=SharedPinMapData::GetPinPin(pin.num, AWGHS_MAP, site);
                    hs = ((StiAwgHsBoard*)awghs.GetBoard(slot))->GetHs();
                    if( (hs->channelStatus[StiPin-1].connection!=sshs[slot]->channelStatus[StiPin-1].connection) ||
                        (hs->channelStatus[StiPin-1].sysCoaxConnected!=sshs[slot]->channelStatus[StiPin-1].sysCoaxConnected)||
                        (hs->channelStatus[StiPin-1].usrCoaxConnected!=sshs[slot]->channelStatus[StiPin-1].usrCoaxConnected) ){
                            text_black=false;
                            ret_minus_one=false;
                    }
                    if(first_site){
                        first_site=false;
                        if(hs->channelStatus[StiPin-1].connection!=lconnection){
                            lastConnStatusPin[pin.num]=hs->channelStatus[StiPin-1].connection;
                            ret_minus_one=false;
                        }
                        if(hs->channelStatus[StiPin-1].sysCoaxConnected!=lsys){
                            lastSysCoaxStatusPin[pin.num]=hs->channelStatus[StiPin-1].sysCoaxConnected;
                            ret_minus_one=false;
                        }
                        if(hs->channelStatus[StiPin-1].usrCoaxConnected!=lusr){
                            lastUsrCoaxStatusPin[pin.num]=hs->channelStatus[StiPin-1].usrCoaxConnected;
                            ret_minus_one=false;
                        }
                    }
                    else{
                        if(hs->channelStatus[StiPin-1].connection!=lastConnStatusPin[pin.num])
                            change_color=true;  
                        if(hs->channelStatus[StiPin-1].sysCoaxConnected!=lastSysCoaxStatusPin[pin.num])
                            change_color=false;
                        if(hs->channelStatus[StiPin-1].usrCoaxConnected!=lastUsrCoaxStatusPin[pin.num])
                            change_color=false;
                    }//first site
                }//slot
            }//site active
        }//for
        ret=lastConnStatusPin[pin.num];
    }//GDT_PIN

    else if(pin.type==GDT_CHAN){
        lconnection=lastConnStatusChan[pin.num];
        lsys=lastSysCoaxStatusChan[pin.num];
        lusr=lastUsrCoaxStatusChan[pin.num];

        slot=SharedPinMapData::GetChanSlot(pin.num, AWGHS_MAP);
        if(slot){
            StiPin=SharedPinMapData::GetChanPin(pin.num, AWGHS_MAP);
            hs = ((StiAwgHsBoard*)awghs.GetBoard(slot))->GetHs();

            if(hs->channelStatus[StiPin-1].connection!=lconnection){
                lastConnStatusChan[pin.num]=hs->channelStatus[StiPin-1].connection;
                ret_minus_one=false;
            }
            if(hs->channelStatus[StiPin-1].sysCoaxConnected!=lsys){
                lastSysCoaxStatusChan[pin.num]=hs->channelStatus[StiPin-1].sysCoaxConnected;
                ret_minus_one=false;
            }
            if(hs->channelStatus[StiPin-1].usrCoaxConnected!=lusr){
                lastUsrCoaxStatusChan[pin.num]=hs->channelStatus[StiPin-1].usrCoaxConnected;
                ret_minus_one=false;
            }


            if((hs->channelStatus[StiPin-1].connection!=sshs[slot]->channelStatus[StiPin-1].connection)||
               (hs->channelStatus[StiPin-1].sysCoaxConnected!=sshs[slot]->channelStatus[StiPin-1].sysCoaxConnected) ||
               (hs->channelStatus[StiPin-1].usrCoaxConnected!=sshs[slot]->channelStatus[StiPin-1].usrCoaxConnected) )
                    text_black=false;
        }//slot
        ret=lastConnStatusChan[pin.num];
    }// pin.type

    if(change_color)
        myConnectCombo->paintBoxGray();
    else
        myConnectCombo->paintBoxYellow();

    if(text_black)
        myConnectCombo->paintTextBlack();
    else
        myConnectCombo->paintTextRed();
    
    if(!ret_minus_one){
        for(i=0;i<8;i++)
            outputRelays[i]->openRelay();
        if(pin.type==GDT_PIN)
            switch_conn=lastConnStatusPin[pin.num];
        else if(pin.type==GDT_CHAN)
            switch_conn=lastConnStatusChan[pin.num];
        switch(switch_conn)
        {
          case AWGHS_CONN_DUT_SE_P_A:
            outputRelays[4]->closeRelay();
            break;
          case AWGHS_CONN_DUT_SE_N_A:
            outputRelays[5]->closeRelay();
            break;
          case AWGHS_CONN_DUT_DIFF_A :
            outputRelays[4]->closeRelay();
            outputRelays[5]->closeRelay();
            break;
          case AWGHS_CONN_DUT_SE_P_B:
            outputRelays[6]->closeRelay();
            break;
          case AWGHS_CONN_DUT_SE_N_B:
            outputRelays[7]->closeRelay();
            break;
          case AWGHS_CONN_DUT_DIFF_B :
            outputRelays[6]->closeRelay();
            outputRelays[7]->closeRelay();
            break;
          case AWGHS_CONN_ABUS_SE_P:
            outputRelays[2]->closeRelay();
            break;
          case AWGHS_CONN_ABUS_SE_N :
            outputRelays[3]->closeRelay();
            break;
          case AWGHS_CONN_ABUS_DIFF:
            outputRelays[2]->closeRelay();
            outputRelays[3]->closeRelay();
            break;
          case AWGHS_CONN_CF_SE_P:
            break;
          case AWGHS_CONN_CF_SE_N:
            break;
          case AWGHS_CONN_CF_DIFF:
            break;
          case AWGHS_CONN_COAX_SYS :
            outputRelays[0]->closeRelay();
            break;
          case AWGHS_CONN_COAX_USR:
            outputRelays[0]->closeRelay();
            outputRelays[1]->closeRelay();
            break;
          case AWGHS_CONN_NONE :
            for(i=0;i<8;i++)
                outputRelays[i]->openRelay();
            break;
          default:
            break;
        }// Switch

        if(pin.type==GDT_PIN){
            if(lastSysCoaxStatusPin[pin.num])
                outputRelays[0]->closeRelay();
            if(lastUsrCoaxStatusPin[pin.num])
                outputRelays[1]->closeRelay();
        }
        else if(pin.type==GDT_CHAN){
            if(lastSysCoaxStatusChan[pin.num])
                outputRelays[0]->closeRelay();
            if(lastUsrCoaxStatusChan[pin.num])
                outputRelays[1]->closeRelay();
        }


        mC->setAllChanged();
        mC->update();
    }// if ret_minus_one
    
    if(ret_minus_one)
        return -1;
    else
        return ret;

}
#ifdef BOB
void writeNewConnection(int index)
{
AWGHS_CONN_TYPE type=(AWGHS_CONN_TYPE)index;

    if(awghs.Connect(slot,chan+1,type)==STISTATUS_ERROR)
        printf("CONNECTION Error\n");
    lastConnStatus=(AWGHS_CONN_TYPE)-1;//Force redrawing of relays
    
}
#endif
void writeNewConnection(int index,GDTPinInfo pin)
{
AWGHS_CONN_TYPE type=(AWGHS_CONN_TYPE)index;
unsigned long site;
unsigned short slot,StiPin,n_sites=SharedPinMapData::GetNumSites();

    if(pin.type==GDT_PIN){
        for(site=0; site<GDT_MAX_SITES; site++){
            if(SharedPinMapData::IsSiteActive(site)){
                slot=SharedPinMapData::GetPinSlot(pin.num, AWGHS_MAP, site);
                if(slot){
                    StiPin=SharedPinMapData::GetPinPin(pin.num, AWGHS_MAP, site);
                    if(awghs.Connect(slot,StiPin,type)==STISTATUS_ERROR)
                        printf("RANGE ERROR\n");
                    lastConnStatusPin[pin.num]=AWGHS_CONN_LAST_ENUM;//Force new status
                }
            }
        }
    }
    else if(pin.type==GDT_CHAN){
        slot=SharedPinMapData::GetChanSlot(pin.num, AWGHS_MAP);
        if(slot){
            StiPin=SharedPinMapData::GetChanPin(pin.num, AWGHS_MAP);
            if(awghs.Connect(slot,StiPin,type)==STISTATUS_ERROR)
                printf("RANGE ERROR\n");
            else
                lastConnStatusChan[pin.num]=AWGHS_CONN_LAST_ENUM;//Force new status
        }
    }
   
}
///////////// CLK SRC CONTROL
////////////////////////////////
void PopulateClkSrcCombo(ComboBox * mc)
{
    myClkSelCombo=mc;
    mc->appendToPullDown("EXT COAX");
    mc->appendToPullDown("EXT DUT");
    mc->appendToPullDown("mhz100 fixed");
    mc->appendToPullDown("mhz80 fixed");
    mc->appendToPullDown("mhz66 fixed");
    mc->appendToPullDown("NONE");
    mc->appendToPullDown("Smpl Rate <dexpr>");
    mc->insertInPullDown();
}
int getClkSrcStatus(void)
{
AWGHS_CLKSEL stat;

    hs = ((StiAwgHsBoard*)awghs.GetBoard(slot))->GetHs();
    if(hs->awgHsStatus.clockSelect==lastClkSelStatus)
        return -1;

    stat=hs->awgHsStatus.clockSelect;
    lastClkSelStatus=stat;
    if(stat<AWGHS_CLKSEL_REF_DUT)
        return(stat);
    else if(stat>AWGHS_CLKSEL_REF_SYNC_8)
        return(stat-AWGHS_CLKSEL_FIXED_100M+2);
    else if(stat==AWGHS_CLKSEL_REF_DDS)
        return 6;
    else
        return -1;
}
void writeClkSel(int index)
{
AWGHS_CLKSEL sel;

    if(index<2)
        sel=(AWGHS_CLKSEL)index;
    else if(index<6)
        sel=(AWGHS_CLKSEL)(index-2+AWGHS_CLKSEL_FIXED_100M);
    else if(index==6)
        sel=AWGHS_CLKSEL_REF_DDS;
    else{
       printf("Received bad CLK command\n");
       return;}

printf("CLK index=%d sel=%d\n",index,sel);
    if(awghs.SelectClock(slot,sel)==STISTATUS_ERROR)
        printf("SETCLOCK error\n");
    lastClkSelStatus=sel;

}

/////////////CLK REFERENCE CONTROL
////////////////////////////////
void PopulateClkRefCombo(ComboBox * mc)
{
    myClkRefCombo=mc;
    mc->appendToPullDown("DUT");
    mc->appendToPullDown("DDS");
    mc->appendToPullDown("SYNC1");
    mc->appendToPullDown("SYNC2");
    mc->appendToPullDown("SYNC3");
    mc->appendToPullDown("SYNC4");
    mc->appendToPullDown("SYNC5");
    mc->appendToPullDown("SYNC6");
    mc->appendToPullDown("SYNC7");
    mc->appendToPullDown("SYNC8");
    mc->appendToPullDown("NONE");
    mc->insertInPullDown();
}
#ifdef BOB
int getClkRefStatus(void)
{
AWGHS_CLKSEL stat;

    hs = ((StiAwgHsBoard*)awghs.GetBoard(slot))->GetHs();
    if(hs->awgHsStatus.clockSelect==lastClkRefStatus)
        return -1;

    stat=hs->awgHsStatus.clockSelect;
    if( ((stat>AWGHS_CLKSEL_EXT_DUT)&&(stat<AWGHS_CLKSEL_FIXED_100M))||
          stat==AWGHS_CLKSEL_NONE)
    {
        lastClkRefStatus=stat;
        if(stat==AWGHS_CLKSEL_NONE)
            return 10;
        else
            return(stat-AWGHS_CLKSEL_EXT_DUT);
    }
    else
        return -1;
}
#endif
int getClkRefStatus(GDTPinInfo pin)
{
AWGHS_CLKSEL stat, lf,ret;
unsigned short slot,StiPin;
unsigned long site;
unsigned short n_sites=SharedPinMapData::GetNumSites();
bool first_site=true,ret_minus_one=true,change_color=false, text_black=true;

    
    if( (lastClkRefDisplay.type !=pin.type) ||
        (lastClkRefDisplay.num!=pin.num) ){
            ret_minus_one=false;
            lastClkRefDisplay=pin;
    }

    if(pin.type==GDT_PIN){
        lf=lastClkRefStatusPin[pin.num];
        for(site=0; site<GDT_MAX_SITES; site++){
            if(SharedPinMapData::IsSiteActive(site)){
                slot=SharedPinMapData::GetPinSlot(pin.num, AWGHS_MAP, site);
                if(slot){
                    StiPin=SharedPinMapData::GetPinPin(pin.num, AWGHS_MAP, site);
                    hs = ((StiAwgHsBoard*)awghs.GetBoard(slot))->GetHs();
                    if(hs->awgHsStatus.clockSelect !=sshs[slot]->awgHsStatus.clockSelect){
                        text_black=false;
                        ret_minus_one=false;
                    }
                    if(first_site){
                        first_site=false;
                        if(hs->awgHsStatus.clockSelect!=lf){
                            lastClkRefStatusPin[pin.num]=hs->awgHsStatus.clockSelect;
                            ret_minus_one=false;
                        }
                    }
                    else if(hs->awgHsStatus.clockSelect!=lastClkRefStatusPin[pin.num])
                        change_color=true;     
                }
            }
        }
        if( ((lastClkRefStatusPin[pin.num]>AWGHS_CLKSEL_EXT_DUT)&&(lastClkRefStatusPin[pin.num]<AWGHS_CLKSEL_FIXED_100M))||
          lastClkRefStatusPin[pin.num]==AWGHS_CLKSEL_NONE)
        {
            if (lastClkRefStatusPin[pin.num]==AWGHS_CLKSEL_NONE)
                ret=(AWGHS_CLKSEL)10;
            else
                ret=(AWGHS_CLKSEL)(lastClkRefStatusPin[pin.num]-AWGHS_CLKSEL_REF_DUT);
        }
        else
            ret_minus_one=true;
        if(change_color)
            myClkRefCombo->paintBoxGray();
        else
            myClkRefCombo->paintBoxYellow();

        if(text_black)
            myClkRefCombo->paintTextBlack();
        else
            myClkRefCombo->paintTextRed();
    }

    else if(pin.type==GDT_CHAN)
    {
        slot=SharedPinMapData::GetChanSlot(pin.num, AWGHS_MAP);
        if(slot){
            StiPin=SharedPinMapData::GetChanPin(pin.num, AWGHS_MAP);
            hs = ((StiAwgHsBoard*)awghs.GetBoard(slot))->GetHs();
            if(hs->awgHsStatus.clockSelect!=lastClkRefStatusChan[pin.num]){
                ret_minus_one=false;
                lastClkRefStatusChan[pin.num]=hs->awgHsStatus.clockSelect;
            }
            myClkRefCombo->paintBoxYellow();
            if(lastClkRefStatusChan[pin.num] !=sshs[slot]->awgHsStatus.clockSelect)
                myClkRefCombo->paintTextRed();
            else
                myClkRefCombo->paintTextBlack();

            if( ((lastClkRefStatusChan[pin.num]>AWGHS_CLKSEL_EXT_DUT)&&(lastClkRefStatusChan[pin.num]<AWGHS_CLKSEL_FIXED_100M))||
                  lastClkRefStatusChan[pin.num]==AWGHS_CLKSEL_NONE)
            {
                if (lastClkRefStatusChan[pin.num]==AWGHS_CLKSEL_NONE)
                    ret=(AWGHS_CLKSEL)10;
                else
                    ret=(AWGHS_CLKSEL)(lastClkRefStatusChan[pin.num]-AWGHS_CLKSEL_REF_DUT);
            }
        else
            ret_minus_one=true;
        }
    }



    if(ret_minus_one)
        return -1;

    return ret;

}
void writeClkRef(int index, GDTPinInfo pin)
{
AWGHS_CLKSEL sel;
unsigned long site;
unsigned short slot,n_sites=SharedPinMapData::GetNumSites();

    printf("In writeClkRef\n");
    if(index==10)
        sel=AWGHS_CLKSEL_NONE;
    else
        sel=(AWGHS_CLKSEL)(index+AWGHS_CLKSEL_REF_DUT);

    if(pin.type==GDT_PIN){
        for(site=0; site<GDT_MAX_SITES; site++){
            if(SharedPinMapData::IsSiteActive(site)){
                slot=SharedPinMapData::GetPinSlot(pin.num, AWGHS_MAP, site);
                if(awghs.SelectClock(slot,sel)==STISTATUS_ERROR)
                    printf("SETCLOCKREF error\n");
                lastClkRefStatusPin[pin.num]=AWGHS_CLKSEL_LAST_ENUM;//Force new status
            }
        }
    }
    else if(pin.type==GDT_CHAN){
        slot=SharedPinMapData::GetChanSlot(pin.num, AWGHS_MAP);
        if(slot){
            if(awghs.SelectClock(slot,sel)==STISTATUS_ERROR)
                printf("SETCLOCKREF error\n");
            lastClkRefStatusChan[pin.num]=AWGHS_CLKSEL_LAST_ENUM;//Force new status
        }
    }



}

static unsigned long first_chan_index=0;
//////////////////////PIN select control
void PopulatePinCombo(ComboBox *mc)
{
char buf[100];

    myPinCombo=mc;
    printf("In PopulatePinCombo, num_pins=%d\n",SharedPinMapData::GetNumPins());
    for(unsigned short i=0; i<(unsigned short)SharedPinMapData::GetNumPins(); i++){
        if(SharedPinMapData::IsInstrument(i,evAWGHS)){
            SharedPinMapData::GetPinName(i,buf);
            mc->appendToPullDown(buf);
            first_chan_index++;
        }
        else
            printf("No evAWGHS instruments in pinmap. evAWGHS=%d\n",evAWGHS);
    }
//    mc->insertInPullDown();

}
static unsigned long index_to_chan[GDT_AWGHS_MAX_CHANS];

void InitChans(void)
{
unsigned long max_chans,i, cur_index=first_chan_index;
unsigned short slot,pin;
char buf[100];

    lastFilterDisplay.type=GDT_INVALID;
    lastRangeDisplay.type=GDT_INVALID;
    lastConnDisplay.type=GDT_INVALID;
    lastClkRefDisplay.type=GDT_INVALID;
    max_chans=SharedPinMapData::GetMaxChans(AWGHS_MAP);
    for(i=0; i<max_chans; i++){
        slot=SharedPinMapData::GetChanSlot(i,AWGHS_MAP);
        if(awghs.IsAwgHs(slot)){
           awghs_valid_chans[i].slot=slot;
           awghs_valid_chans[i].pin=SharedPinMapData::GetChanPin(i,AWGHS_MAP);
           printf("AWGHS chan %d is valid. slot=%d pin=%d\n",i+1,slot, awghs_valid_chans[i].pin);
           index_to_chan[cur_index-first_chan_index]=i;
           sprintf(buf,"Chan %d",i+1);
           myPinCombo->appendToPullDown(buf);
           cur_index++;
        }
        else{
           awghs_valid_chans[i].slot=0;
           awghs_valid_chans[i].pin=0;
        }
    }
    myPinCombo->insertInPullDown();

}

void getCurrentPin(GDTPinInfo *pin)
{
//    printf("In getCurrentPin: pin=%lx myPin.type=%d myPinNum=%d\n",pin,myPin.type,myPin.num);
    pin->type=myPin.type;
    pin->num=myPin.num;
}
void writeNewPin(int x)
{
//unsigned long pin=SharedPinMapData::GetNumPins();

    if(x<first_chan_index){
        myPin.type=GDT_PIN;
        myPin.num=x;
    }
    else{
        myPin.type=GDT_CHAN;
        myPin.num=x-first_chan_index;
    }

    printf("FRM newPin: x=%d pin=%d\n",x,myPin.num);
}
