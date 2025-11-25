#pragma once

#include "testerbus/hwaccess/Register.h"

class eeio
{
public:
	void WriteByte (const unsigned short addr, const unsigned char &byte);
	void ReadByte  (const unsigned short addr,       unsigned char &byte);
	void WriteBlock(const unsigned short addr, const unsigned char *bytes);
	void ReadBlock (const unsigned short addr,       unsigned char *bytes);
	eeio(LTXC::Core::Register&,const unsigned int eepromRegAddr);
private:
    void WaituSec (unsigned int uSec);
	bool StartWrite(unsigned short addr);
	bool StartRead(unsigned short addr);
	bool SendByte(unsigned short byte);
	enum read_type { LAST, NOTLAST };
	unsigned short RecvByte(read_type readtype);

	enum io_type { READ, WRITE };
	bool SendDevAddr(io_type iotype, unsigned short addr);
	bool SendDevAddrSingle(io_type iotype, unsigned short addr);
	void Reset();
	void Start();
	void Stop();
	void SendBit(unsigned short bit);
	unsigned short RecvBit();

	void WaitHalfBit();
	void SetSCL();
	void ClrSCL();
	unsigned short ReadSDA();
	void WriteRegs();
	void SetSDA();
	void ClrSDA();
	void SetWP();
	void ClrWP();

    LTXC::Core::Register &regAccess;
	unsigned int regData; // Register bit-bang data.
	unsigned int eepromRegAddr;
};

