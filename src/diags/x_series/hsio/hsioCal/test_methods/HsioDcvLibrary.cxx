//
// HsioDcvLibrary.cxx
// Kurt R. Bunce
// Oct 5, 2009
// 
// A place for the small stuff to avoid adding to the clutter of soft links
// 

#include "HsioDcvLibrary.hxx"
#include "include/VX6/FX1_diagRegInfo.hxx"
#include <string>                   // for std::string
#include "HsioBoardCalData.hxx"
#include <set>
#include "tm_globals.hxx"
#include "include/etic/EVe_TestPins.hxx"
#include "include/etic/EVe_VoltagePs.hxx"
#include "include/etic/EVe_WriteFloat.hxx"
#include "include/gpib.hxx"
#include "include/etic/EVe_VXControl.hxx"
#include "include/hp34401a.hxx"
#include "include/etic/EVe_WriteInt.hxx"
#include "include/etic/EVe_VoltageAdc.hxx"
#include "include/etic/EVe_VoltageCalibrator.hxx"
#include "include/etic/EVe_VoltagePmu.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"
#include "UnisonDriver.h"

#include "IDrivers/InitTester.h"//GetIDriverPointer(TH_SLOT_HSIO)
#include "support_lib/include/xs/XS_Utilities.h"  //for XS_VerifyPinGroup
#include "system/diag/SYSTEMDiag.h"             // for UTL_SYSTEMDIAG
#include "DcvDlogControl.h"             // for DCV::DcvDlogControl::GetDlogLevel()
#include "DcvSync.h"
#include "UDSDiagSupport.h"  //For UDS Diag Support Lib
#include <HsioCtrl.h>

#include <sstream>

// static long HSIO_FIRST_CHAN_XS = 5357;  //__HACK__  first x-series HSIO pin 

void
XS_N_EVe_VerifyPinGroup(EV_Pgid pg)
{
	XS_VerifyPinGroup(pg) ; //TPA Lib cache
	EVe_VerifyPinGroup(pg) ; //utlrt pinML cache
}
HsioPinGroupFilter::~HsioPinGroupFilter()
{
	ev_PG_Deallocate((int) m_pg);
    for (pg_map::iterator it = m_wire.begin(); it != m_wire.end(); ++it)
        ev_PG_Deallocate ((int) it->second);
}
// extern "C" UTL_DRIVER* get_hsio_driver_instance () ;
HsioPinGroupFilter::HsioPinGroupFilter(EV_Pgid source, int granularity)
{

//cout << "HsioPinGroupFilter constructor - granularity = " << granularity << endl;
    int chan ;
    int firstHsioRes = UTL_GetFirstHsioResource();
    int lastHsioRes = UTL_GetLastHsioResource();

    EV_Pgid pin;
    evPinIterator pinInfo(source);
    UTL_RESOURCE_MANAGER* utlRM = UTL_RESOURCE_MANAGER::instance();
    std::set<int> chSet;
    m_pg = ev_PG_Allocate(BASE_SHMINFO);

    // HSIO_DRIVER* hsio = (HSIO_DRIVER*)get_hsio_driver_instance () ;
    // int firstRes, lastRes ;
    // m_pg.Clear();
    // hsio->GetNumResources(firstRes, lastRes);

//cout << "HSIO enum: firstChan "  << firstHsioRes << " lastChan " << lastHsioRes << endl ;
    
    // sorted listed of Tester channel numbers of the first wire 
    for (pin = pinInfo.Next(); !pinInfo.Done(); pin = pinInfo.Next())  //Check group.
    {
        chan = pin.GetTCResource();
//cout << "Resource/chan #" << chan;
#if 0
        if (utlRM->IsResourceInstalled(chan) /* && (chan >= firstHsioRes) && (chan <= lastHsioRes) */ )
#else
#endif
	{
            int grain = (chan - firstHsioRes ) >> granularity;

            if (chSet.find(grain) == chSet.end())
                m_pg += pin; // .UnionEquals(pin);

            chSet.insert(grain);
//cout << ", name = " << utlRM->GetResourceName(chan) << " grain #" << grain << endl;
        }
    }
    m_mask = ~0 << granularity;
    XS_N_EVe_VerifyPinGroup(m_pg); //loads pingroup to hardware
}
HsioPinGroupFilter::pg_map HsioPinGroupFilter::m_tch;

EV_Pgid HsioPinGroupFilter::ToPin (int tcn)
{
    if (!m_tch.size())
    {
         
            evPinIterator pinInfo(ev_PG_PinName_To_Pin("ALL_serdes"));
        for (EV_Pgid pin = pinInfo.Next(); !pinInfo.Done(); pin = pinInfo.Next())
           m_tch[pin.GetTCResource()] = pin;
    }
    tr_assert(m_tch.size());
    return m_tch[tcn];
}
EV_Pgid HsioPinGroupFilter::ForceWire(int wire)
{
    pg_map::iterator it = m_wire.find(wire);
    int firstHsioRes = UTL_GetFirstHsioResource();

    if (it != m_wire.end())
        return it->second;
    EV_Pgid pin, ret = ev_PG_Allocate(BASE_SHMINFO);
    evPinIterator pinInfo(m_pg);

    for (pin = pinInfo.Next(); !pinInfo.Done(); pin = pinInfo.Next())
      ret += ToPin(((pin.GetTCResource() - firstHsioRes ) & m_mask) + wire + firstHsioRes);

    XS_N_EVe_VerifyPinGroup(ret); //loads pingroup to hardware
    return m_wire[wire] = ret;
}
int hsioTcn2wire (int tcn)
{
  int firstHsioRes = UTL_GetFirstHsioResource();

  return (tcn - firstHsioRes ) & 0x1f;
}
int hsioTcn2slot (int tcn)
{

	UTL_RESOURCE_MANAGER *utl = UTL_RESOURCE_MANAGER::instance();
	int slot, dPin;
	utl->GetSlotAndChannel(tcn, slot, dPin);
  return(slot);
  /*
    MISSING // this table needs to be in a central place until the resource bug gets fixed
    const int slotTable[] = {13, 21, 45, 53, 77, 85, 109, 117};
    int firstHsioRes = UTL_GetFirstHsioResource();

    tcn -= firstHsioRes ;

    return slotTable[tcn / HSIO_INST_PIN_QTY];
    // return (isPhxTH())? ( tcn / HSIO_INST_PIN_QTY ) :slotTable[tcn / HSIO_INST_PIN_QTY];
    */

}

bool HsioDcvPoll (reg_names reg, EV_Pgid pg, int mask, int expect, double timeout, const char *msg)
{
    EV_Pgid pin;
    evPinIterator pinInfo(pg);
    bool ok = true;

    for (pin = pinInfo.Next(); !pinInfo.Done(); pin = pinInfo.Next())
        if (ok){
			int Tch =  pin.GetTCResource(1);
            ok = HsioBoardCalData::HsioDcvPoll(reg, Tch, mask, expect, timeout, msg);
		}
    return ok;
}

// if the hsioChan is a driver channel then return true, otherwize return false
bool isDriverChannel(int32 hsioChan){

	UTL_RESOURCE_MANAGER *utl = UTL_RESOURCE_MANAGER::instance();
	int slot, dPin;
	utl->GetSlotAndChannel(hsioChan, slot, dPin);

	return (!(dPin & 0x2)); // return true if 0,1,4,5,8,9

	//	int pinNumOnThisInst = (hsioInstPin - (hsioInstPin & 0xE0)) +1; // the pin number is within 1 to 32
	//	return (((pinNumOnThisInst & 0x3)==1)||(pinNumOnThisInst & 0x3)==2); // return true if 1,2,5,6,9,10
}
// if the channel is the first channel in this fmt then return true
// otherwise return false.
bool isFirstChannelFmt(int32 hsioChan, RegFormatType fmt){
  
  int firstHsioRes = UTL_GetFirstHsioResource();

  int32 hsioInstPin =  hsioChan - firstHsioRes ; //0..255
	int pinNumOnThisInst = (hsioInstPin - (hsioInstPin & 0xE0)); // the pin number is within 0 to 31

	switch (fmt){
	case REGFMT02:
		return ((pinNumOnThisInst & 0xE1)==0);  // return true if 0,2,4,6,8,10,12,14,16,18,20,22,24,26,28,30
		break;
	case REGFMT04:
		return ((pinNumOnThisInst & 0xE3)==0);  // return true if 0,4,8,12,16,20,24,28
		break;
	case REGFMT08:
		return ((pinNumOnThisInst & 0xE7)==0);  // return true if 0,8,16,24
		break;
	case REGFMT16:
		return ((pinNumOnThisInst & 0xEF)==0);  // return true if 0 or 16
		break;
	case REGFMT32:
		return ((pinNumOnThisInst & 0xFF)==0);  // return true if 0
		break;	}

        return(false);  //Added to satisfy compiler
}

// return: pin number on the Card (from 1-32) 
int 
getPinNumberOnCard(int32 hsioChan)
{
	UTL_RESOURCE_MANAGER *utl = UTL_RESOURCE_MANAGER::instance();
	int slot, dPin;
	utl->GetSlotAndChannel(hsioChan, slot, dPin);
	return(dPin+1);
}


int 
getHsioCardNum(int hsioChan)
{
	UTL_RESOURCE_MANAGER *utl = UTL_RESOURCE_MANAGER::instance();
	int slot, dPin;
	utl->GetSlotAndChannel(hsioChan, slot, dPin);
	return slot ;
}


// getDigitalSlotNum(int32 hsioChan)
// input: hsioChan (from 12045 to 12300)
// return: the actual digital slot number.
int getDigitalSlotNum(int hsioChan){

	UTL_RESOURCE_MANAGER *utl = UTL_RESOURCE_MANAGER::instance();
	int slot, dPin;
	utl->GetSlotAndChannel(hsioChan, slot, dPin);
	return (slot);
}

// return true if the reg is found.
// get the register name string and the mask.
boolean getReginfo(reg_names reg, char *regName_str, int32 *mask, int32 *wr_protect_bits)
{
	///DiagRegInfo*  p=regInfo;
	const DiagRegInfo*  p;
	DiagRegInfoIterator iter;
	for (p = iter.startLoop(); p; p = iter.nextNode()) { 
		if(reg==p->regId){
			strcpy(regName_str, p->name);
			*mask=(p->read_mask)&(p->write_mask);
			*wr_protect_bits=p->wr_protect_bits;
			return (true);
		}
	}
	return(false);
}
	
//getChanNum(int32 hsioChan)
// input: hsioChan (from 12045 to 12300)
// return: Channel number on the on the system (from 0-255) 
int getChanNum(int32 hsioChan){
    int firstHsioRes = UTL_GetFirstHsioResource();
    int32 hsioInstPin =  hsioChan - firstHsioRes ; //0..255
   return(hsioInstPin);
}


#define BSCNT    0x14 // Burst cnt 
#define BSDRINDH 0x15 // index (25:16)
#define BSDRINDL 0x16 // index (15:0)
#define BSDRDATA 0x17 // SDRam data
#define BCHANID  0x18 // chan select
#define BBCHCTL  0x19 // Channel Enable selection by hardware control register.

// Input: Slot Number, (channel number, 0~31), pointer to data array, Start Index, length of data
bool BurstReadSDRAM(unsigned int slot, unsigned int ch, STEPREG*  burstData, unsigned int StartIndx, unsigned int dataLen, EV_Pgid currPinId){
	int done = 0, acqBurstLen= dataLen, burstLen;
	unsigned short *reg_ptr, current_pinlist;
	StiHsio *hsio;
	hsio = (StiHsio *)GetIDriverPointer(TH_SLOT_HSIO);	
	char dbgMsg[128];
	bool bstat = true ;
	int32 errval, *errptr = &errval;

	if ( false == waitForBpestBusy(currPinId, BPEST_ANY_BUSY) ) {
		printf("in BurstReadSDRAM, 1st test for bpest busy fails");
		bstat = false ;
	}

	reg_ptr = &current_pinlist;
	hsio->ReadRegister(slot, BCHANID, reg_ptr, true); // save current selected channel
	hsio->WriteRegister(slot, BBCHCTL, 0x2); // bit 0 must be set to "0"
	hsio->WriteRegister(slot, BCHANID, ch); // select the channel
	hsio->WriteRegister(slot, BSDRINDH, ((StartIndx & 0x3ff0000)>>16) ); //Set the address of the SDRAM to read back from  (25:16)
	hsio->WriteRegister(slot, BSDRINDL, StartIndx & 0xffff ); //Set the address of the SDRAM to read back from  (15:0)
	
	while ((acqBurstLen > 0)&&(bstat==true)){
		if (acqBurstLen>1024)
			burstLen=1024;
		else
			burstLen=acqBurstLen;
				
		unsigned short dataRead[burstLen*2];   

		hsio->WriteRegister(slot, BSCNT , burstLen-1); // setup burst count ...-1??
		if ( false == waitForBpestBusy(currPinId, BPEST_ANY_BUSY) ) {
			printf("In BurstReadSDRAM, 2nd test for bpest busy fails\n");
			bstat = false ;
			break;
		}

		if (tr_sp->reset_flag != EVs_RUN_MODE)
			break;

		// start burst read. It reads 10 bits per element
		if ( true == hsio->ReadBurst(slot, BSDRDATA, burstLen, dataRead) ) {
			printf("In BurstReadSDRAM, hsio->ReadBurst returns fail\n");
			bstat = false ;
			break;
		}
		for (int i=0; i<burstLen; i++)
			burstData[i+(dataLen - acqBurstLen)]=dataRead[i];
		 
		acqBurstLen -= burstLen;
		
	}// While
 	WaitWithSlotWrite(1000, slot);// wait 1mS for settling	
	
 	hsio->WriteRegister(slot, BSCNT ,0); //disable burst
	hsio->WriteRegister(slot, BCHANID, current_pinlist); //  Return to current pinlist
	return bstat ;
}

boolean waitForBpestBusy(EV_Pgid currPinId, int32 BusyMsk){
	boolean ready = false;
	char warningMsg[128];
	int32 errval, *errptr = &errval;

	// Dummy read to flush the fifo and to insure that we start polling after we have busy.
	int32 rdBusy = tr_read_int(TPA_0, BPEST, currPinId, errptr);
	// Iterate per slot and apply 1mS wait per slot.
	HsioPinGroupFilter filtBySlot(currPinId, 5); //one per board
	evPinIterator pinInfo(currPinId);
	pinInfo.Start();
	for (EV_Pgid currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next()) {  //Check group.
		evPinIterator pinInfo = filtBySlot.DlogGroup();
		int32 hsioChan = currPin.GetTCResource(1);
		int thisSlot= getDigitalSlotNum( hsioChan);
		WaitWithSlotWrite(50, thisSlot);// wait 50uS	
	}

	return HsioDcvPoll (BPEST, currPinId, BusyMsk, 0, 50e-3, "BPest Busy");
}


#define BBDSBEN 12 //Syncbus Enable 
#define BBDSBRCNFG 17 //Syncbus EnableReceive config 
#define SYNCBUS_RE_SEL0_WE  0x8 // write protect bit
#define SYNCBUS_RE_SEL1_WE  0x80 // write protect bit
#define SD_TRIGGER_WINDOW (( 0x3 << 12 ) | ( 0x3 << 28 ) )
#define SD_TX_ITRIGGER_SEL_WE 0x4 // write protect bit for TX 
#define SD_RX_ITRIGGER_SEL_WE 0x20 // write protect bit for RX

// this function sets up the trigger per line per receiveSelect.
// There is a total of 8 lines and 2 different receive select..The recvSel can be 1 or 2
// This function does only one line/ one path at a time. 
boolean setHsioTrigger(int slot, int line, int recvSel, evPinIterator pinInfoBySD, SerDesIO dir){
	StiHsio *hsio;
	EV_Pgid currPin;
	int currSlot=0;
	STISTATUS stistatus;

	// check for param error.
	if ( (recvSel<1)||(recvSel>2) || (line<0) || (line>8)){
		printf("\n Parameter check error:: one of the following parameter is illegal line= %d, recvSel= %d",line, recvSel);
		return false;
	}
	
	hsio = (StiHsio *)GetIDriverPointer(TH_SLOT_HSIO);

	hsio->WriteRegister(slot, BBDSBEN, 0x100 <<line);// connect the Bibb

	int syncRcvCfg_val = line | ((recvSel==1) ? SYNCBUS_RE_SEL0_WE:0) | line <<4 |((recvSel==2) ? SYNCBUS_RE_SEL1_WE:0);
	
	hsio->WriteRegister(slot, BBDSBRCNFG, syncRcvCfg_val);

	pinInfoBySD.Start();
	for (currPin = pinInfoBySD.Next(); !pinInfoBySD.Done(); currPin = pinInfoBySD.Next()) {  //Check group.
		int32 hsioChan = currPin.GetTCResource(1);
		currSlot= getDigitalSlotNum( hsioChan);	

		if (slot==currSlot){
			int triggerWindow, triggerInput_val;
			switch ( dir ) {
			default:
			case RX_N_TX : 
				triggerInput_val= ((recvSel | SD_TX_ITRIGGER_SEL_WE)|((recvSel<<3) | SD_RX_ITRIGGER_SEL_WE) ) ; //enable both TX and RX.
				triggerWindow = (( 0x3 << 12 ) | ( 0x3 << 28 ) ) ;
				break;
			case RX_ONLY :
				triggerInput_val= (recvSel<<3) | SD_RX_ITRIGGER_SEL_WE  ; //enable RX.
				triggerWindow =  0x3 << 28   ;
				break;
			case TX_ONLY :
				triggerWindow =  0x3 << 12   ;
				triggerInput_val= recvSel | SD_TX_ITRIGGER_SEL_WE  ; //enable TX.
				break;
			}
			//tr_write_int (STRIGCTRL,currPin,  triggerInput_val, 0);    // selects trigger input line as the launch trigger
			tr_write_int (SLNCHCTL,currPin , triggerWindow, 0);    // opens a window to allow triggers to launch the SD.
		}
	}
	hsio->WriteRegister(slot, BBDSBEN, 0x0 ); // disconnect the BIBB
	pinInfoBySD.Start();
	waitForBpestBusy(pinInfoBySD.Next(), BPEST_ANY_BUSY);

return true;
}

//Enable/Disable trigger from launching the SD
void toggleTriggerLine(int slot, int recvSel, evPinIterator pinInfoBySD, SerDesIO dir, bool enable){
    
    //default values for disabling trigger line to launch SD.
    int triggerWindow = 0x24;
    int  triggerInput_val = ( 0x2 << 12 ) | ( 0x2 << 28 ) ;
    
    EV_Pgid currPin;
	int currSlot=0;

        pinInfoBySD.Start();
        for (currPin = pinInfoBySD.Next(); !pinInfoBySD.Done(); currPin = pinInfoBySD.Next()) {  //Check group.
            int32 hsioChan = currPin.GetTCResource(1);
            currSlot= getDigitalSlotNum( hsioChan); 
            
            if(enable){
    
                if (slot==currSlot){
                    //int triggerWindow, triggerInput_val;
                    switch ( dir ) {
                    default:
                    case RX_N_TX : 
                        triggerInput_val= ((recvSel | SD_TX_ITRIGGER_SEL_WE)|((recvSel<<3) | SD_RX_ITRIGGER_SEL_WE) ) ; //enable both TX and RX.
                        triggerWindow = (( 0x3 << 12 ) | ( 0x3 << 28 ) ) ;
                        break;
                    case RX_ONLY :
                        triggerInput_val= (recvSel<<3) | SD_RX_ITRIGGER_SEL_WE  ; //enable RX.
                        triggerWindow =  0x3 << 28   ;
                        break;
                    case TX_ONLY :
                        triggerWindow =  0x3 << 12   ;
                        triggerInput_val= recvSel | SD_TX_ITRIGGER_SEL_WE  ; //enable TX.
                        break;
                    }
                    tr_write_int (STRIGCTRL,currPin,  triggerInput_val, 0);    // selects trigger input line as the launch trigger
                    //tr_write_int (SLNCHCTL,currPin , triggerWindow, 0);    // opens a window to allow triggers to launch the SD.
                }
            }
            
            else{
                tr_write_int (STRIGCTRL,currPin,  triggerInput_val, 0); // selects trigger input 0 as the launch trigger
                //tr_write_int (SLNCHCTL,currPin , triggerWindow, 0); // closes the window to allow triggers to launch the SD.
            }
            
            //waitForBpestBusy(currPin, BPEST_ANY_BUSY);
        }
 
}


// This function connects the cpix and then connects the BIBB triggers.
// then issues a trigger and then disconnects the Bibb first and the the cpix next.
// In some test cases where the third parameter is provided the bibb line might be different than the Cpix line.
// 
//SPR168371: modified version of GenerateTrig function to fix HSIO trigger launch test failures
boolean GenerateTrig(int slot, int line, int recvSel, evPinIterator pinInfoBySD, SerDesIO dir, int BibbLine){

  boolean stat;
  int bLine = (BibbLine>=0) ? BibbLine : line; 

  g_sync->syncBusMasterEnable(slot, line); // causes the cpix to connect

  StiIDriver::WaituSec(100);
  hsio->WriteRegister(slot, BBDSBEN, 0x100 << bLine);// connect the Bibb
  StiIDriver::WaituSec(100);
  
  toggleTriggerLine(slot, recvSel, pinInfoBySD, dir, true);
  
  stat = g_sync->syncBusCPUTrigger(slot, line);
  WaitWithSlotWrite(2000, slot);// wait 2mS for settling.
  toggleTriggerLine(slot, recvSel, pinInfoBySD, dir, false);
   
  hsio->WriteRegister(slot, BBDSBEN, 0x0 ); // disconnect the BIBB
  StiIDriver::WaituSec(100);
  stat &= g_sync->syncBusMasterDisable(slot, line); // disconnect the cpix

  return stat;
}

//
// Use this function for A/D readings whenever the A/D is not connected to a Pluto Measure pin.
double HsioAdcInputVoltage (EV_Pgid ch, int samples)
{
    double rslt = 0.0;
    int firstHsioRes = UTL_GetFirstHsioResource();
    tr_write_int(BPMUMD, ch, 3 << 9, 0);// turn off ADC calibration

    // set up the channel select mask
    tr_write_int (BCHSEL, ch, 1 << ((ch.GetTCResource() - firstHsioRes ) % 32), 0);
    tr_write_int (BCHCTL, ch, 3, 0);
    //wait for all previous actions to be done(poll busy)
    if (HsioDcvPoll(BPEST, ch, BIT_31, 0, 50e-3, "HSIO Any Busy")){
		// Start the a/d taking 1000 samples.
		tr_write_int(BPMUADC, ch, samples, 0);
		// Wait for it to finsish.
		if (HsioDcvPoll(BPEST, ch, (1 <<3) | (1 << 11), 0, 50e-3, "HSIO A/D Busy"))
		   rslt = tr_read_float(TPA_0, BPMUADC, ch);
		else
		   rslt = 99.9;
	}
	else
		rslt = 99.9 ;
    // Turn off Channel Select stuff
    tr_write_int (BCHCTL, ch, 2, 0);
    tr_write_int(BPMUMD, ch, 2 << 9, 0);//turn on ADC cal before leaving
    return (rslt);    
}


//
// From HsioKrbLibrary.cxx
// This is stuff that was originally written for the A/D transfer stuff.
// But, it should be useful with the levels stuff as well.
// 

//
// The Data log ID counter maintains test ID's with a hierarchy of tests.
// Each level of the stack holds a next value and an increment.
// The current top of the stack defines the TestId after the next subtitle.
// The next level down defines data log test ID's.
void DlogIdCounter::PushTitle (const char *title, UINT inc)
{
    GoodTop();
    ++ptr;
    ptr->inc = inc * dl_inc;
    ptr[1].cur = ptr->cur;
    ptr[1].inc = dl_inc;
    LogTitle(title);
}
void DlogIdCounter::PopTitle (void)
{
    GoodTop();
    ptr->inc = dl_inc;
    ptr->sub.clear();
    --ptr;
}
void DlogIdCounter::StepTitle (const char *title)
{
    GoodTop();
    LogTitle (title);
}
// We let the Logging counter run free.  Whenever we need the title
// counter, call this 
void DlogIdCounter::GoodTop (void)
{
    while (ptr->cur < ptr[1].cur) 
        ptr->cur += ptr->inc;
    ptr[1].cur = ptr->cur;
}
void DlogIdCounter::FirstTitle (const char *title)
{
    ptr = stack;
    ptr->cur = ptr[1].cur = 0;
    LogTitle (title);
}
DlogIdCounter::DlogIdCounter (UINT inc, UINT dlg)
{
    ptr = stack;
    ptr->cur = ptr[1].cur = 0;
    ptr->inc = inc * dlg;
    ptr[1].inc = dl_inc = dlg;
}
void DlogIdCounter::LogTitle (const char *title)
{
    if (LogPass())
        tester->DLogTestSubtitle(title);
    else
        ptr->sub = title;
}
void DlogIdCounter::Headings (tr_float_t value, tr_float_t lim1, tr_float_t lim2)
{
    if 
        (
         LogPass() // we may have stuff if it was turned on in the middle of the test.
         || ((value < lim1) == (value < lim2))
         )
        for (struct Item *it = stack; it <= ptr; ++it)
            if (it->sub.size())
            {
                tester->DLogTestSubtitle(it->sub.c_str());
                it->sub.clear();
            }
}
bool DlogIdCounter::LogPass (void)
{
	return (DCV::DcvDlogControl::GetDlogLevel() == DCV::DLOG_ON);
}
#ifdef OLD_STUFF
void DlogIdCounter::RestartTitle(void)
{
    ptr[1].cur = ptr->cur;
}
#endif
int DlogIdCounter::Tid (void)
{
    int ret = ptr[1].cur;
    ptr[1].cur += ptr[1].inc;
    return ret;
}
DlogIdCounter &DlogIdCounter::Inc(void)
{
    last_inc = Tid();
    return *this;
}
int DlogIdCounter::Current (void)
{
    return last_inc;
}
DcvStatus DcvResultConverter::result()
{
    switch (getTestResult()) 
    {
    case FAIL: return DcvFail;
    case PASS: return DcvPass;
    case DUT_SETUP_FAIL:
    case PARAM_FAIL:
    case SEARCH_FAIL:
    case TIME_OUT_FAIL: return DcvHalted;
    case NO_TEST: return DcvNotDone;
    case REPAIRABLE: return DcvNeedReCal;
    case FLOW_SIM_OFF:
    case RANDOM_PASS_25:
    case RANDOM_PASS_50:
    case RANDOM_PASS_75:
    case RANDOM_PASS_90: 
        assert (false);
        return DcvNotDone;
    }

    return DcvNotDone;  //Added to satisfy compiler
} 
DcvResultConverter::DcvResultConverter (void)
{
}
DcvResultConverter::~DcvResultConverter (void)
{
}
dcvTaskSetup *dcvTaskSetup::finish(std::string tname, DcvRoutineTypes routine)
{
    type = routine;
    switch (routine) 
    {
    case DcvCalibrationType: title = "hsiox_cal: "; break;
    case DcvCheckType      : title = "hsiox_ck: " ; break;
    case DcvVerifyType     : title = "hsiox_vrf: "; break;
    default: ASSERT (false); break;
    }
    title += tname;
    return this;
}
dcvTaskSetup *dcvTaskSetup::finish(std::string tname)
{
    return finish (tname, type);
}
dcvTaskSetup::~dcvTaskSetup (void)
{
}
void dcvTaskSetup::init (DiagRegistry reg[],  evc_Pgid cpg)
{
    registry           = reg;
    ilist              = &m_list;
    PinG               = &m_pg;
    m_pg = cpg;
}
dcvTaskSetup::dcvTaskSetup (DiagRegistry reg[], evc_Pgid cpg)
{
    init (reg, cpg);
}
dcvTaskSetup::dcvTaskSetup 
    (DiagRegistry reg[], evc_Pgid cpg, DcvRoutineTypes routine)
{
    init (reg, cpg);
    type = routine;
}
void dcvTaskSetup::set_TCN_list(EV_Pgid pg)
{
    evPinIterator pinInfo(pg);

    m_list.clear();
    for (EV_Pgid pin = pinInfo.Next(); !pinInfo.Done(); pin = pinInfo.Next()) 
        m_list.push_back(pin.GetTCResource());
}
//
// Set or clear the cal inhibit bits.  Cal registers can be written when the bit is set
// without triggering updates.  When the bit is clear, this function polls the applicable busy
// bits.  The return value is false if a timeout occured.
// 
bool HsioCalInhibit (EV_Pgid pg, bool inh)
{
    HsioPinGroupFilter bibb (pg, 5), sd (pg, 4);
    int wr = inh ? 0x3 : 0x2;


    tr_write_int (BPEINH, bibb.DlogGroup(), wr, TPA_0);
    tr_write_int (SLVLCTRL, sd.DlogGroup(), wr, TPA_0);
    if (inh)
        return true;
    else {
        return HsioDcvPoll(BPEST, bibb.DlogGroup(),
                             ( 1 << 11 )  // Fifo Not Empty
                           | ( 1 << 9  )  // PMU Busy
                           | ( 1 << 5  )  // SD Busy
                           | ( 1 << 2  ), // DAC Busy
                           0, 20e-3, "Updating Calibration Values");
	}
}
#if 0
int HsioDumpAdc (int tcn)
{
    static int blk = 0;
    ++blk;
    std::cout << "Index Data Tcn Block Filter" << std::endl;
    tr_write_int (BADCMIND, ~tcn, 0, TPA_0);
    for (int j = 0; j < 1024; ++j)
        std::cout <<  j << " " << tr_read_float (TPA_0, BADCMDATA, ~tcn) << " " << tcn << " " << blk  << " HsioAdcDumpData" << std::endl;
    return blk;
}

//SPR 133646 - is this function even used?
tr_float_t HsioAvgAdc (int tcn, int samples)
{
    const int qty = 25;
    int j, blk;
    tr_float_t buf[qty], *ptr = buf;
    int firstHsioRes = UTL_GetFirstHsioResource();

    EV_Pgid ch = HsioPinGroupFilter::ToPin (tcn + firstHsioRes );

    tr_write_int(BPMUMD, ch, 3 << 9, 0);// turn off ADC calibration
    // set up the channel select mask
    tr_write_int (BCHSEL, ch, 1 << ((ch.GetTCResource() - firstHsioRes ) % 32), 0);
    tr_write_int (BCHCTL, ch, 3, 0);
    //wait for all previous actions to be done(poll busy)
    HsioDcvPoll(BPEST, ch, BIT_31, 0, 50e-3, "HSIO Any Busy");
    for (j = 0; j < qty; ++j)
    {
        // Start the a/d taking 1000 samples.
        tr_write_int(BPMUADC, ch, samples, 0);
        // Wait for it to finsish.
        if (HsioDcvPoll(BPEST, ch, (1 <<3) | (1 << 11), 0, 50e-3, "HSIO A/D Busy"))
           *ptr++ = tr_read_float(TPA_0, BPMUADC, ch);
        else
           *ptr++ = 99.9;
    }
    // Turn off Channel Select stuff
    tr_write_int (BCHCTL, ch, 2, 0);
    tr_write_int(BPMUMD, ch, 2 << 9, 0);//turn on ADC cal before leaving

    blk = HsioDumpAdc (tcn);
    ptr = buf;
    for (j = 0; j < qty; ++j)
        std::cout <<  j << " " << *ptr++ << " " << tcn << " " << blk  << " HsioAdcReading" << std::endl;

    return(0.0);  //Added to satisfy compiler
}
#endif



// given expected and actual 10 bits symbol and the symbol number.
// return a string of the list of the bits that does not mismatch.
boolean getBadBits( unsigned int expected, unsigned int actual, int symbolNum, int chan, char *dlogStr){

	int bitsArr[]={0,12,24,36,48,60,72,84}; //starting bit number
	boolean foundMismatch=false; // if any bit mismatch then display, otherwise do not display anything.
	int symbol_M8 = symbolNum % 8;
	int lane=chan>>2;
	int hwIdx=((symbolNum/16)*4)/2 + lane;
	std::stringstream dlog;

	dlog << ", HW_idx= " << hwIdx << ", SSDRAM bits= ";

	for (int i=0; i<10; i++){
		if ( (expected&(1<<i)) != (actual&(1<<i)) ){
			foundMismatch=true;
			dlog << (i+bitsArr[symbol_M8]) << " ";
		}
	}

	if (foundMismatch)  // don't display anything if no mismatch found
		strcpy(dlogStr, dlog.str().c_str());
	else
		dlogStr[0] = '\0';

	return foundMismatch; 
}

boolean setDefaultCal(int tcn){
  HsioBoardCalData cal;
  cal.defaultRegisters(tcn);

  return true;
}	

boolean isPhxTH(void){
  StringS ThType = UTL_SYSTEMDIAG::GetTestHeadType();
  return (ThType == "DMDx" || ThType == "DxV");
}

int dcv_load_hsio_cal (bool defaultCal ) //true gets default cal...
{
    UTL_RESOURCE_MANAGER* utl = UTL_RESOURCE_MANAGER::instance();
    extern int UTL_GetFirstHsioResource ();
    extern int UTL_GetLastHsioResource ();
	int lastChn = UTL_GetLastHsioResource ();

    for (int tcn = UTL_GetFirstHsioResource () ; tcn <= lastChn; tcn += HSIO_INST_PIN_QTY)
#if 0
        if (utl->IsResourceInstalled(tcn))
#else
#endif
		{
                HsioBoardCalData cal;
                if (defaultCal)
                    cal.defaultRegisters(tcn);
                else
                    cal.setRegisters(tcn);
        }
    return TRUE;
}

// Get selected pins from SMC+. DiagSupportLib can't have any enVision/UTL
// code in it so GetTaskTestPins returns an int. We need to cast the returned
// int back into a Pgid
EV_Pgid dcvGetPinList(void )
{
  int intPgid = DiagSupportLib::GetTaskTestPins() ;
  if ( intPgid == -1 )
  {
    cout << "DiagSupportLib::GetTaskTestPins() returns a -1 " << endl ;
    return -1;
  }

  EV_Pgid pg ;
  pg = ( EV_Pgid ) intPgid ;

#ifdef HSIO_DEBUG
  vector<int> slots = DiagSupportLib::GetSlotVector();
  printf("Number of slots = %d\n", slots.size());

  HsioPinGroupFilter SelectedPins(evc_Pgid(intPgid), 0);
  EV_Pgid selectedPins = SelectedPins.DlogGroup();
  int  testPins = selectedPins.NumPins();
  printf("Number of pins  = %d\n", testPins);
#endif

  return pg;
}

////////////////////////////////////////////////////////////////////////////////////////////////
#include "enVisionToUnisonDictionary.h"
//#include "FX1_tester_specific.hxx" // for register names, e.g. PERLY
//#include "dev/UTLDigitalSupport.h" // for evRead
#include "vi/hsio_ppmu/hsio_ppmu.h"
//#include "register_names.h"
//#include "FX1_register_names.h"
// List of UTL Drivers used by the diags.
//   This list is for the benefit of the UTL Driver maintainers.  If a change is made to one of the drivers below,
// part of the validation of the change needs to be to run the HSIO DCV.

//   VI.Connect
//   VI.Disconnect
//   VI.SetMeasureSamples
//   VI.SetMeasureIRange
//   VI.SetMeasureVRange
//   VI.MeasureIAverage
//   VI.MeasureVAverage
//   VI.SetClampsV
//   VI.ForceV
//   VI.ForceI

//   SERDES.Connect
//   SERDES.Disconnect
//   SERDES.SetVihVil
//   SERDES.SetVil
//   SERDES.SetVih
//   SERDES.SetVcom
//   SERDES.SetEmphasis
//   SERDES.SetVod
//   SERDES.SetVref
//   SERDES.SetEqualization
//   SERDES.SetDriveMode
//   SERDES.SetCompareMode
//   SERDES.SetLoadMode
//   SERDES.SetCommonMode
//   SERDES.SetJitterMode

//extern const PinML envToUni(const EV_Pgid &pin_def);

namespace {
  bool propValidation = true;

  UTL_PROPERTY_MANAGER *const getUneticsPM() {
    static UTL_PROPERTY_MANAGER *uneticsPM = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("serdes")->GetPropertyManager();
    return uneticsPM;
  }

  void disable_constraint_check() {
    propValidation = getUneticsPM()->GetPropertyValidation();
    getUneticsPM()->SetPropertyValidation(false);
  }
  void restore_constraint_checks() {
    getUneticsPM()->SetPropertyValidation(propValidation);
  }
}

void serdes_connect_pins( const EV_Pgid& pin_def,
						  //const unsigned pin_def,
						  ev_RTLS_serdes_relays relay_cntl,
						  float delay )//,
  //const char *source_file,
  //unsigned32 line_num,
  //boolean /* param_check */)
{

  const PinML pins = envToUni(pin_def);
  switch (relay_cntl)
	{
	case EV_SERDES_PPMU_LOCAL : {
	  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
	  break;
	}
	case EV_SERDES_PPMU_REMOTE : {
	  VI.Connect(pins, VI_TO_DUT, VI_MODE_VM);
	  break;
	}
	case EV_SERDES_DCL : {
	  SERDES.Connect(pins, SERDES_DCL_TO_DUT);
	  break;
	}
	case EV_SERDES_NO_RELAY : {
	  break;
	}
	default : break;
	}
  FloatM uniDelay = envToUni(delay);
  if (uniDelay != UTL_VOID)  
	TIME.Wait(delay);
}


void serdes_levels( const EV_Pgid &pin_def,
					tr_float_t envVil,
					tr_float_t envVih,
					tr_float_t envVob	,
					tr_float_t envVcom,
					tr_float_t envEmphasis,
					tr_float_t envVod,
					tr_float_t envVref,
					tr_float_t envEqualization )
					//const ev_MinorId& minor_id,
					//const char *source_file,
					//unsigned32 line_num)
{
  disable_constraint_check();
  boolean status = TRUE;
  bool addRxPins = true;
  const PinML supplementedPins = envToUni(pin_def, addRxPins);
  const PinML pins = envToUni(pin_def);
  
  FloatM vil = envToUni(envVil);
  FloatM vih = envToUni(envVih);
  FloatM vob = envToUni(envVob);
  FloatM vcom = envToUni(envVcom);
  FloatM emphasis = envToUni(envEmphasis);
  FloatM vod = envToUni(envVod);
  FloatM vref = envToUni(envVref);
  FloatM equalization = envToUni(envEqualization);
  if (vil != UTL_VOID && vih != UTL_VOID)
	SERDES.SetVihVil(pins, vih, vil);
  else {
	if (vil != UTL_VOID)
	  SERDES.SetVil(pins, vil);
	if (vih != UTL_VOID)
	  SERDES.SetVih(pins, vih);
  }
  if (vob != UTL_VOID)
	SERDES.SetVob(pins, vob); 
  if (vcom != UTL_VOID)
	SERDES.SetVcom(pins, vcom); // vcom is on both Rx and Tx, so must use exact pins, not supplemented pin group
  if (emphasis != UTL_VOID)
	SERDES.SetEmphasis(pins, emphasis);
  if (vod != UTL_VOID)
	SERDES.SetVod(supplementedPins, vod); // vod is on Rx, so must use supplemented pins
  if (vref != UTL_VOID)
	SERDES.SetVref(supplementedPins, vref); // vref/vterm is on Rx, so must use supplemented pins
  if (equalization != UTL_VOID)
	SERDES.SetEqualization(pins, equalization);
  
  restore_constraint_checks();	
}

const ev_multi_float & measure_serdes_current_ppmu( const EV_Pgid       &pin_def,
													float                i_range,
													int32                 averages,
													ev_RTLS_on_off        state,
													ev_RTLS_meas_method   method,
													float            delay )
{
  disable_constraint_check();
  FloatM1D uniResult;
  VI.SetMeasureSamples(envToUni(pin_def), averages);
  VI.SetMeasureIRange(envToUni(pin_def), i_range);
  VI.MeasureIAverage(envToUni(pin_def), uniResult, (FloatM1D)UTL_VOID);
  restore_constraint_checks();	
  return uniToEnv(uniResult);
}

double measure_serdes_current_ppmuV2( const EV_Pgid       &pin_def,
													float                i_range,
													int32                 averages,
													ev_RTLS_on_off        state,
													ev_RTLS_meas_method   method,
													float            delay )
{
  disable_constraint_check();
  FloatM1D uniResultTemp;
  VI.SetMeasureSamples(envToUni(pin_def), averages);
  VI.SetMeasureIRange(envToUni(pin_def), i_range);
  VI.MeasureIAverage(envToUni(pin_def), uniResultTemp, (FloatM1D)UTL_VOID);

  //Code to do MI in IClamp diag test and bypass Driver control over tight loop setting 
  CHsioCtrl *HsioCtrl;
  HsioCtrl = CHsioCtrl::GetInstance();
  
  const UTL::PinML tmpPinML(envToUni(pin_def));
  const utl_IPinML iPins(UTL_GetInternalPinML(tmpPinML));

  int hardwareRngVal = 0;
  if ( 8.0e-3 < fabs(i_range))
    hardwareRngVal = 0x80;
  else if (fabs(i_range) <= 8.0e-3)
    hardwareRngVal = 0x40;

  write_int(BPMUCFG, pin_def, 0x20);
  waitForBpestBusy(pin_def, (0x80000000|0x800));//(ANY_BUSY|FIFO_NOT_EMPTY)

  FloatM1D uniResult(tmpPinML.GetNumPins(), 9.999e30);

  HsioCtrl->PpmuMakeMeasurement(iPins, -1, averages, true, delay, false);
  HsioCtrl->HsioReadWithRange(BPMUADC, iPins, -1, uniResult, (int)hardwareRngVal, HsioIterator::hsio_resource_grp_1 );

  restore_constraint_checks();	
  return uniResult[SITE_1][0];
}

const ev_multi_float & measure_serdes_voltage_ppmu(	const EV_Pgid &pin_def,
													float v_range,
													int32 averages,
													ev_RTLS_on_off state,
													float delay )
{
  FloatM1D uniResult;
  VI.SetMeasureSamples(envToUni(pin_def), averages);
  disable_constraint_check();
  VI.SetMeasureVRange(envToUni(pin_def), v_range);
  restore_constraint_checks();	
  VI.MeasureVAverage(envToUni(pin_def), uniResult, (FloatM1D)UTL_VOID);
  return uniToEnv(uniResult);
}

void serdes_disconnect_pins( const EV_Pgid& pin_def,
							 ev_RTLS_serdes_relays relay_cntl,
							 float delay)
{
  const PinML pins = envToUni(pin_def);
  switch (relay_cntl)
	{
	case EV_SERDES_PPMU_LOCAL : {
	  VI.Disconnect(pins);
	  break;
	}
	case EV_SERDES_PPMU_REMOTE : {
	  VI.Disconnect(pins);
	  break;
	}
	case EV_SERDES_DCL : {
	  SERDES.Disconnect(pins, SERDES_DCL_TO_DUT);
	  break;
	}
	case EV_SERDES_NO_RELAY : {
	  break;
	}
	default : break;
	}
  
  FloatM uniDelay = envToUni(delay);
  if (uniDelay != UTL_VOID)
	TIME.Wait(delay);
}

void serdes_pin_mode(const EV_Pgid& pin_def,
					 ev_RTLS_serdes_drv_mode driver_mode,
					 ev_RTLS_serdes_cmp_mode compare_mode,
					 ev_RTLS_serdes_load_mode load_mode,
					 ev_RTLS_serdes_vcom_mode vcom_mode,
					 ev_RTLS_serdes_jitter_mode jitter_mode)
{
  const PinML pins = envToUni(pin_def);
  switch (driver_mode)
	{
	case EV_SERDES_DM_PATTERN : {
	  SERDES.SetDriveMode(pins, SERDES_DRV_MODE_PAT );
	  break;
	}
	case EV_SERDES_DM_LOW : {
	  SERDES.SetDriveMode(pins, SERDES_DRV_MODE_LOW );
	  break;
	}
	case EV_SERDES_DM_HIGH : {
	  SERDES.SetDriveMode(pins, SERDES_DRV_MODE_HIGH );
	  break;
	}
	case EV_SERDES_NO_DM : {
	  break;
	}
	default : break;
	}
  
  switch (compare_mode)
	{
	case EV_SERDES_CM_PATTERN : {
	  SERDES.SetCompareMode(pins, SERDES_CMP_MODE_PATTERN );
	  break;
	}
	case EV_SERDES_CM_MASK : {
	  SERDES.SetCompareMode(pins, SERDES_CMP_MODE_OFF );
	  break;
	}
	case EV_SERDES_NO_CM : {
	  break;
	}
	default : break;
	}
  
  switch (load_mode)
	{
	case EV_SERDES_LM_OFF : {
	  SERDES.SetLoadMode(pins, SERDES_LD_MODE_OFF );
	  break;
	}
	case EV_SERDES_LM_VTT : {
	  SERDES.SetLoadMode(pins, SERDES_LD_MODE_VTT );
	  break;
	}
	case EV_SERDES_NO_LM : {
	  break;
	}
	default : break;
	}
  
  switch (vcom_mode)
	{
	case EV_SERDES_VCOM_OFF : {
	  SERDES.SetCommonMode(pins, SERDES_COM_MODE_OFF);
	  break;
	}
	case EV_SERDES_VCOM_ON : {
	  SERDES.SetCommonMode(pins, SERDES_COM_MODE_ON );
	  break;
	}
	case EV_SERDES_NO_VCOM : {
	  break;
	}
	default : break;
	}
  
  switch (jitter_mode)
	{
	case EV_SERDES_JITTER_OFF : {
	  SERDES.SetJitterMode(pins, SERDES_JT_MODE_OFF );
	  break;
	}
	case EV_SERDES_JITTER_PATTERN : {
	  SERDES.SetJitterMode(pins, SERDES_JT_MODE_PATTERN );
	  break;
	}
	case EV_SERDES_NO_JM : {
	  break;
	}
	default : break;
	}

}  

void serdes_voltage_ppmu(  const EV_Pgid        &pin_def,
						   const ev_multi_float &value,
						   float                v_range,
						   float                i_range,
						   float                clamp_lo,
						   float                clamp_hi,
						   ev_RTLS_on_off       state,
						   float                delay)
{
  disable_constraint_check();
  const PinML pins = envToUni(pin_def);
  //IntM1D bfaultValues(pins.GetNumPins());
  //reg_names asdfsadf;
  //int name = FIRST_REG;//TMBD_TEMP_REG1;//X_TTSWAP;//TUCAPADDR;//BFAULT;
  //evRead(FIRST_REG, pins, bfaultValues);
  //evRead(BFAULT, pins, bfaultValues); 
  //cout << hex << " BFAULT disconnect_pins before : " << bfaultValues << endl;

  FloatM uniVal = envToUni(value);
  FloatM uniVrange = envToUni(v_range);
  FloatM uniIrange = envToUni(i_range);
  FloatM uniClampLo = envToUni(clamp_lo);
  FloatM uniClampHi = envToUni(clamp_hi);
  switch (state)
	{
	case REMOVE : { // Used by DCV
	  if ((uniVal != UTL_VOID) && (uniVrange != UTL_VOID))
		VI.ForceV(pins, uniVal, uniVrange);
	  else if (uniVal != UTL_VOID)
		VI.ForceV(pins, uniVal);
	  if ((uniClampLo != UTL_VOID) && (uniClampHi != UTL_VOID))
		VI.SetClampsI(pins, uniClampHi, uniClampLo);
	  VI.Disconnect( pins );
	  break;
	}
	case APPLY : { // Used by DCV
/*???
	  VI.Connect( pins, VI_TO_DUT, VI_MODE_LOCAL );
 ***/
    if ((uniClampLo != UTL_VOID) || (uniClampHi != UTL_VOID)) { // do ABS (value)
        if (((uniClampHi > 0 ) && (uniClampHi  >   HSIO_PPMU_IRANGE0))  ||
            ((uniClampHi < 0 ) && (uniClampHi < -  HSIO_PPMU_IRANGE0))  ||
            ((uniClampLo > 0 ) && (uniClampLo  >   HSIO_PPMU_IRANGE0))  ||
            ((uniClampLo < 0 ) && (uniClampLo < -  HSIO_PPMU_IRANGE0))
           ) {
            uniIrange = HSIO_PPMU_IRANGE1;
        }
        else {
            uniIrange = HSIO_PPMU_IRANGE0;
        }
        if (uniIrange != UTL_VOID) {
            if (uniIrange > HSIO_PPMU_IRANGE0) {
                uniClampHi =  HSIO_PPMU_IRANGE1;
                uniClampLo = -HSIO_PPMU_IRANGE1;
            }
            else {
                uniClampHi =  HSIO_PPMU_IRANGE0;
                uniClampLo = -HSIO_PPMU_IRANGE0;
            }
        }
    }
    if (uniVal != UTL_VOID)
        VI.Force(pins, VI_FORCE_V, uniVal, uniVrange, uniIrange, uniClampHi, uniClampLo, VI_FORCE_APPLY);
/***
    if ((uniVal != UTL_VOID) && (uniVrange != UTL_VOID) && (uniIrange != UTL_VOID))
        VI.Force(pins, VI_FORCE_V, uniVal, uniVrange, uniIrange, uniClampHi, uniClampLo, VI_FORCE_APPLY);
      else if ((uniVal != UTL_VOID) && (uniVrange != UTL_VOID))
        VI.ForceV(pins, uniVal, uniVrange);
      else if (uniVal != UTL_VOID)
        VI.ForceV(pins, uniVal);
***/
      break;
    }
	case CONN : { // Used by DCV in HSIO_RlyConnectTest.cxx
/***???
	  VI.Connect( pins, VI_TO_DUT, VI_MODE_VM );
 ***/
	  if ((uniClampLo != UTL_VOID) && (uniClampHi != UTL_VOID))
		VI.SetClampsI(pins, uniClampHi, uniClampLo);
	  if ((uniVal != UTL_VOID) && (uniVrange != UTL_VOID))
		VI.ForceV(pins, uniVal, uniVrange);
	  else if (uniVal != UTL_VOID)
		VI.ForceV(pins, uniVal);	  
	  break;
	}
	case DISCONN : { // This one and the ones below are NOT used by DCV so they are not implemented
	  break;
	}
	case RSEQ : {
	  break;
	}
	case RSEQ_SWAP : {
	  break;
	}
	case POWER_UP : {
	  break;
	}
	case POWER_DOWN : {
	  break;
	}
	case RSEQ_SWAP_FROM : {
	  break;
	}
	case OO_NC : {
	  break;
	}
	}
  FloatM uniDelay = envToUni(delay);
  if (uniDelay != UTL_VOID)
  TIME.Wait(delay);
	restore_constraint_checks();	
}

void serdes_current_ppmu( const EV_Pgid        &pin_def,
						  const ev_multi_float &value,
						  float            i_range,
						  float            v_range,
						  float            v_lim_lo,
						  float            v_lim_hi,
						  ev_RTLS_on_off        state,
						  float            delay)
{
  disable_constraint_check();
  const PinML pins = envToUni(pin_def);
  FloatM uniVal = envToUni(value);
  FloatM uniVrange = envToUni(v_range);
  FloatM uniIrange = envToUni(i_range);
  FloatM uniClampLo = envToUni(v_lim_lo);
  FloatM uniClampHi = envToUni(v_lim_hi);
  switch (state)
	{
	case REMOVE : { // This is used by DCV
 	  if ((uniVal != UTL_VOID) && (uniIrange != UTL_VOID))
		VI.ForceI(pins, uniVal, uniIrange);
	  else if (uniVal != UTL_VOID)
		VI.ForceI(pins, uniVal);
	  if ((uniClampLo != UTL_VOID) && (uniClampHi != UTL_VOID))
		VI.SetClampsV(pins, uniClampHi, uniClampLo);
	  VI.Disconnect( pins );
	  break;
	}
	case APPLY : { // This is used by DCV
/*???
	  if (uniVal == 0.0) // voltmeter mode
		VI.Connect( pins, VI_TO_DUT, VI_MODE_VM );
	  else
		VI.Connect( pins, VI_TO_DUT, VI_MODE_LOCAL );		
	  if ((uniVal != UTL_VOID) && (uniIrange != UTL_VOID) && (uniClampHi != UTL_VOID) && (uniClampLo != UTL_VOID))
                VI.Force(pins, VI_FORCE_I, uniVal, uniIrange, uniClampHi, uniClampLo);
	  if ((uniVal != UTL_VOID) && (uniIrange != UTL_VOID) && (uniClampHi != UTL_VOID))
                VI.Force(pins, VI_FORCE_I, uniVal, uniIrange, uniClampHi);
	  else if ((uniVal != UTL_VOID) && (uniIrange != UTL_VOID))
		VI.ForceI(pins, uniVal, uniIrange);
	  else if (uniVal != UTL_VOID)
		VI.ForceI(pins, uniVal);	  
          else if ((uniClampLo != UTL_VOID) && (uniClampHi != UTL_VOID))
		VI.SetClampsV(pins, uniClampHi, uniClampLo);
   ???***/
	  if ((uniVal != UTL_VOID) && (uniIrange != UTL_VOID))
		VI.ForceI(pins, uniVal, uniIrange);
	  else if (uniVal != UTL_VOID)
		VI.ForceI(pins, uniVal);	  

	  if ((uniClampLo != UTL_VOID) && (uniClampHi != UTL_VOID))
		VI.SetClampsV(pins, uniClampHi, uniClampLo);
	  break;
	}
	case CONN : { // This and the ones below are NOT used by DCV so they are not implemented
	  break;
	}
	case DISCONN : {
	  break;
	}
	case RSEQ : {
	  break;
	}
	case RSEQ_SWAP : {
	  break;
	}
	case POWER_UP : {
	  break;
	}
	case POWER_DOWN : {
	  break;
	}
	case RSEQ_SWAP_FROM : {
	  break;
	}
	case OO_NC : {
	  break;
	}
	}
  FloatM uniDelay = envToUni(delay);
  if (uniDelay != UTL_VOID)
	TIME.Wait(delay);
  restore_constraint_checks();	
}
