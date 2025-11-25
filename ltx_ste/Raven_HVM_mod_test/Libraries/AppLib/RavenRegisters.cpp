#include "RavenRegisters.h"
#include <iostream>
#include <iomanip>
using namespace std;

void WriteAndPrintRegister(
	unsigned int cage,
    unsigned int slot,
    unsigned int offset,
    STEPREG registerData)
{
       // slot = cage x 32  +  slot
       // slot = 7 x 32 + 6 = 230
    unsigned long result = WriteRegister((cage*32) + slot, offset, registerData);
    if (result != 0)
    {
        printf("Register write failed for slot %u offset 0x%x\n", 
            slot, offset);
    }
    else
    {
        printf("Wrote value 0x%0x to slot %u offset 0x%x\n",
            registerData, slot, offset);
    }
}

void HmmModuleWriteRegister(UnsignedS Brick, UnsignedS Module, UnsignedS AddressOffset, UnsignedS Data, BoolS Debug)
{
	TIME.Wait(0.0);
	unsigned int cage = 7;
	unsigned int slot = Brick + 3;
	int moduleOffset[4] = {1,2,4,5};
  unsigned int offset = AddressOffset + 0x100 + (0x20 * moduleOffset[(Module-1)]);
	if(Debug)
	{
		cout << endl;
		cout << "Cage = " << cage << "   Slot = " << slot;
		cout << "  Offset = 0x" << hex << setw(4) << setfill('0') << offset;
		cout << "  Data = 0x" << hex << setw(4) << setfill('0') << Data << endl;
	}

	WriteRegister((cage*32) + slot, offset, Data);

	TIME.Wait(0.0);
	return;
}

UnsignedS HmmModuleReadRegister(UnsignedS Brick, UnsignedS Module, UnsignedS AddressOffset, BoolS Debug)
{
	TIME.Wait(0.0);
	unsigned int cage = 7;
	unsigned int slot = Brick + 3;
	
  int moduleOffset[4] = {1,2,4,5};
	unsigned int offset = AddressOffset + 0x100 + (0x20 * moduleOffset[(Module-1)]);

	UnsignedS Data = RFDIAG.ReadRegister(Brick,offset);
	//ReadRegister((cage*32) + slot, offset, Data);

	if(Debug)
	{
		cout << endl;
		cout << "Cage = " << cage << "   Slot = " << slot;
		cout << "  Offset = 0x" << hex << setw(4) << setfill('0') << offset;
		cout << "  Data = 0x" << hex << setw(4) << setfill('0') << Data << endl;
	}


	TIME.Wait(0.0);
	return Data;
}


void HmmMSBWriteRegister(UnsignedS Brick, UnsignedS AddressOffset, UnsignedS Data, BoolS Debug)
{
	TIME.Wait(0.0);
	unsigned int cage = 7;
	unsigned int slot = Brick + 3;
	unsigned int offset = AddressOffset;

	if(Debug)
	{
		cout << endl;
		cout << "Cage = " << cage << "   Slot = " << slot;
		cout << "  Offset = 0x" << hex << setw(4) << setfill('0') << offset;
		cout << "  Data = 0x" << hex << setw(4) << setfill('0') << Data << endl;
	}

	WriteRegister((cage*32) + slot, offset, Data);

	TIME.Wait(0.0);
	return;
}


void HmmModuleHardwareCPLDReset(UnsignedS Brick, UnsignedS Module, BoolS Debug) 
/*
AEL:  This function will perform a hardware reset of the CPLD of a given Module
		****** For QP modules the PA will be disabled and calibration data erased
*/
{
	TIME.Wait(0.0);
	cout << endl;
	cout << endl;
	cout << "Initiating Hardware reset of Module# " << Module << " on Brick " << Brick << endl;
	cout << "****WARNING**** PA Will be turned off" << endl;
	cout << endl;
	HmmModuleWriteRegister(Brick, Module, 0x01, 0x8000, true);

	TIME.Wait(0.0);
	return;
}

void HmmModuleSwitchAndDSAReset(UnsignedS Brick, UnsignedS Module, BoolS Debug) 
/*
AEL:  This function will reset all RF switches of a port module CPLD
*/
{
	TIME.Wait(0.0);
	cout << endl;
	cout << endl;

	UnsignedS ModuleBaseAddr = 0x00;
	UnsignedS RegisterAddress = 0x00;
	UnsignedS RegisterReadData = 0x00;
	UnsignedS RegisterWriteData = 0x00;
	UnsignedS AddrOffset = 0x00;
	UnsignedS ModuleType = 0;

	ModuleBaseAddr = 0x100 + (0x20 * (Module-1));
	RegisterAddress = ModuleBaseAddr + 0x01;
	RegisterReadData = RFDIAG.ReadRegister(Brick,RegisterAddress);

	ModuleType = RegisterReadData >> 8;
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Data Readback = 0x" << setw(4) << RegisterReadData;
		cout << "   Module type is  " << ModuleType << endl;
	}
	if(ModuleType != 1)
	{
		cout << endl;
		cout << " NOT AN RF32 Quad Port Module, Module will not be reset" << endl;
		cout << endl;
		return;
	}

	AddrOffset = 0x05;
	RegisterWriteData = 0xFFFF;
	RegisterAddress = ModuleBaseAddr + AddrOffset;
	HmmModuleWriteRegister(Brick, Module, AddrOffset, RegisterWriteData, false);
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Write = 0x" << setw(4) << RegisterWriteData;
		cout << "   Attenuator (DSA) Register  All DSA's to 31.75dB" << endl;
	}

	AddrOffset = 0x06;
	RegisterWriteData = 0x20;
	RegisterAddress = ModuleBaseAddr + AddrOffset;
	HmmModuleWriteRegister(Brick, Module, AddrOffset, RegisterWriteData, false);
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Write = 0x" << setw(4) << RegisterWriteData;
		cout << "   Det Enable Register, all Detectors Disabled" << endl;
	}

	AddrOffset = 0x10;
	RegisterWriteData = 0x2DA;
	RegisterAddress = ModuleBaseAddr + AddrOffset;
	HmmModuleWriteRegister(Brick, Module, AddrOffset, RegisterWriteData, false);
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Write = 0x" << setw(4) << RegisterWriteData;
		cout << "  QuadPort Module Source Input Register, Source Isolated" << endl;
	}

	AddrOffset = 0x11;
	RegisterWriteData = 0xEAA;
	RegisterAddress = ModuleBaseAddr + AddrOffset;
	HmmModuleWriteRegister(Brick, Module, AddrOffset, RegisterWriteData, false);
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Write = 0x" << setw(4) << RegisterWriteData;
		cout << "  QuadPort Module Source Outuput DUTPort Select Register" << endl;
	}

	AddrOffset = 0x12;
	RegisterWriteData = 0xEEEE;
	RegisterAddress = ModuleBaseAddr + AddrOffset;
	HmmModuleWriteRegister(Brick, Module, AddrOffset, RegisterWriteData, false);
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Write = 0x" << setw(4) << RegisterWriteData;
		cout << "  QuadPort Module Receive LNA1 Register, ALL LNA1's terminated" << endl;
	}

	AddrOffset = 0x13;
	RegisterWriteData = 0x3E;
	RegisterAddress = ModuleBaseAddr + AddrOffset;
	HmmModuleWriteRegister(Brick, Module, AddrOffset, RegisterWriteData, false);
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Write = 0x" << setw(4) << RegisterWriteData;
		cout << "  QuadPort Module Receive Port Select Register" << endl;
	}

	AddrOffset = 0x14;
	RegisterWriteData = 0xEEEE;
	RegisterAddress = ModuleBaseAddr + AddrOffset;
	HmmModuleWriteRegister(Brick, Module, AddrOffset, RegisterWriteData, false);
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Write = 0x" << setw(4) << RegisterWriteData;
		cout << "  QuadPort Module Vector Control Register, Incident Selected DUT Ports, Terminated LNA1's selected" << endl;
	}

	AddrOffset = 0x15;
	RegisterWriteData = 0x27BB;
	RegisterAddress = ModuleBaseAddr + AddrOffset;
	HmmModuleWriteRegister(Brick, Module, AddrOffset, RegisterWriteData, false);
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Write = 0x" << setw(4) << RegisterWriteData;
		cout << "  QuadPort Module LNA2, LNA3 & Discriminator Register, ALL Isolated" << endl;
	}

	AddrOffset = 0x16;
	RegisterWriteData = 0x14;
	RegisterAddress = ModuleBaseAddr + AddrOffset;
	HmmModuleWriteRegister(Brick, Module, AddrOffset, RegisterWriteData, false);
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Write = 0x" << setw(4) << RegisterWriteData;
		cout << "  QuadPort Module LO Term & LO Gain Register,,LO freq amp selected, LO Terminated" << endl;
	}

	AddrOffset = 0x17;
	RegisterWriteData = 0x9751;
	RegisterAddress = ModuleBaseAddr + AddrOffset;
	HmmModuleWriteRegister(Brick, Module, AddrOffset, RegisterWriteData, false);
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Write = 0x" << setw(4) << RegisterWriteData;
		cout << "  QuadPort Module IF Control Register,  IF Isolated" << endl;
	}

	AddrOffset = 0x1A;
	RegisterWriteData = 0x6300;
	RegisterAddress = ModuleBaseAddr + AddrOffset;
	HmmModuleWriteRegister(Brick, Module, AddrOffset, RegisterWriteData, false);
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Write = 0x" << setw(4) << RegisterWriteData;
		cout << "  QuadPort Module Analog Mux Register" << endl;
	}

	TIME.Wait(0.0);
	return;
}


BoolS DumpModuleRegisters(UnsignedS Brick, UnsignedS Module, BoolS Debug) 
/*
AEL:  This function will read back all module CPLD control registers
		from a single module
*/
{

	TIME.Wait(0.0);
	UnsignedS ModuleIdentificationData = 0;
	IntS1D ModuleType(8,0);   // -1 = None,  0 = Split/Mux Module ,   1 = QP Module
//		ModuleType.SetOffset(1,1);

	UnsignedS ModuleBaseAddr = 0x00;
	UnsignedS RegisterAddress = 0x00;
	UnsignedS RegisterReadData = 0x00;
	UnsignedS AddrOffset = 0x00;
  int moduleOffset[4] = {1,2,4,5};

	if(Debug)
	{
		cout << endl << endl;
		cout << "Dumping Register Data for Module# " << Module << " of Brick# " << Brick << endl;
		cout << endl;
	}

	cout << setfill('0');

	// Find the modules installed 
	for(UnsignedS MSBModulePosition = 1; MSBModulePosition <=4; ++MSBModulePosition)
	{
		ModuleBaseAddr = 0x100 + (0x20 * moduleOffset[(MSBModulePosition-1)]);
		RegisterAddress = ModuleBaseAddr + 0x01;
		ModuleIdentificationData = RFDIAG.ReadRegister(Brick,RegisterAddress);
		ModuleType[MSBModulePosition-1] = ModuleIdentificationData >> 8;
		if(Debug)
		{
			cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Data Readback = 0x" << setw(4) << ModuleIdentificationData;
			cout << "   Module type is  " << ModuleType[MSBModulePosition-1] << endl;
		}
	}

	if (Debug)
	{
		cout << endl;
	}

	ModuleBaseAddr = 0x100 + (0x20 * moduleOffset[(Module-1)]);

	AddrOffset = 0x00;
	RegisterAddress = ModuleBaseAddr + AddrOffset;
	RegisterReadData = RFDIAG.ReadRegister(Brick,RegisterAddress);
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Data Readback = 0x" << setw(4) << RegisterReadData;
		cout << "   Module Test Register  " << endl;
	}

	AddrOffset = 0x01;
	RegisterAddress = ModuleBaseAddr + AddrOffset;
	RegisterReadData = RFDIAG.ReadRegister(Brick,RegisterAddress);
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Data Readback = 0x" << setw(4) << RegisterReadData;
		cout << "   Module Identification  " << endl;
	}

	AddrOffset = 0x02;
	RegisterAddress = ModuleBaseAddr + AddrOffset;
	RegisterReadData = RFDIAG.ReadRegister(Brick,RegisterAddress);
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Data Readback = 0x" << setw(4) << RegisterReadData;
		cout << "   UFM Setup Register  " << endl;
	}

	AddrOffset = 0x03;
	RegisterAddress = ModuleBaseAddr + AddrOffset;
	RegisterReadData = RFDIAG.ReadRegister(Brick,RegisterAddress);
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Data Readback = 0x" << setw(4) << RegisterReadData;
		cout << "   UFM Write Data Register  " << endl;
	}

	AddrOffset = 0x04;
	RegisterAddress = ModuleBaseAddr + AddrOffset;
	RegisterReadData = RFDIAG.ReadRegister(Brick,RegisterAddress);
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Data Readback = 0x" << setw(4) << RegisterReadData;
		cout << "   UFM Read Data Register  " << endl;
	}

	AddrOffset = 0x05;
	RegisterAddress = ModuleBaseAddr + AddrOffset;
	RegisterReadData = RFDIAG.ReadRegister(Brick,RegisterAddress);
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Data Readback = 0x" << setw(4) << RegisterReadData;
		cout << "   Attenuator (DSA) Register  " << endl;
	}

	AddrOffset = 0x06;
	RegisterAddress = ModuleBaseAddr + AddrOffset;
	RegisterReadData = RFDIAG.ReadRegister(Brick,RegisterAddress);
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Data Readback = 0x" << setw(4) << RegisterReadData;
		cout << "  Detector Enable Register  " << endl;
	}

	AddrOffset = 0x07;
	RegisterAddress = ModuleBaseAddr + AddrOffset;
	RegisterReadData = RFDIAG.ReadRegister(Brick,RegisterAddress);
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Data Readback = 0x" << setw(4) << RegisterReadData;
		cout << "  Unused Register  " << endl;
	}

	AddrOffset = 0x08;
	RegisterAddress = ModuleBaseAddr + AddrOffset;
	RegisterReadData = RFDIAG.ReadRegister(Brick,RegisterAddress);
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Data Readback = 0x" << setw(4) << RegisterReadData;
		cout << "  Power Suppy Enable Register  " << endl;
	}

	AddrOffset = 0x09;
	RegisterAddress = ModuleBaseAddr + AddrOffset;
	RegisterReadData = RFDIAG.ReadRegister(Brick,RegisterAddress);
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Data Readback = 0x" << setw(4) << RegisterReadData;
		cout << "  ADC Control Register  " << endl;
	}

	AddrOffset = 0x0A;
	RegisterAddress = ModuleBaseAddr + AddrOffset;
	RegisterReadData = RFDIAG.ReadRegister(Brick,RegisterAddress);
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Data Readback = 0x" << setw(4) << RegisterReadData;
		cout << "  ADC Readback Register  " << endl;
	}

	AddrOffset = 0x0B;
	RegisterAddress = ModuleBaseAddr + AddrOffset;
	RegisterReadData = RFDIAG.ReadRegister(Brick,RegisterAddress);
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Data Readback = 0x" << setw(4) << RegisterReadData;
		cout << "  Unused Register  " << endl;
	}

	AddrOffset = 0x0C;
	RegisterAddress = ModuleBaseAddr + AddrOffset;
	RegisterReadData = RFDIAG.ReadRegister(Brick,RegisterAddress);
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Data Readback = 0x" << setw(4) << RegisterReadData;
		cout << "  Distribution Module Input Mode Register  " << endl;
	}

	AddrOffset = 0x0D;
	RegisterAddress = ModuleBaseAddr + AddrOffset;
	RegisterReadData = RFDIAG.ReadRegister(Brick,RegisterAddress);
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Data Readback = 0x" << setw(4) << RegisterReadData;
		cout << "  Distribution Module Output Mode Register for J1/J2 " << endl;
	}

	AddrOffset = 0x0E;
	RegisterAddress = ModuleBaseAddr + AddrOffset;
	RegisterReadData = RFDIAG.ReadRegister(Brick,RegisterAddress);
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Data Readback = 0x" << setw(4) << RegisterReadData;
		cout << "  Distribution Module Output Mode Register for J3/J4 " << endl;
	}

	AddrOffset = 0x0F;
	RegisterAddress = ModuleBaseAddr + AddrOffset;
	RegisterReadData = RFDIAG.ReadRegister(Brick,RegisterAddress);
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Data Readback = 0x" << setw(4) << RegisterReadData;
		cout << "  Unused Register" << endl;
	}

	AddrOffset = 0x10;
	RegisterAddress = ModuleBaseAddr + AddrOffset;
	RegisterReadData = RFDIAG.ReadRegister(Brick,RegisterAddress);
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Data Readback = 0x" << setw(4) << RegisterReadData;
		cout << "  QuadPort Module Source Input Register" << endl;
	}

	AddrOffset = 0x11;
	RegisterAddress = ModuleBaseAddr + AddrOffset;
	RegisterReadData = RFDIAG.ReadRegister(Brick,RegisterAddress);
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Data Readback = 0x" << setw(4) << RegisterReadData;
		cout << "  QuadPort Module Source Outuput DUTPort Select Register" << endl;
	}

	AddrOffset = 0x12;
	RegisterAddress = ModuleBaseAddr + AddrOffset;
	RegisterReadData = RFDIAG.ReadRegister(Brick,RegisterAddress);
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Data Readback = 0x" << setw(4) << RegisterReadData;
		cout << "  QuadPort Module Receive LNA1 Register" << endl;
	}

	AddrOffset = 0x13;
	RegisterAddress = ModuleBaseAddr + AddrOffset;
	RegisterReadData = RFDIAG.ReadRegister(Brick,RegisterAddress);
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Data Readback = 0x" << setw(4) << RegisterReadData;
		cout << "  QuadPort Module Receive Port Select Register" << endl;
	}

	AddrOffset = 0x14;
	RegisterAddress = ModuleBaseAddr + AddrOffset;
	RegisterReadData = RFDIAG.ReadRegister(Brick,RegisterAddress);
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Data Readback = 0x" << setw(4) << RegisterReadData;
		cout << "  QuadPort Module Vector Control Register" << endl;
	}

	AddrOffset = 0x15;
	RegisterAddress = ModuleBaseAddr + AddrOffset;
	RegisterReadData = RFDIAG.ReadRegister(Brick,RegisterAddress);
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Data Readback = 0x" << setw(4) << RegisterReadData;
		cout << "  QuadPort Module LNA2, LNA3 & Discriminator Register" << endl;
	}

	AddrOffset = 0x16;
	RegisterAddress = ModuleBaseAddr + AddrOffset;
	RegisterReadData = RFDIAG.ReadRegister(Brick,RegisterAddress);
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Data Readback = 0x" << setw(4) << RegisterReadData;
		cout << "  QuadPort Module LO Term & LO Gain Register" << endl;
	}

	AddrOffset = 0x17;
	RegisterAddress = ModuleBaseAddr + AddrOffset;
	RegisterReadData = RFDIAG.ReadRegister(Brick,RegisterAddress);
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Data Readback = 0x" << setw(4) << RegisterReadData;
		cout << "  QuadPort Module IF Control Register" << endl;
	}

	AddrOffset = 0x18;
	RegisterAddress = ModuleBaseAddr + AddrOffset;
	RegisterReadData = RFDIAG.ReadRegister(Brick,RegisterAddress);
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Data Readback = 0x" << setw(4) << RegisterReadData;
		cout << "  QuadPort Module Digipot0 Register" << endl;
	}

	AddrOffset = 0x19;
	RegisterAddress = ModuleBaseAddr + AddrOffset;
	RegisterReadData = RFDIAG.ReadRegister(Brick,RegisterAddress);
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Data Readback = 0x" << setw(4) << RegisterReadData;
		cout << "  QuadPort Module Digipot1 Register" << endl;
	}

	AddrOffset = 0x1A;
	RegisterAddress = ModuleBaseAddr + AddrOffset;
	RegisterReadData = RFDIAG.ReadRegister(Brick,RegisterAddress);
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Data Readback = 0x" << setw(4) << RegisterReadData;
		cout << "  QuadPort Module Analog Mux Register" << endl;
	}

	AddrOffset = 0x1B;
	RegisterAddress = ModuleBaseAddr + AddrOffset;
	RegisterReadData = RFDIAG.ReadRegister(Brick,RegisterAddress);
	if(Debug)
	{
		cout << hex << "Addr 0x" << setw(4) << RegisterAddress << "   Data Readback = 0x" << setw(4) << RegisterReadData;
		cout << "  QuadPort Module 11.5V Register" << endl;
	}

	TIME.Wait(0.0);

	return false;
}





