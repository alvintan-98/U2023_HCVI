////////////////////////////////////////////////////////////////////////////////
// LTX-Credence 2012, Henry Benson
// VS1K driver hardware interface
////////////////////////////////////////////////////////////////////////////////
#include "InitTester.h"
#undef min
#undef max
//#include "UnisonDriver.h"
#include "vs1k.h"
#include "vs1kcaldata.h"
#include <cmath>

using namespace UTL;

const double fltepsilon = std::numeric_limits<double>::epsilon();
const double dblepsilon = std::numeric_limits<double>::epsilon();

extern UINT VS1KDebug;

//FROG aargh -- need to keep track of bulk voltage.  Look for a way out.
double vs1k_bulk_voltage[OEM_TOTAL_SLOTS];

static StiSba* Sba = NULL;
static UTL_DELAY_MANAGER *DelayMan = NULL;

// pointer to calibration object
VS1K_CALDATA *VS1KCalData = NULL;


// Given arrays of (slot, chan) pairs, map them into a list of slots, and a bitwise
// encoding of the channels used for that slot.
void CollateSlotsChans(const UINT* slots, const UINT* chans, int count, UINT* slotlist, UINT *chanmasks, int &slotcount)
{
    int idx, sidx;
    
    // Failsafe.  Really shouldn't happen, but behave reasonably just in case.
    if (count == 0) {
        slotcount = 0;
        return;
    }
    
    // Seed the first one
    slotlist[0] = slots[0];
    chanmasks[0] = 1 << (chans[0] - 1);
    slotcount = 1;
    
    // Now run through the rest
    for (idx = 1; idx < count; idx++) {

        // Look for an existing slot entry, and add this channel if found
        for (sidx = 0; sidx < slotcount; sidx++) {
            
            if (slots[idx] == slotlist[sidx]) {
                chanmasks[sidx] |= 1 << (chans[idx] - 1);
                break;
            }
            
        }
        
        // If we hit the end, we didn't find it, so add it to the list
        // Note, we silently stop adding when we hit the max number of boards --
        // this is OK since any config errors have already occurred long ago
        if ((sidx == slotcount) && (slotcount < VS1K_MAX_BOARDS)) {
            slotlist[slotcount] = slots[idx];
            chanmasks[slotcount] = 1 << (chans[idx] - 1);
            slotcount++;
        }
    }
}


// Constructor
VS1K_HARDWARE::VS1K_HARDWARE ()
{
    // Get the SBA driver
    // See /vobs/idrivers/system/system_x/system_x.cpp
    Sba = (StiSba*) GetIDriverPointer(TH_SLOT_SSBA);
    DelayMan = UTL_DELAY_MANAGER::GetDelayManager();

    // get cal object pointer
    VS1KCalData = VS1K_CALDATA::GetVS1KCalObject();
}




// Read back status to see if the bulk supply is up
// Formerly BulkOK
bool VS1K_HARDWARE::CheckBulk(const UINT slot)
{
  if (SYS.TesterSimulated())
      return true;

  else {
      UINT reg = ReadReg(slot, 0, BULK_CTRL_STS);
      bool ret = reg & BULK_OK;
    
      if (VS1KDebug & VS1K_DEBUG_VERBOSE)
          std::cout << "CheckBulk: returning " << ret << std::endl;

      return(ret);
  }
}    

// Check the bulk interlock
bool VS1K_HARDWARE::CheckBulkInterlock(const UINT slot)
{
    if (VS1KDebug & VS1K_DEBUG_VERBOSE)
        std::cout << "VS1K CheckBulkInterlock: Checking bulk interlock" << std::endl;

    if (!SYS.TesterSimulated()) {
        UINT reg = ReadReg(slot, 0, BULK_CTRL_STS);
        if ((reg & BULK_INTERLOCK) != BULK_INTERLOCK) {
            std::cout << "_VS1K CheckBulkInterlock: Error: Interlock to Bulk Supply is inactive" << std::endl;
            return (false);
        }
    }

    return (true);
}

// Check the cable interlocks
bool VS1K_HARDWARE::CheckCableInterlocks(const UINT slot)
{
    if (VS1KDebug & VS1K_DEBUG_VERBOSE)
        std::cout << "VS1K CheckCableInterlocks: Checking cable interlocks" << std::endl;

    if (!SYS.TesterSimulated() && 
        !(VS1KDebug & VS1K_DEBUG_INTERNAL_TESTBED)) {
        UINT reg = ReadReg(slot, 0, BULK_CTRL_STS);
        if ((reg & CSR_CABLE_INTERLOCKS) != CSR_CABLE_INTERLOCKS) {
            std::cout << "_VS1K CheckCableInterlocks: Error: Cable Interlock is down" << std::endl;
            return (false);
        }
    }

    return (true);
}

bool VS1K_HARDWARE::CheckTemperature(const UINT slot)
////////////////////////////////////////////////////////////////////////////////
// Check VS1K Temperature, and wait for cooldown if necessary.
// Return true if there is a temperature problem, false if not.
{
  bool board_temp_fault, chan_temp_fault, temp_fault = true;
  UINT channel_temp_faults;
  const int timeout = 60;  // seconds to wait before timeout
  int count = timeout;

  do {

      if (ReadReg(slot, 0, BULK_CTRL_STS) & BOARD_TEMP_FAULT)
        board_temp_fault = true;
      else
        board_temp_fault = false;
         
      if (ReadReg(slot, 0, CH_TEMP_FAULT_STS) & 0xff) 
        chan_temp_fault = true;
      else
        chan_temp_fault = false;
         
      temp_fault = board_temp_fault || chan_temp_fault;
        
      if (temp_fault)
          std::cout << "VS1K Temperature fault, waiting..." << std::endl;
        
        if (count != timeout)
          DelayMan->Wait (1);
        
          count--;
}   while ((count > 0) && temp_fault) ;
        
  return(temp_fault);
    
}

// Clear the out of energy bit for the channel.  This turns the channel back on.
void VS1K_HARDWARE::ClearOutOfEnergy(const UINT slot, const UINT channel)
{
    WriteReg(slot, 0, CH_ENERGY_CSR, NO_ENERGY << (channel - 1));
}



void VS1K_HARDWARE::Connect(const UINT *slot_ary, const UINT *chan_ary, int count, VI_CONNECT_MODE mode)
{
    UINT slots[VS1K_MAX_BOARDS];
    UINT chanmasks[VS1K_MAX_BOARDS];
    int slotcount;

    CollateSlotsChans(slot_ary, chan_ary, count, slots, chanmasks, slotcount);

    // Loop through each board
    for (int idx = 0; idx < slotcount; idx++)
        Connect(slots[idx], chanmasks[idx], mode);
}

void VS1K_HARDWARE::Connect(const UINT slot, const UINT chanmask, VI_CONNECT_MODE mode)
{

    // we know we only get called if the connection is changing

    if ((mode == VI_MODE_LOCAL) || (mode == VI_MODE_REMOTE)) 
        {
            // open the alt relay if any of them are closed
            UINT word = ReadReg(slot, 0, CH_REL_ALT_F);
            if (word & chanmask)
                WriteReg(slot, 0, CH_REL_ALT_F, word & ~chanmask);

            // set guard to force and not to ground
            word = ReadReg(slot, 0, CH_REL_GUARDS);
            word &= ~chanmask;
            word |= (chanmask << 8);
            WriteReg(slot, 0, CH_REL_GUARDS, word);
            
            // close the direct relay
            word = ReadReg(slot, 0, CH_REL_FORCE_HI);
            word |= chanmask;
            WriteReg(slot, 0, CH_REL_FORCE_HI, word);
        }
    
    else if (mode == VI_MODE_THROUGH)
    {
        // open the direct relay if any of them are closed
        UINT word = ReadReg(slot, 0, CH_REL_FORCE_HI);
        if (word & chanmask)
            WriteReg(slot, 0, CH_REL_FORCE_HI, word & ~chanmask);

        // ground the guard
        word = ReadReg(slot, 0, CH_REL_GUARDS);
        word |= chanmask;
        WriteReg(slot, 0, CH_REL_GUARDS, word);

        // close the alt relay
        word = ReadReg(slot, 0, CH_REL_ALT_F);
        word |= chanmask;
        WriteReg(slot, 0, CH_REL_ALT_F, word);
    }

}

void VS1K_HARDWARE::Connect1(const UINT slot, const UINT chan, VI_CONNECT_MODE mode)
{
    Connect(slot, 1 << (chan - 1), mode);
}


void VS1K_HARDWARE::ConnectChanCalbus(const UINT slot, const UINT channel, bool connecthi, bool connectlo)
{
    UINT ch0 = channel - 1;
    UINT bitmask = (REL_CAL_HI | REL_CAL_LO) << ch0;
    UINT mymask = ((connecthi ? REL_CAL_HI : 0) | (connectlo ? REL_CAL_LO : 0)) << ch0;
    UINT reg = ReadReg(slot, 0, CH_REL_CAL_HI_LO);

    reg = (reg & ~bitmask) | mymask;
    WriteReg(slot, 0, CH_REL_CAL_HI_LO, reg);
    DelayMan->QueueSystemDelay(3.0e-3);
}

void VS1K_HARDWARE::ConnectRelMeasShort(const UINT slot, const UINT channel, bool connect)
{
    UINT ch0 = channel - 1;
    UINT bitmask = REL_MEAS_SHORT << ch0;
    UINT reg = ReadReg(slot, 0, CH_REL_CAL_HI_LO);

    if (connect)
        WriteReg(slot, 0, CH_REL_MEAS_SHORT, reg | bitmask);
    else
        WriteReg(slot, 0, CH_REL_MEAS_SHORT, reg & ~bitmask);

    DelayMan->QueueSystemDelay(3.0e-3);
}

void VS1K_HARDWARE::ConnectSysCalbus(const UINT slot, bool connecthi, bool connectlo)
{
#if 0
    UINT sysbits = (connecthi ? CAL_SYSCALBUS_HI : 0) | (connectlo ? CAL_SYSCALBUS_LO : 0) 
						| CAL_HI_FS_OUT | CAL_LO_TO_GND;
#else
	UINT sysbits = (connecthi ? CAL_SYSCALBUS_HI : 0) | (connectlo ? CAL_SYSCALBUS_LO : 0) 
						| CAL_DIV100_OUT | CAL_HI_DIV100_IN | CAL_LO_TO_GND;
#endif

    UINT sysrel = ReadReg(slot, 0, CAL_BUS_REL_CTRL);

    // FROG this trashes all the other bits.  Fix that.
    if (sysrel != sysbits)
        WriteReg(slot, 0, CAL_BUS_REL_CTRL, sysbits);
}


void VS1K_HARDWARE::ConnectMS(const UINT slot, const UINT chan, VI_CONNECT_MS_MODE mode)
{
    UINT bits;

    UINT reg = ReadReg(slot, 0, CH_REL_MEAS_HI_LO);

    if (mode == VI_CONNECT_MS_HS)
        bits = REL_MEAS_HI;
    else if (mode == VI_CONNECT_MS_LS)
        bits = REL_MEAS_LO;
    else
        bits = REL_MEAS_HI | REL_MEAS_LO;

    bits = bits << (chan-1);

    // Already checked for redundancy by the caller, so just write it
    WriteReg(slot, 0, CH_REL_MEAS_HI_LO, reg | bits);

    DelayMan->QueueSystemDelay(1.0e-6);

}




void VS1K_HARDWARE::ConnectVM(const UINT slot, const UINT channel, VI_MEASURE_TYPE meas_type)
{

    UINT pbits, mbits;

    switch (meas_type) {

        case VI_MEASURE_V:
        case VI_MEASURE_V_I:
        case VI_MEASURE_VDIFF:
            // Measure the FORCE_HI voltage
            pbits = VM_MUX_P_HI_FORCE_100;
            mbits = VM_MUX_M_GND;
            break;

        case VI_MEASURE_MS_HS:
            pbits = VM_MUX_P_SENSE_P;
            mbits = VM_MUX_M_GND;
            break;

        case VI_MEASURE_MS_LS:
            // We are going to route sense_m to the POSITIVE vm input.  
            // Might be backwards, not sure.
            pbits = VM_MUX_P_SENSE_M;
            mbits = VM_MUX_M_GND;
            break;

        case VI_MEASURE_MS_DIFF:
            pbits = VM_MUX_P_SENSE_P;
            mbits = VM_MUX_M_SENSE_M;
            break;

        case VI_MEASURE_GROUND:            
            pbits = VM_MUX_P_GND;
            mbits = VM_MUX_M_GND;
            break;

        case VI_MEASURE_THEVENIN:
            // Not implemented yet
            break;

        // Default does nothing.
        default:
            break;
    }

    ConnectVMInternal(slot, channel, pbits, mbits);
}

// Make internal voltmeter connections as well as the actual user-level ones
void VS1K_HARDWARE::ConnectVMInternal(const UINT slot, const UINT channel, UINT pbits, UINT mbits)
{

    //    std::cout << std::hex << "Connect VM internal pbits = " << pbits << ", mbits = " << mbits << std::endl;

    WriteReg(slot, channel, CHN_MV_INPUT_MUX, pbits | mbits);

    // Settling time for the mux
    DelayMan->QueueSystemDelay(210e-9);
}


void VS1K_HARDWARE::Debug(UINT modes, bool onoff)
{
    // Set or clear the appropriate debug bit(s), see VS1Khdw.h for definitions
    if (onoff)
        VS1KDebug |= modes;
    else
        VS1KDebug &= ~modes;
}

void VS1K_HARDWARE::Disconnect(const UINT slot, const UINT chanmask, VI_CONNECT_MODE connectmode, VI_GUARD_MODE guardmode)
{

    if ((connectmode == VI_MODE_LOCAL) || (connectmode == VI_MODE_REMOTE))
        {
            // open the direct relay
            UINT word = ReadReg(slot, 0, CH_REL_FORCE_HI);
            word &= ~chanmask;
            WriteReg(slot, 0, CH_REL_FORCE_HI, word);
            
            // Set the guard
            word = ReadReg(slot, 0, CH_REL_GUARDS);
            word &= (~chanmask << 8) + 0x00FF; // no force - need to protect guard channels already set
            if (guardmode == VI_GUARD_GROUNDED)
			{
                word |= chanmask;
			}
            else
			{
                word &= ~chanmask;
			}
            WriteReg(slot, 0, CH_REL_GUARDS, word);
        }

    else if (connectmode == VI_MODE_THROUGH)
        {
            // open the alt relay
            UINT word = ReadReg(slot, 0, CH_REL_ALT_F);
            word &= ~chanmask;
            WriteReg(slot, 0, CH_REL_ALT_F, word);

            // set guard to open
            word = ReadReg(slot, 0, CH_REL_GUARDS);
            word &= (~chanmask << 8); // no force
            word &= ~chanmask;
            WriteReg(slot, 0, CH_REL_GUARDS, word);
        }
}


void VS1K_HARDWARE::Disconnect1(const UINT slot, const UINT chan, VI_CONNECT_MODE connectmode, VI_GUARD_MODE guardmode)
{
    Disconnect(slot, 1 << (chan - 1), connectmode, guardmode);
}

void VS1K_HARDWARE::DisconnectChanCalbus(const UINT slot, const UINT channel)
{
    UINT mask = (REL_CAL_HI | REL_CAL_LO) << (channel - 1);
    UINT reg = ReadReg(slot, 0, CH_REL_CAL_HI_LO);
    WriteReg(slot, 0, CH_REL_CAL_HI_LO, reg & ~mask);
    DelayMan->QueueSystemDelay(3.0e-3);
}

void VS1K_HARDWARE::DisconnectSysCalbus(const UINT slot)
{
    // FROG this trashes all the other bits.  Fix that.
    WriteReg(slot, 0, CAL_BUS_REL_CTRL, CAL_OPEN);
    DelayMan->QueueSystemDelay(3.0e-3);
}


void VS1K_HARDWARE::DisconnectMS(const UINT slot, const UINT chan)
{
    UINT bits = (REL_MEAS_HI | REL_MEAS_LO) << (chan - 1);

    UINT reg = ReadReg(slot, 0, CH_REL_MEAS_HI_LO);

    // Open both relays
    WriteReg(slot, 0, CH_REL_MEAS_HI_LO, reg & ~bits);

    DelayMan->QueueSystemDelay(1.0e-6);

}



// Return true if timeout
bool VS1K_HARDWARE::DummyMeasure(const UINT* slot_ary, const UINT* chan_ary, int count, VI_MEASURE_TYPE meas_type)
{

    const int samples_i = 4;
    const int samples_v = 10;
    const double timeout = 1.0e-3;  // artifically large number

    UINT slots[VS1K_MAX_BOARDS];
    UINT chanmasks[VS1K_MAX_BOARDS];
    UINT startbits[VS1K_MAX_BOARDS];
    int slotcount;
    bool ret = false;

    CollateSlotsChans(slot_ary, chan_ary, count, slots, chanmasks, slotcount);

    // Load the number of samples
    for (int i = 0; i < count; i++) {
        if ((meas_type == VI_MEASURE_I) || (meas_type == VI_MEASURE_V_I))
            WriteReg(slot_ary[i], chan_ary[i], CHN_MI_N_SMPL, samples_i);
        if (meas_type != VI_MEASURE_I)
            WriteReg(slot_ary[i], chan_ary[i], CHN_MV_N_SMPL, samples_v);
    }

    // Start the measurement
    for (int i = 0; i < slotcount; i++) {

        startbits[i] = 0;

        if ((meas_type == VI_MEASURE_I) || (meas_type == VI_MEASURE_V_I))
            startbits[i] |= chanmasks[i] << 8;
        if (meas_type != VI_MEASURE_I)
            startbits[i] |= chanmasks[i];

        // Note, we do NOT wait for queued delays here, because we are
        // throwing out the results.
        WriteReg(slots[i], 0, CH_MEAS_START, startbits[i]);
    }


    // Wait for measurement to complete
    // Note, do NOT call WaitForMeasureDone() here, because it drops the
    // isink current back down.  Not that that was a terrible bug that took
    // days to find, or anything.
    for (int i = 0; i < slotcount; i++)
        ret |= TimeoutWait(slots[i], 0, CH_MEAS_START, startbits[i], 0, timeout);

    return(ret);
}


//Force a voltage
void VS1K_HARDWARE::ForceV (const UINT slot, const UINT channel, double vforce, double vrange)
{
    UINT dac_select, dac_data;
    UINT rangebits;

    //get the range bits
    if (vrange > 100.0)
        rangebits = FV_RNG_1000V;
    else
        rangebits = FV_RNG_100V;

    UINT oldrangebits = ReadReg(slot, channel, CHN_FV_RNG);
    
    // if new vrange less than old, write range first.
    // Note, if vrange = oldvrange, we don't reprogram it.
    if ((rangebits == FV_RNG_100V) && (oldrangebits == FV_RNG_1000V))
        WriteReg(slot, channel, CHN_FV_RNG, rangebits);

    double vfcal = VS1KCalData->ApplyCalFactorsFV(slot, channel, vforce, vrange);

    WriteChannelDAC(slot, channel, false, vfcal, vrange);

    // if new vrange greater than old, write value first.
    if ((rangebits == FV_RNG_1000V) && (oldrangebits == FV_RNG_100V))
        WriteReg(slot, channel, CHN_FV_RNG, rangebits);
}



double VS1K_HARDWARE::GetActualBandwidth(double bandwidth)
////////////////////////////////////////////////////////////////////////////////
// Given a requested bandwidth, return the next lowest legal bandwidth
{

  double chosenbw;

  // We assume we are passed a legal value
  // There's probably a classier way to do this
  if (bandwidth >= 1600) 
    chosenbw = 1600;
  else if (bandwidth >= 800) 
    chosenbw = 800;
  else if (bandwidth >=  400) 
    chosenbw = 400;
  else
    chosenbw = 200;

  return(chosenbw);

}

double VS1K_HARDWARE::GetActualFVRange(double vrange)
{
  double chosenvrange;

  // We assume we are passed a legal value
  if (vrange > 100) 
    chosenvrange = 1000.0;
  else
    chosenvrange = 100.0;

  return(chosenvrange);

}

double VS1K_HARDWARE::GetActualMVRange(double vrange)
// Given a requested voltage range, return the next highest legal range
{
  double chosenvrange;

  if (vrange > 500.0)
    chosenvrange = 1000.0;
  else if (vrange > 200.0)
    chosenvrange = 500.0;
  else if (vrange > 100.0)
    chosenvrange = 200.0;
  else
    chosenvrange = 100.0;
       
  return(chosenvrange);
}

double VS1K_HARDWARE::GetActualMIRange(double irange)
////////////////////////////////////////////////////////////////////////////////
// Given a requested current range, return the next highest legal range
{

  double chosenirange;

  // Assume we have a legal value
  if (irange > 2.0e-3) 
    chosenirange = 20.0e-3;
  else if (irange > 200.0e-6)
    chosenirange = 2.0e-3;
  else if (irange > 20.0e-6)
    chosenirange = 200.0e-6;
  else
    chosenirange = 20.0e-6;

  return (chosenirange);
}

bool VS1K_HARDWARE::Initialize(const UINT slot)
////////////////////////////////////////////////////////////////////////////////
// Initialize the VS1K in the specified slot
// Returns true if OK, false if error
{
    bool ret = true;

    if (VS1KDebug & VS1K_DEBUG_VERBOSE)
        std::cout << "VS1K Initialize, slot = " << slot << std::endl;

    // Invalidate cal data so we use nominal values
    VS1KCalData->SetValidFV(slot, false);
    VS1KCalData->SetValidMV(slot, false);
    VS1KCalData->SetValidMI(slot, false);

    // Read calfile if present
    if (!SYS.TesterSimulated()) {

        if (VS1KCalData->ReadCalFile(slot)) {

            std::string fileSerial = VS1KCalData->GetSerialNumber(slot);

//FROG Temporary hack until we get the linkage out of the diags
#ifdef VS1K_IS_DIAG            
            std::string boardSerial = (std::string)VIDIAG.GetSerialNumber(slot);
#else
            std::string boardSerial = VS1K_DRIVER::GetSerialNumber(slot);
#endif

            if (boardSerial != fileSerial) {
                std::cout << "VS1K_Initialize: Cal file serial numbers do not match, using nominal values for slot " << slot << std::endl;
                // Invalidate cal data so we use nominal values
                VS1KCalData->SetValidFV(slot, false);
                VS1KCalData->SetValidMV(slot, false);
                VS1KCalData->SetValidMI(slot, false);
            }
            else {
                std::cout << "VS1K_Initialize: Successfully read calfile for slot " << slot << std::endl;
            }
        }

        else
            std::cout << "VS1K_Initialize: Cannot read cal file, using nominal values for slot " << slot << std::endl;
    }

    // Start with the bulk at 0.0V, 0.0mA and powered off
    if (VS1KDebug & VS1K_DEBUG_VERBOSE)
        std::cout << "VS1K Initialize: Setting bulk to 0V, 0mA and powering off" << std::endl;

    // Check HV interlock to bulk, bail if inactive
    if (!CheckBulkInterlock(slot))
        return(false);

    bool	BulkIsDown = false;
    if ( !  CheckBulk( slot ) )
	{
		BulkIsDown = true;

		// Start with the bulk off
		ret = SetBulk(slot, 0.0, 0.0);
		PowerBulk(slot, false);
	}

    // Reset the board and FPGA 
    // we want relays open, open guards, all channel DACS to 0, default Isink on
    if (VS1KDebug & VS1K_DEBUG_VERBOSE)
        std::cout << "VS1K Initialize: Resetting FPGA" << std::endl;
    ResetSlot(slot, true, true);
    
    // Check the board and channel temperature alarms.  
    if (CheckTemperature(slot)) {
        std::cout << "VS1K Initialize: Temperature Check failed, exiting." << std::endl;
      return (false);
    }

	if ( BulkIsDown ) {						//	bulk is not yet up so bring it up
		// Power up the bulk
		ret &= PowerUpBulk(slot);
	}
	else if ( ! CheckBulk( slot ) )			//	start from scratch
	{
		// Start with the bulk off
		ret = SetBulk(slot, 0.0, 0.0);
		PowerBulk(slot, false);

		// Power up the bulk
		ret &= PowerUpBulk(slot);
	}
    if( ReadReg(slot, 0, BULK_POWER_ON) != BULK_POWER_ON_ENABLE)
    {
        printf( "\t	VS1K Bulk Power Supply for Slot %1d is OFF - powering up.\n", slot );

        // Start with the bulk off
        ret = SetBulk(slot, 0.0, 0.0);
        PowerBulk(slot, false);

        // Power up the bulk
        ret &= PowerUpBulk(slot);
    }
    ResetSlot(slot, true, true);
    return(ret);
}


//look in /vobs/testscape/Source/IDrivers/Sba for starters    
bool VS1K_HARDWARE::InitTemperatureSensors(const UINT slot, double tmin, double tmax)
{
    if (VS1KDebug & VS1K_DEBUG_VERBOSE)
        std::cout << "VS1K InitTemperatureSensors: low = " << tmin << " high = " << tmax << std::endl;
    
    if (SYS.TesterSimulated())
        return true;

    // Initialize the vs1k board's DS1621 chip
    if ( SetAlarmTemperature(slot, 0, tmin, tmax) == false ) 
	{
        std::cout << "VS1K InitTemperatureSensors: Error initializing temperature sensor chip" << std::endl;
        return false;
    }
    
    // Initialize the channel temperature sensors
    bool ret = true;
    for (UINT idx = 0; idx<VS1K_NUM_CHANNELS; idx++) {
		if ( SetAlarmTemperature(slot, idx+1, tmin, tmax) == false ) 
		{
            std::cout << "VS1K InitTemperatureSensors: Error initializing temperature sensor chip for channel " << idx+1 << std::endl;
            ret = false;
        }
    }

    // need a wait here, or else the first measurement is wrong
    DelayMan->Wait(300e-3); 

    return(ret);
    
}

// Measure all of the bulk parameters.
// WARNING: This routine is destructive to the user's measurement setup.
void VS1K_HARDWARE::MeasureBulk(const UINT slot, double& vprog, double& iprog, double& vmon, 
                                        double& imon, double& ref)
{
    const double range = 1000.0;
    const int samples = 32;
    const double timeout = 500e-3;  // arbitrarily large
    const double invalid_value = -10.0;  // good enough to fail all tests :-)

    UINT save_VS1KDebug;

    // Save away the debug mode, allow internal voltmeter connections, ignore cal
    save_VS1KDebug = VS1KDebug;
    VS1KDebug |= (VS1K_DEBUG_METER_INTERNAL | VS1K_DEBUG_CAL_BYPASS_FV | 
                  VS1K_DEBUG_CAL_BYPASS_MV | VS1K_DEBUG_CAL_BYPASS_MI);

    // Connect the channels
    // VPROG = CH1 DIRECT/2A
    ConnectVMInternal(slot, 1, VM_MUX_P_DIRECT_2A, VM_MUX_M_GND);
      
    // IPROG = CH2 DIRECT/2A
    ConnectVMInternal(slot, 2, VM_MUX_P_DIRECT_2A, VM_MUX_M_GND);

    // VMON = CH3 DIRECT/2A
    ConnectVMInternal(slot, 3, VM_MUX_P_DIRECT_2A, VM_MUX_M_GND);

    // IMON = CH4 DIRECT/2A
    ConnectVMInternal(slot, 4, VM_MUX_P_DIRECT_2A, VM_MUX_M_GND);

    // 10VREF = CH5 DIRECT/2
    ConnectVMInternal(slot, 5, VM_MUX_P_DIRECT_2, VM_MUX_M_GND);

    // Take the measurement.  Use the 1000V range and scale later.
    UINT slot_ary[] = {slot, slot, slot, slot, slot};
    UINT chan_ary[] = {1,2,3,4,5};
    UINT sample_ary[] = {samples, samples, samples, samples, samples};

    SetMeasureV(slot_ary, chan_ary, 5, range, samples);
    StartMeasure(slot_ary, chan_ary, sample_ary, 5, VI_MEASURE_V);
    bool timedout = WaitForMeasureDone(slot_ary, chan_ary, 5, VI_MEASURE_V, timeout);

    if (timedout)
        vprog = iprog = vmon = imon = ref = invalid_value;
    else {

        double raw_ary[5];

        for (int i = 0; i < 5; i++)
            raw_ary[i] = ReadMeasureAverage(slot_ary[i], chan_ary[i], VI_MEASURE_V, samples, range);
    
        // Scale the results.
        // Voltages are 10V full scale representing bulk voltage range
        // Currents are 10V full scale representing bulk current range
        // Reference is 10V full scale
        // vmon and imon are 1% low, so bump the values

        vprog = raw_ary[0] * 2.0 * (VS1K_BULK_FULL_SCALE_V / range);
        iprog = raw_ary[1] * 2.0 * (VS1K_BULK_FULL_SCALE_I / range);
        vmon = raw_ary[2] * 1.01 * 2.0 * (VS1K_BULK_FULL_SCALE_V / range);
        imon = raw_ary[3] * 1.01 * 2.0 * (VS1K_BULK_FULL_SCALE_I / range);
        ref = raw_ary[4] * (11.0/5.0) * (10.0 / range); // DIRECT/2 is off

    }

    // We used to disconnect the channels here (i.e. move the mux to the
    // ground input), but we don't bother anymore, since the next voltage
    // measurement will set the mux anyway

    // Restore the debug mode
    VS1KDebug = save_VS1KDebug;

    if (VS1KDebug & VS1K_DEBUG_VERBOSE)
        std::cout << "MeasureBulk: vprog = " << vprog << " iprog = " << iprog << " vmon = " << vmon << " imon = " << imon << " bulkref = " << ref << std::endl;


}


void VS1K_HARDWARE::PowerBulk(const UINT slot, bool onoff)
////////////////////////////////////////////////////////////////////////////////
// Turn the bulk supply on or off.
// Parameter:
//  onoff - true to turn the supply on, false to turn it off
//  Notes:
//   Since the bulk supply is shared among all 8 channels, other channels will be affected 
//   even though they may not be mentioned in the pin list.
{

  if (VS1KDebug & VS1K_DEBUG_VERBOSE) 
      std::cout << "PowerBulk:  slot " << slot << " onoff " << onoff << std::endl;
      
  UINT data = (onoff ? BULK_POWER_ON_ENABLE : 0);

  WriteReg(slot, 0, BULK_POWER_ON, data);
}

// Power Up bulk supply using initialization sequence
bool VS1K_HARDWARE::PowerUpBulk(const UINT slot)
{
    UINT reg, chan;
    double vprog, iprog, vmon, imon, bulkref, v;
    double bulk_min_v, bulk_max_v, bulk_min_i, bulk_max_i, imon_zero, expected_i;
    bool ret = true;

    // Values used to set and test bulk supply
    const double bulk_test_v = 100.0;
    const double bulk_test_i = 100.0e-3;
    const double test_isink = 600e-6;
    
    // Measurement tolerances
    const double bulk_tol_v_lower = 0.8;
    const double bulk_tol_v_upper = 1.2;
    const double bulk_tol_i_lower = 0.8;
    const double bulk_tol_i_upper = 1.2;

    // Start with everything off
    SetBulk(slot, 0.0, 0.0);
    PowerBulk(slot, false);

    // Shut off channel current sinks
    for (chan = 1; chan <= VS1K_NUM_CHANNELS; chan++)
        WriteChannelDAC(slot, chan, true, 0.0, 0.0);
    if (!SYS.TesterSimulated()) DelayMan->Wait (250e-3);

    // Measure the 10V reference on the bulk
    MeasureBulk(slot, vprog, iprog, vmon, imon, bulkref);
    if (VS1KDebug & VS1K_DEBUG_VERBOSE)
        std::cout << "VS1K PowerUpBulk: Bulk 10V reference is at " << bulkref << std::endl;

    if (!SYS.TesterSimulated() &&  ((bulkref < 9.0) || (bulkref > 11.0))) {
        std::cout << "VS1K PowerUpBulk: Internal error: Bulk reference is out of range, read " << bulkref << ", min = 9V, max = 11V" << std::endl;
      return(false);
    }

    // Measure Vmon and Imon, should be 0
    // Measure Vprog and Iprog, should be 0
    if (VS1KDebug & VS1K_DEBUG_VERBOSE)
        std::cout << "VS1K PowerUpBulk: vprog = " << vprog << " iprog = " << iprog << " vmon = " << vmon << " imon = " << imon << std::endl;

    if (!SYS.TesterSimulated() &&  ((vprog < -3.0) or (vprog > 3.0))) {
        std::cout << "VS1K PowerUpBulk: Internal error: Bulk voltage DAC is out of range, read " << vprog << ", min = -3.0V, max = 3.0V" << std::endl;
      return(false);
    }

    if (!SYS.TesterSimulated() && ((iprog < -0.5e-3) || (iprog > 0.5e-3))) {
        std::cout << "VS1K PowerUpBulk: Internal error: Bulk current DAC is out of range, read " << iprog << ", min = -0.5mA, max = 0.5mA" << std::endl;
      return(false);
    }
    
    if (!SYS.TesterSimulated() && ((vmon < -5.0) || (vmon > 5.0))) {
        std::cout << "VS1K PowerUpBulk: Internal error: Bulk voltage is out of range, read " << vmon << ", min = -5.0V, max = 5.0V" << std::endl;
      return(false);
    }
    
    if (!SYS.TesterSimulated() && ((imon < -1.0e-3) or (imon > 1.0e-3))) {
        std::cout << "VS1K PowerUpBulk: Internal error: Bulk current is out of range, read " << imon << ", min = -1.0mA, max = 1.0mA" << std::endl;
      return(false);
    }
    
    // Program vprog and iprog to a small test value  
    if (VS1KDebug & VS1K_DEBUG_VERBOSE)
        std::cout << "VS1K PowerUpBulk: Setting bulk to" << bulk_test_v << bulk_test_i << std::endl;
    SetBulk(slot, bulk_test_v, bulk_test_i);

    //  Measure vprog, iprog
    MeasureBulk(slot, vprog, iprog, vmon, imon, bulkref);
    if (VS1KDebug & VS1K_DEBUG_VERBOSE)
        std::cout << "VS1K PowerUpBulk: vprog = " << vprog << " iprog = " << iprog << std::endl;

    bulk_min_v = bulk_test_v * bulk_tol_v_lower;
    bulk_max_v = bulk_test_v * bulk_tol_v_upper;
    bulk_min_i = bulk_test_i * bulk_tol_i_lower;
    bulk_max_i = bulk_test_i * bulk_tol_i_upper;

    if (!SYS.TesterSimulated() && ((vprog < bulk_min_v) || (vprog > bulk_max_v))) {
        std::cout << "VS1K PowerUpBulk: Internal error: Bulk voltage DAC is out of range, read " << vprog << ", min = " << bulk_min_v << ", max = " << bulk_max_v << std::endl;
      SetBulk(slot, 0.0, 0.0);
      return(false);
    }
    
    if (!SYS.TesterSimulated() && ((iprog < bulk_min_i) || (iprog > bulk_max_i))) {
        std::cout << "VS1K PowerUpBulk: Internal error: Bulk current DAC is out of range, read " << iprog << ", min = " << bulk_min_i << ", max = " << bulk_max_i << std::endl;
      SetBulk(slot, 0.0, 0.0);
      return(false);
    }

    // Turn on HV enable and check again
    if (VS1KDebug & VS1K_DEBUG_VERBOSE)
        std::cout << "VS1K PowerUpBulk: Turning on bulk supply" << std::endl;
    PowerBulk(slot, true);
    if (!SYS.TesterSimulated()) DelayMan->Wait(100.0e-3);

    // Clear the safety interlock
    WriteReg(slot, 0, BULK_CTRL_STS, CTRL_SAFETY);

    MeasureBulk(slot, vprog, iprog, vmon, imon, bulkref);
    if (VS1KDebug & VS1K_DEBUG_VERBOSE)
        std::cout << "VS1K PowerUpBulk: vprog = " << vprog << " iprog = " << iprog << " vmon = " << vmon << " imon = " << imon << std::endl;

    if (!SYS.TesterSimulated() && ((vmon < bulk_min_v) || (vmon > bulk_max_v))) {
        std::cout << "VS1K PowerUpBulk: Internal error: Bulk voltage is out of range, read " << vmon << ", min = " << bulk_min_v << ", max = " << bulk_max_v << std::endl;
      SetBulk(slot, 0.0, 0.0);
      PowerBulk(slot, false);
      return(false);
    }
    
    if (!SYS.TesterSimulated() && ((imon < -2.0e-3) || (imon > 2.0e-3))) {
        std::cout << "VS1K PowerUpBulk: Internal error: Bulk current is out of range, read " << imon << ", min = -2.0mA, max = 2.0mA" << std::endl;
      SetBulk(slot, 0.0, 0.0);
      PowerBulk(slot, false);
      return(false);
    }

    // Save away the quiescent current, we will use it later
    imon_zero = imon;

    // Program isink to small test value, wait 250ms
    if (VS1KDebug & VS1K_DEBUG_VERBOSE)
        std::cout << "VS1K PowerUpBulk: Programming channel DAC current sinks to " << test_isink << std::endl;

    for (chan = 1; chan <= VS1K_NUM_CHANNELS; chan++)
      WriteChannelDAC(slot, chan, true, test_isink, 0.0);
    if (!SYS.TesterSimulated()) DelayMan->Wait (250e-3);

    // Check to be sure bulk supply is still up
    if (!CheckBulk(slot)) {
        std::cout << "VS1K PowerUpBulk: Bulk Supply is down" << std::endl;
      SetBulk(slot, 0.0, 0.0);
      PowerBulk(slot, false);
      return(false);
    }

    // Check for imon increase by (test value * 8)
    MeasureBulk(slot, vprog, iprog, vmon, imon, bulkref);
    if (VS1KDebug & VS1K_DEBUG_VERBOSE)
        std::cout << "VS1K PowerUpBulk: vmon = " << vmon << " imon = " << imon << std::endl;
     
    expected_i = imon_zero + (test_isink * VS1K_NUM_CHANNELS);
    bulk_min_i = expected_i * bulk_tol_i_lower;
    bulk_max_i = expected_i * bulk_tol_i_upper;

    if (!SYS.TesterSimulated() && ((imon < bulk_min_i) or (imon > bulk_max_i))) {
        std::cout << "VS1K PowerUpBulk: Internal error: Bulk current is out of range when programming test isink.  Read " << imon << ", min =" << bulk_min_i << ", max = " << bulk_max_i << std::endl;
      SetBulk(slot, 0.0, 0.0);
      PowerBulk(slot, false);
      return(false);
    }
     
    // Measure channel output V, should be 0.  

    const int samples = 32;
    const double vrange = 100;

    UINT slot_ary[VS1K_NUM_CHANNELS];
    UINT chan_ary[VS1K_NUM_CHANNELS];
    UINT sample_ary[VS1K_NUM_CHANNELS];

    for (int ch = 0; ch < VS1K_NUM_CHANNELS; ch++) {
        slot_ary[ch] = slot;
        chan_ary[ch] = ch+1;
        sample_ary[ch] = samples;
        ConnectVM(slot, ch+1, VI_MEASURE_V);
    }

    SetMeasureV(slot_ary, chan_ary, VS1K_NUM_CHANNELS, vrange, samples);
    StartMeasure(slot_ary, chan_ary, sample_ary, VS1K_NUM_CHANNELS, VI_MEASURE_V);
    bool timedout = WaitForMeasureDone(slot_ary, chan_ary, VS1K_NUM_CHANNELS,
                                       VI_MEASURE_V, 1);

    if (timedout) {
        std::cout << "VS1K PowerUpBulk: Timeout measuring channel voltages, shutting bulk supply down" << std::endl;
        SetBulk(slot, 0.0, 0.0);
        return(false);
    }

    for (int ch = 0; ch < VS1K_NUM_CHANNELS; ch++) {
        double v = ReadMeasureAverage(slot_ary[ch], chan_ary[ch], VI_MEASURE_V,
                                      samples, vrange);

        if (VS1KDebug & VS1K_DEBUG_VERBOSE)
            std::cout << "PowerUpBulk: Channel " << ch+1 << " Zero Voltage = " << v <<std::endl;

        if (fabs(v) > 3.0) {
            
	        std::cout << "VS1K PowerUpBulk: Channel voltage is out of range, read " << v << ", min = -3V, max = 3V" << std::endl;
            SetBulk(slot, 0.0, 0.0);
	        PowerBulk(slot, false);
            return(false);
        }
    }

    // Measure floating ammeter, should be near 0
    const double irange = 200e-6;
    SetMeasureI(slot_ary, chan_ary, VS1K_NUM_CHANNELS, irange, samples);
    StartMeasure(slot_ary, chan_ary, sample_ary, VS1K_NUM_CHANNELS, VI_MEASURE_I);
    timedout = WaitForMeasureDone(slot_ary, chan_ary, VS1K_NUM_CHANNELS,
                                       VI_MEASURE_I, 1);

    if (timedout) {
        std::cout << "VS1K PowerUpBulk: Timeout measuring channel currents, shutting bulk supply down" << std::endl;
        SetBulk(slot, 0.0, 0.0);
        return(false);
    }

    for (int ch = 0; ch < VS1K_NUM_CHANNELS; ch++) {
        double i = ReadMeasureAverage(slot_ary[ch], chan_ary[ch], VI_MEASURE_I,
                                      samples, irange);

        if (VS1KDebug & VS1K_DEBUG_VERBOSE)
            std::cout << "PowerUpBulk: Channel " << ch+1 << " Zero Current = " << i <<std::endl;

        if (fabs(i) > 10.0e-6) {
            
	        std::cout << "VS1K PowerUpBulk: Channel current is out of range, read " << i << ", min = -10uA, max = 10uA" << std::endl;
            SetBulk(slot, 0.0, 0.0);
	        PowerBulk(slot, false);
            return(false);
        }
    }

    // Check to be sure bulk supply is still up
    if (!CheckBulk(slot)) {
        std::cout << "VS1K PowerUpBulk: Bulk Supply is down" << std::endl;
      SetBulk(slot, 0.0, 0.0);
      return(false);
    }

    // Program bulk current to its default value, still keeping the voltage low
    if (VS1KDebug & VS1K_DEBUG_VERBOSE)
    SetBulk(slot, bulk_test_v, VS1K_BULK_DEFAULT_I);
    
    // Program isink to default value, wait 250ms
    if (VS1KDebug & VS1K_DEBUG_VERBOSE)
        std::cout << "VS1K PowerUpBulk: Programming channel DAC current sinks to" << VS1K_CHDAC_DEFAULT_ISINK << std::endl;
    for (chan = 1; chan <= VS1K_NUM_CHANNELS; chan++)
        WriteChannelDAC(slot, chan, true, VS1K_CHDAC_DEFAULT_ISINK, 0.0);
    if (!SYS.TesterSimulated()) DelayMan->Wait (250e-3);

    // Check to be sure bulk supply is still up
    if (!CheckBulk(slot)) {
        std::cout << "VS1K PowerUpBulk: Bulk Supply is down" << std::endl;
      SetBulk(slot, 0.0, 0.0);
      return(false);
    }
    // Measure the increase in imon
    MeasureBulk(slot, vprog, iprog, vmon, imon, bulkref);
    if (VS1KDebug & VS1K_DEBUG_VERBOSE)
        std::cout << "VS1K PowerUpBulk: vprog = " << vprog << " iprog = " << iprog << " vmon = " << vmon << " imon = " << imon << std::endl;

    expected_i = imon_zero + (VS1K_CHDAC_DEFAULT_ISINK * VS1K_NUM_CHANNELS);
    bulk_min_i = expected_i * bulk_tol_i_lower;
    bulk_max_i = expected_i * bulk_tol_i_upper;

    if (!SYS.TesterSimulated() && ((imon < bulk_min_i) || (imon > bulk_max_i))) {
        std::cout << "VS1K PowerUpBulk: Internal error: Bulk current is out of range when programming default isink.  Read " << imon << ", min =" << bulk_min_i << ", max = " << bulk_max_i << std::endl;
      SetBulk(slot, 0.0, 0.0);
      PowerBulk(slot, false);
      return(false);
    }

    // Ramp the bulk to the default value in 10V steps, waiting 20ms per step.
    // (That wait is in SetBulk())
    SetBulk(slot, VS1K_BULK_DEFAULT_V, VS1K_BULK_DEFAULT_I);
    
    // Check to be sure bulk supply is still up
    if (!CheckBulk(slot)) {
        std::cout << "VS1K PowerUpBulk: Bulk Supply is down" << std::endl;
      SetBulk(slot, 0.0, 0.0);
      PowerBulk(slot, false);
      return(false);
    }

    // Final measurement of bulk voltage and current, at desired values
    MeasureBulk(slot, vprog, iprog, vmon, imon, bulkref);
    if (VS1KDebug & VS1K_DEBUG_VERBOSE)
        std::cout << "VS1K PowerUpBulk: vprog = " << vprog << " iprog = " << iprog << " vmon = " << vmon << " imon = " << imon << std::endl;

    if (!SYS.TesterSimulated()) {
    
      bulk_min_v = VS1K_BULK_DEFAULT_V * bulk_tol_v_lower;
      bulk_max_v = VS1K_BULK_DEFAULT_V * bulk_tol_v_upper;
      bulk_min_i = VS1K_BULK_DEFAULT_I * bulk_tol_i_lower;
      bulk_max_i = VS1K_BULK_DEFAULT_I * bulk_tol_i_upper;

      if ((vprog < bulk_min_v) || (vprog > bulk_max_v)) {
          std::cout << "VS1K PowerUpBulk: Internal error: Bulk voltage DAC is out of range, read " << vprog << ", min = " << bulk_min_v << ", max = " << bulk_max_v << std::endl;
        SetBulk(slot, 0.0, 0.0);
        PowerBulk(slot, false);
        return(false);
      }
    
      if ((iprog < bulk_min_i) || (iprog > bulk_max_i)) {
          std::cout << "VS1K PowerUpBulk: Internal error: Bulk current DAC is out of range, read " << iprog << ", min = " << bulk_min_i << ", max = " << bulk_max_i << std::endl;
          SetBulk(slot, 0.0, 0.0);
          PowerBulk(slot, false);
          return(false);
      }
    
      if ((vmon < bulk_min_v) || (vmon > bulk_max_v)) {
          std::cout << "VS1K PowerUpBulk: Internal error: Bulk voltage is out of range, read " << vmon << ", min = " << bulk_min_v << ", max = " << bulk_max_v << std::endl;
          SetBulk(slot, 0.0, 0.0);
          PowerBulk(slot, false);
          return(false);
        }
    
        expected_i = imon_zero + (VS1K_CHDAC_DEFAULT_ISINK * VS1K_NUM_CHANNELS) + (VS1K_BULK_DEFAULT_V / 200e3);
        bulk_min_i = expected_i * bulk_tol_i_lower;
        bulk_max_i = expected_i * bulk_tol_i_upper;

        if ((imon < bulk_min_i) || (imon > bulk_max_i)) {
            std::cout << "VS1K PowerUpBulk: Internal error: Bulk current is out of range, read " << imon << ", min =" << bulk_min_i << ", max = " << bulk_max_i << std::endl;
          SetBulk(slot, 0.0, 0.0);
          PowerBulk(slot, false);
          return(false);
        }
        
    }

    // Knock the isinks back down to zero
    for (chan = 1; chan <= VS1K_NUM_CHANNELS; chan++)
        WriteChannelDAC(slot, chan, true, 0.0, 0.0);
    if (!SYS.TesterSimulated()) DelayMan->Wait (250e-3);


    // We're done.  Final check to be sure bulk supply is still up
    if (!CheckBulk(slot)) {
        std::cout << "VS1K PowerUpBulk: Bulk Supply is down" << std::endl;
      SetBulk(slot, 0.0, 0.0);
      PowerBulk(slot, false);
      return(false);
    }

    return(ret);
}


UINT VS1K_HARDWARE::ReadChannelDACRaw(const UINT slot, const UINT chan, bool iSink)
////////////////////////////////////////////////////////////////////////////////
// Read the raw value from the channel DAC.
{
  UINT dacdata, dacselect;

  // We assume slot and chan are valid.

  dacselect = CH_DAC_READ | (chan - 1);
    
    // Select the current or voltage DAC
  dacselect |= (iSink ? CH_DAC_PROG_ISINK : CH_DAC_PROG_FV);
    
  WriteReg(slot, 0, CH_DAC_SELECT, dacselect);
    
    // Dummy write
  WriteReg(slot, 0, CH_DAC_DATA, 0);
  DelayMan->Wait (4.0e-6);   
          
    dacdata = ReadReg(slot, 0, CH_DAC_DATA);
  return(dacdata);
    
}

UINT VS1K_HARDWARE::ReadEnergyAlarms(const UINT slot)
{
    return (SYS.TesterSimulated() ? 0 : ReadReg(slot, 0, CH_ENERGY_CSR));
}

double VS1K_HARDWARE::ReadEnergyLevel(const UINT slot, const UINT channel)
{
    const UINT samples = 32;
    const double range = 1000;
    double reserve;
    
    if (SYS.TesterSimulated())
        return 100.0;
    
    // If out of energy, return 0.0
    UINT energymask = NO_ENERGY << (channel - 1);
    UINT csr = ReadReg(slot, 0, CH_ENERGY_CSR);
    
    if (csr & energymask) {
        reserve = 0.0;
    }
    else {
        
        // Hook up the voltmeter
        ConnectVMInternal(slot, channel, VM_MUX_P_GND, VM_MUX_M_ENERGY_RESERVE);
        
        // Take a measurement
        SetMeasureV(slot, channel, range, samples);
        StartMeasure1(slot, channel, samples, VI_MEASURE_V);
        WaitForMeasureDone(slot, channel, VI_MEASURE_V, 1e-3);
        double raw = ReadMeasureAverage(slot, channel, VI_MEASURE_V, samples, range);
        
        // Calculate the reserve, as a percentage for the user.  Note the actual
        // scale of 4096 max -- the user range is irrelevant -- and that the meter
        // input is negative.  
        reserve = 100.0 - raw/-4.096;
        
        // return percentage between 0 and 100
        reserve = std::max(reserve, 0.0);
        reserve = std::min(reserve, 100.0);
    }
    
    return(reserve);
}

UINT VS1K_HARDWARE::ReadTemperatureAlarms(const UINT slot)
{
    return (SYS.TesterSimulated() ? 0 : ReadReg(slot, 0, CH_TEMP_FAULT_STS));
}

UINT VS1K_HARDWARE::ReadMeasureCurrentAlarms(const UINT slot)
{
    return (SYS.TesterSimulated() ? 0 : ReadReg(slot, 0, CH_MI_OVER_UNDER));
}

UINT VS1K_HARDWARE::ReadMeasureVoltageAlarms(const UINT slot)
{
    return (SYS.TesterSimulated() ? 0 : ReadReg(slot, 0, CH_MV_OVER_UNDER));
}

// Assuming a measurement has completed successfully, read back the average
double VS1K_HARDWARE::ReadMeasureAverage(const UINT slot, const UINT channel,
                                         VI_MEASURE_TYPE meas_type,
                                         int samples, double range)
{
    double ret;

    if ((meas_type == VI_MEASURE_I) || (meas_type == VI_MEASURE_V_I)) {

        double overrange;

          // Assume we have a legal value
        if (range > 2.0e-3) 
            overrange = OVERRANGE_MI_20MA;
        else if (range > 200.0e-6)
            overrange = OVERRANGE_MI_2MA;
        else if (range > 20.0e-6)
            overrange = OVERRANGE_MI_200UA;
        else
            overrange = OVERRANGE_MI_20UA;

		ULONG accumupper = ReadReg(slot, channel, CHN_MI_ACCM_H);
		ULONG accumlower = ReadReg(slot, channel, CHN_MI_ACCM_L);
		ULONG accumword = (accumupper << 16) | accumlower;
        double accum = (double)((int)accumword);
		double iraw = -1.0 * ((accum / samples) / 0x7fff) * range * overrange;
        ret = VS1KCalData->ApplyCalFactorsMI(slot, channel, iraw, range);
    }
    
    if (meas_type != VI_MEASURE_I) {

        double overrange = OVERRANGE_MV;

		ULONG accumupper = ReadReg(slot, channel, CHN_MV_ACCM_H);
        ULONG accumlower = ReadReg(slot, channel, CHN_MV_ACCM_L);
		ULONG accumword = (accumupper << 16) | accumlower;
        double accum = (double)((int)accumword);
		double vraw = ((accum / samples) / 0x7fff) * range * overrange;

        if (meas_type == VI_MEASURE_MS_LS)  //use sense_m
            ret = VS1KCalData->ApplyCalFactorsMV(slot, channel, false, vraw, range);
        else if (meas_type == VI_MEASURE_MS_DIFF) {  // adjust for both inputs
            ret = VS1KCalData->ApplyCalFactorsMV(slot, channel, true, vraw, range);
            ret = VS1KCalData->ApplyCalFactorsMV(slot, channel, false, ret, range);
        }
        else if (meas_type == VI_MEASURE_V_I)
            ret *= VS1KCalData->ApplyCalFactorsMV(slot, channel, true, vraw, range);
        else // use sense_p
            ret = VS1KCalData->ApplyCalFactorsMV(slot, channel, true, vraw, range);
    }

    return(ret);
}

// Assuming a measurement has completed successfully, read back the samples
void VS1K_HARDWARE::ReadMeasureSamples(const UINT slot, const UINT channel, VI_MEASURE_TYPE meas_type,
                                       int num_samples, double range, double *dest)
{
    UINT memaddr;

    if ((meas_type == VI_MEASURE_I) || (meas_type == VI_MEASURE_V_I)) {

        double overrange;

        // Assume we have a legal value
        if (range > 2.0e-3) 
            overrange = OVERRANGE_MI_20MA;
        else if (range > 200.0e-6)
            overrange = OVERRANGE_MI_2MA;
        else if (range > 20.0e-6)
            overrange = OVERRANGE_MI_200UA;
        else
            overrange = OVERRANGE_MI_20UA;

        double multfactor = range * overrange * -1; // positive flow is out of the instrument

        // Reset the memory adddress.  Note, resets all channels on the board.
        WriteReg(slot, 0, MEASMEM_RD_CNT_RST, 0);

        // Read back samples and fill the destination array
        for (UINT si = 0; si < num_samples; si++) {
            UINT raw = ReadReg(slot, channel, CHN_IMEAS_DATA);
            double sample = (double)((short)raw);
            double iraw = (sample/0x7fff) * multfactor;
            dest[si] = VS1KCalData->ApplyCalFactorsMI(slot, channel, iraw, range);
        }

    }

    if (meas_type != VI_MEASURE_I) {

        double overrange = OVERRANGE_MV;
        double multfactor = range * overrange;

        // Reset the memory adddress.  Note, resets all channels on the board.
        WriteReg(slot, 0, MEASMEM_RD_CNT_RST, 0);

        // Read back samples and fill the destination array
        for (UINT si = 0; si < num_samples; si++) {
            UINT raw = ReadReg(slot, channel, CHN_VMEAS_DATA);
            double sample = (double)((short)raw);
            double vraw = (sample/0x7fff) * multfactor;

            // FROG somewhat inefficient
            if (meas_type == VI_MEASURE_MS_LS)  //use sense_m
                dest[si] = VS1KCalData->ApplyCalFactorsMV(slot, channel, false, vraw, range);
            else if (meas_type == VI_MEASURE_MS_DIFF) {  // adjust for both inputs
                dest[si] = VS1KCalData->ApplyCalFactorsMV(slot, channel, true, vraw, range);
                dest[si] = VS1KCalData->ApplyCalFactorsMV(slot, channel, false, dest[si], range);
            }
            else // use sense_p
                dest[si] = VS1KCalData->ApplyCalFactorsMV(slot, channel, true, vraw, range);
        }
    }
}

UINT VS1K_HARDWARE::ReadReg(const UINT slot, const UINT chan, UINT addr)
////////////////////////////////////////////////////////////////////////////////
// Read a register.
// slot - the slot containing the VS1K board (one-based)
// chan - the channel on the board (one-based).  MUST BE ZERO if the register isn't channel based.
// addr - the address to be read
// Returns the data read.   Input parameters are assumed to be valid.

{
    USHORT data;

    //distinguish channel registers, shift the channel into the address
    if (chan != 0) 
        addr |= (chan << 4);

    Sba->ReadRegister(slot, addr, &data);

    if (VS1KDebug & VS1K_DEBUG_REGISTERS)
        std::cout << "VS1K Read:   slot " << slot << " channel " << chan << " address 0x" << std::hex << addr << " data 0x" << data << std::dec << std::endl;

    return((UINT)data);
}


// Return the number of samples remaining in a measurement
UINT VS1K_HARDWARE::ReadRemainingSamples(const UINT slot, const UINT channel, VI_MEASURE_TYPE meas_type)
{
    UINT reg, samples;

    if (meas_type == VI_MEASURE_I) 
        reg = CHN_RD_MI_REM_SMPL;
    else 
        reg = CHN_RD_MV_REM_SMPL;

    samples = ReadReg(slot, channel, reg);

    return(samples);
}





// Return the temperature measurement for the given slot and channel
// Channel = 0 returns the board temperature sensor
double VS1K_HARDWARE::ReadTemperature(const UINT slot, const UINT channel)
{

  if (SYS.TesterSimulated()) {
      return(25.0);
    }

  if (channel == 0)
    return (Sba->ReadTemperature(slot, 1, 1 ));
  else    
    return (Sba->ReadTemperature(slot, (channel - 1) & 0x7, CH_TEMP_I2C_BUSIF ));

}


void VS1K_HARDWARE::ResetSlot(const UINT slot, bool program_isink, bool isink_on)
{

  UINT chan;
  double dac_isink;

#if 0
	printf( "\t	Initial ReadReg Ctrl_Sts = %0#6X\n", ReadReg(slot, 0, BULK_CTRL_STS) );
#endif

    // Hit the SW reset bit on the FPGA	if unexpected status
	//
    if ( ( ReadReg( slot, 0, BULK_CTRL_STS) & 0xFBCF ) != 0x08C0)
	{
		WriteReg(slot, 0, BULK_CTRL_STS, BULK_SW_RESET);
		DelayMan->Wait (250e-3 + 10e-6);  // 10us for reset plus 250ms for channel dacs
#if 0
		printf( "\t	Final   ReadReg Ctrl_Sts = %0#6X\n", ReadReg(slot, 0, BULK_CTRL_STS) );
#endif
	}

#if 0
    // Initialize the temperature sensors
    InitTemperatureSensors(slot, VS1K_TEMPERATURE_LIMIT_MIN, VS1K_TEMPERATURE_LIMIT_MAX);
#endif

    // Temporary test - read them back just to see if they're working
    // double temp;
    // for (int i = 0; i <= VS1K_NUM_CHANNELS; i++)
    //     temp = ReadTemperature(slot, i);

    // Clear the safety interlock
    WriteReg(slot, 0, BULK_CTRL_STS, CTRL_SAFETY);
    DelayMan->Wait (10e-6);

#if 0
        printf( "\t	Post-clear   ReadReg Ctrl_Sts = %0#6X\n", ReadReg(slot, 0, BULK_CTRL_STS) );
#endif

    // Clear the energy latches
    WriteReg(slot, 0, CH_ENERGY_CSR, 0xFF00);
    
    // Take down the bulk on interlock or temperature fault, but NOT if out of energy
    WriteReg(slot, 0, DEBUG_REG, INTERLOCK_FAULT_DETECT | TEMP_FAULT_DETECT);
    
    WriteReg(slot, 0, CH_MEAS_START, 0);
    WriteReg(slot, 0, CH_MEAS_STOP, 0);
    WriteReg(slot, 0, CH_MV_FILTER, 0);
    WriteReg(slot, 0, CH_REL_GUARDS, 0);
    WriteReg(slot, 0, CAL_BUS_REL_CTRL, CAL_OPEN);
    WriteReg(slot, 0, CH_ICLMP_DIS, ICLMP_ENABLE);
    WriteReg(slot, 0, CH_ICLMP_GAIN, 0);
    WriteReg(slot, 0, CH_LOW_DROOP, 0);
    WriteReg(slot, 0, CH_REL_FORCE_HI, 0);
    WriteReg(slot, 0, CH_REL_ALT_F, 0);
    WriteReg(slot, 0, CH_REL_CAL_HI_LO, REL_CAL_OPEN);
    WriteReg(slot, 0, CH_REL_MEAS_HI_LO, 0);
    WriteReg(slot, 0, CH_REL_MEAS_FORCE, 0);
    WriteReg(slot, 0, CH_REL_MEAS_SHORT, 0);

    for (chan = 1; chan <= VS1K_NUM_CHANNELS; chan++) {
      WriteReg(slot, chan, CHN_FV_RNG, FV_RNG_100V);
      WriteReg(slot, chan, CHN_FV_GBW, FV_GBW_200HZ);
      WriteReg(slot, chan, CHN_MV_RNG, VM_RNG_1000V);
      WriteReg(slot, chan, CHN_MV_INPUT_MUX, 0);
      WriteReg(slot, chan, CHN_MI_RNG, MI_RNG_20UA);
      WriteReg(slot, chan, CHN_MV_N_SMPL, 128);
      WriteReg(slot, chan, CHN_MI_N_SMPL, 128);
      WriteReg(slot, chan, CHN_MV_S_RATE, VS1K_MV_SAMPLE_PERIOD_BITS);
      WriteReg(slot, chan, CHN_MI_S_RATE, VS1K_MI_SAMPLE_PERIOD_BITS);
    }
    DelayMan->Wait (RELAY_SETTLE_TIME);
                  
    // Program the channel DACs
    for (chan = 1; chan <= VS1K_NUM_CHANNELS; chan++) {

        // Force all voltages to 0
        WriteChannelDAC(slot, chan, false, 0.0, 1000);
        
        if (program_isink)
            WriteChannelDAC(slot, chan, true, (isink_on ? VS1K_CHDAC_DEFAULT_ISINK : 0), 0.0);

    }
    // Wait for DACS to settle
    DelayMan->Wait (250e-3);
    
    // Program the energy threshold to 50%
    SetEnergyThreshold(slot, 0.5);

    // Hit safety one last time just because.
    WriteReg(slot, 0, BULK_CTRL_STS, CTRL_SAFETY);
    DelayMan->Wait (10e-6);

#if 0
    printf( "\t	End of Reset   ReadReg Ctrl_Sts = %0#6X\n", ReadReg(slot, 0, BULK_CTRL_STS) );
#endif

}


void VS1K_HARDWARE::SetBandwidth(const UINT slot, const UINT channel, double bandwidth)
{

    UINT bits;

    // This function is passed an already-validated bandwidth, so just write the value
    if (bandwidth > 800) 
        bits = FV_GBW_1600HZ;
    else if (bandwidth > 400)
        bits = FV_GBW_800HZ;
    else if (bandwidth > 200)
        bits = FV_GBW_400HZ;
    else
        bits = FV_GBW_200HZ;

    WriteReg(slot, channel, CHN_FV_GBW, bits);
}


bool VS1K_HARDWARE::SetBulk(const UINT slot, double voltage, double ilimit)
////////////////////////////////////////////////////////////////////////////////
//  Set up the bulk supply
{
    UINT reg, dacvalue_v, dacvalue_i, regdata, clamps;
    double v;
    bool ret = true;

    // Adjust any out of range values.  No need to alert the user since this
    // is all internal.
    voltage = std::max(voltage, 0.0);
    voltage = std::min(voltage, VS1K_BULK_FULL_SCALE_V);
    ilimit = std::max(ilimit, 0.0);
    ilimit = std::min(ilimit, VS1K_BULK_FULL_SCALE_I);

    // Read back interlock, make sure it is active
    if (!SYS.TesterSimulated()) {
      reg = ReadReg(slot, 0, BULK_CTRL_STS);
      if ((reg & BULK_INTERLOCK) != BULK_INTERLOCK) {
          std::cout << "SetBulk: Error: Interlock to Bulk Supply is inactive" << std::endl;
                
            // If we're forcing zero volts, assume we're turning off, and proceed anyway.
            // Otherwise, bail out at this point.
            if (voltage != 0.0)
              return (false);
      }
    }
    
    // Program the current limit first.
    if (VS1KDebug & VS1K_DEBUG_VERBOSE)
        std::cout << "SetBulk: setting ilimit to " << ilimit << std::endl;
    ret &= WriteBulkDAC(slot, BULK_DAC_IPROG, ilimit);

    if (VS1KDebug & VS1K_DEBUG_VERBOSE)
        std::cout << "SetBulk: setting voltage to " << voltage << std::endl;

    // If we're lowering the voltage, just dump it. 
    if ((voltage < vs1k_bulk_voltage[slot]) || (voltage < 0.0001)) {
      ret &= WriteBulkDAC(slot, BULK_DAC_VPROG, voltage);
      vs1k_bulk_voltage[slot] = voltage;
    }

    //  If increasing, ramp it in 10V steps
    else    
      for (v = vs1k_bulk_voltage[slot]; v <= voltage; v += 10) {
          ret &= WriteBulkDAC(slot, BULK_DAC_VPROG, voltage);
          vs1k_bulk_voltage[slot] = voltage;
          if (!SYS.TesterSimulated()) DelayMan->Wait (20e-3) ;
      }

    // Wait for things to settle
    if (!SYS.TesterSimulated()) DelayMan->Wait (400e-3);

    return(ret);
    
}

// Sets the temperature alarm limits for the given slot and channel
// channel is one-based, 0 is the board temp sensor
bool VS1K_HARDWARE::SetAlarmTemperature(const UINT slot, const UINT channel, double low, double high)
{
	bool	result = true;

    if (VS1KDebug & VS1K_DEBUG_VERBOSE) 
        std::cout << "VS1K SetAlarmTemperature: ch = " << channel << " low = " << low << " high = " << high << std::endl;
    
	double	retHigh = 0.0;
	double	retLow	= 0.0;
    if (channel == 0)
	{
		result = Sba->SetAlarmTemperature(slot, low, high, 1, 1);		//	~185 msec to set
		Sba->GetAlarmTempSetPoints( slot, retLow, retHigh, 1, 1 );		//	~1.4 msec to read back
	}
    else    
	{
		result = Sba->SetAlarmTemperature(slot, low, high, (channel - 1) & 0x7, CH_TEMP_I2C_BUSIF);		//	~185 msec to set
		Sba->GetAlarmTempSetPoints( slot, retLow, retHigh, (channel - 1) & 0x7, CH_TEMP_I2C_BUSIF);		//	~1.4 msec to read back
	}

    // The temperature sensor chip has an incredibly long cycle time that
    // we can hopefully circumvent somehow.  Work is ongoing.
    DelayMan->Wait(600e-3);  
    
	return result;
}


bool VS1K_HARDWARE::SetCalISink(const UINT slot, double isink, double range)
////////////////////////////////////////////////////////////////////////////////
//  Program the cal isink
{

    UINT reg, dacvalue, regdata, clamps;
    double v, selectedrange;
    bool fortyma;
    bool ret = true;
    
    if (range > 40e-3) {
        std::cout << "VS1K SetCalISink: range " << range << " out of range: setting to 40mA" << std::endl;
        selectedrange = 40e-3;
        fortyma = true;
    }
    else if (range > 400e-6) {
        selectedrange = 40e-3;
        fortyma = true;
    }
    else {
        selectedrange = 400e-6;
        fortyma = false;
    }
    
    if ((isink < 0.0) || (isink > selectedrange)) {
        std::cout << "VS1K SetCalISink: isink " << isink << " out of range: min = 0mA, max =" << selectedrange << std::endl;
        return (false);
    }
    
    if (VS1KDebug & VS1K_DEBUG_VERBOSE)
        std::cout << "VS1K SetCalISink: setting cal isink to " << isink << " range = " << selectedrange << std::endl;

    // Scale the programmed value by 1.25% of range to compensate for circuit errors
    double isinkprog = std::min(((isink > 0.0) ? (isink + (range * 0.0125)) : 0.0), selectedrange);

    //    std::cout << std::endl << "isink = " << isink << "  isinkprog = " << isinkprog << "  range = " << selectedrange << std::endl;
    
    // Set the range
    regdata = ReadReg(slot, 0, CAL_BUS_REL_CTRL);
    if (fortyma)
        WriteReg(slot, 0, CAL_BUS_REL_CTRL, regdata | CAL_HI_ISINK_EN);
    else
        WriteReg(slot, 0, CAL_BUS_REL_CTRL, regdata & ~CAL_HI_ISINK_EN);

    // Write the DAC.  Pass in the normalized value.
    ret = WriteBulkDAC(slot, BULK_DAC_CAL_ISINK, isinkprog / (OVERRANGE_ISINK * selectedrange));
    return(ret);
    
}


void VS1K_HARDWARE::SetCompensation(const UINT slot, const UINT channel, VI_COMPENSATION_TYPE comp_type)
{
    UINT iclamps, lowdroops, bit;

    iclamps = ReadReg(slot, 0, CH_ICLMP_GAIN);
    lowdroops = ReadReg(slot, 0, CH_LOW_DROOP);

    bit = 1 << (channel - 1);
    if (comp_type == VI_COMP_MIN_RISE_TIME) {  // corresponds to old "highvoltage"
        iclamps |= bit;
        lowdroops |= bit;
    }
    else {
        iclamps &= ~bit;
        lowdroops &= ~bit;
    }

    WriteReg(slot, 0, CH_ICLMP_GAIN, iclamps);
    WriteReg(slot, 0, CH_LOW_DROOP, lowdroops);
}


bool VS1K_HARDWARE::SetEnergyThreshold(const UINT slot, double threshold)
{

    //Since we never really get to 100%, we will call 95% "full scale".
    const double fullscale = 0.95;

    //Normalize to 1.0 and write the DAC
    bool ret = WriteBulkDAC(slot, BULK_DAC_ENERGY, 1.0 - fullscale*threshold);

    return(ret);

}

void VS1K_HARDWARE::SetMeasureFilter(const UINT* slot_ary, const UINT* chan_ary, int count, VI_FILTER_TYPE filter)
{
    double settle;

    UINT slots[VS1K_MAX_BOARDS];
    UINT chanmasks[VS1K_MAX_BOARDS];
    int slotcount;

    CollateSlotsChans(slot_ary, chan_ary, count, slots, chanmasks, slotcount);

    // Loop through each board
    for (int idx = 0; idx < slotcount; idx++) {

        UINT filters = ReadReg(slots[idx], 0, CH_MV_FILTER);

        if (filter == VI_FILTER_LOW_PASS) {
            filters |= chanmasks[idx];
        }
        else {
            filters &= ~chanmasks[idx];
        }

        WriteReg(slots[idx], 0, CH_MV_FILTER, filters);
    }

    // Post the settling delay
    DelayMan->QueueSystemDelay(filter == VI_FILTER_LOW_PASS ? 500e-6 : 300e-6);
}


void VS1K_HARDWARE::SetMeasureFilter(const UINT slot, const UINT chan, VI_FILTER_TYPE filter)
{
    SetMeasureFilter(&slot, &chan, 1, filter);
}

void VS1K_HARDWARE::SetMeasureI(const UINT* slot_ary, const UINT* chan_ary, int count, double range, int samples)
{
    for (int i = 0; i < count; i++)
        SetMeasureI(slot_ary[i], chan_ary[i], range, samples);
}

void VS1K_HARDWARE::SetMeasureI(const UINT slot, const UINT channel, double range, int samples)
{

    UINT rangebits;

    //FROG this is hokey, should be using enums at this stage
    if (range > (2.0e-3 + dblepsilon))
        rangebits = MI_RNG_20MA;
    else if (range > (200.0e-6 + dblepsilon))
        rangebits = MI_RNG_2MA;
    else if (range > (20.0e-6 + dblepsilon))
        rangebits = MI_RNG_200UA;
    else
        rangebits = MI_RNG_20UA;

    WriteReg(slot, channel, CHN_MI_RNG, rangebits);
    WriteReg(slot, channel, CHN_MI_N_SMPL, (UINT)samples);

    // Bump up the sink current during the measurement
    WriteChannelDAC(slot, channel, true, VS1K_CHDAC_MEASUREI_ISINK, 0.0);

    // Wait 5ms for DACs to settle after changing current
    DelayMan->QueueSystemDelay (5.0e-3);

}

void VS1K_HARDWARE::SetMeasureV(const UINT* slot_ary, const UINT* chan_ary, int count, double range, int samples)
{
    for (int i = 0; i < count; i++)
        SetMeasureV(slot_ary[i], chan_ary[i], range, samples);
}


void VS1K_HARDWARE::SetMeasureV(const UINT slot, const UINT channel, double range, int samples)
{
    UINT rangebits;

    //FROG this is hokey, should be using enums at this stage
    if (range > (500.0 + dblepsilon))
        rangebits = VM_RNG_1000V;
    else if (range > (200.0 + dblepsilon))
        rangebits = VM_RNG_500V;
    else if (range > (100.0 + dblepsilon))
        rangebits = VM_RNG_200V;
    else
        rangebits = VM_RNG_100V;

    WriteReg(slot, channel, CHN_MV_RNG, rangebits);
    WriteReg(slot, channel, CHN_MV_N_SMPL, (UINT)samples);
}

void VS1K_HARDWARE::SetMeasureVDelay(const UINT slot, const UINT channel, UINT delay)
{

    UINT data = (delay == VS1K_MV_SAMPLE_PERIOD) ? VS1K_MV_SAMPLE_PERIOD_BITS
        : VS1K_MI_SAMPLE_PERIOD_BITS;

    WriteReg(slot, channel, CHN_MV_S_RATE, data);
}

void VS1K_HARDWARE::StartMeasure(const UINT* slot_ary, const UINT* chan_ary, 
                                 const UINT* sample_ary, int count,
                                 VI_MEASURE_TYPE meas_type)
{
    UINT slots[VS1K_MAX_BOARDS];
    UINT chanmasks[VS1K_MAX_BOARDS];
    int slotcount;

    CollateSlotsChans(slot_ary, chan_ary, count, slots, chanmasks, slotcount);

    // Bump the channel current for current measurements
    // in SetMeasure
    //if ((meas_type == VI_MEASURE_I) || (meas_type == VI_MEASURE_V_I))
    //        for (int i = 0; i < count; i++)
    //            WriteChannelDAC(slot_ary[i], chan_ary[i], true, 
    //                                  VS1K_CHDAC_MEASUREI_ISINK, 0.0);
    //
    //    DelayMan->QueueSystemDelay(5.0e-3);
                
    // Take a dummy measurement and throw it away, to avoid ADC startup issues
    DummyMeasure(slot_ary, chan_ary, count, meas_type);

    // Reload the number of samples, since DummyMeasure trashed it
    for (int i = 0; i < count; i++) {
        if ((meas_type == VI_MEASURE_I) || (meas_type == VI_MEASURE_V_I))
            WriteReg(slot_ary[i], chan_ary[i], CHN_MI_N_SMPL, (UINT)sample_ary[i]);
        if (meas_type != VI_MEASURE_I)
            WriteReg(slot_ary[i], chan_ary[i], CHN_MV_N_SMPL, (UINT)sample_ary[i]);
    }

    // Wait for all queued delays
    DelayMan->WaitForSystem();

    // Now do the actual start
    for (int i = 0; i < slotcount; i++) {

        UINT startbits = 0;

        if ((meas_type == VI_MEASURE_I) || (meas_type == VI_MEASURE_V_I))
            startbits |= chanmasks[i] << 8;
        if (meas_type != VI_MEASURE_I)
            startbits |= chanmasks[i];

        // Do the actual start
        WriteReg(slots[i], 0, CH_MEAS_START, startbits);
    }

}

void VS1K_HARDWARE::StartMeasure1(const UINT slot, const UINT channel, const UINT samples,
                               VI_MEASURE_TYPE meas_type)
{
    StartMeasure(&slot, &channel, &samples, 1, meas_type);
}


bool VS1K_HARDWARE::TimeoutWait(const UINT slot, const UINT chan, UINT reg, UINT bitmask, UINT expect, double timeout )
////////////////////////////////////////////////////////////////////////////////
// Returns true if there was a timeout, false for success
// timeout is in seconds
{      
    const double wait_interval = 1.0e-3;  // wait 1ms in polling loop
    int count;
    UINT data;
    bool ret;

    if (SYS.TesterSimulated())
        ret = false;
    else {
        ret = true;
        for (count = (int)((timeout + 0.5)/wait_interval); count; count--) { //round up
            data = ReadReg(slot, chan, reg);
            data &= bitmask;
            if (data == expect) {
                ret = false;
                break;
            }
            else
                DelayMan->Wait(wait_interval);
        }
    }

    return(ret);
}


// Wait for energy to go above threshold.
// Return true if timeout, false if success.
bool VS1K_HARDWARE::WaitForEnergy(const UINT slot, const UINT channel, double timeout)
{
    UINT bitmask = OVR_THRESH << (channel - 1);

    // This is debug code, so we can test the feature during development.  We
    // bash the channel current DAC to a higher value, then watch as the energy drops.
    // WriteChannelDAC(slot, channel, true, 5e-3, 0.0);
    // DelayMan->Wait(timeout);

    //double voltage[30];
    //UINT energy[30];
    //    for (int i = 0; i < 30; i++) {
    //        voltage[i] = ReadEnergyLevel(slot, channel);
    //        energy[i] = ReadReg(slot, 0, CH_ENERGY_CSR);
    //        DelayMan->Wait(0.1);
    //    }

    // Real code starts here.

    // First clear the out of energy latch for the given channel by writing
    // the bit
    ClearOutOfEnergy(slot, channel);

    // Drop the channel's current down to zero, so that the energy recovers
    // more quickly
    WriteChannelDAC(slot, channel, true, 0, 0);

    // Wait for the channel's 'over threshold' bit to go low -- note, the bit
    // is labeled backwards, it goes low when we are over threshold.
    bool timedout = TimeoutWait(slot, 0, CH_ENERGY_CSR, bitmask, 0, timeout);

    // Restore the channel current
    WriteChannelDAC(slot, channel, true, VS1K_CHDAC_DEFAULT_ISINK, 0.0);
    DelayMan->Wait(50e-3);
        
    return timedout;
}


bool VS1K_HARDWARE::WaitForMeasureDone(const UINT* slot_ary, const UINT* chan_ary, int count, VI_MEASURE_TYPE meas_type, double timeout)
{
    UINT slots[VS1K_MAX_BOARDS];
    UINT chanmasks[VS1K_MAX_BOARDS];
    int slotcount;
    bool tmo = false;

    CollateSlotsChans(slot_ary, chan_ary, count, slots, chanmasks, slotcount);

    for (int i = 0; i < slotcount; i++)
        tmo |= WaitForMeasureDone1(slots[i], chanmasks[i], meas_type, timeout);

    return(tmo);
}

//Return false if measure completed, true if timed out.
bool VS1K_HARDWARE::WaitForMeasureDone1(const UINT slot, const UINT chanmask, VI_MEASURE_TYPE meas_type, double timeout)
{
    bool ret;
    UINT startbits = 0;

    if ((meas_type == VI_MEASURE_I) || (meas_type == VI_MEASURE_V_I))
        startbits |= chanmask << 8;
    if (meas_type != VI_MEASURE_I)
        startbits |= chanmask;

    // A measurement is complete when the start bit goes low.  So in this case, we
    // use chanmask as the start bits for the slot.
    ret = TimeoutWait(slot, 0, CH_MEAS_START, startbits, 0, timeout);

    // Lower the sink current back down after a current measurement,
    // unless I can find a better place for it.
    if ((meas_type == VI_MEASURE_I) || (meas_type == VI_MEASURE_V_I))
        for (int c = 0; c < VS1K_NUM_CHANNELS; c++) {
            if (chanmask & (1 << c))
                WriteChannelDAC(slot, c+1, true, VS1K_CHDAC_DEFAULT_ISINK, 0.0);
        }

    return(ret);

}


bool VS1K_HARDWARE::WaitForMeasureDone(const UINT slot, const UINT chan, VI_MEASURE_TYPE meas_type, double timeout)
{
    return(WaitForMeasureDone1(slot, 1<<(chan-1), meas_type, timeout));
}


bool VS1K_HARDWARE::WriteBulkDAC (const UINT slot, BULK_DAC_SELECT select, double value) 
////////////////////////////////////////////////////////////////////////////////
//  
{
    USHORT dacvalue;

    // Note: VPROG and IPROG are passed in as the actual value to be
    // programmed, whereas CAL_ISINK and ENERGY are passed in normalized to
    // 1.0.  This was done to avoid clutter in the calling routines, and to
    // avoid knowledge of range in this one.

    switch (select) {
        case BULK_DAC_VPROG:
            // VProg is 0.3% low, so bump the value
            value = std::min(value * 1.003, VS1K_BULK_FULL_SCALE_V);
            dacvalue = (USHORT)(VS1K_BULK_FULL_SCALE_DAC * 
                                value/VS1K_BULK_FULL_SCALE_V);
            break;

        case BULK_DAC_IPROG:
            // IProg is 0.3% low, so bump the value
            value = std::min(value * 1.003, VS1K_BULK_FULL_SCALE_I);
            dacvalue = (USHORT)(VS1K_BULK_FULL_SCALE_DAC * 
                                value/VS1K_BULK_FULL_SCALE_I);
            break;

        case BULK_DAC_CAL_ISINK:
            // value is already normalized to 1.0
            dacvalue = (USHORT)(VS1K_BULK_FULL_SCALE_DAC * value);
            break;

        case BULK_DAC_ENERGY:
            // value is already normalized to 1.0
            dacvalue = (USHORT)(VS1K_BULK_FULL_SCALE_DAC * value);
            break;

        default:
            // Do nothing.  Can't really get here.
            break;
    }

  WriteReg(slot, 0, BULK_DAC_CTRL, dacvalue | select);
  if (TimeoutWait(slot, 0, BULK_CTRL_STS, BULK_DAC_BUSY, 0, VS1K_BULK_DAC_TIMEOUT)) {
      std::cout << "WriteBulkDAC: Timeout while writing Bulk DAC" << std::endl;
          return(false);
    }
  return(true);
}





bool VS1K_HARDWARE::WriteChannelDACRaw(const UINT slot, const UINT chan, bool iSink, UINT dacdata)
////////////////////////////////////////////////////////////////////////////////
// Write the passed in value into the channel DAC.
//in UINT slot // the slot containing the VS1K board
//in UINT chan // the channel on the board.  
//in bool iSink // if true, write iSink DAC.  If false, write channel voltage.
//in UINT dacdata // the value to be programmed
{

  UINT dacselect;

  //    if chan < 1 or chan > VS1K_NUM_CHANNELS then
  //        std::cout << "WriteChannelDAC: Invalid channel", chan)
  //        return(false)
  //    end_if
    
  dacselect = chan - 1;

  // Select the current or voltage DAC
  dacselect |= (iSink ? CH_DAC_PROG_ISINK : CH_DAC_PROG_FV);
    
  WriteReg(slot, 0, CH_DAC_SELECT, dacselect);
  WriteReg(slot, 0, CH_DAC_DATA, dacdata);
  if (TimeoutWait(slot, 0, BULK_CTRL_STS, CH_DAC_BUSY, 0, VS1K_CHDAC_TIMEOUT)) {
      std::cout << "WriteChannelDAC: Timeout while writing Channel DAC" << std::endl;
      return(false);
  }

  return(true);
    
}



bool VS1K_HARDWARE::WriteChannelDAC(const UINT slot, const UINT chan, bool iSink, double value, double vrange)
////////////////////////////////////////////////////////////////////////////////
// Read the channel DAC.
//slot - the slot containing the VS1K board
//chan - the channel on the board.  MUST BE ZERO if the register isn't channel based.
//iSink - if true, write iSink DAC.  If false, write channel voltage.
//value - the voltage or current to be programmed
//vrange - the voltage range in use.  This parameter is ignored when programming iSink.
{
  USHORT dacdata;

  //    if chan < 1 or chan > VS1K_NUM_CHANNELS then
  //        std::cout << "WriteChannelDAC: Invalid channel", chan)
  //        return
  //    end_if
    
  if (iSink)
  {
      dacdata = ZERO_CURRENT_ISINK_DAC_CODE + 
          (USHORT)((double)0x7fff * (value/(CHANNEL_DAC_ISINK_RANGE*OVERRANGE_ISINK)));
  }
  else
      dacdata = ZERO_VOLTS_FV_DAC_CODE - 
          (USHORT)((double)0x7fff * (value/(vrange*OVERRANGE_FV)));
    
  return(WriteChannelDACRaw(slot, chan, iSink, (UINT)dacdata));

}



void VS1K_HARDWARE::WriteReg(const UINT slot, const UINT chan, UINT addr, UINT data)
////////////////////////////////////////////////////////////////////////////////
// Write a register.
// Slot is one-based.
// chan is one-based, 0 is a board register.
// Input parameters are assumed to be valid
{

    //distinguish channel registers, shift the channel into the address
    if (chan != 0)
        addr |= chan << 4;
         
    if (VS1KDebug & VS1K_DEBUG_REGISTERS)
        std::cout << "VS1K Write:  slot " << slot << " channel " << chan << " address 0x" << std::hex << addr << " data 0x" << data << std::dec << std::endl;
    
    //write actual hardware
    Sba->WriteRegister(slot, addr, data);

}

