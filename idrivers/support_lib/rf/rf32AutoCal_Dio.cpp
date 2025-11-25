//-----------------------------------------------------------------------
#include "rf32AutoCal_Dio.h" // First include to assure can compile standalone.
#include "cosmos/cosmlib/time/MicroSecDelay.h"

#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/hiddev.h>
#include <unistd.h>


using RFS::RF32AutoCal_DIO;

namespace {
    //---------------------------------------------
    // Private CONSTANTS
    //---------------------------------------------
    const int NUM_DIO_PORTS = 16;
    const int DIO_DIR_OUT = 0x00;
    const int MAX_HIDDEV  = 128;
    const int DIO_VID  = 0x09DB;
    const int DIO_PID = 0x0095;
    const int DCONFIG = 0x01;
    const int DOUT = 0x04;

    int Report(int fd, unsigned char reportID, unsigned char* vals, int num_vals, int delay) {
        int ret = 0, ix;
        int sval;
        struct hiddev_report_info out_report;
        struct hiddev_usage_ref uref;
        uref.report_type = HID_REPORT_TYPE_OUTPUT;
        uref.report_id = reportID;
        uref.field_index = 0;
        uref.usage_index = 0;
        uref.usage_code = 0;
        uref.value = 0;

        // get the usage code for this for this usage
        ret = ioctl(fd, HIDIOCGUCODE, &uref);
        if (0 > ret)
            return ret;

        // fill in usage values
        for (ix = 0; (ix < num_vals) && vals; ix++) {
            uref.usage_index = ix;
            sval = vals[ix];
            uref.value = sval;
            ioctl(fd, HIDIOCSUSAGE, &uref);
            if (0 > ret)
                return ret;
        }

        // tell the driver about the usage values
        out_report.report_type = HID_REPORT_TYPE_OUTPUT;
        out_report.report_id = reportID;
        out_report.num_fields = 0;
        ret = ioctl(fd, HIDIOCGREPORTINFO, &out_report);
        if (0 > ret)
            return ret;

        // this ioctl puts the report on the wire
        ret = ioctl(fd, HIDIOCSREPORT, &out_report);
        if (0 > ret)
            return ret;

        LTXC::Cosmos::MicroSecDelay::wait(delay);
        return ret;
    }
}

//-------------------------------------------------------------------------
// RF32AutoCal_DIO methods:
//-------------------------------------------------------------------------
RF32AutoCal_DIO::RF32AutoCal_DIO():
    _descriptor(-1) 
{
}

RF32AutoCal_DIO::~RF32AutoCal_DIO()
{
}

//-------------------------------------------------------------------------
bool RF32AutoCal_DIO::Open()
{
    for (int i = 0; i < MAX_HIDDEV; i++) {
        char device[256];
        sprintf(device, "/dev/usb/hiddev%d", i);
        _descriptor = open(device, O_RDONLY);
        if (_descriptor >= 0) {
            hiddev_devinfo info;
            if (ioctl(_descriptor, HIDIOCGDEVINFO, &info) >= 0)
                if (info.vendor == DIO_VID && info.product == DIO_PID) {
                    unsigned char cmd[2];
                    cmd[1] = DIO_DIR_OUT;
                    for (cmd[0] = 0; cmd[0] < NUM_DIO_PORTS; cmd[0]++)
                        Report(_descriptor, DCONFIG, cmd, sizeof(cmd), 500);
                    std::cout << "RF Calibration Fixture: DIO card found." << std::endl;
                    return true;
                }
            _descriptor = -1;
            close(_descriptor);  
        }
    }
    std::cout << "RF Calibration Fixture: ERROR: Failed to establish DIO connection" << std::endl;
    return false;
}

//-------------------------------------------------------------------------
void RF32AutoCal_DIO::Close()
{
    if (_descriptor != -1) {
        close(_descriptor);
        _descriptor = -1;
    }
}

//----------------------------------------------------------------------------
bool RF32AutoCal_DIO::Active()
{
    // check for valid descriptor
	if (_descriptor >= 0) {
        // check for correct device
        hiddev_devinfo info;
		if (ioctl(_descriptor, HIDIOCGDEVINFO, &info) >= 0)
            if (info.vendor == DIO_VID || info.product == DIO_PID)
                return true;
            else
                std::cout << "RF Calibration Fixture: ERROR: Invalid USB connection." << std::endl;
        else  
			std::cout << "RF Calibration Fixture: ERROR: USB connection was lost" << std::endl;
        _descriptor = -1;
    }
    return false;
}

//----------------------------------------------------------------------------
void RF32AutoCal_DIO::Write(int port, int value)
{
	unsigned char cmd[2];
	cmd[0] = port;
	cmd[1] = value;
	Report(_descriptor, DOUT, cmd, sizeof(cmd), 500);
}

//----------------------------------------------------------------------------
bool RF32AutoCal_DIO::ConnectDevice(const std::string &devName)
{
    Close();
    _descriptor = open(devName.c_str(), O_RDONLY);
    unsigned char cmd[2];
    cmd[1] = DIO_DIR_OUT;
    for (cmd[0] = 0; cmd[0] < NUM_DIO_PORTS; cmd[0]++)
        Report(_descriptor, DCONFIG, cmd, sizeof(cmd), 500);
   
    bool isConnected = true;
    return isConnected;
}

//----------------------------------------------------------------------------
