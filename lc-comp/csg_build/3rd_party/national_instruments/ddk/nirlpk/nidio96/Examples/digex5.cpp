/*
*  Digital Example 5
*
*  This example configures Port A of PPIA, Port A of PPIB & Port A of PPIC 
*  as output ports and writes out 0 through 0xFF consecutively to all of these ports. 
*
*  Write 0 through 0xFF to the DIO registers and make sure
*  the DIO lines toggle.
*  
*  Note-This example works only on DIO96 Boards.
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
	//Since ChipObject can be relocated with setAddressOffset(), you can instantiate it 
	//4 times on a DIO96 board (one for each of four 8255's present on these boards).
	t8255 *PPIA, *PPIB, *PPIC;
	int i;//Loop iteration variable

	Bar1 = bus->createAddressSpace(kPCI_BAR1);
	PPIA = new t8255(Bar1);
	PPIB = new t8255(Bar1);
	PPIC = new t8255(Bar1);

	//This address offset is added to a register's offset before being passed to a
	//register's write/read method.
	PPIA->setAddressOffset(0x00);
	PPIB->setAddressOffset(0x04);
	PPIC->setAddressOffset(0x08);

	//Configure Digital lines of Port A of PPIA as Output
	PPIA->ConfigurationRegister.setControlModeSetType1(1);
	PPIA->ConfigurationRegister.setGroupAMode(0);
	PPIA->ConfigurationRegister.setPortADirection(0);
	PPIA->ConfigurationRegister.flush();

	//Configure Digital lines of Port A of PPIB as Output
	PPIB->ConfigurationRegister.setControlModeSetType1(1);
	PPIB->ConfigurationRegister.setGroupAMode(0);
	PPIB->ConfigurationRegister.setPortADirection(0);
	PPIB->ConfigurationRegister.flush();

	//Configure Digital lines of Port A of PPIB as Output
	PPIC->ConfigurationRegister.setControlModeSetType1(1);
	PPIC->ConfigurationRegister.setGroupAMode(0);
	PPIC->ConfigurationRegister.setPortADirection(0);
	PPIC->ConfigurationRegister.flush();
		
	printf("Writing to Port A of PPIA, Port A of PPIB & Port A of PPIC ...\n");
	//Write 0x00 to 0xFF to the digital lines, can be checked by putting a break point.
	for(i=0;i<=255;i++)
	{
		PPIA->PortAData.writeRegister(i);
		PPIB->PortAData.writeRegister(i);
		PPIC->PortAData.writeRegister(i);
	}

	delete PPIA;
	delete PPIB;
	delete PPIC;
	bus->destroyAddressSpace(Bar1);
}

















