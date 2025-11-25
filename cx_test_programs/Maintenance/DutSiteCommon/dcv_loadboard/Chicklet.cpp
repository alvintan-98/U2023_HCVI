// Chicklet Class Development Status:  Complete 6/29/04

// 20080909: Lew Mullen
//	 Changed m_ioByteShadow to m_writePortShadow
//   and change code to save only on write, not on read.
// 20070212: Lew Mullen
//	Maintaining correct state of m_ioByteShadow,
//	especially when changing slots

#include "UilbDutSiteChecker.h" // DutSiteCommon includes
#include "TestExecApi.h"

// function to provide bitwise operator for PCA9501_STATUS enumerated data type
inline PCA9501_STATUS operator&(PCA9501_STATUS ib,PCA9501_STATUS ob) {return PCA9501_STATUS((UINT)ib&(UINT)ob);}


// class implementation

Chicklet::Chicklet(UINT instrumentSlot)
{
	m_address = 1;
	m_thisChickletsSbaSlot = 1;
	if (instrumentSlot < OEM_TOTAL_SLOTS)
	{
		m_address = instrumentSlot % OEM_TESTHEAD_SLOTS;
		m_thisChickletsSbaSlot = BackPlaneSlotForCageSlot(instrumentSlot);
	}
	SetSbaSlot(m_thisChickletsSbaSlot);
	SetDeviceAddress(m_address);

	// Clear the port to default state (all 1's)
	m_writePortShadow = 0xFF;
}

Chicklet::~Chicklet()
{
	// may need to reconfigure I/O for read to shut down port
	;
}

// Read a header structure
STISTATUS  Chicklet::ReadId (StiFlashHeader &header)
{
	STISTATUS status=STISTATUS_OK;
	PCA9501_STATUS devStatus;
	UCHAR          buffer[16];
	const char     *p;

	p = (const char *) &buffer[0];
	devStatus = ReadBytes(buffer,MEMORY,8);
	header.SetPartNumber(p);
	devStatus = devStatus & ReadBytes(buffer,MEMORY,2,8);
	header.SetBoardVersion(p);
	devStatus = devStatus & ReadBytes(buffer,MEMORY,2,10);
	header.SetBoardRevision(p);

	if (devStatus == PCA9501_STATUS_NACK)
		status = STISTATUS_ERROR;

	return status;

}


STISTATUS  Chicklet::WritePort         (UCHAR byte)
{
	STISTATUS status=STISTATUS_OK;
	PCA9501_STATUS devStatus;

    devStatus = WriteBytes(&byte);
    if(devStatus == PCA9501_STATUS_NACK)
        status = STISTATUS_ERROR;
    else
        m_writePortShadow = byte;
    return status;
}

STISTATUS  Chicklet::WritePort         (IO_BIT bit, BIT_STATE state)
{
	// clear the bit to be set, keep the others
	UCHAR byte = m_writePortShadow;
	byte &= ~(1<<bit);
	byte |= (state << (UINT)bit);

	return WritePort(byte);
}


// read an entire byte from the IO_EXPANDER port
STISTATUS  Chicklet::ReadPort          (UCHAR *byte)
{
	STISTATUS status = STISTATUS_OK;
	PCA9501_STATUS devStatus;

	devStatus = ReadBytes(byte);
	if (devStatus == PCA9501_STATUS_NACK)
		status = STISTATUS_ERROR;
	return status;
}

