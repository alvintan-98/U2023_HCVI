/*************************************************************************\
* (c) Copyright 2022-2023, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/
#include "CPInxJTagPort.h" // Assure can compile standalone.
#include "testerbus/hwaccess/HWContext.h"
#include "XDB/Phoenix/derived/registers/CPINX_ONLY.h"

using namespace LTXC;
using namespace LTXC::CPINX_ONLY::SEG1; // For register XMISC define
using Phoenix::CPInxExtJTagPort;

//-----------------------------------------------------------------------------
CPInxExtJTagPort::CPInxExtJTagPort(Core::JTagPort &parent, int pId, const std::string &name):
  JTagPort(parent.master(), pId, name), 
  _parent(parent),
  _xmiscCtl(((pId & 0x70) << (CPINX::XMISC_JTAGSEL_OFFSET - 4)) | CPINX::XMISC_JTAGSEL_WE |
            ((pId & 0x08) << (CPINX::XMISC_JTAGEN_OFFSET  - 3)) | CPINX::XMISC_JTAGEN_WE) 
          //((pId & 0x08) << (CPINX::XMISC_JTAGEN_OFFSET  - 3)) | CPINX::XMISC_JTAGEN_WE | 0x4000) // TODO ARST[14]=1, 
{
  registerPort();
}

CPInxExtJTagPort::~CPInxExtJTagPort()
{
}

//-----------------------------------------------------------------------------
bool CPInxExtJTagPort::isCompatible(Core::JTagPort *other) const
{
  return false; // No parallel support possible with ExtPorts.
}

//-----------------------------------------------------------------------------
int CPInxExtJTagPort::init(Core::HWContext &hwc)
{
  int mySpeed(_parent.init(hwc)); // This sets up registerBus in HWC.
  hwc.getRegister().write(CPINX::XMISC, _xmiscCtl);
  return mySpeed;
}

bool CPInxExtJTagPort::init(Core::HWContext &hwc, Core::JTagDeviceList &devList)
{
  bool mySpeed(_parent.init(hwc, devList)); // This sets up registerBus in HWC.
  hwc.getRegister().write(CPINX::XMISC, _xmiscCtl);
  return mySpeed;
}

void CPInxExtJTagPort::disable(Core::HWContext &hwc)
{
  _parent.disable(hwc); // This sets up registerBus in HWC.
  hwc.getRegister().write(CPINX::XMISC, CPINX::XMISC_JTAGSEL_WE | CPINX::XMISC_JTAGEN_WE);
}

//-----------------------------------------------------------------------------
bool CPInxExtJTagPort::hasError(Core::HWContext& hwc, std::string *str) 
{
  return _parent.hasError(hwc, str);
}

void CPInxExtJTagPort::write(Core::HWContext& hwc, unsigned int data, bool fastFlg)
{
  _parent.write(hwc, data, fastFlg);
}

unsigned int CPInxExtJTagPort::read(Core::HWContext& hwc, int numBits) const
{
  return _parent.read(hwc, numBits);
}

void CPInxExtJTagPort::blockWrite(Core::HWContext& hwc, const Cosmos::ConstArrayOfInt& arr)
{
  _parent.blockWrite(hwc, arr);
}

int CPInxExtJTagPort::setSpeed(Core::HWContext& hwc, int speedMhz)
{
  return _parent.setSpeed(hwc, speedMhz);
}
