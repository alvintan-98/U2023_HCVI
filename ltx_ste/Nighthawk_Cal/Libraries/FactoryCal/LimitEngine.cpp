#include "LimitEngine.h"
#include <string>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <vector>
#include <iostream>     
#include <fstream> 
#include <stdio.h>
#include <string.h>
#include <math.h>


LimitFileParser::LimitFileParser()
{

    m_filename = "";
    m_tokenStore.clear();

}
LimitFileParser::~LimitFileParser()
{


}
LimitFileParser::LimitFileParser(std::string filename)
{
    m_filename = filename;



}
int LimitFileParser::Parse()
{
    if(m_filename == "")
    {
        fprintf(stderr, "LimitFileParser::Parse() -> Error: File path has not been specified\n");
        return(-1);
    }
    m_tokenStore.clear();
    
    std::ifstream textFile(m_filename.c_str(), std::ifstream::in);
    std::stringstream data_stream(std::stringstream::out |std::stringstream::in);
    data_stream << textFile.rdbuf();
    std::string linestring;
    int line_count = 0;
    int validLineCount = 0;
    
    while(getline(data_stream, linestring))       
    {
        line_count++;
        std::vector<std::string> tokenz;
        
        if(!data_stream.good())
            break;
       
       // printf("%s \n", linestring.c_str());
        tokenz = split_string(linestring );
        
        unsigned num_tokens = tokenz.size();
        
        if(num_tokens>1)
        {
             validLineCount++;
            //Note, the first token may have extra whitespace, so strip it out
            std::remove(tokenz[0].begin(), tokenz[0].end(), ' ');
           // printf(" Num Tokens  %u    Token  = %s   %s    %s\n",num_tokens, tokenz[0].c_str(), tokenz[1].c_str(), tokenz[2].c_str());
            std::vector<double> doubleTokens;
            for(int i = 0;i<num_tokens;i++)
                doubleTokens.push_back(string_to_double(tokenz[i].c_str()));
           m_tokenStore.push_back(doubleTokens); 
        }
        linestring = "";
    }  
    textFile.close();
    
    
    
    return(validLineCount);
}
std::vector<std::string> LimitFileParser::split_string(const std::string &st )
{ 
    std::vector<std::string> tokens;
    size_t comment_found = 0;
    size_t delimiter_found = 0;
    unsigned long string_stop =st.size()-1; //This marks the last element of the string that we can use
    unsigned long string_start =0;
    
    comment_found = st.find("//");  //Find a comment on the line
    if(comment_found == std::string::npos)    //We didnt find a comment
    {
       // printf("            No Comment on line\n");
        string_stop = st.size(); 
    }
    else
    {
       
        string_stop = comment_found;
        //  printf("        Comment found at: %u\n", string_stop);
    }
    
    if(string_start == string_stop) //All comment line, just return nothing
    {
        //printf("        All Comment, returning\n");
        return(tokens);  
    }
    const char* delims = " \t\n";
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
    
    
    if(0)
    {
        //Debug print this stuff off
        num_tokens = tokens.size();
        for(int i = 0;i<num_tokens;i++)
        {
      
       // printf("           new token = %s\n", tokens[i].c_str());
        
        }
    }
    return(tokens);
}
double LimitFileParser::string_to_double( const char *string_val)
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

std::vector<double> LimitFileParser::GetTokensAtIndex(const int &idx)
{
    std::vector<double> temp;
    if(idx>m_tokenStore.size()-1)
        return(temp);
       
    return(m_tokenStore[idx]);
}
//////////////////////////////////////////
////////////////////////////////////////////
 

SourcePathLimits::SourcePathLimits()
{
}
SourcePathLimits::~SourcePathLimits()
{

   
    ClearLimits();


}
void SourcePathLimits::ClearLimits()
{
     m_FreqToAttenToLimitMap.clear(); 
 
}

int SourcePathLimits::LoadLimits(std::string filename)
{
    SetFilename(filename);
    return(LoadLimits());
}
int SourcePathLimits::LoadLimits()
{

    
    int retval = LimitFileParser::Parse();
    if(retval<0)
        return(retval);

    int numLists = LimitFileParser::GetNumTokenLists();
    ClearLimits();
    for(int i = 0;i<numLists;i++)
    {
    
        LimitPair limitz;
        std::vector<double> tlist = LimitFileParser::GetTokensAtIndex(i);
    
        //Should be 62 attenuator settings and 1 freq. 
        if(tlist.size()<125)  //not a valid pair
            continue;
            
         double frequency = tlist[0]; //First token should always be the frequency    
         printf("\n%f ", frequency);
         
         std::map<double, LimitPair> tempMap;
         
         double atten = 0;
         for(int j = 1;j<tlist.size();j+=2)
         {
            LimitPair templim;
            templim.low = tlist[j];
            templim.high = tlist[j+1];
            tempMap[atten] = templim;
            
            printf("    %f %f %f          ", atten, templim.low, templim.high); 
         
            atten+=1.0;
         
         }
         m_FreqToAttenToLimitMap[frequency] = tempMap;
       
     }
return(0);
}
LimitPair SourcePathLimits::GetLimits(const double &dblFreqValue, const double &dblAttenValue)
{
     LimitPair limitz;
     limitz.high = 0.0;
     limitz.low = 0.0;
     if( m_FreqToAttenToLimitMap.empty())
     {
        fprintf(stderr, "ERROR: Limit Table is empty\n");
        return(limitz);
     }

    std::map<double, LimitPair> tempMap;
    std::map<double, std::map<double, LimitPair> >::iterator after =  m_FreqToAttenToLimitMap.lower_bound(dblFreqValue);

    if(after ==  m_FreqToAttenToLimitMap.end())  
    {

        std::map<double, std::map<double, LimitPair> >::reverse_iterator last =  m_FreqToAttenToLimitMap.rbegin();
        tempMap = (*last).second ;

    } else {
       
        if((after ==  m_FreqToAttenToLimitMap.begin())||((*after).first == dblFreqValue))
        {
            tempMap = (*after).second;

        } else {	//pick the closest freq

            double freqAfter = (*after).first;
            after--;
            double freqBefore = (*after).first;
            
            if(fabs(freqAfter-dblFreqValue) < fabs(freqBefore - dblFreqValue))
                after++;

            tempMap = (*after).second;
            
        }
    }

    if(tempMap.count(dblAttenValue))
    {
    
        return(tempMap[dblAttenValue]);
    
    }
    fprintf(stderr, "Error:: No limit for attenuator value %f\n", dblAttenValue);
    LimitPair iveGotNothing;
    iveGotNothing.low = 0.0;
    iveGotNothing.high = 0.0;
    return(iveGotNothing);

}



///////////
//////////
ReceiverPathLimits::ReceiverPathLimits()
{
   ClearLimitMap();
}
ReceiverPathLimits::~ReceiverPathLimits()
{
  ClearLimitMap();
}
 
///////////
//////////
ReceiverIfDsaLimits::ReceiverIfDsaLimits()
{
   ClearLimitMap();
}
ReceiverIfDsaLimits::~ReceiverIfDsaLimits()
{
  ClearLimitMap();
}
 

/////////////////////
/////////////////////
GenericLimits::GenericLimits()
{
    m_dblToLimitMap.clear();


}
GenericLimits::~GenericLimits()
{
   m_dblToLimitMap.clear();



}
int GenericLimits::LoadLimits(std::string filename)
{
    SetFilename(filename);
    return(LoadLimits());
}
int GenericLimits::LoadLimits()
{   
    int retval = LimitFileParser::Parse();
    if(retval<0)
        return(retval);

    int numLists = LimitFileParser::GetNumTokenLists();
    
    for(int i = 0;i<numLists;i++)
    {
    
        LimitPair limitz;
        std::vector<double> tlist = LimitFileParser::GetTokensAtIndex(i);
    
        if(tlist.size()<3)  //not a valid pair
            continue;
        
        limitz.high = tlist[2];
        limitz.low = tlist[1];
        m_dblToLimitMap[tlist[0]] = limitz;
        
       // printf("DblVal = %f   Hi = %f Lo = %f\n", tlist[0], limitz.high, limitz.low);
    
    }
  
    return(0);
}
LimitPair GenericLimits::GetLimits(const double &dblKeyValue)
{
     LimitPair limitz;
     limitz.high = 0.0;
     limitz.low = 0.0;
     if(m_dblToLimitMap.empty())
     {
        fprintf(stderr, "ERROR: Limit Table is empty\n");
        return(limitz);
     }


    std::map<double, LimitPair >::iterator after = m_dblToLimitMap.lower_bound(dblKeyValue);

    if(after == m_dblToLimitMap.end())  
    {

        std::map<double, LimitPair >::reverse_iterator last = m_dblToLimitMap.rbegin();
        return( (*last).second );

    } else {
       
        if((after == m_dblToLimitMap.begin())||((*after).first == dblKeyValue))
        {
            return((*after).second);

        } else {	//pick the closest freq

            double freqAfter = (*after).first;
            after--;
            double freqBefore = (*after).first;
            
            if(fabs(freqAfter-dblKeyValue) < fabs(freqBefore - dblKeyValue))
                after++;

            return((*after).second);
            
        }
    }


}

void GenericLimits::ClearLimitMap()
{
    m_dblToLimitMap.clear();
   
}

 
