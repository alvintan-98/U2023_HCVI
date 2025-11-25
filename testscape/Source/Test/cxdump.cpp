
#include "../IDrivers/Inventory/FlashHeader.h"
#include "../IDrivers/Sba/Sba.h"
#include "../IDrivers/InitTester.h"

extern "C" int SbiOpen();

main (int argc , char *argv[])
{
	int slot;
	int i;
	STEPREG boardId;
	StiSba sba;
	StiFlashHeader eeprom;
////////////////////////////////////////////////////////////////////////////////////////

	SbiOpen();
	/*
	if (SbiOpen() < 0)
	{
		printf ("Cannot open SBI - aborting.\n");
		return 0;
	}
	*/
    InitializeStepBus ();
	sba.SystemInit();	

	printf ("Hardware diagnostics dump:\n\n");

  for (i = 0;i < OEM_TOTAL_HSS_SLOTS; i++)
  {

	boardId = sba.GetTestHeadBoardId(i);
	
	if (boardId==0xFFFF || boardId==0x0)
	{
		printf (" Board %d -  board id: 0x%04X\n",i,boardId);
	}
	else
	{
		printf ("\n-----  Board %d ------\n", i);
		printf ("Board id: 0x%04X\n",boardId);

		if (sba.ReadEEPromHeader(i,eeprom) == STISTATUS_ERROR)
		{
			printf ("EEProm is unreadable.\n",boardId);		
		}
		else
		{
		printf("Current EEProm content:\nCompany:%s\nBoard Revision:%s\nVersion Number:%s\nPart Number:%s\nSerial Number:%s\n",
			eeprom.GetCompany(), eeprom.GetBoardRevision(), eeprom.GetBoardVersion(), eeprom.GetPartNumber(), eeprom.GetSerialNumber() );	
		}	
		printf ("----------------------\n");
	}
  }

}

