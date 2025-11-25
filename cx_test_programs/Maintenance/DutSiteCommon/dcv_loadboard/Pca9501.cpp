// PCA9501 Class Development Status:  Stubbed for SUSTAINING 04/23/04


#include "Pca9501.h"
#include "include/memory.h"
#include "testerbus/manager/TesterBusIf.h"        // for Core::TesterBusIf


inline static void WriteSbaRegister(UINT slot, UINT offset, STEPREG data)
{
	// there is nothing to do on a Phx system. The sba does not even exists.
	const std::string &sysTypeName(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
	if (sysTypeName == "PHX")
	  return ;

	sba->WriteRegister(slot,offset,data);
	sba->ReadRegister(slot,offset,&data);  // Flushes the FIFO before starting the timer
	StiIDriver::WaituSec(10);
}

inline static void ReadSbaRegister(UINT slot, UINT offset, STEPREG *data)
{
	// there is nothing to do on a Phx system. The sba does not even exists.
	const std::string &sysTypeName(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
	if (sysTypeName == "PHX"){
	  *data=0;
	  return ;
	}

	sba->ReadRegister(slot,offset,data);
	StiIDriver::WaituSec(10);
}

/*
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
	0x10,   // bit 4 of data at out-port address for CPLD 
	0x10,   // bit 4 of data at in-port address for CPLD 
	0x01    // bit 0 of data at out-port address for CPLD 
};

	PCA9501_CONFIG		m_config;
	UINT                m_sbaSlot;
	UINT                m_address;
	unsigned char       m_lastPortByte;

*/

PCA9501_STATUS Pca9501::WriteBytes(UCHAR const *buffer, DIRECTION_T dir, UINT numBytes, UINT address)
{
	STEPREG          inReg;
	STEPREG          outBit;
	unsigned char    startBytes[2];
	unsigned char    dataByte;
	int              iBit;
	int              iPage;
	int              numStartBytes;
	int              numPages;
	int              pageByteCount;
	PCA9501_STATUS   retVal = PCA9501_STATUS_ACK;

	STEPREG clk_Hi  = m_config.sclBit;
	STEPREG clk_Lo  = 0;
	STEPREG oldData;
	STEPREG dataHi  = m_config.sdaOutBit;
	STEPREG dataLo  = 0;

	// set device addressing and direction
	startBytes[0] = (char) ((dir<<7)|((m_address&0xFF)<<1));
	numPages = numBytes / 16;
	if (dir == MEMORY) {
		numStartBytes = 2; // Memory: Pca9501 selection, plus memory address.
	} else {
		numStartBytes = 1; // Port:   Pca9501 selection, no address
	}
    
	// get image of register before using it
	ReadSbaRegister(m_sbaSlot,m_config.inPortAddress,&inReg);

	if ((inReg & m_config.sdaInBit) == 0) {
		oldData = 0;
	} else {
		oldData = dataHi;
	}

	STEPREG outRegMasked;
	ReadSbaRegister(m_sbaSlot,m_config.outPortAddress,&outRegMasked);
	outRegMasked &= ~(clk_Hi | dataHi); // "other" bits

	// Send the first "start" state
	// This sequence avoids race conditions which could generate a false "stop"
	// (stop = data rising edge while clock is high)
	// Assume the old signal states are unknown.
	// (a) set clock low to allow changing the data without false stop.
	// (b) set data high (prepare to generate falling edge)
	// (c) set clock high
	// (d) set Data low (start = falling edge while clock is high)
	//      ____a___b___c___d___e___
	//      ____         _______
	// Clk  ____\_______/       \___
	//      ________________
	// Data ________/       \_______
	//                      ^     

	WriteSbaRegister(m_sbaSlot,m_config.outPortAddress,clk_Lo|oldData|outRegMasked); // a
	WriteSbaRegister(m_sbaSlot,m_config.outPortAddress,clk_Lo|dataHi |outRegMasked); // b
	WriteSbaRegister(m_sbaSlot,m_config.outPortAddress,clk_Hi|dataHi |outRegMasked); // c
	WriteSbaRegister(m_sbaSlot,m_config.outPortAddress,clk_Hi|dataLo |outRegMasked); // d
	WriteSbaRegister(m_sbaSlot,m_config.outPortAddress,clk_Lo|dataLo |outRegMasked); // e
	bool sendStartBytes = true;

	// 20090810
	// BUG: This loop doesn't work right for writing MEMORY beyond a page boundary.
	// For example, writing  2 bytes starting at address 15, should 
	// - set address to 15  - send data for address 15  - issue stop, wait 10ms,
	// - set address to 16  - send data for address 16  - issue stop, wait 10ms,
	// - return
	// However there is no calling code that makes such a request.
	// This code does work for MEMORY, in the normal usage:
	// - the start address is a multiple of 16, and
	// - numBytes is 16 or less.
	// This bug also does not apply when writing to the port.

	for (iPage=0;iPage<=numPages;iPage++)
	{
		// At this point, the Clk signal is known to be low.
		startBytes[1] = (char) ((address+(iPage*16)) & 0xFF); // Memory address

		if (iPage < numPages) {
		   pageByteCount = 16;
		} else {
		   pageByteCount = numBytes-iPage*16;
		}

		// write out all bytes in this page
		for (int sByte = 0, iByte = 0; iByte < pageByteCount; )
		{
			// At this point, the Clk signal is known to be low.
			if (sendStartBytes) {
				dataByte = startBytes[sByte++];
				if (sByte == numStartBytes) {
					sendStartBytes = false;
				}
			} else {
				dataByte = *buffer++;
				iByte++;
			}
	
			// write out all bits in current dataByte
			for (iBit=7;iBit>=0;iBit--)
			{
				// get the bit (MSB-->LSB) and place in sdaBit position, set SCL low  
				if ((dataByte >> iBit) & 0x1) {
					outBit = m_config.sdaOutBit;
				} else {
					outBit = 0;
				}

				// Change data while clock is low, then clock high and low again
				//
				//        first bit    second bit  ... etc ...
				//      a___b___c___ a___b___c___
				//       ___________  ____________
				// Data X___________ X____________
				//           ___          ___
				// Clk  ____/   \___ ____/   \____

				WriteSbaRegister(m_sbaSlot,m_config.outPortAddress,clk_Lo|outBit|outRegMasked); // a
				WriteSbaRegister(m_sbaSlot,m_config.outPortAddress,clk_Hi|outBit|outRegMasked); // b
				WriteSbaRegister(m_sbaSlot,m_config.outPortAddress,clk_Lo|outBit|outRegMasked); // c

			} // for (iBit)
			
			// clock the Acknowledge bit out of the device 
			// 
			// Set the data high first, to avoid a false stop caused by race condition,
			// (data rising edge after clock rising edge = false stop)
			//
			// Incorrect: race condition if clk rising edge is faster than data rising edge
			//      ________ _______
			// Data ________/
			//               ___
			// Clk  ________/   \___

			// Correct (prevents race condition)
			// Ack from Pca9501 is read at "c".
			//          a___b___c___d___
			//      ____ ___ _______ ___
			// Data ____/   X input X
			//               _______
			// Clk  ________/       \___

			WriteSbaRegister(m_sbaSlot,m_config.outPortAddress, clk_Lo|dataHi|outRegMasked); // (a)
			WriteSbaRegister(m_sbaSlot,m_config.outPortAddress, clk_Hi|dataHi|outRegMasked); // (b)
			ReadSbaRegister (m_sbaSlot,m_config.inPortAddress,&inReg); // (c)
			WriteSbaRegister(m_sbaSlot,m_config.outPortAddress, clk_Lo|dataHi|outRegMasked); // (d)
			
			// test for ACK 
			if ((inReg&m_config.sdaInBit))
			    retVal = PCA9501_STATUS_NACK;
		}
		
		if ((dir == MEMORY) || (iPage == numPages))
		{
			// Generate a "stop" to initiate data transfer
			// from the Pca9501 internal buffer into EEProm, and wait.
			// For MEMORY, this is needed after every page.
			// For the port, this is needed after the last byte.

			// The clock is known to be low.
			// The old data bit value is random.
			//
			// (a) set data low (prepare to generate rising edge)
			// (b) set clock high
			// (c) set Data high (stop = rising edge while clock is high)
			// (d) wait 11ms (at least 10ms) for transfer (MEMORY only)
			//
			//      ____a___b___c___d_{wait}
			//               _________{wait}
			// Clk  ________/
			//      ____         _____{wait}
			// Data ____\_______/
			//                  ^
			//              c = stop
			
			WriteSbaRegister(m_sbaSlot,m_config.outPortAddress,clk_Lo|dataLo|outRegMasked); // (a)
			WriteSbaRegister(m_sbaSlot,m_config.outPortAddress,clk_Hi|dataLo|outRegMasked); // (b)
			WriteSbaRegister(m_sbaSlot,m_config.outPortAddress,clk_Hi|dataHi|outRegMasked); // (c)

			if (dir == MEMORY)
			{
				tester->WaitmSec(11); // (d)
				// (Not the last page)     // (last page) 
				// Generate Start          // Do not generate Start
				//                         // 
				//      __e___f___g___     //      __e____f___g___
				//      ______             //      _______
				// Clk        \_______     // Clk         \_______
				//      __                 //      ___________
				// Data   \___________     // Data            \___
				//        ^                //
				//     e = start

				if (iPage < numPages) {
					WriteSbaRegister(m_sbaSlot,m_config.outPortAddress,clk_Hi|dataLo|outRegMasked); // (e)
					sendStartBytes = true;
				}
				else {
					WriteSbaRegister(m_sbaSlot,m_config.outPortAddress,clk_Lo|dataHi|outRegMasked); // (f)
				}
			}
		}
		// Restart "iPage" loop with clk low, data varied

	} // for (iPage)

	// Return with both clk and Data low.
	WriteSbaRegister  (m_sbaSlot,m_config.outPortAddress,clk_Lo|dataLo|outRegMasked); // (g)
	return retVal;

} // end Pca9501::WriteBytes()



PCA9501_STATUS      Pca9501::ReadBytes(UCHAR *buffer, DIRECTION_T dir, UINT numBytes, UINT address)
{
    STEPREG           inReg,
		              outReg,
					  outRegMasked,
					  outBit;
	UCHAR             startBytes[3];
	PCA9501_STATUS    retVal = PCA9501_STATUS_ACK;
	UINT              iByte,
					  numStartBytes;
	int               iBit;
	

	// random read leading to sequential

	// form slave address & word address bytes for transmission
	// set device addressing and direction
	startBytes[0] = (char) ((dir<<7)|((m_address&0xFF)<<1)|((dir==IO_EXPANDER)?0x01:0x00));
	numStartBytes = 1 + 2 * (UINT) dir;
	startBytes[1] = address;
	startBytes[2] = startBytes[0] | 0x01;
    
	// get image of register before using it
	ReadSbaRegister(m_sbaSlot,m_config.outPortAddress,&outReg);
	outRegMasked = ~(m_config.sclBit | m_config.sdaOutBit) & outReg;


	// write out preamble to kick off sequential memory read
	for (iByte=0;iByte<numStartBytes;iByte++)
	{
		if (iByte==0 || iByte==2)
		{
			// set start condition
			// set SCL high, set SDA high
			WriteSbaRegister(m_sbaSlot,m_config.outPortAddress,(m_config.sclBit | m_config.sdaOutBit | outRegMasked));
		
			// set SDA low, keep SCL high
			WriteSbaRegister(m_sbaSlot,m_config.outPortAddress,(~m_config.sdaOutBit & outRegMasked) | m_config.sclBit);
		
			// set SCL low, keep SDA low; 
			WriteSbaRegister(m_sbaSlot,m_config.outPortAddress,outRegMasked);
		}
			// write out all bits in current byte 
			for (iBit=7;iBit>=0;iBit--)
			{
                // get the bit (MSB-->LSB) and place in sdaBit position, set SCL low  
                if ((startBytes[iByte]>>iBit)&0x1)
					outBit = m_config.sdaOutBit;
				else
					outBit = 0;

				WriteSbaRegister(m_sbaSlot, m_config.outPortAddress, (~m_config.sclBit & outRegMasked)|outBit);
                
                // set SCL high 
                WriteSbaRegister(m_sbaSlot, m_config.outPortAddress, m_config.sclBit | outRegMasked | outBit);
                
                // set SCL low again 
                WriteSbaRegister(m_sbaSlot, m_config.outPortAddress, (~m_config.sclBit & outRegMasked)|outBit);
			}
			
			// clock the Acknowledge bit out of the device 
			WriteSbaRegister(m_sbaSlot,m_config.outPortAddress, m_config.sclBit | m_config.sdaOutBit | outRegMasked);
			ReadSbaRegister(m_sbaSlot,m_config.inPortAddress,&inReg);
			WriteSbaRegister(m_sbaSlot,m_config.outPortAddress,(~m_config.sclBit & outRegMasked) | m_config.sdaOutBit);
			
			// test for ACK 
			if ((inReg&m_config.sdaInBit))
			    retVal = PCA9501_STATUS_NACK;

	}

	// loop for n iterations reading numBytes bytes into *buffer
	for (iByte=0;iByte<numBytes;iByte++)
	{
	   buffer[iByte]=0;
       for (iBit=7;iBit>=0;iBit--)
	   {
          // clock the data-bit out of the device 
          WriteSbaRegister(m_sbaSlot,m_config.outPortAddress, m_config.sclBit | m_config.sdaOutBit | outRegMasked);
          ReadSbaRegister(m_sbaSlot,m_config.inPortAddress,&inReg);
		  if (inReg & m_config.sdaInBit)
			  buffer[iByte] |= (0x01<<iBit);
          WriteSbaRegister(m_sbaSlot,m_config.outPortAddress,(~m_config.sclBit & outRegMasked) | m_config.sdaOutBit);
	   }

	   // send ACK at end of each byte received except for the last one
	   if (iByte+1 < numBytes)
	   {
			// clock the Acknowledge bit into the device 
			WriteSbaRegister(m_sbaSlot,m_config.outPortAddress, outRegMasked);
			WriteSbaRegister(m_sbaSlot,m_config.outPortAddress, m_config.sclBit | outRegMasked);
			WriteSbaRegister(m_sbaSlot,m_config.outPortAddress, outRegMasked);
	   }
	}

    // set stop 
    // set SCL hi, data low 
	WriteSbaRegister(m_sbaSlot,m_config.outPortAddress, (~m_config.sdaOutBit | m_config.sclBit) & outRegMasked);
        
	// set SDA hi 
	WriteSbaRegister(m_sbaSlot,m_config.outPortAddress,m_config.sdaOutBit | m_config.sclBit | outRegMasked);

	return retVal;
}


Pca9501::Pca9501 (UINT sbaSlot, UINT deviceAddress, PCA9501_CONFIG thisConfig)
{
	m_config = thisConfig;
	m_address = deviceAddress;
	m_sbaSlot = sbaSlot;
}

Pca9501::~Pca9501()
{
	// may need to reconfigure I/O for read to shut down port
	;
}


void Pca9501::SetSbaSlot (UINT sbaSlot)
{
	m_sbaSlot = sbaSlot;
}

void Pca9501::SetDeviceAddress (UINT deviceAddress)
{
	m_address = deviceAddress;
}


