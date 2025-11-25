//-----------------------------------------------------------------------------
// Copyright (c) 2002-2011 LTX-Credence
// All Rights Reserved
//
//-----------------------------------------------------------------------------
//
// 20110302 SPR132830
// Now uses the base class "hss.h" header file instead of "hssbox.h",
// for compatibility between the 2 derived classes, "hssbox" and "hssIntercept".

#include "eeio.h"

void eeio::WaituSec (unsigned int uSec)
{
    regAccess.waitForTag(regAccess.getTag(uSec));
}

void eeio::WriteByte(const unsigned short addr1, const unsigned char &byte)
{
	ClrWP();
	StartWrite(addr1);
	SendByte(byte);
	Stop();
	WaituSec(30000);

	SetWP();
}

void eeio::ReadByte(const unsigned short addr1, unsigned char &byte)
{
	StartRead(addr1);
	byte = RecvByte(LAST);
	Stop();
}

void eeio::WriteBlock(const unsigned short addr1, const unsigned char *bytes)
{
	int i;
	
	ClrWP();
	StartWrite(addr1&0x7f0);
	for(i=0;i<16;i++)
		SendByte(*bytes++);
	Stop();
	WaituSec(30000);

	SetWP();
}

void eeio::ReadBlock(const unsigned short addr1, unsigned char *bytes)
{
	int i;
	
	StartRead(addr1&0x7f0);
	for(i=0; i<15; i++)
		*bytes++=RecvByte(NOTLAST);
	*bytes=RecvByte(LAST);
	Stop();
}

bool eeio::StartWrite(unsigned short addr1)
{
	if(!SendDevAddr(WRITE, addr1)) return false; // failed
	
	if(!SendByte(addr1&0xff)) return false; // failed
	
	return true;
}

bool eeio::StartRead(unsigned short addr1)
{
	if(!SendDevAddr(WRITE, addr1)) return false; // failed
	
	if(!SendByte(addr1&0xff)) return false; // failed
	
	if(!SendDevAddrSingle(READ, addr1)) return false; // failed
	
	return true;
}

bool eeio::SendByte(unsigned short byte)
{
	int i;
	
	for(i=0;i<8;i++)
		SendBit((byte&(0x80>>i))?1:0);
	
	return(RecvBit()==0);	// true = ok	
}

unsigned short eeio::RecvByte(read_type readtype)
{
	int i, byte=0;
	
	for(i=0;i<8;i++)
		byte |= RecvBit()?(0x80>>i):0;
		
	if(readtype==LAST)
		SendBit(1);
	else
		SendBit(0);
	
	return byte;
}

bool eeio::SendDevAddrSingle(io_type iotype, unsigned short addr1)
{
	Start();
	SendBit(1);
	SendBit(0);
	SendBit(1);
	SendBit(0);
	SendBit(addr1&0x400?1:0);
	SendBit(addr1&0x200?1:0);
	SendBit(addr1&0x100?1:0);
	SendBit(iotype==READ?1:0);
	
	return(RecvBit()==0);	// true = ok
}

bool eeio::SendDevAddr(io_type iotype, unsigned short addr1)
{
	if(SendDevAddrSingle(iotype,addr1)) return true; // true = ok
	
	WaituSec(30000);
	
	if(SendDevAddrSingle(iotype,addr1)) return true; // true = ok

	Reset();
	
	if(SendDevAddrSingle(iotype,addr1)) return true; // true = ok

	return false;  // all attempts failed
}

void eeio::Reset()
{
	int i;
	
	ClrSCL();
	for(i=0;i<9;i++) {
		WaitHalfBit();
		SetSCL();
		WaitHalfBit();
		if(ReadSDA()==1) return;
		ClrSCL();
	}
}

void eeio::Start()
{
	SetSDA();
	WaitHalfBit();
	SetSCL();
	WaitHalfBit();
	ClrSDA();
	WaitHalfBit();
	ClrSCL();
	WaitHalfBit();
}

void eeio::Stop()
{
	ClrSDA();
	WaitHalfBit();
	SetSCL();
	WaitHalfBit();
	SetSDA();
	WaitHalfBit();
}

void eeio::SendBit(unsigned short bit)
{
	if(bit)
		SetSDA();
	else
		ClrSDA();
	WaitHalfBit();
	SetSCL();
	WaitHalfBit();
	ClrSCL();
	WaitHalfBit();
}

unsigned short eeio::RecvBit()
{
	unsigned short bit;
	
	SetSDA();
	WaitHalfBit();
	SetSCL();
	WaitHalfBit();
	bit = ReadSDA();
	ClrSCL();
	WaitHalfBit();
	return bit;
}

void eeio::WaitHalfBit()
{
	WaituSec(5);
}

void eeio::ClrSCL()
{
	regData &= 7-2;
	WriteRegs();
}

void eeio::SetSCL()
{
	regData |= 2;
	WriteRegs();
}

void eeio::ClrSDA()
{
	regData |= 1;
	WriteRegs();
}

void eeio::SetSDA()
{
	regData &= 7-1;
	WriteRegs();
}

void eeio::SetWP()
{
	regData &= 7-4;
	WriteRegs();
}

void eeio::ClrWP()
{
	regData |= 4;
	WriteRegs();
}

unsigned short eeio::ReadSDA()
{
	unsigned int inreg(regAccess.read(eepromRegAddr));
	return((inreg&0x80)?1:0);
}

void eeio::WriteRegs()
{
	int i=10;
	while(i--)
        regAccess.write(eepromRegAddr,regData);
	// this loop stretches pulse widths
}

eeio::eeio(LTXC::Core::Register &reg, const unsigned int regAddr):
    regAccess(reg), regData(0), eepromRegAddr(regAddr)
{
}


