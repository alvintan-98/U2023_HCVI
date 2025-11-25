/*
*  Digital Example 2
*
*  This example configures Port 0 as an output port
*  and toggles Line0 as high and then low. 
*
*  Write 0x01 and then 0x00 to the DIO register and make sure
*  the DIO Line0 toggles.
*
*  $DateTime: 2006/07/27 23:51:45 $
*
*/

#include "stdio.h"
#include "osiBus.h"
#include "tstaticDIO.h"


//test function contains the functionality
void test(iBus *bus);

//Intitialise Mite Chip.
void initMite(iBus *bus);


int main()
{
	iBus* bus;
	
	//Each PCI/PXI card has an identifying 32bit PCI ID number.
	//0x10930000 is the manufacturer ID number for all National Instruments cards
	//0x00007085 is the device ID number for the NI PCI-6509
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
	tstaticDIO *board;
	
	Bar1 = bus->createAddressSpace(kPCI_BAR1);
	board = new tstaticDIO(Bar1);

	//Configure Digital lines of Port 0 as Output
	board->IOSelect0.writeDirection(board->IOSelect0.kDirectionOutput);
		
	printf("Writing to Port 0...\n");
	//Write 0x01 to the port 0, output can be checked by putting a break point.
	board->IOPort0Data.writeRegister(0x01);

	//Write 0x00 to the port 0, output can be checked by putting a break point.
	board->IOPort0Data.writeRegister(0x00);


	delete board;
	bus->destroyAddressSpace(Bar1);
}

















