/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
//-----------------------------------------------------------------------------
// Low level I/O for StepBus1 only.
//-----------------------------------------------------------------------------

#include "StepBusIo.h"
#include <fcntl.h>
#include <sys/mman.h>

using namespace LTXC;
using Xseries::Sti1BusWrapper;

namespace {
    const char *STEP_DEVICE("/dev/stb0");

    enum { REGISTER_ADDRESS_SPACE = 0x00010000,
           SET_BMID_REG = 0x0000021C/4,    // Set Box/Module ID

           LAST_ENUM };
    
    bool            flagOpen(false);
	unsigned long  *daddress0(0);
	unsigned short *daddress1(0);
	int             stb0(-2);
}

Sti1BusWrapper::Sti1BusWrapper()
{
    int len;
    if(stb0 == -2) {
        stb0 = open (STEP_DEVICE, O_RDWR);
        len = 0x2000;
        daddress0 = (unsigned long *) mmap((caddr_t) 0, len, (PROT_READ | PROT_WRITE),MAP_SHARED, stb0, 0);
        len = 0x20000;		/* 128kb stepbus modules space */
        daddress1 = (unsigned short *) mmap((caddr_t) 0, len, (PROT_READ | PROT_WRITE),MAP_SHARED, stb0, 0x20000);
    }
    if ((daddress0 == 0) && (daddress1 == 0) || (stb0== -1)) {
        flagOpen = false;
    }
    else {
        flagOpen = true;
        unsigned long bmid(0xf0); // Set the box to the standard fixed value.
 		*(daddress0+SET_BMID_REG) = bmid;
    }
}

void Sti1BusWrapper::write(unsigned int offset, unsigned int data)
{
    offset /= 2; // Adjust to *short index.
    if (flagOpen && (offset < REGISTER_ADDRESS_SPACE))
        *(daddress1+offset)=static_cast<unsigned short>(data);
}

unsigned int Sti1BusWrapper::read(unsigned int offset)
{
    offset /= 2; // Adjust to *short index.

    unsigned short data(0);
    if (flagOpen && (offset < REGISTER_ADDRESS_SPACE)) {
        unsigned short *readPtr = daddress1+offset;
		data = *readPtr;
    }
    return data;
}

void Sti1BusWrapper::dmaRead(unsigned int offset, Cosmos::ArrayOfInt &arr)
{
    offset /= 2; // Adjust to *short index.
    // Unpack data access from registerBus int interface.
    unsigned short *data = (unsigned short*)arr.getBuffer();
    unsigned long  count = arr.size() *2;

    if (flagOpen && (offset < REGISTER_ADDRESS_SPACE)) {
        unsigned short *readPtr = daddress1+offset;
        for(int i(0); i<count; ++i)
            data[i] = *readPtr; // Use raw interface, we are already under the tracer.
    }
    else for(int i(0); i<count; ++i)
             data[i] = 0;
}

Core::HwStatus::TagPtr Sti1BusWrapper::getTag(unsigned int usDly)
{
    // Do a dummy read of location 0(slot0/vendorId)
    read(0);
    // This assures the data path is flushed up to the current data.
    return new Core::BasicDelayTag(usDly);
}

