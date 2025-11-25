// IDrivers.cpp : Defines the entry point for the DLL application.
//

#include "IDriver.h"

#include "TraceMessage.h"

#include "Sba/SbaIDriver.h"
#include "Sequencer.h"
#include "Sba/Dtt.h"

extern void* GetIDriverPointer(BOX_TYPE boxType);
extern void* GetIDriverPointer(TESTHEAD_SLOT_TYPE boardType);

StiIDriver::StiIDriver() 
    : channelMap(0), mapMaxChan(0), localChannelMap(0), localMapMaxChan(0)
{
}

void StiIDriver::TraceDriver (const char * messageText)
{
	StiTraceForEnvision ( messageText, STITRACE_DRIVER_GENERAL, STITRACE_STATUS_ERROR );
}

BOOL StiIDriver::WriteRegister (UINT slot, UINT offset, STEPREG data) 
{
    return ::WriteRegister (slot, offset, data);
}

BOOL StiIDriver::ReadRegister  (UINT slot, UINT offset, STEPREG* data, BOOL doPreRead) 
{
    return ::ReadRegister (slot, offset, data, doPreRead);
}

void StiIDriver::ClearPipeLine(UINT slot, UINT offset)
{
    ::ClearPipeLine(slot, offset);
}

BOOL StiIDriver::ReadBurst  (UINT slot, UINT offset, UINT count, STEPREG* data) 
{
    return ::ReadBurst (slot, offset, count, data);
}

BOOL StiIDriver::WriteDutBusRegister (UINT offset, STEPREG data) 
{
    return ::WriteDutBusRegister (0, offset, data);
}

BOOL StiIDriver::WriteDutBusRegister (UINT slot, UINT offset, STEPREG data) 
{
    return ::WriteDutBusRegister (slot, offset, data);
}


BOOL StiIDriver::ReadDutBusRegister  (UINT offset, STEPREG* data, BOOL doPreRead)
{
    return ::ReadDutBusRegister (0, offset, data, doPreRead);
}

BOOL StiIDriver::ReadDutBusRegister  (UINT slot, UINT offset, STEPREG* data, BOOL doPreRead)
{
    return ::ReadDutBusRegister (slot, offset, data, doPreRead);
}

//channel map
void StiIDriver::SetPinNumber (UINT slot, UINT pin, int pinNumber)
{
    StiTestHeadBoard* board = GetBaseBoard (slot);
    if (board)
        board->ShadowPinNumber (pin, pinNumber);
}

void StiIDriver::StoreChannelMap (CHANNEL_MAP *cm, ULONG maxChan, TESTHEAD_SLOT_TYPE sType) 
{   
    if (mapMaxChan == NULL || channelMap==NULL)
    {
        localChannelMap=cm;
        localMapMaxChan = maxChan;	
        return;	
    }
    (*mapMaxChan) = maxChan;
    for (ULONG i=0;i<maxChan;i++)
    {
        channelMap[i].pin=cm[i].pin;
        channelMap[i].slot=cm[i].slot;
        if (GetBoardType(channelMap[i].slot)==sType)
            SetPinNumber (channelMap[i].slot, channelMap[i].pin - 1, i + 1);
        else if (GetBoardType(channelMap[i].slot) == TH_SLOT_VI16B && sType == TH_SLOT_VI16)
            SetPinNumber (channelMap[i].slot, channelMap[i].pin - 1, i + 1);
    }
}

void StiIDriver::SetupChannelMap (CHANNEL_MAP *cm, int* maxChan, TESTHEAD_SLOT_TYPE sType) 
{   
    channelMap = cm;
    mapMaxChan = maxChan;
    if (localChannelMap!=NULL)
    {
        (*mapMaxChan) = localMapMaxChan;
        for (int i=0;i<localMapMaxChan;i++)
        {
            channelMap[i].pin=localChannelMap[i].pin;
            channelMap[i].slot=localChannelMap[i].slot;
        }
        localChannelMap=NULL;
        localMapMaxChan=0;
    }
}


int StiIDriver::GetChanFromPin(USHORT chan, TESTHEAD_SLOT_TYPE sType)
{
	if (mapMaxChan)
		if(chan > 0 && chan <= (*mapMaxChan) && channelMap != NULL)
	        return (int)channelMap[chan - 1].pin;
    return -1;
}
int StiIDriver::GetSlotFromPin(USHORT chan, TESTHEAD_SLOT_TYPE sType)
{	
	if (mapMaxChan)
		if(chan > 0 && chan <= (*mapMaxChan) && channelMap != NULL)
	        return (int)channelMap[chan - 1].slot;
    return -1;
}

// Generic Box Functions.
STISTATUS StiIDriver::ReadBoxFlashHeader  (UINT box, StiFlashHeader& flash) {return ::ReadBoxFlashHeader (box, flash);}
BOOL      StiIDriver::FlashIdPresent      (UINT box) {return ::FlashIdPresent (box);}
// Generic Test Head Functions.
STEPREG StiIDriver::GetTestHeadBoardId (UINT slot) {return ::GetTestHeadBoardId (slot);}

STISTATUS StiIDriver::WriteEEPromHeader (UINT slot, StiFlashHeader& eeprom, UINT eeAddress, unsigned short checksumFlag) 
{
	return ::WriteEEPromHeader (slot, eeprom, eeAddress, checksumFlag);
}
STISTATUS StiIDriver::ReadEEPromHeader  (UINT slot, StiFlashHeader& eeProm, UINT eeAddress, unsigned short checksumFlag) 
{
	return ::ReadEEPromHeader (slot, eeProm, eeAddress, checksumFlag);
}

STEPREG StiIDriver::ReadInterfaceFpgaRev (UINT slot) {return ::ReadInterfaceFpgaRev (slot);}


STISTATUS StiIDriver::FPGARev (UINT slot, UINT FPGA, char* name, int* rev)
{
    STISTATUS status = STISTATUS_ERROR;
    *name = '\0';
    *rev = -1;
    StiTestHeadBoard* testHeadBoard = GetTestHeadBoard(slot);
    if (FPGA == 0 && testHeadBoard)
    {
        strcpy (name, "BUS Interface");
        *rev = testHeadBoard->GetInterfaceFPGARev();
        status = STISTATUS_OK;
    }
    return status;
}

STISTATUS StiIDriver::AllBoardInit()
{
    // Debug
    bool pwrUpDebug = (getenv("DCTM_DEBUG_TRMD")!=NULL);
    FILE *fp = NULL;
    if( pwrUpDebug )
    {
        fp = fopen("/tmp/Dctm_debug.txt", "a");
        fprintf(fp, "StiIDriver::AllBoardInit:  ENTERING\n");
        fflush(fp);
    }

    STISTATUS status = STISTATUS_ERROR;
    int i;
    for (i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        if (IsThis(i))
        {
            if( pwrUpDebug ) fprintf(fp, "StiIDriver::AllBoardInit:  calling BoardInit(%i)\n", i);
            if( pwrUpDebug ) fflush(fp);  
            
/*            
            int trap = 1;
            while( trap && pwrUpDebug)
            {
                int pid = getpid();
                fprintf(fp, "StiIDriver::AllBoardInit:  TRAPPED AT LINE 368, PID=%i\n", pid);
                fflush(fp);  
                sleep(5);
            }
*/                             
            STISTATUS boardStat = BoardInit(i);
            if( pwrUpDebug ) fprintf(fp, "StiIDriver::AllBoardInit:  BoardInit status=%i\n", boardStat);
            if( pwrUpDebug ) fflush(fp);            

            status = STISTATUS_OK;
        }

    if( pwrUpDebug )
    {
        fprintf(fp, "StiIDriver::AllBoardInit:  EXITING\n");
        fclose(fp);
        fflush(fp);
    }

    return status;
}

STISTATUS StiIDriver::AllBoxInit()
{
    STISTATUS status = STISTATUS_ERROR;
    int i;
    for (i = 0 ; i < OEM_BOXES ; i++)
        if (IsThis(i))
        {
            BoxInit(i);
            status = STISTATUS_OK;
        }
    return status;
}

void StiIDriver::SyncBusInit() 
{
    int i;
    for (i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
    {
        StiIDriver* iDriver = (StiIDriver*) GetIDriverPointer(StiGetBoardType(i));
        if (iDriver)
            iDriver->SyncBusInit(i);
    }
}

STISTATUS StiIDriver::SyncBusInit(UINT slot)
{
	for (unsigned short line = SYNCBUS_LINE_1; line < SYNCBUS_LINE_8; line++)
	{
		SyncBusDisconnectAllDrivers(slot, line);
	}
    return STISTATUS_OK;
}

STISTATUS StiIDriver::SyncBusDisconnectAllDrivers(UINT slot, unsigned short line)
{
    STISTATUS status = STISTATUS_OK;
    UINT i;
    for (i = SbaSlotForCageSlot(slot) ; i < SbaSlotForCageSlot(slot) + MAX_CAGE_SLOTS - 1; i++)
    {
        StiIDriver* iDriver = (StiIDriver*) GetIDriverPointer(StiGetBoardType(i));
        if (iDriver)
            if (STISTATUS_OK != iDriver->SyncBusDisconnectDrive(i, line))
				status = STISTATUS_ERROR;
    }
    return status;
}


CCV_STATE StiIDriver::GetCalibrationState(UINT slot)
{
    StiTestHeadBoard* board = GetBaseBoard (slot);
    if (board)
        return board->GetCalibrated();
    return CCV_NONE;
}

StiTestHeadBoard* StiIDriver::GetBaseBoard (UINT slot) {return ::GetTestHeadBoard(slot);}

void    StiIDriver::SetEmulating (BOOL in) {::SetEmulating(in);}
BOOL    StiIDriver::IsEmulating (void) {return ::IsHWEmulating();}

StiInstrumentConfig* StiIDriver::GetInstrumentConfig(void) {return ::GetInstrumentConfig();}
void    StiIDriver::SetInstrumentConfig(StiInstrumentConfig* in) {::SetInstrumentConfig(in);}

double  StiIDriver::ReadTemperature(UINT slot, USHORT device, STEPREG slotOffset) {return ::SbaReadTemperature(slot, device, slotOffset);}
BOOL    StiIDriver::InitDtt(UINT slot, USHORT device, STEPREG slotOffset) {return ::SbaInitDtt(slot, device, slotOffset);}
BOOL    StiIDriver::SetAlarmTemperature(UINT slot, double low, double high, USHORT device, STEPREG slotOffset) {return ::SbaSetAlarmTemperature(slot, low, high, device, slotOffset);}
BOOL	StiIDriver::GetAlarmTempSetPoints(UINT slot, double &low, double &high, USHORT device, STEPREG slotOffset)
{
	return (::SbaGetAlarmTempSetPoints(slot, low, high, device, slotOffset) == 0) ? TRUE : FALSE;
}

void    StiIDriver::Wait   (double seconds) {::WaituSec ((UINT) (seconds * 1000000));}
void    StiIDriver::WaitmSec(UINT mSeconds) {::WaituSec (mSeconds * 1000);}
void    StiIDriver::WaituSec(UINT uSeconds) {::WaituSec (uSeconds);}
void    StiIDriver::WaitWithBoxWrite (UINT uSeconds) { ::WaitWithBoxWrite(uSeconds); }
void    StiIDriver::WaitWithSlotWrite(UINT uSeconds, UINT slot) { ::WaitWithSlotWrite(uSeconds, slot); }
BOOL    StiIDriver::BusFault (void)         {return ::BusFaultCheck ();} 

double  StiIDriver::GetSystemTimeInSeconds(void) {return ::GetSystemTimeInSeconds();}

BOOL    StiIDriver::OemTesterPresent (void) {return ::OemTesterPresent();}

SYS_TYPE StiIDriver::GetSysType ()         {return ::StiGetSysType();}
TESTHEAD_SLOT_TYPE StiIDriver::GetBoardType (UINT slot) {return ::StiGetBoardType(slot);}
BOX_TYPE StiIDriver::GetBoxType (UINT box) {return ::StiGetBoxType(box);}

// Generic Test Head Functions that happen to use SBA resources.
void    StiIDriver::SetTIP (BOOL on)      {SbaSetTIPLed (on);}
BOOL    StiIDriver::IsDutSiteOff (void) {return SbaIsDutSiteOff();}
BOOL    StiIDriver::IsPowerFault (void) {return SbaIsPowerFault();}
BOOL    StiIDriver::IsExternalReferencePresent (void) {return SbaIsExternalReferencePresent();}

// Sequnecer functions
void     StiIDriver::StartSequenceRecording(const char* sequence)                 {::SeqStartRecording(sequence);} 
UINT     StiIDriver::EndSequenceRecording  (void)                      {return ::SeqEndRecording();}
void     StiIDriver::ClearSequencer        (void)                      {::SeqClear();}
void     StiIDriver::SequenceWait          (double time)               {::SeqWait(time);}
void     StiIDriver::StartSequenceTimer    (SEQUENCER_TIMER timer, double time) {::SeqStartTimer(timer, time);}
void     StiIDriver::WaitForSequenceTimer  (SEQUENCER_TIMER timer)              {::SeqWaitForTimer(timer);}
void     StiIDriver::SetSequenceExternalTrigger  (SEQUENCER_TRIGGER trigger)    {::SeqSetExternalTrigger(trigger);}
void     StiIDriver::ResetSequenceExternalTrigger(SEQUENCER_TRIGGER trigger)    {::SeqResetExternalTrigger(trigger);}
ULONG    StiIDriver::ReadSequenceExternalTrigger   (void)              {return ::SeqReadExternalTrigger();}
void     StiIDriver::WaitForExternalTrigger(SEQUENCER_TRIGGER trigger, double timeout){::SeqWaitForExternalTrigger(trigger, timeout);}
BOOL     StiIDriver::StartSequence         (UINT sequence)             {return ::SeqStartHandle(sequence);}
BOOL     StiIDriver::StartSequence         (const char* sequence)      {return ::SeqStart(sequence);}
UINT     StiIDriver::WaitForSequencer      (double timeout)            {return ::SeqWaitFor(timeout);}
BOOL     StiIDriver::AbortSequence         (void)                      {return ::SeqAbort();}
UINT     StiIDriver::CheckSequencerMemSize (void)                      {return ::SeqCheckMemSize();}

