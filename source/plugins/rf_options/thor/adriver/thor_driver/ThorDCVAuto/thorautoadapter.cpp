/*************************************************************************\
* (c) Copyright 2020-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "thorautoadapter.h"
#include <iostream>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include "cosmlib/time/MicroSecDelay.h"

namespace LTXC {
    const int MAX_HIDDEV = 128;
    const int DIO_VID = 0x09DB; 
    const int DIO_PID = 0x0095; 
    const int DIO_DIR_OUT = 0x00;
    const int NUM_DIO_PORTS = 16;
    const int DCONFIG = 0x01;
    const int DOUT = 0x04;
}
using namespace LTXC;

ThorDIO *ThorDIO::getInstance()
{
    static ThorDIO *instance = 0;
    if (instance == 0)
        instance = new ThorDIO();
    return instance;
}

ThorDIO::ThorDIO() :
    _descriptor(-1)
{
    // intentionally left blank
}

bool ThorDIO::Open()
{
    for (int i = 0; i < MAX_HIDDEV; ++i) {
        char device[256];
        sprintf(device, "/dev/usb/hiddev%d", i);
        _descriptor = open(device, O_RDONLY);
        if (_descriptor >= 0) {
            hiddev_devinfo info;
            if (ioctl(_descriptor, HIDIOCGDEVINFO, &info) >= 0) {
                if (info.vendor == DIO_VID && info.product == DIO_PID) {
                    __u8 cmd[2];
                    cmd[1] = DIO_DIR_OUT;
                    for (cmd[0] = 0; cmd[0] < NUM_DIO_PORTS; cmd[0]++) {
                        Report(DCONFIG, cmd, sizeof(cmd), 500);
                    }
                     std::cout << "Thor Autocal Adapter: DIO card found." << std::endl;
                    return true;
                }
                close(_descriptor);
                _descriptor = -1;
            }
        }
    }
    std::cout << "Thor Autocal Adapter: ERROR: Failed to establish DIO connection" << std::endl;
    return false;
}

int ThorDIO::Report(__u8 reportID, __u8* vals, int num_vals, int delay)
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
    return ret;
}

void ThorDIO::Close()
{
  if (_descriptor != -1)
  {
    close(_descriptor);
    _descriptor = -1;
  }
}

bool ThorDIO::Active()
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
                std::cout << "Thor Autocal Adapter: ERROR: Invalid USB connection." << std::endl;
        else  
            std::cout << "Thor Autocal Adapter: ERROR: USB connection was lost" << std::endl;
        _descriptor = -1;
    }
    return false;
}

void ThorDIO::Write(__u8 port, __u8 value)
{
    __u8 cmd[2];
    cmd[0] = port;
    cmd[1] = value;
    Report(DOUT, cmd, sizeof(cmd), 500);
}

ThorAutoAdapter *ThorAutoAdapter::getInstance()
{
    static ThorAutoAdapter *instance = 0;
    if (instance == 0)
        instance = new ThorAutoAdapter();
    return instance;
}

ThorAutoAdapter::ThorAutoAdapter() :
    THORDIO(*ThorDIO::getInstance())
{
    // Intentionally left blank
}

