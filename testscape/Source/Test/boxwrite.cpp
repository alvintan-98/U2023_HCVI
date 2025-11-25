#include "MSVSDefs.h"


#include "Sba.h"
#include "FlashHeader.h"
#include "InitTester.h"

extern "C" int SbiOpen();

main (int argc , char *argv[])
{
	int box;
	int i;
	StiSba sba;

	char	answer[128];
	char	serial_number[128];
	char	part_number[128];
	char	version_number[128];
	char	board_revision[128];
	StiFlashHeader flash;


////////////////////////////////////////////////////////////////////////////////////////
	
	if (argc == 1){
		printf ("Please, specify the box number.\n");
		return 0;
	}	

	if (argc > 1){
		if (sscanf(argv[1],"%d",&box)==0) {
			printf("Cannot read the box number. Aborting.\n");
			return 0;
		}
	}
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

	if (sba.ReadBoxFlashHeader(box, flash) == STISTATUS_ERROR){
		printf("Flash Read in the box %d failed!\n", box);
	}else{
		printf("Current Flash content:\nCompany:%s\nBoard Revision:%s\nVersion Number:%s\nPart Number:%s\nSerial Number:%s\n",
			flash.GetCompany(), flash.GetBoardRevision(), flash.GetBoardVersion(), flash.GetPartNumber(), flash.GetSerialNumber() );
	}

	printf("Continue? (y/n) \n");	
	scanf( "%s", answer );
	if ( strcmp(answer,"n") == 0 ){
		printf ("Aborted.\n");
		return 0;
	}


	printf("Enter Board Revision\n");
	scanf( "%s", board_revision );

	printf("Enter Version Number\n");
	scanf( "%s", version_number );

	printf("Enter Part Number\n");
	scanf( "%s", part_number );

	printf("Enter Serial Number\n");
	scanf( "%s", serial_number );

	flash = StiFlashHeader();
	//flash.SetCompany("STEPTECH");
	flash.SetCompany("LTX     ");
 	flash.SetSerialNumber(serial_number);
	flash.SetPartNumber(part_number);
	flash.SetBoardVersion(version_number);
	flash.SetBoardRevision(board_revision);

	if ( sba.WriteBoxFlashHeader(box, flash) == STISTATUS_OK )
	{
		printf("Flash Write in the box %d done.\n", box);
		return 1;
	}
	else
	{
		printf("Flash Write in the box %d failed!\n", box);
		return 0;
	}
	
}

