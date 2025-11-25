//----------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf32AutoCal_Source.cpp
//----------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "rf32AutoCal_Source.h" // First include to assure can compile standalone

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
// Local private NAMESPACE
//----------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace
{
    // model
    const char* LMS_MODEL = "LMS-103";     // model
    const unsigned short LMS_VID = 0x041f; // vendor ID
    const unsigned short LMS_PID = 0x1220; // product ID
    const int PACKET_CTRL_LEN = 8;
    const int PACKET_INT_LEN = 8;
    const int ENDPOINT_INT_IN = 0x82;
    const int TIMEOUT = 00;
    const int MAX_ATTEN = 64; // we've got 64 db max attenuation -- we represented it as 4 * the value
    const int HR_BLOCKSIZE = 6; // size of the block of bytes buffer in our HID report

    // commands
    const int VNX_SET           = 0x80;
    const int VNX_SWEEP         = 0x09; // command to start/stop sweep, data = 01 for single sweep, 00 to stop
    const int VNX_RFMUTE        = 0x0A; // enable or disable RF output, byte = 01 to enable, 00 to disable
    const int VNX_PWR           = 0x0D; // power output setting, relative to calibrated value - adds to calibrated
    const int VNX_INTOSC        = 0x23; // enable/disable internal reference oscillator - Byte == 01 for on, 00 for off
    const int VNX_DSS_STATUS    = 0x4E; // Not really a command, but the status byte value for periodic status reports.
    const int VNX_DSS_FREQUENCY = 0x44; // output frequency in 10 Hz units
    const int VNX_DSS_SWPTIME   = 0x45; // sweep time, in 1ms units, minimum of 100ms.
    const int VNX_DSS_FSTART    = 0x46; // frequency lower limit of sweep in 10 Hz units
    const int VNX_DSS_FSTOP     = 0x47; // frequency upper limit of sweep in 10 Hz units
    const int VNX_DSS_SWEEP     = 0x48; // start/stop sweeps
    const int VNX_OFFTIME       = 0x49; // length of pulse mode RF off time in microseconds
    const int VNX_ONTIME        = 0x4A; // length of pulse mode RF on time in microseconds
    const int VNX_PULSE_MODE    = 0x4B; // start/stop pulse mode
    const int VNX_SETSERNUM     = 0x1F; // set/get the serial number, value is a DWORD
    const int VNX_MAX_PWR       = 0x1B; // just an alias to VNX_CALPWR
    const int VNX_MINFREQUENCY  = 0x20; // get (no set allowed) the minimum frequency
    const int VNX_MAXFREQUENCY  = 0x21; // get (no set allowed) the maximum frequency

    // masks
    const unsigned int MODE_RFON    = 0x00000010; // bit is 1 for RF on, 0 if RF is off
    const unsigned int MODE_INTREF  = 0x00000020; // bit is 1 for internal osc., 0 for external reference
    const unsigned int PWM_MASK     = 0x00000300;
    const int SWP_BIDIR             = 0x08;       // MASK: bit = 0 for ramp style sweep, 1 for triangle style sweep
    const int SWP_DIRECTION         = 0x04;       // MASK: bit = 0 for sweep up, 1 for sweep down
    const int SWP_CONTINUOUS        = 0x02;       // MASK: bit = 1 for continuous sweeping
    const int SWP_ONCE              = 0x01;       // MASK: bit = 1 for single sweep

    // dev status
    const unsigned int DEV_LOCKED   = 0x00002000;      // set if we don't want read thread updates of the device parameters
    const unsigned int DEV_RDTHREAD = 0x00004000;      // set when the read thread is running

    // thread states
    const int THREAD_IDLE  = 0;
    const int THREAD_START = 1;
    const int THREAD_EXIT  = 3;
    const int THREAD_DEAD  = 4;
    const int THREAD_ERROR = -1;

    // constraints
    const int LMS_MIN_FREQUENCY  = 500000000; // min freq in 10Hz increments
    const int LMS_MAX_FREQUENCY  = 1000000000; // max freq in 10Hz increments
    const int LMS_MIN_POWER_LEVEL = -160;
    const int LMS_MAX_POWER_LEVEL = 40;
    int alt_interface, interface_number;

    LTXC::Cosmos::Mutex usbLock;
}

using namespace LTXC;
using RFS::LMS_LO_SOURCE;
using RFS::RF32AutoCal_Source;

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
// LB_SOURCE methods
//----------------------------------------------------------------------------------------------------------------------------------------------------------------
LMS_LO_SOURCE::LMS_LO_SOURCE(): BasicThread("LMS_LO_SOURCE"), _dev(NULL), _handle(NULL)
{
    libusb_init(&usbContext);
    _params.DevStatus = DEVICE_NOT_READY; // init to no devices connected
    _params.decodeWatch.reserve(128);
} 

LMS_LO_SOURCE::~LMS_LO_SOURCE()
{
    libusb_exit(usbContext);
} 

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
// LMS_LO_SOURCE::SerialNumber
//----------------------------------------------------------------------------------------------------------------------------------------------------------------
int LMS_LO_SOURCE::SerialNumber()
{ 
    return _params.SerialNumber; 
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
// LMS_LO_SOURCE::Open
//----------------------------------------------------------------------------------------------------------------------------------------------------------------
bool LMS_LO_SOURCE::Open(bool msg)
{
    // make sure device is closed
    Close(false);
    _params.DevStatus = 0; // init to no devices connected
    _params.SerialNumber = 0; // clear the serial number
    _params.ModelName[0] = 0; // put a null string in each model name field
    bool found = false;
    libusb_device **usbList;
    int numUsb = libusb_get_device_list(usbContext, &usbList);
    if (numUsb < LIBUSB_SUCCESS) {
	return false; // Cannot enumerate devices, just return
    }
    for (int i(0);i < numUsb;i++) {
	struct libusb_device_descriptor usbDesc;
	int usbStat = libusb_get_device_descriptor(usbList[i], &usbDesc);
	if (usbStat < LIBUSB_SUCCESS) {
	    std::cout << "libusb_get_device_descriptor failed, error code = " << libusb_error_name(usbStat) << std::endl;
	    libusb_free_device_list(usbList, 1);
	    return false;
	}
	if (usbDesc.idVendor == LMS_VID && usbDesc.idProduct == LMS_PID) {
	    _dev = usbList[i];
	    libusb_device_handle *handle;
	    usbStat = libusb_open(_dev, &handle);
	    char buffer[32];
	    if (usbStat == LIBUSB_SUCCESS) {
		usbStat = libusb_get_string_descriptor_ascii(handle, usbDesc.iSerialNumber, (unsigned char *)buffer, sizeof(buffer));
		libusb_close(handle);
	    }
	    libusb_free_device_list(usbList, 1);
	    if (usbStat < LIBUSB_SUCCESS) {
		std::cout << "RF Calibration Fixture: ERROR: Unable to retrive source S/N." << std::endl;
		return false;
	    }
	  
	    char serial[8];
	    strcpy(serial, buffer + 3);
	    _params.SerialNumber = atoi(serial);                    // save the device's serial number
	    strcpy(_params.Serialstr, buffer);
	    strcpy(_params.ModelName, LMS_MODEL);                 // save the device's model name
	    _params.MinFrequency = LMS_MIN_FREQUENCY;
	    _params.MaxFrequency = LMS_MAX_FREQUENCY;                // default values for frequency range
	    _params.MaxPower = LMS_MAX_POWER_LEVEL;                    // default value for maximum power
	    _params.idVendor = usbDesc.idVendor;
	    _params.idProduct = usbDesc.idProduct;
	    _params.DevStatus = _params.DevStatus | DEV_CONNECTED;    // mark it as present
	    _params.thread_command = THREAD_IDLE; /* open device and start processing */
	    int usbStat = libusb_open(_dev, &(_handle));
	    if (usbStat < LIBUSB_SUCCESS) {
		std::cout << "RF Calibration Fixture: ERROR: Unable to open source device (" << libusb_error_name(usbStat) << ")" << std::endl;
		break;
	    }

	    struct libusb_config_descriptor *cfgDesc(NULL);
	    usbStat = libusb_get_config_descriptor(_dev, 0, &cfgDesc);
	    if (usbStat == LIBUSB_SUCCESS) {
		if(libusb_kernel_driver_active(_handle, cfgDesc->interface->altsetting->bInterfaceNumber) == 1)    
		    usbStat = libusb_detach_kernel_driver(_handle, cfgDesc->interface->altsetting->bInterfaceNumber);
		if (usbStat == LIBUSB_SUCCESS)
		    usbStat = libusb_set_configuration(_handle, 1);
	    }
	    if (usbStat < LIBUSB_SUCCESS)
		std::cout << "RF Calibration Fixture: ERROR: Unable to change source config (" << libusb_error_name(usbStat) << ")" << std::endl;
	    usbStat = libusb_claim_interface(_handle, cfgDesc->interface->altsetting->bInterfaceNumber);
	    if (usbStat < LIBUSB_SUCCESS)
		std::cout << "RF Calibration Fixture: ERROR: Unable to claim source interface (" << libusb_error_name(usbStat) << ")" << std::endl;
	    if (cfgDesc)
		libusb_free_config_descriptor(cfgDesc);
	    _params.thread_command = THREAD_IDLE;
	    _params.DevStatus = _params.DevStatus | DEV_OPENED;
	    startup(); // Start the thread

	    if (!GetParameter(VNX_DSS_FREQUENCY) ||
		!GetParameter(VNX_DSS_FSTART) ||
		!GetParameter(VNX_DSS_FSTOP) ||
		!GetParameter(VNX_DSS_SWPTIME) ||
		!GetParameter(VNX_PWR) ||
		!GetParameter(VNX_MAX_PWR) ||
		!GetParameter(VNX_RFMUTE) ||
		!GetParameter(VNX_INTOSC) ||
		!GetParameter(VNX_MINFREQUENCY) ||
		!GetParameter(VNX_OFFTIME) ||
		!GetParameter(VNX_ONTIME) ||
		!GetParameter(VNX_PULSE_MODE))
		std::cout << "RF Calibration Fixture: ERROR: Failed to read source parameters." << std::endl;
	    else {
		_params.MinPower = _params.MaxPower - 200; // all the LMS devices have a 50 db attenuation range
		char VNX_command[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };
		_params.Modebits = _params.Modebits & ~MODE_INTREF;
		VNX_command[0] = 0;
		LTXC::Cosmos::MicroSecDelay::wait(10000); /* wait 10 ms for any reads to stop */
		if (!SendReport(VNX_INTOSC | VNX_SET, VNX_command, 1))
		    std::cout << "RF Calibration Fixture: ERROR: Failed to enable source external reference." << std::endl;
		else if (SetRFOn(false) != STATUS_OK)
		    std::cout << "RF Calibration Fixture: ERROR: Failed to turn source off." << std::endl;
		else {
		    if (msg)
			std::cout << "RF Calibration Fixture: Source LMS-103 S/N " << _params.SerialNumber << " initialized." << std::endl;
		    return true;
		}
		return false;
	    }
	}
    }
    std::cout << "RF Calibration Fixture: ERROR: Unable to find source device." << std::endl;
    return false;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
// LMS_LO_SOURCE::Close()
//----------------------------------------------------------------------------------------------------------------------------------------------------------------
bool LMS_LO_SOURCE::Close(bool msg)
{
    if (_params.DevStatus & DEV_OPENED) {
	_params.thread_command = THREAD_EXIT;
	int retries;
	retries = 10;
	while (retries-- && (_params.thread_command != THREAD_DEAD)) 
	    LTXC::Cosmos::MicroSecDelay::wait(100000);
	if (retries <= 0) {
	    std::cout << "RF Calibration Fixture: ERROR: Unable to close source device." << std::endl;
	    return false;
	}
	_dev = NULL;
	_handle = NULL;
	_params.DevStatus = DEVICE_NOT_READY;
	if (msg)
	    std::cout << "RF Calibration Fixture: Source closed." << std::endl;
    }
    return true;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetFrequency()
//----------------------------------------------------------------------------------------------------------------------------------------------------------------
RFS::LMS_STATUS LMS_LO_SOURCE::SetFrequency(double frequency)
{
    if (!(_params.DevStatus & DEV_OPENED))
	return DEVICE_NOT_READY;
    int freqcode = (int)(frequency / 10);  
    LockDev(true); // prevent updates to the frequency variable reported by the device!
    int old_frequency = _params.Frequency;
    if ((freqcode >= LMS_MIN_FREQUENCY) && (freqcode <= LMS_MAX_FREQUENCY))
	_params.Frequency = freqcode;
    else {
	fprintf(stderr, "\n Inside Vaunix driver \n");
	fprintf(stderr, "SetFrequency --> BAD_PARAMETER,\n ");
	fprintf(stderr, "_params.MinFrequency in 10Hz increments = [%d], \n", LMS_MIN_FREQUENCY);
	fprintf(stderr, "_params.MaxFrequency in 10Hz increments = [%d], \n", LMS_MAX_FREQUENCY);    
	fprintf(stderr, "_params.SerialNumber = [%d], \n", _params.SerialNumber);
	fprintf(stderr, "frequency code = [%d], \n", freqcode);
	fprintf(stderr, "_params.MyDevID = [%d], ", _params.MyDevID);
	fprintf(stderr, "\n");    
	fflush( stderr );
	return BAD_PARAMETER;
    }
    char* ptr = (char*)&(_params.Frequency);
    char VNX_command[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };
    for (int ii = 0; ii < 4; ++ii) {
	VNX_command[ii] = ptr[ii];
    }
    if (!SendReport(VNX_DSS_FREQUENCY | VNX_SET, VNX_command, 4)) {
	_params.Frequency = old_frequency;
	LockDev(false); // We're done using the frequency variables, unlock them..
	return BAD_HID_IO;
    }
    LockDev(false); // We're done, let the status reports update frequency (in case of a sweep)
    return STATUS_OK;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetPowerLevel()
//----------------------------------------------------------------------------------------------------------------------------------------------------------------
RFS::LMS_STATUS LMS_LO_SOURCE::SetPowerLevel(double powerlevel)
{
    if (!(_params.DevStatus & DEV_OPENED))
	return DEVICE_NOT_READY;
    int levelcode = (int)(4 * powerlevel);
    int old_powerlevel = _params.Power;
    if ((powerlevel > LMS_MAX_POWER_LEVEL) || (powerlevel < LMS_MIN_POWER_LEVEL)) {
	fprintf(stderr, "\n Inside Vaunix driver \n");
	fprintf(stderr, "SetPowerLevel --> pwr level out of range \n ");
	fprintf(stderr, "LMS_MIN_POWER_LEVEL = [%d], \n ", LMS_MIN_POWER_LEVEL);
	fprintf(stderr, "LMS_MAX_POWER_LEVEL = [%d], \n ", LMS_MAX_POWER_LEVEL);
	fprintf(stderr, "_params.SerialNumber = [%d], \n ", _params.SerialNumber);
	fprintf(stderr, "powerlevel = [%d], \n ", levelcode);
	fprintf(stderr, "_params.MyDevID = [%d], \n", _params.MyDevID);
	fprintf(stderr, "\n");
	fflush(stderr);
	return BAD_PARAMETER;
    }
    // We set the attenuation relative to MaxPower, so we have to subtract the power level value to get the attenuation
    // for powerlevel settings below 0 db we end up adding the value since it is negative.
    levelcode = LMS_MAX_POWER_LEVEL - levelcode;
    if ((levelcode >= 0) && (levelcode <= 4 * MAX_ATTEN))
	_params.Power = levelcode;
    else {
	fprintf(stderr, "\n Inside Vaunix driver attenuation relative to MaxPower\n");
	fprintf(stderr, "_params.SerialNumber = [%d], ", _params.SerialNumber);
	fprintf(stderr, "levelcode = [%d], ", levelcode);
	fprintf(stderr, "_params.MyDevID = [%d], ", _params.MyDevID);
	fprintf(stderr, "\n");
	fflush(stderr);
	return BAD_PARAMETER;
    }
    char* ptr = (char*)&(_params.Power);
    char VNX_command[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };
    for (int ii = 0; ii < 4; ++ii) {
	VNX_command[ii] = ptr[ii];
    }
    if (!SendReport(VNX_PWR | VNX_SET, VNX_command, 4))	{
	_params.Power = old_powerlevel;
	return BAD_HID_IO;
    }
    return STATUS_OK;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetRFOn()
//----------------------------------------------------------------------------------------------------------------------------------------------------------------
RFS::LMS_STATUS LMS_LO_SOURCE::SetRFOn(bool on)
{
    if (!(_params.DevStatus & DEV_OPENED))
	return DEVICE_NOT_READY;
    char VNX_command[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };
    if (on) {
        _params.Modebits |= MODE_RFON;
        VNX_command[0] = 1;
    }
    else {// off
        _params.Modebits &= ~MODE_RFON;
        VNX_command[0] = 0;
    }
    LTXC::Cosmos::MicroSecDelay::wait(10000); /* wait 10 ms for any reads to stop */
    if (!SendReport(VNX_RFMUTE | VNX_SET, VNX_command, 1))
        return BAD_HID_IO;
    return STATUS_OK;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
// LMS_LO_SOURCE PRIVATE METHODS
//----------------------------------------------------------------------------------------------------------------------------------------------------------------
//----------------------------------------------------------------------------------------------------------------------------------------------------------------
// GetParameter()
//----------------------------------------------------------------------------------------------------------------------------------------------------------------
bool LMS_LO_SOURCE::GetParameter(int GetParam)
{
    char VNX_command[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };
    int retries(5);
    while (retries--) {
	int timedout(5000); // 5 seconds
	_params.decodeWatch -= GetParam; // Tell status we are waiting for latest data
	if (!SendReport((char)GetParam, VNX_command, 0))
	    return false;

	while (timedout-- != 0) {
	    if (_params.decodeWatch[GetParam]) // Check if we got a response
		return true;
	    LTXC::Cosmos::MicroSecDelay::wait(1000); /* wait 1 ms */
	}
    }
    return false;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
// LockDev()
//----------------------------------------------------------------------------------------------------------------------------------------------------------------
void LMS_LO_SOURCE::LockDev(bool lock)
{
    _params.DevStatus = (lock ? _params.DevStatus | DEV_LOCKED : _params.DevStatus & ~DEV_LOCKED);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
// SendReport()
//----------------------------------------------------------------------------------------------------------------------------------------------------------------
bool LMS_LO_SOURCE::SendReport(char command, char* pBuffer, int cbBuffer)
{
    int i;
    int send_status;
    int retries(0);
    if (cbBuffer <= HR_BLOCKSIZE) {
	Cosmos::Mutex::Lock lock(usbLock);
	_params.sndbuff[0] = command;        // command to device
	_params.sndbuff[1] = cbBuffer;
	_params.sndbuff[2] = pBuffer[0];
	_params.sndbuff[3] = pBuffer[1];
	_params.sndbuff[4] = pBuffer[2];
	_params.sndbuff[5] = pBuffer[3];
	_params.sndbuff[6] = pBuffer[4];
	_params.sndbuff[7] = pBuffer[5];
	send_status = libusb_control_transfer(_handle, 0x21, 0x09, 0x200, 0, (unsigned char *)_params.sndbuff, PACKET_CTRL_LEN, TIMEOUT);
	if (send_status < LIBUSB_SUCCESS) {
	    std::cout << "RF Calibration Fixture: ERROR: Unable to send source command (" << libusb_error_name(send_status) << ")" << std::endl;
	    return false;
	}  
	return true;
    }
    return false;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
// LMS_LO_SOURCE::BackgroundJob()
//----------------------------------------------------------------------------------------------------------------------------------------------------------------
void LMS_LO_SOURCE::Exec(void)
{
    LMS_LO_SOURCE* instance = this;
    int retries;
    int transferred;
    while (instance->_params.thread_command != THREAD_ERROR && 
	   instance->_params.thread_command != THREAD_EXIT) {
	Cosmos::Mutex::Lock lock(usbLock, false);
	if (instance->_params.thread_command == THREAD_IDLE) {
	    int usbStat = LIBUSB_ERROR_TIMEOUT;
	    retries = 50;
	    while ((usbStat == LIBUSB_ERROR_TIMEOUT) && (retries--) && 
		   (THREAD_IDLE == instance->_params.thread_command)) {
		lock.lock();
		usbStat = libusb_bulk_transfer(instance->_handle, +LIBUSB_ENDPOINT_IN | LIBUSB_TRANSFER_TYPE_BULK,
					       (unsigned char *)instance->_params.rcvbuff, 
					       PACKET_INT_LEN, &transferred, TIMEOUT);
		lock.unlock();
		LTXC::Cosmos::MicroSecDelay::wait(1000); /* wait 1 ms for any reads to stop */
//	usleep(1000);
	    }
	    if (usbStat >= 0) {
		lock.lock();
		Report(instance->_params, (unsigned char*)(instance->_params.rcvbuff));
		lock.unlock();
	    }
	    else if (usbStat != LIBUSB_ERROR_TIMEOUT) {
		instance->_params.thread_command = THREAD_ERROR;
	    }
	}
    }
    if (THREAD_EXIT == instance->_params.thread_command) {
	struct libusb_config_descriptor *cfgDesc(NULL);
	int usbStat;
	usbStat = libusb_get_active_config_descriptor(instance->_dev, &cfgDesc);
	usbStat = libusb_release_interface(instance->_handle, cfgDesc->interface->altsetting->bInterfaceNumber);
	if (usbStat < LIBUSB_SUCCESS)
	    std::cout << "RF Calibration Fixture: ERROR: Unable to release source interface (" << libusb_error_name(usbStat) << ")" << std::endl;
	if (cfgDesc)
	    libusb_free_config_descriptor(cfgDesc);
	libusb_close(instance->_handle);
    }
    instance->_params.thread_command = THREAD_DEAD;
//    pthread_exit(NULL);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
// LMS_LO_SOURCE::Report()
//----------------------------------------------------------------------------------------------------------------------------------------------------------------
void LMS_LO_SOURCE::Report(LMS_PARAMS& params, unsigned char rcvdata[])
{
    int i;
    unsigned long dataval;
    char temp[32];
    dataval = 0;
    if (rcvdata[1] > 23) {
	std::cout << "ERROR: receive buffer larger than expected" << std::endl;
	return;
    }
    if (0 < rcvdata[1])
	for (i = 0 ; i < rcvdata[1] ; i++)
	    dataval = (dataval << 8) + rcvdata[1 + rcvdata[1] - i];
    if (!(params.DevStatus & DEV_LOCKED)) {
	switch(rcvdata[0]) {
	case VNX_DSS_STATUS:
        {
	    params.Frequency = rcvdata[2] + (rcvdata[3] << 8) + (rcvdata[4] << 16) + (rcvdata[5] << 24); // update the frequency
	    fflush(0);
	    if (rcvdata[6] & (SWP_ONCE | SWP_CONTINUOUS))        // are we sweeping?
		params.DevStatus = params.DevStatus | SWP_ACTIVE;
	    else
		params.DevStatus = params.DevStatus & ~SWP_ACTIVE;
	    if (rcvdata[6] & (SWP_DIRECTION))        // are we downwards?
		params.DevStatus = params.DevStatus & ~SWP_UP;
	    else
		params.DevStatus = params.DevStatus | SWP_UP;
	    if (rcvdata[6] & (SWP_CONTINUOUS))        // are we in continuous sweep mode
		params.DevStatus = params.DevStatus | SWP_REPEAT;
	    else
		params.DevStatus = params.DevStatus & ~SWP_REPEAT;
	    if (rcvdata[6] & (SWP_BIDIR))        // are we in bi-directional sweep mode
		params.DevStatus = params.DevStatus | SWP_BIDIRECTIONAL;
	    else
		params.DevStatus = params.DevStatus & ~SWP_BIDIRECTIONAL;
        }
        break;
  
	case VNX_DSS_FREQUENCY:
	    params.Frequency = dataval;
	    break;
  
	case VNX_DSS_SWPTIME:
	    params.SweepTime = dataval;
	    break;
  
	case VNX_DSS_FSTART:
	    params.StartFrequency = dataval;
	    break;
  
	case VNX_DSS_FSTOP:
	    params.EndFrequency = dataval;
	    break;
  
	case VNX_SWEEP:
	    params.Frequency = dataval;        //!!! RD not done yet !!!
	    break;
  
	case VNX_ONTIME:
	    params.PulseOnTime = dataval;
	    break;
  
	case VNX_OFFTIME:
	    params.PulseOffTime = dataval;
	    break;
  
	case VNX_PULSE_MODE:
	    dataval = rcvdata[2] & 0x03;                // make sure we only get two bits of mode
	    params.Modebits = params.Modebits & ~PWM_MASK;    // clear the PWM bitfield
	    dataval <<= 8;                                        // align the PWM bits with their bitfield
	    params.Modebits = params.Modebits | dataval;    // or in the PWM mode bits
	    break;
  
	case VNX_RFMUTE:
	    strcpy(temp, rcvdata[2] ? "RF ON" : "RF OFF");
	    params.Modebits = (rcvdata[2] ? params.Modebits | MODE_RFON : params.Modebits & ~MODE_RFON);
	    break;
  
	case VNX_INTOSC:
	    strcpy(temp, rcvdata[2] ? "Using Internal Osc" : "Using External Osc");
	    params.Modebits = (rcvdata[2] ? params.Modebits | MODE_INTREF : params.Modebits & ~MODE_INTREF);
	    break;
  
	case VNX_PWR:
	    params.Power = rcvdata[2];
	    break;
  
	case VNX_MAX_PWR:
	    params.MaxPower = rcvdata[2];
	    break;
  
	case VNX_MINFREQUENCY:
	    params.MinFrequency = dataval * 10000;    // our device returns MinFrequency in 100 KHz units
	    break;
  
	case VNX_MAXFREQUENCY:
	    params.MaxFrequency = dataval * 10000;    // same as MinFrequency
	    break;
  
	case VNX_SETSERNUM:
	    params.SerialNumber = dataval;        // NB -- we never use this path!
	    break;
	}
	params.decodeWatch += rcvdata[0]; // Let status know what we got.
    }
    return;
}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
// RF32AutoCal_Source adapter.  Constructor / Destructor here to help with debug.
RF32AutoCal_Source::RF32AutoCal_Source()
{
}

RF32AutoCal_Source::~RF32AutoCal_Source()
{
}

//--------------------------------------------------------------------------------------

RFS::NoOpAutocal_Source::NoOpAutocal_Source()
{
}

RFS::NoOpAutocal_Source::~NoOpAutocal_Source()
{
}