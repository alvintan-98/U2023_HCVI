/*
 * Copyright (c) 2002 StepTech Inc.
 * All Rights Reserved
 */


#include "../IDriversRes.h"
#include "../StepBusIo.h"
#include "DigHsbIDriver.h"
#include <string.h> 
#include <stdlib.h>
#include <math.h>
#include <stdio.h>
#include "CComplex.h"
#include <sys/timeb.h>
#include <stdarg.h>
#include "mtplib/mtp_endian.hxx"
#include <byteswap.h>
#include "../Sba/SbaIDriver.h"
#include "PhxXAdapterUtils.h"

//////////////////////////////////////////////
// constants global to scope of DigHsbIDriver
//////////////////////////////////////////////


const USHORT            BIT_0   =  0x0 ;
const USHORT            BIT_1   =  0x1 ;
const USHORT            BUSY_0  =  0   ;
const USHORT            BUSY_1  =  1   ;
const USHORT            DSP_MEM =  1   ;
const USHORT            BIF_MEM =  0   ;


#define DSP_ADR_OFFSET(pin)     DIGHSB_DSP_ADR_OFFSET     * (pin -1)
#define MEM_ADR_OFFSET(pin)     DIGHSB_MEM_ADR_OFFSET     * (pin -1)
#define CPLD_ADR_OFFSET(pin)    DIGHSB_CPLD_ADR_OFFSET    * (pin -1)
#define DSPDMA_ADR_OFFSET(pin)  DIGHSB_DSPDMA_ADR_OFFSET  * (pin -1)
#define MEMPRT_ADR_OFFSET(pin)  DIGHSB_MEMPORT_ADR_OFFSET * (pin -1)
#define MEMDMA_ADR_OFFSET(pin)  DIGHSB_MEMDMA_ADR_OFFSET  * (pin -1)
#define DSPDAT_ADR_OFFSET(pin)  DIGHSB_DSPDAT_ADR_OFFSET  * (pin -1)

const STEPREG        DIGHSB_FILTER_BITS[DIGHSB_FILTER_NO_CHANGE] = {0x0000,0x0F00, 0x00F0, 0x000F, 0xF000};
const STEPREG        DIGHSB_GAIN_OUT_BITS[4] = {0x00,0x03, 0x0C,0x30};
const STEPREG        DIGHSB_GATE_ENABLE_BITS_00[4] = {0x0, 0xF, 0xF, 0xF}; // Gates always on for -00 rev!
const STEPREG        DIGHSB_GATE_ENABLE_BITS_01[4] = {0x8, 0x9, 0xA, 0xC};

const float          RANGE_SCALE_MAP[DIGHSB_RANGE_NO_CHANGE] = {0.0f,0.075f,0.100f,0.150f,0.200f,0.310f,0.400f,0.625f,0.875f,1.25f,1.75f,2.5f,3.5f,5.0f};

typedef enum _strIdx
{
	STR_IDX_PIN,
	STR_IDX_FREQ,
	STR_IDX_TIMEOUT,
	STR_IDX_CLKSEL,
	STR_IDX_RANGE,
	STR_IDX_RANGE_FLOAT,
	STR_IDX_FILTER,
	STR_IDX_OFF_REF,
	STR_IDX_PT_CT,
	STR_IDX_GAIN,
	STR_IDX_OFFSET,
	STR_IDX_TRIG_SRC,
	STR_IDX_TRIG_FUNC,
	STR_IDX_DC_VOLT,
	STR_IDX_SBUS_LINE,
	STR_IDX_SBUS_MSTR,
	STR_IDX_NAME,
        STR_IDX_CONN,
        STR_IDX_SBUS_CON,
	STR_IDX_LAST_ENUM
} STR_IDX;



static const char *ERROR_STR[STR_IDX_LAST_ENUM] =
{
	"Channel %d Not in Range {%d..%d}",
	"Frequency %.1lf Not in Range {%.1lf..%1.lf}",
	"Timeout %.3lf Not in Range {%.3lf..%.3lf}",
	"Clock Select %d Not in Range {%d..%d}",
	"Range Select %d Not in Range {%d..%d}",
	"Range Select %.3lf Not in Range {%.3lf..%.3lf}",
	"Filter Select %d Not in Range {%d..%d}",
	"Offset Reference %d Not in Range {%d..%d}",
	"Waveform Point Count %d Not in Range {%d..%d}",
	"Gain Factor %.3f Not in Range {%.3f..%.3f}",
	"Offset Voltage %.3f Not in Range {%.3f..%.3f}",
	"Trigger Source %d Not in Range {%d..%d}",
	"Trigger Function %d Not in Range {%d..%d}",
	"DC Voltage %.3f Not in Range {%.3f..%.3f}",
	"SyncBus Line %d Not in Range {%d..%d}",
	"SyncBus Master Mode %d Not in Range {%d..%d}",
	"Waveform Name Length %d Not in Range {%d..%d}",
        "Connection Type %d Not in Range {%d..%d}",
        "SyncBus Connection Type %d Not in Range {%d..%d}"
};


//-----------------------------------------------------------------------------
// DigHsbDriverError
//-----------------------------------------------------------------------------

static void TraceDriver (const char * messageText)
{
#ifdef WIN32
    TraceIDriver(messageText, TH_SLOT_DIGHSB);
#else
    StiTraceForEnvision ( messageText, STITRACE_DRIVER_GENERAL, STITRACE_STATUS_ERROR );
#endif
}

STISTATUS DigHsbDriverError (const char *function_name, const char *format, ...)
{
  // local variables
  va_list args;
  char    str[256];
  char    msg[512];

  // prepare string
  va_start(args, format);
  vsprintf(str, format, args);
  va_end(args);
  sprintf(msg, "%s [ %s() ]", str, function_name);

  // show message
#ifdef WIN32
    TraceIDriver(msg, TH_SLOT_DIGHSB);
#else
    StiTraceForEnvision (msg, STITRACE_DRIVER_GENERAL, STITRACE_STATUS_ERROR);
#endif
  return STISTATUS_ERROR;
}


int DigHsbGetVerNum (UINT slot)
{
    int verNum  = 0;
    StiTestHeadBoard* testHeadBoard = GetTestHeadBoard(slot);
    if (testHeadBoard)
       verNum = atoi(testHeadBoard->GetEEProm().GetBoardVersion());

     if(!OemTesterPresent ())
    {
        // defaults to latest firmware if sim
        verNum = 3;
    }

    return verNum;
}
// Template (Generic) function to test value in requested range for any type
template <class T>
BOOL DigHsbValueInRange(T value, T minVal, T maxVal, const char *funcName, STR_IDX index)
{
    if (value >= minVal && value <= maxVal)
        return TRUE;
    else
    {
        DigHsbDriverError(funcName,ERROR_STR[index],value,minVal,maxVal);
        return FALSE;
    }
}

/*
static BOOL ValidDigHsbPin (UINT pin, const char *function_name)
{
    return DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_DUAL,function_name,STR_IDX_PIN);
}
*/
static void FuncErrorMessage (const char *funcName)
{
    char message[512];
    sprintf ( message, LoadIDriverString (IDS_DSPDRIVER_TRACE6), funcName);
    TraceDriver (message);
}

static StiDigHsbCalibration *GetCalibration (UINT slot)
{
    StiDigHsbCalibration* calibration = NULL;
    StiDigHsbBoard* testHeadBoard = (StiDigHsbBoard*) DigHsbGetTestHeadBoard (slot);
    if (testHeadBoard)
        calibration = testHeadBoard->GetCalibration ();
    return calibration;
}

static StiDigHsbCalibration *GetNominalCalibration (UINT slot)
{
    StiDigHsbCalibration* nominalCalibration = NULL;
    StiDigHsbBoard* testHeadBoard = (StiDigHsbBoard*) DigHsbGetTestHeadBoard (slot);
    if (testHeadBoard)
        nominalCalibration = testHeadBoard->GetNominalCalibration ();
    return nominalCalibration;
} 

static BOOL ValidDigHsbSlot (UINT slot)
{
    char *message;

    if (DigHsbGetTestHeadBoard(slot))
    {
        return TRUE;
    }
    else
    {
        message = new char[128];
        sprintf (message, LoadIDriverString (IDS_DRIVER_TRACE21), slot, "DIGHSB");
        TraceDriver (message);
        delete [] message;
        return FALSE;
    }
}

static BOOL ValidArrayAddresses(void *arr1, void *arr2)
{
    // if either source is valid return true
    if (arr1 != NULL || arr2 != NULL)
    {
        return TRUE;
    }
    return FALSE;
}
static BOOL ValidDestinations(void *dest1, void *dest2, const char *funcName)
{
    BOOL sts;
    sts = ValidArrayAddresses(dest1, dest2);
    if(sts == FALSE)
        DigHsbDriverError(funcName, "Destination Arrays Use Invalid Addresses");
    return sts;
}


static inline UINT GETREG(UINT slot,UINT reg1,UINT reg2)                    {return DigHsbGetVerNum(slot) <= 2 ? reg1  : reg2;}
static inline UINT OFFSET(UINT slot,UINT oldFW_offset,UINT newFW_offset)    {return DigHsbGetVerNum(slot) <= 2 ? oldFW_offset : newFW_offset;}

static BOOL DigHsbWriteCpldRegister(UINT slot, UINT offset, STEPREG data)
{
    return WriteRegister(slot,offset + OFFSET(slot,0,DIGHSB_CPLD_NEW_FW_OFFSET), data);

}
static BOOL DigHsbReadCpldRegister(UINT slot, UINT offset, STEPREG *data)
{
    return ReadRegister(slot,offset + OFFSET(slot,0,DIGHSB_CPLD_NEW_FW_OFFSET), data);

}

//The Idea here is to close all the Abus and Cbus relays on the X_adapter board
// when the system is PHX. Only open the relays on BoardInit which is called at
// initialization time and at powerdown(and at unload)
void OpenAllPhxAdaptorRly (UINT slot)
{
 // Open all Cal bus / analog bus relays
  PhxXAdapterUtils::controlXAdapterCalRelays( slot, false);
  PhxXAdapterUtils::controlXAdapterAbusRelays( slot,
                                               false,
                                               false,
                                               false,
                                               false);
}

void CloseALLPhxAdaptorRly (UINT slot)
{
 // Close all Abus and Calbus relays
  PhxXAdapterUtils::controlXAdapterCalRelays( slot, true);
  PhxXAdapterUtils::controlXAdapterAbusRelays( slot,
                                               true,
                                               true,
                                               true,
                                               true);
}

///////////////////////////////////////
// local functions
///////////////////////////////////////
typedef struct
{
    STEPREG addr;
    STEPREG regWord[5];
} DDS_CTL_WORDS;

// timeOut and waitInterval is in microseconds.
// Use this function if timeOut is as least 25uS
static BOOL DigHsbWaitUntilTimeOut(UINT slot, ULONG regAdr, unsigned short bit, unsigned short busy,
                                   float timeOut = 0.0, float waitInterval = 0.0)
{
    double   startTime;
    double   endTime;
    double   timeLapsed;
    STEPREG  regVal;
    int      done;
    startTime  = GetSystemTimeInSeconds();
    timeLapsed = 0;
    done       = 0;
    while(!done && (timeLapsed < timeOut))
    {
        ReadRegister(slot, regAdr, &regVal );
        if((regVal & (1 << bit)) == (busy << bit))
          {
            WaitWithSlotWrite((UINT)(waitInterval * 1.0e6), slot);
            endTime    = GetSystemTimeInSeconds();
            timeLapsed = endTime - startTime;

        }
        else
            done = 1;
    }
    if(!done)
        return TRUE;
    return FALSE;

}

const double    DDS_STEP = 65536.0 * 16; // 2^20


#define DDS_INST1_INIT_WORD1 0x4010
#define DDS_INST1_INIT_WORD2 0x0000
#define DDS_INST1_INIT_WORD3 0x0000
#define DDS_INST1_INIT_WORD4 0x0000

#define DDS_INST2_INIT_WORD1 0xFF07
#define DDS_INST2_INIT_WORD2 0x0079
#define DDS_INST2_INIT_WORD3 0x0000
#define DDS_INST2_INIT_WORD4 0x0000

#define DDS_DIV_TUNE_WORD1   0x0000
#define DDS_DIV_TUNE_WORD2   0x6800
#define DDS_DIV_TUNE_WORD3   0x0989
#define DDS_DIV_TUNE_WORD4   0x0000
#define DDS_CTRL_DATA        0x08   // DDS Gate + PS reg0

DDS_CTL_WORDS DDS_CMDS[3];

static STISTATUS DigHsbDdsConfig(UINT slot)
{
    UINT            index;
    DDS_CMDS[0].addr = 0x0;
    DDS_CMDS[0].regWord[0] = DDS_INST1_INIT_WORD1;
    DDS_CMDS[0].regWord[1] = DDS_INST1_INIT_WORD2;
    DDS_CMDS[0].regWord[2] = DDS_INST1_INIT_WORD3;
    DDS_CMDS[0].regWord[3] = DDS_INST1_INIT_WORD4;
    DDS_CMDS[1].addr = 0x1;
    DDS_CMDS[1].regWord[0] = DDS_INST2_INIT_WORD1;
    DDS_CMDS[1].regWord[1] = DDS_INST2_INIT_WORD2;
    DDS_CMDS[1].regWord[2] = DDS_INST2_INIT_WORD3;
    DDS_CMDS[1].regWord[3] = DDS_INST2_INIT_WORD4;
    DDS_CMDS[2].addr = 0x6;
    DDS_CMDS[2].regWord[0] = DDS_DIV_TUNE_WORD1;
    DDS_CMDS[2].regWord[1] = DDS_DIV_TUNE_WORD2;
    DDS_CMDS[2].regWord[2] = DDS_DIV_TUNE_WORD3;
    DDS_CMDS[2].regWord[3] = DDS_DIV_TUNE_WORD4;

    WriteRegister(slot,DIGHSB_DIV_DDS_IORST + OFFSET(slot,0,DIGHSB_DIV_DDS_NEW_FW_OFFSET),0x0); //Reset
    WriteRegister(slot,DIGHSB_DIV_DDS_CTRL + OFFSET(slot,0,DIGHSB_DIV_DDS_NEW_FW_OFFSET),DDS_CTRL_DATA);
    // write out all 2 configuration commands & tuning word for DIV_DDS

    for (index=0;index<3;index++)
    {
        WriteRegister(slot,DIGHSB_DIV_DDS_DATA1 + OFFSET(slot,0,DIGHSB_DIV_DDS_NEW_FW_OFFSET),DDS_CMDS[index].regWord[0]);
        WriteRegister(slot,DIGHSB_DIV_DDS_DATA2 + OFFSET(slot,0,DIGHSB_DIV_DDS_NEW_FW_OFFSET),DDS_CMDS[index].regWord[1]);
        WriteRegister(slot,DIGHSB_DIV_DDS_DATA3 + OFFSET(slot,0,DIGHSB_DIV_DDS_NEW_FW_OFFSET),DDS_CMDS[index].regWord[2]);
        WriteRegister(slot,DIGHSB_DIV_DDS_DATA4 + OFFSET(slot,0,DIGHSB_DIV_DDS_NEW_FW_OFFSET),DDS_CMDS[index].regWord[3]);
        WriteRegister(slot,DIGHSB_DIV_DDS_INST  + OFFSET(slot,0,DIGHSB_DIV_DDS_NEW_FW_OFFSET),DDS_CMDS[index].addr);
        if(DigHsbWaitUntilTimeOut(slot,DIGHSB_DIV_DDS_STS + OFFSET(slot,0,DIGHSB_DIV_DDS_NEW_FW_OFFSET), BIT_0,
                                  BUSY_1, 10.0e-3, 25.0e-6))
            return STISTATUS_ERROR;
        WriteRegister(slot,DIGHSB_DIV_DDS_IOUPD + OFFSET(slot,0,DIGHSB_DIV_DDS_NEW_FW_OFFSET),0x0);
    }
    WriteRegister(slot,DIGHSB_DIV_DDS_IOUPD + OFFSET(slot,0,DIGHSB_DIV_DDS_NEW_FW_OFFSET) ,0x0);

    WriteRegister(slot,DIGHSB_FR_DDS_IORST + OFFSET(slot,0,DIGHSB_FR_DDS_NEW_FW_OFFSET),0x0); //Reset
    WriteRegister(slot,DIGHSB_FR_DDS_CTRL + OFFSET(slot,0,DIGHSB_FR_DDS_NEW_FW_OFFSET),DDS_CTRL_DATA);
    // write out all 2 configuration commands for FR_DDS
    for (index=0;index<2;index++)
    {
        WriteRegister(slot,DIGHSB_FR_DDS_DATA1 + OFFSET(slot,0,DIGHSB_FR_DDS_NEW_FW_OFFSET),DDS_CMDS[index].regWord[0]);
        WriteRegister(slot,DIGHSB_FR_DDS_DATA2 + OFFSET(slot,0,DIGHSB_FR_DDS_NEW_FW_OFFSET),DDS_CMDS[index].regWord[1]);
        WriteRegister(slot,DIGHSB_FR_DDS_DATA3 + OFFSET(slot,0,DIGHSB_FR_DDS_NEW_FW_OFFSET),DDS_CMDS[index].regWord[2]);
        WriteRegister(slot,DIGHSB_FR_DDS_DATA4 + OFFSET(slot,0,DIGHSB_FR_DDS_NEW_FW_OFFSET),DDS_CMDS[index].regWord[3]);
        WriteRegister(slot,DIGHSB_FR_DDS_INST  + OFFSET(slot,0,DIGHSB_FR_DDS_NEW_FW_OFFSET),DDS_CMDS[index].addr);
        if(DigHsbWaitUntilTimeOut(slot,DIGHSB_FR_DDS_STS + OFFSET(slot,0,DIGHSB_FR_DDS_NEW_FW_OFFSET), BIT_0,
                                  BUSY_1, 10.0e-3, 25.0e-6))
            return STISTATUS_ERROR;
        WriteRegister(slot,DIGHSB_FR_DDS_IOUPD + OFFSET(slot,0,DIGHSB_FR_DDS_NEW_FW_OFFSET),0x0);

    }
    return STISTATUS_OK;
}


static STISTATUS DigHsbQkCalOldFw(UINT slot, UINT pin)
{

    const UINT   MIN_DELAY_TAPS  =  16;
    const UINT   MAX_DELAY_TAPS  =  64;

    int          prevStartingTap = -1;
    USHORT       prevTapsLen     =  0;
    int          curStartingTap  = -1;
    USHORT       curTapsLen      =  0;

    STEPREG      readDataMem;
    STEPREG      delay;
    STISTATUS    status = STISTATUS_ERROR;


    if(pin == DIGHSB_CHAN_DUAL)
    {
        status = DigHsbQkCalOldFw(slot, DIGHSB_CHAN_1);
        if(status == STISTATUS_OK)
            status = DigHsbQkCalOldFw(slot, DIGHSB_CHAN_2);
        return status;
    }

    if (ValidDigHsbSlot(slot))
    {

        STEPREG i;
        STEPREG echoClock[MAX_DELAY_TAPS];

        for (i = 0; i < MAX_DELAY_TAPS ; i++)
        {
            WriteRegister(slot, DIGHSB_MEM_DELAY + MEM_ADR_OFFSET(pin), i);

            if(DigHsbWaitUntilTimeOut(slot,DIGHSB_MEM_STATUS + MEM_ADR_OFFSET(pin), BIT_1, BUSY_0, 10.0e-3, 25.0e-6))
            {
                char message[512];
                sprintf ( message,"Memory QK Cal failed");
                TraceDriver (message);
                return STISTATUS_ERROR;
            }

            ReadRegister(slot, (DIGHSB_MEM_ECHO + MEM_ADR_OFFSET(pin)), &readDataMem);
            echoClock[i] = readDataMem & 0x3; // 2bits

        }

        for(i = 0; i < MAX_DELAY_TAPS; i++)
        {
            if(echoClock[i] == 0x3)
            {
                curTapsLen++;
                if(curStartingTap == -1)
                    curStartingTap = i;
                if(((i == MAX_DELAY_TAPS - 1) && (echoClock[i] == 3)) ||
                   ((i+1  < MAX_DELAY_TAPS) && (echoClock[i + 1] != 3)))
                {
                    if(curTapsLen >  prevTapsLen)
                    {
                        prevStartingTap = curStartingTap;
                        prevTapsLen = curTapsLen;
                    }
                    curStartingTap = -1;
                    curTapsLen     = 0;
                }
            }
        }

        if(prevTapsLen < MIN_DELAY_TAPS)
        {
            char message[512];
            sprintf ( message,"Memory Clock Timing Error - DigHsb Driver Slot %d Chan %d (delay %d)", slot, pin, prevTapsLen);
            TraceDriver (message);
            return STISTATUS_ERROR;
        }

        delay = prevStartingTap + prevTapsLen/2;

        WriteRegister(slot,DIGHSB_MEM_DELAY + MEM_ADR_OFFSET(pin), delay);

        if(DigHsbWaitUntilTimeOut(slot,DIGHSB_MEM_STATUS + MEM_ADR_OFFSET(pin), BIT_1,
                                      BUSY_0, 10.0e-3, 25.0e-6))
        {
            char message[512];
            sprintf ( message,"Memory QK Cal failed");
            TraceDriver (message);
            return STISTATUS_ERROR;
        }
    }

    return STISTATUS_OK;

}

static STISTATUS DigHsbQkCalNewFw(UINT slot, UINT pin)
{

    const UINT   MIN_DELAY_TAPS     =  16;
    const UINT   MAX_DELAY_TAPS     =  64;

    int          prevStartingTap    = -1;
    USHORT       prevTapsLen        =  0;
    int          curStartingTap     = -1;
    USHORT       curTapsLen         =  0;

    STEPREG      regVal;
    STEPREG      clkVal;
    STEPREG      delay;
    BOOL         wrapAround = FALSE;
    STISTATUS    status;

    if(pin == DIGHSB_CHAN_DUAL)
    {
        status = DigHsbQkCalNewFw(slot, DIGHSB_CHAN_1);
        if(status == STISTATUS_OK)
            status = DigHsbQkCalNewFw(slot, DIGHSB_CHAN_2);
        return status;
    }

    if (ValidDigHsbSlot(slot))
    {

        USHORT qk[MAX_DELAY_TAPS];
        memset(qk, 0, sizeof(qk));
        //Set up to read QK values
        ReadRegister(slot, DIGHSB_DCM_CLKENA, &clkVal);
        clkVal &= ~DIGHSB_DSP_CLK_ENA; //Disable DSP clock
        WriteRegister(slot, DIGHSB_DCM_CLKENA, clkVal);
        regVal = (pin == DIGHSB_CHAN_1) ? 1 : 4;
        WriteRegister(slot, DIGHSB_DCM_QK_CAL, regVal); //reset qk cal
        USHORT i = 0;
        do
        {
            ReadRegister(slot, DIGHSB_MEMDMA_DELAY + MEMDMA_ADR_OFFSET(pin), &qk[i]); //per channel read
            qk[i] &= 0x3; //2bits
            regVal = (pin ==  DIGHSB_CHAN_1) ? 2 : 8;
            WriteRegister(slot, DIGHSB_DCM_QK_CAL, 0xA); //increment both channels

        }while(i++ < (MAX_DELAY_TAPS - 1));

        for(i = 0; i < MAX_DELAY_TAPS; i++)
        {
            if(qk[i] == 3 || wrapAround)
            {
                if(qk[i] == 3)
                {
                    curTapsLen++;
                    if(curStartingTap == -1)
                        curStartingTap = i;
                }
                if(((i+1  < MAX_DELAY_TAPS) && (qk[i + 1] != 3))
                   || ((i == MAX_DELAY_TAPS - 1) && qk[0] != 3))
                {
                    if(curTapsLen >  prevTapsLen)
                    {
                        prevStartingTap = curStartingTap;
                        prevTapsLen     = curTapsLen;
                    }
                    curStartingTap = -1;
                    curTapsLen     = 0;
                    if(wrapAround)
                        break;
                }
                else if(i == MAX_DELAY_TAPS - 1)
                {
                    if(wrapAround == TRUE)
                    {
                        DigHsbDriverError("DigHsbQkCalNewFw","Failed QK Cal - Cannot Find Transition");
                        return STISTATUS_ERROR; 
                    }
                    i = 0; //wrap around
                    wrapAround = TRUE;
                }
            }
            
        }

        if(prevTapsLen < MIN_DELAY_TAPS)
        {
           DigHsbDriverError("DigHsbQkCalNewFw","Failed QK Cal - Cannot Find a Minimum Delay Taps Requirement: %d",prevTapsLen);
           return STISTATUS_ERROR;      
        }

        delay = prevStartingTap + prevTapsLen/2;
        if(delay > MAX_DELAY_TAPS)
            delay -=  MAX_DELAY_TAPS;

        for(i = 0; i < delay; i++)
        {
            regVal = (pin == DIGHSB_CHAN_1) ? 2 : 8;
            WriteRegister(slot, DIGHSB_DCM_QK_CAL, regVal);
        }
        
        clkVal |= DIGHSB_DSP_CLK_ENA;
        WriteRegister(slot, DIGHSB_DCM_CLKENA, clkVal);
    }
    return STISTATUS_OK;
}

static STISTATUS DigHsbQkCal(UINT slot, UINT pin)
{
    if(DigHsbGetVerNum(slot) > 2)
        return DigHsbQkCalNewFw(slot, pin);      
    else
        return DigHsbQkCalOldFw(slot, pin);
}

StiDigHsbBoard* DigHsbGetTestHeadBoard (UINT slot)
{
    StiDigHsbBoard* testHeadBoard = NULL;

    testHeadBoard = (StiDigHsbBoard*) GetTestHeadBoard (slot, TH_SLOT_DIGHSB);

    return testHeadBoard;
}


StiDigHsbShadow* DigHsbGetShadow(UINT slot)
{
    StiDigHsbBoard      *testHeadBoard = NULL;
    StiDigHsbShadow     *shadow = NULL;

    testHeadBoard = (StiDigHsbBoard*) GetTestHeadBoard (slot, TH_SLOT_DIGHSB);
    if (testHeadBoard != NULL)
        shadow = testHeadBoard->GetShadowPtr();

    return shadow;
}





static STISTATUS DigHsbSetCompensationDac (UINT slot, UINT pin, DIGHSB_COMPDAC_TYPE dac)
{
    STISTATUS                status = STISTATUS_ERROR;
    CCV_STATE                calState;
    StiDigHsbShadow         *shadow;
    DIGHSB_RANGE             range;
    DIGHSB_CONN_TYPE         connect;
    DIGHSB_CALBUS_CONN_TYPE  calConnect;
    DIGHSB_FILTER            filter;
    StiDigHsbBoard          *board;
    StiDigHsbCalibration    *calibration;
    BOOL                     validCalPath = TRUE;
    //BOOL                     usedCal = TRUE;
    STEPREG                  bits;

    if (pin == DIGHSB_CHAN_DUAL)
    {
        status = DigHsbSetCompensationDac(slot,DIGHSB_CHAN_1,dac);
        if (status == STISTATUS_OK)
            status = DigHsbSetCompensationDac(slot,DIGHSB_CHAN_2,dac);
        return status;
    }

    if (ValidDigHsbSlot(slot))
    {

        shadow  = DigHsbGetShadow(slot);
        connect = shadow->GetConnection(pin);
        filter  = shadow->GetFilter(pin);
        range   = shadow->GetRange(pin);

        switch(connect)
        {
        case DIGHSB_CONN_DUT_SE_P_A:
        case DIGHSB_CONN_DUT_SE_P_B:
        case DIGHSB_CONN_CALBUS_SE_P:
        case DIGHSB_CONN_ABUS_SE_P:
        case DIGHSB_CONN_ABUS_SE_P_KELVIN:
            calConnect = DIGHSB_CALBUS_SE_P;
            break;
        case DIGHSB_CONN_DUT_SE_N_A:
        case DIGHSB_CONN_DUT_SE_N_B:
        case DIGHSB_CONN_CALBUS_SE_N:
        case DIGHSB_CONN_ABUS_SE_N:
        case DIGHSB_CONN_ABUS_SE_N_KELVIN:
            calConnect = DIGHSB_CALBUS_SE_N;
            break;
        case DIGHSB_CONN_DUT_DIFF_A:
        case DIGHSB_CONN_DUT_DIFF_B:
        case DIGHSB_CONN_CALBUS_DIFF:
        case DIGHSB_CONN_ABUS_DIFF:
        case DIGHSB_CONN_ABUS_DIFF_KELVIN:
            calConnect = DIGHSB_CALBUS_DIFF;
            break;

        case DIGHSB_CONN_COAX_SYS:
            //calConnect = DIGHSB_CALBUS_COAX_SYS;
            //usedCal = FALSE; //Use nominal
            //calConnect = DIGHSB_CALBUS_SE_P; //for now until coax path is calibrated
            //range = DIGHSB_RANGE_1_25V;
            bits = 0x4DD; // Dac swing: -0.1 to 5.1V, 0x4DD is zero scale
            break;
        case DIGHSB_CONN_COAX_USER:
            //calConnect = DIGHSB_CALBUS_COAX_USER;
            //usedCal = FALSE; // Use nominal
            //calConnect = DIGHSB_CALBUS_SE_P; //for now until coax path is calibrated
            //range = DIGHSB_RANGE_1_25V;
            bits = 0x4DD; // Dac swing: -0.1 to 5.1V, 0x4DD is zero scale
            break;
        case DIGHSB_CONN_COAX_CAL:
            //calConnect = DIGHSB_CALBUS_COAX_CAL;
            //usedCal = FALSE; //Use nominal
            //calConnect = DIGHSB_CALBUS_SE_P; //for now until coax path is calibrated
            //range = DIGHSB_RANGE_1_25V;
            bits = 0x4DD; // Dac swing: -0.1 to 5.1V, 0x4DD is zero scale
            break;

        default:
            validCalPath = FALSE;
            break;
        }
        if(!validCalPath)
            return status;

        status = STISTATUS_OK;
        if(connect == DIGHSB_CONN_COAX_SYS || connect == DIGHSB_CONN_COAX_USER || connect == DIGHSB_CONN_COAX_CAL)
        {
            DigHsbSetCompensationDacBits ( slot, pin, dac, bits);
            return status;
        }
        if((filter >= DIGHSB_FILTER_40MHZ && filter <= DIGHSB_FILTER_BYPASS) &&
           (range >= DIGHSB_RANGE_75MV && range <= DIGHSB_RANGE_5V) &&
           (dac >= DIGHSB_COMPDAC_P && dac <= DIGHSB_COMPDAC_M))
        {

            board = DigHsbGetTestHeadBoard(slot);
            calState = board->GetCalibrated();
            if(/*usedCal && */(board->GetCalType(pin) == DIGHSB_ACTUAL_CAL) && calState == CCV_PASSED)
                calibration = GetCalibration(slot);
            else
                calibration = GetNominalCalibration(slot);
            if(calibration == NULL)
            {
                DigHsbDriverError("DigHsbSetCompensationDac","DIGHSB Slot %d, Pin %d Internal Error - Cannot get cal pointer",slot,pin);
                return STISTATUS_ERROR;
            }

            bits = calibration->GetCompDacSetting(pin, calConnect-1, range-1, filter-1, dac);
            DigHsbSetCompensationDacBits ( slot, pin, dac, bits);
        }
    }
    return status;
}

///////////////////////////////////////
// exported functions
///////////////////////////////////////


BOOL DigHsbIsBusy(UINT slot, UINT pin)
{
    USHORT           memDmaStat = 0x0000;
    USHORT           dspDmaStat = 0x0000;
    BOOL             busy    = FALSE;
    StiDigHsbShadow  *shadow = DigHsbGetShadow(slot);

    if ( OemTesterPresent() && ValidDigHsbSlot(slot) )
    {
        // check to see if the digitizer still runing
	ReadRegister (slot,GETREG(slot,DIGHSB_MEM_STATUS,DIGHSB_MEMDMA_STAT)+OFFSET(slot,MEM_ADR_OFFSET(pin),MEMDMA_ADR_OFFSET(pin)), &memDmaStat);

	if ( (DigHsbGetVerNum(slot) > 2) && !(shadow->GetTestModeFlag(pin)) )
	{
	    ReadRegister(slot, DIGHSB_DSPDMA_STAT + DSPDMA_ADR_OFFSET(pin), &dspDmaStat);
	    if ( (memDmaStat != 0x8000) || ((dspDmaStat & 0x0001) == 0x0000) )
                busy = TRUE;
	}
	else
	{
            if(memDmaStat & 0x0070)
                busy = TRUE;
	}
    }
    
    return ( busy );
}

BOOL IsMemDmaBusy( UINT slot, UINT pin)
{
    USHORT           memDmaStat = 0x0000;
    BOOL             busy    = FALSE;
    StiDigHsbShadow  *shadow = DigHsbGetShadow(slot);

    if ( OemTesterPresent() && ValidDigHsbSlot(slot) )
    {
        // check to see if mem dma is ready
	ReadRegister (slot,GETREG(slot,DIGHSB_MEM_STATUS,DIGHSB_MEMDMA_STAT)+OFFSET(slot,MEM_ADR_OFFSET(pin),MEMDMA_ADR_OFFSET(pin)), &memDmaStat);

	if ( (DigHsbGetVerNum(slot) > 2) && !(shadow->GetTestModeFlag(pin)) )
	{
	    if (memDmaStat != 0x8000)
                busy = TRUE;
	}
	else
	{
            if(memDmaStat & 0x0070)
                busy = TRUE;
	}
    }
    
    return ( busy );
}


STISTATUS DigHsbBoardInit(UINT slot, BOOL initFirmware)
{
    STISTATUS           status = STISTATUS_ERROR;
    StiDigHsbBoard      *board;
    StiDigHsbShadow     *shadow;
    UINT                bdRev = 0;
    UINT                pin;
    CCV_STATE           calState;
    USHORT              regVal;

    if (ValidDigHsbSlot(slot))
    {
        board = DigHsbGetTestHeadBoard(slot);
        shadow = board->GetShadowPtr();
        sscanf(board->GetEEProm().GetBoardRevision(),"%02u",&bdRev);
        shadow->SetBoardRev(bdRev);
        BOOL newFW = DigHsbGetVerNum(slot) > 2;

        if(initFirmware)
        {
            if(newFW)
            {
                for(pin = DIGHSB_CHAN_1; pin <= DIGHSB_CHAN_2; pin++)
                {
                    DigHsbReadCpldRegister(slot,DIGHSB_CPLD_STAT + CPLD_ADR_OFFSET(pin), &regVal);
                    if(regVal == 1)
                    {
                        DigHsbDriverError("DigHsbBoardInit", "CPLD is Still Busy After Powerup");
                        return status;
                    }
                    WriteRegister (slot, DIGHSB_SYN_INT_RCV + OFFSET(slot,0,DIGHSB_SYN_NEW_FW_OFFSET), 0x0);
                    WriteRegister (slot, DIGHSB_SYN_INT_DRV + OFFSET(slot,0,DIGHSB_SYN_NEW_FW_OFFSET), 0x0);
                    // SPR 142993 - Also clear the SYN_EXT registers
                    WriteRegister (slot, DIGHSB_SYN_EXT_RCV + OFFSET(slot,0,DIGHSB_SYN_NEW_FW_OFFSET), 0x0);
                    WriteRegister (slot, DIGHSB_SYN_EXT_DRV + OFFSET(slot,0,DIGHSB_SYN_NEW_FW_OFFSET), 0x0);

                    DigHsbWriteCpldRegister(slot,DIGHSB_DUT_RLY + CPLD_ADR_OFFSET(pin), 0x0); 
                    DigHsbWriteCpldRegister(slot,DIGHSB_ABUS_CAL_RLY + CPLD_ADR_OFFSET(pin), 0x0);
                    DigHsbWriteCpldRegister(slot,DIGHSB_AC_SENSE_RLY , 0x0);
                }
            }
            else
            {
                //Local Reset
                WriteRegister(slot, DIGHSB_LCL_RST,0x0); //Reset all CPLD relays
                WaitWithSlotWrite(500000, slot);//wait 0.5s, firmware problem???           
                //keep the offset shadow in sync w/ the LCL reset
                DigHsbSetOffsetReference(slot,DIGHSB_CHAN_DUAL,DIGHSB_OFFSET_NONE,0.0);
            }
            //Set 10MHz clock
            DigHsbSet10MHzClock(slot,DIGHSB_INT_10MHZ);
            //Config DDS
            DigHsbDdsConfig(slot);
        }
        //Set DDS clock rate
        DigHsbSetSampleRate(slot, DIGHSB_CLKSEL_DDS, DIGHSB_DEFAULT_CLOCK_FREQ);
        WaitWithSlotWrite(20000, slot);//  wait 20ms   

        if(initFirmware)
        {
            if(!IsHWEmulating())
            {
                if(newFW)
                {
                    WriteRegister(slot, DIGHSB_DCM_CLKENA, DIGHSB_LCB_CLK_ENA);
                    WaitWithSlotWrite(800, slot);//  wait 800us   

                    WriteRegister(slot, DIGHSB_DCM_CLKENA, DIGHSB_LCB_CLK_ENA|DIGHSB_MEM_CLK_ENA|DIGHSB_DSP_CLK_ENA);
                    WaitWithSlotWrite(800, slot);//400uS is the minimum delay to get the memory read  

                    ReadRegister(slot,DIGHSB_DCM_STAT,&regVal);
                    if((regVal &0x00DF) != 0x00DF)
                    {
                        WriteRegister(slot, DIGHSB_DCM_CLKENA, DIGHSB_LCB_CLK_ENA);
                        WaitWithSlotWrite(800, slot);//  wait 800us   
                        WriteRegister(slot, DIGHSB_DCM_CLKENA, DIGHSB_LCB_CLK_ENA|DIGHSB_MEM_CLK_ENA|DIGHSB_DSP_CLK_ENA);
                        WaitWithSlotWrite(800, slot); //400uS is the minimum delay to get the memory read
                        ReadRegister(slot,DIGHSB_DCM_STAT,&regVal);
                        if((regVal & 0x00DF) != 0x00DF)
                        {
                            DigHsbDriverError("DigHsbBoardInit", "Failed to Initialize Memory - Slot: %d, Status: %x",slot, regVal);
                            return status;
                        }
                    }
                }
                else
                {
                    //Reset the rest of clock domains
                    WriteRegister(slot, DIGHSB_DSP_RST, 0x0); //reset DSP
                    shadow->SetLoTuningWord(DIGHSB_CHAN_1,0);
                    shadow->SetLoTuningWord(DIGHSB_CHAN_2,0);
                    WriteRegister(slot, DIGHSB_DCM_RST, 0x0); //reset DCM
                    WriteRegister(slot, DIGHSB_MEM_RST, 0x0); //reset MEM
                
                    //make sure the mem init done before proceeding
                    for(pin = DIGHSB_CHAN_1; pin <= DIGHSB_CHAN_2; pin++)
                    {
                        if(DigHsbWaitUntilTimeOut(slot,DIGHSB_MEM_STATUS + MEM_ADR_OFFSET(pin), BIT_0,
                                                  BUSY_0, 1.0, 1.0e-3)) //wait max 1s, interval wait 1ms
                        {
                            DigHsbDriverError("DigHsbBoardInit","Memory init failed");
                            return status;
                        }
                    }
                }

                DigHsbQkCal(slot, DIGHSB_CHAN_DUAL);
            
            }
        }

        if(newFW)
        {
            //This is to bring the instrument back to the idle state
            for(pin = DIGHSB_CHAN_1; pin <= DIGHSB_CHAN_2; pin++)
            {
                WriteRegister(slot, DIGHSB_MEMDMA_RST + MEMDMA_ADR_OFFSET(pin), 0x0);
                WriteRegister(slot, DIGHSB_DSPDMA_RST + DSPDMA_ADR_OFFSET(pin), 0x0);
            }
        }
        //Disconnect sync trigger if connected
        DigHsbDisconnectSyncTrigger(slot, DIGHSB_CHAN_DUAL,DIGHSB_SYNC_TRIGGER);
        DigHsbStop(slot,DIGHSB_CHAN_DUAL,FALSE);
        // set filter and range to defaults
        DigHsbSetFilter(slot,DIGHSB_CHAN_DUAL,DIGHSB_FILTER_NONE);
        DigHsbSetRange(slot,DIGHSB_CHAN_DUAL,DIGHSB_RANGE_NONE);

        DigHsbSetMeasureType(slot,DIGHSB_CHAN_DUAL,DIGHSB_TIME);
        DigHsbSetMeasureBin(slot,DIGHSB_CHAN_DUAL,0);

        DigHsbSetOffsetReference(slot,DIGHSB_CHAN_DUAL,DIGHSB_OFFSET_GND,0.0); //Default offset to ground

        DigHsbSetCompensationDacBits ( slot, DIGHSB_CHAN_DUAL, DIGHSB_COMPDAC_P, 0x4DD); //zero com dac
        DigHsbSetCompensationDacBits ( slot, DIGHSB_CHAN_DUAL, DIGHSB_COMPDAC_M, 0x4DD); //zero com dac

        // physically disconnect both channels
        DigHsbDisconnect(slot,DIGHSB_CHAN_DUAL);
        DigHsbEnableBurstRead(slot, DIGHSB_CHAN_DUAL);
        DigHsbDisableTestMode(slot, DIGHSB_CHAN_DUAL);
        DigHsbDisableUTPTestMode(slot, DIGHSB_CHAN_DUAL);
        DigHsbSetLoFrequency(slot,DIGHSB_CHAN_DUAL,0.0,DIGHSB_DEFAULT_CLOCK_FREQ);
        DigHsbDisableDDC(slot, DIGHSB_CHAN_DUAL);
        DigHsbDisablePointClockDivider(slot, DIGHSB_CHAN_DUAL);
        shadow->SetUtpAverage(DIGHSB_CHAN_1,1);
        shadow->SetUtpAverage(DIGHSB_CHAN_2,1);
        calState = board->GetCalibrated();
        if(calState == CCV_PASSED)
        {
            board->SetCalType(DIGHSB_CHAN_1, DIGHSB_ACTUAL_CAL);
            board->SetCalType(DIGHSB_CHAN_2, DIGHSB_ACTUAL_CAL);
        }
        else
        {
            board->SetCalType(DIGHSB_CHAN_1, DIGHSB_NOMINAL_CAL);
            board->SetCalType(DIGHSB_CHAN_2, DIGHSB_NOMINAL_CAL);
        }

        status = STISTATUS_OK;
        OpenAllPhxAdaptorRly (slot);
    }

    return status;
}

BOOL DigHsbSyncShadow(UINT slot)
{

    STEPREG	       regVal;
    StiDigHsbShadow   *shadow;
    USHORT             state;
    UINT               pin;

    USHORT bits  = 4;
    USHORT mask  = DIGHSB_STATE_MASK;
    BOOL   newFW = DigHsbGetVerNum(slot) > 2;
    if(newFW)
    {
        bits = 8;
        mask = DIGHSB_STATE_MASK_NEWFW;
    }
    shadow = DigHsbGetShadow(slot);
    for(pin = DIGHSB_CHAN_1; pin < DIGHSB_CHAN_DUAL; pin++)
    {
        ReadRegister (slot, GETREG(slot,DIGHSB_MEM_STATUS,DIGHSB_DSPDMA_STAT) + OFFSET(slot,MEM_ADR_OFFSET(pin),DSPDMA_ADR_OFFSET(pin)), &regVal);

	state = ((regVal & mask) >> bits) & 0xF;
        if(newFW)
        {
            if(state == DIGHSB_NEWFW_IDLE)
            {
                ReadRegister (slot, DIGHSB_MEMDMA_STAT + MEMDMA_ADR_OFFSET(pin), &regVal);
                if(regVal != 0x8000)
                    state = 4;
            }
        }
        else
        {
            if(state == DIGHSB_STATE_ERROR)
            {
                DigHsbDriverError("DigHsbSyncShadow", "Invalid State!!!");
                return FALSE;
            }
        }

	shadow->SetState(pin, state);
    }
    return TRUE;
}

// Set range within context of current connection.
// Function will return an error if no valid connection
STISTATUS DigHsbSetRange(UINT slot, UINT pin, DIGHSB_RANGE range)
{
    STISTATUS               status = STISTATUS_OK;
    DIGHSB_CONN_TYPE        currentConnection;
    StiDigHsbShadow         *shadow;
    DIGHSB_GAIN_TYPE        gain;
    DIGHSB_ATTEN_TYPE       atten;
    char *message;


    if (!ValidDigHsbSlot(slot) ||
        !DigHsbValueInRange((DIGHSB_CHAN) pin,DIGHSB_CHAN_1,DIGHSB_CHAN_DUAL,"DigHsbSetRange",STR_IDX_PIN) ||
        !DigHsbValueInRange(range,DIGHSB_RANGE_NONE,DIGHSB_RANGE_5V,"DigHsbSetRange",STR_IDX_RANGE))
    {
        FuncErrorMessage ("DigHsbSetRange");
        return STISTATUS_ERROR;
    }
    if (pin == DIGHSB_CHAN_DUAL)
    {
        status = DigHsbSetRange(slot,DIGHSB_CHAN_1,range);
        if (status==STISTATUS_OK)
            status = DigHsbSetRange(slot,DIGHSB_CHAN_2,range);
        return status;
    }

    shadow = DigHsbGetShadow(slot);
    currentConnection = shadow->GetConnection(pin);

    // if there is no valid connection
    if (currentConnection == DIGHSB_CONN_NONE)
    {
        // shadow range for later connection statement(s)
        shadow->SetRange(pin,range);
    }
    else if (currentConnection < DIGHSB_CONN_COAX_SYS ||
             currentConnection > DIGHSB_CONN_COAX_CAL)
    {
        if (currentConnection == DIGHSB_CONN_DUT_A_AC_COUPLED || currentConnection == DIGHSB_CONN_DUT_B_AC_COUPLED
            || currentConnection == DIGHSB_CONN_ABUS_AC_COUPLED || currentConnection == DIGHSB_CONN_ABUS_AC_COUPLED_KELVIN)
        {
            gain =  DIGHSB_GAIN_OFF;
            switch (range)
            {
                case DIGHSB_RANGE_NONE:
                    atten = DIGHSB_ATTEN_OPEN;
                    gain =  DIGHSB_GAIN_OFF;
                    break;
                case DIGHSB_RANGE_1_25V:
                    atten = DIGHSB_ATTEN_0DB;
                    gain =  DIGHSB_GAIN_X1;
                    break;
                case DIGHSB_RANGE_1_75V:
                    atten = DIGHSB_ATTEN_3DB;
                    gain =  DIGHSB_GAIN_X1;
                    break;
                case DIGHSB_RANGE_2_5V:
                    atten = DIGHSB_ATTEN_6DB;
                    gain =  DIGHSB_GAIN_X1;
                    break;
                case DIGHSB_RANGE_3_5V:
                    atten = DIGHSB_ATTEN_9DB;
                    gain =  DIGHSB_GAIN_X1;
                    break;
                case DIGHSB_RANGE_5V:
                    atten = DIGHSB_ATTEN_12DB;
                    gain =  DIGHSB_GAIN_X1;
                    break;
                case DIGHSB_RANGE_NO_CHANGE:
                    return status;
                    break;
                default:
                    {
                        DigHsbDriverError("DigHsbSetRange()","Invalid Range Setting for AC Coupled Path - Valid Range{1.25V..5.0V}");
                        return STISTATUS_ERROR;
                    }
            }
        }
        else
        {
            switch (range)
            {
                case DIGHSB_RANGE_NONE:
                    atten = DIGHSB_ATTEN_OPEN;
                    gain =  DIGHSB_GAIN_OFF;
                    break;
                case DIGHSB_RANGE_75MV:
                    atten = DIGHSB_ATTEN_0DB;
                    gain =  DIGHSB_GAIN_X16;
                    break;
                case DIGHSB_RANGE_100MV:
                    atten = DIGHSB_ATTEN_3DB;
                    gain =  DIGHSB_GAIN_X16;
                    break;
                case DIGHSB_RANGE_150MV:
                    atten = DIGHSB_ATTEN_6DB;
                    gain =  DIGHSB_GAIN_X16;
                    break;
                case DIGHSB_RANGE_200MV:
                    atten = DIGHSB_ATTEN_9DB;
                    gain =  DIGHSB_GAIN_X16;
                    break;
                case DIGHSB_RANGE_310MV:
                    atten = DIGHSB_ATTEN_0DB;
                    gain =  DIGHSB_GAIN_X4;
                    break;
                case DIGHSB_RANGE_400MV:
                    atten = DIGHSB_ATTEN_3DB;
                    gain =  DIGHSB_GAIN_X4;
                    break;
                case DIGHSB_RANGE_625MV:
                    atten = DIGHSB_ATTEN_6DB;
                    gain =  DIGHSB_GAIN_X4;
                    break;
                case DIGHSB_RANGE_875MV:
                    atten = DIGHSB_ATTEN_9DB;
                    gain =  DIGHSB_GAIN_X4;
                    break;
                case DIGHSB_RANGE_1_25V:
                    atten = DIGHSB_ATTEN_0DB;
                    gain =  DIGHSB_GAIN_X1;
                    break;
                case DIGHSB_RANGE_1_75V:
                    atten = DIGHSB_ATTEN_3DB;
                    gain =  DIGHSB_GAIN_X1;
                    break;
                case DIGHSB_RANGE_2_5V:
                    atten = DIGHSB_ATTEN_6DB;
                    gain =  DIGHSB_GAIN_X1;
                    break;
                case DIGHSB_RANGE_3_5V:
                    atten = DIGHSB_ATTEN_9DB;
                    gain =  DIGHSB_GAIN_X1;
                    break;
                case DIGHSB_RANGE_5V:
                    atten = DIGHSB_ATTEN_12DB;
                    gain =  DIGHSB_GAIN_X1;
                    break;
                case DIGHSB_RANGE_NO_CHANGE:
                    return status;
                    break;
            }
        }
        status = DigHsbSetAttenuation(slot,pin,atten);
        if(status == STISTATUS_ERROR)
            return status;
        status = DigHsbSetGain(slot,pin,gain);
        if(status == STISTATUS_ERROR)
            return status;
        shadow->SetRange(pin,range);

        DigHsbSetCompensationDac(slot, pin, DIGHSB_COMPDAC_P);
        DigHsbSetCompensationDac(slot, pin, DIGHSB_COMPDAC_M);
    }
    else if (currentConnection >= DIGHSB_CONN_COAX_SYS && currentConnection <= DIGHSB_CONN_COAX_CAL)
    {
        if(range == DIGHSB_RANGE_NO_CHANGE)
            return status;
        else if (range == DIGHSB_RANGE_1_25V || range == DIGHSB_RANGE_NONE)
        {
            // Using Coax input set no input ranging
            status = DigHsbSetAttenuation(slot,pin,DIGHSB_ATTEN_OPEN);
            if(status == STISTATUS_ERROR)
                return status;
            status = DigHsbSetGain(slot,pin,DIGHSB_GAIN_OFF);
            if(status == STISTATUS_ERROR)
                return status;

            shadow->SetRange(pin,range);

            DigHsbSetCompensationDac(slot, pin, DIGHSB_COMPDAC_P);
            DigHsbSetCompensationDac(slot, pin, DIGHSB_COMPDAC_M);
        }
        else
        {
            DigHsbDriverError("DigHsbSetRange()","Only One Range Accepted for Coax Path - 1.0V ... Slot %d, Pin %d",slot,pin);
            status = STISTATUS_ERROR;
        }
    }
    else
    {
        message = new char[128];
        sprintf(message,"Unknown Connection... Slot %d, Pin %d",slot,pin);
        TraceDriver(message);
        delete [] message;
        status = STISTATUS_ERROR;
    }


    return status;
}


// Select filter for current or future pin connection
STISTATUS DigHsbSetFilter(UINT slot, UINT pin, DIGHSB_FILTER filter)
{
    STISTATUS           status = STISTATUS_ERROR;
    StiDigHsbShadow*    shadow;
    DIGHSB_FILTER       curFilter;

    if (!ValidDigHsbSlot(slot) ||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_DUAL,"DigHsbSetFilter",STR_IDX_FILTER))
    {
        FuncErrorMessage ("DigHsbSetFilter");
        return status;
    }
    if (pin==DIGHSB_CHAN_DUAL)
    {
        status = DigHsbSetFilter(slot,DIGHSB_CHAN_1,filter);
        if (status == STISTATUS_OK)
            status = DigHsbSetFilter(slot,DIGHSB_CHAN_2,filter);
        return status;
    }

    shadow = DigHsbGetShadow(slot);
    if(filter == DIGHSB_FILTER_NO_CHANGE)
    {
        curFilter = shadow->GetFilter(pin);
        if(curFilter == DIGHSB_FILTER_NO_CHANGE)
            filter = DIGHSB_FILTER_BYPASS;
        else
            filter = curFilter;
    }

    UINT regVal = DIGHSB_FILTER_BITS[filter];
    DigHsbWriteCpldRegister(slot,DIGHSB_FILTER_RLY + CPLD_ADR_OFFSET(pin),regVal);
    shadow = DigHsbGetShadow (slot);
    shadow->SetFilter(pin,filter);
    DigHsbSetCompensationDac(slot, pin, DIGHSB_COMPDAC_P);
    DigHsbSetCompensationDac(slot, pin, DIGHSB_COMPDAC_M);

    return STISTATUS_OK;
}
static int GetPinNumber (UINT slot, UINT pin)
{
    StiDigHsbBoard* testHeadBoard = DigHsbGetTestHeadBoard (slot);
    if (testHeadBoard)
        return testHeadBoard->GetShadowPtr()->GetPinNumber(pin);
    return 0;
}

static const char* syncSlaveMode[5] = 
{
    "Start",
    "Stop",
    "Single Step",
    "Trigger",
    "Disc"
};

static void SyncBusConnection (UINT slot, UINT pin, int mode, SYNCBUS_LINE line)
{
    int pinNumber = GetPinNumber (slot, pin);
    SyncBusConnectionState connection;
    connection.channel = pin + 1;
    connection.slot    = slot;
    connection.channelType = TH_SLOT_DIGHSB;
    connection.master = FALSE;
    connection.slave  = TRUE;
    connection.usageMode = mode;

    if (pinNumber > 0)
        snprintf (connection.pinName, PIN_NAME_LENGTH, "DIGHSB%d, %s", pinNumber, syncSlaveMode[mode]);
    else
        connection.pinName[0] = '\0';

    if (mode == 4)
    {   // API does not tell you which one.
        SbaRemoveSyncBusConnection (slot, SYNCBUS_LINE_1, connection);
        SbaRemoveSyncBusConnection (slot, SYNCBUS_LINE_2, connection);
        SbaRemoveSyncBusConnection (slot, SYNCBUS_LINE_3, connection);
        SbaRemoveSyncBusConnection (slot, SYNCBUS_LINE_4, connection);
        SbaRemoveSyncBusConnection (slot, SYNCBUS_LINE_5, connection);
        SbaRemoveSyncBusConnection (slot, SYNCBUS_LINE_6, connection);
        SbaRemoveSyncBusConnection (slot, SYNCBUS_LINE_7, connection);
        SbaRemoveSyncBusConnection (slot, SYNCBUS_LINE_8, connection);
    }
    else
        SbaAddSyncBusConnection    (slot, line, connection);
}

STISTATUS DigHsbConnectSyncTrigger (UINT slot, UINT pin, DIGHSB_SYNC_CONNECT syncCon, SYNCBUS_LINE syncLine)
{
    STISTATUS         status = STISTATUS_ERROR;
    StiDigHsbShadow   *shadow;

    if (!ValidDigHsbSlot(slot)||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_DUAL,"DigHsbConnectSyncTrigger",STR_IDX_PIN)||
        !DigHsbValueInRange(syncLine,SYNCBUS_LINE_1,SYNCBUS_LINE_8,"DigHsbConnectSyncTrigger",STR_IDX_SBUS_LINE)||
        !DigHsbValueInRange(syncCon,DIGHSB_SYNC_START,DIGHSB_SYNC_TRIGGER,"DigHsbConnectSyncTrigger",STR_IDX_SBUS_CON))

    {
        FuncErrorMessage ("DigHsbConnectSyncTrigger");
        return status;
    }

    if (pin == DIGHSB_CHAN_DUAL)
    {
        status =  DigHsbConnectSyncTrigger(slot, DIGHSB_CHAN_1, syncCon, syncLine);
        if(status == STISTATUS_OK)
            status = DigHsbConnectSyncTrigger(slot, DIGHSB_CHAN_2, syncCon, syncLine);
        return status;
    }

    DigHsbSyncBusDirectionControl (slot,syncLine, DIGHSB_SYNC_RECEIVE);
    SyncBusConnection (slot, pin, syncCon, syncLine);

    if(syncCon == DIGHSB_SYNC_TRIGGER)
    {
        WriteRegister(slot, GETREG(slot,DIGHSB_DSP_START_SYNL,DIGHSB_DSPDMA_SYN_SEL_ARM) + OFFSET(slot,MEM_ADR_OFFSET(pin),DSPDMA_ADR_OFFSET(pin)), syncLine);
        WriteRegister(slot, GETREG(slot,DIGHSB_DSP_STOP_SYNL,DIGHSB_DSPDMA_SYN_SEL_STOP) + OFFSET(slot,MEM_ADR_OFFSET(pin),DSPDMA_ADR_OFFSET(pin)), syncLine);
        WriteRegister(slot, GETREG(slot,DIGHSB_DSP_TRIG_SYNL,DIGHSB_DSPDMA_SYN_SEL_TRIG) + OFFSET(slot,MEM_ADR_OFFSET(pin),DSPDMA_ADR_OFFSET(pin)), syncLine);
    }
    else if(syncCon == DIGHSB_SYNC_START)
        WriteRegister(slot, GETREG(slot,DIGHSB_DSP_START_SYNL,DIGHSB_DSPDMA_SYN_SEL_ARM) + OFFSET(slot,MEM_ADR_OFFSET(pin),DSPDMA_ADR_OFFSET(pin)), syncLine);
    else if(syncCon == DIGHSB_SYNC_STOP)
        WriteRegister(slot, GETREG(slot,DIGHSB_DSP_STOP_SYNL,DIGHSB_DSPDMA_SYN_SEL_STOP) + OFFSET(slot,MEM_ADR_OFFSET(pin),DSPDMA_ADR_OFFSET(pin)), syncLine);
    else //syncCon == DIGHSB_SYNC_SINGLESTEP
        WriteRegister(slot, GETREG(slot,DIGHSB_DSP_TRIG_SYNL,DIGHSB_DSPDMA_SYN_SEL_TRIG) + OFFSET(slot,MEM_ADR_OFFSET(pin),DSPDMA_ADR_OFFSET(pin)), syncLine);

    shadow = DigHsbGetShadow(slot);
    shadow->SetSyncCon(pin,syncCon, syncLine);

    status = STISTATUS_OK;
    return status;
}

static BOOL IsOkToDisable(UINT slot, UINT pin, DIGHSB_SYNC_CONNECT syncCon)
{
    StiDigHsbShadow  *shadow = DigHsbGetShadow(slot);
    BOOL okToDisable = TRUE;
    SYNCBUS_LINE line = shadow->GetSyncCon(pin, syncCon); 
    //UINT otherChan = (pin%DIGHSB_CHAN_2) * 2;
    UINT otherChan = (pin == DIGHSB_CHAN_1) ? DIGHSB_CHAN_2: DIGHSB_CHAN_1;

    for(int k = 0; k < DIGHSB_SYNC_TRIGGER; k++)
    {
        SYNCBUS_LINE otherLine = shadow->GetSyncCon(otherChan,(DIGHSB_SYNC_CONNECT)k); 
        //if both channels on the same board are connected to the same line, then don't 
        //disconnect the transceiver
        if(line == otherLine)
        {
            okToDisable = FALSE;
            break;
        }
    }

    return okToDisable;
}

 STISTATUS DigHsbDisconnectSyncTrigger (UINT slot, UINT pin, DIGHSB_SYNC_CONNECT syncCon)
{
    STISTATUS            status = STISTATUS_ERROR;
    StiDigHsbShadow     *shadow;

    if (!ValidDigHsbSlot(slot)||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_DUAL,"DigHsbDisconnectSyncTrigger",STR_IDX_PIN))

    {
        FuncErrorMessage ("DigHsbDisconnectSyncTrigger");
        return status;
    }
    
    if (pin == DIGHSB_CHAN_DUAL)
    {
        status =  DigHsbDisconnectSyncTrigger(slot, DIGHSB_CHAN_1,syncCon);
        if(status == STISTATUS_OK)
            status = DigHsbDisconnectSyncTrigger(slot, DIGHSB_CHAN_2,syncCon);
        return status;
    }
    

    shadow = DigHsbGetShadow(slot);
    if(syncCon == DIGHSB_SYNC_TRIGGER)
    {
        
        for(int j = 0; j < DIGHSB_SYNC_TRIGGER; j++)
        {
            SYNCBUS_LINE line = shadow->GetSyncCon(pin, (DIGHSB_SYNC_CONNECT)j);
            if(line != SYNCBUS_LINE_DISABLED && IsOkToDisable(slot, pin, (DIGHSB_SYNC_CONNECT)j))
            {
                DigHsbSyncBusDirectionControl (slot, line, DIGHSB_SYNC_DISABLE); 
                SyncBusConnection (slot, pin, 4, line);
            }
        }
        
        WriteRegister(slot, GETREG(slot,DIGHSB_DSP_START_SYNL,DIGHSB_DSPDMA_SYN_SEL_ARM) + OFFSET(slot,MEM_ADR_OFFSET(pin),DSPDMA_ADR_OFFSET(pin)), 0x0000);
        WriteRegister(slot, GETREG(slot,DIGHSB_DSP_STOP_SYNL,DIGHSB_DSPDMA_SYN_SEL_STOP) + OFFSET(slot,MEM_ADR_OFFSET(pin),DSPDMA_ADR_OFFSET(pin)), 0x0000);
        WriteRegister(slot, GETREG(slot,DIGHSB_DSP_TRIG_SYNL,DIGHSB_DSPDMA_SYN_SEL_TRIG) + OFFSET(slot,MEM_ADR_OFFSET(pin),DSPDMA_ADR_OFFSET(pin)), 0x0000);

    }
    else if(syncCon == DIGHSB_SYNC_START)
    {
        
        SYNCBUS_LINE line = shadow->GetSyncCon(pin, syncCon); 
        if (line != shadow->GetSyncCon(pin, DIGHSB_SYNC_STOP) && line != shadow->GetSyncCon(pin, DIGHSB_SYNC_SINGLESTEP))
            if(line != SYNCBUS_LINE_DISABLED && IsOkToDisable(slot, pin, syncCon))
            {
                DigHsbSyncBusDirectionControl (slot, line, DIGHSB_SYNC_DISABLE); 
                SyncBusConnection (slot, pin, 4, line);
            }
        
        WriteRegister(slot, GETREG(slot,DIGHSB_DSP_START_SYNL,DIGHSB_DSPDMA_SYN_SEL_ARM) + OFFSET(slot,MEM_ADR_OFFSET(pin),DSPDMA_ADR_OFFSET(pin)), 0x0000);
    }
    else if(syncCon == DIGHSB_SYNC_STOP)
    {
        
        SYNCBUS_LINE line = shadow->GetSyncCon(pin, syncCon); 
        if (line != shadow->GetSyncCon(pin, DIGHSB_SYNC_START) && line != shadow->GetSyncCon(pin, DIGHSB_SYNC_SINGLESTEP))
            if(line != SYNCBUS_LINE_DISABLED && IsOkToDisable(slot, pin, syncCon))
            {
                DigHsbSyncBusDirectionControl (slot, line, DIGHSB_SYNC_DISABLE); 
                SyncBusConnection (slot, pin, 4, line);
            }
        
        WriteRegister(slot, GETREG(slot,DIGHSB_DSP_STOP_SYNL,DIGHSB_DSPDMA_SYN_SEL_STOP) + OFFSET(slot,MEM_ADR_OFFSET(pin),DSPDMA_ADR_OFFSET(pin)), 0x0000);
    }
    else //syncCon == DIGHSB_SYNC_SINGLESTEP
    {
        
        SYNCBUS_LINE line = shadow->GetSyncCon(pin, syncCon); 
        if (line != shadow->GetSyncCon(pin, DIGHSB_SYNC_START) && line != shadow->GetSyncCon(pin, DIGHSB_SYNC_STOP))
            if(line != SYNCBUS_LINE_DISABLED && IsOkToDisable(slot, pin, syncCon))
            {
                DigHsbSyncBusDirectionControl (slot, line, DIGHSB_SYNC_DISABLE); 
                SyncBusConnection (slot, pin, 4, line);
            }
        
        WriteRegister(slot, GETREG(slot,DIGHSB_DSP_TRIG_SYNL,DIGHSB_DSPDMA_SYN_SEL_TRIG) + OFFSET(slot,MEM_ADR_OFFSET(pin),DSPDMA_ADR_OFFSET(pin)), 0x0000);
    }

    shadow->SetSyncCon(pin,syncCon, SYNCBUS_LINE_DISABLED);
    status = STISTATUS_OK;
    return status;
}
struct abusConnectInfo
{
    UINT mask;
    const char* description;
};

static abusConnectInfo connectMode[DIGHSB_CONN_MAX + 1] = 
{
    0x0000, "",
    0x0000, "",
    0x0000, "",
    0x0000, "",
    0x0000, "",
    0x0000, "",
    0x0000, "",
    0x0000, "",
    0x0000, "",
    0x0001, "Single Pos",
    0x0004, "Single Neg",
    0x0005, "Differential",
    0x0005, "AC Coupled",
    0x0003, "Single Pos Kelvin",
    0x000C, "Single Neg Kelvin",
    0x000F, "Differential Kelvin",
    0x000F, "AC Coupled Kelvin",
    0x0000, "",
    0x0000, "",
    0x0000, "",
    0x0000, "",
    0x0000, "",
    0x0000, "",
    0x0001, "Single Pos A DUT",
    0x0004, "Single Neg A DUT",
    0x0005, "Differential A DUT",
    0x0001, "Single Pos B DUT",
    0x0004, "Single Neg B DUT",
    0x0005, "Differential B DUT",
    0x0003, "Single Pos A DUT Kelvin",
    0x000C, "Single Neg A DUT Kelvin",
    0x000F, "Differential A DUT Kelvin",
    0x0003, "Single Pos B DUT Kelvin",
    0x000C, "Single Neg B DUT Kelvin",
    0x000F, "Differential B DUT Kelvin",
    0x0000, ""
};

static void AnalogBusConnection (UINT slot, UINT pin, DIGHSB_CONN_TYPE mode)
{
    int pinNumber = GetPinNumber (slot, pin);
    AnalogBusConnectionState connection;
    connection.channel = pin + 1;
    connection.slot    = slot;
    connection.channelType = TH_SLOT_DIGHSB;

    if (pinNumber > 0)
        snprintf (connection.pinName, PIN_NAME_LENGTH, "DIGHSB%d, %s", pinNumber, connectMode[mode].description);
    else
        connection.pinName[0] = '\0';

    SbaRemoveAnalogBusConnection (slot, ABUS_LINE_1, connection);
    SbaRemoveAnalogBusConnection (slot, ABUS_LINE_2, connection);
    SbaRemoveAnalogBusConnection (slot, ABUS_LINE_3, connection);
    SbaRemoveAnalogBusConnection (slot, ABUS_LINE_4, connection);
    if (connectMode[mode].mask & 0x0001)
        SbaAddAnalogBusConnection (slot, ABUS_LINE_1, connection);
    if (connectMode[mode].mask & 0x0002)
        SbaAddAnalogBusConnection (slot, ABUS_LINE_2, connection);
    if (connectMode[mode].mask & 0x0004)
        SbaAddAnalogBusConnection (slot, ABUS_LINE_3, connection);
    if (connectMode[mode].mask & 0x0008)
        SbaAddAnalogBusConnection (slot, ABUS_LINE_4, connection);
}

// Connect input to channel, set range, filter
STISTATUS DigHsbConnect (UINT slot, UINT pin, DIGHSB_CONN_TYPE connect, DIGHSB_RANGE range, DIGHSB_FILTER filter, BOOL external_offset, BOOL keepOffsetMode )
{
    STISTATUS           status = STISTATUS_ERROR;
    StiDigHsbShadow     *shadow;

    if (!ValidDigHsbSlot(slot)||
        !DigHsbValueInRange((DIGHSB_CHAN)(pin),DIGHSB_CHAN_1,DIGHSB_CHAN_DUAL,"DigHsbConnect",STR_IDX_PIN) ||
        !DigHsbValueInRange(range,DIGHSB_RANGE_NONE,DIGHSB_RANGE_NO_CHANGE,"DigHsbConnect",STR_IDX_RANGE) ||
        !DigHsbValueInRange(filter,DIGHSB_FILTER_NONE,DIGHSB_FILTER_NO_CHANGE,"DigHsbConnect",STR_IDX_FILTER)||
        !DigHsbValueInRange((DIGHSB_CONN_TYPE)connect, DIGHSB_CONN_NONE, DIGHSB_CONN_MAX,"DigHsbConnect",STR_IDX_CONN))
    {
        FuncErrorMessage ("DigHsbConnect");
        return status;
    }
    if (pin == DIGHSB_CHAN_DUAL)
    {
        status = DigHsbConnect (slot, DIGHSB_CHAN_1,connect,range,filter, external_offset, keepOffsetMode );
        if (status == STISTATUS_OK)
            status = DigHsbConnect (slot, DIGHSB_CHAN_2,connect,range,filter, external_offset, keepOffsetMode );
        return status;
    }

    shadow = DigHsbGetShadow(slot);
    if (range == DIGHSB_RANGE_NO_CHANGE)
    {
        range = shadow->GetRange(pin);
    }
    // if user selects COAX and range is not 0.5V
    if (connect >= DIGHSB_CONN_COAX_SYS &&
        connect <= DIGHSB_CONN_COAX_CAL &&
        range != DIGHSB_RANGE_1_25V)
    {
        // force range to 1.25v, DigHsbConnect will do the rest
        range = DIGHSB_RANGE_1_25V;
    }

    status = DigHsbSetRange(slot,pin,DIGHSB_RANGE_NONE);  // disconnect gain stage
    AnalogBusConnection (slot, pin, connect);
    if(status == STISTATUS_OK)
    {
        status = DigHsbSetInputConnect(slot,pin,connect,external_offset, keepOffsetMode);
        if(status == STISTATUS_OK)
        {
            status = DigHsbSetRange(slot,pin,range);
            if(status == STISTATUS_OK)
            {
                status = DigHsbSetFilterInputConnect(slot,pin,connect);
                if(status == STISTATUS_OK)
                    if (filter < DIGHSB_FILTER_NO_CHANGE)
                        status = DigHsbSetFilter(slot,pin,filter);
            }
        }
    }
    return status;
}

// Connect input to channel, set range, filter
STISTATUS DigHsbConnectFloatRange (UINT slot, UINT pin, DIGHSB_CONN_TYPE connect, float range, DIGHSB_FILTER filter, BOOL external_offset)
{

    STISTATUS           status = STISTATUS_ERROR;
    //StiDigHsbShadow     *shadow;
    DIGHSB_RANGE        rangeEnum;

    if (!ValidDigHsbSlot(slot)||
        !DigHsbValueInRange((DIGHSB_CHAN)(pin),DIGHSB_CHAN_1,DIGHSB_CHAN_DUAL,"DigHsbConnectFloatRange",STR_IDX_PIN) ||
        !DigHsbValueInRange(range,0.0f,5.0f,"DigHsbConnectFloatRange",STR_IDX_RANGE) ||
        !DigHsbValueInRange(filter,DIGHSB_FILTER_NONE,DIGHSB_FILTER_NO_CHANGE,"DigHsbConnectFloatRange",STR_IDX_FILTER)||
        !DigHsbValueInRange((DIGHSB_CONN_TYPE)connect, DIGHSB_CONN_NONE, DIGHSB_CONN_MAX,"DigHsbConnectFloatRange",STR_IDX_CONN))
    {
        FuncErrorMessage ("DigHsbConnectFloatRange");
        return status;
    }

    if (pin == DIGHSB_CHAN_DUAL)
    {
        status = DigHsbConnectFloatRange (slot, DIGHSB_CHAN_1,connect,range,filter, external_offset);
        if (status == STISTATUS_OK)
            status = DigHsbConnectFloatRange (slot, DIGHSB_CHAN_2,connect,range,filter, external_offset);
        return status;
    }

    //shadow = DigHsbGetShadow(slot);
    for ( rangeEnum = DIGHSB_RANGE_75MV; rangeEnum < DIGHSB_RANGE_NO_CHANGE;  rangeEnum = (DIGHSB_RANGE)(rangeEnum + 1))
    {
        if ( range <=  RANGE_SCALE_MAP[rangeEnum])
            break;
    }
    // if user selects COAX and range is not 0.5V
    if (connect >= DIGHSB_CONN_COAX_SYS &&
        connect <= DIGHSB_CONN_COAX_CAL &&
        rangeEnum != DIGHSB_RANGE_1_25V)
    {
        // force range to 1.25v, DigHsbConnect will do the rest
        rangeEnum = DIGHSB_RANGE_1_25V;
    }
    status = DigHsbSetRange(slot,pin,DIGHSB_RANGE_NONE);  // disconnect gain stage
    if(status == STISTATUS_OK)
    {
        status = DigHsbSetInputConnect(slot,pin,connect,external_offset);
        if(status == STISTATUS_OK)
        {
            status = DigHsbSetRange(slot,pin,rangeEnum);
            if(status == STISTATUS_OK)
            {
                status = DigHsbSetFilterInputConnect(slot,pin,connect);
                if(status == STISTATUS_OK)
                {
                    if (filter < DIGHSB_FILTER_NO_CHANGE)
                        status = DigHsbSetFilter(slot,pin,filter);
                }
            }
        }
    }

    return status;
}


// Disconnect pin from external connections.
// Disconnect un-energizes all DUT,Analog,Cal and Range relays for the addressed pin
// filter setting(s) are unaffected
STISTATUS DigHsbDisconnect (UINT slot, UINT pin, BOOL keepOffsetMode )
{
    STISTATUS   status = STISTATUS_ERROR;
   	status = DigHsbConnect(slot,pin,DIGHSB_CONN_NONE,DIGHSB_RANGE_NO_CHANGE,DIGHSB_FILTER_NO_CHANGE, FALSE, keepOffsetMode);
    return status;
}

const STEPREG DIGHSB_OFFSET_REF_BITS[DIGHSB_OFFSET_GND+1] = {0x0,0x2,0x2,0x1,0x4,0x8};

STISTATUS DigHsbSetOffsetReference(UINT slot, UINT pin, DIGHSB_OFFSET_TYPE offset, float dacValue)
{
    STISTATUS         status = STISTATUS_ERROR;
    StiDigHsbShadow  *shadow;
    STEPREG           refOffsetMask = 0x24; //Don't change offset ref relays
    STEPREG           offsetBits = 0x0;
    UINT              regVal;

    if (!ValidDigHsbSlot(slot) ||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_DUAL,"DigHsbSetOffsetReference",STR_IDX_PIN) ||
        !DigHsbValueInRange(offset,DIGHSB_OFFSET_NONE,DIGHSB_OFFSET_GND,"DigHsbSetOffsetReference",STR_IDX_OFF_REF))
    {

        FuncErrorMessage ("DigHsbSetOffsetReference");
        return status;
    }
    if (pin == DIGHSB_CHAN_DUAL)
    {
        status = DigHsbSetOffsetReference(slot,DIGHSB_CHAN_1,offset,dacValue);
        if (status == STISTATUS_OK)
            status = DigHsbSetOffsetReference(slot,DIGHSB_CHAN_2,offset,dacValue);
        return status;
    }

    shadow = DigHsbGetShadow(slot);

    DIGHSB_OFFSET_TYPE currentOffsetRef = shadow->GetReference(pin);

    shadow->SetGdtRelay(pin, DIGHSB_REF_A_RELAY, DIGHSB_RELAY_OPEN);
    shadow->SetGdtRelay(pin, DIGHSB_REF_B_RELAY, DIGHSB_RELAY_OPEN); 
    shadow->SetGdtRelay(pin, DIGHSB_OFFSET_DAC_RELAY, DIGHSB_RELAY_OPEN);
    shadow->SetGdtRelay(pin, DIGHSB_OFFSET_GROUND_RELAY, DIGHSB_RELAY_OPEN); 
    if(currentOffsetRef != offset)
    {
        if(currentOffsetRef == DIGHSB_OFFSET_DUT_A || currentOffsetRef == DIGHSB_OFFSET_DUT_B || offset == DIGHSB_OFFSET_NONE)
        {
            regVal = GetShadowedRegister(slot,DIGHSB_DUT_RLY + CPLD_ADR_OFFSET(pin)+ OFFSET(slot,0,DIGHSB_CPLD_NEW_FW_OFFSET));
            regVal &= ~refOffsetMask;  // keep everything but ref relays
            DigHsbWriteCpldRegister(slot,DIGHSB_DUT_RLY + CPLD_ADR_OFFSET(pin), regVal); //disconnect DUT connection
        }

        if(currentOffsetRef != DIGHSB_OFFSET_GND)
        {
            if(currentOffsetRef != DIGHSB_OFFSET_DAC)
            {
                DigHsbWriteCpldRegister(slot,DIGHSB_MEAS_OFFSET_RLY + CPLD_ADR_OFFSET(pin),DIGHSB_OFFSET_REF_BITS[DIGHSB_OFFSET_DAC]);//discharge the capacitors
                WaitWithSlotWrite(400, slot);//  wait 400us   

            }
            status = DigHsbSetOffsetDac(slot,pin,0.0); //program offset DAC to zero to discharge the capacitors
            if(status != STISTATUS_OK)
                return status;
            WaitWithSlotWrite(1000, slot);//  wait 1ms   
        }

        //make new connection
        DigHsbWriteCpldRegister(slot,DIGHSB_MEAS_OFFSET_RLY + CPLD_ADR_OFFSET(pin),DIGHSB_OFFSET_REF_BITS[offset]);
        if(offset == DIGHSB_OFFSET_DUT_A || offset == DIGHSB_OFFSET_DUT_B)
        {
            offsetBits = 0x4;
            if(offset == DIGHSB_OFFSET_DUT_B)
                offsetBits = 0x20;
            // close Dut ref relays
            regVal = GetShadowedRegister(slot,DIGHSB_DUT_RLY + CPLD_ADR_OFFSET(pin)+ OFFSET(slot,0,DIGHSB_CPLD_NEW_FW_OFFSET));
            regVal &= ~refOffsetMask;  // keep everything but ref relays
            regVal |= offsetBits;
            DigHsbWriteCpldRegister(slot,DIGHSB_DUT_RLY + CPLD_ADR_OFFSET(pin), regVal);
        }
        WaitWithSlotWrite(400, slot);//  wait 400us   

    }
    if(offset == DIGHSB_OFFSET_DUT_A)
        shadow->SetGdtRelay(pin, DIGHSB_REF_A_RELAY, DIGHSB_RELAY_CLOSE);
    else if(offset == DIGHSB_OFFSET_DUT_B)
        shadow->SetGdtRelay(pin, DIGHSB_REF_B_RELAY, DIGHSB_RELAY_CLOSE);
    else if(offset == DIGHSB_OFFSET_DAC)
        shadow->SetGdtRelay(pin, DIGHSB_OFFSET_DAC_RELAY, DIGHSB_RELAY_CLOSE);
    else if(offset == DIGHSB_OFFSET_GND) 
        shadow->SetGdtRelay(pin, DIGHSB_OFFSET_GROUND_RELAY, DIGHSB_RELAY_CLOSE);

    status = STISTATUS_OK;
    if ( offset == DIGHSB_OFFSET_DAC)
        status =  DigHsbSetOffsetDac(slot,pin,dacValue);
    if(status == STISTATUS_OK)
        // shadow the new offset reference connection
        shadow->SetReference(pin,offset);

    return status;
}





STISTATUS DigHsbSyncBusMasterDisable (UINT slot, SYNCBUS_LINE line, DIGHSB_SBUS_MSTR_MODE mode)

{
    STISTATUS    status = STISTATUS_ERROR;

    return status;
}



STISTATUS DigHsbSetSampleRate (UINT slot, DIGHSB_CLKSEL clockSelect, double sampleRate)
{
    STISTATUS        retVal = STISTATUS_ERROR;
    StiDigHsbBoard  *board;
    StiDigHsbShadow *shadow;
    double           clockFreq;
    double           val;
    USHORT           divider = 1;
    ULONG	     decimationRatio = 0;
    ULONG	     decimationRatioExp;

    if (ValidDigHsbSlot(slot))
    {
        board = DigHsbGetTestHeadBoard(slot);
        shadow = board->GetShadowPtr();
        clockFreq = sampleRate;

        if(sampleRate < DIGHSB_MIN_CLOCK_FREQUENCY)
        {
            
            if(sampleRate <= (50e6/16))
            {
                val = 50e6/sampleRate;
                decimationRatioExp = (ULONG)ceil(log2(val));
            }
            else
            {
                val = (100e6/sampleRate);
                decimationRatioExp = (ULONG)log2(val);
            }
            decimationRatio = (ULONG)pow(2.0,(double)decimationRatioExp);
            clockFreq = sampleRate * decimationRatio;
            divider = (USHORT)decimationRatio;
        }
        retVal = DigHsbSetClock(slot, clockSelect, clockFreq);
        if(DigHsbGetVerNum(slot) <= 2)
            DigHsbSetDividerVal(slot, DIGHSB_CHAN_DUAL,divider);
        else
        {
            if(shadow->GetClockMode(DIGHSB_CHAN_1) == TRUE || shadow->GetClockMode(DIGHSB_CHAN_2) == TRUE)
            {
                if(sampleRate < DIGHSB_MIN_CLOCK_FREQ_W_PCD)
                {
                    DigHsbDriverError("DigHsbSetSampleRate", "Frequency %f Not in Range {%f..%f}", sampleRate, DIGHSB_MIN_CLOCK_FREQ_W_PCD, DIGHSB_MAX_CLOCK_FREQUENCY);
                    return STISTATUS_ERROR;
                }
                DigHsbSetDividerVal(slot, DIGHSB_CHAN_DUAL,divider);
                DigHsbSetDecimationRatio(slot,DIGHSB_CHAN_DUAL, 0);
            }
            else
            {
                if(sampleRate < (DIGHSB_MIN_CLOCK_FREQ_W_DECI))
                {
                    DigHsbDriverError("DigHsbSetSampleRate", "Frequency %f Not in Range {%f..%f}", sampleRate, DIGHSB_MIN_CLOCK_FREQ_W_DECI, DIGHSB_MAX_CLOCK_FREQUENCY);
                    return STISTATUS_ERROR;
                }
                //Always program PCD first because programming decimation may kick in PCD
                DigHsbSetDividerVal(slot, DIGHSB_CHAN_DUAL, 1);
                DigHsbSetDecimationRatio(slot,DIGHSB_CHAN_DUAL, decimationRatio);
                
            }
        }

        shadow->SetSampleRate(DIGHSB_CHAN_1, clockSelect, sampleRate);
        shadow->SetSampleRate(DIGHSB_CHAN_2, clockSelect, sampleRate);

    }
    else
    {
        FuncErrorMessage ("DigHsbSetSampleRate");
    }
    return retVal;
}
STISTATUS DigHsbSetLoFrequency (UINT slot, UINT pin, double lo_freq, double adc_rate)
{

    STISTATUS        status = STISTATUS_ERROR;
    StiDigHsbShadow *shadow;
    unsigned64       tuningWord;
    double           R;
    // int              I;

    if (ValidDigHsbSlot(slot))
    {
        if (pin == DIGHSB_CHAN_DUAL)
        {
            status = DigHsbSetLoFrequency(slot,DIGHSB_CHAN_1,lo_freq, adc_rate);
            if (status == STISTATUS_OK)
                status = DigHsbSetLoFrequency(slot,DIGHSB_CHAN_2,lo_freq, adc_rate);
            return status;
        }
        shadow = DigHsbGetShadow(slot);
        shadow->SetLoFrequency(pin,lo_freq);
	
       // I = (int)fabs(lo_freq/(adc_rate/2));	
        R = fmod(fabs(lo_freq),adc_rate);
        tuningWord = (unsigned64)((R/adc_rate) * pow(2.0,48.0));
	if(lo_freq > 0.0)
            tuningWord = (unsigned64)pow(2.0,48.0) - tuningWord;
        status = DigHsbSetLoTuningWord(slot, pin, tuningWord);

    }
    return status;
}

STISTATUS DigHsbSetLoTuningWord (UINT slot, UINT pin, unsigned64 tuningWord)
{

    STISTATUS        status = STISTATUS_ERROR;
    STEPREG          regVal;
    StiDigHsbShadow *shadow;

    if (ValidDigHsbSlot(slot))
    {
        if (pin == DIGHSB_CHAN_DUAL)
        {
            status = DigHsbSetLoTuningWord(slot,DIGHSB_CHAN_1,tuningWord);
            if (status == STISTATUS_OK)
                status = DigHsbSetLoTuningWord(slot,DIGHSB_CHAN_2,tuningWord);
            return status;
        }

        //Write the first 16bit tuning word
        regVal = (STEPREG)(tuningWord & 0xffff);
        WriteRegister(slot,DIGHSB_DSPDAT_TUNE_W0 + DSPDAT_ADR_OFFSET(pin), regVal);
        //Write the 2nd 16bit tuning word
        regVal = (STEPREG)((tuningWord >> 16) & 0xffff);
        WriteRegister(slot,DIGHSB_DSPDAT_TUNE_W1 + DSPDAT_ADR_OFFSET(pin), regVal);
        //Write the 3rd 16bit tuning word
        regVal= (STEPREG)((tuningWord >> 32) & 0xffff);
        WriteRegister(slot,DIGHSB_DSPDAT_TUNE_W2 + DSPDAT_ADR_OFFSET(pin), regVal);

        shadow = DigHsbGetShadow(slot);
        shadow->SetLoTuningWord(pin,tuningWord);
        status = STISTATUS_OK;
    }
    return status;
}
STISTATUS DigHsbEnableDDC (UINT slot, UINT pin)
{

    STISTATUS        status = STISTATUS_ERROR;
    StiDigHsbShadow *shadow;

    if(DigHsbGetVerNum(slot) <= 2)
        return STISTATUS_OK;

    if (ValidDigHsbSlot(slot))
    {
        if (pin == DIGHSB_CHAN_DUAL)
        {
            status = DigHsbEnableDDC(slot,DIGHSB_CHAN_1);
            if (status == STISTATUS_OK)
                status = DigHsbEnableDDC(slot,DIGHSB_CHAN_2);
            return status;
        }
        shadow = DigHsbGetShadow(slot);
        shadow->SetDDCFlag(pin,TRUE);
        status = STISTATUS_OK;

    }
    return status;
}
STISTATUS DigHsbDisableDDC (UINT slot, UINT pin)
{

    STISTATUS        status = STISTATUS_ERROR;
    StiDigHsbShadow *shadow;

    if(DigHsbGetVerNum(slot) <= 2)
        return STISTATUS_OK;

    if (ValidDigHsbSlot(slot))
    {
        if (pin == DIGHSB_CHAN_DUAL)
        {
            status = DigHsbDisableDDC(slot,DIGHSB_CHAN_1);
            if (status == STISTATUS_OK)
                status = DigHsbDisableDDC(slot,DIGHSB_CHAN_2);
            return status;
        }
        shadow = DigHsbGetShadow(slot);
        shadow->SetDDCFlag(pin,FALSE);
        status = STISTATUS_OK;

    }
    return status;
}
STISTATUS DigHsbEnableBurstRead (UINT slot, UINT pin)
{

    STISTATUS        status = STISTATUS_ERROR;
    StiDigHsbShadow *shadow;

    if (ValidDigHsbSlot(slot))
    {
        if (pin == DIGHSB_CHAN_DUAL)
        {
            status = DigHsbEnableBurstRead(slot,DIGHSB_CHAN_1);
            if (status == STISTATUS_OK)
                status = DigHsbEnableBurstRead(slot,DIGHSB_CHAN_2);
            return status;
        }

        shadow = DigHsbGetShadow(slot);
        shadow->SetBurstFlag(pin,TRUE);
        status = STISTATUS_OK;
    }
    return status;
}
STISTATUS DigHsbDisableBurstRead (UINT slot, UINT pin)
{

    STISTATUS        status = STISTATUS_ERROR;
    StiDigHsbShadow *shadow;

    if (ValidDigHsbSlot(slot))
    {
        if (pin == DIGHSB_CHAN_DUAL)
        {
            status = DigHsbDisableBurstRead(slot,DIGHSB_CHAN_1);
            if (status == STISTATUS_OK)
                status = DigHsbDisableBurstRead(slot,DIGHSB_CHAN_2);
            return status;
        }

        shadow = DigHsbGetShadow(slot);
        shadow->SetBurstFlag(pin,FALSE);
        status = STISTATUS_OK;
    }
    return status;
}

STISTATUS DigHsbEnableTestMode (UINT slot, UINT pin)
{

    STISTATUS        status = STISTATUS_ERROR;
    StiDigHsbShadow *shadow;

    if (ValidDigHsbSlot(slot))
    {
        if (pin == DIGHSB_CHAN_DUAL)
        {
            status = DigHsbEnableTestMode(slot,DIGHSB_CHAN_1);
            if (status == STISTATUS_OK)
                status = DigHsbEnableTestMode(slot,DIGHSB_CHAN_2);
            return status;
        }
        WriteRegister (slot, DIGHSB_MEMDMA_TEST + MEMDMA_ADR_OFFSET(pin) , 0x0001);
        shadow = DigHsbGetShadow(slot);
        shadow->SetTestModeFlag(pin,TRUE);
        status = STISTATUS_OK;
    }
    return status;
}
STISTATUS DigHsbDisableTestMode (UINT slot, UINT pin)
{

    STISTATUS        status = STISTATUS_ERROR;
    StiDigHsbShadow *shadow;

    if (ValidDigHsbSlot(slot))
    {
        if (pin == DIGHSB_CHAN_DUAL)
        {
            status = DigHsbDisableTestMode(slot,DIGHSB_CHAN_1);
            if (status == STISTATUS_OK)
                status = DigHsbDisableTestMode(slot,DIGHSB_CHAN_2);
            return status;
        }

        shadow = DigHsbGetShadow(slot);
        shadow->SetTestModeFlag(pin,FALSE);
        status = STISTATUS_OK;
    }
    return status;
}
STISTATUS DigHsbEnableUTPTestMode (UINT slot, UINT pin)
{

    STISTATUS        status = STISTATUS_ERROR;
    StiDigHsbBoard  *board;
    USHORT           regVal;
    StiDigHsbShadow *shadow;

    if (ValidDigHsbSlot(slot))
    {
        if (pin == DIGHSB_CHAN_DUAL)
        {
            status = DigHsbEnableUTPTestMode(slot,DIGHSB_CHAN_1);
            if (status == STISTATUS_OK)
                status = DigHsbEnableUTPTestMode(slot,DIGHSB_CHAN_2);
            return status;
        }
        board = DigHsbGetTestHeadBoard(slot);
        regVal = board->GetShadowedRegister(DIGHSB_DSPDAT_MODE + DSPDAT_ADR_OFFSET(pin));
        regVal |= 0x80;
        WriteRegister (slot, DIGHSB_DSPDAT_MODE + DSPDAT_ADR_OFFSET(pin) , regVal);
        shadow = DigHsbGetShadow(slot);
        shadow->SetUTPTestModeFlag(pin,TRUE);
        status = STISTATUS_OK;
    }
    return status;
}
STISTATUS DigHsbDisableUTPTestMode (UINT slot, UINT pin)
{

    STISTATUS        status = STISTATUS_OK;
    StiDigHsbBoard  *board;
    USHORT           regVal;
    StiDigHsbShadow *shadow;

    if (ValidDigHsbSlot(slot))
    {
        if (pin == DIGHSB_CHAN_DUAL)
        {
            status = DigHsbDisableUTPTestMode(slot,DIGHSB_CHAN_1);
            if (status == STISTATUS_OK)
                status = DigHsbDisableUTPTestMode(slot,DIGHSB_CHAN_2);
            return status;
        }
        board = DigHsbGetTestHeadBoard(slot);
        regVal = board->GetShadowedRegister(DIGHSB_DSPDAT_MODE + DSPDAT_ADR_OFFSET(pin));
        regVal &= ~0x80;
        WriteRegister (slot, DIGHSB_DSPDAT_MODE + DSPDAT_ADR_OFFSET(pin) , regVal);
        shadow = DigHsbGetShadow(slot);
        shadow->SetUTPTestModeFlag(pin,FALSE);
        status = STISTATUS_OK;    
    }
    return status;
}
STISTATUS DigHsbSetDecimationRatio (UINT slot, UINT pin, ULONG decimationRatio)
{
    StiDigHsbShadow *shadow;
    STISTATUS        status = STISTATUS_ERROR;
    STEPREG          regVal;
    StiDigHsbBoard  *board;

    if(DigHsbGetVerNum(slot) <= 2)
        return STISTATUS_OK;

    if((decimationRatio > 65536/* 2^12 * 2^4 */) || ((decimationRatio - 1 ) & decimationRatio) ) //test if decimation ratio is a power of 2 or 1
    {
        DigHsbDriverError("DigHsbSetDecimationRatio", "Invalid decimation ratio - %d", decimationRatio);
        return status;
    }
    if (ValidDigHsbSlot(slot))
    {
        if (pin == DIGHSB_CHAN_DUAL)
        {
            status = DigHsbSetDecimationRatio(slot,DIGHSB_CHAN_1,decimationRatio);
            if (status == STISTATUS_OK)
                status = DigHsbSetDecimationRatio(slot,DIGHSB_CHAN_2,decimationRatio);
            return status;
        }
        shadow = DigHsbGetShadow(slot);
        board = DigHsbGetTestHeadBoard(slot);
        regVal = board->GetShadowedRegister(DIGHSB_DSPDAT_MODE + DSPDAT_ADR_OFFSET(pin));
        regVal &= 0xFFE3; //mask out decimation bits 
        if(decimationRatio != 0)
        {
            if(decimationRatio > 16)
            {
                DigHsbSetDividerVal(slot, pin, decimationRatio/16);
                //WriteRegister(slot, DIGHSB_DSPDMA_PCD_VAL + DSPDMA_ADR_OFFSET(pin), (decimationRatio/16) - 1);
                //WriteRegister(slot, DIGHSB_DSPDAT_UTP_PCD + DSPDMA_ADR_OFFSET(pin), (decimationRatio/16) - 1);
                decimationRatio = 16;
            }
            regVal =(STEPREG)(log2((double)decimationRatio));
            regVal <<= 2;
        }

        WriteRegister(slot,DIGHSB_DSPDAT_MODE + DSPDAT_ADR_OFFSET(pin), regVal);

        shadow->SetDecimationRatio(pin,decimationRatio);
        status = STISTATUS_OK;
    }
    return status;
}
STISTATUS DigHsbSetDividerVal(UINT slot, UINT pin, USHORT k)
{

    STISTATUS   status = STISTATUS_ERROR;
    StiDigHsbShadow *shadow;
    StiDigHsbBoard  *board;

    if (ValidDigHsbSlot(slot))
    {

        if (pin == DIGHSB_CHAN_DUAL)
        {
            status = DigHsbSetDividerVal(slot,DIGHSB_CHAN_1,k);
            if (status == STISTATUS_OK)
                status = DigHsbSetDividerVal(slot,DIGHSB_CHAN_2,k);
            return status;
        }

        BOOL newFW = DigHsbGetVerNum(slot) > 2;
        if(k > 0)
        {
            board = DigHsbGetTestHeadBoard(slot);
            shadow = board->GetShadowPtr();
            shadow->SetDivVal(pin,k);
            if(newFW)
            {
                WriteRegister(slot, DIGHSB_DSPDMA_PCD_VAL + DSPDMA_ADR_OFFSET(pin), k-1);
                WriteRegister(slot, DIGHSB_DSPDAT_UTP_PCD + DSPDMA_ADR_OFFSET(pin), k-1);
            }
            else
            {
                //k can't be equal to 2. So if k == 2, shadow k = 2, this will
                //cause the start to reprogram the clock divider to twice the value
                //that it's currently set to.
                if( k != 2 )
                    WriteRegister(slot, DIGHSB_DSP_DIV_VAL + DSP_ADR_OFFSET(pin), k-1);
            }
        }
        status = STISTATUS_OK;
    }
    else
    {
        FuncErrorMessage ("DigHsbSetDividerVal");
    }
    return status;
}

STISTATUS DigHsbEnablePointClockDivider(UINT slot, UINT pin)
{

    STISTATUS        status = STISTATUS_ERROR;
    StiDigHsbBoard  *board;
    if (ValidDigHsbSlot(slot) && DigHsbValueInRange((DIGHSB_CHAN) pin,DIGHSB_CHAN_1,DIGHSB_CHAN_DUAL,"DigHsbEnablePointClockDivider",STR_IDX_PIN))
    {
        board = DigHsbGetTestHeadBoard(slot);
        StiDigHsbShadow *shadow = board->GetShadowPtr();
        for(pin = DIGHSB_CHAN_1; pin < DIGHSB_CHAN_DUAL; pin++)
        {
            if(shadow->GetClockMode(pin) == TRUE)
                continue;
            
            double sampleRate = shadow->GetSampleRate(pin);
            if(sampleRate < DIGHSB_MIN_CLOCK_FREQ_W_PCD)
            {
                DigHsbDriverError("DigHsbEnablePointClockDivider", "Frequency %f Not in Range {%f..%f}", sampleRate, DIGHSB_MIN_CLOCK_FREQ_W_PCD, DIGHSB_MAX_CLOCK_FREQUENCY);
                return STISTATUS_ERROR;
            }
            if(DigHsbGetVerNum(slot) > 2)
            {
                USHORT dec = shadow->GetDecimationRatio(pin);
                USHORT k = shadow->GetDivVal(pin);
                k *= dec;
                DigHsbSetDividerVal(slot, pin, k);
                DigHsbSetDecimationRatio(slot, pin, 0);
                DigHsbDisableDDC(slot,pin);
            }
            shadow->SetClockMode(pin,TRUE);
        }
        status = STISTATUS_OK;
    }
    else
    {
        FuncErrorMessage ("DigHsbEnablePointClockDivider");
    }
    return status;
}
STISTATUS DigHsbDisablePointClockDivider(UINT slot, UINT pin)
{

    STISTATUS        status = STISTATUS_ERROR;
    StiDigHsbBoard  *board;

    if (ValidDigHsbSlot(slot) && DigHsbValueInRange((DIGHSB_CHAN) pin,DIGHSB_CHAN_1,DIGHSB_CHAN_DUAL,"DigHsbDisablePointClockDivider",STR_IDX_PIN))
    {
        board = DigHsbGetTestHeadBoard(slot);
        StiDigHsbShadow *shadow = board->GetShadowPtr();
        for(pin = DIGHSB_CHAN_1; pin < DIGHSB_CHAN_DUAL; pin++)
        {
            if(shadow->GetClockMode(pin) == FALSE)
                continue;
        
            if(DigHsbGetVerNum(slot) > 2)
            {
                USHORT decimationRatio = shadow->GetDivVal(pin);
                DigHsbSetDividerVal(slot, pin,1);
                DigHsbSetDecimationRatio(slot, pin,decimationRatio);
            }
            shadow->SetClockMode(pin,FALSE);
        }
        status = STISTATUS_OK;
    }
    else
    {
        FuncErrorMessage ("DigHsbDisablePointClockDivider");
    }
    return status;
}
static STISTATUS DigHsbRestoreDspRegValues(UINT slot)
{
    STISTATUS        status = STISTATUS_ERROR;
    StiDigHsbBoard  *board  = DigHsbGetTestHeadBoard(slot);

    if (ValidDigHsbSlot(slot))
    {
        for(UINT pin = DIGHSB_CHAN_1; pin <= DIGHSB_CHAN_2; pin++)
        {
            USHORT dspdmaMode = board->GetShadowedRegister(DIGHSB_DSPDMA_MODE + DSPDMA_ADR_OFFSET(pin));
            WriteRegister(slot, DIGHSB_DSPDMA_MODE + DSPDMA_ADR_OFFSET(pin), dspdmaMode);
            USHORT synEna     = board->GetShadowedRegister(DIGHSB_DSPDMA_SYN_ENA + DSPDMA_ADR_OFFSET(pin));
            WriteRegister(slot, DIGHSB_DSPDMA_SYN_ENA + DSPDMA_ADR_OFFSET(pin), synEna);
            USHORT selArm     = board->GetShadowedRegister(DIGHSB_DSPDMA_SYN_SEL_ARM + DSPDMA_ADR_OFFSET(pin));
            WriteRegister(slot, DIGHSB_DSPDMA_SYN_SEL_ARM + DSPDMA_ADR_OFFSET(pin), selArm);
            USHORT selTrig    = board->GetShadowedRegister(DIGHSB_DSPDMA_SYN_SEL_TRIG + DSPDMA_ADR_OFFSET(pin));
            WriteRegister(slot, DIGHSB_DSPDMA_SYN_SEL_TRIG + DSPDMA_ADR_OFFSET(pin), selTrig);
            USHORT selStop    = board->GetShadowedRegister(DIGHSB_DSPDMA_SYN_SEL_STOP + DSPDMA_ADR_OFFSET(pin));
            WriteRegister(slot, DIGHSB_DSPDMA_SYN_SEL_STOP + DSPDMA_ADR_OFFSET(pin), selStop);
            USHORT smpLenH    = board->GetShadowedRegister(DIGHSB_DSPDMA_SMP_LEN_H + DSPDMA_ADR_OFFSET(pin));
            WriteRegister(slot, DIGHSB_DSPDMA_SMP_LEN_H + DSPDMA_ADR_OFFSET(pin), smpLenH);
            USHORT smpLenL    = board->GetShadowedRegister(DIGHSB_DSPDMA_SMP_LEN_L + DSPDMA_ADR_OFFSET(pin));
            WriteRegister(slot, DIGHSB_DSPDMA_SMP_LEN_L + DSPDMA_ADR_OFFSET(pin), smpLenL);
            USHORT loopLen    = board->GetShadowedRegister(DIGHSB_DSPDMA_LOOP_LEN + DSPDMA_ADR_OFFSET(pin));
            WriteRegister(slot, DIGHSB_DSPDMA_LOOP_LEN + DSPDMA_ADR_OFFSET(pin), loopLen);
            USHORT pcd        = board->GetShadowedRegister(DIGHSB_DSPDMA_PCD_VAL + DSPDMA_ADR_OFFSET(pin));
            WriteRegister(slot, DIGHSB_DSPDMA_PCD_VAL + DSPDMA_ADR_OFFSET(pin), pcd);
            USHORT datTune0   = board->GetShadowedRegister(DIGHSB_DSPDAT_TUNE_W0 + DSPDAT_ADR_OFFSET(pin));
            WriteRegister(slot, DIGHSB_DSPDAT_TUNE_W0 + DSPDMA_ADR_OFFSET(pin), datTune0);
            USHORT datTune1   = board->GetShadowedRegister(DIGHSB_DSPDAT_TUNE_W1 + DSPDAT_ADR_OFFSET(pin));
            WriteRegister(slot, DIGHSB_DSPDAT_TUNE_W1 + DSPDMA_ADR_OFFSET(pin), datTune1);
            USHORT datTune2   = board->GetShadowedRegister(DIGHSB_DSPDAT_TUNE_W2 + DSPDAT_ADR_OFFSET(pin));
            WriteRegister(slot, DIGHSB_DSPDAT_TUNE_W2 + DSPDMA_ADR_OFFSET(pin), datTune2);
            USHORT datMode    = board->GetShadowedRegister(DIGHSB_DSPDAT_MODE + DSPDAT_ADR_OFFSET(pin));
            WriteRegister(slot, DIGHSB_DSPDAT_MODE + DSPDMA_ADR_OFFSET(pin), datMode);
            USHORT numAvg     = board->GetShadowedRegister(DIGHSB_DSPDAT_NUM_AVG + DSPDAT_ADR_OFFSET(pin));
            WriteRegister(slot, DIGHSB_DSPDAT_NUM_AVG + DSPDMA_ADR_OFFSET(pin), numAvg);
            USHORT utpLenH    = board->GetShadowedRegister(DIGHSB_DSPDAT_UTP_LEN_H + DSPDAT_ADR_OFFSET(pin));
            WriteRegister(slot, DIGHSB_DSPDAT_UTP_LEN_H + DSPDMA_ADR_OFFSET(pin), utpLenH);
            USHORT utpLenL    = board->GetShadowedRegister(DIGHSB_DSPDAT_UTP_LEN_L + DSPDAT_ADR_OFFSET(pin));
            WriteRegister(slot, DIGHSB_DSPDAT_UTP_LEN_L + DSPDMA_ADR_OFFSET(pin), utpLenL);
            USHORT utpPcd     = board->GetShadowedRegister(DIGHSB_DSPDAT_UTP_PCD + DSPDAT_ADR_OFFSET(pin));
            WriteRegister(slot, DIGHSB_DSPDAT_UTP_PCD + DSPDMA_ADR_OFFSET(pin), utpPcd);
        }
    }
    else
    {
        FuncErrorMessage ("DigHsbRestoreDspRegValues");
    }

    return status;
}
STISTATUS DigHsbSetClock (UINT slot, DIGHSB_CLKSEL clockSelect, double frequency)
{
    STISTATUS        retVal = STISTATUS_OK;
    USHORT           clkDivider = 1;
    if (!ValidDigHsbSlot (slot) ||
        !DigHsbValueInRange(frequency,12.5e6,400e6,"DigHsbSetClock",STR_IDX_FREQ))
    {
        FuncErrorMessage ("DigHsbSetClock");
        return STISTATUS_ERROR;
    }
    DigHsbSelectClock ( slot, clockSelect );

    if (clockSelect == DIGHSB_CLKSEL_DDS)
    {
        StiDigHsbShadow *shadow = DigHsbGetShadow(slot);

        // set dds clock frequency here!
        int div = (int)(400e6 / frequency);
        if ( div < 2)
            clkDivider = 1;
        else if ( div < 4)
            clkDivider = 2;
        else if ( div < 8)
            clkDivider = 4;
        else if ( div < 16)
            clkDivider = 8;
        else
            clkDivider = 16;

        // Frequency Plan
        //  Divider   VCO Freq     Div Out Freq
        //     4    1600   - 1450     400   - 362.5
        //     5    1812.5 - 1500     362.5 - 300
        //     6    1800   - 1500     300   - 250
        //     7    1750   - 1575     250   - 225
        //     8    1800   - 1600     225   - 200

        double divOutFreq = frequency * clkDivider;
        int vcoDivider = 8;
        if ( divOutFreq > 362.5e6)
            vcoDivider = 4;
        else if ( divOutFreq > 300e6)
            vcoDivider = 5;
        else if ( divOutFreq > 250e6)
            vcoDivider = 6;
        else if ( divOutFreq > 225e6)
            vcoDivider = 7;
        else
            vcoDivider = 8;

       UINT shadowedVcoDivider = shadow->GetVcoDivider();
       if(shadowedVcoDivider != vcoDivider)
           DigHsbSetClkDividers(slot, 6, clkDivider); //SPR - 110357
       DigHsbSetClkDividers(slot, vcoDivider, clkDivider);
       double ddsFreq = divOutFreq/16;
       //Park clock mux on ground input
       BOOL newFW = DigHsbGetVerNum(slot) > 2;

       if(newFW)
           WriteRegister(slot, DIGHSB_DCM_CLKENA, DIGHSB_LCB_CLK_ENA|DIGHSB_MEM_CLK_ENA); //disable DSP clock
       else
           WriteRegister(slot,DIGHSB_CLK_MUX_SEL, 1);
       //Set the frequency
       DigHsbDdsSetFrequency(slot,DIGHSB_FREQ_DDS,ddsFreq);
       //Switch clock mux to live input
       if(newFW)
       {
           WriteRegister(slot, DIGHSB_DCM_CLKENA, DIGHSB_LCB_CLK_ENA|DIGHSB_MEM_CLK_ENA|DIGHSB_DSP_CLK_ENA); //re-enable DSP clock
           //restore things that disabling the clock wipe out
           DigHsbRestoreDspRegValues(slot);
       }
       else
           WriteRegister(slot,DIGHSB_CLK_MUX_SEL, 0);
       shadow->SetClockFreq(frequency);
    }
    return retVal;
}

const STEPREG  DIGHSB_CLOCK_BITS[DIGHSB_CLKSEL_NONE+1] = { 0xA, 0xE, 0x9, 0xB,
                                                            0xB, 0xB, 0xB,
                                                            0xB, 0xB, 0xB,
                                                                 0xB, 0x2};


STISTATUS DigHsbSelectClock (UINT slot, DIGHSB_CLKSEL clockSelect)
{
    STISTATUS        status = STISTATUS_ERROR;
    //STEPREG          regValue;
    StiDigHsbBoard   *board;
    StiDigHsbShadow  *shadow;

    if (!ValidDigHsbSlot(slot))
    {
        FuncErrorMessage ("DigHsbSelectClock");
        return status;
    }

    if ( clockSelect >= DIGHSB_CLKSEL_SYNC_1 && clockSelect <= DIGHSB_CLKSEL_SYNC_8)
    {
        //regValue = ((clockSelect - DIGHSB_CLKSEL_SYNC_1) << 1 ) + 0x1;
        //WriteRegister(slot,DIGHSB_SYN_CLK_MUX, regValue);
    }
    else
    {
        //WriteRegister(slot,DIGHSB_SYN_CLK_MUX, 0x0);
    }
    DigHsbWriteCpldRegister(slot, DIGHSB_CLK_SELECT, DIGHSB_CLOCK_BITS[clockSelect]);
    //shadow the clockSelect
    board = DigHsbGetTestHeadBoard(slot);
    if(board)
    {
        shadow = board->GetShadowPtr();
        if(shadow)
        {
            shadow->SetSelectedClock(clockSelect);
            status = STISTATUS_OK;
        }
    }

    return status;
}

STISTATUS DigHsbDefineWaveform(UINT slot, UINT pin, const char *waveName, ULONG startAddress, ULONG numPoints, USHORT loops, BOOL sixteenBits)
{

    STISTATUS           status = STISTATUS_ERROR;
    StiDigHsbBoard     *board;

    if (!ValidDigHsbSlot (slot) ||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_DUAL,"DigHsbDefineWaveform",STR_IDX_PIN))
    {
        FuncErrorMessage ("DigHsbDefineWaveform");
        return status;
    }
    if (pin == DIGHSB_CHAN_DUAL)
    {
        status =  DigHsbDefineWaveform(slot, DIGHSB_CHAN_1, waveName, startAddress, numPoints, loops, sixteenBits);
        if (status == STISTATUS_OK)
            status = DigHsbDefineWaveform (slot, DIGHSB_CHAN_2, waveName, startAddress, numPoints, loops, sixteenBits);
        return status;
    }

    board = DigHsbGetTestHeadBoard(slot);
    board->AddWaveform(pin, waveName, startAddress, numPoints, loops,1,FALSE,sixteenBits);

    return STISTATUS_OK;
}

// pin = dual indicates the dual start
static STISTATUS DigHsbSetTriggerOldFw (UINT slot, UINT pin, BOOL triggered, BOOL singlestep)
{
    STISTATUS           status = STISTATUS_ERROR;
    STEPREG             regValue;
    UINT                chan;
    StiDigHsbShadow     *shadow;
    //StiDigHsbBoard      *board;

    if (!ValidDigHsbSlot (slot) ||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_DUAL,"DigHsbSetTriggerOldFw",STR_IDX_PIN))
    {
        FuncErrorMessage ("DigHsbSetTriggerOldFw");
        return status;

    }

    //board = DigHsbGetTestHeadBoard(slot);
    shadow = DigHsbGetShadow(slot);
    if(pin == DIGHSB_CHAN_DUAL)
        chan = DIGHSB_CHAN_1;
    else
        chan = pin;

    for( ; chan <= pin && chan <= DIGHSB_CHAN_2; chan++)
    {
        if(singlestep)
        {
            WriteRegister(slot, DIGHSB_DSP_TRIG_MUX + DSP_ADR_OFFSET(chan), 0x0002);
            shadow->SetTrigger(chan, DIGHSB_TRIG_MUX, DIGHSB_TRIGGER_SYNC);
        }
        else if((shadow->GetClockMode(chan) == TRUE) && (shadow->GetSampleRate(chan) < DIGHSB_MIN_CLOCK_FREQUENCY) && (shadow->GetDivVal(chan) > 2))
        {
            WriteRegister(slot, DIGHSB_DSP_TRIG_MUX + DSP_ADR_OFFSET(chan), 0x0001);
            shadow->SetTrigger(chan, DIGHSB_TRIG_MUX, DIGHSB_TRIGGER_DIV);
        }
        else
        {
            WriteRegister(slot,DIGHSB_DSP_TRIG_MUX + DSP_ADR_OFFSET(chan), 0x0);
            shadow->SetTrigger(chan, DIGHSB_TRIG_MUX, DIGHSB_TRIGGER_CPU);
        }

       if(triggered)
        {
            WriteRegister(slot, DIGHSB_DSP_START_MUX + DSP_ADR_OFFSET(chan), 0x0002);
            shadow->SetTrigger(chan, DIGHSB_START_MUX, DIGHSB_TRIGGER_SYNC);
        }
        else
        {
            regValue = 0x0000;
            if (pin == DIGHSB_CHAN_DUAL && chan == DIGHSB_CHAN_2)
                regValue = 0x0001;
            WriteRegister(slot, DIGHSB_DSP_START_MUX + DSP_ADR_OFFSET(chan), regValue);
            shadow->SetTrigger(chan, DIGHSB_START_MUX, DIGHSB_TRIGGER_CPU);
        }
        WriteRegister(slot, DIGHSB_MEM_ARM + MEM_ADR_OFFSET(chan), 0); //Write any data to this register to arm
        WaitWithSlotWrite(10, slot);
    }

    return STISTATUS_OK;
}

// pin = dual indicates the dual start
static STISTATUS DigHsbSetTriggerNewFw (UINT slot, UINT pin, BOOL triggered, BOOL singlestep, BOOL syncArmed)
{
    STISTATUS           status = STISTATUS_ERROR;
    STEPREG             syncEnaVal;
    //StiDigHsbBoard     *board;
    StiDigHsbShadow    *shadow;
    UINT                chan;

    if (!ValidDigHsbSlot (slot) ||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_DUAL,"DigHsbSetTriggerNewFw",STR_IDX_PIN))
    {
        FuncErrorMessage ("DigHsbSetTriggerNewFw");
        return status;
    }
    if(pin == DIGHSB_CHAN_DUAL)
        chan = DIGHSB_CHAN_1;
    else
        chan = pin;

    shadow = DigHsbGetShadow(slot);
    //board = DigHsbGetTestHeadBoard(slot);
    for( ; chan <= pin && chan <= DIGHSB_CHAN_2; chan++)
    {
        syncEnaVal = 0x0;
        if(singlestep)
        {
            WriteRegister(slot, DIGHSB_DSPDMA_MODE + DSPDMA_ADR_OFFSET(chan), 0x0001); //single step
            syncEnaVal |= 0x0002; //enable trig
            SYNCBUS_LINE syncLine = shadow->GetSyncCon(chan,DIGHSB_SYNC_SINGLESTEP);
            WriteRegister(slot, DIGHSB_DSPDMA_SYN_SEL_TRIG + DSPDMA_ADR_OFFSET(chan), syncLine);
            shadow->SetTrigger(chan, DIGHSB_TRIG_MUX, DIGHSB_TRIGGER_SYNC);
        }
        else
        {
            WriteRegister(slot, DIGHSB_DSPDMA_MODE + DSPDMA_ADR_OFFSET(chan), 0x0);
            if((shadow->GetClockMode(chan) == TRUE) && (shadow->GetSampleRate(chan) < DIGHSB_MIN_CLOCK_FREQUENCY)) //divider mode
                shadow->SetTrigger(chan, DIGHSB_TRIG_MUX, DIGHSB_TRIGGER_DIV);
            else //normal mode
                shadow->SetTrigger(chan, DIGHSB_TRIG_MUX, DIGHSB_TRIGGER_CPU);
        }
        if(triggered)
        {
            syncEnaVal |= 0x0002;
            shadow->SetTrigger(chan, DIGHSB_START_MUX, DIGHSB_TRIGGER_SYNC);
            if(singlestep)
                syncEnaVal |= 0x0001;
            else
            {
                SYNCBUS_LINE syncLine = shadow->GetSyncCon(chan,DIGHSB_SYNC_START);
                WriteRegister(slot, DIGHSB_DSPDMA_SYN_SEL_TRIG + DSPDMA_ADR_OFFSET(chan), syncLine);
            }
        }
        else
        {
            if (pin == DIGHSB_CHAN_DUAL && chan == DIGHSB_CHAN_1)
                syncEnaVal |= 0x0010;
            shadow->SetTrigger(chan, DIGHSB_START_MUX, DIGHSB_TRIGGER_CPU);
        }

        if(syncArmed)
           syncEnaVal |= 0x0001; //enable sync arm
        DIGHSB_TRIGGER trigger = shadow->GetTrigger(chan, DIGHSB_STOP_MUX);
        if(trigger == DIGHSB_TRIGGER_SYNC)
            syncEnaVal |= 0x0004;
        WriteRegister(slot, DIGHSB_DSPDMA_SYN_ENA + DSPDMA_ADR_OFFSET(chan), syncEnaVal);
        if(!syncArmed)
            WriteRegister(slot, DIGHSB_DSPDMA_CPU_ARM + DSPDMA_ADR_OFFSET(chan), 0x0);
    }

    return STISTATUS_OK;
}

static STISTATUS DigHsbCaptureSetupOldFw (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT utpAverage, USHORT loops )
{

    STISTATUS           status = STISTATUS_ERROR;
    USHORT              regValue;
    StiDigHsbShadow     *shadow;
    double              curSampleFreq;
    //StiDigHsbBoard     *board;
    DIGHSB_RANGE        enumRange;
    float               dacOffsetVal;
    USHORT              divVal = 1;

    if (!ValidDigHsbSlot (slot) ||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_DUAL,"DigHsbCaptureSetupOldFw",STR_IDX_PIN))
    {
        FuncErrorMessage ("DigHsbCaptureSetupOldFw");
        return status;

    }
    if (pin == DIGHSB_CHAN_DUAL)
    {
        status = DigHsbCaptureSetupOldFw (slot, DIGHSB_CHAN_1, startAddress, numPoints, utpAverage, loops);

        if (status == STISTATUS_OK)
            status = DigHsbCaptureSetupOldFw (slot,DIGHSB_CHAN_2 , startAddress, numPoints, utpAverage, loops);
        return status;
    }

    shadow = DigHsbGetShadow(slot);
    //board = DigHsbGetTestHeadBoard(slot);

    curSampleFreq = shadow->GetSampleRate(pin);
    if(shadow->GetClockMode(pin) == FALSE)
    {
        if(!(curSampleFreq >= DIGHSB_MIN_CLOCK_FREQUENCY && curSampleFreq <= DIGHSB_MAX_CLOCK_FREQUENCY))
            if(shadow->GetDecimationRatio(pin) == 0)
            {
                DigHsbDriverError("DigHsbCaptureSetupOldFw", "Frequency %f Not in Range {%f..%f}", curSampleFreq, DIGHSB_MIN_CLOCK_FREQUENCY, DIGHSB_MAX_CLOCK_FREQUENCY);
                return status;
            }
    }
    else
    {
        divVal = shadow->GetDivVal(pin);
        if(divVal == 2)
        {
            //Divider value (k) can't be equal to 2, we use clock divider instead
            DigHsbSetDividerVal(slot, DIGHSB_CHAN_DUAL, 1); //default back to 1
            UINT clkDivider = shadow->GetClkDivider();
            UINT vcoDivider = shadow->GetVcoDivider();
            DigHsbSetClkDividers(slot, vcoDivider, clkDivider * 2);
            //since clock divider is doubled, clock freq is reduced half
            shadow->SetClockFreq (shadow->GetClockFreq()/2);

        }
    }

    enumRange = shadow->GetRange(pin);
    if(enumRange > DIGHSB_RANGE_NONE && enumRange < DIGHSB_RANGE_NO_CHANGE)
    {
        dacOffsetVal = shadow->GetOffsetDac(pin);
        if((dacOffsetVal + RANGE_SCALE_MAP[enumRange]) > RANGE_SCALE_MAP[DIGHSB_RANGE_5V])
        {
            DigHsbDriverError("DigHsbCaptureSetupOldFw", "Sum of Offset and Range CANNOT be Greater Than %f", RANGE_SCALE_MAP[DIGHSB_RANGE_5V]);
            return status;
        }
    }

    //set up the flow of the data
    WriteRegister(slot,DIGHSB_MEM_FLOW + MEM_ADR_OFFSET(pin), DSP_MEM);
    // set address
    regValue = (STEPREG)(startAddress & 0xffff);
    WriteRegister (slot, DIGHSB_MEM_ADDR_L + MEM_ADR_OFFSET(pin), regValue );
    regValue = (STEPREG)((startAddress >> 16) & 0xffff);
    WriteRegister (slot, DIGHSB_MEM_ADDR_H + MEM_ADR_OFFSET(pin), regValue );

    if(loops < 1)
    {
        DigHsbDriverError("DigHsbCaptureSetupOldFw", "Invalid Loop Count - %d", loops);
        return status;
    }
    WriteRegister (slot, DIGHSB_MEM_LOOP + MEM_ADR_OFFSET(pin), loops);

    if(utpAverage < 1)  //test if utpAverage is power of 2
    {
        DigHsbDriverError("DigHsbCaptureSetupOldFw", "Invalid UTP Average - %d", utpAverage);
        return status;
    }

    //program the utp average
    WriteRegister (slot, DIGHSB_DSP_NUM_AVG_H + DSP_ADR_OFFSET(pin), utpAverage);
    shadow->SetUtpAverage(pin,1);
    regValue = (STEPREG)(numPoints & 0xffff);
    WriteRegister (slot, DIGHSB_MEM_LEN_L + MEM_ADR_OFFSET(pin), regValue );
    WriteRegister (slot, DIGHSB_DSP_UTP_LEN_L + DSP_ADR_OFFSET(pin), regValue);
    regValue = (STEPREG)((numPoints >> 16) & 0xffff);
    WriteRegister ( slot, DIGHSB_MEM_LEN_H + MEM_ADR_OFFSET(pin), regValue );
    WriteRegister (slot, DIGHSB_DSP_UTP_LEN_H + DSP_ADR_OFFSET(pin), regValue);

    //Reset FIFO before capturing
    WriteRegister(slot, DIGHSB_DSP_FIFO_RST + DSP_ADR_OFFSET(pin), 0x0000);
    WriteRegister(slot, DIGHSB_MEM_FIFO_RST + MEM_ADR_OFFSET(pin), 0x0000);

    return STISTATUS_OK;

}

static STISTATUS DigHsbCaptureSetupNewFw (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT utpAverage, USHORT loops, BOOL sixteenBits, BOOL dualSync )
{
    STISTATUS           status = STISTATUS_ERROR;
    USHORT              regValue;
    USHORT              val;
    StiDigHsbShadow     *shadow;
    double              curSampleFreq;
    StiDigHsbBoard     *board;
    DIGHSB_RANGE        enumRange;
    float               dacOffsetVal;
    USHORT              multiplier;
    ULONG               roundedNumPoints;

    if (!ValidDigHsbSlot (slot) ||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_DUAL,"DigHsbCaptureSetupNewFw",STR_IDX_PIN))
    {
        FuncErrorMessage ("DigHsbCaptureSetupNewFw");
        return status;

    }

    if (pin == DIGHSB_CHAN_DUAL)
    {
        status = DigHsbCaptureSetupNewFw (slot, DIGHSB_CHAN_1, startAddress, numPoints, utpAverage, loops, sixteenBits, TRUE );

        if (status == STISTATUS_OK)
            status = DigHsbCaptureSetupNewFw (slot, DIGHSB_CHAN_2, startAddress, numPoints, utpAverage, loops, sixteenBits, TRUE );
        return status;
    }

    shadow = DigHsbGetShadow(slot);
    board = DigHsbGetTestHeadBoard(slot);
    ULONG memSize = DIGHSB_MEM_SIZE; //16bit

    if(shadow->GetDDCFlag(pin))
        memSize /= 2;
    if(!sixteenBits)
        memSize /= 2;
    if((startAddress + numPoints) > memSize)
    {
        DigHsbDriverError("DigHsbCaptureSetupNewFw","Invalid Start Address, Length Combination 0x%x %u",startAddress, numPoints);
        return status;
    }
    
    curSampleFreq = shadow->GetSampleRate(pin);
    if(curSampleFreq > DIGHSB_MAX_CLOCK_FREQUENCY)
    {
        DigHsbDriverError("DigHsbCaptureSetupNewFw", "Frequency %f Not in Range {%f..%f}", curSampleFreq, DIGHSB_MIN_CLOCK_FREQ_W_DECI, DIGHSB_MAX_CLOCK_FREQUENCY);
        return status;
    }
    enumRange = shadow->GetRange(pin);
    if(enumRange > DIGHSB_RANGE_NONE && enumRange < DIGHSB_RANGE_NO_CHANGE)
    {
        dacOffsetVal = shadow->GetOffsetDac(pin);
        if((dacOffsetVal + RANGE_SCALE_MAP[enumRange]) > RANGE_SCALE_MAP[DIGHSB_RANGE_5V])
        {
            DigHsbDriverError("DigHsbCaptureSetupNewFw", "Sum of Offset and Range CANNOT be Greater Than %f", RANGE_SCALE_MAP[DIGHSB_RANGE_5V]);
            return status;
        }
    }
    if(startAddress%4)
    {
        DigHsbDriverError("DigHsbCaptureSetupNewFw", "Invalid Waveform Capture Address: 0x%x - Valid Address Must be Modulo of 4",startAddress    );
        return status;
    }
    if(loops < 1)
    {
        DigHsbDriverError("DigHsbCaptureSetupNewFw", "Invalid Loop Count - %d", loops);
        return status;
    }

    USHORT maxUTPAverage;
    if (shadow->GetUTPTestModeFlag(pin))
	maxUTPAverage = 2048;
    else if (shadow->GetDDCFlag(pin))
	maxUTPAverage = 1024;
    else
	maxUTPAverage = 512;

    if(utpAverage < 1 || utpAverage > maxUTPAverage) 
    {
        DigHsbDriverError("DigHsbCaptureSetupNewFw", "Invalid UTP Average - %d", utpAverage);
        return status;
    }
    if((utpAverage > 1) && (numPoints < 8 || numPoints > 512*1024))
    {
        DigHsbDriverError("DigHsbCaptureSetupNewFw", "Invalid Number of Samples %d - Valid Number of Samples [8-512K] is Required to Use UTP Average", utpAverage);
        return status;
    }
    if((utpAverage > 1) && (sixteenBits == TRUE))
    {
        DigHsbDriverError("DigHsbCaptureSetupNewFw", "32Bit is Required to Use with UTP Average");
        return status;
    }
    if(shadow->GetDDCFlag(pin))
    {
        if(shadow->GetClockMode(pin) == TRUE)
        {
            DigHsbDriverError("DigHsbCaptureSetupNewFw", "Point Clock Divider Needs to be Disabled When Using Digital Down Converter");
            return status;
        }
        if(curSampleFreq >= DIGHSB_MIN_CLOCK_FREQUENCY)
        {
            DigHsbDriverError("DigHsbCaptureSetupNewFw", "Cannot Use Digital Down Converter with Frequency Greater than %f",DIGHSB_MIN_CLOCK_FREQUENCY);
            return status;
        }
    }
    //reset DSPDMA and MEMDMA
    WriteRegister(slot, DIGHSB_MEMDMA_RST + MEMDMA_ADR_OFFSET(pin), 0x0);
    WriteRegister(slot, DIGHSB_DSPDMA_RST + DSPDMA_ADR_OFFSET(pin), 0x0);
    //set up the flow of the data
    WriteRegister(slot, DIGHSB_MEMDMA_SRC + MEMDMA_ADR_OFFSET(pin), DSP_MEM);
    // set address    
    regValue = (STEPREG)((startAddress/4) & 0xffff);
    WriteRegister (slot, DIGHSB_MEMDMA_ADDR_L + MEMDMA_ADR_OFFSET(pin), regValue );
    regValue = (STEPREG)(((startAddress/4) >> 16) & 0xffff);
    WriteRegister ( slot, DIGHSB_MEMDMA_ADDR_H + MEMDMA_ADR_OFFSET(pin), regValue );

    WriteRegister (slot, DIGHSB_DSPDMA_LOOP_LEN + DSPDMA_ADR_OFFSET(pin), loops - 1);
    //program the utp average
    WriteRegister (slot,DIGHSB_DSPDAT_NUM_AVG + DSPDMA_ADR_OFFSET(pin), utpAverage - 1);
    shadow->SetUtpAverage(pin,1);
    regValue = 0;
    multiplier = 1;
    if(!sixteenBits)
    {
        regValue = 0x1;
        multiplier *= 2;
    }
    if(shadow->GetDDCFlag(pin))
    {
 	// SPR 127563 - add dual sync bits to improve channel synchronization
 	//
 	// B15 : mask bit for dual mode (fpga rev 56 - previously reserved)
 	// B14 : dual mode complex = 1 / real = 0 (fpga rev 56 - previously reserved)
 	// B7 : use DC from register for utp averaging
 	// B6 : utp averaging mode
 	// B5 : use REGTST as adc input (DC value)
 	// B4:2: decimate stage 0 to 5 (0 invalid for complex data)
 	// B1 : channel mode complex = 1 / real = 0
 	// B0 : 16 bit data = 0 / 24 bit data = 1
 	//
 	// NOTES : writing 0 to B1 removes dual complex sync mode;
 	// need to write dual mode real sync to reset before setting dual mode complex sync
 	//
 	// not really necessary to check for fpga rev - bits were formerly unused and reserved
 	//

 	if ( dualSync == TRUE )
 	{
 	regValue |= 0xC000;
 	}
 	
 	// maintain this next bit at 1 even if in dual mode complex to avoid dual mode sync being canceled
 	// needed even if not in dual mode but in complex
 	//

		//	if ( ( dualSync == TRUE ) && ( GetFpgaRev( slot ) >= 56 ) )

		//  SPR 127563 - add dual sync bits to improve channel synchronization
		//
		//		B15 :	mask bit for dual mode						(fpga rev 56 - previously reserved)
		//		B14 :	dual mode complex = 1 / real = 0			(fpga rev 56 - previously reserved)
		//		B7  :	use DC from register for utp averaging
		//		B6  :	utp averaging mode
		//		B5  :	use REGTST as adc input (DC value)
		//		B4:2:	decimate stage 0 to 5 (0 invalid for complex data)
		//		B1  :	channel	mode complex = 1 / real = 0
		//		B0  :	16 bit data = 0 / 24 bit data = 1
		//
		//		NOTES : writing 0 to B1 removes dual complex sync mode;
		//				need to write dual mode real sync to reset before setting dual mode complex sync
		//
		//	not really necessary to check for fpga rev - bits were formerly unused and reserved
		//
		if ( dualSync == TRUE )
		{
			regValue |= 0xC000;
		}

		//	maintain this next bit at 1 even if in dual mode complex to avoid dual mode sync being canceled
		//	needed even if not in dual mode but in complex
		//
        regValue |= 0x2;
        multiplier *=2;
    }
    if(utpAverage > 1)
        regValue |= 1 << 6;
  
    regValue |= (board->GetShadowedRegister(DIGHSB_DSPDAT_MODE + DSPDAT_ADR_OFFSET(pin))) & 0x3FBC; //take out format mode including dual format mode and utp mode

    // need to set dual real ahead of dual complex in dual complex mode so as to perform a reset
    //
    if ( regValue & 0x4000 )
    {
 	WriteRegister(slot, DIGHSB_DSPDAT_MODE + DSPDAT_ADR_OFFSET(pin), regValue & ~0x4000 );
    }
    WriteRegister(slot, DIGHSB_DSPDAT_MODE + DSPDAT_ADR_OFFSET(pin), regValue);

    roundedNumPoints = numPoints * loops * multiplier;
    if(val = (roundedNumPoints%4))
        roundedNumPoints += 4 - val;
    roundedNumPoints = roundedNumPoints/4 - 1;
    regValue = (STEPREG)(roundedNumPoints & 0xffff);
    WriteRegister (slot,DIGHSB_MEMDMA_LEN_L + MEMDMA_ADR_OFFSET(pin), regValue );
    regValue = (STEPREG)((roundedNumPoints >> 16) & 0xffff);
    WriteRegister ( slot, DIGHSB_MEMDMA_LEN_H + MEMDMA_ADR_OFFSET(pin), regValue );

    regValue = (STEPREG)((numPoints-1) & 0xffff);
    WriteRegister (slot,DIGHSB_DSPDMA_SMP_LEN_L + DSPDMA_ADR_OFFSET(pin), regValue );
    WriteRegister (slot, DIGHSB_DSPDAT_UTP_LEN_L + DSPDMA_ADR_OFFSET(pin), regValue);
    regValue = (STEPREG)(((numPoints-1) >> 16) & 0xffff);
    WriteRegister (slot,DIGHSB_DSPDMA_SMP_LEN_H + DSPDMA_ADR_OFFSET(pin), regValue );
    WriteRegister (slot, DIGHSB_DSPDAT_UTP_LEN_H + DSPDMA_ADR_OFFSET(pin), regValue);
    shadow->SetSelectedSixteenBits(pin, sixteenBits);
    USHORT idelay = 0;
    if(utpAverage > 1)
    {
        //Reset point clock divider
        WriteRegister(slot, DIGHSB_DSPDMA_PCD_VAL + DSPDMA_ADR_OFFSET(pin), 0);
        if(shadow->GetClockFreq() <= 65e6)
            idelay = 0x19;
      
    }
    else
    {
        //Restore PCD - it's safe to get the value from UTP_PCD to restore for PCD even if
        //UTP is never used, this is because everytime, PCD is programmed, UTP_PCD is also programmed
        regValue = board->GetShadowedRegister(DIGHSB_DSPDAT_UTP_PCD + DSPDMA_ADR_OFFSET(pin));
        WriteRegister(slot, DIGHSB_DSPDMA_PCD_VAL + DSPDMA_ADR_OFFSET(pin), regValue);
    }
    
    WriteRegister (slot, DIGHSB_DCM_IDELAY, idelay);
    WriteRegister(slot, DIGHSB_MEMDMA_WR + MEMDMA_ADR_OFFSET(pin), 0x0000);
    shadow->SetLoopCount(pin, loops); 
    shadow->SetLoopCount(pin, startAddress); 
   return STISTATUS_OK;

}
STISTATUS DigHsbCaptureSetup(UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT utpAverage, USHORT loops, BOOL sixteenBits, BOOL dualSync)
{
    STISTATUS status = STISTATUS_ERROR;

    if(DigHsbGetVerNum(slot) > 2)
        status = DigHsbCaptureSetupNewFw (slot, pin, startAddress, numPoints, utpAverage, loops, sixteenBits, dualSync );
    else
        status = DigHsbCaptureSetupOldFw (slot, pin, startAddress, numPoints, utpAverage, loops);

    return status;
}

// pin = dual indicates the dual start
STISTATUS DigHsbSetTrigger(UINT slot, UINT pin, BOOL triggered, BOOL singlestep, BOOL syncArmed)
{
    STISTATUS status = STISTATUS_ERROR;
    if(DigHsbGetVerNum(slot) > 2)
        status = DigHsbSetTriggerNewFw (slot, pin, triggered, singlestep, syncArmed);
    else
        status = DigHsbSetTriggerOldFw (slot, pin, triggered, singlestep);

    return status;
}


STISTATUS DigHsbStart (UINT slot, UINT pin, const char *waveName, BOOL triggered, BOOL singlestep, USHORT utpAverage, BOOL dualSync )
{

    STISTATUS status    = STISTATUS_ERROR;
    StiDigHsbShadow     *shadow;
    DIGHSB_WAVEFORM     wave;
    StiDigHsbBoard     *board;
    UINT                chan;

    if (!ValidDigHsbSlot (slot) ||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_DUAL,"DigHsbStart",STR_IDX_PIN))
    {
        FuncErrorMessage ("DigHsbStart");
        return status;
    }

    shadow = DigHsbGetShadow(slot);
    board = DigHsbGetTestHeadBoard(slot);

    if(pin == DIGHSB_CHAN_DUAL)
    {
        chan = DIGHSB_CHAN_1;
		dualSync = TRUE;			//	second chance to get it right
    }
    else
        chan = pin;

    for( ; chan <= pin && chan <= DIGHSB_CHAN_2; chan++)
    {
        if(!(board->GetWaveform(chan, waveName, wave)))
        {
            DigHsbDriverError("DigHsbStart", "Waveform %s has not been defined", waveName);
            return status;
        }
        if(utpAverage > 1)
            wave.sixteenBits = FALSE;
        status = DigHsbCaptureSetup(slot, chan, wave.address, wave.numPoints, utpAverage, wave.loops, wave.sixteenBits, dualSync );
        if(status != STISTATUS_OK)
            return status;
        board->AddWaveform(chan, waveName, wave.address, wave.numPoints, wave.loops, utpAverage, shadow->GetDDCFlag(chan),wave.sixteenBits);
    }

    status = DigHsbSetTrigger(slot, pin, triggered, singlestep, FALSE);
    WaitWithSlotWrite(10, slot);
    if(status == STISTATUS_OK)
    {
        if(!triggered)
        {
            if(DigHsbGetVerNum(slot) <= 2)
            {
                if (pin == DIGHSB_CHAN_DUAL)
                    pin = DIGHSB_CHAN_1;
                WriteRegister(slot,DIGHSB_DSP_START + DSP_ADR_OFFSET(pin), 0);
            }
            else if(!singlestep)
            {
                if (pin == DIGHSB_CHAN_DUAL)
                    pin = DIGHSB_CHAN_2;
                WriteRegister(slot,DIGHSB_DSPDMA_CPU_TRIG + DSPDMA_ADR_OFFSET(pin), 0);
            }
        }
    }
    return status;
}


STISTATUS DigHsbDualStart (UINT slot, UINT pin, const char *waveName1, USHORT utpAverage1, const char *waveName2, USHORT utpAverage2, BOOL triggered, BOOL singlestep, BOOL dualSync )
{

    STISTATUS status    = STISTATUS_ERROR;
    StiDigHsbShadow     *shadow;
    DIGHSB_WAVEFORM     wave;
    StiDigHsbBoard     *board;
    UINT                chan;

    if (!ValidDigHsbSlot (slot) ||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_DUAL,"DigHsbStart",STR_IDX_PIN))
    {
        FuncErrorMessage ("DigHsbStart");
        return status;
    }

    shadow = DigHsbGetShadow(slot);
    board = DigHsbGetTestHeadBoard(slot);

    if(pin == DIGHSB_CHAN_DUAL)
    {
        chan = DIGHSB_CHAN_1;
		dualSync = TRUE;			//	second chance to get it right
    }
    else
        chan = pin;

    for( ; chan <= pin && chan <= DIGHSB_CHAN_2; chan++)
    {
        if ( chan == DIGHSB_CHAN_2 )
	{
	    if(!(board->GetWaveform(chan, waveName2, wave)))
	    {
	        DigHsbDriverError("DigHsbStart", "Waveform %s has not been defined", waveName2);
		return status;
	    }
	    if(utpAverage2 > 1) 
	        wave.sixteenBits = FALSE;

	    status = DigHsbCaptureSetup(slot, chan, wave.address, wave.numPoints, utpAverage2, wave.loops, wave.sixteenBits, dualSync );
	    if(status != STISTATUS_OK)
	      return status;
	    board->AddWaveform(chan, waveName2, wave.address, wave.numPoints, wave.loops, utpAverage2, shadow->GetDDCFlag(chan),wave.sixteenBits);
	}
	else
	{
	    if(!(board->GetWaveform(chan, waveName1, wave)))
	    {
	        DigHsbDriverError("DigHsbStart", "Waveform %s has not been defined", waveName1);
		return status;
	    }
	    if(utpAverage1 > 1)
	        wave.sixteenBits = FALSE;

	    status = DigHsbCaptureSetup(slot, chan, wave.address, wave.numPoints, utpAverage1, wave.loops, wave.sixteenBits, dualSync );
	    if(status != STISTATUS_OK)
	      return status;
	    board->AddWaveform(chan, waveName1, wave.address, wave.numPoints, wave.loops, utpAverage1, shadow->GetDDCFlag(chan),wave.sixteenBits);
	}

    }

    status = DigHsbSetTrigger(slot, pin, triggered, singlestep, FALSE);
    WaitWithSlotWrite(10, slot);
    if(status == STISTATUS_OK)
    {
        if(!triggered)
        {
            if(DigHsbGetVerNum(slot) <= 2)
            {
                if (pin == DIGHSB_CHAN_DUAL)
                    pin = DIGHSB_CHAN_1;
                WriteRegister(slot,DIGHSB_DSP_START + DSP_ADR_OFFSET(pin), 0);
            }
            else if(!singlestep)
            {
                if (pin == DIGHSB_CHAN_DUAL)
                    pin = DIGHSB_CHAN_2;
                WriteRegister(slot,DIGHSB_DSPDMA_CPU_TRIG + DSPDMA_ADR_OFFSET(pin), 0);
            }
        }
    }
    return status;
}



STISTATUS DigHsbStartByAddress (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT utpAverage, USHORT loops, BOOL triggered, BOOL singlestep, BOOL sixteenBits)
{
    STISTATUS           status = STISTATUS_ERROR;

    if (!ValidDigHsbSlot (slot) ||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_DUAL,"DigHsbStartByAddress",STR_IDX_PIN))
    {
        FuncErrorMessage ("DigHsbStartByAddress");
        return status;
    }

    BOOL dualSync = FALSE;
    if(pin == DIGHSB_CHAN_DUAL)
    {
 	dualSync = TRUE;
    }

    status = DigHsbCaptureSetup(slot, pin, startAddress, numPoints, utpAverage, loops, sixteenBits, dualSync );

    if(status == STISTATUS_OK)
    {
        status = DigHsbSetTrigger(slot, pin, triggered, singlestep, FALSE);
        WaitWithSlotWrite(10, slot);
    }
    if(status == STISTATUS_OK)
    {
        if(!triggered)
        {
            if(DigHsbGetVerNum(slot) <= 2)
            {
                if (pin == DIGHSB_CHAN_DUAL)
                    pin = DIGHSB_CHAN_1;
                WriteRegister(slot,DIGHSB_DSP_START + DSP_ADR_OFFSET(pin), 0);
            }
            else if(!singlestep)
            {
                if (pin == DIGHSB_CHAN_DUAL)
                    pin = DIGHSB_CHAN_2;
                WriteRegister(slot,DIGHSB_DSPDMA_CPU_TRIG + DSPDMA_ADR_OFFSET(pin), 0);
            }
        }
    }

    return status;
}

STISTATUS DigHsbCpuTrigger(UINT slot, UINT pin)
{
    STISTATUS       status = STISTATUS_ERROR;
    if (ValidDigHsbSlot (slot) &&
        DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_DUAL,"DigHsbCpuTrigger",STR_IDX_PIN))
    {  
        if(DigHsbGetVerNum(slot) <= 2)
        {
            if (pin == DIGHSB_CHAN_DUAL)
                pin = DIGHSB_CHAN_1;
            WriteRegister(slot,DIGHSB_DSP_START + DSP_ADR_OFFSET(pin), 0);
        }
        else 
        {
            if (pin == DIGHSB_CHAN_DUAL)
                pin = DIGHSB_CHAN_2;
            WriteRegister(slot,DIGHSB_DSPDMA_CPU_TRIG + DSPDMA_ADR_OFFSET(pin), 0);
        }
        status = STISTATUS_OK;
    }
    else
    {
        FuncErrorMessage ("DigHsbCpuTrigger"); 
    }

    return status;
}

STISTATUS DigHsbStop(UINT slot, UINT pin, BOOL triggered)
{
    STISTATUS       status = STISTATUS_ERROR;
    StiDigHsbShadow *shadow;

    if (!ValidDigHsbSlot(slot) ||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_DUAL,"DigHsbStop",STR_IDX_PIN))
    {
        FuncErrorMessage("DigHsbStop");
        return status;
    }

    if (pin == DIGHSB_CHAN_DUAL)
    {
        status = DigHsbStop (slot, DIGHSB_CHAN_1,triggered);
        if (status == STISTATUS_OK)
            status = DigHsbStop (slot, DIGHSB_CHAN_2,triggered);
        return status;
    }

    shadow = DigHsbGetShadow(slot);

    shadow = DigHsbGetShadow(slot);
    if(triggered)
    {
        if(DigHsbGetVerNum(slot) > 2)
            WriteRegister(slot, DIGHSB_DSPDMA_SYN_ENA + DSPDMA_ADR_OFFSET(pin), 0x0004);
        else
            WriteRegister(slot, DIGHSB_DSP_STOP_MUX + DSP_ADR_OFFSET(pin),0x0002);

        shadow->SetTrigger(pin, DIGHSB_STOP_MUX, DIGHSB_TRIGGER_SYNC);
    }
    else
    {
        if(DigHsbGetVerNum(slot) > 2)
            WriteRegister(slot, DIGHSB_DSPDMA_CPU_STOP + DSPDMA_ADR_OFFSET(pin), 0x0000);
        else
        {
            WriteRegister(slot, DIGHSB_DSP_STOP_MUX + DSP_ADR_OFFSET(pin), 0x0000);
            WriteRegister (slot, DIGHSB_DSP_STOP + DSP_ADR_OFFSET(pin), 0);
        }
        shadow->SetTrigger(pin, DIGHSB_STOP_MUX, DIGHSB_TRIGGER_CPU);
    }
    status = STISTATUS_OK;

    return status;

}

// Wait until Idle is set or time out is reached
STISTATUS DigHsbWait(UINT slot, UINT pin, float timeOut)
{
    STISTATUS           status = STISTATUS_OK;
    STEPREG             regValue = 0;
    STEPREG             dspDmaStat = 0x0000;
    BOOL                done = FALSE;
    StiDigHsbBoard      *board;
    float               timeLapsed = 0.0;
    UINT                cnt = 0;

    if (!ValidDigHsbSlot (slot) ||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_DUAL,"DigHsbWait",STR_IDX_PIN))
    {
        FuncErrorMessage ("DigHsbWait");
        return status;
    }

    if (pin == DIGHSB_CHAN_DUAL)
    {
        status = DigHsbWait (slot, DIGHSB_CHAN_1, timeOut);

        if (status == STISTATUS_OK)

            status = DigHsbWait (slot, DIGHSB_CHAN_2, timeOut);

        return status;
    }

    if(OemTesterPresent ())
    {
        while(!done && (timeLapsed < timeOut))
        {
	    ReadRegister (slot,GETREG(slot,DIGHSB_MEM_STATUS,DIGHSB_MEMDMA_STAT)+OFFSET(slot,MEM_ADR_OFFSET(pin),MEMDMA_ADR_OFFSET(pin)), &regValue);
            if(DigHsbGetVerNum(slot) > 2)
            {
	        ReadRegister(slot, DIGHSB_DSPDMA_STAT + DSPDMA_ADR_OFFSET(pin), &dspDmaStat);
                if ( (regValue == 0x8000) && (dspDmaStat & 0x0001) )
                    done = TRUE;
            }
            else
            {
                if(!(regValue & 0x70))
                    done = TRUE;
            }
            if(!done)
            {
                cnt++;
                timeLapsed = cnt * 100e-6;
                WaitWithSlotWrite(100, slot);//  wait 100us   

            }
        }
    }
    else
        done = TRUE; //simulator
    board = DigHsbGetTestHeadBoard (slot);
    if(!done) // digitizer timed out
    {
        status = STISTATUS_WARNING;
        board->SetTimeOutFlag(pin,TRUE);
    }
    else
    {
        status = STISTATUS_OK;
        board->SetTimeOutFlag(pin,FALSE);
    }

    // check overrange (status reg already available)
    board->SetOverRangeFlag(pin,FALSE);
    regValue = 0;
    ReadRegister (slot,GETREG(slot,DIGHSB_DSP_ADC_OVERRANGE,DIGHSB_DSPDAT_STAT)+OFFSET(slot,MEM_ADR_OFFSET(pin),DSPDMA_ADR_OFFSET(pin)), &regValue );
    //
    if (regValue)
    {
        if (FALSE==board->OverRangeWarnDisabled(pin))
        {
          // set the error code, but we still want data
          board->SetOverRangeFlag(pin,TRUE);
        }
    }

    return status;
}

inline static float ScaleMeasuredVal(UINT slot, double measGain, double measOffset, UINT adcMeasCode)
{
    UINT signBit = 0x2000;
    signBit = 0x80000000;
    measGain /= (double)0xFFFF;
    float measVal = (measGain * (adcMeasCode ^ signBit));
          measVal += measOffset ;

    return measVal;
}

inline static double NormalizeADCPoint (UINT slot, UINT adcMeasCode)
{   // Scale ADC value to +1 to -1
    double normal;
    if ( adcMeasCode <= 0x7FFFFFFF)
        normal = ((double)adcMeasCode)/((double)0x80000000);
    else
    {
        adcMeasCode = (~adcMeasCode & 0x7FFFFFFF)+1;
        normal = -((double)adcMeasCode)/((double)0x80000000);
    }
    
    return normal;
}


STISTATUS DigHsbReadLoopCount (UINT slot, UINT pin, USHORT *loopCount)
{
    
    STISTATUS status   = STISTATUS_OK;
    USHORT    loopLen  = 0;
    USHORT    loopLeft = 0;

    if (!ValidDigHsbSlot(slot) || loopCount == NULL)
    {
        FuncErrorMessage ("DigHsbReadLoopCount");
        return STISTATUS_ERROR;
    }

    if(DigHsbGetVerNum(slot) > 2)
    {
        if (pin == DIGHSB_CHAN_DUAL)
        {
            status = DigHsbReadLoopCount (slot, DIGHSB_CHAN_1, loopCount);
            if (status == STISTATUS_OK)
                status = DigHsbReadLoopCount (slot, DIGHSB_CHAN_1, loopCount);      
            return status;
        }    
    
        ReadRegister(slot, DIGHSB_DSPDMA_LOOP_LEN + DSPDMA_ADR_OFFSET(pin), &loopLen);
        ReadRegister(slot, DIGHSB_DSPDMA_LOOP_CNT + DSPDMA_ADR_OFFSET(pin), &loopLeft);
    
        *loopCount = (loopLen + 1) - loopLeft; //loop len was programmed len -1 
    }
    return status;
}

// Predeclare
template <class T>
STISTATUS ReadByAddressTemplate (UINT slot, UINT pin, ULONG  startAddress, ULONG  numPoints, T *waveChan1, T *waveChan2, BOOL complex, BOOL sixteenBits,USHORT utpAverage);

// Read out an acquired waveform
template <typename T>
STISTATUS ReadWaveformTemplate (UINT   slot,UINT   pin, const char *waveName, T *waveChan1, T *waveChan2, ULONG pointCount, ULONG offset, BOOL sixteenBits)
{
    STISTATUS               status = STISTATUS_ERROR;
    StiDigHsbBoard          *board;
    DIGHSB_WAVEFORM         wave;
    ULONG                   numPoints;
    ULONG                   availablePoints;
    ULONG		    startAddress;

    if (!ValidDigHsbSlot(slot) ||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_DUAL,"DigHsbReadWaveform",STR_IDX_PIN) ||
        !ValidDestinations(waveChan1, waveChan2, "DigHsbReadWaveform"))
    {
        FuncErrorMessage ("DigHsbReadWaveform");
        return status;
    }

    if (pin == DIGHSB_CHAN_DUAL)
    {
        if (waveChan1 != NULL)
            status = ReadWaveformTemplate(slot,DIGHSB_CHAN_1,waveName,waveChan1,(T *)(NULL), pointCount, offset, sixteenBits);
        if (status == STISTATUS_OK && waveChan2 != NULL)
            status = ReadWaveformTemplate(slot,DIGHSB_CHAN_2,waveName,(T *)NULL,waveChan2, pointCount, offset,sixteenBits);
        return status;
    }
    board = DigHsbGetTestHeadBoard(slot);
    if(!(board->GetWaveform(pin, waveName, wave)))
    {
        DigHsbDriverError("DigHsbReadWaveform", "Waveform %s has not been defined", waveName);
        return status;
    }
    numPoints       = wave.numPoints * wave.loops;

    if (wave.complex)
        numPoints *= 2;

    availablePoints = numPoints - offset;

    if(DigHsbGetVerNum(slot) > 2)
    {
        sixteenBits = wave.sixteenBits;
        if(!sixteenBits)
            offset *= 2;
    }
    startAddress = wave.address + offset;
    
    if (pointCount == 0)
        numPoints = availablePoints;
    else
        numPoints = pointCount;

    if (numPoints > availablePoints)
    {
        numPoints = availablePoints;
        DigHsbDriverError("DigHsbReadWaveform","Requested number of points %d > Points available %d, Slot %d Ch %d",pointCount,availablePoints,slot,pin);
    }

    return ReadByAddressTemplate(slot, pin, startAddress, numPoints,waveChan1, waveChan2, wave.complex, sixteenBits,wave.utpAverage);
}

STISTATUS DigHsbReadWaveform       (UINT   slot,UINT   pin, const char *waveName, float  *waveChan1, float  *waveChan2, ULONG pointCount, ULONG offset, BOOL sixteenBits)
{
    return ReadWaveformTemplate (slot, pin, waveName, waveChan1, waveChan2, pointCount, offset, sixteenBits);
}

STISTATUS DigHsbReadWaveformDouble (UINT   slot,UINT   pin, const char *waveName, double *waveChan1, double *waveChan2, ULONG pointCount, ULONG offset, BOOL sixteenBits)
{
    return ReadWaveformTemplate (slot, pin, waveName, waveChan1, waveChan2, pointCount, offset, sixteenBits);
}


template <class T>
STISTATUS ReadUncalDataTemplate (UINT slot, UINT pin, ULONG  startAddress, ULONG  numPoints, T *waveChan1, T *waveChan2, BOOL complex, BOOL sixteenBits,USHORT utpAverage)
{
    StiDigHsbBoard          *board;
    DIGHSB_CAL_TYPE         calType;
    STISTATUS               status = STISTATUS_ERROR;

    if (!ValidDigHsbSlot(slot) ||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_DUAL,"DigHsbReadUncalData",STR_IDX_PIN))
         {
             FuncErrorMessage ("DigHsbReadUncalData");
             return status;
         }
    if (pin == DIGHSB_CHAN_DUAL)
    {
        if (waveChan1 != NULL)
            status = ReadUncalDataTemplate(slot,DIGHSB_CHAN_1,startAddress,numPoints,waveChan1,(T *)NULL,complex, sixteenBits, utpAverage);
        if (status == STISTATUS_OK && waveChan2 != NULL)
            status = ReadUncalDataTemplate(slot,DIGHSB_CHAN_2,startAddress,numPoints,(T *)NULL,waveChan2,complex, sixteenBits, utpAverage);
        return status;
    }

    board = DigHsbGetTestHeadBoard(slot);
    calType = board->GetCalType(pin);
    board->SetCalType(pin,DIGHSB_NO_CAL);
    status = ReadByAddressTemplate (slot, pin, startAddress, numPoints, waveChan1, waveChan2, complex, sixteenBits, utpAverage);
    board->SetCalType(pin,calType);
    return status;
}

STISTATUS DigHsbReadUncalData       (UINT slot, UINT pin, ULONG  startAddress, ULONG  numPoints, float *waveChan1, float *waveChan2, BOOL complex, BOOL sixteenBits,USHORT utpAverage)
{
    return ReadUncalDataTemplate(slot, pin, startAddress, numPoints, waveChan1, waveChan2, complex, sixteenBits, utpAverage);
}



static STISTATUS  DigHsbReadUnswappedBinary32BitDataByAddress(UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, ULONG *waveArray, BOOL complex);

template <class T>
STISTATUS ReadByAddressTemplate (UINT slot, UINT pin, ULONG  startAddress, ULONG  numPoints, T *waveChan1, T *waveChan2, BOOL complex, BOOL sixteenBits,USHORT utpAverage)
{
    STISTATUS               status = STISTATUS_ERROR;
    DIGHSB_MEASURE_TYPE     measType;
    DIGHSB_RANGE            range;
    DIGHSB_FILTER           filter;
    DIGHSB_CONN_TYPE        connect;
    DIGHSB_CALBUS_CONN_TYPE calConnect;
    CCV_STATE               calState;
    StiDigHsbBoard          *board;
    StiDigHsbCalibration    *calibration;
    StiDigHsbShadow         *shadow;
    CComplex                 dftResult;
    USHORT                  *digitalDataArray,*readPtr;
    float                   *chanDataFloat,*freqData,fftScaleFactor;
    T                       *chanData, *pWaveChan = NULL;
    ULONG                   i;
    UINT                    bin;
    BOOL                    validCalPath = TRUE;
    DIGHSB_CAL_TYPE         calType;
    UINT                    k;
    UINT                    val;
    ULONG                   adrOff = 0;
    ULONG                   pointsOff = 0;
    ULONG                   totalReadPoints;

    if (!ValidDigHsbSlot(slot) ||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_DUAL,"DigHsbReadByAddress",STR_IDX_PIN) ||
        !ValidDestinations(waveChan1, waveChan2, "DigHsbReadByAddress"))
    {
        FuncErrorMessage ("DigHsbReadByAddress");
        return status;
    }

    if (pin == DIGHSB_CHAN_DUAL)
    {
        if (waveChan1 != NULL)
            status = ReadByAddressTemplate(slot,DIGHSB_CHAN_1,startAddress,numPoints, waveChan1,(T*)NULL, complex, sixteenBits, utpAverage);

        if (status == STISTATUS_OK && waveChan2 != NULL)
            status = ReadByAddressTemplate(slot,DIGHSB_CHAN_2,startAddress,numPoints, (T*)NULL,waveChan2, complex, sixteenBits, utpAverage);

        return status;
    }

    // single channel at this point, associate pin with waveChan(n)
    if (pin == DIGHSB_CHAN_1)
    {
        if (waveChan1 != NULL)
            pWaveChan = waveChan1;
        else
        {
            TraceDriver("Invalid Array Reference for Pin in DigHsbReadWaveform()");
            return STISTATUS_ERROR;
        }
    }
    else if (pin == DIGHSB_CHAN_2)
    {
        // allow Rfd pass (..., NULL, waveChan2) or (....,waveChan1, waveChan2)
        if (waveChan2 != NULL)
        {
            // allow Rfd pass (..., NULL, waveChan2)
            pWaveChan = waveChan2;
        }
        else
        {
            // waveChan1 determined to be valid at this point by ValidDestinations()
            pWaveChan = waveChan1;
        }
    }

    board = DigHsbGetTestHeadBoard(slot);
    // determine requested measurement type
    measType = DigHsbGetMeasureType(slot,pin);

    k = 2;
    if(sixteenBits)
        k = 1;

    if(DigHsbGetVerNum(slot) > 2)
    {
        adrOff = startAddress%4;
        if(pointsOff = (numPoints * k + adrOff)%4)
            pointsOff = 4 - pointsOff;
    }
    totalReadPoints = k * numPoints + adrOff + pointsOff;
    digitalDataArray = new unsigned short[totalReadPoints];
    chanData         = new T[numPoints];
    
    startAddress -= adrOff;

    // read digital data from memory
    if(sixteenBits)
        status = DigHsbReadBinary16BitDataByAddress (slot, pin, startAddress, totalReadPoints, digitalDataArray, complex);
    else
        status = DigHsbReadUnswappedBinary32BitDataByAddress (slot, pin, startAddress, totalReadPoints/2, (ULONG *)digitalDataArray, complex);
    if (status == STISTATUS_WARNING) //busy
    {
        // zero out the array
        memset(pWaveChan, 0, sizeof(T) * numPoints);
        delete [] digitalDataArray;
        delete [] chanData;
        return STISTATUS_OK;
    }

    board = DigHsbGetTestHeadBoard(slot);
    calType = board->GetCalType(pin);
    shadow = DigHsbGetShadow(slot);
    connect = shadow->GetConnection(pin);

    readPtr = digitalDataArray + adrOff;

    if((calType == DIGHSB_NO_CAL) || (connect == DIGHSB_CONN_COAX_SYS) ||
       (connect == DIGHSB_CONN_COAX_USER) || (connect == DIGHSB_CONN_COAX_CAL))
    {
        for (i=0; i < numPoints; i++)
	{
            if(sixteenBits)
                val = readPtr[i] << 16;
            else
                val = ((readPtr[2*i]<<16) & 0xFFFF0000) |  (readPtr[2*i + 1]);
            chanData[i]  = (T) (NormalizeADCPoint (slot, val));
            pWaveChan[i] = utpAverage > 1 ? chanData[i]*512/utpAverage : chanData[i];
            if(shadow->GetDDCFlag(pin))
                pWaveChan[i] *= 2;
	}
    }
    else if (connect == DIGHSB_CONN_DUT_A_AC_COUPLED || connect == DIGHSB_CONN_DUT_B_AC_COUPLED || connect == DIGHSB_CONN_ABUS_AC_COUPLED)
    {
        for (i=0; i < numPoints; i++)
	{
            if(sixteenBits)
                val = readPtr[i] << 16;
            else
                val = ((readPtr[2*i]<<16) & 0xFFFF0000) |  (readPtr[2*i + 1]);
            chanData[i]  = (T) (NormalizeADCPoint (slot, val));
            if(utpAverage > 1)
                chanData[i] *= 512/utpAverage;
            range   = shadow->GetRange(pin);
            switch (range)
            {
                case DIGHSB_RANGE_1_25V:
                    pWaveChan[i] = chanData[i];
                    break;
                case DIGHSB_RANGE_1_75V:
                    pWaveChan[i] = chanData[i] * (1.75/1.25);
                    break;
                case DIGHSB_RANGE_2_5V:
                    pWaveChan[i] = chanData[i] * (2.5/1.25);
                    break;
                case DIGHSB_RANGE_3_5V:
                    pWaveChan[i] = chanData[i] * (3.5/1.25);
                    break;
                case DIGHSB_RANGE_5V:
                    pWaveChan[i] = chanData[i] * (5.0/1.25);
                    break;
                default:
                    {
                        DigHsbDriverError("DigHsbReadByAddress()","Invalid Range Setting for AC Coupled Path - Valid Range{1.25V..5.0V}");

                        delete [] chanData;
			return STISTATUS_ERROR;
                    }
            }
            if(shadow->GetDDCFlag(pin))
                pWaveChan[i] *= 2;
	}
    }

    else
    {
        filter  = shadow->GetFilter(pin);
        range   = shadow->GetRange(pin);

        switch(connect)
        {
            case DIGHSB_CONN_DUT_SE_P_A:
            case DIGHSB_CONN_DUT_SE_P_B:
            case DIGHSB_CONN_ABUS_SE_P:
            case DIGHSB_CONN_CALBUS_SE_P:
            case DIGHSB_CONN_ABUS_SE_P_KELVIN:
            case DIGHSB_CONN_DUT_SE_P_A_ABUS_1:
            case DIGHSB_CONN_DUT_SE_P_B_ABUS_1:
            case DIGHSB_CONN_DUT_SE_P_A_ABUS_1_KELVIN:
            case DIGHSB_CONN_DUT_SE_P_B_ABUS_1_KELVIN:

                calConnect = DIGHSB_CALBUS_SE_P;
                break;
            case DIGHSB_CONN_DUT_SE_N_A:
            case DIGHSB_CONN_DUT_SE_N_B:
            case DIGHSB_CONN_ABUS_SE_N:
            case DIGHSB_CONN_CALBUS_SE_N:
            case DIGHSB_CONN_ABUS_SE_N_KELVIN:
            case DIGHSB_CONN_DUT_SE_N_A_ABUS_3:
            case DIGHSB_CONN_DUT_SE_N_B_ABUS_3:
            case DIGHSB_CONN_DUT_SE_N_A_ABUS_3_KELVIN:
            case DIGHSB_CONN_DUT_SE_N_B_ABUS_3_KELVIN:

                calConnect = DIGHSB_CALBUS_SE_N;
                break;
            case DIGHSB_CONN_DUT_DIFF_A:
            case DIGHSB_CONN_DUT_DIFF_B:
            case DIGHSB_CONN_ABUS_DIFF:
            case DIGHSB_CONN_CALBUS_DIFF:
            case DIGHSB_CONN_ABUS_DIFF_KELVIN:
            case DIGHSB_CONN_DUT_DIFF_A_ABUS_1_3:
            case DIGHSB_CONN_DUT_DIFF_B_ABUS_1_3:
            case DIGHSB_CONN_DUT_DIFF_A_ABUS_1_3_KELVIN:
            case DIGHSB_CONN_DUT_DIFF_B_ABUS_1_3_KELVIN:
                calConnect = DIGHSB_CALBUS_DIFF;
                break;
            default:
                validCalPath = FALSE;
                break;
        }
        if(!validCalPath)
        {
            DigHsbDriverError("DigHsbReadByAddress", "DIGHSB Slot %d, Pin %d - Invalid Cal Path", slot, pin);
            // clean up
            delete [] digitalDataArray;
            delete [] chanData;
            return status;
        }

        if((filter >= DIGHSB_FILTER_40MHZ && filter <= DIGHSB_FILTER_BYPASS) &&
           (range >= DIGHSB_RANGE_75MV && range <= DIGHSB_RANGE_5V))
        {
            calState = board->GetCalibrated();
            if((board->GetCalType(pin)==DIGHSB_ACTUAL_CAL) && calState == CCV_PASSED)
                calibration = GetCalibration(slot);
            else
                calibration = GetNominalCalibration(slot);
            if(calibration == NULL)
            {
                DigHsbDriverError("DigHsbReadByAddress","DIGHSB Slot %d, Pin %d Internal Error - Cannot get cal pointer",slot,pin);
                // clean up
                delete [] digitalDataArray;
                delete [] chanData;
                return status;
            }

            // convert and scale digital data to floating point domain
            double measOffset = calibration->GetMeasureOffset(pin, calConnect-1, range-1, filter-1);
            double measGain   = calibration->GetMeasureGain(pin, calConnect-1, range-1, filter-1);
            for (i=0; i < numPoints; i++)
            {
                if(sixteenBits)
                    val = readPtr[i] << 16;
                else
                    val = ((readPtr[2*i]<<16) & 0xFFFF0000) |  (readPtr[2*i + 1]);
                if(utpAverage > 1)
                {
                    if(val & 0x80000000)
                        chanData[i] = -((measGain/(double)0xFFFF) * (~val + 1) * 512)/utpAverage;
                    else
                        chanData[i] = ((measGain/(double)0xFFFF) * val * 512)/utpAverage;

                    double utpOffset = measOffset + ((double)0x3FFFFF * (measGain/(double)0xFFFF) * 512);
                    chanData[i] += utpOffset;
                }
                else
                    chanData[i] = ScaleMeasuredVal (slot, measGain, measOffset, val);
                pWaveChan[i] = chanData[i];
                if(shadow->GetDDCFlag(pin))
                    pWaveChan[i] *= 2;

                //pWaveChan[i] = utpAverage > 1 ? chanData[i]/utpAverage : chanData[i];
            }
        }
    }

    switch (measType)
    {
        case DIGHSB_TIME:
            break;
        case DIGHSB_MAG:
        case DIGHSB_MAG_PHASE:
	    // need an float version of chanData to feed to DFT()
	    chanDataFloat    = new float[numPoints];
	    for (int idx=0; idx < numPoints; idx++)
	    {
		chanDataFloat[idx] = (float)chanData[idx];
	    }

	    bin = DigHsbGetMeasureBin( slot, pin );
	    dftResult = mathLib.DFT( chanDataFloat, numPoints, bin );
	    pWaveChan[0] = sqrt( 2.0 * dftResult.Square() );	// Vrms
	    if ( measType == DIGHSB_MAG_PHASE )
		pWaveChan[1] = dftResult.GetPhase();

	    delete [] chanDataFloat;

            break;
        case DIGHSB_FREQ:
	    // need an float version of chanData to feed to Rfft()
	    chanDataFloat    = new float[numPoints];
	    for (int idx=0; idx < numPoints; idx++)
	    {
		chanDataFloat[idx] = (float)chanData[idx];
	    }

	    freqData = new float[numPoints];
	    mathLib.Rfft (chanDataFloat, freqData, numPoints);
	    fftScaleFactor = 1.0f/(float)(numPoints);
	    for (i=0;i<numPoints/2;i++)
	    {
		pWaveChan[i] = sqrt(2.0*(freqData[2*i]*freqData[2*i]+freqData[2*i+1]*freqData[2*i+1]));
		pWaveChan[i] *= fftScaleFactor;
	    }

	    delete []freqData;
	    delete [] chanDataFloat;

            break;

    }

    status = STISTATUS_OK;

    // clean up
    delete [] digitalDataArray;
    delete [] chanData;

    return status;
}



// Read binary data from memory
STISTATUS DigHsbReadBinary16BitData (UINT slot, UINT pin, const char *waveName, USHORT *chan1Data, USHORT *chan2Data, ULONG pointCount, ULONG offset)
{
    STISTATUS       status = STISTATUS_ERROR;
    USHORT          *pChanData;
    DIGHSB_WAVEFORM  wave;
    StiDigHsbBoard  *board;
    ULONG            numPoints;
    ULONG            availablePoints;
    ULONG	     startAddress;

    if (!ValidDigHsbSlot(slot) ||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_DUAL,"DigHsbReadBinary16BitData",STR_IDX_PIN) ||
        !ValidDestinations(chan1Data, chan2Data, "DigHsbReadBinary16BitData"))
    {
        FuncErrorMessage ("DigHsbReadBinary16BitData");
        return status;
    }

    if (pin == DIGHSB_CHAN_DUAL)
    {
        status = DigHsbReadBinary16BitData(slot,DIGHSB_CHAN_1,waveName,chan1Data,NULL, pointCount, offset);

        if (status == STISTATUS_OK)

            status = DigHsbReadBinary16BitData(slot,DIGHSB_CHAN_2,waveName,NULL,chan2Data, pointCount, offset);

        return status;
    }
    // single channel at this point, associate pin with waveChan(n)
    if (pin == DIGHSB_CHAN_1)
    {
        if (chan1Data != NULL)
            pChanData = chan1Data;
        else
        {
            DigHsbDriverError("DigHsbReadBinary16BitData", "Invalid Array Reference for slot %d pin %d", slot, pin);
            return STISTATUS_ERROR;
        }
    }
    else if (pin == DIGHSB_CHAN_2)
    {
        // allow Rfd pass (..., NULL, chan2Data) or (....,chan1Data, chan2Data)
        if (chan2Data != NULL)
        {
            // allow Rfd pass (..., NULL, chan2Data)
            pChanData = chan2Data;
        }
        else
        {
            // chan1Data determined to be valid at this point by ValidDestinations()
            pChanData = chan1Data;
        }
    }
    board = DigHsbGetTestHeadBoard(slot);
    if(!(board->GetWaveform(pin, waveName, wave)))
    {
        DigHsbDriverError("DigHsbReadBinary16BitData", "Waveform %s has not been defined", waveName);
        return status;
    }

    numPoints = wave.numPoints * wave.loops;

    startAddress = wave.address + offset;
    availablePoints = numPoints - offset;
    if (pointCount == 0)
        numPoints = availablePoints;
    else
        numPoints = pointCount;

    if (numPoints > availablePoints)
    {
        numPoints = availablePoints;
        DigHsbDriverError("DigHsbReadBinary16BitData","Requested number of points %d > Points available %d, Slot %d Ch %d",pointCount,availablePoints,slot,pin);
    }

    // read digital data from memory
    return DigHsbReadBinary16BitDataByAddress (slot, pin, startAddress, numPoints, pChanData, wave.complex);
}

// Read binary data from memory
STISTATUS DigHsbReadBinary32BitData (UINT slot, UINT pin, const char *waveName, ULONG *chan1Data, ULONG *chan2Data, ULONG pointCount, ULONG offset)
{
    STISTATUS       status = STISTATUS_ERROR;
    ULONG           *pChanData;
    DIGHSB_WAVEFORM  wave;
    StiDigHsbBoard  *board;
    ULONG            numPoints;
    ULONG            availablePoints;
    ULONG	     startAddress;

    if (!ValidDigHsbSlot(slot) ||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_DUAL,"DigHsbReadBinary32BitData",STR_IDX_PIN) ||
        !ValidDestinations(chan1Data, chan2Data, "DigHsbReadBinary32BitData"))
    {
        FuncErrorMessage ("DigHsbReadBinary32BitData");
        return status;
    }

    if (pin == DIGHSB_CHAN_DUAL)
    {
        status = DigHsbReadBinary32BitData(slot,DIGHSB_CHAN_1,waveName,chan1Data,NULL, pointCount, offset);

        if (status == STISTATUS_OK)

            status = DigHsbReadBinary32BitData(slot,DIGHSB_CHAN_2,waveName,NULL,chan2Data, pointCount, offset);

        return status;
    }
    // single channel at this point, associate pin with waveChan(n)
    if (pin == DIGHSB_CHAN_1)
    {
        if (chan1Data != NULL)
            pChanData = chan1Data;
        else
        {
            DigHsbDriverError("DigHsbReadBinary32BitData", "Invalid Array Reference for slot %d pin %d", slot, pin);
            return STISTATUS_ERROR;
        }
    }
    else if (pin == DIGHSB_CHAN_2)
    {
        // allow Rfd pass (..., NULL, chan2Data) or (....,chan1Data, chan2Data)
        if (chan2Data != NULL)
        {
            // allow Rfd pass (..., NULL, chan2Data)
            pChanData = chan2Data;
        }
        else
        {
            // chan1Data determined to be valid at this point by ValidDestinations()
            pChanData = chan1Data;
        }
    }
    board = DigHsbGetTestHeadBoard(slot);
    if(!(board->GetWaveform(pin, waveName, wave)))
    {
        DigHsbDriverError("DigHsbReadBinary32BitData", "Waveform %s has not been defined", waveName);
        return status;
    }

    numPoints = wave.numPoints * wave.loops;

    startAddress = wave.address + offset;
    availablePoints = numPoints - offset;
    if (pointCount == 0)
        numPoints = availablePoints;
    else
        numPoints = pointCount;

    if (numPoints > availablePoints)
    {
        numPoints = availablePoints;
        DigHsbDriverError("DigHsbReadBinary32BitData","Requested number of points %d > Points available %d, Slot %d Ch %d",pointCount,availablePoints,slot,pin);
    }

    // read digital data from memory
    return DigHsbReadBinary32BitDataByAddress(slot, pin, startAddress, numPoints,  pChanData, wave.complex);
}
static STISTATUS DigHsbReadBurst (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT *waveArray, BOOL complex, BOOL sixteenBits)
{
    // Uses SB2 burst transfer
    USHORT     regValue;

    WriteRegister(slot,GETREG(slot,DIGHSB_MEM_FLOW,DIGHSB_MEMDMA_SRC)+OFFSET(slot,MEM_ADR_OFFSET(pin),MEMDMA_ADR_OFFSET(pin)), BIF_MEM);


    if(DigHsbGetVerNum(slot) <= 2)
    {
        //program the data format
        //bit 0: 1=16,0=32
        //bit 1: 1=real,0=complex

        regValue = 0;
        if(sixteenBits)
            regValue = 0x1;
        if(!complex) //real
            regValue |= 0x2;
        WriteRegister(slot, DIGHSB_BURST_TYPE, regValue); //per slot
        regValue = (STEPREG)(startAddress & 0xffff);
        WriteRegister (slot,DIGHSB_MEM_ADDR_L + MEM_ADR_OFFSET(pin), regValue );
        regValue = (STEPREG)(startAddress >> 16) & 0xffff;
        WriteRegister ( slot, DIGHSB_MEM_ADDR_H + MEM_ADR_OFFSET(pin), regValue );
        regValue = pin - 1;
        WriteRegister (slot, DIGHSB_CTRL, regValue);
        regValue = (STEPREG) (numPoints >> 16);
        WriteRegister(slot, DIGHSB_BD_BCNT_H, regValue);
        regValue = (STEPREG) (numPoints & 0xffff);
        WriteRegister(slot, DIGHSB_BD_BCNT_L, regValue);
        ReadBurst (slot, DIGHSB_MEM_DATA_IH + MEM_ADR_OFFSET(pin), numPoints, waveArray);

    }
    else
    {
        if(startAddress%4)
        {
            DigHsbDriverError("DigHsbReadBurst", "Invalid Start Address: 0x%x - Valid Address Must be Modulo of 4",startAddress);
            return STISTATUS_ERROR;
        }
        if(numPoints%4)
        {
            DigHsbDriverError("DigHsbReadBurst", "Invalid Number of Points: %d - Valid Number of Points Must be Modulo of 4",numPoints);
            return STISTATUS_ERROR;
        }
        if(OemTesterPresent ())
        {
	    if(IsMemDmaBusy(slot, pin))
            {
                DigHsbDriverError("DigHsbReadBurst", "DIGHSB Slot %d, Pin %d - Attempt to Read While the Digitizer is not Idle", slot, pin);
                return STISTATUS_WARNING;
            }
        }
        regValue = (STEPREG)((numPoints/4 - 1) & 0xffff);
        WriteRegister (slot,DIGHSB_MEMDMA_LEN_L + MEMDMA_ADR_OFFSET(pin), regValue);
        regValue = (STEPREG)(((numPoints/4 -1) >> 16) & 0xffff);
        WriteRegister ( slot, DIGHSB_MEMDMA_LEN_H + MEMDMA_ADR_OFFSET(pin), regValue);
        // set-up data address
        regValue = (STEPREG)(startAddress/4 & 0xffff);
        WriteRegister (slot,DIGHSB_MEMDMA_ADDR_L + MEMDMA_ADR_OFFSET(pin), regValue );

        regValue = (STEPREG)(startAddress/4 >> 16) & 0xffff;
        WriteRegister ( slot,DIGHSB_MEMDMA_ADDR_H + MEMDMA_ADR_OFFSET(pin), regValue );
        WriteRegister(slot, DIGHSB_MEMDMA_RD + MEMDMA_ADR_OFFSET(pin), 0x0000);
        // Burst length
        regValue = (STEPREG) ((numPoints-1) >> 16);
        WriteRegister(slot, DIGHSB_BD_BCNT_H, regValue);
        regValue = (STEPREG) ((numPoints-1) & 0xffff);
        WriteRegister(slot, DIGHSB_BD_BCNT_L, regValue);
        ReadBurst (slot, DIGHSB_MEMPRT_DATA + MEMPRT_ADR_OFFSET(pin),numPoints, waveArray);
    }

    return STISTATUS_OK;
}

static STISTATUS DigHsbReadBurstLoop16Bits (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT *waveArray, BOOL complex)
{
    int blockSize;
    int pointsLeft = numPoints;
    USHORT* block = waveArray;
    STISTATUS status;
    BOOL newFW = DigHsbGetVerNum(slot) > 2;
    USHORT clkVal;

    if(newFW)
    {
        ReadRegister(slot, DIGHSB_DCM_CLKENA, &clkVal);
        clkVal &= ~DIGHSB_DSP_CLK_ENA; //Disable DSP clock
        WriteRegister(slot, DIGHSB_DCM_CLKENA, clkVal);
    }
    while (pointsLeft)
    {
        blockSize = min (pointsLeft, (int) MAX_BURST_SAMPLES);
        pointsLeft -= blockSize;
        status = DigHsbReadBurst (slot, pin, startAddress, blockSize, block, complex, TRUE);
        if(status != STISTATUS_OK)
            return status;
        if(newFW)
            startAddress += blockSize;
        else
            startAddress += complex ? blockSize/2 : blockSize;
        block += blockSize;
    }
    if(newFW)
    {
        clkVal |= DIGHSB_DSP_CLK_ENA; //Re-enable DSP clock
        WriteRegister(slot, DIGHSB_DCM_CLKENA, clkVal);
        //restore things that disabling the clock wipe out
        DigHsbRestoreDspRegValues(slot);
    }
	return STISTATUS_OK;
}

static STISTATUS DigHsbReadBurstLoop32Bits (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, ULONG *waveArray, BOOL complex)
{
    int blockSize;
    int pointsLeft = numPoints * 2;
    USHORT* block = (USHORT *)waveArray;
    STISTATUS status;
    BOOL newFW = DigHsbGetVerNum(slot) > 2;
    USHORT clkVal;
    if(newFW)
    {
        ReadRegister(slot, DIGHSB_DCM_CLKENA, &clkVal);
        clkVal &= ~DIGHSB_DSP_CLK_ENA; //Disable DSP clock
        WriteRegister(slot, DIGHSB_DCM_CLKENA, clkVal);
    }
    while (pointsLeft)
    {
        blockSize = min (pointsLeft, (int) MAX_BURST_SAMPLES);
        pointsLeft -= blockSize;
        status = DigHsbReadBurst (slot, pin, startAddress, blockSize, block, complex, FALSE);
        if(status != STISTATUS_OK)
            return status;
        if(newFW)
            startAddress += blockSize;
        else
            startAddress += complex ? blockSize/4 : blockSize/2;
        block += blockSize;
    }
    if(newFW)
    {
        clkVal |= DIGHSB_DSP_CLK_ENA; //Re-enable DSP clock
        WriteRegister(slot, DIGHSB_DCM_CLKENA, clkVal);
        //restore things that disabling the clock wipe out
        DigHsbRestoreDspRegValues(slot);
    }
	return STISTATUS_OK;
}
static STISTATUS DigHsbRead16BitBlock (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT *waveArray, BOOL complex)
{

    STEPREG regValue;
    STEPREG *waveArrayPtr = waveArray;

    BOOL newFW      = DigHsbGetVerNum(slot) > 2;
    if(newFW)
    {
        if(startAddress%4)
        {
            DigHsbDriverError("DigHsbRead16BitBlock", "Invalid Start Address: 0x%x - Valid Address Must be Modulo of 4",startAddress);
            return STISTATUS_ERROR;
        }
        if(numPoints%4)
        {
            DigHsbDriverError("DigHsbRead16BitBlock", "Invalid Number of Points: %d - Valid Number of Points Must be Modulo of 4",numPoints);
            return STISTATUS_ERROR;
        }
        WriteRegister(slot, DIGHSB_MEMDMA_SRC + MEMDMA_ADR_OFFSET(pin), BIF_MEM);
        // set-up data address
        regValue = (STEPREG)((startAddress/4) & 0xffff);
        WriteRegister (slot, DIGHSB_MEMDMA_ADDR_L + MEMDMA_ADR_OFFSET(pin), regValue );

        regValue = (STEPREG)(((startAddress/4) >> 16) & 0xffff);
        WriteRegister ( slot, DIGHSB_MEMDMA_ADDR_H + MEMDMA_ADR_OFFSET(pin), regValue );

        WriteRegister(slot, DIGHSB_MEMDMA_RD + MEMDMA_ADR_OFFSET(pin), 0x0000);
        for ( ULONG pnts = 0; pnts < numPoints; pnts++)
            ReadRegister(slot, DIGHSB_MEMPRT_DATA + MEMPRT_ADR_OFFSET(pin),waveArrayPtr++);
    }
    else
    {
        WriteRegister(slot, DIGHSB_MEM_FLOW + MEM_ADR_OFFSET(pin), BIF_MEM);

        // set-up data address
        regValue = (STEPREG)(startAddress & 0xffff);
        WriteRegister(slot, DIGHSB_MEM_ADDR_L + MEM_ADR_OFFSET(pin), regValue );

        regValue = (STEPREG)((startAddress >> 16) & 0xffff);
        WriteRegister ( slot, DIGHSB_MEM_ADDR_H + MEM_ADR_OFFSET(pin), regValue );

        if(complex)
            numPoints /= 2; //half the number of iterations but for each of the iteration
                            //read 2 times - one for real and one for imaginary
        for ( ULONG pnts = 0; pnts < numPoints; pnts++)
        {
            ReadRegister(slot, DIGHSB_MEM_DATA_IH + MEM_ADR_OFFSET(pin), waveArrayPtr++);
            if(complex)
                ReadRegister(slot, DIGHSB_MEM_DATA_QH + MEM_ADR_OFFSET(pin), waveArrayPtr++);
        }
    }

    return STISTATUS_OK;
}

static STISTATUS DigHsbRead32BitBlock (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, ULONG *waveArray, BOOL complex)
{

    STEPREG regValue;
    USHORT  *dataPtr;

    dataPtr = (USHORT*)waveArray;
    BOOL newFW      = DigHsbGetVerNum(slot) > 2;
    if(newFW)
    {
        if(startAddress%4)
        {
            DigHsbDriverError("DigHsbRead32BitBlock", "Invalid Start Address: 0x%x - Valid Address Must be Modulo of 4",startAddress);
            return STISTATUS_ERROR;
        }
        if((numPoints*2)%4)
        {
            DigHsbDriverError("DigHsbRead32BitBlock", "Invalid Number of Points: %d - Valid Number of Points Must be Modulo of 4",numPoints);
            return STISTATUS_ERROR;
        }
        WriteRegister(slot, DIGHSB_MEMDMA_SRC + MEMDMA_ADR_OFFSET(pin), BIF_MEM);

        // set-up data address
        regValue = (STEPREG)((startAddress/4) & 0xffff);
        WriteRegister (slot, DIGHSB_MEMDMA_ADDR_L + MEMDMA_ADR_OFFSET(pin), regValue );

        regValue = (STEPREG)(((startAddress/4) >> 16) & 0xffff);
        WriteRegister ( slot, DIGHSB_MEMDMA_ADDR_H + MEMDMA_ADR_OFFSET(pin), regValue );

        WriteRegister(slot, DIGHSB_MEMDMA_RD + MEMDMA_ADR_OFFSET(pin), 0x0000);

        for ( ULONG pnts = 0; pnts < numPoints; pnts++)
        {
            ReadRegister(slot, DIGHSB_MEMPRT_DATA + MEMPRT_ADR_OFFSET(pin),dataPtr++);
            ReadRegister(slot, DIGHSB_MEMPRT_DATA + MEMPRT_ADR_OFFSET(pin),dataPtr++);
        }
    }
    else
    {
        WriteRegister(slot, DIGHSB_MEM_FLOW + MEM_ADR_OFFSET(pin), BIF_MEM);
        // set-up data address
        regValue = (STEPREG)(startAddress & 0xffff);
        WriteRegister(slot, DIGHSB_MEM_ADDR_L + MEM_ADR_OFFSET(pin), regValue );

        regValue = (STEPREG)((startAddress >> 16) & 0xffff);
        WriteRegister(slot, DIGHSB_MEM_ADDR_H + MEM_ADR_OFFSET(pin), regValue );


        if(complex)
            numPoints /= 2; //half the number of iterations but for each of the iteration
                            //read 2 times - one for real and one for imaginary
        for ( ULONG pnts = 0; pnts < numPoints; pnts++)
        {
            ReadRegister(slot, DIGHSB_MEM_DATA_IH + MEM_ADR_OFFSET(pin), dataPtr++);
            ReadRegister(slot, DIGHSB_MEM_DATA_IL + MEM_ADR_OFFSET(pin), dataPtr++);
            if(complex)
            {
                ReadRegister(slot, DIGHSB_MEM_DATA_QH + MEM_ADR_OFFSET(pin),dataPtr++);
                ReadRegister(slot, DIGHSB_MEM_DATA_QL + MEM_ADR_OFFSET(pin),dataPtr++);
            }
        }
    }
    return STISTATUS_OK;
}

STISTATUS  DigHsbReadBinary16BitDataByAddress(UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT *waveArray, BOOL complex)
{
    STISTATUS         status = STISTATUS_ERROR;

    if (!ValidDigHsbSlot(slot) ||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_2,"DigHsbReadBinary16BitDataByAddress",STR_IDX_PIN))
    {
        FuncErrorMessage ("DigHsbReadBinary16BitDataByAddress");
        return status;
    }

    if(OemTesterPresent ())
    {
        if(IsMemDmaBusy(slot, pin))
        {
            // zero out the array
            memset(waveArray, 0, sizeof(USHORT) * numPoints);
            DigHsbDriverError("DigHsbReadBinary16BitDataByAddress", "DIGHSB Slot %d, Pin %d - Attempt to Read While the Digitizer is not Idle", slot, pin);
            return STISTATUS_WARNING;
        }
    }
    if(DigHsbGetVerNum(slot) > 2)
    {
        if(numPoints%4)
        {
            DigHsbDriverError("DigHsbReadBinary16BitDataByAddress", "Invalid Number of Points - Valid Number of Points Must be Multiple of 4");
            return status;
        }
    }
    if (DigHsbGoodForBurst(slot,pin))
        DigHsbReadBurstLoop16Bits (slot, pin, startAddress, numPoints, waveArray, complex);
    else
        DigHsbRead16BitBlock (slot, pin, startAddress, numPoints, waveArray, complex);

    return STISTATUS_OK;
}

STISTATUS  DigHsbReadBinary32BitDataByAddress(UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, ULONG *waveArray, BOOL complex)
{
    STISTATUS  status = STISTATUS_ERROR;

    if (!ValidDigHsbSlot(slot) ||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_2,"DigHsbReadBinary32BitDataByAddress",STR_IDX_PIN))
    {
        FuncErrorMessage ("DigHsbReadBinary32BitDataByAddress");
        return status;
    }
    status = DigHsbReadUnswappedBinary32BitDataByAddress(slot, pin, startAddress, numPoints, waveArray, complex);
    if(status == STISTATUS_OK)
    {
        for(ULONG i = 0; i < numPoints; i++)
        {
            SWAP_2_SHORTS(waveArray[i]);
            if(DigHsbGetVerNum(slot) > 2)
                waveArray[i] = (waveArray[i] >> 8) & 0xFFFFFF;
            else
                waveArray[i] = (waveArray[i] >> 14) & 0x3FFFF;
        }
    }
    return status;
}
static STISTATUS  DigHsbReadUnswappedBinary32BitDataByAddress(UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, ULONG *waveArray, BOOL complex)
{
    STISTATUS        status = STISTATUS_ERROR;

    if (!ValidDigHsbSlot(slot) ||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_2,"DigHsbReadUnswappedBinary32BitDataByAddress",STR_IDX_PIN))
    {
        FuncErrorMessage ("DigHsbReadUnswappedBinary32BitDataByAddress");
        return status;
    }

    if(OemTesterPresent ())
    {
        if (IsMemDmaBusy(slot, pin)) //still running
        {
            // zero out the array
            memset(waveArray, 0, sizeof(ULONG) * numPoints);
            DigHsbDriverError("DigHsbReadUnswappedBinary32BitDataByAddress", "DIGHSB Slot %d, Pin %d - Attempt to Read While the Digitizer is not Idle", slot, pin);
            return STISTATUS_WARNING;
        }
    }
    if (DigHsbGoodForBurst(slot,pin))
        DigHsbReadBurstLoop32Bits (slot, pin, startAddress, numPoints, waveArray, complex);
    else
        DigHsbRead32BitBlock (slot, pin, startAddress, numPoints, waveArray, complex);
    return STISTATUS_OK;
}
BOOL DigHsbGoodForBurst (UINT slot, UINT pin)
{
    BOOL burst = FALSE;
    BOOL burstEnableFlag = FALSE;
    StiDigHsbShadow *shadow;

    shadow = DigHsbGetShadow(slot);
    burstEnableFlag = shadow->GetBurstFlag(pin);
    if (GetBusType() == STEPBUS_2)
        burst = true;

    return (burst && burstEnableFlag);
}


STISTATUS DigHsbSetMeasureType (UINT slot, UINT pin, DIGHSB_MEASURE_TYPE measureType)
{
    STISTATUS            status = STISTATUS_ERROR;
    StiDigHsbBoard      *board;

    if (!ValidDigHsbSlot (slot) ||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_DUAL,"DigHsbSetMeasureType",STR_IDX_PIN))
    {
        FuncErrorMessage ("DigHsbSetMeasureType");
        return status;
    }

    if (pin == DIGHSB_CHAN_DUAL)
    {
        status = DigHsbSetMeasureType (slot, DIGHSB_CHAN_1, measureType);

        if (status == STISTATUS_OK)
            status = DigHsbSetMeasureType (slot, DIGHSB_CHAN_2, measureType);

        return status;
    }

    board = DigHsbGetTestHeadBoard (slot);

    if (board)
    {
       board->SetChanMeasureType(pin, measureType);
       status = STISTATUS_OK;
    }

    return status;
}


DIGHSB_MEASURE_TYPE DigHsbGetMeasureType (UINT slot, UINT pin)

{
    DIGHSB_MEASURE_TYPE    measureType = DIGHSB_TIME;
    StiDigHsbBoard        *board;

    if (ValidDigHsbSlot (slot) &&
        DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_DUAL,"DigHsbGetMeasureType",STR_IDX_PIN))
    {
        if (pin == DIGHSB_CHAN_DUAL)
        {
            measureType = DigHsbGetMeasureType (slot, DIGHSB_CHAN_1);
            return measureType;
        }

        board = DigHsbGetTestHeadBoard (slot);
        measureType = board->GetChanMeasureType(pin);
    }
    return measureType;
}


STISTATUS DigHsbSetMeasureBin (UINT slot, UINT pin, UINT measureBin)
{
    STISTATUS            status = STISTATUS_ERROR;
    StiDigHsbBoard      *board;

    if (!ValidDigHsbSlot (slot) ||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_DUAL,"DigHsbSetMeasureBin",STR_IDX_PIN))
    {
        FuncErrorMessage ("DigHsbSetMeasureBin");
        return status;
    }

    if (pin == DIGHSB_CHAN_DUAL)
    {
        status = DigHsbSetMeasureBin(slot, DIGHSB_CHAN_1, measureBin);

        if (status == STISTATUS_OK)
            status = DigHsbSetMeasureBin (slot, DIGHSB_CHAN_2, measureBin);

        return status;
    }

    // board pointer is validated by ValidDigHsbSlot()
    board = DigHsbGetTestHeadBoard (slot);
    board->SetChanMeasureBin(pin, measureBin);

    status = STISTATUS_OK;
    return status;
}


UINT DigHsbGetMeasureBin (UINT slot, UINT pin)
{
    UINT             measureBin = 0;
    StiDigHsbBoard  *board;

    if (ValidDigHsbSlot (slot) &&
        DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_DUAL,"DigHsbGetMeasureBin",STR_IDX_PIN))
    {
        if (pin == DIGHSB_CHAN_DUAL)
        {
            measureBin = DigHsbGetMeasureType (slot, DIGHSB_CHAN_1);
            return measureBin;
        }

        // board pointer is validated from ValidDigHsbSlot()
        board = DigHsbGetTestHeadBoard (slot);
        measureBin = board->GetChanMeasureBin(pin);
    }
    else
    {
        FuncErrorMessage ("DigHsbGetMeasureBin");
    }

    return measureBin;
}


STISTATUS DigHsbEnableMarker (UINT slot, UINT pin)
{
    STISTATUS           status = STISTATUS_ERROR;
    StiDigHsbShadow    *shadow;

    if (!ValidDigHsbSlot(slot) ||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_DUAL,"DigHsbEnableMarker",STR_IDX_PIN))
    {
        FuncErrorMessage ("DigHsbEnableMarker");
        return status;
    }
    // handle both channels
    if (pin == DIGHSB_CHAN_DUAL)
    {
        // read 1st channel
        status = DigHsbEnableMarker (slot, DIGHSB_CHAN_1);

        if (status == STISTATUS_OK)
            // read 2nd channel
            status = DigHsbEnableMarker (slot, DIGHSB_CHAN_2);

        return status;
    }


    shadow = DigHsbGetShadow(slot);
    shadow->SetMarkerState(pin,TRUE);
    status = STISTATUS_OK;

    return status;
}

STISTATUS DigHsbDisableMarker (UINT slot, UINT pin)

{
    STISTATUS       status = STISTATUS_ERROR;
    //STEPREG         bits;
    StiDigHsbShadow *shadow;

    if (!ValidDigHsbSlot (slot) ||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_DUAL,"DigHsbDisableMarker",STR_IDX_PIN))
    {
        FuncErrorMessage ("DigHsbDisableMarker");
        return status;
    }

    // handle both channels
    if (pin == DIGHSB_CHAN_DUAL)
    {
        // Set 1st channel
        status = DigHsbDisableMarker (slot, DIGHSB_CHAN_1);

        if (status == STISTATUS_OK)
            // Set 2nd channel
            status = DigHsbDisableMarker (slot, DIGHSB_CHAN_2);

        return status;
    }

    //bits = 0;

    shadow = DigHsbGetShadow(slot);
    shadow->SetMarkerState(pin,FALSE);

    status = STISTATUS_OK;

    return status;
}


// Set marker bit(s) to markerValue {0,1} for numPoints starting from startAddress
STISTATUS DigHsbClearMarker  (UINT slot, UINT pin, ULONG startAddress,ULONG numPoints )
{
    STISTATUS        status = STISTATUS_ERROR;
    USHORT          *markerArray;
    ULONG            i;

    if (!ValidDigHsbSlot(slot) ||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_DUAL,"DigHsbClearMarker",STR_IDX_PIN))
    {
        FuncErrorMessage("DigHsbSetMarker");
        return status;
    }

    if (pin == DIGHSB_CHAN_DUAL)
    {
        status = DigHsbClearMarker(slot,DIGHSB_CHAN_1,startAddress,numPoints);
        if (status == STISTATUS_OK)
            status = DigHsbClearMarker(slot,DIGHSB_CHAN_2,startAddress,numPoints);
        return status;
    }

    markerArray = new USHORT[numPoints];
    if (markerArray != NULL)
    {
        for(i=0;i<numPoints;i++)
            markerArray[i] = 0;

        status = DigHsbLoadMarker(slot,pin,startAddress,numPoints,markerArray);
        delete[] markerArray;
    }
    else
        TraceDriver("DigHsbSetMarker():  Memory Allocation Error");

    return status;
}

void DigHsbEnableOverRangeWarning (UINT slot, UINT pin)
{
    StiDigHsbBoard* board = (StiDigHsbBoard*) DigHsbGetTestHeadBoard (slot);
    board->SetOverRangeWarnFlag(pin,FALSE);
}


void DigHsbDisableOverRangeWarning (UINT slot, UINT pin)
{
    StiDigHsbBoard* board = (StiDigHsbBoard*) DigHsbGetTestHeadBoard (slot);
    board->SetOverRangeWarnFlag(pin,TRUE);
}


STISTATUS DigHsbLoadWaveform (UINT slot, UINT pin, ULONG address, ULONG numPoints, BOOL complex, float *waveChan1, float *waveChan2)
{

    STISTATUS		status = STISTATUS_ERROR;
    USHORT		*binaryDataArray;
    ULONG		i;
    //StiDigHsbBoard	*board;
    //StiDigHsbShadow	*shadow;
    float		*pWaveData;
    float                thisPoint;
    float                sign;
    BOOL		 clipped;

    if (!ValidDigHsbSlot(slot) ||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_DUAL,"DigHsbLoadWaveform",STR_IDX_PIN) ||
        !ValidDestinations(waveChan1,waveChan2,"DigHsbLoadWaveform"))
    {
        FuncErrorMessage ("DigHsbLoadWaveform");
        return status;
    }

    if (pin == DIGHSB_CHAN_DUAL)
    {
        status = DigHsbLoadWaveform(slot,DIGHSB_CHAN_1,address,numPoints,complex,waveChan1,NULL);
        if (status == STISTATUS_OK)
            status = DigHsbLoadWaveform(slot,DIGHSB_CHAN_2,address,numPoints,complex,waveChan2,NULL);

        return status;
    }

    DigHsbStop(slot,pin,FALSE);

    //board = DigHsbGetTestHeadBoard(slot);
    //shadow = board->GetShadowPtr();
    if (pin==DIGHSB_CHAN_1 && waveChan1!=NULL)
        pWaveData = waveChan1;
    else if (pin==DIGHSB_CHAN_2 && waveChan2!=NULL)
        pWaveData = waveChan2;
    else
        pWaveData = waveChan1;

    binaryDataArray = new USHORT[numPoints];
    if (binaryDataArray != NULL)
    {
        clipped = FALSE;
        for(i=0;i<numPoints;i++)
        {
            thisPoint = pWaveData[i];
            sign = thisPoint < 0.0f ? -1.0f : 1.0f;

            if (thisPoint < -1.0f || thisPoint > +1.0f)
            {
                thisPoint = 1.0f * sign;
                clipped = TRUE;
            }
            binaryDataArray[i] = ((USHORT)(thisPoint * 0x7FFF));
        }

        status = DigHsbLoad16BitData (slot,pin,address,numPoints,complex,binaryDataArray,TRUE);
        
        delete[] binaryDataArray;
        if (clipped==TRUE)
            DigHsbDriverError("DigHsbLoadWaveform","Waveform Data Truncated, Slot %d, Ch %d",slot, pin);
    }
    else
        status = DigHsbDriverError("DigHsbLoadWaveform","Memory Allocation Error Slot %d, Ch %d",slot,pin);

    return status;

}

void DigHsbDdsSetFrequency(UINT slot, DIGHSB_DDS dds, double frequency)
{

    double          ddsN;
    unsigned64      ddsNI;

    // set the DDS frequency
    ddsN = frequency * DDS_STEP;
    ddsNI = (unsigned64) (ddsN+0.5);

    DigHsbSetDDS(slot, dds, ddsNI);
}

// set up backplane and WFMC and syncbus connection
void DigHsbSyncBusDirectionControl (UINT slot, SYNCBUS_LINE line, UINT direction)
{
    STEPREG     regRcv;
    STEPREG     regDrv;
    STEPREG     mask;

    if(!DigHsbValueInRange(line,SYNCBUS_LINE_1,SYNCBUS_LINE_8,"DigHsbSyncBusDirectionControl",STR_IDX_SBUS_LINE))
        return;

    regRcv = GetShadowedRegister (slot, DIGHSB_SYN_INT_RCV + OFFSET(slot,0,DIGHSB_SYN_NEW_FW_OFFSET));
    regDrv = GetShadowedRegister (slot, DIGHSB_SYN_INT_DRV + OFFSET(slot,0,DIGHSB_SYN_NEW_FW_OFFSET));
    // First program the backplane transceiver direction control register
    // read the current state of the syncbus xcvr direction
    mask = (1<<line);
    if (direction == DIGHSB_SYNC_RECEIVE)
    {
        regRcv |=  mask;	 //  set to receive
        regDrv &= ~mask;
    }
    else if(direction == DIGHSB_SYNC_DRIVE)
    {
        regRcv &=  ~mask;        //  clear to drive
        regDrv |= mask;

    }
    else
    {
        regDrv &= ~mask; //disable
        regRcv &= ~mask; //disable
    }

    //program the receive side
    WriteRegister (slot, DIGHSB_SYN_INT_RCV + OFFSET(slot,0,DIGHSB_SYN_NEW_FW_OFFSET), regRcv);
    WriteRegister (slot, DIGHSB_SYN_EXT_RCV + OFFSET(slot,0,DIGHSB_SYN_NEW_FW_OFFSET), regRcv);
    //program the drive side
    WriteRegister (slot, DIGHSB_SYN_INT_DRV + OFFSET(slot,0,DIGHSB_SYN_NEW_FW_OFFSET), regDrv);
    WriteRegister (slot, DIGHSB_SYN_EXT_DRV + OFFSET(slot,0,DIGHSB_SYN_NEW_FW_OFFSET), regDrv);

    PhxXAdapterUtils::controlSync(slot, line, direction==DIGHSB_SYNC_RECEIVE, direction!=DIGHSB_SYNC_DISABLE);
}

STISTATUS DigHsbZeroMemory (UINT slot, UINT pin)
{
    USHORT val = 0;
    ULONG memSize = DIGHSB_MEM_SIZE;
    if(DigHsbGetVerNum(slot) <= 2)
        memSize /= 2;
    DigHsbLoad16BitData(slot, pin, 0, memSize, TRUE, &val, FALSE);
    return STISTATUS_OK;
}

STISTATUS DigHsbLoad16BitData(UINT slot,UINT pin, ULONG startAddress,ULONG numPoints,BOOL complex, USHORT *waveArray, UINT inc)
{
    STEPREG   regValue;
    USHORT    k;
    STISTATUS sts = STISTATUS_OK;
    USHORT    clkVal;

    if(DigHsbGetVerNum(slot) > 2)
    {
        if((startAddress + numPoints) > DIGHSB_MEM_SIZE)
        {
            DigHsbDriverError("DigHsbLoad16BitData","Invalid Start Address, Length Combination 0x%x, %u",startAddress, numPoints);
            return STISTATUS_ERROR;
        }
        if(startAddress%4)
        {
            DigHsbDriverError("DigHsbLoad16BitData", "Invalid Loading Address: 0x%x - Valid Address Must be Modulo of 4", startAddress);
            return STISTATUS_ERROR;
        }
        if(numPoints%4)
        {
            DigHsbDriverError("DigHsbLoad16BitData", "Invalid Number of Points: %d - Valid Number of Point Must be Modulo of 4", numPoints);
            return STISTATUS_ERROR;
        }
        sts = DigHsbWait(slot, pin, 0.0005); //time out after 500uS
        if(sts == STISTATUS_WARNING)
        {
            ReadRegister (slot, DIGHSB_MEMDMA_STAT + MEMDMA_ADR_OFFSET(pin), &regValue);
            DigHsbDriverError("DigHsbLoad16BitData", "DIGHSB Slot %d, Pin %d, 0x%x - The Digitizer is Not Idle Before Loading Data", slot, pin, regValue);
            return sts;
        } 
        ReadRegister(slot, DIGHSB_DCM_CLKENA, &clkVal);
        clkVal &= ~DIGHSB_DSP_CLK_ENA; //Disable DSP clock
        WriteRegister(slot, DIGHSB_DCM_CLKENA, clkVal);
        
        WriteRegister(slot, DIGHSB_MEMDMA_SRC + MEMDMA_ADR_OFFSET(pin), BIF_MEM);
        regValue = (STEPREG)((startAddress/4) & 0xffff);
        WriteRegister (slot, DIGHSB_MEMDMA_ADDR_L + MEMDMA_ADR_OFFSET(pin), regValue );

        // writing the next 16 bits
        regValue = (STEPREG)((startAddress/4) >> 16) & 0xffff;
        WriteRegister ( slot, DIGHSB_MEMDMA_ADDR_H + MEMDMA_ADR_OFFSET(pin), regValue );

        regValue = (STEPREG)((numPoints/4 - 1) & 0xffff);
        WriteRegister (slot,DIGHSB_MEMDMA_LEN_L + MEMDMA_ADR_OFFSET(pin), regValue);
        regValue = (STEPREG)(((numPoints/4 -1) >> 16) & 0xffff);
        WriteRegister ( slot, DIGHSB_MEMDMA_LEN_H + MEMDMA_ADR_OFFSET(pin), regValue);
        WriteRegister(slot, DIGHSB_MEMDMA_WR + MEMDMA_ADR_OFFSET(pin), 0x0000);

        for(UINT i = 0; i < numPoints; i++)
        {
            regValue = inc ? waveArray[i] : waveArray[0];
            WriteRegister(slot, DIGHSB_MEMPRT_DATA + MEMPRT_ADR_OFFSET(pin),regValue);
        }
        
        clkVal |= DIGHSB_DSP_CLK_ENA; //Re-enable DSP clock
        WriteRegister(slot, DIGHSB_DCM_CLKENA, clkVal);
        //restore things that disabling the clock wipe out
        DigHsbRestoreDspRegValues(slot);
        
        sts = DigHsbWait(slot, pin, 0.0005); //time out after 500uS
        if(sts == STISTATUS_WARNING)
        {
            ReadRegister (slot, DIGHSB_MEMDMA_STAT + MEMDMA_ADR_OFFSET(pin), &regValue);
            DigHsbDriverError("DigHsbLoad16BitData", "DIGHSB Slot %d, Pin %d - The Digitizer is Not Idle After Loading Data", slot, pin);
            return sts;
        }
    }
    else
    {

        WriteRegister(slot, DIGHSB_MEM_FLOW + MEM_ADR_OFFSET(pin), BIF_MEM);
        regValue = (STEPREG)(startAddress & 0xffff);
        WriteRegister (slot, DIGHSB_MEM_ADDR_L + MEM_ADR_OFFSET(pin), regValue);
        // writing the next 16 bits
        regValue = (STEPREG)(startAddress >> 16) & 0xffff;
        WriteRegister ( slot, DIGHSB_MEM_ADDR_H + MEM_ADR_OFFSET(pin), regValue);

        k = 1;
        if(complex)
        {
            k = 2;
            numPoints /= 2; //half the number of iterations but for each of the iteration
                            //write 2 times - one for real and one for imaginary
        }
        for(UINT i = 0; i < numPoints; i++)
        {
            if(complex)
            {
                regValue = inc ? waveArray[k*i + 1] : waveArray[0];
                WriteRegister(slot, DIGHSB_MEM_DATA_QH + MEM_ADR_OFFSET(pin),regValue);
            }
            regValue = inc ? waveArray[k*i] : waveArray[0];
            WriteRegister(slot, DIGHSB_MEM_DATA_IH + MEM_ADR_OFFSET(pin),regValue);
        }
    }

    return sts;
}
STISTATUS DigHsbLoad32BitData (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, BOOL complex, ULONG *waveArray, UINT inc)
{
    if(DigHsbGetVerNum(slot) > 2)
    {
        DigHsbDriverError("DigHsbLoad32BitData", "This API Doesnot Support Firmware Greater than 40");
        return STISTATUS_ERROR;
    }

    ULONG    val;
    STEPREG  regValue;
    USHORT   k;

    WriteRegister(slot, DIGHSB_MEM_FLOW + MEM_ADR_OFFSET(pin), BIF_MEM);
    // set-up data address
    // writing the first 16 bits
    regValue = (STEPREG)(startAddress & 0xffff);
    WriteRegister (slot, DIGHSB_MEM_ADDR_L + MEM_ADR_OFFSET(pin), regValue);

    // writing the next 16 bits
    regValue = (STEPREG)(startAddress >> 16) & 0xffff;
    WriteRegister (slot, DIGHSB_MEM_ADDR_H + MEM_ADR_OFFSET(pin), regValue);

    k = 1;
    if(complex)
    {
        k = 2;
        numPoints /= 2; //half the number of iterations but for each of the iteration
                        //write 2 times - one for real and one for imaginary
    }
    for(UINT i = 0; i < numPoints; i++)
    {
        
        if(complex)
        {
            val = inc ? waveArray[k*i + 1] : waveArray[0];
            val = val << 14;
            regValue = val & 0xFFFF;
            WriteRegister (slot, DIGHSB_MEM_DATA_QL + MEM_ADR_OFFSET(pin), regValue);
            regValue = (val >> 16) & 0xFFFF;
            WriteRegister (slot, DIGHSB_MEM_DATA_QH + MEM_ADR_OFFSET(pin), regValue);
        }
        val = inc ? waveArray[k*i] : waveArray[0];
        val = val << 14;
        regValue = val & 0xFFFF;
        WriteRegister (slot, DIGHSB_MEM_DATA_IL + MEM_ADR_OFFSET(pin), regValue);
        regValue = (val >> 16) & 0xFFFF;
        WriteRegister (slot, DIGHSB_MEM_DATA_IH + MEM_ADR_OFFSET(pin), regValue);
    }
    return STISTATUS_OK;
}

STISTATUS DigHsbLoadMarker (UINT slot,UINT pin, ULONG startAddress, ULONG numPoints, USHORT *markerArray)
{
    STISTATUS   status = STISTATUS_ERROR;

    status = STISTATUS_OK;

    return status;
}


// DigHsbReadMarkerBlock -- Read Marker Bits using Block Read Mode
static STISTATUS DigHsbReadMarkerBlock (UINT slot, UINT pin, ULONG markerCount,  USHORT *markerArray)
{
    STISTATUS        status = STISTATUS_ERROR;

    for(ULONG i = 0; i < (markerCount*2); i++)
        ReadRegister(slot, DIGHSB_MEMPRT_MKR + MEMPRT_ADR_OFFSET(pin), &markerArray[i]);

    status = STISTATUS_OK;
    return status;
}


// DigHsbReadMarkerBurst -- Read Marker Bits using Burst Mode
static void DigHsbReadMarkerBurst (UINT slot,  UINT pin, ULONG markerCount, USHORT *markerArray)
{
    USHORT regValue;

    if(markerArray != NULL)
    {
        // Burst length
        regValue = (STEPREG) ((2*markerCount-1) >> 16);
        WriteRegister(slot, DIGHSB_BD_BCNT_H, regValue);
        regValue = (STEPREG) ((2*markerCount-1) & 0xffff);
        WriteRegister(slot, DIGHSB_BD_BCNT_L, regValue);
        ReadBurst (slot, DIGHSB_MEMPRT_MKR + MEMPRT_ADR_OFFSET(pin), 2*markerCount, markerArray);
    }
}

// Read marker bits on channel(n)
STISTATUS DigHsbReadMarkerCount (UINT slot, UINT pin, USHORT *markerCount)
{
    STISTATUS  status = STISTATUS_ERROR;

    if (!ValidDigHsbSlot(slot) ||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_2,"DigHsbReadMarkerCount",STR_IDX_PIN))
    {
        FuncErrorMessage ("DigHsbReadMarkerCount");
        return status;
    }
    if(markerCount != NULL)
    {
        ReadRegister(slot, DIGHSB_MKR_CNT + MEMPRT_ADR_OFFSET(pin), markerCount);
        status = STISTATUS_OK;
    }
    return status;
}
// Read marker bits on channel(n)
STISTATUS DigHsbReadMarkers (UINT slot, UINT pin, ULONG *markerData)
{
    STISTATUS  status = STISTATUS_ERROR;
    USHORT     markerCount;

    if (!ValidDigHsbSlot(slot) ||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_2,"DigHsbReadMarkers",STR_IDX_PIN))
    {
        FuncErrorMessage ("DigHsbReadMarkers");
        return status;
    }
    
    DigHsbReadMarkerCount(slot, pin, &markerCount);
    if (DigHsbGoodForBurst(slot,pin) && markerCount > 0 ) // && markerCount <= MAX_BURST_SAMPLES)
        DigHsbReadMarkerBurst (slot, pin, markerCount, (USHORT*)markerData);
    else
        DigHsbReadMarkerBlock (slot, pin, markerCount, (USHORT*)markerData);

    StiDigHsbShadow *shadow = DigHsbGetShadow(slot);
    ULONG lastStartAddress = shadow->GetLastStartAddress(pin);
    USHORT *ptr = (USHORT*)markerData;
    for(int i = 0; i < (markerCount * 2); i += 2)
    {
        *markerData    = ((ptr[i] << 16)  & 0xFFFF0000)| ptr[i+1];
        if(shadow->GetSelectedSixteenBits(pin) == FALSE)
            *markerData /= 2;
        if(*markerData < lastStartAddress)
        {
            DigHsbDriverError("DigHsbReadMarkers","Invalid Marker Address, Start Address: 0x%x, Marker Address 0x%x",lastStartAddress, *markerData);
            return STISTATUS_ERROR;
        }
        *markerData++ -= lastStartAddress;
    }
    status = STISTATUS_OK;

    return status;
}



STISTATUS DigHsbSetAttenuation (UINT slot, UINT pin, DIGHSB_ATTEN_TYPE atten)
{

    STISTATUS           status = STISTATUS_ERROR;
    StiDigHsbShadow    *shadow;
    STEPREG             byPassBits = DIGHSB_ATTEN_3A_RLY_POS_BYPASS | DIGHSB_ATTEN_3A_RLY_NEG_BYPASS;
    STEPREG             attenBits  = DIGHSB_ATTEN_3A_RLY_POS_IN | DIGHSB_ATTEN_3A_RLY_POS_OUT |
                                     DIGHSB_ATTEN_3A_RLY_NEG_IN | DIGHSB_ATTEN_3A_RLY_NEG_OUT;

    if (pin == DIGHSB_CHAN_DUAL)
    {
        status = DigHsbSetAttenuation(slot,DIGHSB_CHAN_1,atten);
        if (status == STISTATUS_OK)
            status = DigHsbSetAttenuation(slot,DIGHSB_CHAN_2,atten);
        return status;
    }

    if (ValidDigHsbSlot(slot))
    {
        switch(atten)
        {
        case DIGHSB_ATTEN_OPEN:
            DigHsbWriteCpldRegister(slot,DIGHSB_ATTEN_3A_RLY + CPLD_ADR_OFFSET(pin), 0x0000);
            DigHsbWriteCpldRegister(slot,DIGHSB_ATTEN_3B_RLY + CPLD_ADR_OFFSET(pin), 0x0000);
            DigHsbWriteCpldRegister(slot,DIGHSB_ATTEN_6C_RLY + CPLD_ADR_OFFSET(pin), 0x0000);
            break;
        case DIGHSB_ATTEN_0DB:
            DigHsbWriteCpldRegister(slot,DIGHSB_ATTEN_3A_RLY + CPLD_ADR_OFFSET(pin), byPassBits);
            DigHsbWriteCpldRegister(slot,DIGHSB_ATTEN_3B_RLY + CPLD_ADR_OFFSET(pin), byPassBits);
            DigHsbWriteCpldRegister(slot,DIGHSB_ATTEN_6C_RLY + CPLD_ADR_OFFSET(pin), byPassBits);
            break;
        case DIGHSB_ATTEN_3DB:
            DigHsbWriteCpldRegister(slot,DIGHSB_ATTEN_3A_RLY + CPLD_ADR_OFFSET(pin), attenBits);
            DigHsbWriteCpldRegister(slot,DIGHSB_ATTEN_3B_RLY + CPLD_ADR_OFFSET(pin), byPassBits);
            DigHsbWriteCpldRegister(slot,DIGHSB_ATTEN_6C_RLY + CPLD_ADR_OFFSET(pin), byPassBits);
            break;
        case DIGHSB_ATTEN_6DB:
            DigHsbWriteCpldRegister(slot,DIGHSB_ATTEN_3A_RLY + CPLD_ADR_OFFSET(pin), attenBits);
            DigHsbWriteCpldRegister(slot,DIGHSB_ATTEN_3B_RLY + CPLD_ADR_OFFSET(pin), attenBits);
            DigHsbWriteCpldRegister(slot,DIGHSB_ATTEN_6C_RLY + CPLD_ADR_OFFSET(pin), byPassBits);
            break;
        case DIGHSB_ATTEN_9DB:
            DigHsbWriteCpldRegister(slot,DIGHSB_ATTEN_3A_RLY + CPLD_ADR_OFFSET(pin), attenBits);
            DigHsbWriteCpldRegister(slot,DIGHSB_ATTEN_3B_RLY + CPLD_ADR_OFFSET(pin), byPassBits);
            DigHsbWriteCpldRegister(slot,DIGHSB_ATTEN_6C_RLY + CPLD_ADR_OFFSET(pin), attenBits);
            break;
        case DIGHSB_ATTEN_12DB:
            DigHsbWriteCpldRegister(slot,DIGHSB_ATTEN_3A_RLY + CPLD_ADR_OFFSET(pin), attenBits);
            DigHsbWriteCpldRegister(slot,DIGHSB_ATTEN_3B_RLY + CPLD_ADR_OFFSET(pin), attenBits);
            DigHsbWriteCpldRegister(slot,DIGHSB_ATTEN_6C_RLY + CPLD_ADR_OFFSET(pin), attenBits);
            break;
        }
        shadow = DigHsbGetShadow(slot);
        shadow->SetAttenuation(pin,atten);
        status = STISTATUS_OK;
    }
    return status;
}

STISTATUS DigHsbSetGain (UINT slot, UINT pin, DIGHSB_GAIN_TYPE gain)
{

    STEPREG          regVal;
    STISTATUS        status = STISTATUS_ERROR;
    StiDigHsbShadow  *shadow;
    UINT              gateConnectBits = 0;

    if (pin == DIGHSB_CHAN_DUAL)
    {
        status = DigHsbSetGain(slot,DIGHSB_CHAN_1,gain);
        if (status == STISTATUS_OK)
            status = DigHsbSetGain(slot,DIGHSB_CHAN_2,gain);
        return status;
    }

    if (ValidDigHsbSlot(slot))
    {
        shadow = DigHsbGetShadow(slot);

        DIGHSB_CONN_TYPE currentConnection = shadow->GetConnection(pin);
        StiDigHsbBoard *board = DigHsbGetTestHeadBoard(slot);
        UINT ver = atoi(board->GetEEProm().GetBoardVersion());
        switch(currentConnection)
        {
            case DIGHSB_CONN_DUT_DIFF_A:
            case DIGHSB_CONN_DUT_DIFF_B:
            case DIGHSB_CONN_ABUS_DIFF:
            case DIGHSB_CONN_CALBUS_DIFF:
                gateConnectBits = DIGHSB_GAIN_IN_RLY_X1_IN_POS |
                                  DIGHSB_GAIN_IN_RLY_X1_IN_NEG |
                                  DIGHSB_GAIN_IN_RLY_X1_OFFSET_POS | DIGHSB_GAIN_IN_RLY_X1_OFFSET_NEG;
                break;
            case DIGHSB_CONN_DUT_SE_P_A:
            case DIGHSB_CONN_DUT_SE_P_B:
            case DIGHSB_CONN_ABUS_SE_P:
            case DIGHSB_CONN_CALBUS_SE_P:
                gateConnectBits =  DIGHSB_GAIN_IN_RLY_X1_IN_POS |
                                   DIGHSB_GAIN_IN_RLY_X1_OFFSET_POS | DIGHSB_GAIN_IN_RLY_X1_OFFSET_NEG;
                break;
            case DIGHSB_CONN_DUT_SE_N_A:
            case DIGHSB_CONN_DUT_SE_N_B:
            case DIGHSB_CONN_ABUS_SE_N:
            case DIGHSB_CONN_CALBUS_SE_N:
                gateConnectBits = DIGHSB_GAIN_IN_RLY_X1_IN_NEG |
                                  DIGHSB_GAIN_IN_RLY_X1_OFFSET_POS | DIGHSB_GAIN_IN_RLY_X1_OFFSET_NEG;
                break;
            case DIGHSB_CONN_DUT_A_AC_COUPLED:
            case DIGHSB_CONN_DUT_B_AC_COUPLED:
            case DIGHSB_CONN_ABUS_AC_COUPLED:
                    gateConnectBits = 0;
                    if(ver > 0)
                        gain = DIGHSB_GAIN_OFF;
                break;
        }
        regVal = 0;
        if(gain > DIGHSB_GAIN_OFF)
            regVal = gateConnectBits << ((gain-1)*4); // Shift bits for different gain
        DigHsbWriteCpldRegister(slot,DIGHSB_GAIN_IN_RLY + CPLD_ADR_OFFSET(pin), regVal);
        if(ver == 0)
            DigHsbWriteCpldRegister(slot,DIGHSB_GATE_ENABLE + CPLD_ADR_OFFSET(pin), DIGHSB_GATE_ENABLE_BITS_00[gain]);
        else
            DigHsbWriteCpldRegister(slot,DIGHSB_GATE_ENABLE + CPLD_ADR_OFFSET(pin), DIGHSB_GATE_ENABLE_BITS_01[gain]);
        DigHsbWriteCpldRegister(slot,DIGHSB_GAIN_OUT_RLY + CPLD_ADR_OFFSET(pin), DIGHSB_GAIN_OUT_BITS[gain]);
        shadow->SetGain(pin,gain);
        status = STISTATUS_OK;
    }
     return status;
}




STISTATUS DigHsbSetInputConnect (UINT slot, UINT pin, DIGHSB_CONN_TYPE connect, BOOL external_offset, BOOL keepOffsetMode )
{

static const STEPREG  DIGHSB_CONNECT_BITS[DIGHSB_CONN_MAX] = { 0x00, 0x01, 0x02, 0x03,0x03,0x08,
                                                               0x10, 0x18, 0x18,0x40, 0x80, 0xC0,
                                                               0xC0, 0x40, 0x80, 0xC0, 0xC0,0x40,
                                                               0x80, 0xC0,0x00, 0x00, 0x00,0x41,
                                                               0x82, 0xC3, 0x48, 0x90, 0xD8,0x41,
                                                               0x82, 0xC3,0x48, 0x90, 0xD8 };

static const STEPREG  DIGHSB_BYPASS_BITS[DIGHSB_CONN_MAX] = { 0x00, 0x00, 0x00, 0x00,DIGHSB_BYPASS_RLY_ALL,
                                                              0x00, 0x00, 0x00, DIGHSB_BYPASS_RLY_ALL,0x00,
                                                              0x00, 0x00, DIGHSB_BYPASS_RLY_ALL, 0x00, 0x00,
                                                              0x00, DIGHSB_BYPASS_RLY_ALL,0x00, 0x00,0x00,0x00,
                                                              0x00, 0x00,0x00, 0x00, 0x00, 0x00, 0x00, 0x00,0x00,
                                                              0x00, 0x00,0x00, 0x00, 0x00};

    STEPREG                   regVal;
    STISTATUS                 status;
    StiDigHsbShadow          *shadow;
    if (!ValidDigHsbSlot(slot) ||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_2,"DigHsbSetInputConnect",STR_IDX_PIN))
    {
        FuncErrorMessage ("DigHsbSetInputConnect");
        return STISTATUS_ERROR;
    }

    if (pin == DIGHSB_CHAN_DUAL)
    {
        status = DigHsbSetInputConnect(slot,DIGHSB_CHAN_1,connect,external_offset, keepOffsetMode );
        if (status == STISTATUS_OK)
            status = DigHsbSetInputConnect(slot,DIGHSB_CHAN_2,connect,external_offset, keepOffsetMode );
        return status;
    }

    if(external_offset)
        regVal = DIGHSB_CONNECT_BITS[connect];
    else
    {
        regVal = GetShadowedRegister(slot,DIGHSB_DUT_RLY + CPLD_ADR_OFFSET(pin)+ OFFSET(slot,0,DIGHSB_CPLD_NEW_FW_OFFSET));
        regVal &= (DIGHSB_DUT_RLY_REF_A | DIGHSB_DUT_RLY_REF_B); //leave the offset ref untouched
        regVal |= DIGHSB_CONNECT_BITS[connect];
    }
    DigHsbWriteCpldRegister(slot,DIGHSB_DUT_RLY + CPLD_ADR_OFFSET(pin), regVal);
    regVal = DIGHSB_BYPASS_BITS[connect];
    DigHsbWriteCpldRegister(slot,DIGHSB_BYPASS_RLY + CPLD_ADR_OFFSET(pin), regVal);
    status = DigHsbConnectABus(slot, pin, connect);
    if(status == STISTATUS_ERROR)
        return status;

    if(connect == DIGHSB_CONN_CALBUS_SE_P)
        status = DigHsbConnectCalBus(slot, pin, DIGHSB_CALBUS_SE_P);
    else if(connect == DIGHSB_CONN_CALBUS_SE_N)
        status = DigHsbConnectCalBus(slot, pin, DIGHSB_CALBUS_SE_N);
    else if(connect == DIGHSB_CONN_CALBUS_DIFF)
        status = DigHsbConnectCalBus(slot, pin, DIGHSB_CALBUS_DIFF);
    else if(connect == DIGHSB_CONN_NONE)
        status = DigHsbConnectCalBus(slot, pin, DIGHSB_CALBUS_NONE, false, keepOffsetMode );
    shadow = DigHsbGetShadow(slot);
    if(shadow)
    {
        shadow->SetConnection(pin,connect);
        shadow->SetAllGdtRelays(pin, DIGHSB_RELAY_OPEN);
        switch(connect)
        {
        case DIGHSB_CONN_DUT_SE_P_A:
            shadow->SetGdtRelay(pin, DIGHSB_DUT_P_A_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_COAX_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_POS_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_NEG_RELAY,DIGHSB_RELAY_CLOSE);
            break;
        case DIGHSB_CONN_DUT_SE_N_A:
            shadow->SetGdtRelay(pin, DIGHSB_DUT_N_A_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_COAX_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_POS_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_NEG_RELAY,DIGHSB_RELAY_CLOSE);
            break;
        case DIGHSB_CONN_DUT_DIFF_A:
        case DIGHSB_CONN_DUT_A_AC_COUPLED:
            shadow->SetGdtRelay(pin, DIGHSB_DUT_P_A_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_N_A_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_COAX_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_POS_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_NEG_RELAY,DIGHSB_RELAY_CLOSE);
            break;
        case DIGHSB_CONN_DUT_SE_P_B:
            shadow->SetGdtRelay(pin, DIGHSB_DUT_P_B_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_COAX_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_POS_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_NEG_RELAY,DIGHSB_RELAY_CLOSE);
            break;
        case DIGHSB_CONN_DUT_SE_N_B:
            shadow->SetGdtRelay(pin, DIGHSB_DUT_N_B_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_COAX_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_POS_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_NEG_RELAY,DIGHSB_RELAY_CLOSE);
            break;
        case DIGHSB_CONN_DUT_DIFF_B:
        case DIGHSB_CONN_DUT_B_AC_COUPLED:
            shadow->SetGdtRelay(pin, DIGHSB_DUT_P_B_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_N_B_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_COAX_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_POS_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_NEG_RELAY,DIGHSB_RELAY_CLOSE);
            break;
        case DIGHSB_CONN_ABUS_SE_P:
            shadow->SetGdtRelay(pin, DIGHSB_ABUS1_P_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_COAX_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_POS_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_NEG_RELAY,DIGHSB_RELAY_CLOSE);
            break;
        case DIGHSB_CONN_ABUS_SE_N:
            shadow->SetGdtRelay(pin, DIGHSB_ABUS3_N_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_COAX_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_POS_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_NEG_RELAY,DIGHSB_RELAY_CLOSE);
            break;
        case DIGHSB_CONN_ABUS_DIFF:
        case DIGHSB_CONN_ABUS_AC_COUPLED:
            shadow->SetGdtRelay(pin, DIGHSB_ABUS1_P_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_ABUS3_N_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_COAX_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_POS_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_NEG_RELAY,DIGHSB_RELAY_CLOSE);
            break;
        case DIGHSB_CONN_ABUS_SE_P_KELVIN:
            shadow->SetGdtRelay(pin, DIGHSB_ABUS1_P_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_ABUS2_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_COAX_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_POS_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_NEG_RELAY,DIGHSB_RELAY_CLOSE);
            break;
        case DIGHSB_CONN_ABUS_SE_N_KELVIN:
            shadow->SetGdtRelay(pin, DIGHSB_ABUS3_N_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_ABUS4_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_POS_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_NEG_RELAY,DIGHSB_RELAY_CLOSE);
            break;
        case DIGHSB_CONN_ABUS_DIFF_KELVIN:
        case DIGHSB_CONN_ABUS_AC_COUPLED_KELVIN:
            shadow->SetGdtRelay(pin, DIGHSB_ABUS1_P_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_ABUS2_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_ABUS3_N_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_ABUS4_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_COAX_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_POS_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_NEG_RELAY,DIGHSB_RELAY_CLOSE);
            break;
        case DIGHSB_CONN_DUT_SE_P_A_ABUS_1:
            shadow->SetGdtRelay(pin, DIGHSB_DUT_P_A_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_ABUS1_P_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_COAX_RELAY,DIGHSB_RELAY_CLOSE);
            break;
        case DIGHSB_CONN_DUT_SE_N_A_ABUS_3:
            shadow->SetGdtRelay(pin, DIGHSB_DUT_N_A_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_ABUS3_N_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_COAX_RELAY,DIGHSB_RELAY_CLOSE);
            break;
        case DIGHSB_CONN_DUT_DIFF_A_ABUS_1_3:
            shadow->SetGdtRelay(pin, DIGHSB_DUT_P_A_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_ABUS1_P_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_N_A_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_ABUS3_N_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_COAX_RELAY,DIGHSB_RELAY_CLOSE);
            break;
        case DIGHSB_CONN_DUT_SE_P_B_ABUS_1:
            shadow->SetGdtRelay(pin, DIGHSB_DUT_P_B_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_ABUS1_P_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_COAX_RELAY,DIGHSB_RELAY_CLOSE);
            break;
        case DIGHSB_CONN_DUT_SE_N_B_ABUS_3:
            shadow->SetGdtRelay(pin, DIGHSB_DUT_N_B_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_ABUS3_N_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_COAX_RELAY,DIGHSB_RELAY_CLOSE);
            break;
        case DIGHSB_CONN_DUT_DIFF_B_ABUS_1_3:
            shadow->SetGdtRelay(pin, DIGHSB_DUT_P_B_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_ABUS1_P_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_N_B_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_ABUS3_N_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_COAX_RELAY,DIGHSB_RELAY_CLOSE);
            break;
        case DIGHSB_CONN_DUT_SE_P_A_ABUS_1_KELVIN:
            shadow->SetGdtRelay(pin, DIGHSB_DUT_P_A_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_ABUS1_P_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_ABUS2_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_COAX_RELAY,DIGHSB_RELAY_CLOSE);
            break;
        case DIGHSB_CONN_DUT_SE_N_A_ABUS_3_KELVIN:
            shadow->SetAllGdtRelays(pin, DIGHSB_RELAY_OPEN);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_N_A_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_ABUS3_N_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_ABUS4_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_COAX_RELAY,DIGHSB_RELAY_CLOSE);
            break;
        case DIGHSB_CONN_DUT_DIFF_A_ABUS_1_3_KELVIN:
            shadow->SetGdtRelay(pin, DIGHSB_DUT_P_A_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_ABUS1_P_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_ABUS2_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_N_A_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_ABUS3_N_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_ABUS4_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_COAX_RELAY,DIGHSB_RELAY_CLOSE);
            break;  
        case DIGHSB_CONN_DUT_SE_P_B_ABUS_1_KELVIN:
            shadow->SetGdtRelay(pin, DIGHSB_DUT_P_B_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_ABUS1_P_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_ABUS2_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_COAX_RELAY,DIGHSB_RELAY_CLOSE);
            break;
        case DIGHSB_CONN_DUT_SE_N_B_ABUS_3_KELVIN:
            shadow->SetGdtRelay(pin, DIGHSB_DUT_N_B_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_ABUS3_N_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_ABUS4_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_COAX_RELAY,DIGHSB_RELAY_CLOSE);
            break;
        case DIGHSB_CONN_DUT_DIFF_B_ABUS_1_3_KELVIN:
            shadow->SetGdtRelay(pin, DIGHSB_DUT_P_B_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_ABUS1_P_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_ABUS2_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_N_B_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_ABUS3_N_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_ABUS4_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_COAX_RELAY,DIGHSB_RELAY_CLOSE);
            break;
        case DIGHSB_CONN_COAX_SYS:
            shadow->SetGdtRelay(pin, DIGHSB_SYS_COAX_RELAY,DIGHSB_RELAY_CLOSE); 
            shadow->SetGdtRelay(pin, DIGHSB_DUT_POS_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_NEG_RELAY,DIGHSB_RELAY_CLOSE);
            break;
        case DIGHSB_CONN_COAX_USER:
            shadow->SetGdtRelay(pin, DIGHSB_USER_COAX_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_POS_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_NEG_RELAY,DIGHSB_RELAY_CLOSE);
            break;
        case DIGHSB_CONN_COAX_CAL:
            shadow->SetGdtRelay(pin, DIGHSB_CAL_COAX_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_POS_RELAY,DIGHSB_RELAY_CLOSE);
            shadow->SetGdtRelay(pin, DIGHSB_DUT_NEG_RELAY,DIGHSB_RELAY_CLOSE);
            break;
        default:
            shadow->SetAllGdtRelays(pin, DIGHSB_RELAY_OPEN);
        }
    }
    if(external_offset)
    {
        DIGHSB_OFFSET_TYPE offset;
        if (connect <= DIGHSB_CONN_DUT_A_AC_COUPLED)
            offset = DIGHSB_OFFSET_DUT_A;
        else if (connect <= DIGHSB_CONN_DUT_B_AC_COUPLED)
            offset = DIGHSB_OFFSET_DUT_B;
        else
        {
            DigHsbDriverError("DigHsbSetOffsetReference()","DIGHSB Slot %d, Pin %d Invalid Offset Request, Default to GND.",slot,pin);
            offset = DIGHSB_OFFSET_GND;
        }
        status = DigHsbSetOffsetReference(slot, pin, offset,0.0);
    }
    DigHsbSetCompensationDac(slot, pin, DIGHSB_COMPDAC_P);
    DigHsbSetCompensationDac(slot, pin, DIGHSB_COMPDAC_M);

    return status;
}

STISTATUS DigHsbConnectABus (UINT slot, UINT pin, DIGHSB_CONN_TYPE connect)
{
static const STEPREG  DIGHSB_ABUS_CONNECT_BITS[DIGHSB_CONN_MAX] = { 0x0, 0x0, 0x0, 0x0,0x0,0x0, 0x0, 0x0, 0x0,
                                                                    0x1, 0x2, 0x3, 0x3,0x1, 0x2, 0x3, 0x3,0x0,
                                                                    0x0, 0x0,0x0, 0x0, 0x0,0x1, 0x2, 0x3, 0x1,
                                                                    0x2, 0x3,0x1, 0x2, 0x3,0x1, 0x2, 0x3 };

static const STEPREG  DIGHSB_ABUS_SENSE_BITS[DIGHSB_CONN_MAX] =   { 0x0, 0x0, 0x0, 0x0,0x0,0x0, 0x0, 0x0, 0x0,
                                                                    0x0, 0x0, 0x0, 0x0,0x1, 0x2, 0x3, 0x3,0x0,
                                                                    0x0, 0x0,0x0, 0x0, 0x0,0x0, 0x0, 0x0, 0x0,
                                                                    0x0, 0x0,0x1, 0x2, 0x3,0x1, 0x2, 0x3 };

    STEPREG     calBusMask   = DIGHSB_ABUS_CAL_RLY_FL_NEG |
                               DIGHSB_ABUS_CAL_RLY_FH_NEG |
                               DIGHSB_ABUS_CAL_RLY_FH_POS;             //Don't change Cal Relays
    STEPREG     calSenseMask = DIGHSB_AC_SENSE_RLY_CAL_FL_GND |
                               DIGHSB_AC_SENSE_RLY_CAL_SL_FL  |
                               DIGHSB_AC_SENSE_RLY_CAL_SH_FH;         //Don't change Cal Relays
    STEPREG     regVal;
    STISTATUS   status;

    if (!ValidDigHsbSlot(slot) ||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_2,"DigHsbConnectABus",STR_IDX_PIN)||
        !DigHsbValueInRange((DIGHSB_CONN_TYPE)connect, DIGHSB_CONN_NONE, DIGHSB_CONN_MAX,"DigHsbConnectABus",STR_IDX_CONN))
    {
        FuncErrorMessage ("DigHsbConnectABus");
        return STISTATUS_ERROR;
    }

   // Close all Cal bus / analog bus relays on the X_Adaptor (for PHX system)
    CloseALLPhxAdaptorRly (slot);

    if (pin == DIGHSB_CHAN_DUAL)
    {
        status = DigHsbConnectABus(slot,DIGHSB_CHAN_1,connect);
        if (status == STISTATUS_OK)
            status = DigHsbConnectABus(slot,DIGHSB_CHAN_2,connect);
        return status;
    }

    regVal = DIGHSB_ABUS_CONNECT_BITS[DIGHSB_CONN_NONE];
    if(connect != DIGHSB_CONN_NONE)
    {
        regVal = GetShadowedRegister(slot,DIGHSB_ABUS_CAL_RLY + CPLD_ADR_OFFSET(pin)+ OFFSET(slot,0,DIGHSB_CPLD_NEW_FW_OFFSET));
        regVal &= calBusMask;
        regVal |= DIGHSB_ABUS_CONNECT_BITS[connect];
    }
    DigHsbWriteCpldRegister(slot,DIGHSB_ABUS_CAL_RLY + CPLD_ADR_OFFSET(pin), regVal);

    regVal = DIGHSB_ABUS_SENSE_BITS[DIGHSB_CONN_NONE];
    if(connect != DIGHSB_CONN_NONE)
    {
        regVal = GetShadowedRegister(slot,DIGHSB_AC_SENSE_RLY+ OFFSET(slot,0,DIGHSB_CPLD_NEW_FW_OFFSET));
        regVal &= calSenseMask;
        regVal |= DIGHSB_ABUS_SENSE_BITS[connect];
    }
    DigHsbWriteCpldRegister(slot,DIGHSB_AC_SENSE_RLY , regVal);
    StiDigHsbShadow *shadow = DigHsbGetShadow(slot);
    if(shadow)
        shadow->SetConnection(pin,connect);

    return STISTATUS_OK;
}

STISTATUS DigHsbConnectOffsetDacABus (UINT slot, UINT pin)
{

    STISTATUS   status = STISTATUS_OK;
    STEPREG     regVal;

    if (!ValidDigHsbSlot(slot) ||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_2,"DigHsbConnectOffsetDacABus",STR_IDX_PIN))
    {
        FuncErrorMessage ("DigHsbConnectOffsetDacABus");
        return STISTATUS_ERROR;
    }

    // Close all Cal bus / analog bus relays on the X_Adaptor (for PHX system)
    CloseALLPhxAdaptorRly (slot);
 
    if (pin == DIGHSB_CHAN_DUAL)
    {
        status = DigHsbConnectOffsetDacABus(slot,DIGHSB_CHAN_1);
        if (status == STISTATUS_OK)
            status = DigHsbConnectOffsetDacABus(slot,DIGHSB_CHAN_2);
        return status;
    }
    //safely connect OffsetDAC
    status = DigHsbSetOffsetReference(slot, pin, DIGHSB_OFFSET_DAC, 0.0);
    if(status != STISTATUS_OK)
        return status;
    regVal = GetShadowedRegister(slot, DIGHSB_MEAS_OFFSET_RLY + CPLD_ADR_OFFSET(pin)+ OFFSET(slot,0,DIGHSB_CPLD_NEW_FW_OFFSET)); //K53,K139
    regVal |= DIGHSB_MEAS_OFFSET_RLY_ABUS;
    DigHsbWriteCpldRegister(slot, DIGHSB_MEAS_OFFSET_RLY + CPLD_ADR_OFFSET(pin), regVal); //K47,K130
    if(pin == DIGHSB_CHAN_1)
        DigHsbWriteCpldRegister(slot, DIGHSB_AC_SENSE_RLY , DIGHSB_AC_SENSE_RLY_ABUS2_ABUS1); //K135
    else
        DigHsbWriteCpldRegister(slot, DIGHSB_AC_SENSE_RLY , DIGHSB_AC_SENSE_RLY_ABUS4_ABUS3); //K43

    return status;
}

STISTATUS DigHsbDisconnectOffsetDacABus (UINT slot, UINT pin)
{

    STISTATUS   status = STISTATUS_OK;
    STEPREG     regVal;

    if (!ValidDigHsbSlot(slot) ||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_2,"DigHsbDisconnectOffsetDacABus",STR_IDX_PIN))
    {
        FuncErrorMessage ("DigHsbDisconnectOffsetDacABus");
        return STISTATUS_ERROR;
    }
    // Close all Cal bus / analog bus relays on the X_Adaptor (for PHX system)
    CloseALLPhxAdaptorRly (slot);

    if (pin == DIGHSB_CHAN_DUAL)
    {
        status = DigHsbDisconnectOffsetDacABus(slot,DIGHSB_CHAN_1);
        if (status == STISTATUS_OK)
            status = DigHsbDisconnectOffsetDacABus(slot,DIGHSB_CHAN_2);
        return status;
    }
    //safely connect OffsetDAC
    status = DigHsbSetOffsetReference(slot, pin, DIGHSB_OFFSET_NONE, 0.0); //Open K53, K139, K47, K130
    if(status != STISTATUS_OK)
        return status;
    regVal = GetShadowedRegister(slot, DIGHSB_AC_SENSE_RLY + CPLD_ADR_OFFSET(pin)+ OFFSET(slot,0,DIGHSB_CPLD_NEW_FW_OFFSET));
    if(pin == DIGHSB_CHAN_1)
        regVal &= ~DIGHSB_AC_SENSE_RLY_ABUS2_ABUS1;//Open K135
    else
        regVal &= ~DIGHSB_AC_SENSE_RLY_ABUS4_ABUS3;//K43

    DigHsbWriteCpldRegister(slot, DIGHSB_AC_SENSE_RLY + CPLD_ADR_OFFSET(pin), regVal);

    return status;
}

STISTATUS DigHsbConnectCalBus (UINT slot, UINT pin, DIGHSB_CALBUS_CONN_TYPE connect, BOOL keepABusConnected, BOOL keepOffsetMode )
{
static const STEPREG  DIGHSB_CAL_CONNECT_BITS[DIGHSB_CALBUS_MAX] = { 0x0, 0x5, 0xA, 0x15,0x0,
                                                                     0x0, 0x0,0x4, 0x8, 0x14, 0x5};

static const STEPREG  DIGHSB_CAL_SENSE_BITS[DIGHSB_CALBUS_MAX] =   { 0x0, 0x10, 0x10, 0x10,0x0,0x0,
                                                                     0x0, 0x11, 0x11, 0x0C, 0x10};


    STEPREG     aBusMask      = DIGHSB_ABUS_CAL_RLY_ABUS1_POS | DIGHSB_ABUS_CAL_RLY_ABUS3_NEG;     //Don't change ABUS Relays
    STEPREG     aBusSenseMask = DIGHSB_AC_SENSE_RLY_ABUS2_ABUS1 | DIGHSB_AC_SENSE_RLY_ABUS4_ABUS3; //Don't change ABUS Relays
    STEPREG     regValTmp;
    STEPREG     regVal = 0;
    STISTATUS   status = STISTATUS_ERROR;


    if (!ValidDigHsbSlot(slot)||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_2,"DigHsbConnectCalBus",STR_IDX_PIN)||
        !DigHsbValueInRange((DIGHSB_CALBUS_CONN_TYPE)connect, DIGHSB_CALBUS_NONE, DIGHSB_CALBUS_MAX,"DigHsbConnectCalBus",STR_IDX_CONN))
    {
        FuncErrorMessage ("DigHsbConnectCalBus");
        return STISTATUS_ERROR;
    }
    // Close all Cal bus / analog bus relays on the X_Adaptor (for PHX system)
    CloseALLPhxAdaptorRly (slot);

    if (pin == DIGHSB_CHAN_DUAL)
    {
        status = DigHsbConnectCalBus(slot,DIGHSB_CHAN_1,connect, false, keepOffsetMode );
        if (status == STISTATUS_OK)
            status = DigHsbConnectCalBus(slot,DIGHSB_CHAN_2,connect, false, keepOffsetMode );
        return status;
    }

    if(connect == DIGHSB_CALBUS_OFFSET_DAC)
    {
        status = DigHsbSetOffsetReference(slot, pin, DIGHSB_OFFSET_DAC, 0); //Connect DAC Ref - K53, K139
        if(status == STISTATUS_ERROR)
            return status;
        regValTmp = GetShadowedRegister(slot,DIGHSB_MEAS_OFFSET_RLY + CPLD_ADR_OFFSET(pin)+ OFFSET(slot,0,DIGHSB_CPLD_NEW_FW_OFFSET));
        regValTmp |= DIGHSB_MEAS_OFFSET_RLY_ABUS; //K47,K130
        DigHsbWriteCpldRegister(slot, DIGHSB_MEAS_OFFSET_RLY + CPLD_ADR_OFFSET(pin), regValTmp);
        if(pin == DIGHSB_CHAN_2)
            regVal = DIGHSB_ABUS_CAL_RLY_ABUS3_NEG | DIGHSB_ABUS_CAL_RLY_FH_NEG; //K106 , K108

    }
    else if(connect == DIGHSB_CALBUS_NONE)
    {
        StiDigHsbShadow  *shadow =  DigHsbGetShadow(slot);
        DIGHSB_OFFSET_TYPE currentOffsetRef = shadow->GetReference(pin);
		if ( ! keepOffsetMode )
		{
        if(currentOffsetRef != DIGHSB_OFFSET_NONE)
        {
            status = DigHsbSetOffsetReference(slot, pin, DIGHSB_OFFSET_NONE, 0); //Disconnect DAC Ref
            if(status == STISTATUS_ERROR)
				{
					return status;
				}
			}
        }
    }
    if(keepABusConnected)
    {
        regValTmp = GetShadowedRegister(slot,DIGHSB_ABUS_CAL_RLY + CPLD_ADR_OFFSET(pin)+ OFFSET(slot,0,DIGHSB_CPLD_NEW_FW_OFFSET));
        regValTmp &= aBusMask;
        regVal |= regValTmp;
    }
    if(!(connect == DIGHSB_CALBUS_OFFSET_DAC && pin == DIGHSB_CHAN_2))
        regVal |= DIGHSB_CAL_CONNECT_BITS[connect];
    DigHsbWriteCpldRegister(slot,DIGHSB_ABUS_CAL_RLY + CPLD_ADR_OFFSET(pin), regVal);
    regVal = 0;
    if(keepABusConnected)
    {
        regVal = GetShadowedRegister(slot,DIGHSB_AC_SENSE_RLY + CPLD_ADR_OFFSET(pin)+ OFFSET(slot,0,DIGHSB_CPLD_NEW_FW_OFFSET));
        regVal &= aBusSenseMask;
    }
    regVal |= DIGHSB_CAL_SENSE_BITS[connect];
    DigHsbWriteCpldRegister(slot,DIGHSB_AC_SENSE_RLY, regVal);

    return STISTATUS_OK;
}

STISTATUS DigHsbConnectDUTToGnd (UINT slot, UINT pin, DIGHSB_CONN_TYPE connect)
{

    STISTATUS   status = STISTATUS_ERROR;
    STEPREG     regVal;

    if (!ValidDigHsbSlot(slot) ||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_2,"DigHsbConnectDUTToGnd",STR_IDX_PIN)||
        !DigHsbValueInRange((DIGHSB_CONN_TYPE)connect, DIGHSB_CONN_NONE, DIGHSB_CONN_MAX,"DigHsbConnectDUTToGnd",STR_IDX_CONN))
    {
        FuncErrorMessage ("DigHsbConnectDUTToGnd");
        return status;
    }
    // Close all Cal bus / analog bus relays on the X_Adaptor (for PHX system)
    CloseALLPhxAdaptorRly (slot);

    if (pin == DIGHSB_CHAN_DUAL)
    {
        status = DigHsbConnectDUTToGnd(slot,DIGHSB_CHAN_1,connect);
        if (status == STISTATUS_OK)
            status = DigHsbConnectDUTToGnd(slot,DIGHSB_CHAN_2,connect);
        return status;
    }

    if((connect == DIGHSB_CONN_DUT_SE_N_A) ||(connect == DIGHSB_CONN_DUT_SE_N_B))
    {
        DigHsbWriteCpldRegister(slot,DIGHSB_DUT_RLY + CPLD_ADR_OFFSET(pin), DIGHSB_DUT_RLY_ACBUS_NEG);           //K35, K120
        DigHsbWriteCpldRegister(slot,DIGHSB_ABUS_CAL_RLY + CPLD_ADR_OFFSET(pin), DIGHSB_ABUS_CAL_RLY_FL_NEG);    //K24, K119
        DigHsbWriteCpldRegister(slot,DIGHSB_AC_SENSE_RLY + CPLD_ADR_OFFSET(pin), DIGHSB_AC_SENSE_RLY_CAL_FL_GND);//K138
        StiDigHsbShadow *shadow = DigHsbGetShadow(slot);
        if(shadow)
            shadow->SetConnection(pin,DIGHSB_CONN_NONE);
    }
    else if((connect == DIGHSB_CONN_DUT_SE_P_A) ||(connect == DIGHSB_CONN_DUT_SE_P_B))
    {
        DigHsbWriteCpldRegister(slot,DIGHSB_DUT_RLY + CPLD_ADR_OFFSET(pin), DIGHSB_DUT_RLY_ACBUS_POS); //K8, K92
        regVal = DIGHSB_ABUS_CAL_RLY_FL_NEG|DIGHSB_ABUS_CAL_RLY_FH_NEG|DIGHSB_ABUS_CAL_RLY_FH_POS;
        DigHsbWriteCpldRegister(slot,DIGHSB_ABUS_CAL_RLY + CPLD_ADR_OFFSET(pin), regVal);//K18,K101,K26,K108,K24,K119
        DigHsbWriteCpldRegister(slot,DIGHSB_AC_SENSE_RLY + CPLD_ADR_OFFSET(pin), DIGHSB_AC_SENSE_RLY_CAL_FL_GND);//K138
        StiDigHsbShadow *shadow = DigHsbGetShadow(slot);
        if(shadow)
            shadow->SetConnection(pin,DIGHSB_CONN_NONE);
    }
    else if((connect == DIGHSB_CONN_DUT_DIFF_A) ||(connect == DIGHSB_CONN_DUT_DIFF_B))
    {
        DigHsbWriteCpldRegister(slot,DIGHSB_DUT_RLY + CPLD_ADR_OFFSET(pin), DIGHSB_DUT_RLY_ACBUS_NEG | DIGHSB_DUT_RLY_ACBUS_POS);//K35, K120, K8, K92
        regVal = DIGHSB_ABUS_CAL_RLY_FL_NEG|DIGHSB_ABUS_CAL_RLY_FH_NEG|DIGHSB_ABUS_CAL_RLY_FH_POS;//K18,K101,K26,K108,K24,K119
        DigHsbWriteCpldRegister(slot,DIGHSB_ABUS_CAL_RLY + CPLD_ADR_OFFSET(pin), regVal);
        DigHsbWriteCpldRegister(slot,DIGHSB_AC_SENSE_RLY + CPLD_ADR_OFFSET(pin), DIGHSB_AC_SENSE_RLY_CAL_FL_GND);//K138
        StiDigHsbShadow *shadow = DigHsbGetShadow(slot);
        if(shadow)
            shadow->SetConnection(pin,DIGHSB_CONN_NONE);
    }
    else if(connect == DIGHSB_CONN_NONE)
    {
        DigHsbWriteCpldRegister(slot,DIGHSB_DUT_RLY + CPLD_ADR_OFFSET(pin), 0x0);
        DigHsbWriteCpldRegister(slot,DIGHSB_ABUS_CAL_RLY + CPLD_ADR_OFFSET(pin), 0x0);
        DigHsbWriteCpldRegister(slot,DIGHSB_AC_SENSE_RLY + CPLD_ADR_OFFSET(pin), 0x0);
        StiDigHsbShadow *shadow = DigHsbGetShadow(slot);
        if(shadow)
            shadow->SetConnection(pin,DIGHSB_CONN_NONE);
    }

    return STISTATUS_OK;
}

STISTATUS DigHsbSetOffsetDac (UINT slot, UINT pin, float value)
{
    STISTATUS               status = STISTATUS_ERROR;
    CCV_STATE               calState;
    StiDigHsbBoard          *board;
    DIGHSB_CAL_TYPE         calType;
    StiDigHsbCalibration    *calibration;
    StiDigHsbShadow         *shadow;
    //UINT                    adrOffset = 0;

    if (pin == DIGHSB_CHAN_DUAL)
    {
        status = DigHsbSetOffsetDac(slot,DIGHSB_CHAN_1,value);
        if (status == STISTATUS_OK)
            status = DigHsbSetOffsetDac(slot,DIGHSB_CHAN_2,value);
        return status;
    }

    //if (pin == DIGHSB_CHAN_2)
        //adrOffset = DIGHSB_CPLD_ADR_OFFSET;

    if (ValidDigHsbSlot(slot))
    {

        /*
        if (value > 5.0 - DAC_LSB )
            value = 5.0 - DAC_LSB;
        else if (value < -5.0 )
            value = -5.0;
        bits = (STEPREG)((1 + value/5.0) * 32768);
         */

        board = DigHsbGetTestHeadBoard(slot);
        if(board == NULL)
            return status;
        calType = board->GetCalType(pin);

        calState = board->GetCalibrated();
        if(calType == DIGHSB_ACTUAL_CAL && calState == CCV_PASSED)
            calibration = GetCalibration(slot);
        else
            calibration = GetNominalCalibration(slot);
        if(calibration == NULL)
        {
            DigHsbDriverError("DigHsbSetOffsetDac","DIGHSB Slot %d, Pin %d Internal Error - Cannot get cal pointer",slot,pin);
            return status;
        }

        STEPREG bits = calibration->CalculateOffsetDacCode(pin, value);
        DigHsbSetOffsetDacBits ( slot, pin, bits);
        shadow = DigHsbGetShadow(slot);
        shadow->SetOffsetDac(pin,value);
        status = STISTATUS_OK;
    }
    return status;
}

STISTATUS DigHsbSetOffsetDacBits (UINT slot, UINT pin, STEPREG bits)
{
    STISTATUS         status = STISTATUS_ERROR;
    StiDigHsbShadow   *shadow;

    if (pin == DIGHSB_CHAN_DUAL)
    {
        status = DigHsbSetOffsetDacBits(slot,DIGHSB_CHAN_1,bits);
        if (status == STISTATUS_OK)
            status = DigHsbSetOffsetDacBits(slot,DIGHSB_CHAN_2,bits);
        return status;
    }

    if (ValidDigHsbSlot(slot))
    {
        DigHsbWriteCpldRegister(slot,DIGHSB_OFFSET_DAC_REG + CPLD_ADR_OFFSET(pin), bits);
        shadow = DigHsbGetShadow(slot);
        shadow->SetOffsetDacBits(pin,bits);
        status = STISTATUS_OK;
    }
    return status;
}

STISTATUS DigHsbSetCompensationDacBits (UINT slot, UINT pin, DIGHSB_COMPDAC_TYPE dac, STEPREG bits)
{
    STISTATUS          status = STISTATUS_ERROR;
    StiDigHsbShadow    *shadow;
    UINT               dacAdr = 0;

    if (pin == DIGHSB_CHAN_DUAL)
    {
        status = DigHsbSetCompensationDacBits(slot,DIGHSB_CHAN_1,dac, bits);
        if (status == STISTATUS_OK)
            status = DigHsbSetCompensationDacBits(slot,DIGHSB_CHAN_2,dac, bits);
        return status;
    }

    if (ValidDigHsbSlot(slot))
    {
         if (dac == DIGHSB_COMPDAC_P)
            dacAdr =   DIGHSB_COMP_DAC_P_REG;
         else
            dacAdr =   DIGHSB_COMP_DAC_N_REG;

        DigHsbWriteCpldRegister(slot,dacAdr + CPLD_ADR_OFFSET(pin), bits);
        shadow = DigHsbGetShadow(slot);
        shadow->SetCompDacBits(pin,dac,bits);
        status = STISTATUS_OK;
    }
    return status;
}
STISTATUS DigHsbSetFilterInputConnect (UINT slot, UINT pin, DIGHSB_CONN_TYPE connect)
{
    STISTATUS           status;
    UINT                connectBits = 0;
    StiDigHsbShadow    *shadow;

    if (!ValidDigHsbSlot(slot) ||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_2,"DigHsbSetFilterInputConnect",STR_IDX_PIN)||
        !DigHsbValueInRange((DIGHSB_CONN_TYPE)connect, DIGHSB_CONN_NONE, DIGHSB_CONN_MAX,"DigHsbSetFilterInputConnect",STR_IDX_CONN))
    {
        FuncErrorMessage ("DigHsbSetFilterInputConnect");
        return STISTATUS_ERROR;
    }


    if (pin == DIGHSB_CHAN_DUAL)
    {
        status = DigHsbSetFilterInputConnect(slot,DIGHSB_CHAN_1,connect);
        if (status == STISTATUS_OK)
            status = DigHsbSetFilterInputConnect(slot,DIGHSB_CHAN_2,connect);
        return status;
    }

      switch(connect)
        {
            case DIGHSB_CONN_DUT_DIFF_A:
            case DIGHSB_CONN_DUT_DIFF_B:
            case DIGHSB_CONN_ABUS_DIFF:
            case DIGHSB_CONN_CALBUS_DIFF:
            case DIGHSB_CONN_DUT_SE_P_A:
            case DIGHSB_CONN_DUT_SE_P_B:
            case DIGHSB_CONN_ABUS_SE_P:
            case DIGHSB_CONN_CALBUS_SE_P:
            case DIGHSB_CONN_DUT_SE_N_A:
            case DIGHSB_CONN_DUT_SE_N_B:
            case DIGHSB_CONN_ABUS_SE_N:
            case DIGHSB_CONN_CALBUS_SE_N:
                connectBits = DIGHSB_FILTER_IN_RLY_DIFF_AMP_POS | DIGHSB_FILTER_IN_RLY_DIFF_AMP_NEG;
                break;
            case DIGHSB_CONN_COAX_SYS:
                connectBits = DIGHSB_FILTER_IN_RLY_SYS_POS |
                              DIGHSB_FILTER_IN_RLY_SYS_NEG |
                              DIGHSB_FILTER_IN_RLY_COAX_SEL_POS|
                              DIGHSB_FILTER_IN_RLY_COAX_SEL_NEG;
                break;
            case DIGHSB_CONN_COAX_USER:
                connectBits = DIGHSB_FILTER_IN_RLY_USER_POS|
                              DIGHSB_FILTER_IN_RLY_USER_NEG|
                              DIGHSB_FILTER_IN_RLY_COAX_SEL_POS|
                              DIGHSB_FILTER_IN_RLY_COAX_SEL_NEG;
                break;
            case DIGHSB_CONN_COAX_CAL:
                connectBits = DIGHSB_FILTER_IN_RLY_CAL_COAX_POS|
                              DIGHSB_FILTER_IN_RLY_CAL_COAX_NEG;
                break;
            case DIGHSB_CONN_DUT_SE_P_A_ABUS_1:     // loop-thru, no connect to ADC
            case DIGHSB_CONN_DUT_SE_N_A_ABUS_3:
            case DIGHSB_CONN_DUT_DIFF_A_ABUS_1_3:
            case DIGHSB_CONN_DUT_SE_P_B_ABUS_1:
            case DIGHSB_CONN_DUT_SE_N_B_ABUS_3:
            case DIGHSB_CONN_DUT_DIFF_B_ABUS_1_3:
                connectBits = 0;
                break;
        }
        if(connect == DIGHSB_CONN_COAX_CAL)
        {
            shadow = DigHsbGetShadow(slot);
            if(pin == DIGHSB_CHAN_1)
            {
                DigHsbWriteCpldRegister(slot,DIGHSB_FILTER_IN_RLY + CPLD_ADR_OFFSET(DIGHSB_CHAN_2), 0); //open chan 2 coax cal path
                shadow->SetConnection(DIGHSB_CHAN_2, DIGHSB_CONN_NONE);
            }
            else
            {
                DigHsbWriteCpldRegister(slot,DIGHSB_FILTER_IN_RLY + CPLD_ADR_OFFSET(DIGHSB_CHAN_1), 0); //open chan 1 coax cal path
                shadow->SetConnection(DIGHSB_CHAN_1, DIGHSB_CONN_NONE);
            }
        }
        DigHsbWriteCpldRegister(slot,DIGHSB_FILTER_IN_RLY + CPLD_ADR_OFFSET(pin), connectBits);

     return STISTATUS_OK;
}

STISTATUS DigHsbSetClkDividers(UINT slot,UINT vcoDivider,UINT clkDivider)
{
    STISTATUS   status = STISTATUS_OK;
    UINT clkBits = 0x0;
    if (clkDivider == 1)
        clkBits = 0x0;
    else if (clkDivider == 2)
        clkBits = 0x4;
    else if (clkDivider == 4)
        clkBits = 0x5;
    else if (clkDivider == 8)
        clkBits = 0x6;
    else if (clkDivider == 16)
        clkBits = 0x7;
    else
    {
        FuncErrorMessage ("DigHsbSetClkDividers");
        return STISTATUS_ERROR;
    }

    UINT vcoBits = 0x0;
    if (vcoDivider == 4)
        vcoBits = 0x5;
    else if (vcoDivider == 5)
        vcoBits = 0x7;
    else if (vcoDivider == 6)
        vcoBits = 0x4;
    else if (vcoDivider == 7)
        vcoBits = 0x6;
    else if (vcoDivider == 8)
        vcoBits = 0x0;
    else if (vcoDivider == 9)
        vcoBits = 0x2;
    else
    {
        FuncErrorMessage ("DigHsbSetClkDividers");
        return STISTATUS_ERROR;
    }
    UINT bits = clkBits | (vcoBits << 3 );
    DigHsbWriteCpldRegister(slot, DIGHSB_CLK_DIV, bits);
    StiDigHsbShadow *shadow = DigHsbGetShadow(slot);
    if(shadow)
    {
        shadow->SetClkDivider(clkDivider);
        shadow->SetVcoDivider(vcoDivider);
    }
    return status;

}

STISTATUS DigHsbSetDDS(UINT slot,DIGHSB_DDS dds,unsigned64 tuningWord)
{
    STISTATUS  status = STISTATUS_OK;
    STEPREG    ddsReg1,ddsReg2,ddsReg3,ddsReg4;

    ddsReg1 = (STEPREG)(tuningWord & 0xffff);
    ddsReg2 = (STEPREG)((tuningWord >> 16 & 0xffff));
    ddsReg3 = (STEPREG)((tuningWord >> 32 & 0xffff));
    ddsReg4 = (STEPREG)((tuningWord >> 48 & 0xffff));
     if (dds == DIGHSB_FREQ_DDS)
    {
        WriteRegister(slot,DIGHSB_FR_DDS_DATA1+ OFFSET(slot,0,DIGHSB_FR_DDS_NEW_FW_OFFSET), ddsReg1);
        WriteRegister(slot,DIGHSB_FR_DDS_DATA2+ OFFSET(slot,0,DIGHSB_FR_DDS_NEW_FW_OFFSET), ddsReg2);
        WriteRegister(slot,DIGHSB_FR_DDS_DATA3+ OFFSET(slot,0,DIGHSB_FR_DDS_NEW_FW_OFFSET), ddsReg3);
        WriteRegister(slot,DIGHSB_FR_DDS_DATA4+ OFFSET(slot,0,DIGHSB_FR_DDS_NEW_FW_OFFSET), ddsReg4);
        WriteRegister(slot,DIGHSB_FR_DDS_INST+ OFFSET(slot,0,DIGHSB_FR_DDS_NEW_FW_OFFSET),0x6);
        WaitWithSlotWrite(100, slot);//  wait 100us   

        WriteRegister(slot,DIGHSB_FR_DDS_IOUPD+ OFFSET(slot,0,DIGHSB_FR_DDS_NEW_FW_OFFSET),0x0);
    }
    else if (dds == DIGHSB_DIV_DDS)
    {
        WriteRegister(slot,DIGHSB_DIV_DDS_DATA1+ OFFSET(slot,0,DIGHSB_DIV_DDS_NEW_FW_OFFSET), ddsReg1);
        WriteRegister(slot,DIGHSB_DIV_DDS_DATA2+ OFFSET(slot,0,DIGHSB_DIV_DDS_NEW_FW_OFFSET), ddsReg2);
        WriteRegister(slot,DIGHSB_DIV_DDS_DATA3+ OFFSET(slot,0,DIGHSB_DIV_DDS_NEW_FW_OFFSET), ddsReg3);
        WriteRegister(slot,DIGHSB_DIV_DDS_DATA4+ OFFSET(slot,0,DIGHSB_DIV_DDS_NEW_FW_OFFSET), ddsReg4);
        WriteRegister(slot,DIGHSB_DIV_DDS_INST+ OFFSET(slot,0,DIGHSB_DIV_DDS_NEW_FW_OFFSET),0x6);
        WaitWithSlotWrite(100, slot);//  wait 100us   
        WriteRegister(slot,DIGHSB_DIV_DDS_IOUPD+ OFFSET(slot,0,DIGHSB_DIV_DDS_NEW_FW_OFFSET),0x0);
    }
    return status;
}


STISTATUS DigHsbSet10MHzClock(UINT slot,DIGHSB_10MHZ_CLK clk)
{
    STISTATUS   status = STISTATUS_OK;
    DigHsbWriteCpldRegister(slot, DIGHSB_10MHZ_SEL, clk);
    return status;
}

float DigHsbReadADC(UINT slot,UINT pin)
{
    USHORT      data;
    float       value;

    ReadRegister(slot,GETREG(slot,DIGHSB_DSP_ADC_DATA,DIGHSB_DSPDAT_ADC)+OFFSET(slot,MEM_ADR_OFFSET(pin),DSPDAT_ADR_OFFSET(pin)), &data);
    value = (float) NormalizeADCPoint (slot, (data << 16));
    return value;
}

USHORT DigHsbReadADCBits(UINT slot,UINT pin)
{
    USHORT      data;

    ReadRegister(slot,GETREG(slot,DIGHSB_DSP_ADC_DATA,DIGHSB_DSPDAT_ADC)+OFFSET(slot,MEM_ADR_OFFSET(pin),DSPDAT_ADR_OFFSET(pin)), &data);

    return data;
}

STISTATUS DigHsbCloseRelay(UINT slot, UINT pin, STEPREG rlyControlReg, STEPREG relayBits)
{
    STISTATUS   status = STISTATUS_ERROR;
    STEPREG     regVal;

     if (ValidDigHsbSlot(slot) &&
         DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_2,"DigHsbCloseRelay",STR_IDX_PIN))
    {
        if(rlyControlReg < 512)
        {
            regVal = GetShadowedRegister(slot, rlyControlReg + CPLD_ADR_OFFSET(pin)+ OFFSET(slot,0,DIGHSB_CPLD_NEW_FW_OFFSET));
            regVal |= relayBits;
            DigHsbWriteCpldRegister(slot, rlyControlReg + CPLD_ADR_OFFSET(pin), regVal);
            status = STISTATUS_OK;
        }
        CloseALLPhxAdaptorRly (slot);//Close Abus and Cbus relays on the X_Adaptor(for PHX system)
    }
    return status;
}

STISTATUS DigHsbOpenRelay(UINT slot, UINT pin, STEPREG rlyControlReg, STEPREG relayBits)
{
    STISTATUS   status = STISTATUS_ERROR;
    STEPREG     regVal;

     if (ValidDigHsbSlot(slot) &&
         DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_2,"DigHsbCloseRelay",STR_IDX_PIN))
    {
        if(rlyControlReg < 512)
        {
            regVal = GetShadowedRegister(slot, rlyControlReg + CPLD_ADR_OFFSET(pin)+ OFFSET(slot,0,DIGHSB_CPLD_NEW_FW_OFFSET));
            regVal &= ~relayBits;
            DigHsbWriteCpldRegister(slot, rlyControlReg + CPLD_ADR_OFFSET(pin), regVal);
            status = STISTATUS_OK;
        }
    }
    return status;
}

STISTATUS DigHsbDumpAllRelaysInfo(UINT slot, UINT pin)
{

    STEPREG regVal;
    char    buff[2048];
    BOOL    rlyClosed = FALSE;

    if (!ValidDigHsbSlot(slot) || !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_2,"DigHsbDumpAllRelaysInfo",STR_IDX_PIN))
        return STISTATUS_ERROR;

#define RELAY(rly1,rly2)    pin == DIGHSB_CHAN_1 ? rly1 : rly2

    sprintf(buff,"Relay(s) Closed - slot %d chan %d\n", slot, pin);
    DigHsbReadCpldRegister(slot, DIGHSB_DUT_RLY + CPLD_ADR_OFFSET(pin), &regVal);
    if(regVal & DIGHSB_DUT_RLY_ALL)
    {
        strcat(buff,"DIGHSB_DUT_RLY         : ");
        if(regVal & DIGHSB_DUT_RLY_A_POS)
            strcat(buff, RELAY("K21 ","K105 "));
        if(regVal & DIGHSB_DUT_RLY_A_NEG)
            strcat(buff, RELAY("K23 ","K107 "));
        if(regVal & DIGHSB_DUT_RLY_REF_A)
            strcat(buff, RELAY("K45 ","K125 "));
        if(regVal & DIGHSB_DUT_RLY_B_POS)
            strcat(buff, RELAY("K17 ","K102 "));
        if(regVal & DIGHSB_DUT_RLY_B_NEG)
            strcat(buff, RELAY("K25 ","K109 "));
        if(regVal & DIGHSB_DUT_RLY_REF_B)
            strcat(buff, RELAY("K48 ","K126 "));
        if(regVal & DIGHSB_DUT_RLY_ACBUS_POS)
            strcat(buff, RELAY("K8 ","K92 "));
        if(regVal & DIGHSB_DUT_RLY_ACBUS_NEG)
            strcat(buff, RELAY("K35 ","K120 "));
        strcat(buff, "\n");
        rlyClosed = TRUE;
    }
    DigHsbReadCpldRegister(slot, DIGHSB_AC_SENSE_RLY + CPLD_ADR_OFFSET(pin), &regVal);
    if(regVal & DIGHSB_AC_SENSE_RLY_ALL)
    {
        strcat(buff,"DIGHSB_AC_SENSE_RLY    : ");
        if(regVal & DIGHSB_AC_SENSE_RLY_ABUS2_ABUS1)
            strcat(buff, "K135 ");
        if(regVal & DIGHSB_AC_SENSE_RLY_ABUS4_ABUS3)
            strcat(buff, "K43 ");
        if(regVal & DIGHSB_AC_SENSE_RLY_CAL_SH_FH)
            strcat(buff, "K129 ");
        if(regVal & DIGHSB_AC_SENSE_RLY_CAL_SL_FL)
            strcat(buff, "K52 ");
        if(regVal & DIGHSB_AC_SENSE_RLY_CAL_FL_GND)
            strcat(buff,"K138 ");
        strcat(buff, "\n");
        rlyClosed = TRUE;
    }
    DigHsbReadCpldRegister(slot, DIGHSB_ABUS_CAL_RLY + CPLD_ADR_OFFSET(pin), &regVal);
    if(regVal & DIGHSB_ABUS_CAL_RLY_ALL)
    {
        strcat(buff,"DIGHSB_ABUS_CAL_RLY    : ");
        if(regVal & DIGHSB_ABUS_CAL_RLY_ABUS1_POS)
            strcat(buff, RELAY("K9 ","K91 "));
        if(regVal & DIGHSB_ABUS_CAL_RLY_ABUS3_NEG)
            strcat(buff, RELAY("K36 ","K106 "));
        if(regVal & DIGHSB_ABUS_CAL_RLY_FH_POS)
            strcat(buff, RELAY("K18 ","K101 "));
        if(regVal & DIGHSB_ABUS_CAL_RLY_FH_NEG)
            strcat(buff, RELAY("K26 ","K108 "));
        if(regVal & DIGHSB_ABUS_CAL_RLY_FL_NEG)
            strcat(buff, RELAY("K24 ","K119 "));
        strcat(buff, "\n");
        rlyClosed = TRUE;
    }
    DigHsbReadCpldRegister(slot,  DIGHSB_MEAS_OFFSET_RLY + CPLD_ADR_OFFSET(pin), &regVal);
    if(regVal & DIGHSB_MEAS_OFFSET_RLY_ALL)
    {
        strcat(buff,"DIGHSB_MEAS_OFFSET_RLY : ");
        if(regVal & DIGHSB_MEAS_OFFSET_RLY_INT_REF)
            strcat(buff, RELAY("K53 ","K139 "));
        if(regVal & DIGHSB_MEAS_OFFSET_RLY_DUT_REF)
            strcat(buff, RELAY("K44 ","K127 "));
        if(regVal & DIGHSB_MEAS_OFFSET_RLY_ABUS)
            strcat(buff, RELAY("K47 ","K130 "));
        if(regVal & DIGHSB_MEAS_OFFSET_RLY_GND)
            strcat(buff, RELAY("K51 ","K136 "));
        strcat(buff, "\n");
    rlyClosed = TRUE;
    }
    DigHsbReadCpldRegister(slot,  DIGHSB_ATTEN_GND_RLY + CPLD_ADR_OFFSET(pin), &regVal);
    if(regVal & DIGHSB_ATTEN_GND_RLY_ALL)
    {
        strcat(buff,"DIGHSB_ATTEN_GND_RLY   : ");
        if(regVal & DIGHSB_ATTEN_GND_RLY_POS)
            strcat(buff, RELAY("K7 ","K90 "));
        if(regVal & DIGHSB_ATTEN_GND_RLY_NEG)
            strcat(buff, RELAY("K39 ","K137 "));
        strcat(buff, "\n");
        rlyClosed = TRUE;
    }
    DigHsbReadCpldRegister(slot, DIGHSB_BYPASS_RLY  + CPLD_ADR_OFFSET(pin), &regVal);
    if(regVal & DIGHSB_BYPASS_RLY_ALL)
    {
        strcat(buff,"DIGHSB_BYPASS_RLY      : ");
        if(regVal & DIGHSB_BYPASS_RLY_POS_OUT)
            strcat(buff, RELAY("K10 ","K99 "));
        if(regVal & DIGHSB_BYPASS_RLY_NEG_OUT)
            strcat(buff, RELAY("K28 ","K111 "));
        if(regVal & DIGHSB_BYPASS_RLY_POS_IN)
            strcat(buff, RELAY("K7 ","K90 "));
        if(regVal & DIGHSB_BYPASS_RLY_NEG_IN)
            strcat(buff, RELAY("K39 ","K137 "));

        strcat(buff, "\n");
        rlyClosed = TRUE;
    }
    DigHsbReadCpldRegister(slot, DIGHSB_ATTEN_3A_RLY + CPLD_ADR_OFFSET(pin), &regVal);
    if(regVal & DIGHSB_ATTEN_3A_RLY_ALL)
    {
        strcat(buff,"DIGHSB_ATTEN_3A_RLY    : ");
        if(regVal & DIGHSB_ATTEN_3A_RLY_POS_IN)
            strcat(buff, RELAY("K16 ","K93 "));
        if(regVal & DIGHSB_ATTEN_3A_RLY_POS_OUT)
            strcat(buff, RELAY("K15 ","K94 "));
        if(regVal & DIGHSB_ATTEN_3A_RLY_NEG_IN)
            strcat(buff, RELAY("K34 ","K112 "));
        if(regVal & DIGHSB_ATTEN_3A_RLY_NEG_OUT)
            strcat(buff, RELAY("K33 ","K113 "));
        if(regVal & DIGHSB_ATTEN_3A_RLY_POS_BYPASS)
            strcat(buff, RELAY("K6 ","K86 "));
        if(regVal & DIGHSB_ATTEN_3A_RLY_NEG_BYPASS)
            strcat(buff, RELAY("K42 ","K122 "));
        strcat(buff, "\n");
        rlyClosed = TRUE;
    }
    DigHsbReadCpldRegister(slot, DIGHSB_ATTEN_3B_RLY + CPLD_ADR_OFFSET(pin), &regVal);
    if(regVal & DIGHSB_ATTEN_3B_RLY_ALL)
    {
        strcat(buff,"DIGHSB_ATTEN_3B_RLY    : ");
        if(regVal & DIGHSB_ATTEN_3B_RLY_POS_IN)
            strcat(buff, RELAY("K14 ","K95 "));
        if(regVal & DIGHSB_ATTEN_3B_RLY_POS_OUT)
            strcat(buff, RELAY("K13 ","K96 "));
        if(regVal & DIGHSB_ATTEN_3B_RLY_NEG_IN)
            strcat(buff, RELAY("K32 ","K114 "));
        if(regVal & DIGHSB_ATTEN_3B_RLY_NEG_OUT)
            strcat(buff, RELAY("K31 ","K115 "));
        if(regVal & DIGHSB_ATTEN_3B_RLY_POS_BYPASS)
            strcat(buff, RELAY("K5 ","K87 "));
        if(regVal & DIGHSB_ATTEN_3B_RLY_NEG_BYPASS)
            strcat(buff, RELAY("K41 ","K123 "));
        strcat(buff, "\n");
        rlyClosed = TRUE;
    }
    DigHsbReadCpldRegister(slot, DIGHSB_ATTEN_6C_RLY + CPLD_ADR_OFFSET(pin), &regVal);
    if(regVal & DIGHSB_ATTEN_6C_RLY_ALL)
    {
        strcat(buff,"DIGHSB_ATTEN_6C_RLY    : ");
        if(regVal & DIGHSB_ATTEN_6C_RLY_POS_IN)
            strcat(buff, RELAY("K12 ","K97 "));
        if(regVal & DIGHSB_ATTEN_6C_RLY_POS_OUT)
            strcat(buff, RELAY("K11 ","K98 "));
        if(regVal & DIGHSB_ATTEN_6C_RLY_NEG_IN)
            strcat(buff, RELAY("K30 ","K116 "));
        if(regVal & DIGHSB_ATTEN_6C_RLY_NEG_OUT)
            strcat(buff, RELAY("K29 ","K117 "));
        if(regVal & DIGHSB_ATTEN_6C_RLY_POS_BYPASS)
            strcat(buff, RELAY("K4 ","K88 "));
        if(regVal & DIGHSB_ATTEN_6C_RLY_NEG_BYPASS)
            strcat(buff, RELAY("K40 ","K124 "));
        strcat(buff, "\n");
        rlyClosed = TRUE;
    }
    DigHsbReadCpldRegister(slot, DIGHSB_FILTER_RLY + CPLD_ADR_OFFSET(pin), &regVal);
    if(regVal & DIGHSB_FILTER_RLY_ALL)
    {
        strcat(buff,"DIGHSB_FILTER_RLY      : ");
        if(regVal & DIGHSB_FILTER_RLY_22MHZ_IN_POS)
            strcat(buff, RELAY("K70 ","K153 "));
        if(regVal & DIGHSB_FILTER_RLY_22MHZ_OUT_POS)
            strcat(buff, RELAY("K71 ","K152 "));
        if(regVal & DIGHSB_FILTER_RLY_22MHZ_IN_NEG)
            strcat(buff, RELAY("K68 ","K155 "));
        if(regVal & DIGHSB_FILTER_RLY_22MHZ_OUT_NEG)
            strcat(buff, RELAY("K69 ","K154 "));
        if(regVal & DIGHSB_FILTER_RLY_28MHZ_IN_POS)
            strcat(buff, RELAY("K72 ","K161 "));
        if(regVal & DIGHSB_FILTER_RLY_28MHZ_OUT_POS)
            strcat(buff, RELAY("K73 ","K160 "));
        if(regVal & DIGHSB_FILTER_RLY_28MHZ_IN_NEG)
            strcat(buff, RELAY("K74 ","K163 "));
        if(regVal & DIGHSB_FILTER_RLY_28MHZ_OUT_NEG)
            strcat(buff, RELAY("K75 ","K162 "));
        if(regVal & DIGHSB_FILTER_RLY_40MHZ_IN_POS)
            strcat(buff, RELAY("K78 ","K159 "));
        if(regVal & DIGHSB_FILTER_RLY_40MHZ_OUT_POS)
            strcat(buff, RELAY("K79 ","K158 "));
        if(regVal & DIGHSB_FILTER_RLY_40MHZ_IN_NEG)
            strcat(buff, RELAY("K76 ","K157 "));
        if(regVal & DIGHSB_FILTER_RLY_40MHZ_OUT_NEG)
            strcat(buff, RELAY("K77 ","K156 "));
        if(regVal & DIGHSB_FILTER_RLY_BYPASS_IN_POS)
            strcat(buff, RELAY("K80 ","K167 "));
        if(regVal & DIGHSB_FILTER_RLY_BYPASS_OUT_POS)
            strcat(buff, RELAY("K81 ","K166 "));
        if(regVal & DIGHSB_FILTER_RLY_BYPASS_IN_NEG)
            strcat(buff, RELAY("K82 ","K165 "));
        if(regVal & DIGHSB_FILTER_RLY_BYPASS_OUT_NEG)
            strcat(buff, RELAY("K83 ","K164 "));
        strcat(buff, "\n");
        rlyClosed = TRUE;
    }
    DigHsbReadCpldRegister(slot, DIGHSB_GAIN_IN_RLY + CPLD_ADR_OFFSET(pin), &regVal);
    if(regVal & DIGHSB_GAIN_IN_RLY_ALL)
    {
        strcat(buff,"DIGHSB_GAIN_IN_RLY     : ");
        if(regVal & DIGHSB_GAIN_IN_RLY_X1_IN_POS)
            strcat(buff, RELAY("K1 ","K89 "));
        if(regVal & DIGHSB_GAIN_IN_RLY_X1_IN_NEG)
            strcat(buff, RELAY("K62 ","K150 "));
        if(regVal & DIGHSB_GAIN_IN_RLY_X1_OFFSET_POS)
            strcat(buff, RELAY("K3 ","K84 "));
        if(regVal & DIGHSB_GAIN_IN_RLY_X1_OFFSET_NEG)
            strcat(buff, RELAY("K65 ","K147 "));
        if(regVal & DIGHSB_GAIN_IN_RLY_X4_IN_POS)
            strcat(buff, RELAY("K27 ","K121 "));
        if(regVal & DIGHSB_GAIN_IN_RLY_X4_IN_NEG)
            strcat(buff, RELAY("K46 ","K132 "));
        if(regVal & DIGHSB_GAIN_IN_RLY_X4_OFFSET_POS)
            strcat(buff, RELAY("K38 ","K128 "));
        if(regVal & DIGHSB_GAIN_IN_RLY_X4_OFFSET_NEG)
            strcat(buff, RELAY("K50 ","K147 "));
        if(regVal & DIGHSB_GAIN_IN_RLY_X16_IN_POS)
            strcat(buff, RELAY("K19 ","K104 "));
        if(regVal & DIGHSB_GAIN_IN_RLY_X16_IN_NEG)
            strcat(buff, RELAY("K56 ","K144 "));
        if(regVal & DIGHSB_GAIN_IN_RLY_X16_OFFSET_POS)
            strcat(buff, RELAY("K22 ","K100 "));
        if(regVal & DIGHSB_GAIN_IN_RLY_X16_OFFSET_NEG)
            strcat(buff, RELAY("K58 ","K141 "));
        strcat(buff, "\n");
        rlyClosed = TRUE;
    }
    DigHsbReadCpldRegister(slot, DIGHSB_GAIN_OUT_RLY + CPLD_ADR_OFFSET(pin), &regVal);
    if(regVal & DIGHSB_GAIN_OUT_RLY_ALL)
    {
        strcat(buff,"DIGHSB_GAIN_OUT_RLY    : ");
        if(regVal & DIGHSB_GAIN_OUT_RLY_X1_OUT_POS)
            strcat(buff, RELAY("K2 ","K85 "));
        if(regVal & DIGHSB_GAIN_OUT_RLY_X1_OUT_NEG)
            strcat(buff, RELAY("K63 ","K149 "));
        if(regVal & DIGHSB_GAIN_OUT_RLY_X4_OUT_POS)
            strcat(buff, RELAY("K37 ","K118 "));
        if(regVal & DIGHSB_GAIN_OUT_RLY_X4_OUT_NEG)
            strcat(buff, RELAY("K49 ","K131 "));
        if(regVal & DIGHSB_GAIN_OUT_RLY_X16_OUT_POS)
            strcat(buff, RELAY("K20 ","K103 "));
        if(regVal & DIGHSB_GAIN_OUT_RLY_X16_OUT_NEG)
            strcat(buff, RELAY("K57 ","K142 "));
        strcat(buff, "\n");
        rlyClosed = TRUE;
    }
    DigHsbReadCpldRegister(slot, DIGHSB_FILTER_IN_RLY + CPLD_ADR_OFFSET(pin), &regVal);
    if(regVal & DIGHSB_FILTER_IN_RLY_ALL)
    {
        strcat(buff,"DIGHSB_FILTER_IN_RLY   : ");
        if(regVal & DIGHSB_FILTER_IN_RLY_DIFF_AMP_POS)
            strcat(buff, RELAY("K55 ","K134 "));
        if(regVal & DIGHSB_FILTER_IN_RLY_DIFF_AMP_NEG)
            strcat(buff, RELAY("K54 ","K133 "));
        if(regVal & DIGHSB_FILTER_IN_RLY_USER_POS)
            strcat(buff, RELAY("K64 ","K145 "));
        if(regVal & DIGHSB_FILTER_IN_RLY_USER_NEG)
            strcat(buff, RELAY("K61 ","K146 "));
        if(regVal & DIGHSB_FILTER_IN_RLY_SYS_POS)
            strcat(buff, RELAY("K66 ","K151 "));
        if(regVal & DIGHSB_FILTER_IN_RLY_SYS_NEG)
            strcat(buff, RELAY("K67 ","K148 "));
        if(regVal & DIGHSB_FILTER_IN_RLY_CAL_COAX_POS)
            strcat(buff, RELAY("K59 ","K143 "));
        if(regVal & DIGHSB_FILTER_IN_RLY_CAL_COAX_NEG)
            strcat(buff, RELAY("K60 ","K140 "));
        if(regVal & DIGHSB_FILTER_IN_RLY_COAX_SEL_POS)
            strcat(buff, RELAY("K168 ","K170 "));
        if(regVal & DIGHSB_FILTER_IN_RLY_COAX_SEL_NEG)
            strcat(buff, RELAY("K169 ","K171 "));

        strcat(buff, "\n");
        rlyClosed = TRUE;
    }
    DigHsbReadCpldRegister(slot, DIGHSB_GATE_ENABLE + CPLD_ADR_OFFSET(pin), &regVal);
    if(regVal & DIGHSB_GATE_ENABLE_ALL)
    {
        strcat(buff,"DIGHSB_GATE_ENABLE     : ");
        if(regVal & DIGHSB_GATE_ENABLE_X1)
            strcat(buff, "X1Gate ");
        if(regVal & DIGHSB_GATE_ENABLE_X4)
            strcat(buff, "X4Gate ");
        if(regVal & DIGHSB_GATE_ENABLE_X16)
            strcat(buff, "X16Gate ");
        if(regVal & DIGHSB_GATE_ENABLE_DIFF_AMP)
            strcat(buff, "DiffAmpGate ");
        rlyClosed = TRUE;
    }
    strcat(buff,"\0");
    if(!rlyClosed)
        sprintf(buff,"slot %d chan %d: All relays are open\n", slot,pin);
    TraceDriver(buff);
    return STISTATUS_OK;
}

static const DigHsbChannelState& GetChannelHsState (UINT slot, UINT channel)
{
    StiDigHsbBoard* board = DigHsbGetTestHeadBoard(slot);
    return board->GetShadow().GetChannel(channel);
}

static void GoToSelectedWaveform (UINT slot, UINT pin, const DigHsbChannelState& storedState)
{
    const DigHsbChannelState& hardwareState = GetChannelHsState(slot, pin);
    StiDigHsbShadow  *shadow = DigHsbGetShadow(slot);
    shadow->SetSelectedWaveform(pin, storedState.selectedWaveform);
    
    if (storedState.selectedNumPoints   != hardwareState.selectedNumPoints||
        storedState.selectedLoops       != hardwareState.selectedLoops ||
        storedState.selectedAddress     != hardwareState.selectedAddress ||
        storedState.selectedSixteenBits != hardwareState.selectedSixteenBits)
        DigHsbDefineWaveform (slot, pin,
                              storedState.waveformList[storedState.selectedWaveform].name,
                              storedState.selectedAddress,
                              storedState.selectedNumPoints,
                              storedState.selectedLoops,
                              storedState.selectedSixteenBits);
    else
    {
        shadow->SetSelectedLoops(pin, hardwareState.waveformList[storedState.selectedWaveform].loops);
        shadow->SetSelectedNumPoints(pin, hardwareState.waveformList[storedState.selectedWaveform].numPoints);
        shadow->SetSelectedAddress(pin, hardwareState.waveformList[storedState.selectedWaveform].address);
        shadow->SetSelectedSixteenBits(pin, hardwareState.waveformList[storedState.selectedWaveform].sixteenBits);
    }
}
static void GoToConnect (UINT slot, UINT pin, const DigHsbChannelState& storedState)
{
    const DigHsbChannelState& hardwareState = GetChannelHsState(slot, pin);
    StiDigHsbShadow  *shadow = DigHsbGetShadow(slot);
    shadow->SetGdtRelay(pin, DIGHSB_DUT_COAX_RELAY,storedState.gdtRelays[DIGHSB_DUT_COAX_RELAY]);
    if (storedState.connection  != hardwareState.connection ||
        storedState.range       != hardwareState.range      ||
        storedState.filter      != hardwareState.filter)
    {
        BOOL external_offset = FALSE;
        if(storedState.reference == DIGHSB_OFFSET_DUT_A || storedState.reference == DIGHSB_OFFSET_DUT_B)
            external_offset = TRUE;
        DigHsbConnect(slot, pin, storedState.connection, storedState.range, storedState.filter, external_offset);
    }
}
static void GoToUtpAverage (UINT slot, UINT pin, const DigHsbChannelState& storedState)
{
    StiDigHsbShadow  *shadow = DigHsbGetShadow(slot);
    shadow->SetUtpAverage(pin,storedState.utpAverage);
}
static void GoToOffsetReference (UINT slot, UINT pin, const DigHsbChannelState& storedState)
{
    const DigHsbChannelState& hardwareState = GetChannelHsState(slot, pin);

    if (storedState.reference  != hardwareState.reference ||
        storedState.offsetDac  != hardwareState.offsetDac)
        DigHsbSetOffsetReference(slot, pin, storedState.reference, storedState.offsetDac);
}
static void GoToLoFrequency(UINT slot,UINT pin, const DigHsbChannelState& storedState)
{
    const DigHsbChannelState& hardwareState = GetChannelHsState(slot, pin);
    if(storedState.loFrequency > 0.0)
    {
        DigHsbEnableDDC(slot, pin);
        if(storedState.loFrequency != hardwareState.loFrequency)
        {
            StiDigHsbShadow  *shadow = DigHsbGetShadow(slot);
            double adcRate = shadow->GetClockFreq();
            DigHsbSetLoFrequency(slot, pin, storedState.loFrequency, adcRate);
        }
    }
    else
        DigHsbDisableDDC(slot,pin);
}
static void GoToSampleRate (UINT slot, UINT pin, const DigHsbChannelState& storedState)
{
    const DigHsbChannelState& hardwareState = GetChannelHsState(slot, pin);
    if (storedState.sampleRate != hardwareState.sampleRate)
        DigHsbSetSampleRate(slot, DIGHSB_CLKSEL_DDS, storedState.sampleRate);
    else
    {
        if(storedState.clockFreq != hardwareState.clockFreq || storedState.decimationRatio != hardwareState.decimationRatio)
        {
            if(storedState.clockFreq != hardwareState.clockFreq)
                DigHsbSetClock(slot, DIGHSB_CLKSEL_DDS, storedState.clockFreq);
            if(storedState.decimationRatio != hardwareState.decimationRatio)
                DigHsbSetDecimationRatio(slot, pin, storedState.decimationRatio);
            if(storedState.decimationRatio != 0)
            {
                StiDigHsbShadow  *shadow = DigHsbGetShadow(slot);
                shadow->SetSampleRate(pin,DIGHSB_CLKSEL_DDS, storedState.clockFreq/storedState.decimationRatio);
            }
        }
    }
}
static void GoToSelectClock    (UINT slot, UINT pin, const DigHsbChannelState& storedState)
{
    const DigHsbChannelState& hardwareState = GetChannelHsState(slot, pin);
    if (storedState.sampleClock != hardwareState.sampleClock)
        DigHsbSelectClock(slot, storedState.sampleClock);  
}

static void GoToClockMode    (UINT slot, UINT pin, const DigHsbChannelState& storedState)
{
    if(storedState.clockMode == TRUE)
        DigHsbEnablePointClockDivider(slot, pin);
    else
        DigHsbDisablePointClockDivider(slot, pin);
}

static void GoToSyncCon (UINT slot, UINT pin, const DigHsbChannelState& storedState)
{
    const DigHsbChannelState& hardwareState = GetChannelHsState(slot, pin);
    StiDigHsbShadow  *shadow = DigHsbGetShadow(slot);
    if (storedState.syncCon[DIGHSB_SYNC_START] != hardwareState.syncCon[DIGHSB_SYNC_START])
    {
        if(storedState.syncCon[DIGHSB_SYNC_START] == SYNCBUS_LINE_DISABLED)
        {
            DigHsbDisconnectSyncTrigger(slot, pin, DIGHSB_SYNC_START);
            shadow->SetTrigger(pin, DIGHSB_START_MUX, DIGHSB_TRIGGER_CPU);
        }
        else
        {
            DigHsbConnectSyncTrigger(slot, pin, DIGHSB_SYNC_START, storedState.syncCon[DIGHSB_SYNC_START]);
            shadow->SetTrigger(pin, DIGHSB_START_MUX, DIGHSB_TRIGGER_SYNC);
        }
    }
    if (storedState.syncCon[DIGHSB_SYNC_STOP] != hardwareState.syncCon[DIGHSB_SYNC_STOP])
    {
        if(storedState.syncCon[DIGHSB_SYNC_STOP] == SYNCBUS_LINE_DISABLED)
        {
            DigHsbDisconnectSyncTrigger(slot, pin, DIGHSB_SYNC_STOP);
            shadow->SetTrigger(pin, DIGHSB_STOP_MUX, DIGHSB_TRIGGER_CPU);
        }
        else
        {
            DigHsbConnectSyncTrigger(slot, pin, DIGHSB_SYNC_STOP, storedState.syncCon[DIGHSB_SYNC_STOP]);
            shadow->SetTrigger(pin, DIGHSB_STOP_MUX, DIGHSB_TRIGGER_SYNC);
        }
    }
    if (storedState.syncCon[DIGHSB_SYNC_SINGLESTEP] != hardwareState.syncCon[DIGHSB_SYNC_SINGLESTEP])
    {
        if(storedState.syncCon[DIGHSB_SYNC_SINGLESTEP] == SYNCBUS_LINE_DISABLED)
        {
            DigHsbDisconnectSyncTrigger(slot, pin, DIGHSB_SYNC_SINGLESTEP);
            shadow->SetTrigger(pin, DIGHSB_TRIG_MUX, DIGHSB_TRIGGER_CPU);
        }
        else
        {
            DigHsbConnectSyncTrigger(slot, pin, DIGHSB_SYNC_SINGLESTEP, storedState.syncCon[DIGHSB_SYNC_SINGLESTEP]);
            shadow->SetTrigger(pin, DIGHSB_TRIG_MUX, DIGHSB_TRIGGER_SYNC);
        }
    }
}
static void GoToTrigger(UINT slot, UINT pin, const DigHsbChannelState& storedState)
{
    StiDigHsbShadow  *shadow = DigHsbGetShadow(slot);
    shadow->SetTrigger(pin, DIGHSB_START_MUX, storedState.trigger[DIGHSB_START_MUX]);
    shadow->SetTrigger(pin, DIGHSB_TRIG_MUX, storedState.trigger[DIGHSB_TRIG_MUX]);
}
void DigHsbGdtStart (UINT slot, UINT pin, const DigHsbChannelState& editState)
{
    const DigHsbChannelState& hardwareState = GetChannelHsState(slot, pin);
    BOOL triggered = FALSE;
    BOOL singlestep = FALSE;

    if (editState.trigger[DIGHSB_START_MUX] == DIGHSB_TRIGGER_SYNC)
        triggered = TRUE;
    if (editState.trigger[DIGHSB_TRIG_MUX] == DIGHSB_TRIGGER_SYNC)
        singlestep = TRUE;

    if (editState.syncCon[DIGHSB_SYNC_STOP] != hardwareState.syncCon[DIGHSB_SYNC_STOP])
        DigHsbConnectSyncTrigger(slot, pin, DIGHSB_SYNC_STOP, editState.syncCon[DIGHSB_SYNC_STOP]);
    if (editState.syncCon[DIGHSB_SYNC_SINGLESTEP] != hardwareState.syncCon[DIGHSB_SYNC_SINGLESTEP])
        DigHsbConnectSyncTrigger(slot, pin, DIGHSB_SYNC_SINGLESTEP, editState.syncCon[DIGHSB_SYNC_SINGLESTEP]);
    DigHsbStart(slot, pin, editState.waveformList[editState.selectedWaveform].name,triggered, singlestep, editState.utpAverage);
}

STISTATUS DigHsbGotoStoredState (UINT slot, UINT pin, const DigHsbChannelState& storedState)
{
    STISTATUS   status = STISTATUS_OK;
    if (!ValidDigHsbSlot(slot) || 
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_2,"DigHsbGotoStoredState",STR_IDX_PIN))
    {
        FuncErrorMessage ("DigHsbGotoStoredState");
        return STISTATUS_ERROR;
    }
    GoToConnect   (slot, pin, storedState);
    GoToOffsetReference (slot, pin, storedState);
    if(storedState.sampleClock == DIGHSB_CLKSEL_DDS)
    {
        GoToSelectClock(slot, pin, storedState);
        GoToSampleRate(slot, pin, storedState);
        GoToClockMode(slot, pin, storedState);
        GoToLoFrequency(slot,pin, storedState);
    }
    GoToSyncCon(slot, pin, storedState);
    GoToTrigger(slot, pin, storedState);
    GoToUtpAverage(slot,pin,storedState);
    GoToSelectedWaveform(slot, pin, storedState);

//        static STISTATUS DisconnectOffsetDacABus (UINT slot, UINT pin);
//        static STISTATUS ConnectOffsetDacABus    (UINT slot, UINT pin);
//        static STISTATUS Disconnect         (UINT slot, UINT pin);

//        static STISTATUS SelectClock    (UINT slot, DIGHSB_CLKSEL clockSelect);// Select ADC sampling clock source using shadowed frequency value from SetClock()
//        static STISTATUS SetClock       (UINT slot, DIGHSB_CLKSEL clockSelect,double frequency);// Set ADC sampling clock source and frequency
//        static STISTATUS SetSampleRate  (UINT slot, DIGHSB_CLKSEL clockSelect, double frequency);
//        static STISTATUS SetDividerVal  (UINT slot, UINT pin, USHORT k);
//        static STISTATUS SetClockMode   (UINT slot, UINT pin, BOOL mode); //true to enable low clock mode, false to disable
//        static STISTATUS SyncBusMasterDisable (UINT slot, SYNCBUS_LINE line, DIGHSB_SBUS_MSTR_MODE mode);
//        static STISTATUS SyncBusMasterEnable  (UINT slot, UINT pin, SYNCBUS_LINE line, DIGHSB_SBUS_MSTR_MODE mode);
    return status;
}



STISTATUS DigHsbEnableSynchronizeDDC_LO (UINT slot)
{
    if(DigHsbGetVerNum(slot) <= 2)
        return STISTATUS_OK;

    if (ValidDigHsbSlot(slot))
    {
        // should i use the shadow register
        //regVal = board->GetShadowedRegister(DIGHSB_DSPDAT_MODE + DSPDAT_ADR_OFFSET(pin));
        //regVal |= 0x8000;

	unsigned short readData   = 0x0000;
	ReadRegister(slot, DIGHSB_DSPDAT_MODE, &readData);

	WriteRegister(slot, DIGHSB_DSPDAT_MODE, 0x8000|readData); 
	WriteRegister(slot, DIGHSB_DSPDAT_MODE, 0xC000|readData); 
    }
    return STISTATUS_OK;
}

STISTATUS DigHsbResetDDC_LO (UINT slot)
{

    if(DigHsbGetVerNum(slot) <= 2)
        return STISTATUS_OK;

    if (ValidDigHsbSlot(slot))
    {
        // should i use the shadow register
        //regVal = board->GetShadowedRegister(DIGHSB_DSPDAT_MODE + DSPDAT_ADR_OFFSET(pin));
        //regVal |= 0x8000;

	unsigned short readData   = 0x0000;
	ReadRegister(slot, DIGHSB_DSPDAT_MODE, &readData);
	WriteRegister(slot, DIGHSB_DSPDAT_MODE, 0x8000|readData); 

	ReadRegister(slot, DIGHSB_DSPDAT_MODE+0x80, &readData);
	WriteRegister(slot, DIGHSB_DSPDAT_MODE+0x80, 0x8000|readData);   
    }

    return STISTATUS_OK;
}


STISTATUS DigHsbClockPerUTPSync (UINT slot, UINT channel, unsigned int delayCount)
{

  //
  //    if(DigHsbGetVerNum(slot) <= 2)
  //        return STISTATUS_OK;

    STEPREG regData1, regData2;

    if (ValidDigHsbSlot(slot))
    {
	STEPREG chan_offset		= 0x000;
	unsigned short loCount		= 0x0000;
	unsigned short hiCount		= 0x0000;
	unsigned short delayTrigMode	= 0x0000;
	unsigned short slaveModeEnable	= 0x0000; //chan2 list to pulse trigger from chan1
	unsigned short writeData		= 0x0000;
	unsigned short startDelayMode   = 0x8000;
	int chanStart= channel;
	int chanStop = channel;
    	if(channel ==3)
	{ 
	    chanStart = 1;
	    chanStop  = 2; 
	    slaveModeEnable = 0x2000;
	}

	for(int chanIndex=chanStart ; chanIndex<=chanStop; chanIndex++)	
	{
	    if(chanIndex == 2)
	        chan_offset	= 0x080;
	    
	    delayTrigMode = 0x4000; //for a leat 1 channel bit14
	    
	    loCount =  (0x0000FFFF & delayCount);
	    hiCount = ((0x0FFF0000 & delayCount) >>16) | 0x1000;  //bit 12 to 0 for countHi and enable

	    writeData = delayTrigMode | hiCount | slaveModeEnable | startDelayMode;
            
#if 0
	    printf("hiCount %04x  delayTrigMode %04x  slaveModeEnable %04x  startDelayMode %04x\n",
		   hiCount, delayTrigMode, slaveModeEnable, startDelayMode);
#endif
		
	    WriteRegister(slot, DIGHSB_DSPDAT_DSPCNTA + chan_offset, loCount); 
	    WriteRegister(slot, DIGHSB_DSPDAT_DSPCNTB + chan_offset, writeData); 

	    // when chan1 only specified
	    if (chanStop == 1)
	    {
	        ReadRegister(slot, DIGHSB_DSPDAT_DSPCNTB + 0x80, &regData2); 	        

		// if chan2 is in dual mode, keep enable setting in non-dual mode
		if ( (regData2 & 0x2000) == 0x2000 )
		  {
		      WriteRegister(slot, DIGHSB_DSPDAT_DSPCNTB + 0x80, 0x8000 | (regData2 & 0x4000)); 	        
		  }
	    }

	    // when chan2 only is specified
	    if (chanStart == 2)
	    {
	        ReadRegister(slot, DIGHSB_DSPDAT_DSPCNTB, &regData1); 	        

		// if chan1 is in dual mode, keep enable setting in non-dual mode
		if ( (regData1 & 0x2000) == 0x2000 )
		  {
		      WriteRegister(slot, DIGHSB_DSPDAT_DSPCNTB, 0x8000 | (regData1 & 0x4000)); 	        
		  }
	    }

	    ReadRegister(slot, DIGHSB_DSPDAT_DSPCNTA + chan_offset, &regData1); 
	    ReadRegister(slot, DIGHSB_DSPDAT_DSPCNTB + chan_offset, &regData2); 

	    if (regData1 != loCount)
	    {
			if(OemTesterPresent ())
			{
				printf("DSPCNTA chan %d expected %04x readback %04x\n", chanIndex, loCount, regData1);
			}
	    }
	    if (regData2 != ( writeData & 0x6FFF))
	    {
			if(OemTesterPresent ())
			{
				printf("DSPCNTB chan %d expected %04x readback %04x\n", chanIndex, writeData, regData2);
			}
	    }

	}
    }

#if 0
    ReadRegister(slot, 1,                        &regData3);
    ReadRegister(slot, DIGHSB_DSPDAT_DSPCNTB,    &regData1); 
    ReadRegister(slot, DIGHSB_DSPDAT_DSPCNTB+80, &regData2); 

    printf("PROM readback %04x\n", regData3);
    printf("DSPCNTB chan 1 readback %04x\n", regData1);
    printf("DSPCNTB chan 2 readback %04x\n", regData2);
#endif

    return STISTATUS_OK;
}

STISTATUS DigHsbDisableUTPSync (UINT slot, UINT channel)
{

  //
  //    if(DigHsbGetVerNum(slot) <= 2)
  //        return STISTATUS_OK;

    if (ValidDigHsbSlot(slot))
    {
	STEPREG chan_offset		= 0x000;
	int chanStart= channel;
	int chanStop = channel;
	if(channel ==3)
	{ 
	  	chanStart = 1;
		chanStop  = 2; 
	}
	for(int chanIndex=chanStart ; chanIndex<=chanStop; chanIndex++)	
	{
		if(chanIndex == 2)
		    chan_offset	= 0x080;
		WriteRegister(slot, DIGHSB_DSPDAT_DSPCNTB + chan_offset, 0xC000); 
	}
    }
    return STISTATUS_OK;
}


STISTATUS DigHsbConnectInternalTrigger(UINT slot, UINT pin, DIGHSB_SYNC_CONNECT syncCon)
{
    STISTATUS         status = STISTATUS_ERROR;

    if (!ValidDigHsbSlot(slot)||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_DUAL,"DigHsbConnectInternalTrigger",STR_IDX_PIN)||
        !DigHsbValueInRange(syncCon,DIGHSB_SYNC_START,DIGHSB_SYNC_TRIGGER,"DigHsbConnectInternalTrigger",STR_IDX_SBUS_CON))
    {
        FuncErrorMessage ("DigHsbConnectInternalTrigger");
        return status;
    }

    // only applies to new firmware
    if (DigHsbGetVerNum(slot) <= 2)
        return STISTATUS_OK;

    if (pin == DIGHSB_CHAN_DUAL)
    {
        status =  DigHsbConnectInternalTrigger(slot, DIGHSB_CHAN_1, syncCon);
        if(status == STISTATUS_OK)
            status = DigHsbConnectInternalTrigger(slot, DIGHSB_CHAN_2, syncCon);
        return status;
    }

    if(syncCon == DIGHSB_SYNC_TRIGGER)
    {
        WriteRegister(slot, DIGHSB_DSPDMA_CPU_ARM + DSPDMA_ADR_OFFSET(pin), 0x0000);
        WriteRegister(slot, DIGHSB_DSPDMA_CPU_STOP+ DSPDMA_ADR_OFFSET(pin), 0x0000);
        WriteRegister(slot, DIGHSB_DSPDMA_CPU_TRIG+ DSPDMA_ADR_OFFSET(pin), 0x0000);
    }
    else if(syncCon == DIGHSB_SYNC_START)
        WriteRegister(slot, DIGHSB_DSPDMA_CPU_ARM + DSPDMA_ADR_OFFSET(pin), 0x0000);
    else if(syncCon == DIGHSB_SYNC_STOP)
        WriteRegister(slot, DIGHSB_DSPDMA_CPU_STOP+ DSPDMA_ADR_OFFSET(pin), 0x0000);
    else //syncCon == DIGHSB_SYNC_SINGLESTEP
        WriteRegister(slot, DIGHSB_DSPDMA_CPU_TRIG+ DSPDMA_ADR_OFFSET(pin), 0x0000);

  return STISTATUS_OK;
}

STISTATUS DigHsbDisconnectInternalTrigger(UINT slot, UINT pin)
{
    STISTATUS         status = STISTATUS_ERROR;

    if (!ValidDigHsbSlot(slot)||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_DUAL,"DigHsbDisconnectInternalTrigger",STR_IDX_PIN))
    {
        FuncErrorMessage ("DigHsbDisconnectInternalTrigger");
        return status;
    }

    // only applies to new firmware
    if (DigHsbGetVerNum(slot) <= 2)
        return STISTATUS_OK;

    if (pin == DIGHSB_CHAN_DUAL)
    {
        status =  DigHsbDisconnectInternalTrigger(slot, DIGHSB_CHAN_1);
        if(status == STISTATUS_OK)
            status = DigHsbDisconnectInternalTrigger(slot, DIGHSB_CHAN_2);
        return status;
    }

    WriteRegister(slot, DIGHSB_DSPDMA_CPU_STOP+ DSPDMA_ADR_OFFSET(pin), 0x0000);

    return STISTATUS_OK;
}

STISTATUS DigHsbGenerateTrigger(UINT slot, UINT pin)
{
    if (!ValidDigHsbSlot(slot) ||
        !DigHsbValueInRange((DIGHSB_CHAN)pin,DIGHSB_CHAN_1,DIGHSB_CHAN_DUAL,"DigHsbGenerateTrigger",STR_IDX_PIN))
    {
        FuncErrorMessage ("DigHsbGenerateTrigger");
        return STISTATUS_ERROR;
    }

    // only applies to new firmware
    if (DigHsbGetVerNum(slot) <= 2)
        return STISTATUS_OK;

    // handle both channels
    if (pin == DIGHSB_CHAN_DUAL) 
    {
        // Channel 2 Will start with chan 1 setup in DigHsbStart(DIGHSB_CHAN_DUAL)
        // start by setting trigger bit on the Channel 
        pin = DIGHSB_CHAN_1;
    }

    WriteRegister(slot, DIGHSB_DSPDMA_CPU_TRIG+ DSPDMA_ADR_OFFSET(pin), 0x0000);

    return STISTATUS_OK;
}
