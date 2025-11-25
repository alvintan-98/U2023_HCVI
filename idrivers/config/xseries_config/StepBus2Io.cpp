/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
//-----------------------------------------------------------------------------
// Low level I/O for Instrument configuration StepBus2.
//-----------------------------------------------------------------------------

#include "StepBusIo.h"
#include "hssbox.h"

using namespace LTXC;
using Xseries::HssBigWrapper;

HssBigWrapper::HssBigWrapper(hssbigbox &b): _hss(b)
{
}

void HssBigWrapper::write(unsigned int hwaddr, unsigned int data)
{
    _hss.poke(hwaddr, data);
}

unsigned int HssBigWrapper::read(unsigned int hwaddr)
{
    unsigned short data(0);
    _hss.peek(hwaddr, data);
    return data;
}

Core::HwStatus::TagPtr HssBigWrapper::getTag(unsigned int usDly)
{
    // Do a dummy read of location 0(slot0/vendorId) on the .
    read(0);
    // This assures the data path is flushed up to the current data.
    return new Core::BasicDelayTag(usDly);
}

void HssBigWrapper::dmaRead(unsigned int regAddr1, Cosmos::ArrayOfInt &arr)
{
    // Unpack data access from registerBus int interface.
    unsigned short *data = (unsigned short*)arr.getBuffer();
    int count = arr.size() *2;
    for(int i(0); i<count; ++i)
        _hss.peek(regAddr1, data[i]);
}

//-------------------------------------------------------------------------
