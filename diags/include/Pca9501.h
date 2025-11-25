#ifndef PCA9501_H
#define PCA9501_H

#include "TestExecApi.h"

typedef unsigned char UCHAR;

// PCA9501 Class Development Status:  Stubbed for SUSTAINING 04/23/04

// The PCA9501 maximum clock frequency is 400KHz.
// The implementation of SCL using the StepBus has been measured to be ~3.3 microseconds
// between rising edges which results in a frequency of ~300KHz. (4/22/2004 SLM)

typedef struct
{
	unsigned short      outPortAddress;    // Serial CLock & DAta output port address in SBA DUT Site Bus space
	unsigned short      inPortAddress;     // Serial CLock & DAta input port address in SBA DUT Site Bus space
	unsigned short      sdaOutBit;         // SDA & SCL data bits in word to sdaPortAddress
	unsigned short      sdaInBit;          // sdaPortAddress:[sdaOutBit | sdaInBit | sclBit]
	unsigned short      sclBit;
} PCA9501_CONFIG;

static const PCA9501_CONFIG DEFAULT_CONFIG = 
{
	0x0082, // output port address 
	0x0083, // input port address 0x9 on CPLD for Universal Interconnect Loadboard
	0x10,   // bit 0 of data at port address for CPLD 
	0x10,   // bit 7 of data at port address for CPLD 
	0x01    // bit 1 of data at port address for CPLD 
};



typedef enum
{
	PCA9501_STATUS_NACK,
	PCA9501_STATUS_ACK
} PCA9501_STATUS;

enum TRANSACTION_T
{
	WRITE=0,
	READ=1
};

enum DIRECTION_T
{
	IO_EXPANDER=0,
	MEMORY=1
};


class Pca9501
{
public:
	Pca9501
		(
		   UINT sbaSlot=0, 
           UINT deviceAddress=1,
           PCA9501_CONFIG thisConfig=DEFAULT_CONFIG
        );

	~Pca9501   ();

	// reconfigure differently from default configuration
	void            SetSbaSlot        (UINT sbaSlot);
	void            SetDeviceAddress  (UINT deviceAddress);

	PCA9501_STATUS  WriteBytes(UCHAR const *buffer, DIRECTION_T dir=IO_EXPANDER, UINT numBytes=1, UINT address=0);
	PCA9501_STATUS  ReadBytes(UCHAR *buffer, DIRECTION_T dir=IO_EXPANDER, UINT numBytes=1, UINT address=0);

private:

	PCA9501_CONFIG		m_config;
	UINT                m_sbaSlot;
	UINT                m_address;

};
#endif
