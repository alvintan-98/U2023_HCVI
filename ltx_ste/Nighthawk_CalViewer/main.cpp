#include <stdio.h>
#include <stdlib.h>
#include "DetectorCalfactor.h"


int main()
{
	NightHawkCalTable *caltable = new NightHawkCalTable;
	
	
	printf("%lu\n", sizeof(unsigned long));
	printf("%lu\n", sizeof(unsigned char));
	printf("%lu\n", sizeof(double));
	
	 caltable->ReadFromFile("NightHawk_Calfactors_Factory_SN11434417.cal");
	 
	 
	 
	 printf("\n*********************************************\n");
	 printf("*********************************************\n");
	 
	 std::string partNum, serialNum, revision;
	 caltable->GetBaseboardInfo(  partNum,  serialNum, revision);
	 printf("Baseboard %s	Rev %s		Serial %s\n", partNum.c_str(), revision.c_str(), serialNum.c_str());
	 caltable->GetSourceInfo(  partNum,  serialNum, revision);
	 printf("Source    %s	Rev %s		Serial %s\n", partNum.c_str(), revision.c_str(), serialNum.c_str());
	 caltable->GetReceiveInfo(  partNum,  serialNum, revision);
	 printf("FEM       %s	Rev %s		Serial %s\n", partNum.c_str(), revision.c_str(), serialNum.c_str());
	 caltable->GetSynthesizerInfo(  partNum,  serialNum, revision);
	 printf("Synth     %s	Rev %s		Serial %s\n", partNum.c_str(), revision.c_str(), serialNum.c_str());
	 caltable->GetDigitizerInfo(  partNum,  serialNum, revision);
	 printf("Digitizer %s	Rev %s		Serial %s\n", partNum.c_str(), revision.c_str(), serialNum.c_str());
	
	 printf("\nTemperature %fc\n", caltable->GetTemperature());
	 printf("Cal File Version =%u\n", caltable->GetCalFileVersion());
	 printf("Generator Used = %s\n", caltable->GetCalGeneratorIdString().c_str());
	 printf("DMM Used = %s\n", caltable->GetDmmIdString().c_str());
	         
    
      //  std::string GetDmmIdString(){return(calDmmIdString);};
	
	
	
	delete caltable;
	
	
	
	return(0);
}
