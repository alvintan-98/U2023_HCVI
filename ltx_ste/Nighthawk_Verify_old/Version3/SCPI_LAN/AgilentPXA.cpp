///////////////////////////////////////////////////////////////////
//Name:          AgilentPXA.cpp
//Purpose:       Simple Library For Communicating with the Agilent PXA spectrum analyzer
//Author:        James Kondel
//Copyright:     (c) LTXC 2013
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Jan 28, 2013    Created
///////////////////////////////////////////////////////////////////

#include "AgilentPXA.h"
#include <vector>
#include <string>
#include <sstream>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

AgilentPxa::AgilentPxa()
{




}
AgilentPxa::~AgilentPxa()
{




}
 

StringS AgilentPxa::Idn()
{
 Talk("*WAI\n");
    Talk("*IDN?\n");
    std::string ret;
    TIME.Wait(10ms);
    Listen(ret);
    return(ret.c_str());


}

void AgilentPxa::Reset()
{
    std::string comp = "1";
    Talk("*RST\n");
 
     TIME.Wait(500ms);
 
    
   


}
FloatS AgilentPxa::MeasurePowerT(FloatS freq, FloatS span, FloatS rbw, FloatS refLevel, IntS extra_wait)
{

 
    Talk	((std::string) (":SENS:FREQ:CENT "+CONV.FloatToString(freq) + "Hz" ));    
    Talk	((std::string) (":SENS:FREQ:SPAN "+CONV.FloatToString(span) ) );    
    Talk	((std::string) (":SENS:BAND:RES:AUTO OFF") );   
	 Talk	( (std::string)(":SENS:BAND:RES " +CONV.FloatToString(rbw) + "Hz" ) );
	  
    //Do A sweep
    Talk	(":INIT:CONT 1"   );     
    Talk	(":INIT"   );     
    Talk	("*WAI"   );   
    Talk   ((std::string)(":DISP:WIND:TRAC:Y:RLEV " +CONV.FloatToString(refLevel)+"dBm"));
    Talk   (":UNIT:POW DBM");
    Talk   (":CALC:MARK1:STAT OFF");
    Talk   (":CALC:MARK1:STAT ON");
//  Talk   (":CALC:MARK:MAX ");
    
    TIME.Wait(500ms);
    if (extra_wait == 0)
    {
        TIME.Wait(1000ms);
    }
    
    Talk(":CALC:MARK1:Y?");
    std::string retString;
    Listen(retString);
	  //std::cout<<retString<<std::endl;

    return(string_to_double( retString.c_str()));

}
FloatS AgilentPxa::MeasurePower(FloatS freq, FloatS span, FloatS rbw, FloatS refLevel)
{

 
    Talk	((std::string) (":SENS:FREQ:CENT "+CONV.FloatToString(freq) + "Hz" ));    
    Talk	((std::string) (":SENS:FREQ:SPAN "+CONV.FloatToString(span) ) );    
    Talk	((std::string) (":SENS:BAND:RES:AUTO OFF") );   
	 Talk	( (std::string)(":SENS:BAND:RES " +CONV.FloatToString(rbw) + "Hz" ) );
	  
    //Do A sweep
    Talk	(":INIT:CONT 1"   );     
    Talk	(":INIT"   );     
    Talk	("*WAI"   );   
    Talk   ((std::string)(":DISP:WIND:TRAC:Y:RLEV " +CONV.FloatToString(refLevel)+"dBm"));
    Talk   (":UNIT:POW DBM");
    Talk   (":CALC:MARK1:STAT OFF");
    Talk   (":CALC:MARK1:STAT ON");
//  Talk   (":CALC:MARK:MAX ");
    
    TIME.Wait(500ms);
    
    Talk(":CALC:MARK1:Y?");
    std::string retString;
    Listen(retString);
	  //std::cout<<retString<<std::endl;

    return(string_to_double( retString.c_str()));

}
FloatS AgilentPxa::MeasurePower(FloatS freq, FloatS span, FloatS rbw)
{
 
   return(MeasurePower( freq,  span,   rbw, 20.0));
 
}

 
    
std::vector<std::string> AgilentPxa::split_csv_string(const std::string &st )
{ 
    std::vector<std::string> tokens;
    size_t comment_found = 0;
    size_t delimiter_found = 0;
    unsigned long string_stop =st.size()-1; //This marks the last element of the string that we can use
    unsigned long string_start =0;
    
   
    string_stop = st.size(); 
    const char* delims = ",\n";
    std::string no_comment_string = st.substr(string_start, string_stop-string_start);
    no_comment_string+="\n";
   // printf("%s\n", no_comment_string.c_str());
    delimiter_found = no_comment_string.find_first_of(delims );    
    while(delimiter_found != std::string::npos)
    {
       // printf("        start %i   stop %i   delim loc %i\n", string_start, string_stop, delimiter_found);
        tokens.push_back(no_comment_string.substr(string_start, delimiter_found-string_start));
        
       // printf("            token = %s\n", tokens[tokens.size()-1].c_str());
        
        string_start =  delimiter_found  +1;
        delimiter_found = no_comment_string.find_first_of(delims, string_start); // string_stop-string_start+1);
    
    }
    
    
    //Remove whitespace from the tokens vector
    //Any token that is entirely whitespace gets removed
    //Whitespace from individual tokens remain. 
    unsigned num_tokens = tokens.size();
    for(int i = 0;i<num_tokens;i++)
    {
        delimiter_found = tokens[i].find_first_not_of("\t\n\v\f\r " );    
        if(delimiter_found == std::string::npos)
        {
            tokens.erase (tokens.begin()+i);
            i--;
            num_tokens = tokens.size();
        }  
    }
    
   
    return(tokens);
}
std::string AgilentPxa::unsigned_to_string(const unsigned &value)
{
    std::stringstream thestr(std::stringstream::in | std::stringstream::out);
    thestr << value;
    return(thestr.str());
}
long int AgilentPxa::string_to_long_int(const char *string_val)
{

    unsigned text_length;
    const  char *entry_string;
    char *entry_string_loc=NULL;	//going to create a copy so I can modify it

    char *end_of_number=NULL;
    long int int_value=0;

    text_length = strlen(string_val);
    //JAMES_PRINT_STUFF printf("The length is %u\n", text_length);
    entry_string_loc = (char*)malloc(text_length + 1);//1 more for term
    if(entry_string_loc == NULL)
    {
        printf("Error allocating freq_string_loc\n");
        return(0);
    }
    memcpy(entry_string_loc, string_val, text_length*sizeof(char));
    entry_string_loc[text_length] = '\0';

    int_value=strtol(entry_string_loc, &end_of_number, 10); //base 10 entries only
    //JAMES_PRINT_STUFF printf("Entry is %li\n", int_value);



    free(entry_string_loc);
    return(int_value);

}
double AgilentPxa::string_to_double( const char *string_val)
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
        //	JAMES_PRINT_STUFF printf("Unit Found = %c \n", *split_token);
        unitz=*split_token;

        switch(unitz) {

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
