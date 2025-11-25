/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "../StepBusIo.h"
#include "GMeterMan.h"
#include "MeterManIDriver.h"
#include "../Sba/SbaBoard.h"
#include "../Rs232Io.h"
#include <unistd.h>

#include "utl_PinML.h"
#include "TraceMessage.h"
#include <math.h>
#include "UnisonDriver.h"
#include "resource/SlotRsrcIter.h"
#include "generic/Instrument.h"
#include "externalbus/drivers/ni_gpib/GPIBDataAccess.h"
#include "config/infrastructures/RackInfrastruc/BusSM.h"

#include "NrpSensor.h"
#include "testerbus/manager/TesterBusIf.h"
#include "GpibIDriver.h"

#define MAX_GPIB_DEVICES			31

using namespace LTXC;

NrpSensor nrpSensor;

const int DEVICE_NONE = 0;
const int DEVICE_GPIB = 1;
const int DEVICE_COM1 = 2;
const int DEVICE_COM2 = 3;
const int DEVICE_USB = 4;
static int  GPIB0 = -1;

static int devicePresent  [GPIB_DEVICES] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

static int usbDevicePresent  [USB_DEVICES] = {0};

//  9 is for the RF16 power meter (URV5).
// 20 is for the user DMM (3458A), such as used by Maxim.
// 22 is for the system calibration DMM (34401A or 3458A).
// 24 is for the DCTM calibration DMM (3458A), not currently supported by this driver module.
// Map boxes to gpib addresses. -1 means box address not allowed.
static int gPibAddress[GPIB_DEVICES] = {-1, -1, -1, 3, -1, -1, -1, -1, -1, 9, -1, -1, -1, -1, -1,
-1, -1, -1, -1, -1, 20, -1, 22, -1, 24, -1, -1, 27, -1, -1};
static char gPibIdStrings[GPIB_DEVICES][80];

bool use_gpib_hardware()
{
#ifdef DEBUG
// pthread_once is preferable but don't want more build library issues right now
    static bool flag_set = false;
    static bool use_hardware = false;
    if (!flag_set)
    {   use_hardware = (getenv("LTX_GPIB_USE_HW_IN_SIM") != NULL) ? true : !IsHWEmulating();
        flag_set = true;
    }
    return use_hardware;
#endif
    return !IsHWEmulating();
}

//-----------------------------------------------------------------------------
// MeterMan primative level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------

static void TraceDriver(const char * messageText) {
    StiTraceForEnvision( messageText, STITRACE_DRIVER_GENERAL, STITRACE_STATUS_ERROR );
}

// InvalidGpibAddress checks for GPIB board address selections
static BOOL InvalidGpibAddress (unsigned int address)
{
    BOOL	retVal = FALSE;
    char	message[256];

    if (address > MAX_GPIB_DEVICES-1)
    {        
        sprintf (message,"Invalid GPIB Address %d"/* LoadIDriverString (IDS_DRIVER_TRACE3)*/, address);
        TraceDriver (message);
        retVal = TRUE;
    }
    return retVal;
}

static void TraceNoDevice(unsigned int box) {
    char  msg[256];
    if (box < GPIB_DEVICES)
        sprintf(msg, "Attempted command on GPib Device that is not there, box %d, GPib addr %d.", box, gPibAddress[box]);
	  else
        sprintf(msg, "Attempted command on USB Device that is not there, box %d.", box);
    TraceDriver(msg);
}

static BOOL ValidGpibHandle(BOOL validFlag, STISTATUS *status)
{
    char	message[256];
    BOOL	retVal = TRUE;
    if (!validFlag)
    {
        sprintf(message,"GPIB Not Initialized");
        TraceDriver(message);
        *status = STISTATUS_ERROR;
        retVal = FALSE;
    }
    return retVal;
}

void TraceGpib0 (unsigned int gpibAddress, const char *talkStr)
{
    if (IsMessageTraced(STITRACE_DRIVER_STEPBUS,  STITRACE_STATUS_DEBUG))
    {
        char messageText[512];
        sprintf (messageText, "GPIB Talk: addr %d    data  %s", gpibAddress, talkStr);
        StiTraceForEnvision ( messageText, STITRACE_DRIVER_STEPBUS, STITRACE_STATUS_DEBUG );
    }
}

#ifndef elem_count
#define elem_count(a) sizeof(a)/sizeof(a[0])
#endif

static BOOL ErrInIbStatus(int ibStatus, const char *subStr, unsigned int addr, STISTATUS *status)
{
    BOOL	retVal = FALSE;
    char	message[256];
    char    buffer[32];
    short	listening;

    Core::Resource systemDmm("SYSTEM_DMM");
    if (!systemDmm.empty()){// When the meter is not connected just initialize the variable and continue
        utl_PinSRec const &pinsrec(utl_PinSRec::Lookup(systemDmm.getFirstResourceItem()));
        UTL::PinM dmmPin = UTL_GetPinMFromPgid(pinsrec.GetPgid());
        utl_IPinML pins = UTL_GetInternalPinML(dmmPin);

        Core::Resource rsrc(pins.GetFilteredTesterBusResource());
        for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
            ExtRack::BusSM &bus = static_cast<ExtRack::BusSM &>((*sItr).getInstrument().getBus());
            ExtItf::BusAccess& busAccess = bus.getBusAccess();
            ExtItf::DataAccess& dataAccess = bus.getDataAccess();
            ExtItf::GPIBDataAccess& gpibDataAccess = static_cast<ExtItf::GPIBDataAccess &>(dataAccess);

            if(gpibDataAccess.isError(gpibDataAccess.getError()))
            {
            // device or board
                if (addr > 0)
                    sprintf(buffer,"GPIB Device Addr %d:",addr);
                else
                    sprintf(buffer,"GPIB Board:  ");

            // assume error return
              *status = STISTATUS_ERROR;
              retVal=TRUE;

                if (addr > 0)
                {
                    const ExtItf::ExternalInstrument &extInstr = bus.getExtInstr();
                    if (!extInstr.isValid())
                    {
                        sprintf(message,"%s %s; No Device Listening",buffer,subStr);
                        TraceDriver(message);
                    }
              // if timeout flag is set
                    else if (true)
                    {
                        *status = STISTATUS_OK;
                    }
                    else
                    {
                        snprintf(message, sizeof(message), "%s %s; GPIB Error: %s", buffer, subStr, "GPIB Error");
                        TraceDriver(message);
                    }
                }
            }
        }
    }
    return retVal;
}

STISTATUS GpibWrite(unsigned int gpibAddress, const char *talkStr)
{
  STISTATUS	status = STISTATUS_OK;
  int	gpibStatus/*, length*/;
	// test for valid gpibAddress
  if (InvalidGpibAddress(gpibAddress))
    return STISTATUS_ERROR;

	// return immediately if emulating
  if (!use_gpib_hardware())
    return status;

  if (ValidGpibHandle(TRUE,&status))
  {
    //length = strlen(talkStr);
    Core::Resource dmm;
    if (gpibAddress == 24)
        dmm |= Core::Resource("DCTM_METER");
    else 
        dmm |= Core::Resource("SYSTEM_DMM");
    if (!dmm.empty()){// When the meter is not connected just initialize the variables and continue
      utl_PinSRec const &pinsrec(utl_PinSRec::Lookup(dmm.getFirstResourceItem()));
      UTL::PinM dmmPin = UTL_GetPinMFromPgid(pinsrec.GetPgid());
      utl_IPinML pins = UTL_GetInternalPinML(dmmPin);

      Core::Resource rsrc(pins.GetFilteredTesterBusResource());
      for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
        ExtRack::BusSM &bus = static_cast<ExtRack::BusSM &>((*sItr).getInstrument().getBus());
        ExtItf::BusAccess& busAccess = bus.getBusAccess();
        ExtItf::DataAccess& dataAccess = bus.getDataAccess();
        bool gpibStatus(dataAccess.write(talkStr));
        TraceGpib0 (gpibAddress, talkStr);
        ErrInIbStatus(gpibStatus,"Talk",gpibAddress,&status);
      }
    } else {
      return STISTATUS_ERROR;
    }
  }		
  return status;
}

STISTATUS GpibRead(unsigned int gpibAddress, char *listenStr, int numBytes) 
{
#define BUFFER_SIZE 150000
#define MAX_READ_LENGTH (BUFFER_SIZE-1)
    STISTATUS	status = STISTATUS_OK;
    int	gpibStatus, length;
    std::string res;
    char buffer[BUFFER_SIZE], message[500];

    // test for valid gpibAddress
    if (InvalidGpibAddress(gpibAddress))
        return STISTATUS_ERROR;

    if (numBytes < 0 || numBytes > BUFFER_SIZE-1)
    {
        sprintf(message,"GPIB Device Address %d:  Listen numBytes Value %d",gpibAddress,numBytes);
        TraceDriver(message);
        return STISTATUS_ERROR;
    }
    else if (numBytes == 0)
        length = MAX_READ_LENGTH;
    else
        length = numBytes;

    memset(buffer,0x24,sizeof(buffer));
    *listenStr = 0x00;
    // return immediately if emulating
    if (!use_gpib_hardware()){
        buffer[numBytes] = 0x00;
        strncpy(listenStr,buffer,numBytes);
        listenStr[numBytes] = 0x00;
        return status;
    }

    if (ValidGpibHandle(TRUE,&status))
    {
        Core::Resource dmm;
        if (gpibAddress == 24)
            dmm |= Core::Resource("DCTM_METER");
        else 
            dmm |= Core::Resource("SYSTEM_DMM");
        if (!dmm.empty()) {// When the meter is not connected just initialize the variable and continue
            utl_PinSRec const &pinsrec(utl_PinSRec::Lookup(dmm.getFirstResourceItem()));
            UTL::PinM dmmPin = UTL_GetPinMFromPgid(pinsrec.GetPgid());
            utl_IPinML pins = UTL_GetInternalPinML(dmmPin);

            Core::Resource rsrc(pins.GetFilteredTesterBusResource());
            for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
                ExtRack::BusSM &bus = static_cast<ExtRack::BusSM &>((*sItr).getInstrument().getBus());
                ExtItf::BusAccess& busAccess = bus.getBusAccess();
                ExtItf::DataAccess& dataAccess = bus.getDataAccess();
                ExtItf::GPIBDataAccess& gpibDataAccess = static_cast<ExtItf::GPIBDataAccess &>(dataAccess);

                res = dataAccess.read();
                strcpy(buffer,res.c_str());
                gpibStatus = dataAccess.getError();
                if (!ErrInIbStatus(gpibStatus,"Listen",gpibAddress,&status))
                {
                    unsigned int cnt = gpibDataAccess.getCount();
                    if (cnt >= 0 && cnt <= length)
                    {
                        buffer[cnt] = 0x00;
                        memcpy(listenStr,buffer,cnt);
                        listenStr[cnt] = 0x00;
                    }
                    else if (cnt > length)
                    {
                        sprintf(message,"GPIB Device Address %d:  Listen cnt > numBytes %d",gpibAddress,cnt);
                        TraceDriver(message);
                        memcpy(listenStr,buffer,length);
                        listenStr[length] = 0x00;
                        status = STISTATUS_WARNING;
                    }
                    else
                    {
                        sprintf(message,"GPIB Device Address %d:  Listen cnt invalid... %d",gpibAddress,cnt);
                        TraceDriver(message);
                        status = STISTATUS_ERROR;
                    }
                }
            }
        }
    }		
    return status;
}

static BOOL MeterManWriteGpib(unsigned int box, const char* command) {
//-----------------------------------------------------------------------------
// Gpib writes with address calcuation, tracing and shadowing.
//-----------------------------------------------------------------------------
    BOOL    status = TRUE;
    char    *portString;
    unsigned int    length;
    PORT    thisPort;
    
    if (IsHWEmulating())
        return TRUE;
    
    if (box >= GPIB_DEVICES)
      	return FALSE;
    
    if (devicePresent[box] == DEVICE_GPIB) {
        STISTATUS stiStatus = GpibWrite(gPibAddress[box], command);
        status = (stiStatus==STISTATUS_OK)?TRUE:FALSE;
    }
    else if (devicePresent[box] > DEVICE_GPIB) {
        thisPort = (PORT)(devicePresent[box]-2);
        length = strlen(command) + 1;
        portString = new char[128];
        sprintf(portString, "%s\n", command);
        status = Rs232Write(thisPort, portString, length);
        delete [] portString;
    }
    
    return status;
}

static BOOL MeterManReadGpib(unsigned int box, char* meterString, int maxLength) {
//-----------------------------------------------------------------------------
// Gpib reads with address calcuation, tracing and shadowing.
//-----------------------------------------------------------------------------
    BOOL status = TRUE;
    
    if (IsHWEmulating()) {
        strcpy(meterString, "0");
        return TRUE;
    }
    
    if (box >= GPIB_DEVICES)
    	return FALSE;
   
    
    if (devicePresent[box] == DEVICE_GPIB) {
        STISTATUS stiStatus = GpibRead(gPibAddress[box], meterString, maxLength); 
        status = (stiStatus!=STISTATUS_ERROR)?TRUE:FALSE;
    }
    else if (devicePresent[box] > DEVICE_GPIB) { // to remove - don't care, should be handled
        ULONG   numBytes;
        PORT    thisPort;
        thisPort = (PORT) (devicePresent[box]-2);
        status = Rs232Read(thisPort, meterString, maxLength, &numBytes);
    }
    return status;
}

BOOL MeterManIsDevice(unsigned int box) { 
    if (box < GPIB_DEVICES)
        return devicePresent[box];

    if (box < GPIB_DEVICES + USB_DEVICES)
        return usbDevicePresent[box - GPIB_DEVICES];
		
    return FALSE;
}


STISTATUS MeterManWrite(unsigned int box, const char* command) {
//---------------------------------------------------------------------------
// Backdoor access to the GPIB device.
//---------------------------------------------------------------------------
    STISTATUS status = STISTATUS_ERROR;
    if (box >= GPIB_DEVICES)
        return status;
    if (devicePresent[box]) {
        if (MeterManWriteGpib(box, (char*) command))
            status = STISTATUS_OK;
    }
    else
        TraceNoDevice(box);
    return status;
}

STISTATUS MeterManRead(unsigned int box, char* command, int length) {
//---------------------------------------------------------------------------
// Backdoor access to the GPIB device.
//---------------------------------------------------------------------------
    STISTATUS status = STISTATUS_ERROR;
    if (box >= GPIB_DEVICES)
        return status;
    if (devicePresent[box]) {
        if (MeterManReadGpib(box, command, length))
            status = STISTATUS_OK;
    }
    else
        TraceNoDevice(box);
    return status;
}

double MeterManMeasureDbm(unsigned int box, double freq, double level) {
  if (MeterManIsURV5(box))
		return MeterManMeasureDbmURV5(box, freq, level);
	if (MeterManIsNrp(box)) 
	{
		double result;
		if (nrpSensor.Measure(freq, (int)level, result)==STISTATUS_OK)
			return result;
	}
    return -100.0;
}


void MeterManInitiateMeasureDbm2(unsigned int box, const char* sn, double freq, double level) {
	if (MeterManIsNrp(box)) 
	{
		double result;
		nrpSensor.InitiateMeasure(freq, (int)level, sn);
	}
}

STISTATUS MeterManZeroPowerMeter(unsigned int box, const char* sn) {
	if (MeterManIsNrp(box)) 
	{
		return nrpSensor.ZeroPowerMeter(sn);
	}
  return STISTATUS_OK;
}

double MeterManReadMeasureDbm2(unsigned int box, const char* sn) {
	if (MeterManIsNrp(box)) 
	{
		double result;
		if (nrpSensor.ReadMeasure(result, sn)==STISTATUS_OK)
			return result;
	}
    return -100.0;
}


double MeterManMeasureDbmURV5(unsigned int box, double freq, double level) {
    double value = -100.0;
    
    if ( box < GPIB_DEVICES  &&  devicePresent[box] ) {
        char meterString[128] = {0};
        
        // use frequency correction if frequency is specified
        if ( freq >= 0.0 ) {
            sprintf( meterString, "DF%.3E,KF1", freq );     // pass frequency to URV5 and turn freq. correction function on
            char *sp = strchr( meterString, 'E' );          // remove leading zeros in exponent notation of frequency
            strcpy( &sp[2], &sp[2+strspn(&sp[2], "0")] );// as URV5 does not recognize more than 2 digits here (generates error and halts)
        } else
            sprintf( meterString, "KF0" ); // turn freq. correction off otherwise
        
        /* Select integration time based on expected level (higher level means faster measurement).
         * There was a research conducted to find optimal integration time for different power levels.
         * Statistical data for it was collected with the following program (below is relevant
         * part of the code only to show algorithm):
         *
         * meterMan->BoxInit(9);
         * for ( double level = 10.0;  level >= -60.0;  level -= 5.0 )
         * {
         * for ( int mode = 5;  mode > 0;  mode-- )
         * {
         * TStatArr<double> arr;
         *
         * for ( unsigned int f = 0;  f < numFreqs;  f++ )
         * {
         * double freq = freqs[f];
         * rf16->Source( psrc, level, freq );
         * WaitmSec( 20 );
         * double P = meterMan->MeasureDbmURV5( 9, freq, LevelByMode(mode) );      // select integration time that corresponds to 'mode'
         * arr.push_back( P );
         * fprintf( fout1, "%.2lf\t%d\t%.0lf\t%.2lf\n", level, mode, freq, P );
         * }
         *
         * double  mean = arr.Mean(),
         * AvAbsDev = arr.AveAbsDev( mean ),
         * StdDev = arr.StdDev( mean );
         *
         * fprintf( fout2, "%.2lf\t%d\t%lf\t%lf\t%lf\n", level, mode, mean, AvAbsDev, StdDev );
         * }
         * }
         *
         * Mean, Average Absolute Deviation and Standard Deviation values for different levels and integration times
         * were used to create the following table (integration time as a function of expected level):
         *
         * ..._________-55__-40__-35___________________________0________... dBm
         * |    |    |                            |
         * ...____F1____|_F2_|_F3_|_____________F4_____________|___F5___...
         */
        
        if ( level >= 0.0 )
            sprintf( &meterString[strlen(meterString)], ",F5" );
        else if ( level >= -35.0 )
            sprintf( &meterString[strlen(meterString)], ",F4" );
        else if ( level >= -40.0 )
            sprintf( &meterString[strlen(meterString)], ",F3" );
        else if ( level >= -55.0 )
            sprintf( &meterString[strlen(meterString)], ",F2" );
        else
            sprintf( &meterString[strlen(meterString)], ",F1" );
        
        sprintf( &meterString[strlen(meterString)], ",X1" );    // trigger measurement
        MeterManWriteGpib( box, meterString );          // pass the command string to URV5,
        MeterManReadGpib( box, meterString, 78 );       // read back its response
        sscanf( meterString, "%lf", &value );           // and assume it is measurement result
    }
    
    return value;
}

static STISTATUS InitializeURV5(unsigned int box) {
//---------------------------------------------------------------------------
// Initialize the URV5 for usage with RF Calibration.
//---------------------------------------------------------------------------
    STISTATUS status = STISTATUS_ERROR;
    
    if (IsHWEmulating())
        return STISTATUS_OK;
    
    if (box >= GPIB_DEVICES)
    	return STISTATUS_ERROR;   
    
    status = GpibSendDeviceClear(FALSE, gPibAddress[box]);
    
    if (status==STISTATUS_OK) {
        GpibSetEosCharAndMode(gPibAddress[box], 0x14, 0x0A);
        // set the timeout for URV5 at 3 second
        GpibSetTimeOut(gPibAddress[box], 3.0);
        // Channel A, Input Pointer A, Integration Time 1s, Trigger Single
        // Without Alphabetic Header, Units of dBm
        MeterManWriteGpib(box, "PA,F4,N1,U1");
        MeterManWriteGpib(box, "O1");
        // O1 or trigger with zero can take upwards of 4 seconds
        sleep(4);
        double noSourceValue = MeterManMeasureDbmURV5(box);
        
        if (noSourceValue > -45.0)
            TraceDriver("URV5 zero error: Measure greater than -45.0");
        else
            status = STISTATUS_OK;
    }
    
    return status;
}

static STISTATUS Initialize3458A(unsigned int box) {
    if (IsHWEmulating())
        return STISTATUS_OK;
    
    if (!MeterManWriteGpib(box, "RESET")) {
        return STISTATUS_ERROR;
    }
    
    // PRESET NORM is optimized for remote operation
    if (!MeterManWriteGpib(box, "PRESET NORM")) {
        return STISTATUS_ERROR;
    }

    if (!MeterManWriteGpib(box, "INBUF ON")) {
        return STISTATUS_ERROR;
    }
    
    // enable EOI (End Or Identify) function
    // required - the HP3458A is not responsive to read commands without this
    if (!MeterManWriteGpib( box, "END ALWAYS")) {
        return STISTATUS_ERROR;
    }
    
    // not required, but insures that minimal numeric information is sent
    // the alternative is ALPHA which sends longer messages which must be parsed
    if (!MeterManWriteGpib( box, "QFORMAT NORM")) {
        return STISTATUS_ERROR;
    }
    
    // set up single trgger with no read buffer
    // note: SYN refers to synchronized - this will trigger on a read
    if (!MeterManWriteGpib( box, "TARM AUTO; TRIG SYN; NRDGS 1,SYN") ) {
        return STISTATUS_ERROR;
    }
    
    // set the timeout for 3458A at 10 seconds to allow time for 100 nplc
    // note that a 3 second timeout was insufficient for 100 nplc
    GpibSetTimeOut(gPibAddress[box], 10.0);
    
    return STISTATUS_OK;
}

// Initialize the GPIB interface if not already done.
static void MeterManInitGpib()
{
  static bool initialized = false;
	if ((LTXC::Core::TesterBusIf().isSimMode())) {
		return;
	}
  if (! initialized) {
    Gpib0Init();
    initialized = true;
  }
}

STISTATUS MeterManBoxInit(unsigned int box) {
//---------------------------------------------------------------------------
// Initialize the GPIB device.
//---------------------------------------------------------------------------
    STISTATUS status = STISTATUS_ERROR;
    StiTesterBoard* board = (StiTesterBoard*) GetTestHeadBoard(SBBSLOT, TH_SLOT_SBB);
    if (board)
        board->ShadowDVMInit(FALSE);
    
    if (box >= GPIB_DEVICES) {
		if (box == RF_NRPZ11_METER) {
			status = nrpSensor.Open();
			if (status == STISTATUS_OK) {
				nrpSensor.Reset();
				usbDevicePresent[RF_NRPZ11_METER-GPIB_DEVICES] = TRUE;			
			}
			if (IsHWEmulating()) {
				usbDevicePresent[RF_NRPZ11_METER-GPIB_DEVICES] = TRUE;			
				status = STISTATUS_OK;
			}
		}
		return status;
	}
    
    // if emulating, indicate false presence and return OK
    if (IsHWEmulating()) {
        devicePresent[box]=TRUE;
        return STISTATUS_OK;
    }
    MeterManInitGpib();
    
    // find a device on the GPIB
    // device presence is determined by MeterManFindDevice()
    // this will also fill in the devicePresent[box] info
    status = MeterManFindDevice(box);
    
    // if find was successful
    if (status == STISTATUS_OK) {
        // test for GPIB devices that don't respond to *RST or *CLS
        // test first for URV5
        if (MeterManIsURV5(box)) {
            status = InitializeURV5(box);
        }
        else if ( MeterManIs3458A(box) ) {
            status = Initialize3458A(box);
            if(status == STISTATUS_OK) {
                if (board)
                    board->ShadowDVMInit(TRUE);
            }
            else {
                devicePresent[box] = FALSE;
            }
        }
        // all others are 488.2 compliant
        else {
            if (MeterManWriteGpib(box, "*RST;*CLS")) {
                if (devicePresent[box] > DEVICE_GPIB)
                    // give RS232 instrument time to reset and clear status register.
                    Cosmos::MicroSecDelay::wait(40000);
                status = STISTATUS_OK;
                if (board)
                    board->ShadowDVMInit(TRUE);
            }
            else {
                devicePresent[box] = FALSE;
            }
        }
    }
	else	{
        TraceNoDevice(box);
        devicePresent[box] = FALSE;
    }
    
    return status;
}

STISTATUS MeterManBoxClear(unsigned int box) {
    STISTATUS       status = STISTATUS_ERROR;
    PORT            thisPort;
    BOOL            rs232Status;
       
    if (IsHWEmulating())
        return STISTATUS_OK;

	if (box >= GPIB_DEVICES) {
		if (box == RF_NRPZ11_METER)
			status = nrpSensor.Reset();
			return status;
		}

    if (devicePresent[box] == DEVICE_GPIB) {
        status = GpibSendDeviceClear(FALSE, gPibAddress[box]);
        if (status == STISTATUS_OK)
            status = GpibGoToLocal(gPibAddress[box]);
    }
    else if (devicePresent[box] > DEVICE_GPIB) {
        thisPort = (PORT)(devicePresent[box] - 2);
        rs232Status = Rs232Write(thisPort, ":SYST:LOC\n", strlen(":SYST:LOC\n"));
        status = (rs232Status==TRUE)?STISTATUS_OK:STISTATUS_ERROR;
    }
    else
        TraceNoDevice(box);
    StiTesterBoard* board = (StiTesterBoard*) GetTestHeadBoard(SBBSLOT, TH_SLOT_SBB);
    if (board)
        board->ShadowDVMRemote(FALSE);
    
    return status;
}

STISTATUS MeterManFindDevice( unsigned int box ) {
//---------------------------------------------------------------------------
// Check GPib address for existing Device.
//---------------------------------------------------------------------------
    STISTATUS       status = STISTATUS_ERROR;
    short           isThere = 0;
    char            idString[128];
    BOOL            rs232Status;
    unsigned int    iPort;
    ULONG           length;
    PORT            thisPort;
    
    if (box < GPIB_DEVICES)
    devicePresent[box] = DEVICE_NONE;
    else if (box < GPIB_DEVICES+USB_DEVICES)
       usbDevicePresent[box-GPIB_DEVICES] = DEVICE_NONE;
    
    if (IsHWEmulating())
        return status;
    
    // work with BOX construct in realm of GPIB
    if ( box < GPIB_DEVICES ) {
        MeterManInitGpib();
        // if GPIB card exists and its address is valid in MeterMan context
        if ( Gpib0Present() && gPibAddress[box] >= 0 ) {
            // first determine if a device is listening on bus
            GpibDeviceListening( gPibAddress[box], &isThere );

            if( isThere ) {
                // there is a GPIB device on the bus
                devicePresent[box] = DEVICE_GPIB;
                GpibSetEosCharAndMode(gPibAddress[box], 0x14, 0x0A);
                
                // The 3458A and 34401A both share GPIB address 22.  Probe for
                // 3458A first, and if that fails, then probe for the other.
                // There's no need to probe for the DCTM meter at addr 24.
                // That's for Xseries only, and a management decision was made
                // (Tim and Brian, on 2013-09-17) to add support for this only
                // if and when it is necessary.
                if( gPibAddress[box] == 22) {
                    MeterManWriteGpib( box, "ID?" );  // 3458A
                    if ( MeterManReadGpib(box, idString, 78) &&  strlen(idString) ) {
                        strncpy( gPibIdStrings[box], idString, 80 );
                        status = STISTATUS_OK;
                    }
                    else {
                      MeterManWriteGpib( box, "*IDN?" );  // 34401A
                      if ( MeterManReadGpib(box, idString, 78) &&  strlen(idString) ) {
                          strncpy( gPibIdStrings[box], idString, 80 );
                          status = STISTATUS_OK;
                      }
                    }
                }
                
                if( status != STISTATUS_OK ) {
                    if( gPibAddress[box] == 9) {
                        MeterManWriteGpib(box, "ZV");
                        if ( MeterManReadGpib(box, idString, 78) ) {
                            strncpy( gPibIdStrings[box], idString, 80 );
                            status = STISTATUS_OK;
                        }
                    }
                }

                if( gPibAddress[box] == 20) {
                    MeterManWriteGpib( box, "ID?" );  // 3458A user meter
                    if ( MeterManReadGpib(box, idString, 78) &&  strlen(idString) ) {
                        strncpy( gPibIdStrings[box], idString, 80 );
                        status = STISTATUS_OK;
                    }
                }

                if( gPibAddress[box] == 24) {
                    MeterManWriteGpib( box, "ID?" );  // 3458A
                    if ( MeterManReadGpib(box, idString, 78) &&  strlen(idString) ) {
                        strncpy( gPibIdStrings[box], idString, 80 );
                        status = STISTATUS_OK;
                    }
                }

                GpibSetEosCharAndMode(gPibAddress[box], 0x00, 0x00);
            }
        }
        
        // if device not found, try RS232 for an Agilent 34401A DMM
        if ( !isThere ) {
            for (iPort=0;iPort<2;iPort++) {
                rs232Status = TRUE;
                thisPort = (PORT) iPort;
                if (!Rs232IsOpen(thisPort))
                    rs232Status = Rs232Open(thisPort);
                if (rs232Status == TRUE) {
                    rs232Status &= Rs232Write(thisPort, ":SYST:REM\n", strlen(":SYST:REM\n"));
                    Cosmos::MicroSecDelay::wait(10000);
                    rs232Status &= Rs232Write(thisPort, "*IDN?\n", strlen("*IDN?\n"));
                    Cosmos::MicroSecDelay::wait(10000);
                    rs232Status &= Rs232Read(thisPort, idString, 78, &length);
                    if (rs232Status && *idString != 0x00) {
                        strncpy(gPibIdStrings[box], idString, 80);
                        devicePresent[box] = iPort+2;
                        status = STISTATUS_OK;
                        break;
                    }
                }
            }
        }
    }
    else if (box < GPIB_DEVICES+USB_DEVICES)
    {	// work with USB device detection
		if (box == RF_NRPZ11_METER) {
			status = nrpSensor.Open();
			if (status == STISTATUS_OK)
					usbDevicePresent[RF_NRPZ11_METER-GPIB_DEVICES] = TRUE;
			else			
				nrpSensor.Close();
		}
    }
    return status;
}

static void MakeMeasureCommand34401A(char* command, const char* prefix, double range, double resolution) {
    char rangeString[64];
    sprintf(rangeString, "%.3lf", range);
    char resString[64];
    sprintf(resString, "%.9lf", resolution);
    strcpy(command, prefix);
    strcat(command, rangeString);
    strcat(command, ", ");
    strcat(command, resString);
}

double MeterManMeasureCurrent(unsigned int box, int meterRange) {
    double result = INVALID_FLOAT;
    
    if( MeterManIsDC34401A(box)) {
        switch (meterRange) {
            case 0:
                result = MeterManMeasureCurrentDC34401A(box, 0.01, 1e-8);
                break;
            case 1:
                result = MeterManMeasureCurrentDC34401A(box, 0.01, 1e-7);
                break;
            case 2:
                result = MeterManMeasureCurrentDC34401A(box, 0.1, 1e-6);
                break;
            case 3:
                result = MeterManMeasureCurrentDC34401A(box, 1.0, 1e-5);
                break;
            default:
                return INVALID_FLOAT;
        }
    }
    else if ( MeterManIs3458A(box)) {
        // use autorange and other default values for HP3458A
        MeterManConfigure3458ACurrentDC(box);
        result = MeterManMeasure3458A(box);
    }
    
    StiTesterBoard* board = (StiTesterBoard*) GetTestHeadBoard(SBBSLOT, TH_SLOT_SBB);
    if (board)
        board->ShadowDVMRange(SBA_DVM_MODE_CURRENT, meterRange);
    return result;
}


double MeterManMeasureVoltage(unsigned int box, int meterRange) {
    double result = INVALID_FLOAT;
    
    if( MeterManIsDC34401A(box)) {
        switch (meterRange) {
            case 0:
                result = MeterManMeasureVoltageDC34401A(box, 1, 0.00001);
                break;
            case 1:
                result = MeterManMeasureVoltageDC34401A(box, 10, 0.0001);
                break;
            case 2:
                result = MeterManMeasureVoltageDC34401A(box, 100, 0.001);
                break;
            default:
                return INVALID_FLOAT;
        }
    }
    else if ( MeterManIs3458A(box)) {
        // use autorange and other default values for HP3458A
        MeterManConfigure3458AVoltageDC(box);
        result = MeterManMeasure3458A(box);
    }
    
    StiTesterBoard* board = (StiTesterBoard*) GetTestHeadBoard(SBBSLOT, TH_SLOT_SBB);
    if (board)
        board->ShadowDVMRange(SBA_DVM_MODE_VOLTAGE, meterRange);
    return result;
}


static void ShadowMeterMeasure(SBA_DVM_MODE mode, double measure, double range, double resolution) {
    StiTesterBoard* board = (StiTesterBoard*) GetTestHeadBoard(SBBSLOT, TH_SLOT_SBB);
    if (board)
        board->ShadowDVMMeasure(mode, measure, range, resolution);
}

double MeterManMeasureVoltageDC34401A(unsigned int box, double range, double resolution) {
    double value = 0.0;
    if (box < GPIB_DEVICES)
        if (devicePresent[box]) {
            char meterString[128];
            char command[128];
            MakeMeasureCommand34401A(command, "MEASure:VOLTage:DC? ", range, resolution);
            MeterManWriteGpib(box, command);
            MeterManReadGpib(box, meterString, 78);
            sscanf(meterString, "%lf", &value);
            ShadowMeterMeasure(SBA_DVM_MODE_VOLTAGE, value, range, resolution);
        }
    return value;
}

typedef struct {        // range accuracy of DVM 34401A
    double range;
    double Acc_reading;     // % of reading
    double Acc_range;       // % of range
} DVM_Acc;

static DVM_Acc rng_acc[] = {{1000.0, 0.0045, 0.0010},   // ranges and their accuracy values
{0100.0, 0.0045, 0.0006},       // taken from Agilent 34401A spec.
{0010.0, 0.0035, 0.0005},       // (http://cp.literature.agilent.com/litweb/pdf/5968-0162EN.pdf)
{0001.0, 0.0040, 0.0007},
{0000.1, 0.0050, 0.0035} };
static const unsigned int num_ranges = sizeof( rng_acc ) / sizeof( rng_acc[0] );
static const double base_resolution_34401A = 0.00001;



double MeterManMeasureCurrentDC34401A(unsigned int box, double range, double resolution) {
    double value = 0.0;
    if (box < GPIB_DEVICES)
        if (devicePresent[box]) {
            char meterString[128];
            char command[128];
            MakeMeasureCommand34401A(command, "MEASure:CURRent:DC? ", range, resolution);
            MeterManWriteGpib(box, command);
            MeterManReadGpib(box, meterString, 78);
            sscanf(meterString, "%lf", &value);
            ShadowMeterMeasure(SBA_DVM_MODE_CURRENT, value, range, resolution);
        }
    return value;
}

BOOL MeterManIsURV5( unsigned int box ) {
//---------------------------------------------------------------------------
// Determine if this GPIB address is a URV5/URV55.
//---------------------------------------------------------------------------
    if (IsHWEmulating())
        return TRUE;
    
    if (    box < GPIB_DEVICES &&
            devicePresent[box] &&
            strstr(gPibIdStrings[box], "URV5" ) )
        return TRUE;
    else
        return FALSE;
}

BOOL MeterManIsNrp( unsigned int box ) {
//---------------------------------------------------------------------------
// Determine if this GPIB address is a URV5/URV55.
//---------------------------------------------------------------------------
    if (IsHWEmulating())
        return TRUE;
    
    if (box == RF_NRPZ11_METER &&
            usbDevicePresent[box-GPIB_DEVICES])
        return TRUE;
    else
        return FALSE;
}



BOOL MeterManRearTerminalsConnected34401A(unsigned int box) {
    BOOL    rearTermConnected = FALSE;
    char    buffer[80];
    
    if (IsHWEmulating())
        return TRUE;
    
    if (box < GPIB_DEVICES) {
        if (devicePresent[box]) {
            
            sprintf(buffer, "ROUT:TERM?");
            MeterManWriteGpib(box, buffer);
            MeterManReadGpib(box, buffer, 78);
            if (*buffer == 'R')
                rearTermConnected = TRUE;
        }
    }
    return rearTermConnected;
}

BOOL MeterManSetCalibrationStr3458A(UINT box, const char* calStr) {
    char meterStr[1024]="";
    
    if (IsHWEmulating()) {
        return TRUE;
    }
    
    if ( MeterManIs3458A( box ) ) {
        sprintf( meterStr, "CALSTR %s", calStr );
        MeterManWriteGpib( box, meterStr );
        return TRUE;
    } else {
        return FALSE;
    }
}


double MeterManGetInternalTemperature3458A(UINT box) {
    double rtnTemp = 0.0;
    char meterStr[80];
    
    if (IsHWEmulating()) {
        return 25.0; // degrees centigrade
    }
    
    if( !MeterManIs3458A( box ) ) {
        return 0;
    }
    
    MeterManWriteGpib( box, "TEMP?" );
    Cosmos::MicroSecDelay::wait(10000);
    MeterManReadGpib( box, meterStr, 78 );
    sscanf(meterStr, "%lf", &rtnTemp);
    return rtnTemp;
}

BOOL MeterManIs3458A(UINT box) {
    if (IsHWEmulating()) {
        return TRUE;
    }
    
    if ( box < GPIB_DEVICES &&
            devicePresent[box] &&
            strstr( gPibIdStrings[box], "HP3458A" ) ) {
        return TRUE;
    } else {
        return FALSE;
    }
}

BOOL MeterManIsDC34401A(UINT box) {
    if (IsHWEmulating()) {
        return TRUE;
    }
    
    if ( box < GPIB_DEVICES &&
            devicePresent[box] &&
            strstr( gPibIdStrings[box], "34401A" ) ) {
        return TRUE;
    } else {
        return FALSE;
    }
}

BOOL MeterManRearTerminalsConnected3458A(UINT box) {
    char meterStr[80];
    int termNum = 0;
    
    if (IsHWEmulating()) {
        return TRUE;
    }
    
    if( !MeterManIs3458A( box ) ) {
        return FALSE;
    }
    
    MeterManWriteGpib( box, "TERM?" );
    MeterManReadGpib( box, meterStr, 78 );
    sscanf(meterStr, "%d", &termNum);
    // REAR = 2, FRONT = 1
    return (termNum == 2)? TRUE: FALSE;
}

BOOL MeterManRearTerminalsConnected(UINT box) {
    if (IsHWEmulating()) {
        return TRUE;
    }
    
    if ( MeterManIs3458A(box) ) {
        return MeterManRearTerminalsConnected3458A(box);
    }
    
    if( MeterManIsDC34401A(box) ) {
        return MeterManRearTerminalsConnected34401A(box);
    }
    
    return FALSE;
}

BOOL MeterManConfigure3458AVoltageDC(UINT box, double rngV, BOOL doReset, double nplc, int displayDigits) {
    char cmdStr[1024];
    
    if (IsHWEmulating()) {
        return TRUE;
    }
    
    if(!MeterManIs3458A(box)) {
        return FALSE;
    }
    
    if( doReset ) {
        Initialize3458A(box);
    }
    
    if( rngV == INVALID_FLOAT ) {
        rngV = -1; // set to autorange
    }
    sprintf(cmdStr, "DCV,%E;", rngV);
    MeterManWriteGpib( box, cmdStr);
    
    sprintf(cmdStr, "NPLC %E;", nplc);
    MeterManWriteGpib( box, cmdStr);
    
    sprintf(cmdStr, "NDIG %d;", displayDigits);
    MeterManWriteGpib( box, cmdStr);
    
    // Note: NPLC and RES commands interact
    // According to the HP3458A, if RES is specified after NPLC
    // then the meter will satisfy the command that specifies greater resolution
    // MeterManWriteGpib( box, "RES 1E-6"); // Don't set for now
    
    return TRUE;
}

BOOL MeterManConfigure3458ACurrentDC(UINT box , double rngI, BOOL doReset, double nplc, int displayDigits) {
    char cmdStr[1024];
    
    if (IsHWEmulating()) {
        return TRUE;
    }
    
    if(!MeterManIs3458A(box)) {
        return FALSE;
    }
    
    if( doReset ) {
        Initialize3458A(box);
    }
    
    if( rngI == INVALID_FLOAT ) {
        rngI = -1; // set to autorange
    }
    sprintf(cmdStr, "DCI,%E;", rngI);
    MeterManWriteGpib( box, cmdStr);
    
    sprintf(cmdStr, "NPLC %E;", nplc);
    MeterManWriteGpib( box, cmdStr);
    
    sprintf(cmdStr, "NDIG %d;", displayDigits);
    MeterManWriteGpib( box, cmdStr);
    
    // Note: NPLC and RES commands interact
    // According to the HP3458A, if RES is specified after NPLC
    // then the meter will satisfy the command that specifies greater resolution
    // MeterManWriteGpib( box, "RES 1E-6"); // Don't set for now
    
    return TRUE;
}

double MeterManMeasure3458A(UINT box) {
    double retVal = 0.0;
    char meterStr[80];
    
    if (IsHWEmulating()) {
        return 0;
    }
    
    if(!MeterManIs3458A(box)) {
        return INVALID_FLOAT;
    }
    
    MeterManWriteGpib( box, "TRIG SGL" );
    MeterManReadGpib( box, meterStr, 78 );
    sscanf(meterStr, "%lf", &retVal);
    
    return retVal;
}


