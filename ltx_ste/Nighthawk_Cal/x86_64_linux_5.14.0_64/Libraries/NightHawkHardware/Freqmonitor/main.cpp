 

#include <vector>
#include <string>
#include "NightHawkControl.h"
 
 

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>



#include "rts_timer.h"
 
#include "SYNTH.h"
#include "ScpiLan.h"

int main()
{

 

    unsigned val = readRegValue(0x500);
    printf("Fpga Revision     = %10X\n", val); 
    
    
    ScpiLanConnection specAn;
    
    specAn.Connect("159.75.112.30", 5025);
    
    
    specAn.Talk	(":CALC:MARK1:STAT OFF " );  //perform a max search
        
     specAn.Talk	(":CALC:MARK:MAX " );  //perform a max search
     

	specAn.Talk	(":CALC:MARK:X? "  );  
	
	std::string resp;
	specAn.Listen(resp);
	printf("Rep = %s\n", resp.c_str());
	
	specAn.Talk (":CAL:AUTO OFF");
    

    printf("SYNTH Temperature = %10f\n", NHSYNTH.ReadTemperature());
    
    
    
    printf("SYNTH 1074 VTUNE = %10f\n" ,NHSYNTH.ReadAdcVoltage(VTUNE_1074, 10));
#if 0  
    FILE *calfile = NULL;
    std::string filename = "/u/jkondel/LCRF/DATA/FreqMonitor_crystek.dat";
    calfile = fopen(filename.c_str(), "w");
    if(!calfile)
    {
        fprintf(stderr, "ERROR WRITING FILE!\n");
    }
 
     for(int i= 0;i<28800;i++)
     {
     	double temperature = NHSYNTH.ReadTemperature();
	double vtune = NHSYNTH.ReadAdcVoltage(VTUNE_1074, 10);
	specAn.Talk	(":CALC:MARK:MAX " );  //perform a max search
	specAn.Talk	(":CALC:MARK:X? "  );  
	sleep(1);
	
	size_t loc;
	
	std::string resp;
	 
	specAn.Listen(resp);
	
	loc = resp.find('\n');
	if(loc!=-1){
	char junk[255];
	resp.copy(junk, loc);
	fprintf(calfile, "%f   %f   %s\n", temperature, vtune,junk);
	fflush(calfile);
	}
	
     	//sleep(1);
     
     
     
     }
     
     
     
     
     fclose(calfile);
    
#endif

    return(0);
}



