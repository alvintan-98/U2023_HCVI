/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include "stdafx.h"
#include "TestExecApi.h"
#include "i_square_c.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

////////////////////////////////////////////////////////////////////////////////////////////////////
// PC9501 support

qack iic::BitPortOut (int address, int onezero, int position)
{
	// used to manipulate 1 bit on the port addressed position is bit position
	int ack = ACK; int dataFromIICPort;
	ack &= PCA9501_PortIn  (address, &dataFromIICPort);
	bo (&dataFromIICPort, onezero, position);
	ack &= PCA9501_PortOut (address, dataFromIICPort);

return (ack)?  ACK:NOACK;
}

void iic::bo(int * data, int onezero, int position)
{
	// used to manipulate 1 bit in a word position is bit position
	int mask, masked; 
	mask = masked = 0;
	mask = 0x1<<position;
	mask = ~mask;
	masked = *data & mask;
	if (onezero) *data = masked | (0x1<<position);
		else *data = masked; 
}

qack iic::SerialBitBangPCA9501port (int address, long data, int clockposition, int dataPosition, int CSPosition, int numOfbitstoBang)
{
	// used to operate a serial device sitting on a PCA9501 with a CS
	// data direction is MSB first
	int ack = ACK; int dataFromIICPort; 
	ack &= PCA9501_PortIn  (address, &dataFromIICPort);
	bo(&dataFromIICPort, 0,CSPosition); PCA9501_PortOut (address, dataFromIICPort);
	for (int i=0; i <numOfbitstoBang; i++) 
	{
		if (data & (0x1<< dataPosition ))
			bo(&dataFromIICPort, 1,dataPosition);  
		else
			bo(&dataFromIICPort, 0,dataPosition);  	

		PCA9501_PortOut (address, dataFromIICPort);
		bo(&dataFromIICPort, 1,CSPosition);PCA9501_PortOut (address, dataFromIICPort);
		bo(&dataFromIICPort, 0,CSPosition);PCA9501_PortOut (address, dataFromIICPort);
	}
	bo(&dataFromIICPort, 1,CSPosition); PCA9501_PortOut (address, dataFromIICPort);
	return (ack)?  ACK:NOACK;
}

qack iic::PCA9501_PortOut (int address, int byte)
{
	// writes a byte out to the port addressed
	int ack = ACK; 
	ack &= start7bitaddress(address, WRITE);
	sendByte(byte);
	ack &= didSlaveAck(); 
	stop();
	return (ack)?  ACK:NOACK;
}
	 
qack iic::PCA9501_PortIn  (int address, int * byte)
{
	// takes in a byte from the port addressed
	int ack = ACK; 
	ack &= start7bitaddress(address, READ); 
	recByte (byte);
	stop();
	return (ack)?  ACK:NOACK;
}

qack iic::PCA9501_EEPROMOut (int address,  char data[]) 
{	// This is written as a series of page writes 256 locations assumed
	int ack = ACK; 
	int sendData;
	address |= 0x40; // set the top bit signifying EEPROM for PCA9501
	for (int page =0; page <=15; page++)
	{	
		ack &= start7bitaddress(address, WRITE); 
		sendByte(page<<4);	// send out page initial address
		ack &= didSlaveAck(); 
		for (int i =0; i <16; i++)	// increment through the page
		{	sendData = data[page*16+i];	
			sendByte(sendData);
			ack &= didSlaveAck(); 
		}
		stop();
		tester->WaitmSec(11);
	}
	return (ack)?  ACK:NOACK;
}

qack iic::PCA9501_EEPROMIn (int address,  char data[]) 
{
	int ack = ACK; 
	int dataIn;
	address |= 0x40; // set the top bit signifying EEPROM for PCA9501
	ack &= start7bitaddress(address, WRITE); 
	sendByte(0);	// start address
	ack &= didSlaveAck(); 
	ack &= start7bitaddress(address, READ); 
	for (int i =0; i < PCA9501_EEPROM_LOCATIONS; i++)
	{	recByte(&dataIn);
		data[i] = (char) dataIn;
		if (i <255) AckTheSlave(); // see spec
	}
	stop();
	return (ack)?  ACK:NOACK;
}

qack iic::PCA9501_Write_BoardInfo (int address)
{
	// takes the structure, packs it up into a string
	// ships it off the the EEPROM addressed
	int ack = ACK; 
	package_struct_to_eeprom(m_eepromData);
	ack &= PCA9501_EEPROMOut (address,  m_eepromData);
	return (ack)?  ACK:NOACK;
}

qack iic::PCA9501_Read_BoardInfo (int address, bool * CxSumValid)
{
	// gets the string from the eeprom unpacks it into
	// the structure and checks the checksum
	int ack = ACK; 
	ack &=	PCA9501_EEPROMIn (address,  m_eepromData); 
	* CxSumValid = eeprom_to_struct_unpack_chxsumValid(m_eepromData);
	return (ack)?  ACK:NOACK;
}

void iic::package_struct_to_eeprom(char data[])
{ // fill in the structure with data before you come here!
/* checksum calculated in byte fasion
byte	byte offset		word		stored as	Format
size	offset			offset
2		0000			0000		int	0		
8		0002			0001		ascii		STEPTECH	
2		000A			0005		int	0		Padding
8		000C			0006		ascii		xxx-yyyy	Part number - is included
2		0014			000A		int	0		Padding
2		0016			000B		ascii		zz	Version
2		0018			000C		int	0		Padding
2		001A			000D		ascii		rr	Revision
2		001C			000E		int	0		Padding
8		001E			0012		ascii		ssss ssss	serial number
2		0026			0016		int	0		Padding
20		0028			0017		int			write time	Time Stamp
2		003C			0022		int	0		Padding
2		003E			0023		int	XX		CheckSum
192		0040			0024		ascii		reserved	
*/
	shortUchar	chksum;
	shortUchar	zeroint;
	zeroint.shortUcharSHORT=0;
	chksum.shortUcharSHORT =0;
	strncpy ((char *) data+ 0  , zeroint.shortUcharCHAR,2);
	strncpy ((char *)data+2 , m_iicEEPROM.company,8);
	strncpy ((char *)data+0xA , zeroint.shortUcharCHAR,2);
	strncpy ((char *)data+0xC , m_iicEEPROM.partnumber,8);
	strncpy ((char *)data+0x14 , zeroint.shortUcharCHAR,2);
	strncpy ((char *)data+0x16 , m_iicEEPROM.version,2);
	strncpy ((char *)data+0x18 , zeroint.shortUcharCHAR,2);
	strncpy ((char *)data+0x1A , m_iicEEPROM.revision,2);
	strncpy ((char *)data+0x1C , zeroint.shortUcharCHAR,2);
	strncpy ((char *)data+0x1E , m_iicEEPROM.serialNumber,8);
	strncpy ((char *)data+0x26 , zeroint.shortUcharCHAR,2);
	strncpy ((char *)data+0x28 , m_iicEEPROM.timeStamp,20);
	strncpy ((char *)data+0x3C , zeroint.shortUcharCHAR,2);
	for (int i=0; i< MAXEEPROMstructureLocations; i++) chksum.shortUcharSHORT+=data[i];
	strncpy ((char *)data+0x3E , chksum.shortUcharCHAR,2);
}

bool iic::eeprom_to_struct_unpack_chxsumValid(char data[])
{
// Member structure will be filled after this is called	
// returns if checksum is valid (calculated in byte fasion);

	shortUchar	chksum;
	chksum.shortUcharSHORT =0;
	short calcEEPROM =0;
/*	
	// For verification
	sprintf (m_iicEEPROM.company, "XXXXXXXXXXXXXXXXXXXXX");
	sprintf (m_iicEEPROM.partnumber,"XXXXXXXXXXXXXXXXXXXXX"); 
	sprintf (m_iicEEPROM.version, "XXXXXXXXXXXXXXXXXXXXX");
	sprintf (m_iicEEPROM.revision, "XXXXXXXXXXXXXXXXXXXXX");
	sprintf (m_iicEEPROM.serialNumber, "XXXXXXXXXXXXXXXXXXXXX");
	sprintf (m_iicEEPROM.timeStamp, "XXXXXXXXXXXXXXXXXXXXX");
	sprintf (m_iicEEPROM.checksum, "XXXXXXXXXXXXXXXXXXXXX");
*/
	for (int i=0; i< MAXEEPROMstructureLocations; i++) calcEEPROM += data[i];
	strncpy (m_iicEEPROM.company, (char *)data	+0x2,8);
	strncpy (m_iicEEPROM.partnumber, (char *)data	+0xC,8);
	strncpy (m_iicEEPROM.version, (char *)data	+0x16,2);
	strncpy (m_iicEEPROM.revision, (char *)data	+0x1A,2);
	strncpy (m_iicEEPROM.serialNumber,(char *)data	+0x1E,8);
	strncpy (m_iicEEPROM.timeStamp, (char *)data	+0x28,20);
	strncpy (chksum.shortUcharCHAR, (char *)data	+0x3E,2);

	m_iicEEPROM.company[8]=0;
	m_iicEEPROM.partnumber[8]=0;
	m_iicEEPROM.version[2]=0;
	m_iicEEPROM.revision[2]=0;
	m_iicEEPROM.serialNumber[8]=0;
	m_iicEEPROM.timeStamp[20]=0;
	m_iicEEPROM.checksum[2]=0;
	return (chksum.shortUcharSHORT == calcEEPROM);
}

// End PCAA9501 support 
///////////////////////////////////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////////////////////////////////
// start DS1077 support
// End DS1077 support
////////////////////////////////////////////////////////////////////////////////////////////////////////////

///I^2C /////////////////////////////////////////////////////////////////////////////////////////////

void iic::set_medium (int instrumentSlot, int sdaPortAddress, int sclPortAddress, 
		  int sda_out_bit, int sda_in_bit, int scl_bit,  double min_wait_Seconds)
{	
	// tells the class what port and bits to use for I^2C operations
	// min_wait_seconds is to slow down the bus so that if I/O operations
	// increase in speed in the future, they will be limited here
	m_instrumentSlotTouse = instrumentSlot;
	m_sda_portAddress = sdaPortAddress;
	m_scl_portAddress = sclPortAddress;
	m_scl_bit_word = scl_bit;
	m_sda_in_bit_word= sda_in_bit;
	m_sda_out_bit_word= sda_out_bit;
	m_min_wait_Seconds = min_wait_Seconds;
	stop();
}

void iic::set_scl(int onezero)
{	
	// sets/clears  the SCL bit
	unsigned short dataFromIICPort,dataToIICPort;
	unsigned short masked, mnot, rmasked; 
	//dummy
	sba->ReadRegister(m_instrumentSlotTouse, m_scl_portAddress, &dataFromIICPort, FALSE);
	sba->ReadRegister(m_instrumentSlotTouse, m_scl_portAddress, &dataFromIICPort, FALSE);
	masked = m_scl_bit_word;
	mnot = ~m_scl_bit_word;
	rmasked = dataFromIICPort & mnot;
	if (onezero) dataToIICPort = rmasked | m_scl_bit_word;
		else dataToIICPort = rmasked; 
	sba->WriteRegister(m_instrumentSlotTouse, m_scl_portAddress, dataToIICPort);	
}

void iic::set_sda(int onezero)
{
	// sets/clears the SDA bit
	unsigned short dataFromIICPort,dataToIICPort;
	unsigned short masked, mnot, rmasked; 
	//dummy
	sba->ReadRegister(m_instrumentSlotTouse, m_sda_portAddress, &dataFromIICPort, FALSE);
	sba->ReadRegister(m_instrumentSlotTouse, m_sda_portAddress, &dataFromIICPort, FALSE);
	masked = m_sda_out_bit_word;
	mnot = ~m_sda_out_bit_word;
	rmasked = dataFromIICPort & mnot;
	if (onezero) dataToIICPort = rmasked | m_sda_out_bit_word; 
	else dataToIICPort = rmasked;
	sba->WriteRegister(m_instrumentSlotTouse, m_sda_portAddress, dataToIICPort);	
}

unsigned short iic::get_scl(void)
{	
	// reads the state of the SCL line
	unsigned short dataFromIICPort,rmasked ;
	//dummy
	sba->ReadRegister(m_instrumentSlotTouse, m_scl_portAddress, &dataFromIICPort, FALSE);
	sba->ReadRegister(m_instrumentSlotTouse, m_scl_portAddress, &dataFromIICPort, FALSE);
	rmasked = dataFromIICPort & m_scl_bit_word;
	return rmasked;	
}
unsigned short iic::get_sda(void)
{
	// reads the state of the SDA line
	unsigned short dataFromIICPort,rmasked;
	// dummy
	sba->ReadRegister(m_instrumentSlotTouse, m_sda_portAddress, &dataFromIICPort, FALSE);
	sba->ReadRegister(m_instrumentSlotTouse, m_sda_portAddress, &dataFromIICPort, FALSE);
	rmasked = dataFromIICPort & m_sda_in_bit_word;
	if (rmasked) rmasked = ~0x0; // fill the whole word so that upper routines can and a one into its location
	return rmasked;
}

// lowlevel I^2C //////////////////////////////////////////////////////
void iic::sendByte (int data)
{
	// I^2C byte transaction
	set_scl(0);	
	for (int i=7; i >=0; i--)
	{	spend_time();
		if ((data & 0x1 <<i)) 
		set_sda(1); 
			else  set_sda(0);
			spend_time(); set_scl(1); spend_time(); set_scl(0);	
	}
}

void iic::recByte (int *data)
{
	// I^2C byte transaction
	*data =0;
	set_scl(0);	
	for (int i=7; i >=0; i--)
	{	spend_time(); set_scl(1); spend_time();  
		if (get_sda()) *data |= (0x1<<i);
		set_scl(0); 
	}
}

void iic::AckTheSlave(void)
{
		// used during multiple reads
		set_sda(0);
		spend_time();
		set_scl(1);
		spend_time();
		set_scl(0);
		spend_time();
		set_sda(1);
}

qack iic::didSlaveAck(void)
{	
	// puts the clock and SDA in position for the slave to ACK 
	// sends back the status of the ACK
	int p;
	set_scl(1);
	spend_time();
	p = get_sda();
	set_scl(0);
	if (!p) return (ACK); else return (NOACK); 
}

qack iic::start7bitaddress(int addr, transType trans)
{
	// inits a bus transaction by addressing a slave device
	// write or read operation then looks for an ACK
	start();
	spend_time();
	set_scl(0);	
	// ADDRESS
	for (int i=6; i>=0; i--)
	{	if ((addr & 0x1 <<i)) set_sda(1); else set_sda(0);
		spend_time(); set_scl(1); spend_time(); set_scl(0); spend_time();
	}
	// READ/WRITE bit
	spend_time();
	if (trans == READ) set_sda(1); else set_sda(0); 
	spend_time(); set_scl(1); spend_time(); set_scl(0);	
	spend_time();
	set_sda(1);
	return (didSlaveAck()); 
}

void iic::start(void)
{
	// puts the I^2C bus into the start condition
	set_sda(1); 
	spend_time();
	set_scl(1); 
	spend_time();
	set_sda(0); 
}


void iic::stop(void)
{
	// puts the I^2C bus into the stop condition
	set_scl(0); 
	spend_time();
	set_sda(0); 
	spend_time();
	set_scl(1); 
	spend_time();
	set_sda(1);
}

void iic::spend_time(void)
{
	// used to limit bit transactions on the I^2C
	// bus, if later system's increase in transaction speed
	tester->Wait(m_min_wait_Seconds);
}



