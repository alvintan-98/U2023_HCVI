#pragma once
/*
 * Copyright (c) 2000-2011 LTX-Credence
 * All Rights Reserved
 */

//------------------------------------------------------------------------------
// Instrument drivers base class for StepTech OEM system.
// 
// This modules essential function is to lookup and translate PinMap
// entries into a multisite list of slot/pin combinations.
//
// PinMaps are specified by name (CString&), index (int), and class (StiPinMap&).
// A straight pass through call is also provided.
//------------------------------------------------------------------------------

#include "MSVSDefs.h"
#include "include/memory.h"
#include "GOemTester.h"
#include "Source/IDrivers/Inventory/InventoryEntry.h"
#include "GIDrivers.h"

typedef struct
{
    unsigned short slot;
    unsigned short pin;
}CHANNEL_MAP;

class StiTestHeadBoard;
class StiMessageList;
class StiInstrumentConfig;

class StiFlashHeader;
class IDRIVERS_API StiIDriver
{
    CHANNEL_MAP *channelMap;
	int *        mapMaxChan;
	CHANNEL_MAP *localChannelMap; // to store the data before shared memory creation
	int          localMapMaxChan;

 protected:
    StiIDriver();
    virtual ~StiIDriver(){};
    virtual STISTATUS BoardInit (UINT /*slot*/) {return STISTATUS_ERROR;}
    virtual STISTATUS BoxInit   (UINT /*slot*/) {return STISTATUS_ERROR;}
    virtual BOOL IsThis (UINT /*slot*/) = 0;
    virtual BOOL SyncShadow(UINT /*slot*/) {return FALSE;}  //return value: FALSE - shadow wasn't changed; TRUE - shadow was changed 

    virtual const char* GetTraceModule (void) {return "";}
    virtual const char* GetTraceId     (void) {return "";}
	static  void     TraceDriver (const char * messageText);

 public:

    virtual STISTATUS FPGARev   (UINT slot, UINT FPGA, char* name, int* rev);
            STISTATUS AllBoxInit    (void);
    virtual STISTATUS AllBoardInit  (void);
    static  void      SyncBusInit    (void);
    static  CCV_STATE GetCalibrationState (UINT slot);
    static  StiTestHeadBoard* GetBaseBoard (UINT slot);

    static  BOOL     WriteRegister (UINT slot, UINT offset, STEPREG data);
    static  BOOL     ReadRegister  (UINT slot, UINT offset, STEPREG* data, BOOL doPreRead = TRUE);
    static  void     ClearPipeLine (UINT slot, UINT offset);
    static  BOOL     ReadBurst     (UINT slot, UINT offset, UINT count, STEPREG* data);

    static  void     SetEmulating (BOOL in);
    static  SYS_TYPE GetSysType (void);
    static  BOX_TYPE GetBoxType (UINT box);
    static  TESTHEAD_SLOT_TYPE GetBoardType (UINT slot);
    static  StiInstrumentConfig* GetInstrumentConfig(void);
    static  void     SetInstrumentConfig(StiInstrumentConfig* in);

    // This function disconnects all instruments that drive local syncbus line in the cage.
    // It does not affect other cages.
    // Because local syncbus line should always be driven the call to this function should ALWAYS
    // be followed with the call the establishes some instrument as a driver on this syncbus line.
    static STISTATUS SyncBusDisconnectAllDrivers(UINT slot, unsigned short line); 

    // Sync Bus virtual functions
    virtual STISTATUS SyncBusInit(UINT /*slot*/);
    virtual STISTATUS SyncBusDrive (UINT /*slot*/, unsigned short /*line*/) {return STISTATUS_ERROR;} 
    virtual STISTATUS SyncBusReceive (UINT /*slot*/, unsigned short /*line*/) {return STISTATUS_ERROR;}     
    virtual STISTATUS SyncBusDisconnectDrive (UINT /*slot*/, unsigned short /*line*/) {return STISTATUS_OK;} 
    virtual STISTATUS SyncBusDisconnectReceive (UINT /*slot*/, unsigned short /*line*/) {return STISTATUS_OK;}

    virtual  int     GetChanFromPin      (USHORT chan, TESTHEAD_SLOT_TYPE sType = TH_SLOT_EMPTY);
    virtual  int     GetSlotFromPin      (USHORT chan, TESTHEAD_SLOT_TYPE sType = TH_SLOT_EMPTY);
    virtual  void    StoreChannelMap     (CHANNEL_MAP *cMap, ULONG maxChan, TESTHEAD_SLOT_TYPE sType = TH_SLOT_EMPTY);
    virtual  void    SetupChannelMap     (CHANNEL_MAP *cMap, int * maxChan, TESTHEAD_SLOT_TYPE sType = TH_SLOT_EMPTY);
    virtual  void    SetPinNumber        (UINT slot, UINT pin, int pinNumber);

    static  BOOL    BusFault            (void);

    static  BOOL    WriteDutBusRegister(UINT offset, STEPREG data);
    static  BOOL    WriteDutBusRegister(UINT slot, UINT offset, STEPREG data);
    static  BOOL    ReadDutBusRegister (UINT offset, STEPREG* data, BOOL doPreRead = TRUE);
    static  BOOL    ReadDutBusRegister (UINT slot, UINT offset, STEPREG* data, BOOL doPreRead = TRUE);
    static  void    Wait   (double seconds);
    static  void    WaitmSec(UINT mSeconds);
    static  void    WaituSec(UINT uSeconds);
    static  void    WaitWithBoxWrite (UINT uSeconds);

    // WaitWithSlotWrite() replaces WaitWithBoxWrite() but requires a slot parameter,
	// for use with Xseries boards which have been adapted to Phoenix
    static  void    WaitWithSlotWrite(UINT uSeconds, UINT slot);

    // generic system time in seconds since 1970
    static  double  GetSystemTimeInSeconds(void);

    // Generic Box Functions.
    static STISTATUS ReadBoxFlashHeader  (UINT box, StiFlashHeader& flash);
    static BOOL      FlashIdPresent      (UINT box);
    // Generic Test Head Functions.
    static STEPREG   GetTestHeadBoardId (UINT slot);
    static STISTATUS WriteEEPromHeader  (UINT slot, StiFlashHeader& eeprom, UINT eeAddress = INV_EEPROM_BASE, unsigned short checksumFlag = 1);
    static STISTATUS ReadEEPromHeader   (UINT slot, StiFlashHeader& eeProm, UINT eeAddress = INV_EEPROM_BASE, unsigned short checksumFlag = 1);
    virtual STEPREG  ReadInterfaceFpgaRev(UINT slot);
    static BOOL      OemTesterPresent (void);
	// Thermometer Resource Functions
    static double    ReadTemperature    (UINT slot, USHORT device = 1, STEPREG slotOffset = 0x0001);
    static BOOL      InitDtt            (UINT slot, USHORT device = 1, STEPREG slotOffset = 0x0001);
    static BOOL      SetAlarmTemperature(UINT slot, double low, double high, USHORT device = 1, STEPREG slotOffset = 0x0001);
    static BOOL      GetAlarmTempSetPoints(UINT slot, double &low, double &high, USHORT device = 1, STEPREG slotOffset = 0x0001);
    // Generic Test Head Functions that happen to use SBA resources.
    static void      SetTIP (BOOL on);
    static BOOL      IsDutSiteOff (void);
    static BOOL      IsPowerFault (void);
    static BOOL      IsExternalReferencePresent (void);

    // Sequencer functions
    static void     StartSequenceRecording (const char* sequence);
    static UINT     EndSequenceRecording (void);
    static void     ClearSequencer (void);
    static void     SequenceWait (double time);
    static void     StartSequenceTimer  (SEQUENCER_TIMER timer, double time);
    static void     WaitForSequenceTimer(SEQUENCER_TIMER timer);
    static void     SetSequenceExternalTrigger  (SEQUENCER_TRIGGER trigger);
    static void     ResetSequenceExternalTrigger(SEQUENCER_TRIGGER trigger);
    static ULONG    ReadSequenceExternalTrigger(void);
    static void     WaitForExternalTrigger(SEQUENCER_TRIGGER trigger, double timeout);
    static BOOL     StartSequence (UINT sequence);
    static BOOL     StartSequence  (const char* sequence);
    static UINT     WaitForSequencer (double timeout = 10.0);
    static BOOL     AbortSequence (void);
    static UINT     CheckSequencerMemSize (void);
    static BOOL     IsEmulating (void);
};
