///////////////////////////////////////////////////////////////////
//Name:          TekMdo.cpp
//Purpose:       Simple Library For Communicating with the Tektronix MDO4000
//Author:        James Kondel
//Copyright:     (c) LTXC 2012
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Nov 21, 2012    Created
///////////////////////////////////////////////////////////////////

#include <vector>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <sstream>
#include "TekMdo.h"

TekMdo4000::TekMdo4000()
{




}
TekMdo4000::~TekMdo4000()
{




}


StringS TekMdo4000::Idn()
{
    Talk("*WAI\n");
    Talk("*IDN?\n");
    std::string ret;
    TIME.Wait(10ms);
    GetData(ret);
    return(ret.c_str());


}

void TekMdo4000::Reset()
{
    std::string comp = "1";
    Talk("*RST\n");
//    Talk("*OPC\n");
//    Talk("*OPC?\n");
// 
//    std::string ret;
     TIME.Wait(500ms);
//    GetData(ret);
//    std::cout<<ret<<std::endl;
//    
//    while(!ret.compare(comp ))
//    {
//        GetData(ret);
//        TIME.Wait(1ms);
//        std::cout<<ret<<std::endl;
//    }
    
   


}

IntS TekMdo4000::ReadDisplayData(const TEK_SCOPE_CHANNEL &chan, FloatS1D &data)
{

    IntS returnValue = 0;
    std::string ret;
    
    Talk(":TRIGGER:STATE?\n");        
    GetData(ret);
    
    if(!ret.compare(0, 7, (std::string)"TRIGGER" ))
    {
        printf("triggered!\n");
        returnValue = TEK_TRIGGERED;
    }else
    {
        printf("waiting for trigger!\n");
        returnValue = TEK_NOT_TRIGGERED;
    }
  
  //  JAMES_DEBUG std::cout<<ret<<std::endl;
  // std::cout<<ret<<std::endl;
    
    switch(chan)
    {
        case(CH1):
            Talk(":DATa:SOUrce CH1\n"); 
            break;
        case(CH2):
            Talk(":DATa:SOUrce CH2\n");
            break; 
        case(CH3):
            Talk(":DATa:SOUrce CH3\n"); 
            break;
        case(CH4):
            Talk(":DATa:SOUrce CH4\n");
            break;
        default:
            Talk(":DATa:SOUrce CH1\n");  
            break;
    }
    Talk(":HDR OFF\n"); 
  //Talk(":HORizontal:SCALe 2.000000e-3\n" );   
  //Talk(":HORizontal:SCALe 40.000000e-9\n" );   
    TIME.Wait(10ms);
   
    Talk(":DATa:START 1\n"); 
    Talk(":DATa:STOP 10000\n");
    Talk(":WFMOutpre:ENCdg ASCII\n");  
    Talk(":WFMOutpre?\n");  
    GetData(ret);
    if(ret.size()<19)
    {
        fprintf(stderr, "TekMdo4000:: Error channel %u is OFF!\n", 1+((unsigned)chan));
        return(-1);
    }
   //Get the yscale
 // Talk(":WFMOutpre:YMult?\n" );   
   Talk(":WFMInpre:YMult?\n" );   
    TIME.Wait(10ms);
   GetData(ret);
   double yscale = string_to_double(ret.c_str());
    // printf("YScale   = %f\n",    yscale);
    // printf("YScale : %s\n", ret.c_str() );
   
   //Get the offset
   Talk(":WFMOutpre:YZEro?\n" );
    TIME.Wait(10ms);
   GetData(ret);
   double yzero = string_to_double(ret.c_str());
    // printf("YZero    = %f\n",    yzero);

    Talk(":HORizontal:DIGital:SAMPLERate:MAin?\n" );   
    TIME.Wait(10ms);
    GetData(ret);
    double samplerate = string_to_double(ret.c_str());
     printf("SampleR   = %f\n",    samplerate);
     printf("SampleR : %s\n", ret.c_str() );
   
    //Get the data
    Talk(":CURVE?\n");
    TIME.Wait(10ms);
    GetData(ret);
 
    //Convert to float
    std::vector<std::string> datasplit = split_csv_string(ret );
    unsigned nelements = datasplit.size();
   // JAMES_DEBUG printf("Elements = %u\n", nelements);
   //printf("Elements = %u\n", nelements);
    
    data.Resize(nelements);
    for(unsigned i=0;i<nelements;i++)
    {
     // JAMES_DEBUG printf("Element %u = %s\n", i, datasplit[i].c_str());
     // printf("Element %u = %s\n", i, datasplit[i].c_str());
        data[i] = yzero + (((double)string_to_long_int(datasplit[i].c_str()))*yscale);
     // printf("Value %u = %f\n", i, data[i]);
     // printf("YZero    = %f\n",    yzero);
     // printf("YScale   = %f\n",    yscale);
    }
    
    return(returnValue);

}

IntS TekMdo4000::ReadDisplayData_F(const TEK_SCOPE_CHANNEL &chan, FloatS frequency, FloatS level, FloatS1D &data)
{

    IntS returnValue = 0;
    std::string ret;
    
    Talk(":TRIGGER:STATE?\n");        
    GetData(ret);
    
    if(!ret.compare(0, 7, (std::string)"TRIGGER" ))
    {
        printf("triggered!\n");
        returnValue = TEK_TRIGGERED;
    }else
    {
        printf("waiting for trigger!\n");
        returnValue = TEK_NOT_TRIGGERED;
    }
  
  //  JAMES_DEBUG std::cout<<ret<<std::endl;
  // std::cout<<ret<<std::endl;
    
    switch(chan)
    {
        case(CH1):
            Talk(":DATa:SOUrce CH1\n"); 
            break;
        case(CH2):
            Talk(":DATa:SOUrce CH2\n");
            break; 
        case(CH3):
            Talk(":DATa:SOUrce CH3\n"); 
            break;
        case(CH4):
            Talk(":DATa:SOUrce CH4\n");
            break;
        default:
            Talk(":DATa:SOUrce CH1\n");  
            break;
    }
    Talk(":HDR OFF\n"); //  frequency
    double time_scale;
    double voltage_scale;
    time_scale = 1.0/frequency;
    std::string junk_string     = std::string (CONV.FloatToString(FloatS(time_scale)));
    Talk(":HORizontal:SCALe "+junk_string+"\n" );   
    TIME.Wait(10ms);

    voltage_scale = level/3.0;
    junk_string                 = std::string (CONV.FloatToString(FloatS(voltage_scale)));
    printf("Voltage Program MDO: %s\n", junk_string.c_str() );
//    switch(chan)
//    {
//        case(CH1):
//            Talk(":CH1:SCALe "+junk_string+"\n"); 
//            break;
//        case(CH2):
//            Talk(":CH2:SCALe "+junk_string+"\n"); 
//            break; 
//        case(CH3):
//            Talk(":CH3:SCALe "+junk_string+"\n"); 
//            break;
//        case(CH4):
//            Talk(":CH4:SCALe "+junk_string+"\n"); 
//            break;
//        default:
//            Talk(":CH1:SCALe "+junk_string+"\n"); 
//            break;
//    }
    TIME.Wait(100ms);
   
   
    Talk(":DATa:START 1\n"); 
    Talk(":DATa:STOP 10000\n");
    Talk(":WFMOutpre:ENCdg ASCII\n");  
    Talk(":WFMOutpre?\n");  
    GetData(ret);
    if(ret.size()<19)
    {
        fprintf(stderr, "TekMdo4000:: Error channel %u is OFF!\n", 1+((unsigned)chan));
        return(-1);
    }
   //Get the yscale
 // Talk(":WFMOutpre:YMult?\n" );   
   Talk(":WFMOutpre:YMult?\n" );   
    TIME.Wait(10ms);
   GetData(ret);
   double yscale = string_to_double(ret.c_str());
    // printf("YScale   = %f\n",    yscale);
     printf("Ylevel : %f\n", double(level));
     printf("YScale : %s\n", ret.c_str() );

   Talk(":WFMOutpre:YUNit?\n" );   
    TIME.Wait(10ms);
   GetData(ret);
     printf("YUnit : %s\n", ret.c_str() );

   
   //Get the offset
   Talk(":WFMOutpre:YZEro?\n" );
    TIME.Wait(10ms);
   GetData(ret);
   double yzero = string_to_double(ret.c_str());
    // printf("YZero    = %f\n",    yzero);

    Talk(":HORizontal:DIGital:SAMPLERate:MAin?\n" );   
    TIME.Wait(10ms);
    GetData(ret);
    double samplerate = string_to_double(ret.c_str());
     printf("SampleR   = %f\n",    samplerate);
     printf("SampleR : %s\n", ret.c_str() );
     TIME.Wait(100ms);
  
    //Get the data
    Talk(":CURVE?\n");
    TIME.Wait(10ms);
    GetData(ret);
 
    //Convert to float
    std::vector<std::string> datasplit = split_csv_string(ret );
    unsigned nelements = datasplit.size();
   // JAMES_DEBUG printf("Elements = %u\n", nelements);
   //printf("Elements = %u\n", nelements);
    
    data.Resize(nelements);
    for(unsigned i=0;i<nelements;i++)
    {
     // JAMES_DEBUG printf("Element %u = %s\n", i, datasplit[i].c_str());
     // printf("Element %u = %s\n", i, datasplit[i].c_str());
        data[i] = yzero + (((double)string_to_long_int(datasplit[i].c_str()))*yscale);
     // printf("Value %u = %f\n", i, data[i]);
     // printf("YZero    = %f\n",    yzero);
     // printf("YScale   = %f\n",    yscale);
    }
    
    return(returnValue);

}


IntS TekMdo4000::ReadDisplayData2(const TEK_SCOPE_CHANNEL &chan, FloatS1D &data)
{

    IntS returnValue = 0;
    std::string ret;
    
    Talk(":TRIGGER:STATE?\n");        
    GetData(ret);
    
    if(!ret.compare(0, 7, (std::string)"TRIGGER" ))
    {
        printf("triggered!\n");
        returnValue = TEK_TRIGGERED;
    }else
    {
        printf("waiting for trigger!\n");
        returnValue = TEK_NOT_TRIGGERED;
    }
  
  //  JAMES_DEBUG std::cout<<ret<<std::endl;
  // std::cout<<ret<<std::endl;
    
    switch(chan)
    {
        case(CH1):
            Talk(":DATa:SOUrce CH1\n"); 
            break;
        case(CH2):
            Talk(":DATa:SOUrce CH2\n");
            break; 
        case(CH3):
            Talk(":DATa:SOUrce CH3\n"); 
            break;
        case(CH4):
            Talk(":DATa:SOUrce CH4\n");
            break;
        default:
            Talk(":DATa:SOUrce CH1\n");  
            break;
    }
    Talk(":HDR OFF\n"); 
   
    Talk(":DATa:START 1\n"); 
    Talk(":DATa:STOP 1000000\n");
    Talk(":WFMOutpre:ENCdg ASCII\n");  
    Talk(":WFMOutpre?\n");  
    GetData(ret);
    if(ret.size()<19)
    {
        fprintf(stderr, "TekMdo4000:: Error channel %u is OFF!\n", 1+((unsigned)chan));
        return(-1);
    }
   //Get the yscale
 // Talk(":WFMOutpre:YMult?\n" );   
   Talk(":WFMInpre:YMult?\n" );   
//    TIME.Wait(10ms);
   GetData(ret);
   double yscale = string_to_double(ret.c_str());
    // printf("YScale   = %f\n",    yscale);
       printf("YScale : %s\n", ret.c_str() );

   Talk(":HORizontal:DIGital:SAMPLERate:MAin?\n" );   
   TIME.Wait(10ms);
   GetData(ret);
   double samplerate = string_to_double(ret.c_str());
     printf("YScale   = %f\n",    samplerate);
     printf("YScale : %s\n", ret.c_str() );
   
   //Get the offset
   Talk(":WFMOutpre:YZEro?\n" );
//    TIME.Wait(10ms);
   GetData(ret);
   double yzero = string_to_double(ret.c_str());
    // printf("YZero    = %f\n",    yzero);
   
    //Get the data
    Talk(":CURVE?\n");
    TIME.Wait(2s);
    GetData(ret);
 
    //Convert to float
    std::vector<std::string> datasplit = split_csv_string(ret );
    unsigned nelements = datasplit.size();
   // JAMES_DEBUG printf("Elements = %u\n", nelements);
   //printf("Elements = %u\n", nelements);
    
    data.Resize(nelements);
    for(unsigned i=0;i<nelements;i++)
    {
     // JAMES_DEBUG printf("Element %u = %s\n", i, datasplit[i].c_str());
     // printf("Element %u = %s\n", i, datasplit[i].c_str());
        data[i] = yzero + (((double)string_to_long_int(datasplit[i].c_str()))*yscale);
     // printf("Value %u = %f\n", i, data[i]);
     // printf("YZero    = %f\n",    yzero);
     // printf("YScale   = %f\n",    yscale);
    }
    
    return(returnValue);

}
int TekMdo4000::GetData(std::string &returnString)
{
    returnString.clear();
    std::string ret;
    Listen(ret);
    returnString+=ret;
    //std::cout<<ret<<std::endl;
    unsigned count = 0;
    while((ret[ret.size()-1] != '\r')&&count<100)
    {
    
        Listen(ret);
        returnString+=ret;
    
    count++;
    }
    
      
    return(0);


}
    
std::vector<std::string> TekMdo4000::split_csv_string(const std::string &st )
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
std::string TekMdo4000::unsigned_to_string(const unsigned &value)
{
    std::stringstream thestr(std::stringstream::in | std::stringstream::out);
    thestr << value;
    return(thestr.str());
}
long int TekMdo4000::string_to_long_int(const char *string_val)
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
double TekMdo4000::string_to_double( const char *string_val)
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
