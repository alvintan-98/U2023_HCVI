#include "Unison.h"
#include <stdio.h>
#include <string.h>
#include <string>
#include <stdlib.h>
#include <unistd.h>
#include <ctype.h>
#include <math.h>
#include <ni488.h>
#include "gpib_generator.h"


static unsigned current_gpib;

int gpibGen_set_attenuators(int addr, int side, int state,   char *upperRange,  char *lowerRange)
{
	
	char bufferstring[MAX_STRING_LEN];
    int string_sz;


	if (state == ATT_FIXED)
	{

		switch(side)
    	{	
        	case(SINGLE_SRC):
        
                gpibGen_send_command(addr, "OUTP:AMOD FIX", 13);

                break;
        	case(SIDE1_SRC):
                gpibGen_send_command(addr, "OUTP1:AMOD FIX", 14);

                
                break;
        	case(SIDE2_SRC):
                gpibGen_send_command(addr, "OUTP2:AMOD FIX", 14);

                break;
        	default:
                
                gpibGen_send_command(addr, "OUTP:AMOD FIX", 13);

                break;    
    	}   
		
	

 
	}else
	{

		switch(side)
    	{	
        	case(SINGLE_SRC):
        
                gpibGen_send_command(addr, "OUTP:AMOD AUTO", 14);

                break;
        	case(SIDE1_SRC):
                gpibGen_send_command(addr, "OUTP1:AMOD AUTO", 15);

                
                break;
        	case(SIDE2_SRC):
                gpibGen_send_command(addr, "OUTP2:AMOD AUTO", 15);

                break;
        	default:
                
                gpibGen_send_command(addr, "OUTP:AMOD AUTO", 14);

                break;    
    	}   
		
	






 	

	}



	//Get Upper Range
	if(side == SINGLE_SRC)
    {
        gpibGen_send_command(addr, "OUTP:AFIXED:RANGE:UPPER?", 24);
        
    }else if(side == SIDE1_SRC)
    {
       gpibGen_send_command(addr, "OUTP1:AFIXED:RANGE:UPPER?", 25); 
        
    }
    else if(side == SIDE2_SRC)
    {
       gpibGen_send_command(addr, "OUTP2:AFIXED:RANGE:UPPER?", 25); 
          
    }
    else
    {
        printf("Invalid side passed to gpibGen_get_attenuators\n");  
		//return(-1); 
    }
	string_sz =  gpibGen_get_response(addr, bufferstring);
        
   	if(string_sz<0)
   	{
        printf("ERROR: Failed to read\n");           
        return(GPIB_ERR_READ);
   
   	}
 
    bufferstring[string_sz-1] = '\0';
   sprintf(upperRange, "%s", bufferstring);
    

	//Get lower Range
	if(side == SINGLE_SRC)
    {
        gpibGen_send_command(addr, "OUTP:AFIXED:RANGE:LOWER?", 24);
        
    }else if(side == SIDE1_SRC)
    {
       gpibGen_send_command(addr, "OUTP1:AFIXED:RANGE:LOWER?", 25); 
        
    }
    else if(side == SIDE2_SRC)
    {
       gpibGen_send_command(addr, "OUTP2:AFIXED:RANGE:LOWER?", 25); 
          
    }
    else
    {
        printf("Invalid side passed to gpibGen_get_attenuators\n");  
		//return(-1); 
    }
	string_sz =  gpibGen_get_response(addr, bufferstring);
        
   	if(string_sz<0)
   	{
        printf("ERROR: Failed to read\n");           
        return(GPIB_ERR_READ);
   
   	}
 
    bufferstring[string_sz-1] = '\0';
    //memcpy(lowerRange, bufferstring, (string_sz)*sizeof(char));
    sprintf(lowerRange, "%s", bufferstring);


return(0);

}  

//Get atten state and levels 
int gpibGen_get_attenuators(int addr, int side, int *state, char *upperRange, char *lowerRange)
{

	char bufferstring[MAX_STRING_LEN];
    int string_sz;
    
	//Atten state
    if(side == SINGLE_SRC)
    {
        gpibGen_send_command(addr, "OUTP:AMOD?", 10);
        
    }else if(side == SIDE1_SRC)
    {
       gpibGen_send_command(addr, "OUTP1:AMOD?", 11); 
        
    }
    else if(side == SIDE2_SRC)
    {
       gpibGen_send_command(addr, "OUTP2:AMOD?", 11); 
          
    }
    else
    {
        printf("Invalid side passed to gpibGen_get_attenuators\n");   
		//return(-1);
    }
    
   string_sz =  gpibGen_get_response(addr, bufferstring);
        
   if(string_sz<0)
   {
        printf("ERROR: Failed to read\n");           
        return(GPIB_ERR_READ);
   
   }
 
    bufferstring[string_sz] = '\0';
    //memcpy(freqString, bufferstring, (string_sz-1)*sizeof(char));
    
	//printf("%s\n", bufferstring);

	//sprintf(freqString, "1010.0");
   
	if( strncmp("FIX", bufferstring, 3) == 0)
	{
		
		*state = ATT_FIXED;

	}
	else
	{
		
		*state = ATT_NOT_FIXED;

	}


	//Get Upper Range
	if(side == SINGLE_SRC)
    {
        gpibGen_send_command(addr, "OUTP:AFIXED:RANGE:UPPER?", 24);
        
    }else if(side == SIDE1_SRC)
    {
       gpibGen_send_command(addr, "OUTP1:AFIXED:RANGE:UPPER?", 25); 
        
    }
    else if(side == SIDE2_SRC)
    {
       gpibGen_send_command(addr, "OUTP2:AFIXED:RANGE:UPPER?", 25); 
          
    }
    else
    {
        printf("Invalid side passed to gpibGen_get_attenuators\n");  
		//return(-1); 
    }
	string_sz =  gpibGen_get_response(addr, bufferstring);
        
   	if(string_sz<0)
   	{
        printf("ERROR: Failed to read\n");           
        return(GPIB_ERR_READ);
   
   	}
 
    bufferstring[string_sz-1] = '\0';
   sprintf(upperRange, "%s", bufferstring);
    

	//Get lower Range
	if(side == SINGLE_SRC)
    {
        gpibGen_send_command(addr, "OUTP:AFIXED:RANGE:LOWER?", 24);
        
    }else if(side == SIDE1_SRC)
    {
       gpibGen_send_command(addr, "OUTP1:AFIXED:RANGE:LOWER?", 25); 
        
    }
    else if(side == SIDE2_SRC)
    {
       gpibGen_send_command(addr, "OUTP2:AFIXED:RANGE:LOWER?", 25); 
          
    }
    else
    {
        printf("Invalid side passed to gpibGen_get_attenuators\n");  
		//return(-1); 
    }
	string_sz =  gpibGen_get_response(addr, bufferstring);
        
   	if(string_sz<0)
   	{
        printf("ERROR: Failed to read\n");           
        return(GPIB_ERR_READ);
   
   	}
 
    bufferstring[string_sz-1] = '\0';
    //memcpy(lowerRange, bufferstring, (string_sz)*sizeof(char));
    sprintf(lowerRange, "%s", bufferstring);


  

	
 return(1);

}

int gpibGen_servo_power(int addr, int side)
{

	switch(side)
    {
        case(SINGLE_SRC):
        
                gpibGen_send_command(addr, "SOURCE:POW:ALC:SONCE", 20);

                break;
        case(SIDE1_SRC):
                gpibGen_send_command(addr, "SOURCE1:POW:ALC:SONCE", 21);

                
                break;
        case(SIDE2_SRC):
                gpibGen_send_command(addr, "SOURCE2:POW:ALC:SONCE", 21);

                break;
        default:
                
                gpibGen_send_command(addr, "SOURCE:POW:ALC:SONCE", 20);

                break;
        
        
    }   

return(0);

}

int gpibGen_set_alc_mode(int addr, int side, int mode)
{

	if(mode == ALC_AUTO)
	{
		
		switch(side)
    	{
        	case(SINGLE_SRC):
        
                gpibGen_send_command(addr, "SOURCE:POW:ALC AUTO", 19);

                break;
        	case(SIDE1_SRC):
                gpibGen_send_command(addr, "SOURCE1:POW:ALC AUTO", 20);

                
                break;
        	case(SIDE2_SRC):
                gpibGen_send_command(addr, "SOURCE2:POW:ALC AUTO", 20);

                break;
        	default:
                
                gpibGen_send_command(addr, "SOURCE:POW:ALC AUTO", 19);

                break;
        
        
    	}   

	}
	else
	{
		if(mode==ALC_OFF)
		{

				switch(side)
    				{
        				case(SINGLE_SRC):
        
                			gpibGen_send_command(addr, "SOURCE:POW:ALC OFF", 18);

                			break;
        				case(SIDE1_SRC):
                			gpibGen_send_command(addr, "SOURCE1:POW:ALC OFF", 19);

                
                			break;
        				case(SIDE2_SRC):
                			gpibGen_send_command(addr, "SOURCE2:POW:ALC OFF", 19);

                			break;
        				default:
                
                			gpibGen_send_command(addr, "SOURCE:POW:ALC OFF", 18);

                			break;
        
        
    				} 



		}else
		{
			if(mode == ALC_ON)
			{

					switch(side)
    				{
        				case(SINGLE_SRC):
        
                			gpibGen_send_command(addr, "SOURCE:POW:ALC ON", 17);

                			break;
        				case(SIDE1_SRC):
                			gpibGen_send_command(addr, "SOURCE1:POW:ALC ON", 18);

                
                			break;
        				case(SIDE2_SRC):
                			gpibGen_send_command(addr, "SOURCE2:POW:ALC ON", 18);

                			break;
        				default:
                
                			gpibGen_send_command(addr, "SOURCE:POW:ALC ON", 17);

                			break;
        
        
    				} 


			}
			else
			{
				switch(side)
    			{
        			case(SINGLE_SRC):
        
                		gpibGen_send_command(addr, "SOURCE:POW:ALC AUTO", 19);

                		break;
        			case(SIDE1_SRC):
                		gpibGen_send_command(addr, "SOURCE1:POW:ALC AUTO", 20);

                
                		break;
        			case(SIDE2_SRC):
                		gpibGen_send_command(addr, "SOURCE2:POW:ALC AUTO", 20);

                		break;
        			default:
                
                		gpibGen_send_command(addr, "SOURCE:POW:ALC AUTO", 19);

                		break;
    			} 


			}
		}
	}





return(0);

}
int gpibGen_set_ref_mode(int addr,  int mode)
{

return(0);


}
int gpibGen_get_alc_mode(int addr, int side)
{

	
	char bufferstring[MAX_STRING_LEN];
    int string_sz;

	switch(side)
    {
        case(SINGLE_SRC):
        
                gpibGen_send_command(addr, "SOURCE:POW:ALC?", 15);

                break;
        case(SIDE1_SRC):
                gpibGen_send_command(addr, "SOURCE1:POW:ALC?", 16);

                
                break;
        case(SIDE2_SRC):
                gpibGen_send_command(addr, "SOURCE2:POW:ALC?", 16);

                break;
        default:
                
                gpibGen_send_command(addr, "SOURCE:POW:ALC?", 15);

                break;
         
    } 


	string_sz =  gpibGen_get_response(addr, bufferstring);
        
   	if(string_sz<0)
   	{
        printf("ERROR: Failed to read\n");           
        return(GPIB_ERR_READ);
   
   	}
 
    bufferstring[string_sz] = '\0';
	 
   
	if( strncmp("AUTO", bufferstring, 4) == 0)
	{
		
		return(ALC_AUTO);
	}
	if( strncmp("1", bufferstring, 1) == 0)
	{
		
		return(ALC_ON);
	}
	if( strncmp("0", bufferstring, 1) == 0)
	{
		
		return(ALC_OFF);
	}

  

	return(ALC_AUTO);

}
int gpibGen_get_ref_mode(int addr)
{


	return(REF_EXTERNAL);

}
int gpibGen_get_frequency(int addr, int side, char *freqString)
{
    
    char bufferstring[MAX_STRING_LEN];
    int string_sz;
    
    if(side == SINGLE_SRC)
    {
        gpibGen_send_command(addr, "SOUR:FREQ?", 10);
        
    }else if(side == SIDE1_SRC)
    {
       gpibGen_send_command(addr, "SOUR1:FREQ?", 11); 
        
    }
    else if(side == SIDE2_SRC)
    {
       gpibGen_send_command(addr, "SOUR2:FREQ?", 11); 
          
    }
    else
    {
        printf("Invalid side passed to gpibGen_get_frequency\n");   
    }
    
   string_sz =  gpibGen_get_response(addr, bufferstring);
        
   if(string_sz<0)
   {
        printf("ERROR: Failed to read\n");           
        return(GPIB_ERR_READ);
   
   }
 
    bufferstring[string_sz] = '\0';
    memcpy(freqString, bufferstring, (string_sz-1)*sizeof(char));
    

	//sprintf(freqString, "1010.0");
    return(string_sz-1);

}

int gpibGen_get_level(int addr, int side,   char *levelString)
{
    
     char bufferstring[MAX_STRING_LEN];
    int string_sz;
    
    if(side == SINGLE_SRC)
    {
        gpibGen_send_command(addr, "SOUR:POW?", 9);
        
    }else if(side == SIDE1_SRC)
    {
       gpibGen_send_command(addr, "SOUR1:POW?", 10); 
        
    }
    else if(side == SIDE2_SRC)
    {
       gpibGen_send_command(addr, "SOUR2:POW?", 10); 
          
    }
    else
    {
        printf("Invalid side passed to gpibGen_get_frequency\n");   
    }
    
   string_sz =  gpibGen_get_response(addr, bufferstring);
        
   if(string_sz<0)
   {
        printf("ERROR: Failed to read\n");           
        return(GPIB_ERR_READ);
   
   }
 
    bufferstring[string_sz] = '\0';
    memcpy(levelString, bufferstring, (string_sz-1)*sizeof(char));
    

	//sprintf(freqString, "1010.0");
    return(string_sz-1);
 
}

void gpibGen_Preset(int addr, int side)
{

    switch(side)
    {
        case(SINGLE_SRC):
        
                gpibGen_send_command(addr, "SOURCE:PRESET", 13);

                break;
        case(SIDE1_SRC):
                gpibGen_send_command(addr, "SOURCE1:PRESET", 14);

                
                break;
        case(SIDE2_SRC):
                gpibGen_send_command(addr, "SOURCE2:PRESET", 14);

                break;
        default:
                
                gpibGen_send_command(addr, "*RST", 4);

                break;
        
        
    }   
          
            
    
}

int gpibGen_send_level_string(int addr, int side, const char *levelString, unsigned string_len, unsigned unit)
{

    if (show_details)
    {
          printf("gpibGen_send_level_string %i %i %u %u\n", addr, side, string_len, unit);
	       printf("Freq%s\n", levelString);
    }           

    unsigned i;
    unsigned notallnumbers = 0;
    unsigned characters_to_send;
    char sendstring[MAX_STRING_LEN];
    
    float level;
    
	  
    for(i=0;i<string_len;i++)
    {
        if(!isdigit(levelString[i]))
        {
            if((levelString[i]!= '.')&&(levelString[i]!='-'))
            {
                notallnumbers = 1;
                break; 
            }  
        }
           
    }
    
    if(notallnumbers)
    {
        printf("Invalid level character found\n");
        return(-1);
    
    }
    
    if(string_len>MAX_STRING_LEN-4)
    {
        printf("Too many Level Characters\n");
        return(-1);
           
    }
    
    

    switch(side)
    {
        case(SINGLE_SRC):
            sprintf(sendstring, "SOURCE:POW ");
            characters_to_send = 11;
            break;
        case(SIDE1_SRC):
            sprintf(sendstring, "SOURCE1:POW ");
            characters_to_send = 12;
            break;
        case(SIDE2_SRC):
            sprintf(sendstring, "SOURCE2:POW ");
            characters_to_send = 12;
            break;
            
        default:
            sprintf(sendstring, "SOURCE:POW "); 
            characters_to_send = 11;  
            break;   
    }
    
     switch(unit)
    {
        case(DBM):
            characters_to_send = characters_to_send + string_len;
            strncat(sendstring, levelString, string_len);
  
            
            break;
            
        case(VOLT):
            
     
            characters_to_send = characters_to_send + string_len +1;
            strncat(sendstring, levelString, string_len);
            strncat(sendstring, "V", 1);      
          
            break;
            
         
        default:
            
            
            break;
        
        
    }
    
    
    
    
    if (show_details)
    {
        printf("sendstring= %s\n", sendstring);
    }
   gpibGen_send_command(addr, sendstring, characters_to_send);

    
    return(0);
    
}
int gpibGen_send_freq_string(int addr, int side, const char *freqString, unsigned string_len, unsigned unit)
{
    unsigned i;
    unsigned notallnumbers = 0;
    unsigned characters_to_send;
    char sendstring[MAX_STRING_LEN];
    
    if (show_details)
    {
        printf("gpibGen_send_freq_string %i %i %u %u\n", addr, side, string_len, unit);
	    printf("Freq%s\n", freqString);
    }
    
    for(i=0;i<string_len;i++)
    {
        if(!isdigit(freqString[i]))
        {
            if(freqString[i]!= '.')
            {
                notallnumbers = 1;
                break; 
            }  
        }
           
    }

 /*   
    if(notallnumbers)
    {
        printf("Invalid frequency character found\n");
        return(-1);
    
    }
*/    
    if(string_len>MAX_STRING_LEN-4)
    {
        printf("Too many Frequency Characters\n");
        return(-1);
           
    }
    
    
    switch(side)
    {
        case(SINGLE_SRC):
            sprintf(sendstring, "SOURCE:FREQ ");
            characters_to_send = 12;
            break;
        case(SIDE1_SRC):
            sprintf(sendstring, "SOURCE1:FREQ ");
            characters_to_send = 13;
            break;
        case(SIDE2_SRC):
            sprintf(sendstring, "SOURCE2:FREQ ");
            characters_to_send = 13;
            break;
            
        default:
            sprintf(sendstring, "SOURCE:FREQ "); 
            characters_to_send = 12;  
            break;   
    }
    
    characters_to_send = characters_to_send + string_len;
    strncat(sendstring, freqString, string_len);
    
    switch(unit)
    {
        case(HZ):
            
            strncat(sendstring, " Hz", 3);
            characters_to_send = characters_to_send + 3;
            break;
            
        case(KHZ):
            
            strncat(sendstring, " Khz", 4);
            characters_to_send = characters_to_send + 4;
            break;
            
        case(MHZ):
            
            strncat(sendstring, " Mhz", 4);
            characters_to_send = characters_to_send + 4;
            break;
            
        case(GHZ):
            
            strncat(sendstring, " Ghz", 4);
            characters_to_send = characters_to_send + 4;
            break;
            
        default:
            
            strncat(sendstring, " ", 1);
            characters_to_send = characters_to_send + 1;    
            break;
        
        
    }
    
    if (show_details)
    {
        printf("sendstring= %s\n", sendstring);
    }
    
   gpibGen_send_command(addr, sendstring, characters_to_send);

    return(0);
}

int gpibGen_send_command(int addr, const  char *sendCommand, unsigned commandLength)
{
	int sts = GPIB_STATUS_OK;
    unsigned int GenHandle;
    int timeloop;
    char sendstring[MAX_STRING_LEN];
    
    memcpy(sendstring, sendCommand, commandLength*sizeof(char));
    
    if (show_details)
	 {
        printf("My Command %s\n", sendCommand);
    }
    
    GenHandle = ibdev(0, addr, 0, T1s, 1, 0);  ///get handle
    if(GenHandle < 0)
    {
        printf("ERROR: Failed to create handle.\n");
        return(GPIB_ERR_HNDL);
    }
    ibsic(0);
      
    ibclr(GenHandle); //clear the gen
    if(ThreadIbsta() & ERR)
    {
        printf("ERROR: Failed to clear generator\n");
        ibonl(GenHandle, 0);  
        return(GPIB_ERR_CLEAR);   
    }
    
    ibwrt(GenHandle, sendstring, commandLength);
        
    if(ThreadIbsta() & ERR)
    {
        printf("ERROR: Failed to write\n");
        ibonl(GenHandle, 0);   
  
        return(GPIB_ERR_WRITE);
   
    }

    
    ibonl(GenHandle, 0); 
  
    
    for(timeloop = 0;timeloop<50;timeloop++)
		usleep(1000);
	
	return(sts);
	
}
int gpibGen_get_response(int addr,  char *replyString)
{
	int string_size;
    unsigned int GenHandle; 
    char bufferstring[MAX_STRING_LEN];
    
    
    GenHandle = ibdev(0, addr, 0, T10s, 1, 0);  ///get handle
    if(GenHandle < 0)
    {
        printf("ERROR: Failed to create handle.\n");
        return(GPIB_ERR_HNDL);
    
    }
    ibsic(0);
    ibtmo(GenHandle, 4); 
     
  
    ibrd(GenHandle, bufferstring, MAX_STRING_LEN);//read max string size
    if(ThreadIbsta() & ERR)
    {
        printf("ERROR: Failed to read in gpibGen_get_response\n");
        ibonl(GenHandle, 0);   
        return(GPIB_ERR_READ);
   
    }
    
    string_size = ThreadIbcnt();
    printf("DataRead=%i\n", string_size);
    bufferstring[string_size] = '\0';
    
    memcpy(replyString, bufferstring, string_size*sizeof(char));
   
	//sprintf(replyString, "1234567890");
	//string_size = 10;

   ibonl(GenHandle, 0); 
  
	return(string_size);

	
}

 
/*
addr = gpib address of generator
side = side of dual src generators (0 = single src, 1 = side1, 2 = side2)	
*/
void gpibGen_set_modulation_state(int addr, int side, int onoff)
{

 	printf("gpibGen_set_modulation_state %i %i %i\n", addr, side, onoff);
    
    if(onoff == 1)
    {
        if (side == SINGLE_SRC)
            gpibGen_send_command(addr, "SOURCE:IQ:STAT ON", 17);
        else if(side == SIDE1_SRC)
            gpibGen_send_command(addr, "SOURCE1:IQ:STAT ON", 18);
        else
            gpibGen_send_command(addr, "SOURCE2:IQ:STAT ON", 18);
                    
    }
    else
    {
        if (side == SINGLE_SRC)
            gpibGen_send_command(addr, "SOURCE:IQ:STAT OFF", 18);
        else if(side == SIDE1_SRC)
            gpibGen_send_command(addr, "SOURCE:IQ:STAT OFF", 19);
        else
            gpibGen_send_command(addr, "SOURCE:IQ:STAT OFF", 19);
                    
    }
    
   

	
}
int gpibGen_is_modulation_enabled(int addr, int side)
{
	int mod_state = 1;
    int string_sz;
    char bufferstring[MAX_STRING_LEN];
    
    
    if(side == SINGLE_SRC)
    {
        gpibGen_send_command(addr, "SOURCE:IQ:STAT?", 15);
    }
    else if (side == SIDE1_SRC)
    {
        gpibGen_send_command(addr, "SOURCE1:IQ:STAT?", 16);  
    }
    else if(side == SIDE2_SRC)
    {
        gpibGen_send_command(addr, "SOURCE2:IQ:STAT?", 16);  
    }
    else
        printf("Invalid Generator Side passed to gpibGen_is_modulation_enabled\n");
        
      
   string_sz =  gpibGen_get_response(addr, bufferstring);
        
   if(string_sz<0)
   {
        printf("ERROR: Failed to read\n");           
        return(0);
   
   }
   
   if (strncmp("1", bufferstring, 1) == 0)
   {
        mod_state = 1;
   
   }
   else
   {
       mod_state = 0;
   }
    


	return(mod_state);
	
}

void gpibGen_set_rf_state(int addr, int side, int onoff)
{

    if (show_details)
	 {
        printf("gpibGen_set_rf_state %i %i %i\n", addr, side, onoff);
    }
     
    if(onoff == 1)
    {
        if (side == SINGLE_SRC)
            gpibGen_send_command(addr, "OUTPUT:STAT ON", 14);
        else if(side == SIDE1_SRC)
            gpibGen_send_command(addr, "OUTPUT1:STAT ON", 15);
        else
            gpibGen_send_command(addr, "OUTPUT2:STAT ON", 15);
                    
    }
    else
    {
        if (side == SINGLE_SRC)
            gpibGen_send_command(addr, "OUTPUT:STAT OFF", 15);
        else if(side == SIDE1_SRC)
            gpibGen_send_command(addr, "OUTPUT1:STAT OFF", 16);
        else
            gpibGen_send_command(addr, "OUTPUT2:STAT OFF", 16);
                    
    }
    
   

	
}
int gpibGen_is_rf_enabled(int addr, int side)
{
	int rf_state = 0;
    int string_sz;
    char bufferstring[MAX_STRING_LEN];
    
    
    if(side == SINGLE_SRC)
    {
        gpibGen_send_command(addr, "OUTPUT:STAT?", 12);
    }
    else if (side == SIDE1_SRC)
    {
        gpibGen_send_command(addr, "OUTPUT1:STAT?", 13);  
    }
    else if(side == SIDE2_SRC)
    {
        gpibGen_send_command(addr, "OUTPUT2:STAT?", 13);  
    }
    else
        printf("Invalid Generator Side passed to gpibGen_is_rf_enabled\n");
        
      
   string_sz =  gpibGen_get_response(addr, bufferstring);
        
   if(string_sz<0)
   {
        printf("ERROR: Failed to read\n");           
        return(0);
   
   }
   
   if (strncmp("1", bufferstring, 1) == 0)
   {
        rf_state = 1;
   
   }
   else
   {
       rf_state = 0;
   }
    

	return(rf_state);

}


void init_meter(int addr)
{
    short listen =1;
    char buf[255];
     
    ibln(0, 22, NO_SAD, &listen);
    
    int id = ibdev(0, addr, 0, T3s, 1, 0);  //get handle
    
    ibeos(id,0x140a); 
    
    
   //  sprintf(buf, "*RST;*CLS");
   //  ibeos(id,0x0000); 
  //  ibwrt(id, buf, 9);
    
    
    sprintf(buf, "*IDN?");
    ibwrt(id, buf, 5);

    int value;
    ibask(id, IbaPAD, &value);
    printf("%i\n", value);
    
    ibrd(id,buf, 255);
    
    printf("Meter String = %s\n", buf);
   
}
double  string_to_double( const char *string_val)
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

double measure_v_with_meter(int addr, unsigned avgs)
{

    short listen =1;
    char buf[255];
     
  //   ibsic(0);
     
  //  ibln(0, 22, NO_SAD, &listen);
    
    int id = ibdev(0, addr, 0, T3s, 1, 0);  
    ibclr(id); 
  //  ibeos(id,0x140a); 
    
  //  sprintf(buf, "*IDN?");
  //  ibwrt(id, buf, 5);

    int value;
 //   ibask(id, IbaPAD, &value);

    
 //   ibrd(id,buf, 255);
 
    
   //  sprintf(buf, "*RST;*CLS");
     // sprintf(buf, "*RST;*CLS");
   // ibeos(id,0x0000); 
   //   ibwrt(id, buf, 9);
  //  ibask(id, IbaPAD, &value);
   double voltage = 0;
  unsigned i;
  for(i=0;i<avgs;i++)
  {
  
    sprintf(buf, "MEASure:VOLTage:DC?");
    ibwrt(id, buf, 19);
    
    ibrd(id,buf, 255);
 
 
     voltage += string_to_double(buf);
    
  }
    voltage/=(double)avgs;
   // ibask(id, IbaPAD, &value);
   ibonl(id, 0);

    return(voltage);
}


void initurv5(int addr)
{

    short listen =1;
    char buf[255];
     
    ibln(0, 22, NO_SAD, &listen);
    
    int id = ibdev(0, addr, 0, T3s, 1, 0);  //get handle
      ibclr(id); 
    ibeos(id,0x140a); 
    
    
   //  sprintf(buf, "*RST;*CLS");
   //  ibeos(id,0x0000); 
  //  ibwrt(id, buf, 9);
    
    
     sprintf(buf, "ZV");
    ibwrt(id, buf, 2);
     
 
    int value;
    ibask(id, IbaPAD, &value);
    printf("%i\n", value);
    
    ibrd(id,buf, 255);
    
    printf("Meter String1 = %s\n", buf);
    ibask(id, IbaPAD, &value);
    
    ibclr(id);
    
    
    ibeos(id,0x140a); 
    
    ibtmo(id, T3s);
    
    
    sprintf(buf, "PA,F4,N1,U1");
    ibwrt(id, buf, 11);

     ibask(id, IbaPAD, &value);
   

    sprintf(buf, "O1");
    ibwrt(id, buf, 2);
    
  ibask(id, IbaPAD, &value);
   
    sprintf(buf, "KF0,F4,X1");
    ibwrt(id, buf, 9);
    
     ibask(id, IbaPAD, &value);
  
     ibrd(id,buf, 255);
     
    printf("Meter String = %s\n", buf);
   ibask(id, IbaPAD, &value);
      ibonl(id, 0);

}

double measure_dbm_with_urv5(int addr, unsigned avgs)
{

 short listen =1;
    char buf[255]; 
     
 
    
    int id = ibdev(0, addr, 0, T3s, 1, 0);  
   // ibclr(id); 
 

    int value;
 
   double voltage = 0;
  unsigned i;
  for(i=0;i<avgs;i++)
  {
  
     sprintf(buf, "KF0,F4,X1");
     ibwrt(id, buf, 9);
    
    
      TIME.Wait(50ms);
    memset(  buf,0, 255);
    ibrd(id,buf, 11);
 
 
     voltage += string_to_double(buf);
    
  }
    voltage/=(double)avgs;
 
   ibonl(id, 0);

    return(voltage);




}

void    gpibGen_set_level_freq ( int addr, int side ,  double freqdouble,  double leveldouble, unsigned unit, int onoff )
{
            std::string junk_string1    = std::string(CONV.FloatToString(FloatS(leveldouble)));
            std::string junk_string2    = std::string(CONV.FloatToString(FloatS(freqdouble)));
        //  StringS     junk_string1    = (CONV.FloatToString(FloatS(leveldouble)));
        //  StringS     junk_string2    = (CONV.FloatToString(FloatS(freqdouble)));

            gpibGen_send_level_string   ( addr, side , junk_string1.c_str() , junk_string1.size(), unit);
            gpibGen_send_freq_string    ( addr, side , junk_string2.c_str() , junk_string2.size(), unit);
            gpibGen_set_rf_state        ( addr, side , onoff );

            if (true)
            {
                if      ( onoff == 0 )                
                {
                 // printf("CableCal First Source Freq: %8.2f[MHz]  PwrLvl%7.3f[dBm]  Measure PwrMeter = %7.3f[dBm]\n", (i_count), double(freq/1.0MHz), double(power_lvl), double(Output_PwrMTR));
                }
                else if ( onoff == 1 )  
                {
                    
                }
            }
}
