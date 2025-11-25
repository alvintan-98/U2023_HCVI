#include "rf_thor_dio.h"

// c++
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <iostream>

// unison
//#include <Unison.h>
#include "cosmos/cosmlib/time/MicroSecDelay.h"


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace THOR
{

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // CONSTANTS
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  const int NUM_DIO_PORTS = 16;
  const int DIO_DIR_OUT = 0x00;
  const int MAX_HIDDEV  = 128;
  const int DIO_VID  = 0x09DB;
  const int DIO_PID = 0x0095;
  const int DCONFIG = 0x01;
  const int DOUT = 0x04;
  
};
using namespace THOR;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// LB_DIO methods
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// LB_DIO::Open
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

bool THOR_LB_DIO::Open()
{
  for (int i = 0; i < MAX_HIDDEV; i++)
  {
    char device[256];
    sprintf(device, "/dev/usb/hiddev%d", i);
    _descriptor = open(device, O_RDONLY);
    if (_descriptor >= 0)
    {
      hiddev_devinfo info;
      if (ioctl(_descriptor, HIDIOCGDEVINFO, &info) >= 0)
      {
        if (info.vendor == DIO_VID && info.product == DIO_PID)
        {
          __u8 cmd[2];
          cmd[1] = DIO_DIR_OUT;
          for (cmd[0] = 0; cmd[0] < NUM_DIO_PORTS; cmd[0]++)
            Report(DCONFIG, cmd, sizeof(cmd), 500);
          std::cout << "RF Calibration Fixture: DIO card found." << std::endl;
          return true;
        }
      }
      _descriptor = -1;
      close(_descriptor);  
    }
  }
  std::cout << "RF Calibration Fixture: ERROR: Failed to establish DIO connection" << std::endl;
  return false;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// LB_DIO::Close
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void THOR_LB_DIO::Close()
{
  if (_descriptor != -1)
  {
    close(_descriptor);
    _descriptor = -1;
  }
}

//------------------------------------------------------------------------------------------------------------------------------------------------------
// LB_DIO::Active()
//------------------------------------------------------------------------------------------------------------------------------------------------------
bool THOR_LB_DIO::Active()
{
  // check for valid descriptor
	if (_descriptor >= 0)
	{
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

//------------------------------------------------------------------------------------------------------------------------------------------------------
// LB_DIO::Write()
//------------------------------------------------------------------------------------------------------------------------------------------------------
void THOR_LB_DIO::Write(__u8 port, __u8 value)
{
	__u8 cmd[2];
	cmd[0] = port;
	cmd[1] = value;
	//std::cout << "Port: " << static_cast<unsigned int>(port) << "  Value: " << static_cast<unsigned int>(value);
	Report(DOUT, cmd, sizeof(cmd), 500);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// LB_DIO::Report
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int THOR_LB_DIO::Report(__u8 reportID, __u8* vals, int num_vals, int delay)
{
	int ret = 0, ix;
	__s32 sval;
	struct hiddev_report_info out_report;
	struct hiddev_usage_ref uref;
	uref.report_type = HID_REPORT_TYPE_OUTPUT;
	uref.report_id = reportID;
	uref.field_index = 0;
	uref.usage_index = 0;
	uref.usage_code = 0;
	uref.value = 0;

	// get the usage code for this for this usage
	ret = ioctl(_descriptor, HIDIOCGUCODE, &uref);
	if (0 > ret)
		return ret;

	// fill in usage values
	for (ix = 0; (ix < num_vals) && vals; ix++)
	{
		uref.usage_index = ix;
		sval = vals[ix];
		uref.value = sval;
		ioctl(_descriptor, HIDIOCSUSAGE, &uref);
		if (0 > ret)
			return ret;
	}

	// tell the driver about the usage values
	out_report.report_type = HID_REPORT_TYPE_OUTPUT;
	out_report.report_id = reportID;
	out_report.num_fields = 0;

	ret = ioctl(_descriptor, HIDIOCGREPORTINFO, &out_report);
	if (0 > ret)
		return ret;

	// this ioctl puts the report on the wire
	ret = ioctl(_descriptor, HIDIOCSREPORT, &out_report);
	if (0 > ret)
		return ret;

	LTXC::Cosmos::MicroSecDelay::wait(delay);
    //TIME.Wait(delay*1e-6);
	return ret;
}

bool THOR_LB_DIO::ConnectDevice(std::string DeviceName)
{
    Close();
    _descriptor = open(DeviceName.c_str(), O_RDONLY);
        __u8 cmd[2];
    cmd[1] = DIO_DIR_OUT;
    for (cmd[0] = 0; cmd[0] < NUM_DIO_PORTS; cmd[0]++)
        Report(DCONFIG, cmd, sizeof(cmd), 500);
    
    return true;
}
