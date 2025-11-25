#pragma once
/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
//-----------------------------------------------------------------------------
// Low level I/O to the step bus, and hooks back to test executive.
//-----------------------------------------------------------------------------

#include "GOemTester.h"
#include "Source/IDrivers/Inventory/InventoryEntry.h"
#include "GIDrivers.h"
#include "MSVSDefs.h"
#include "include/memory.h"

class StiTestHeadBoard;
class StiBox;
class StiMessageList;
class StiInstrumentConfig;

// SSBI register symbols
#define SSBI_SYN_DIR            0x0012
#define SSBI_SYN_CTRL           0x0014
#define SSBI_SYN_DRV_SEL        0x0016
#define SSBI_SYN_TRG            0x0018
#define SSBI_SYN_TRG_DET        0x001A
#define SSBI_DELAY              0x0020

extern void SuppressRegisterIO (BOOL);
extern void SetEmulating (BOOL);
extern BOOL IsHWEmulating ();
extern void SetDiagnosticFlags (UINT);
extern UINT GetDiagnosticFlags ();
extern void SetMessageList (StiMessageList*);
extern StiMessageList* GetMessageList ();
extern void SetTraceFilter (UINT);
extern void SetInstrumentConfig (StiInstrumentConfig* instrumentConfig);
extern StiInstrumentConfig* GetInstrumentConfig (void);
extern StiTestHeadBoard* GetTestHeadBoard (UINT slot);
extern StiTestHeadBoard* GetTestHeadBoard (UINT slot, TESTHEAD_SLOT_TYPE slotType);
extern StiBox*           GetBox (UINT box, BOX_TYPE boxType);

// 20110318 - Lew Mullen
// WaitWithBoxWrite() will not work on Phoenix; use WaitWithSlotWrite()
extern void WaitWithBoxWrite(UINT uSec);
extern void WaitWithSlotWrite(UINT uSec, UINT slot);

extern TESTHEAD_SLOT_TYPE StiGetBoardType (UINT slot);
extern BOX_TYPE           StiGetBoxType   (UINT box);
extern SYS_TYPE           StiGetSysType   (void);
extern void TraceIDriver (const char * messageText, TESTHEAD_SLOT_TYPE driverId);
extern void ShadowRegister (UINT slot, UINT pinAddress, STEPREG data);
extern BOOL SetupSequenceRegisterShadow  (void);                               
extern void RemoveSequenceRegisterShadow (void);                               

STEPREG GetShadowedRegister         (UINT slot, UINT offset);
extern  BOOL  OemTesterPresent      (void);
extern  BOOL  BusFaultCheck         (void);
extern  BOOL  BusIsDead             (STEPREG reg);
extern  BOOL  BusNotDead            (STEPREG reg);
extern CX_BUS_TYPE        GetBusType      (void);

extern  ULONG WriteRegister         (UINT slot, UINT offset, STEPREG data);
extern  ULONG ReadRegister          (UINT slot, UINT offset, STEPREG *data, BOOL doPreRead = TRUE);

extern  void  ClearPipeLine         (UINT slot, UINT offset);
extern  ULONG ReadBlock             (UINT slot, UINT offset, UINT count, STEPREG *data);
extern  ULONG WriteBlock            (UINT slot, UINT offset, UINT count, STEPREG *data, UINT inc);
extern  ULONG SetBits               (UINT slot, UINT offset, STEPREG data);
extern  ULONG ClearBits             (UINT slot, UINT offset, STEPREG data);
extern  ULONG WriteDutBusRegister   (UINT slot, UINT offset, STEPREG data);
extern  ULONG ReadDutBusRegister    (UINT slot, UINT offset, STEPREG *data, BOOL doPreRead = TRUE);

extern  ULONG ReadBurst             (UINT slot, UINT offset, UINT count, STEPREG *data);
extern  ULONG WriteSsbiRegister     (UINT offset, STEPREG  data);
extern  ULONG ReadSsbiRegister      (UINT offset, STEPREG *data);

// Sequencer IO
extern  ULONG SequencerRegisterWrite32  (UINT offset, UINT     data);
extern  ULONG SequencerRegisterRead32   (UINT offset, UINT    *data);
extern  ULONG SequencerRegisterWrite16  (UINT offset, STEPREG  data);
extern  ULONG SequencerRegisterRead16   (UINT offset, STEPREG *data);
extern  ULONG WaitForSequencer          (int timeout);   // milli second timeout
extern  BOOL  RealTimeQueueAvailable    (void);
extern  ULONG HoldStepBusQueue          (BOOL hold);

extern  void    WaituSec    (UINT uSeconds);

// Get System Time:  Seconds since midnight 1970; Thread safe, OS specific.
extern double GetSystemTimeInSeconds(void);

class StiFlashHeader;
extern STISTATUS ReadBoxFlashHeader  (UINT box, StiFlashHeader& flash);
extern BOOL      FlashIdPresent      (UINT box);
extern STISTATUS WriteEEPromHeader   (UINT slot, StiFlashHeader& eeProm, UINT eeAddress = INV_EEPROM_BASE, unsigned short checksumFlag = 1);
extern STISTATUS ReadEEPromHeader    (UINT slot, StiFlashHeader& eeProm, UINT eeAddress = INV_EEPROM_BASE, unsigned short checksumFlag = 1);
extern STISTATUS WriteBlockEEProm    (UINT slot, UINT eeAddress, UINT offset, char* writeData, unsigned int writeLength, unsigned short checksumFlag = 1);
extern STISTATUS ReadBlockEEProm    (UINT slot, UINT eeAddress, UINT offset, char* returnData, unsigned int readLength, unsigned short checksumFlag = 1);
extern STISTATUS ReadTmuEEPromHeader (UINT slot, StiFlashHeader& eeProm);
extern STISTATUS ReadHssEEPromHeader (           StiFlashHeader& eeProm);

extern void EnterTerminateSafe      (void);
extern void LeaveTerminateSafe      (void);

class StiTesterIO
{
 protected:
    virtual ~StiTesterIO(){};
 public:
    static StiTesterIO &GetTesterIO();

    virtual BOOL    OemTesterPresent    (void) = 0;
    virtual BOOL    BusFault            (void) {return FALSE;}
    virtual BOOL    BusIsDead           (STEPREG reg) {return FALSE;}
    virtual ULONG   WriteRegister       (UINT offset, STEPREG data) = 0;
    virtual ULONG   ReadRegister        (UINT offset, STEPREG *data, BOOL doPreRead = TRUE) = 0;
    virtual ULONG   WriteBlock          (UINT offset, UINT count, STEPREG *data, UINT inc) = 0;
    virtual ULONG   ReadBlock           (UINT offset, UINT count, STEPREG *data) = 0;
    virtual void    ClearPipeLine       (UINT offset) {}

    virtual ULONG   ReadBoxFlashHeader  (UINT /*box*/,  StiFlashHeader& /*flash*/) {return 1;}
    virtual BOOL    FlashIdPresent      (UINT /*box*/)                         {return FALSE;}

    virtual void    StiWait             (UINT uSeconds) = 0;
    virtual void    WaitWithBoxWrite    (UINT uSeconds) = 0;
    virtual void    WaitWithSlotWrite   (UINT uSec, UINT slot) = 0;

    virtual ULONG   ReadBurst           (UINT /*offset*/, UINT /*count*/, STEPREG * /*data*/) {return 1;}

    virtual ULONG   WriteSsbiRegister   (UINT /*offset*/, STEPREG   /*data*/) {return 1;}
    virtual ULONG   ReadSsbiRegister    (UINT /*offset*/, STEPREG * /*data*/) {return 1;}
    virtual BOOL    EnableHugeBus       () { return FALSE; }

    virtual ULONG   SequencerRegisterWrite(UINT /*offset*/, UINT      /*data*/) {return 1;}
    virtual ULONG   SequencerRegisterRead (UINT /*offset*/, UINT    * /*data*/) {return 1;}
    virtual ULONG   SequencerRegisterWrite(UINT /*offset*/, STEPREG   /*data*/) {return 1;}
    virtual ULONG   SequencerRegisterRead (UINT /*offset*/, STEPREG * /*data*/) {return 1;}
    virtual ULONG   WaitForSequencer      (int timeout) = 0;
    virtual BOOL    RealTimeQueueAvailable(void)                       {return FALSE;}
    virtual ULONG   HoldStepBusQueue      (BOOL /*hold*/)                  {return 1;}
	virtual CX_BUS_TYPE GetStepBusType    (void) = 0;
};

class StiStepBus1 : public StiTesterIO
{
    BOOL    InitializeIO        ();
    virtual ~StiStepBus1        ()            {};
public:
    StiStepBus1                 () {InitializeIO();}
    BOOL    OemTesterPresent    (void);
    ULONG   WriteRegister       (UINT offset, STEPREG data);
    ULONG   ReadRegister        (UINT offset, STEPREG *data, BOOL doPreRead = TRUE);
    ULONG   WriteBlock          (UINT offset, UINT count, STEPREG *data, UINT inc);
    ULONG   ReadBlock           (UINT offset, UINT count, STEPREG *data);
    void    ClearPipeLine       (UINT offset);

    ULONG   ReadBoxFlashHeader  (UINT box,  StiFlashHeader& flash);
    BOOL    FlashIdPresent      (UINT box);

    void    StiWait             (UINT uSeconds);
    void    WaitWithBoxWrite    (UINT uSeconds);
    void    WaitWithSlotWrite   (UINT uSeconds, UINT slot);

    ULONG ReadBurst             (UINT offset, UINT count, STEPREG *data);
    ULONG SequencerRegisterWrite(UINT offset, UINT   data);
    ULONG SequencerRegisterRead (UINT offset, UINT  *data);
    ULONG SequencerRegisterWrite(UINT offset, STEPREG  data) {return StiTesterIO::SequencerRegisterWrite(offset, data);} // supress warning on Workshop compiler
    ULONG SequencerRegisterRead (UINT offset, STEPREG *data) {return StiTesterIO::SequencerRegisterRead(offset, data);}
    ULONG WaitForSequencer      (int timeout);
	CX_BUS_TYPE GetStepBusType  (void);
}; // end class StiStepBus1

class hssbigbox;
class StiStepBus2 : public StiTesterIO
{
 protected: 
    virtual ~StiStepBus2        ()            {};
    BOOL    InitializeIO        ();
 public:
    StiStepBus2                 () {InitializeIO();}
    BOOL    BusFault            (void);
    BOOL    BusIsDead           (STEPREG reg);
    ULONG   WriteRegister       (UINT offset, STEPREG data);
    ULONG   ReadRegister        (UINT offset, STEPREG *data, BOOL doPreRead = TRUE);
    ULONG   WriteBlock          (UINT offset, UINT count, STEPREG *data, UINT inc);
    ULONG   ReadBlock           (UINT offset, UINT count, STEPREG *data);

    void    StiWait             (UINT uSeconds);
    void    WaitWithBoxWrite    (UINT uSeconds);
    void    WaitWithSlotWrite   (UINT uSeconds, UINT slot);

    ULONG ReadBurst             (UINT offset, UINT count, STEPREG *data);
    ULONG WriteSsbiRegister     (UINT offset, STEPREG  data);
    ULONG ReadSsbiRegister      (UINT offset, STEPREG *data);
    BOOL  EnableHugeBus         ();

    ULONG SequencerRegisterWrite(UINT offset, UINT     data);
    ULONG SequencerRegisterRead (UINT offset, UINT    *data);
    ULONG SequencerRegisterWrite(UINT offset, STEPREG  data);
    ULONG SequencerRegisterRead (UINT offset, STEPREG *data);
    ULONG WaitForSequencer      (int timeout);
    BOOL  RealTimeQueueAvailable(void);
    ULONG HoldStepBusQueue      (BOOL hold);
	CX_BUS_TYPE GetStepBusType  (void);

protected:
    void    BurstReadSetup      (UINT offset, UINT count);
    hssbigbox* m_hssBox;
}; // end class StiStepBus2
