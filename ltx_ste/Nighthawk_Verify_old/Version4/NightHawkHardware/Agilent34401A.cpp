#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include "Agilent34401A.h"

CalDmm::CalDmm()
{
    m_MeterIdString = "";
    m_initOk = false;
}
CalDmm::CalDmm(bool init)
{
    m_MeterIdString = "";
    m_initOk = false;
    
    if(init)
        InitMeter();
        
}
CalDmm::~CalDmm()
{



}

int CalDmm::InitMeter()
{
    GPIB.Initialize(DMM_GPIB_ADDRESS,GPIB_EOS_DEFAULT,0x0A );
    if(!GPIB.Detect(DMM_GPIB_ADDRESS))
    {
        fprintf(stderr, "ERROR --> DMM Not Found on GPIB Address %u\n", DMM_GPIB_ADDRESS);
        return(-1);
    }

    std::string meter_id;
    GPIB.Talk(DMM_GPIB_ADDRESS, "*IDN?");
    meter_id = GPIB.Listen(DMM_GPIB_ADDRESS);
    
    printf("DMM FOUND: %s\n", ((std::string)meter_id).c_str());
    
    m_MeterIdString = meter_id;
    
    //Reset
    GPIB.Talk(DMM_GPIB_ADDRESS,"*RST;*CLS");
    
    m_initOk = true;

    return(0);

}
bool CalDmm::IsMeterInitialized()
{
    return(m_initOk);
}


std::string CalDmm::GetMeterIdString()
{
 
    return(m_MeterIdString);
}

double CalDmm::MeasureV( unsigned avgs)
{

    if(!m_initOk)
        InitMeter();


    short listen =1;
    char buf[255];

    int value;
 
    double voltage = 0;
    unsigned i;
    std::string readbackString;
    for(i=0;i<avgs;i++)
    {
  
        GPIB.Talk(DMM_GPIB_ADDRESS, "MEASure:VOLTage:DC?");
        readbackString = GPIB.Listen(DMM_GPIB_ADDRESS);
    
        voltage += StringToDouble(readbackString.c_str());
    
    }
    voltage/=(double)avgs;
    return(voltage);
}

double  CalDmm::StringToDouble( const char *string_val)
{
	unsigned text_length;
	
	char *string_loc=NULL;	//going to create a copy so I can modify it
	char *split_token=NULL;
	char *end_of_number=NULL;
	double value=0.0;
	double unit_scale = 1.0;
	char unitz;
	


	text_length = strlen(string_val);
	//JAMES_PRINT_STUFF printf("The length is %u\n", text_length);
	string_loc = (char*)malloc(text_length + 1);//1 more for term
	if(string_loc == NULL)
	{
		printf("Error allocating freq_string_loc\n");
		return(0.0);
	}
	
	memcpy(string_loc, string_val, text_length*sizeof(char));
	string_loc[text_length] = '\0';
	
	split_token = strtok(string_loc, "TGMKHmunpfh"); //Take everything before the unit and convert to dbl
	if(split_token != NULL)	
	{
	//	JAMES_PRINT_STUFF printf("%s\n",split_token);
		value=strtod(split_token, &end_of_number);
	}
	else
	{
		//printf("BLANK ENTRY\n");
		value = 0.0;
	}
	//JAMES_PRINT_STUFF printf("Value is %f\n",value);

	//Now figure out the unit modifier 
	memcpy(string_loc, string_val, text_length*sizeof(char));
	string_loc[text_length] = '\0';
	split_token = strpbrk(string_loc, "TGMKHmunpfh");
	if(split_token !=NULL)	//then we have found one of these units
	{
  printf("Unit Found = %c \n", *split_token);
		unitz=*split_token;
		
		switch(unitz){
		
			case 'T':
				unit_scale = 1000000000000.0;
				break;
			case 'G':
				unit_scale = 1000000000.0;
				break;
			case 'M':
				unit_scale = 1000000.0;
				break;
			case 'K':
				unit_scale = 1000.0;
				break;
			case 'H':
				unit_scale = 1.0;
				break;
			case 'm':
				unit_scale = 0.001;
				break;
			case 'u':
				unit_scale = 0.000001;
				break;
			case 'n':
				unit_scale = 0.000000001;;
				break;
			case 'p':
				unit_scale = 0.000000000001;
				break;
			case 'f':
				unit_scale = 0.0000000000000001;
				break;
			case 'h':
				unit_scale = 1.0;
				break;
	
			default:
				//JAMES_PRINT_STUFF printf("DEEFault\n");
				unit_scale = 1.0;
				break;
		}		

	}
	else
	{
		//printf("No Unit found, using Hz\n");
		unit_scale = 1.0;
	}
	
	value *=unit_scale;
//	JAMES_PRINT_STUFF printf("Value = %f\n", value);
	free(string_loc);

 	return(value);


}
