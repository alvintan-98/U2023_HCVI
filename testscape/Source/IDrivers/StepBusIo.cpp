/*
 * Copyright (c) 2000-2011 LTX-Credence
 * All Rights Reserved
 */
//-----------------------------------------------------------------------------
// Low level I/O to the step bus, and hooks back to test executive.
//-----------------------------------------------------------------------------

#pragma GCC diagnostic ignored "-Wdeprecated-declarations"

#include "IDriversRes.h"
#include "StepBus2TesterBus.h"
#include "Sequencer.h"
#include <errno.h>
#include <sys/types.h>
#include <semaphore.h>
#include <sys/ipc.h>
#include <unistd.h>
#include <sys/shm.h>
#include <string.h>
#include <sys/time.h>
#include <pthread.h>
#include <signal.h>

#include "TraceMessage.h"
#include "InstrumentConfig.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"

namespace {
    BOOL g_termSafeSetup = FALSE;
    UINT g_diagnosticFlags = INITIAL_DIAGS;
    BOOL g_realTimeFifoHeld = FALSE;
    BOOL g_isEmulating = FALSE;
    BOOL g_suppressRegisterIO = FALSE;
    StiInstrumentConfig* g_instrumentConfig = NULL;

    StiTesterIO* g_activeBus = NULL;

    const char* lowLevel = "Low Level Driver";
    const char* moduleId = "Step Bus I/O";
}
#include "UnisonDriver.h"

using namespace LTXC;


extern BOOL g_sequencerRunning;

// Global space definition:
StiMessageList* g_messageList = NULL;

void SuppressRegisterIO (BOOL in)
{
	g_suppressRegisterIO = in;
}

void SetEmulating (BOOL in)
{
	g_isEmulating = in;
}

BOOL IsHWEmulating ()
{
	return g_isEmulating;
}

void SetDiagnosticFlags (UINT in)
{
	g_diagnosticFlags = in;
}

UINT GetDiagnosticFlags ()
{
	return g_diagnosticFlags;
}

void SetMessageList (StiMessageList* messageList)
{
	g_messageList = messageList;
}

StiMessageList* GetMessageList ()
{
	return g_messageList;
}

void SetTraceFilter (UINT in)
{
    if (g_messageList)
        g_messageList->SetTransportFilter (in);
}


void SetInstrumentConfig (StiInstrumentConfig* instrumentConfig)
{
	g_instrumentConfig = instrumentConfig;
}

StiInstrumentConfig* GetInstrumentConfig ()
{
	return g_instrumentConfig;
}

StiTestHeadBoard* GetTestHeadBoard (UINT slot)
{
    StiTestHeadBoard* board = NULL;
    if (g_instrumentConfig)
        if (slot < OEM_TOTAL_HSS_SLOTS)
            board = g_instrumentConfig->GetTHBoardPtr(slot);
	return board;
}

StiTestHeadBoard* GetTestHeadBoard (UINT slot, TESTHEAD_SLOT_TYPE slotType)
{
    StiTestHeadBoard* board = NULL;
    if (g_instrumentConfig)
        if (slot < OEM_TOTAL_HSS_SLOTS)
            if (g_instrumentConfig->GetTHSlotType(slot) == slotType)
                board = g_instrumentConfig->GetTHBoardPtr(slot);
	return board;
}


StiBox* GetBox (UINT boxNum, BOX_TYPE boxType)
{
    StiBox* box = NULL;
    if (g_instrumentConfig)
        if (boxNum < OEM_BOXES)
            if (g_instrumentConfig->GetBoxType(boxNum) == boxType)
                box = g_instrumentConfig->GetBoxPtr(boxNum);
	return box;
}

TESTHEAD_SLOT_TYPE StiGetBoardType (UINT slot)
{
    TESTHEAD_SLOT_TYPE slotType = TH_SLOT_EMPTY;
    if (g_instrumentConfig)
        slotType = g_instrumentConfig->GetTHSlotType(slot);
    return slotType;
}

BOX_TYPE StiGetBoxType (UINT box)
{
    BOX_TYPE boxType = BOX_EMPTY;
    if (g_instrumentConfig)
        boxType = g_instrumentConfig->GetBoxType(box);
    return boxType;
}

SYS_TYPE StiGetSysType ()
{
    SYS_TYPE sysType = SYS_UNKNOWN;
    if (g_instrumentConfig)
        sysType = g_instrumentConfig->GetSysType();
    return sysType;
}

void TraceIDriver (const char * messageText, TESTHEAD_SLOT_TYPE driverId)
{
    StiMessageList* messageList = GetMessageList();
    if (messageList)
    {
        if (messageList->GetTransportFilter() & MESSAGE_FILTER_IDRIVER)
        {
            StiTraceMessage message;
            message.SetMessage(messageText);
            message.SetModule("Instrument Driver");
            message.SetObjectId(StiInstrumentConfig::GetBoardTypeString(driverId));
            message.SetType(MESSAGE_TYPE_IDRIVER);
            messageList->AddMessage(message);
        }
    }
}

static void TraceStepBus (UINT slot, STEPBUS_TRACE_TYPE type, UINT pinAddress, UINT data)
{
//-----------------------------------------------------------------------------
// Trace all I/O to the step bus for this driver.  Takes the place of a logic analyzer.
// This level of traces must be specifically actived in the test program.
// The number of message generated can be excessive and will affect performance.
// Typically used for instrument driver debug.
//-----------------------------------------------------------------------------
    if (g_messageList)
    {
        StiMessageList& messageList = *g_messageList;
        if (messageList.GetTransportFilter() & MESSAGE_FILTER_STEPBUS)
        {
            StiTraceMessage message;
            char* messageText = new char[512];
            const char * typeString = LoadIDriverString (+IDS_STEP_TRACES + type);
            sprintf (messageText, LoadIDriverString(IDS_STEP_MESSAGE_TYPE), typeString, pinAddress, data);
            message.SetMessage(messageText);
            message.SetModule(moduleId);
            const char* objectId = lowLevel;
            if (g_instrumentConfig)
                objectId = StiInstrumentConfig::GetBoardTypeString(g_instrumentConfig->GetTHSlotType(slot));
            message.SetObjectId(objectId);
            message.SetType(MESSAGE_TYPE_STEPBUS);
            messageList.AddMessage(message);
            delete[] messageText;
        }
    }
}

static void TraceStepBusSsbi (STEPBUS_TRACE_TYPE type, UINT pinAddress, UINT data)
{
//-----------------------------------------------------------------------------
// Trace all I/O to the step bus for this driver.  Takes the place of a logic analyzer.
// This level of traces must be specifically actived in the test program.
// The number of message generated can be excessive and will affect performance.
// Typically used for instrument driver debug.
//-----------------------------------------------------------------------------
    if (g_messageList)
    {
        StiMessageList& messageList = *g_messageList;
        if (messageList.GetTransportFilter() & MESSAGE_FILTER_STEPBUS)
        {
            StiTraceMessage message;
            char* messageText = new char[512];
            const char * typeString = LoadIDriverString (+IDS_STEP_TRACES + type);
            sprintf (messageText, LoadIDriverString(IDS_STEP_MESSAGE_TYPE), typeString, pinAddress, data);
            message.SetMessage(messageText);
            message.SetModule(moduleId);
            message.SetObjectId("Ssbi");
            message.SetType(MESSAGE_TYPE_STEPBUS);
            messageList.AddMessage(message);
            delete[] messageText;
        }
    }
}

static void TraceStepBusQueue (BOOL hold)
{
//-----------------------------------------------------------------------------
// Trace all stepbus 2 FIFO management.  Takes the place of a logic analyzer.
// This level of traces must be specifically actived in the test program.
// The number of message generated can be excessive and will affect performance.
// Typically used for instrument driver debug.
//-----------------------------------------------------------------------------
    if (g_messageList)
    {
        StiMessageList& messageList = *g_messageList;
        if (messageList.GetTransportFilter() & MESSAGE_FILTER_STEPBUS)
        {
            StiTraceMessage message;
            const char* messageText = "Stepbus 2 FIFO queue released.";
            if (hold)
                messageText = "Stepbus 2 FIFO queue held.";
            message.SetMessage(messageText);
            message.SetModule(moduleId);
            message.SetObjectId("Ssbi");
            message.SetType(MESSAGE_TYPE_STEPBUS);
            messageList.AddMessage(message);
        }
    }
}

static void TraceStepBusWait (UINT writes)
{
//-----------------------------------------------------------------------------
// Trace all stepbus WaitWithBoxWrite functions.
// This level of traces must be specifically actived in the test program.
// The number of message generated can be excessive and will affect performance.
// Typically used for instrument driver debug.
//-----------------------------------------------------------------------------
    if (g_messageList)
    {
        StiMessageList& messageList = *g_messageList;
        if (messageList.GetTransportFilter() & MESSAGE_FILTER_STEPBUS)
        {
            StiTraceMessage message;
            char* messageText = new char[512];
            sprintf (messageText, "WaitWithBoxWrite (%d) microseconds.", writes);
            message.SetMessage(messageText);
            message.SetModule(moduleId);
            message.SetObjectId("Ssbi");
            message.SetType(MESSAGE_TYPE_STEPBUS);
            messageList.AddMessage(message);
            delete[] messageText;
        }
    }
}

static void TraceLegal (UINT slot, UINT offset)
{
    StiMessageList* messageList = GetMessageList();
    if (messageList)
    {
        if (messageList->GetTransportFilter() & MESSAGE_FILTER_SHADOW)
        {
            UINT page = 0;
            StiTestHeadBoard* testHeadBoard = GetTestHeadBoard (slot);
            if (testHeadBoard)
                page = testHeadBoard->GetPageNumber();
            char messageText[512];
            if (page)
                sprintf (messageText, LoadIDriverString (IDS_DPCDRIVER_TRACE24), slot, page, offset);
            else
                sprintf (messageText, LoadIDriverString (IDS_DRIVER_TRACE25), slot, offset);
            StiTraceMessage message;
            message.SetMessage(messageText);
            message.SetModule(moduleId);
            const char* objectId = lowLevel;
            if (g_instrumentConfig)
                objectId = StiInstrumentConfig::GetBoardTypeString(g_instrumentConfig->GetTHSlotType(slot));
            message.SetObjectId(objectId);
            message.SetType(MESSAGE_TYPE_SHADOW);
            messageList->AddMessage(message);
        }
    }
}

static void TraceShadow (UINT slot, UINT offset, UINT page, STEPREG shadowData, STEPREG regData)
{
    StiMessageList* messageList = GetMessageList();
    if (messageList)
    {
        if (messageList->GetTransportFilter() & MESSAGE_FILTER_SHADOW)
        {
            char messageText[512];
            if (page)
                sprintf (messageText, LoadIDriverString (IDS_DPCDRIVER_TRACE23), slot, page, offset, shadowData, regData);
            else
                sprintf (messageText, LoadIDriverString (IDS_DRIVER_TRACE22), slot, offset, shadowData, regData);
            StiTraceMessage message;
            message.SetMessage(messageText);
            message.SetModule(moduleId);
            const char* objectId = lowLevel;
            if (g_instrumentConfig)
                objectId = StiInstrumentConfig::GetBoardTypeString(g_instrumentConfig->GetTHSlotType(slot));
            message.SetObjectId(objectId);
            message.SetType(MESSAGE_TYPE_SHADOW);
            messageList->AddMessage(message);
        }
    }
}

STEPREG GetShadowedRegister (UINT slot, UINT offset)
{
    StiTestHeadBoard* testHeadBoard = GetTestHeadBoard (slot);
    STEPREG shadowReg;
    if (testHeadBoard)
	{
        UINT diagnosticFlags = g_diagnosticFlags;
        if (g_isEmulating)  // Force the use of the shadow.
            diagnosticFlags &= ~(DIAGS_NO_READ_SHADOW | DIAGS_CHECK_SHADOW);
        if (IsSeqRecording() || g_realTimeFifoHeld)
            shadowReg = testHeadBoard->GetShadowedRegister (offset);
        else if (testHeadBoard->IsRegisterMustShadow(offset))
            shadowReg = testHeadBoard->GetShadowedRegister (offset);
    	else if (testHeadBoard->IsRegisterNoShadow(offset) || diagnosticFlags & DIAGS_NO_READ_SHADOW)
	    	ReadRegister (slot, offset, &shadowReg);
        else
    	{   // this register is Read Write.
            shadowReg = testHeadBoard->GetShadowedRegister (offset);
	        if (diagnosticFlags & DIAGS_CHECK_SHADOW)
    		{
	    		STEPREG stepReg;
		    	ReadRegister (slot, offset, &stepReg);
			    if (shadowReg != stepReg)
    	            TraceShadow (slot, offset, testHeadBoard->GetPageNumber(), shadowReg, stepReg);
	    	    shadowReg = stepReg;
		    }
    	}
	}
	else
	    ReadRegister (slot, offset, &shadowReg);
    return shadowReg;
}

void ShadowRegister (UINT slot, UINT pinAddress, STEPREG data)
{
//-----------------------------------------------------------------------------
// Shadows the register in the board class.
//-----------------------------------------------------------------------------
    if (g_instrumentConfig)
        if (slot < OEM_TOTAL_HSS_SLOTS)
        {
            StiTestHeadBoard* testHeadBoard = g_instrumentConfig->GetTHBoardPtr(slot);
            if (testHeadBoard)
                testHeadBoard->ShadowRegister (pinAddress, data);
        }
}

BOOL SetupSequenceRegisterShadow (void)
{
    return g_instrumentConfig->SetupSequenceRegisterShadow();
}

void RemoveSequenceRegisterShadow (void)
{
    g_instrumentConfig->RemoveSequenceRegisterShadow();
}

static UINT GetSlotAddress(UINT slot)
    {
//-----------------------------------------------------------------------------
// Calculates a slot address with an encoded cage number.
//-----------------------------------------------------------------------------
    // Slot also includes the cage.
    return ((slot & 0x000003FF) << 9);
}

#include "hssbox.h"
namespace {
    StiTesterIO *getStepBus() {
        hssinterface &hss(hssinterface::get());
        LTXC::Core::TesterBusIf tbif;

        if (hss.hwIsAvailable() || 
            Core::TesterBus::InstrumentTable::getInstrumentTable().getAllSlots().any()) 
            g_activeBus = new StepBus2TesterBus();
        else
            g_activeBus = new StiStepBus1();
 
        SetActiveSequencer (g_activeBus->GetStepBusType(), g_activeBus); // g_activeBus required for testerbus sequencer
        return g_activeBus;
    }
}

StiTesterIO &StiTesterIO::GetTesterIO() {
    static StiTesterIO *self(getStepBus()); // Compiler assure 1time thread-safe construction.
    return *self;
}

CX_BUS_TYPE GetBusType ()
{
	return g_activeBus->GetStepBusType();
}

void WaitWithBoxWrite(UINT uSec)
{
//-----------------------------------------------------------------------------
// For small waits.  1 write ~= 1uS.  Don't do to many.
//-----------------------------------------------------------------------------
    if (IsSeqRecording())
    {
		if (uSec > 0)

		SeqWait((double) uSec * 0.000001);
    }
    else
    {
        Core::HWContext::getCurrentThreadHWContext().usDelay().wait();

        TraceStepBusWait(uSec);
        g_activeBus->WaitWithBoxWrite(uSec);
    }
}

void WaitWithSlotWrite(UINT uSeconds, UINT slot)
{
    if (IsSeqRecording())
    {
		if (uSeconds > 0)

        SeqWait((double) uSeconds * 0.000001);
    }
    else
    {
        Core::HWContext::getCurrentThreadHWContext().usDelay().wait();

        TraceStepBusWait(uSeconds);
        g_activeBus->WaitWithSlotWrite(uSeconds, slot);
    }
}

static BOOL RegisterAccessIllegal(UINT slot, UINT offset)
{
//-----------------------------------------------------------------------------
// Logic that allows instrument drivers to check for access to undefined registers.
//-----------------------------------------------------------------------------
    BOOL illegal = FALSE;
//    if (GetDiagnosticFlags() & DIAGS_ILLEGAL_REG)
    if (GetDiagnosticFlags() & DIAGS_IDRIVER)
    {
        illegal = TRUE;
        StiTestHeadBoard* testHeadBoard = GetTestHeadBoard (slot);
        if (testHeadBoard)
            illegal = testHeadBoard->IsRegisterIllegal(offset);
        if (slot == 30 || slot == 31)
            illegal = FALSE;
    }
    return illegal;
}

ULONG WriteRegister(UINT slot, UINT offset, STEPREG data)
{
//-----------------------------------------------------------------------------
// Step bus writes with address calcuation, tracing and shadowing.
//-----------------------------------------------------------------------------
    if (g_suppressRegisterIO)
        return 0;
    ULONG slotAddress = GetSlotAddress (slot);
    ULONG pinAddress = slotAddress + offset;
    ULONG status = 0;
    if (IsSeqRecording())
    {
        ShadowRegister (slot, offset, data);
        SequenceWrite (0x0F, 0, pinAddress, data);
    }
    else if (g_sequencerRunning)
	{
		char errorMessage[ 1024 ];
		snprintf( errorMessage, 1024, "WriteRegister : Attempted register write while sequencer is running : slot %d, reg offset %d", slot, offset );
		TESTHEAD_SLOT_TYPE	slotType = StiGetBoardType( slot );
		TraceIDriver( errorMessage, slotType );
	}	
    else {
        TraceStepBus (slot, ST_TYPE_WRITE, pinAddress, data);
        ShadowRegister (slot, offset, data);
        status = g_activeBus->WriteRegister(pinAddress, data);
    }
    return status;
}

ULONG ReadRegister(UINT slot, UINT offset, STEPREG *data, BOOL doPreRead)
{
//-----------------------------------------------------------------------------
// Step bus reads with address calcuation, tracing and shadowing.
// Also does dual read to accomidate a hardware flaw.
//-----------------------------------------------------------------------------
    if (g_suppressRegisterIO)
        return 0;
    ULONG slotAddress = GetSlotAddress (slot);
    ULONG pinAddress = slotAddress + offset;
    ULONG value = 0;

    if (IsSeqRecording())
        FaultSequence ();
    else if (g_sequencerRunning)
	{
		char errorMessage[ 1024 ];
		snprintf( errorMessage, 1024, "ReadRegister : Attempted register read while sequencer is running : slot %d, reg offset %d", slot, offset );
		TESTHEAD_SLOT_TYPE	slotType = StiGetBoardType( slot );
		TraceIDriver( errorMessage, slotType );
	}
    else if (g_realTimeFifoHeld)
	{
		char errorMessage[ 1024 ];
		snprintf( errorMessage, 1024, "ReadRegister : Attempted register read while real time FIFO held : slot %d, reg offset %d", slot, offset );
		TESTHEAD_SLOT_TYPE	slotType = StiGetBoardType( slot );
		TraceIDriver( errorMessage, slotType );
	}
    else
    {
        g_activeBus->ReadRegister(pinAddress, data, doPreRead);
        TraceStepBus (slot, ST_TYPE_READ, pinAddress, *data);
        ShadowRegister (slot, offset, *data);
    }
    return value;
}

void ClearPipeLine (UINT slot, UINT offset)
{
    ULONG slotAddress = GetSlotAddress (slot);
    ULONG pinAddress = slotAddress + offset;

    if (IsSeqRecording())
        FaultSequence ();
    else if (g_sequencerRunning)
	{
		char errorMessage[ 1024 ];
		snprintf( errorMessage, 1024, "ClearPipeLine : Attempted register read while sequencer is running : slot %d, reg offset %d", slot, offset );
		TESTHEAD_SLOT_TYPE	slotType = StiGetBoardType( slot );
		TraceIDriver( errorMessage, slotType );
	}
    else 
        g_activeBus->ClearPipeLine(pinAddress);
    if (RegisterAccessIllegal(slot, offset))
        TraceLegal (slot, offset);
}

ULONG ReadBlock(UINT slot, UINT offset, UINT count, STEPREG *data )
{
    ULONG slotAddress = GetSlotAddress (slot);
    ULONG pinAddress = slotAddress + offset;

    return g_activeBus->ReadBlock(pinAddress, count, data);
}

ULONG WriteBlock(UINT slot, UINT offset, UINT count, STEPREG *data, UINT inc)
{
    ULONG slotAddress = GetSlotAddress (slot);
    ULONG pinAddress = slotAddress + offset;
    return g_activeBus->WriteBlock(pinAddress, count, data, inc);
}

ULONG SetBits (UINT slot, UINT offset, STEPREG data)
{
    STEPREG shadowReg = GetShadowedRegister (slot, offset);
    shadowReg |= data;
    return WriteRegister(slot, offset, shadowReg);
}

ULONG ClearBits (UINT slot, UINT offset, STEPREG data)
{
    STEPREG shadowReg = GetShadowedRegister (slot, offset);
    data = ~ data;
    shadowReg &= data;
    return WriteRegister(slot, offset, shadowReg);
}

#define MAX_DUT_BUS_OFFSET 16

ULONG WriteDutBusRegister (UINT slot, UINT offset, STEPREG data)
{
    ULONG slotAddress;
    ULONG status = 0;
	ULONG pinAddress;

	// DUT site bus resides in Slot 0 % 32 address space
	slotAddress = GetSlotAddress (BackPlaneSlotForCageSlot(slot));
	pinAddress = slotAddress + offset + 0x0080;
    if (offset < MAX_DUT_BUS_OFFSET)
    {
		if (IsSeqRecording())
		{
			ShadowRegister(0,pinAddress,data);
			SequenceWrite(0x0f,0,pinAddress,data);
			status = TRUE;
		}
		else if (g_sequencerRunning)
		{
			char errorMessage[ 1024 ];
			snprintf( errorMessage, 1024, "WriteDutBusRegister : Attempted DUT bus register write while sequencer is running : slot %d, reg offset %d", slot, offset );
			TESTHEAD_SLOT_TYPE	slotType = StiGetBoardType( slot );
			TraceIDriver( errorMessage, slotType );
			status = FALSE;
		}
		else
		{
            status = g_activeBus->WriteRegister(pinAddress, data);
		}
    }
	else status = FALSE;
    return status;
}

ULONG ReadDutBusRegister(UINT slot, UINT offset, STEPREG* data, BOOL doPreRead)
{
    ULONG status = 0;
    ULONG slotAddress;
	ULONG pinAddress; 

    if (offset < MAX_DUT_BUS_OFFSET)
    {
		slotAddress = GetSlotAddress (BackPlaneSlotForCageSlot(slot));
        pinAddress = slotAddress + offset + 0x0080;
        status = g_activeBus->ReadRegister(pinAddress, data, doPreRead);
    }
	else 
        status = FALSE;
    return status;
}

#define  CDEEPROM_WRDS_CMD	0x80   /* Disable writes and stores */
#define  CDEEPROM_WREN_CMD	0x84   /* Enable writes and stores */
#define  CDEEPROM_STORE_CMD	0x81   /* Store RAM in eeproms */
#define  CDEEPROM_WRITE_CMD 0x83   /* Write data into RAM */

#define CDEEPROM_READ_CMD 0x87 //2#10000111   // The READ command for the EEPROM
#define CDEEPROM_RCL_CMD  0x85  // 2#10000101   // The RECALL command for the EEPROM

//EEPROM register bits.
#define EEPROM_WRITE_DATA       0x0001
#define EEPROM_READ_DATA        0x0080
#define EEPROM_CLOCK            0x0002
#define EEPROM_WRITE_PROTECT    0x0004

static void EEROM_2444_line (unsigned short reg_value)
{
	//set cx register offset 8 slot 0 to (reg_value)
	WriteRegister(0, 8, reg_value  );
	WaituSec(1);
    
	//Raise SK line (keeping data intact on line)
	reg_value = reg_value + 2 ;
	//set cx register offset 8 slot 0 to (reg_value)
	WriteRegister(0, 8, reg_value );
	WaituSec(1);
    
	//Lower SK line
	reg_value = reg_value - 2 ;
	//set cx register offset 8 slot 0 to (reg_value)
	WriteRegister(0, 8, reg_value );
	WaituSec(1);
}

static unsigned short EEROM_2444_send_cmd  (unsigned short cmd)
{ 
    unsigned short ee_read = 0;     // Anything the EEPROM may return
    unsigned short idx, n ;       // Generic counters
    unsigned short reg_value ;  //  The value being sent/recieved to/from the CX register
    unsigned short temp_value;  // A generic variable
    unsigned short cmd_type;    // The value of bits 1,2 of the command 
                                //(4 for RCL and WREN, 6 for READ, 2 for WRITE)

   // set cx dutsite cage 0 register 0  to 0
   WriteDutBusRegister(0,0,0);

   WaituSec(1);

   //set cx register offset 8 slot 0 to 2#00000100
   WriteRegister(0, 8, 0x4 );

   WaituSec(1);
   
   //set cx dutsite cage 0 register 0  to 1 
   WriteDutBusRegister(0,0,1);

   WaituSec(1);
   
    
//Which command is it?
cmd_type = cmd & 2 ;
cmd_type = cmd_type + (cmd & 4)  ;

//Regardless of command type we allways send
////////////////
//Send Command//
////////////////    
n = 128 ;
reg_value = 0 ;
       for (idx=8;idx>=1;idx--)
        {
         //Get the ith bit of the command
         temp_value = (cmd & n); //To check if ith bit is a '1' we do a logical AND
                         // of the word and the value of the bit we're checking
         reg_value = 0; //2#00000000                      
                         
        
         //Put data on DI line    
        //If the ith bit is not a zero set the register's data bit to '1'
         if (temp_value != 0 )
             {
             reg_value = reg_value + 1;
             }        

    //set cx register offset 8 slot 0 to (reg_value)

    WriteRegister(0, 8,reg_value  );
    WaituSec(1);
    
//Raise SK line (keeping data intact on line)
    reg_value = reg_value + 2 ;
    //set cx register offset 8 slot 0 to (reg_value)
    WriteRegister(0, 8,reg_value );
    WaituSec(1);
    
//Lower SK line
    reg_value = reg_value - 2 ;
    //set cx register offset 8 slot 0 to (reg_value)
    WriteRegister(0, 8,reg_value );

    WaituSec(1);
    
    n = n / 2 ;
    } // end_for

////////////////////////-
//Check for return data//
////////////////////////-
//We only check for return data if the command was a read.
if ( cmd_type == 6) 
{
    n = 32768;

    for (idx=1;idx<=16;idx++)
        {
        temp_value = 0 ;
    //Send Clock Pulse

        //set cx register offset 8 slot 0 to 2#00000001
        WriteRegister(0, 8,0x1 );

        WaituSec(1);

//First bit is clocked on falling edge of 8th clock cycle
        if ( idx == 1) {
           // read cx register offset 8 slot 0 into reg_value
            ReadRegister(0, 8, &reg_value, TRUE);
            temp_value = (reg_value & 128) ;

            if (temp_value != 0 ) {
                ee_read = (ee_read | n) ;
                }
            }

    if (idx > 1) { 
        // set cx register offset 8 slot 0 to 2#00000011
        WriteRegister(0, 8, 0x3 );

        WaituSec(1);
        //Read register for recieved data
        //read cx register offset 8 slot 0 into reg_value
        ReadRegister(0, 8, &reg_value, FALSE);

        //printf(" ReadRegister reg_value >1 = %d\n",reg_value);

        WaituSec(1);
        //set cx register offset 8 slot 0 to 2#00000001
        WriteRegister(0, 8, 0x1 );

        WaituSec(1);
        
    //Everytime a '1' appears in the 8th spot of the register,
    //put a '1' in the ith location of the return value.
        temp_value = (reg_value & 128);
        if (temp_value != 0){
            ee_read = (ee_read | n) ;
        }
        
    }
     n = n / 2;
     
    } //end_for
}  //end_if

    // set cx dutsite cage 0 register 0  to 0
    WriteDutBusRegister(0,0,0);

//return_val = return_val -> 1
    return (ee_read);

}
   
static void EEROM_2444_send_data  (unsigned short addr, unsigned short data)
{ 
    unsigned short i, n ;       // Generic counters
    unsigned short reg_value ;  //  The value being sent/recieved to/from the CX register
    unsigned short temp_value;  // A generic variable
	unsigned short cmd;	//command + address

	// set cx dutsite cage 0 register 0  to 0


	WriteDutBusRegister(0,0,0);
	WaituSec(1);
	//set cx register offset 8 slot 0 to 2#00000100
	WriteRegister(0, 8, 0x4 );
	WaituSec(1);
	//set cx dutsite cage 0 register 0  to 1 
	WriteDutBusRegister(0,0,1);
	WaituSec(1);
   
	n = 128 ; //0x80
	cmd = CDEEPROM_WRITE_CMD | (addr << 3);
	for (i = 8; i >= 1; i--) {
         //Get the ith bit of the command
         temp_value = (cmd & n); //To check if ith bit is a '1' we do a logical AND
                         		// of the word and the value of the bit we're checking
         reg_value = 0; //2#00000000                      
                         
		//Put data on DI line    
		//If the ith bit is not a zero set the register's data bit to '1'
		if (temp_value != 0 ) {
             reg_value = reg_value + 1;
		}        
		EEROM_2444_line (reg_value);
		n = n / 2 ;
    } 

	n = 32768; //0x8000
	for (i = 16; i >= 1; i--) {
		temp_value = (data & n);
		reg_value = 0; //2#00000000                      
		if (temp_value != 0 ) reg_value = reg_value + 1;
		EEROM_2444_line (reg_value);
		n = n / 2 ;
    } 

    // set cx dutsite cage 0 register 0  to 0
    WriteDutBusRegister(0,0,0);
}

static STISTATUS ReadEEProm_HF_2444  (StiFlashHeader& eeProm)
{

    int idx;   
    STISTATUS status = STISTATUS_OK;
    STEPREG initial_dutdata;
    unsigned short eeprom_cmd;
    unsigned short eeprom_cont[16]={0};
    unsigned short eeprom_temp; 
    unsigned long snum = 0;
    unsigned long serial_numeric = 0;
    char  serial_alpha;
    char buf[10];

    //  read cx register offset 8 slot 0 into init_dut
    ReadRegister(0, 8, &initial_dutdata, TRUE);

    //printf(" ReadRegister initial_dutdata %d \n",initial_dutdata);
    //Recall ROM contents into RAM
	WaituSec(1);
    EEROM_2444_send_cmd(CDEEPROM_RCL_CMD);

    /*  //////////////////////////
        // Read contents EEPROM //
        ////////////////////////// */
    // Initialize the command to read first address
    eeprom_cmd = CDEEPROM_READ_CMD ;
    eeprom_cont[0] = 0 ;

    //Loop through all addresses
     for (idx=0;idx<16;idx++)
     {
    // Send Command and record result
    eeprom_cont[idx] = EEROM_2444_send_cmd(eeprom_cmd);
	if (idx==0)  /* For part ID confirm valid  SPR 102806 */
	{      
		if ( eeprom_cont[0] > 9999) /* Invalid id */
		{ 
			/* Try Again */
			WaituSec(200);  
			EEROM_2444_send_cmd(CDEEPROM_RCL_CMD);
			WaituSec(1);  
    		eeprom_cont[0] = EEROM_2444_send_cmd(eeprom_cmd); 
			if (eeprom_cont[0] > 9999)
			{ 
				WriteRegister(0, 8, initial_dutdata);
				status = STISTATUS_ERROR ;
				return status;
			}
		}
      
		/* Read it again to verify */
		eeprom_temp =  EEROM_2444_send_cmd(eeprom_cmd);
	
		if (eeprom_temp != eeprom_cont[0])
		{     		
			WaituSec(100);  
			EEROM_2444_send_cmd(CDEEPROM_RCL_CMD);
			WaituSec(1);  
			eeprom_cont[0] =  EEROM_2444_send_cmd(eeprom_cmd);
		}	
	} 

    // Increment address
    eeprom_cmd = eeprom_cmd + 0x8; // 2#00001000
    
    // Uncomment next line to print results
       // printf( " eeprom [%d] = %d\n",idx,eeprom_cont[idx]) ;
    }

     eeProm.SetCompany ("LTX");

    /* Test for valid part # */
    if ( eeprom_cont[0] >= 9999)
     	{
	WriteRegister(0, 8, initial_dutdata);
	status = STISTATUS_ERROR ;
	return status;
	}

     /* Process serial part number */
     sprintf(buf,"865-%d",eeprom_cont[0]);
    // printf(" part buffer = %s\n",buf);
     eeProm.SetPartNumber (buf);

     /* Process board revsion */
     sprintf(buf,"%c%c",(eeprom_cont[1]&0xff00)>>8,eeprom_cont[1] & 0xff );
    //printf(" rev buffer = %s\n",buf);
     eeProm.SetBoardRevision (buf);

     /* Process serial number */
     snum = ((unsigned long)eeprom_cont[2] << 16) | (unsigned long)eeprom_cont[3];
	 if (isalpha( snum >> 24)) {
     	serial_alpha   = (char) (snum >> 24);
		sprintf(buf,"%1c",serial_alpha);
	 	eeProm.SetSerialAlpha (buf);
	 } else {
	 	eeProm.SetSerialAlpha ("");
	 }

     serial_numeric = snum & 0x00FFFFFF; 
     sprintf(buf,"%d",(int)serial_numeric);
     //printf(" ser num buffer = %s\n",buf);
     eeProm.SetSerialNumber (buf);
	 

     /* Process board version  */
     sprintf(buf,"%d",(eeprom_cont[4]>>8));      
     //printf(" version  buffer = %s\n",buf);
     eeProm.SetBoardVersion (buf) ;

     /* Process  date code  */
     sprintf(buf,"%02d/%02d/%02d",eeprom_cont[8]>>5 & 0xf,eeprom_cont[8] & 0x1f , ((eeprom_cont[8]>>9 ) & 0x7f) - 20);
     //printf(" date code  buffer = %s\n",buf);
     eeProm.SetTimeStamp (buf);

     //Restore DUT I/O
     //  WriteRegister         (UINT slot, UINT offset, STEPREG data);
     WriteRegister(0, 8, initial_dutdata);

     return status;
}

static STISTATUS WriteEEProm_HF_2444  (StiFlashHeader& eeProm)
{
    STISTATUS status = STISTATUS_OK;
	unsigned short eeprom_cont[16]={0}; 
	unsigned char * ptr;
	unsigned short sum, chksum1, chksum2;
	unsigned char n; 
	int len;
	char * cpt;
    
	//Recall ROM contents into RAM
    EEROM_2444_send_cmd(CDEEPROM_RCL_CMD);

    //Enable write
    EEROM_2444_send_cmd(CDEEPROM_WREN_CMD);
	
	/* Process part number */
	eeprom_cont[0] = atoi(eeProm.GetPartNumber()); 
 
	/* Process board revsion */
	eeprom_cont[1] = 0;
	len = 0;
    char* l;
    cpt = strtok_r ((char * )eeProm.GetBoardRevision(), " ", &l );
	if (cpt) len=strlen(cpt);
	if(len) {
	    if ('\n' != cpt[0])
	        eeprom_cont[1] = (unsigned short)cpt[0]<<8;
	    if ((len>1) && ('\n' != cpt[1]))
	        eeprom_cont[1] |= ((unsigned short)cpt[1])& 0xff;
           else
               eeprom_cont[1]&=0xff00;
		}
	
	

	/* Process serial number */
	unsigned long ser_num = atol(eeProm.GetSerialNumber());
	eeprom_cont[3] = static_cast<USHORT>( ser_num & 0xffff);
	eeprom_cont[2] = static_cast<USHORT>((ser_num & 0xff0000) >> 16);
	
	len = 0;
	cpt = strtok_r ( (char * )eeProm.GetSerialAlpha(), " ", &l );
	if (cpt) len=strlen(cpt);
	if  (len > 0) {
		if ('\n' != cpt[0]) 
			eeprom_cont[2] = eeprom_cont[2] | ((unsigned short)cpt[0])<<8;
	}
//	if (eeProm.GetSerialAlpha()) {
//		eeprom_cont[2] = eeprom_cont[2] | ((char)eeProm.GetSerialAlpha()[0] ) >> 8;
//	}	

	/* Process board version  */
	int bv = atoi(eeProm.GetBoardVersion());
	eeprom_cont[4] =  bv << 8;

	/* Process  date code  */
	eeprom_cont[8] = atoi(eeProm.GetTimeStamp());

	//calculate checksums
	for (ptr = (unsigned char *) eeprom_cont, sum = 0, n = 0 ; n < 9 ; n++)
        sum += ptr [n] ;
    chksum1 = ((sum + 1 ) & 0xff) ;

	eeprom_cont[4] = eeprom_cont[4] | chksum1;
		
  	for (ptr = (unsigned char *) eeprom_cont, sum = 0, n = 0 ; n < 31 ; n++)
        sum += ptr [n] ;
    chksum2 = ((sum + 1) & 0xff) ;	

	eeprom_cont[15] = chksum2;
	
	for ( n = 0; n < 16; n++ ) 
		EEROM_2444_send_data  (n, eeprom_cont[n]);
	
    //Store RAM into eeprom
    EEROM_2444_send_cmd(CDEEPROM_STORE_CMD);

    //Disable write
    EEROM_2444_send_cmd(CDEEPROM_WRDS_CMD);

	return status;
}

static bool EX2HF_ADAPTER_THERE = 0;

extern  ULONG CXEEPromRead (unsigned int   address, unsigned short *headerArray, int length,
                            unsigned short writeData, unsigned short readData,
                            unsigned short clock, unsigned short writeProtect, 
                            unsigned int offset = 0, unsigned short checksumFlag = 1);
extern  ULONG CXEEPromWrite(unsigned int   address, unsigned short *headerArray, int length,
                            unsigned short writeData, unsigned short readData,
                            unsigned short clock, unsigned short writeProtect, 
                            unsigned int offset = 0, unsigned short checksumFlag = 1);

STISTATUS WriteBlockEEProm (UINT slot, UINT eeAddress, UINT offset, char *writeData, unsigned int writeLength, unsigned short checksumFlag)
{
    STISTATUS status = STISTATUS_OK;
    UINT registerAddress = GetSlotAddress (slot) + eeAddress;
    ULONG returnCode = 0;

    returnCode = CXEEPromWrite (registerAddress, (unsigned short*) writeData, writeLength, EEPROM_WRITE_DATA, EEPROM_READ_DATA, EEPROM_CLOCK, EEPROM_WRITE_PROTECT, offset, checksumFlag);
    if (returnCode)
        status = STISTATUS_ERROR;
    return status;
}

STISTATUS WriteEEPromHeader (UINT slot, StiFlashHeader& eeProm, UINT eeAddress, unsigned short checksumFlag)
{
//------------------------------------------------------------------------------
// Use page 0 of the eeprom to read/write the board headers.
//------------------------------------------------------------------------------
	STISTATUS status = STISTATUS_OK;

	if ( eeAddress == INV_EEPROM_DUT_MAIN && EX2HF_ADAPTER_THERE ) 
	{
        status = WriteEEProm_HF_2444(eeProm);
        return status;
    }
    return WriteBlockEEProm(slot, eeAddress, 0, (char*) &eeProm, eeProm.GetHeaderSize() + 1, checksumFlag);
}

STISTATUS ReadBlockEEProm  (UINT slot, UINT eeAddress, UINT offset, char *returnData, unsigned int readLength, unsigned short checksumFlag)
{
    STISTATUS status = STISTATUS_OK;
    UINT registerAddress = GetSlotAddress (slot) + eeAddress;
    ULONG returnCode = 0;

    returnCode = CXEEPromRead (registerAddress, (unsigned short*) returnData, readLength, EEPROM_WRITE_DATA, EEPROM_READ_DATA, EEPROM_CLOCK, EEPROM_WRITE_PROTECT, offset, checksumFlag);
    if (returnCode)
        status = STISTATUS_ERROR;
    return status;
}

STISTATUS ReadEEPromHeader  (UINT slot, StiFlashHeader& eeProm, UINT eeAddress, unsigned short checksumFlag)
{
//------------------------------------------------------------------------------
// Use page 0 of the eeprom to read/write the board headers.
//------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;

    if ( eeAddress == INV_EEPROM_DUT_MAIN && EX2HF_ADAPTER_THERE ) {
        status = ReadEEProm_HF_2444(eeProm);
		if (status == STISTATUS_ERROR) /* re-try once - SPR102806 */
	        status = ReadEEProm_HF_2444(eeProm);
        return status;
    }
    status = ReadBlockEEProm(slot, eeAddress, 0, (char *) &eeProm, eeProm.GetHeaderSize() + 1, checksumFlag);

    if ( eeAddress == INV_EEPROM_DUT_AUX){
        //printf("eeAddress == INV_EEPROM_DUT_AUX Check part # EX2HF_ADAPTER_THERE = %d \n",EX2HF_ADAPTER_THERE);
        char * ptr;
        //int len;
        char* l;
        ptr = strtok_r ((char * )eeProm.GetPartNumber(), " ", &l );
        if(ptr)
            {
            //printf("Getpartnumber = %s \n",ptr);
            //len=strlen(ptr);
	    if ( (!strcmp (ptr, "974-3230") ) | (!strcmp (ptr, "974-1047")) | (!strcmp (ptr, "974-1048")) | (!strcmp (ptr, "974-1049")) | (!strcmp (ptr, "974-1050")) | (!strcmp (ptr, "974-1051")) | (!strcmp (ptr, "974-1052")) | (!strcmp (ptr, "974-1053")) | (!strcmp (ptr, "974-1054"))  | (!strcmp (ptr, "974-1055")) | (!strcmp (ptr, "974-1056"))) { 
               // printf("We found part # for EX2HF_ADAPTER_THERE  set bool \n");
                EX2HF_ADAPTER_THERE = TRUE;
                }
            }
        }
    return status;
}

STISTATUS ReadHssEEPromHeader  (StiFlashHeader& eeProm)
{
    hssinterface &hss(hssinterface::get());
    if (!hss.hwIsAvailable()) { return STISTATUS_ERROR; }

    const LTXC::Core::InstrumentId &id(hss.getInterfaceId());
    eeProm.SetCompany       (id.parentName().c_str());
    eeProm.SetPartNumber    (id.partNum().c_str());
    eeProm.SetBoardVersion  (id.variationId().c_str());
    eeProm.SetBoardRevision (id.revisionId().c_str());
    eeProm.SetSerialNumber  (id.serialNum().c_str());
    return STISTATUS_OK;
}

#define DSQ_OFFSET_TMU_BRD_CNTL					0x0190

STISTATUS ReadTmuEEPromHeader  (UINT slot, StiFlashHeader& eeProm)
{
//------------------------------------------------------------------------------
// Use page 0 of the eeprom to read/write the board headers.
//------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;

    UINT registerAddress = GetSlotAddress (slot) + DSQ_OFFSET_TMU_BRD_CNTL;	
	ULONG returnCode = CXEEPromRead (registerAddress, (unsigned short*) &eeProm, eeProm.GetHeaderSize() + 1,
                                     0x0004, 0x0020, 0x0002, 0);
	if (returnCode) {
		//maybe didn't have enough time to initialize
		WaituSec(10000);
		returnCode = CXEEPromRead (registerAddress, (unsigned short*) &eeProm, eeProm.GetHeaderSize() + 1,
                                     0x0004, 0x0020, 0x0002, 0);
		if (returnCode)
			status = STISTATUS_ERROR;
	}
    return status;
}

STISTATUS ReadBoxFlashHeader (UINT box, StiFlashHeader& flash)
{
//------------------------------------------------------------------------------
// Use page 0 of the flash to read/write the box headers.
//------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;

    ULONG returnCode = g_activeBus->ReadBoxFlashHeader(box, flash);
	flash.DoEndianTranslation();
	if (returnCode)
        status = STISTATUS_ERROR;
    return status;
}

BOOL FlashIdPresent (UINT box)
{
//------------------------------------------------------------------------------
// Use Flash ID sequence to determine if a flash chip is on the step bus.
//------------------------------------------------------------------------------
    return g_activeBus->FlashIdPresent(box);
}

void WaituSec (UINT uSeconds)
{
    if (IsSeqRecording())
    {
		if (uSeconds > 0)

        SeqWait(uSeconds * 0.000001);
    }
    else
    {
        Core::HWContext::getCurrentThreadHWContext().usDelay().wait();
       	g_activeBus->StiWait(uSeconds);
    }
}

void EnterTerminateSafe ()
{
}

void LeaveTerminateSafe ()
{
}

BOOL OemTesterPresent (void)
{
    return (g_activeBus ? g_activeBus->OemTesterPresent () : FALSE);
}

BOOL BusFaultCheck (void)
{
    return g_activeBus->BusFault ();
}

BOOL BusIsDead (STEPREG reg)
{
    return g_activeBus->BusIsDead (reg);
}

BOOL BusNotDead (STEPREG reg)
{
    return ! g_activeBus->BusIsDead (reg);
}

ULONG ReadBurst(UINT slot, UINT offset, UINT count, STEPREG *data )
{
    ULONG slotAddress = GetSlotAddress (slot);
    ULONG pinAddress = slotAddress + offset;
    ULONG returnCode = g_activeBus->ReadBurst (pinAddress, count, data);
    if (returnCode != 0)
	{
		char burstMessage[ 1024 ];
		snprintf( burstMessage, 1024, "ReadBurst : failed tag retrieval: slot %d, reg offset %d, count %d", slot, offset, count );
		TESTHEAD_SLOT_TYPE	slotType = StiGetBoardType( slot );
		TraceIDriver( burstMessage, slotType );
	}
    return returnCode;
}

ULONG WriteSsbiRegister(UINT offset, STEPREG data)
{
//-----------------------------------------------------------------------------
// Step bus writes to SSBI (cage 32)
//-----------------------------------------------------------------------------
    ULONG status = 0;
    if (IsSeqRecording())
    {
        FaultSequence ();
    }
    else if (g_sequencerRunning)
	{
		char errorMessage[ 1024 ];
		snprintf( errorMessage, 1024, "WriteSsbiRegister : Attempted SSBI register write while sequencer is running : reg offset %d", offset );
		TESTHEAD_SLOT_TYPE	slotType = TH_SLOT_EMPTY;
		TraceIDriver( errorMessage, slotType );
	}
    else
    {
        TraceStepBusSsbi (ST_TYPE_WRITE, offset, data);
        g_activeBus->WriteSsbiRegister(offset, data);
    }
    return status;
}

ULONG ReadSsbiRegister(UINT offset, STEPREG *data)
{
//-----------------------------------------------------------------------------
// Step bus reads to SSBI (cage 32)
//-----------------------------------------------------------------------------
    if (IsSeqRecording())
        FaultSequence ();
    else
    {
        g_activeBus->ReadSsbiRegister(offset, data);
        TraceStepBusSsbi (ST_TYPE_READ, offset, *data);
    }
    return 0;
}

ULONG SequencerRegisterWrite32 (UINT offset, UINT data)
{
    g_activeBus->SequencerRegisterWrite(offset, data);
    return 0;
}

ULONG SequencerRegisterRead32 (UINT offset, UINT* data)
{
    g_activeBus->SequencerRegisterRead(offset, data);
    return 0;
}

ULONG SequencerRegisterWrite16 (UINT offset, STEPREG data)
{
    g_activeBus->SequencerRegisterWrite(offset, data);
    return 0;
}

ULONG SequencerRegisterRead16 (UINT offset, STEPREG* data)
{
    g_activeBus->SequencerRegisterRead(offset, data);
    return 0;
}

ULONG WaitForSequencer (int timeout)
{
    return g_activeBus->WaitForSequencer(timeout);
}

BOOL RealTimeQueueAvailable ()
{
    return g_activeBus->RealTimeQueueAvailable ();
}

ULONG HoldStepBusQueue (BOOL hold)
{
	if (g_suppressRegisterIO)
		return 0;
    TraceStepBusQueue (hold);
    g_realTimeFifoHeld = hold;
    return g_activeBus->HoldStepBusQueue (hold);
}

#define SBIO_TIME_BUFFER         timeval                 // see definition in time.h
#define SBIO_SECS                tv_sec                  // time since 1970 in seconds
#define SBIO_SUBSECS             tv_usec                 // fractional seconds
#define SBIO_SCALE_FACTOR        1.0E-006                // scale on fractional second values
#define SBIO_RETRIEVE_TIME(val)  gettimeofday(&val,NULL) // the function used

// Special macro function to retrieve system time from either WinXP or Unix targets
// gettimeofday() is a thread-safe function call under Unix
// ftime() is thread-safe under Win XP.
double GetSystemTimeInSeconds(void)
{
  struct SBIO_TIME_BUFFER   timeBuffer;
  double                    timeValue;

  SBIO_RETRIEVE_TIME(timeBuffer);
  timeValue = (double) timeBuffer.SBIO_SECS + ((double)timeBuffer.SBIO_SUBSECS * SBIO_SCALE_FACTOR);
  
  return timeValue;
}
