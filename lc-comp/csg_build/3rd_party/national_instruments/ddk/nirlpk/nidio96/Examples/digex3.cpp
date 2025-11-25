/*
*  Digital Example 3
*
*  This example configures Port A of PPIA as input port.
*  
*  Connect the external TTL voltages to 8 lines of port A of PPIA
*  and verify the output of the program.
*
*  Note-This programs reads the whole port. You need to perform masking 
*  operation to verify the individual TTL voltage connected to a digital line.
*
*  $DateTime: 2006/10/24 23:40:45 $
*
*/

#include "stdio.h"
#include "osiBus.h"
#include "t8255.h"
#include "tDIO96.h"

//test function contains the functionality
void test(iBus *bus);

//Intitialise Mite Chip.
void initMite(iBus *bus);


int main()
{
	iBus* bus;
	
	//Each PCI/PXI card has an identifying 32bit PCI ID number.
	//0x10930000 is the manufacturer ID number for all National Instruments cards
	//0x000013C0 is the device ID number for the PXI-6508
	bus = acquireBoard("PXI0::0::INSTR");


	if(bus == NULL){
		printf("Error accessing the PCI device.  Exiting.\n");
		return 1;
	}

	//Intitialise Mite Chip.
	initMite(bus);
	
	//Calling test function
	test(bus);
	
	releaseBoard(bus);
	return 0;
}

//Tell the MITE to link the  BAR1 address to the DAQ Board
//You must initialize the MITE before you write to the rest of the PCI board
void initMite(iBus *bus)
{
	tAddressSpace  Bar0;
	u32 physicalBar1;
	
	//Skip MITE initialization for PCMCIA boards
	//(which do not have a MITE DMA controller)
	if(!bus->get(kIsPciPxiBus,0)) return;
	
	Bar0 = bus->createAddressSpace(kPCI_BAR0);

	//Get the physical address of the DAQ board
	physicalBar1 = bus->get(kBusAddressPhysical,kPCI_BAR1);
	//Tell the MITE to enable BAR1, where the rest of the board's registers are
	Bar0.write32(0xC0, (physicalBar1 & 0xffffff00L) | 0x80);
	
	bus->destroyAddressSpace(Bar0);
}


//Call test function for the required functionality
void test(iBus *bus)
{
	tAddressSpace  Bar1;
	t8255 *PPIA;
	int uPattern;
	
	Bar1 = bus->createAddressSpace(kPCI_BAR1);
	PPIA = new t8255(Bar1);

	//Configure Digital lines of Port A of PPIA as Input
	PPIA->ConfigurationRegister.setControlModeSetType1(1);
	PPIA->ConfigurationRegister.setGroupAMode(0);
	PPIA->ConfigurationRegister.setPortADirection(1);
	PPIA->ConfigurationRegister.flush();
		
	//Read the digital pattern.
	uPattern = PPIA->PortAData.readRegister();
	printf("The digital pattern is 0x%x \n",uPattern);
	
		delete PPIA;
	bus->destroyAddressSpace(Bar1);
}

















