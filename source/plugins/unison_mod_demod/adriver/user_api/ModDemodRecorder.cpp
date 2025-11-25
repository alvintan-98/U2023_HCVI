///////////////////////////////////////////////////////////////////
// Name:          ModDemodRecorder.cpp
// Purpose:       Calibration Frequency Recorder for ModDemodLib
// Author:        James Kondel
// Copyright:     (c) LTXC 2014
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0          Nov 11, 2014    Created
//
///////////////////////////////////////////////////////////////////

#include "UTL_ModDemodRecorder.h"
#include <iostream>
#include <stdio.h>
#include <string.h>

#include <stdlib.h>

#include <iomanip>

#include <fstream>
#include <sstream>


namespace UTL {
    namespace APPS {

CalPoint::CalPoint() {}
CalPoint::~CalPoint() {}
void CalPoint::Print()
{
    std::string inital  = asctime(localtime(&m_initialTimeStamp));
    std::string expires = asctime(localtime(&m_expiresTimeStamp));

    inital.resize(inital.size() - 1);
    expires.resize(expires.size() - 1);

    printf("Center Freq: %5.10f      Pin: %s  First Used: %s      Expires:    %s\n", m_rfFrequency, m_rfPinName.c_str(),
           inital.c_str(), expires.c_str());
}
int CalPoint::Write(std::string &stringToWrite)
{

    std::stringstream thestr(std::stringstream::in | std::stringstream::out);
    thestr << std::setprecision(19) << m_rfFrequency << "  " << m_rfPinName << "   " << m_initialTimeStamp << "    "
           << m_expiresTimeStamp << "    " << std::endl;
    stringToWrite = thestr.str();

    return (0);
}
int CalPoint::Read(std::string &stringToRead)
{

    std::vector<std::string> tokenz;
    tokenz = splitString(stringToRead);

    // printf("%s \n", stringToRead.c_str());

    tokenz              = splitString(stringToRead);
    unsigned num_tokens = tokenz.size();

    // printf("Num Tokens = %u\n", num_tokens);

    m_initialTimeStamp = 0;
    m_expiresTimeStamp = 0;
    m_rfFrequency      = 0.0;
    m_rfPinName        = "";
    for (int i = 0; i < num_tokens; i++)
    {
        switch (i)
        {
        case (0):
            m_rfFrequency = StringToDouble(tokenz[i].c_str());
            break;
        case (1):
            m_rfPinName = tokenz[i];
            break;
        case (2):
            m_initialTimeStamp = StringToUnsignedLong(tokenz[i].c_str());
            break;
        case (3):
            m_expiresTimeStamp = StringToUnsignedLong(tokenz[i].c_str());
            break;
        default:
            break;
        }
    }

    return (0);
}
std::string CalPoint::DoubleToString(const double &value)
{
    std::stringstream thestr(std::stringstream::in | std::stringstream::out);
    thestr << value;
    return (thestr.str());
}
std::string CalPoint::UnsignedToString(const unsigned &value)
{
    std::stringstream thestr(std::stringstream::in | std::stringstream::out);
    thestr << value;
    return (thestr.str());
}
unsigned long CalPoint::StringToUnsignedLong(const char *string_val)
{

    unsigned    text_length;
    const char *entry_string;
    char *      entry_string_loc = NULL; // going to create a copy so I can modify it

    char *        end_of_number  = NULL;
    unsigned long unsigned_value = 0;

    text_length = strlen(string_val);
    // JAMES_PRINT_STUFF printf("The length is %u\n", text_length);
    entry_string_loc = (char *)malloc(text_length + 1); // 1 more for term
    if (entry_string_loc == NULL)
    {
        printf("Error allocating freq_string_loc\n");
        return (0);
    }
    memcpy(entry_string_loc, string_val, text_length * sizeof(char));
    entry_string_loc[text_length] = '\0';

    unsigned_value = strtoul(entry_string_loc, &end_of_number, 10); // base 10 entries only
    // JAMES_PRINT_STUFF printf("Entry is %li\n", int_value);

    free(entry_string_loc);
    return (unsigned_value);
}

double CalPoint::StringToDouble(const char *string_val)
{
    unsigned text_length;

    char * string_loc    = NULL; // going to create a copy so I can modify it
    char * split_token   = NULL;
    char * end_of_number = NULL;
    double value         = 0.0;
    double unit_scale    = 1.0;
    char   unitz;

    text_length = strlen(string_val);
    // JAMES_PRINT_STUFF printf("The length is %u\n", text_length);
    string_loc = (char *)malloc(text_length + 1); // 1 more for term
    if (string_loc == NULL)
    {
        printf("Error allocating freq_string_loc\n");
        return (0.0);
    }

    memcpy(string_loc, string_val, text_length * sizeof(char));
    string_loc[text_length] = '\0';

    split_token = strtok(string_loc,
                         "TGMKHmunpfh"); // Take everything before the unit and convert to dbl
    if (split_token != NULL)
    {
        //	JAMES_PRINT_STUFF printf("%s\n",split_token);
        value = strtod(split_token, &end_of_number);
    }
    else
    {
        // printf("BLANK ENTRY\n");
        value = 0.0;
    }
    // JAMES_PRINT_STUFF printf("Value is %f\n",value);

    // Now figure out the unit modifier
    memcpy(string_loc, string_val, text_length * sizeof(char));
    string_loc[text_length] = '\0';
    split_token             = strpbrk(string_loc, "TGMKHmunpfh");
    if (split_token != NULL) // then we have found one of these units
    {
        //	JAMES_PRINT_STUFF printf("Unit Found = %c \n", *split_token);
        unitz = *split_token;

        switch (unitz)
        {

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
            unit_scale = 0.000000001;
            ;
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
            // JAMES_PRINT_STUFF printf("DEEFault\n");
            unit_scale = 1.0;
            break;
        }
    }
    else
    {
        // printf("No Unit found, using Hz\n");
        unit_scale = 1.0;
    }

    value *= unit_scale;
    //	JAMES_PRINT_STUFF printf("Value = %f\n", value);
    free(string_loc);

    return (value);
}
std::vector<std::string> CalPoint::splitString(const std::string &st)
{
    std::vector<std::string> tokens;
    size_t                   comment_found   = 0;
    size_t                   delimiter_found = 0;
    unsigned long            string_stop     = st.size() - 1;
    unsigned long            string_start    = 0;

    comment_found = st.find("//");          // Find a comment on the line
    if (comment_found == std::string::npos) // We didnt find a comment
    {

        string_stop = st.size();
    }
    else
    {

        string_stop = comment_found;
    }

    if (string_start == string_stop) // All comment line, just return nothing
    {
        // printf("        All Comment, returning\n");
        return (tokens);
    }
    const char *delims            = " \t\n";
    std::string no_comment_string = st.substr(string_start, string_stop - string_start);
    no_comment_string += "\n";
    // printf("%s\n", no_comment_string.c_str());
    delimiter_found = no_comment_string.find_first_of(delims);
    while (delimiter_found != std::string::npos)
    {
        // printf("        start %i   stop %i   delim loc %i\n", string_start,
        // string_stop, delimiter_found);
        tokens.push_back(no_comment_string.substr(string_start, delimiter_found - string_start));

        // printf("            token = %s\n", tokens[tokens.size()-1].c_str());

        string_start    = delimiter_found + 1;
        delimiter_found = no_comment_string.find_first_of(delims, string_start); // string_stop-string_start+1);
    }

    // Remove whitespace from the tokens vector
    // Any token that is entirely whitespace gets removed
    // Whitespace from individual tokens remain.
    unsigned num_tokens = tokens.size();
    for (int i = 0; i < num_tokens; i++)
    {
        delimiter_found = tokens[i].find_first_not_of("\t\n\v\f\r ");
        if (delimiter_found == std::string::npos)
        {
            tokens.erase(tokens.begin() + i);
            i--;
            num_tokens = tokens.size();
        }
    }

    if (0)
    {
        // Debug print this stuff off
        num_tokens = tokens.size();
        for (int i = 0; i < num_tokens; i++)
        {

            printf("           new token = %s\n", tokens[i].c_str());
        }
    }
    return (tokens);
}
bool CalPoint::operator==(CalPoint &cpoint)
{
    return (cpoint.GetRfFreq() == m_rfFrequency &&
            cpoint.GetPinName() == m_rfPinName); // && cpoint.GetGenAwgId() == m_resolvedGenAwgId);
}
void CalPoint::SetParams(const double &rfFreq, const std::string &pinName, const unsigned &validityPeriodDays)
{
    time(&m_initialTimeStamp);

    struct tm *t = localtime(&m_initialTimeStamp);
    t->tm_mday += validityPeriodDays;
    m_expiresTimeStamp = mktime(t);

    m_rfFrequency = rfFreq;
    m_rfPinName   = pinName;
    // m_resolvedGenAwgId = resolvedGenAwgId;
}
double      CalPoint::GetRfFreq() { return (m_rfFrequency); }
std::string CalPoint::GetPinName() { return (m_rfPinName); }
// unsigned CalPoint::GetGenAwgId()
//{
//		return(m_resolvedGenAwgId);
//
//}
bool CalPoint::IsExpired()
{
    time_t currentTime;
    time(&currentTime);

    if (currentTime > m_expiresTimeStamp)
        return (true);
    return (false);
}

CalFreqRecorder::CalFreqRecorder()
{
    m_CalPoints.clear();
    m_expirePeriodDays = 30;
    m_idString         = "";
    m_recorderPath     = "/tmp/CalFreqRecorder.cal";
}

CalFreqRecorder::~CalFreqRecorder() { m_CalPoints.clear(); }
int CalFreqRecorder::WriteFreqFile()
{
    std::ofstream textFile;
    textFile.open(m_recorderPath.c_str());

    if (textFile.is_open())
    {

        std::string linestring;
        for (int i = 0; i < m_CalPoints.size(); i++)
        {

            linestring.clear();
            m_CalPoints[i].Write(linestring);
            //  printf("Writing Calpoint: %s", linestring.c_str());
            if (linestring.size() > 0)
                textFile << linestring;
        }
        textFile.close();
        return (0);
    }
    else
    {
        fprintf(stderr, "Error CalFreqRecorder Unable to open file\n");
        return (-1);
    }
}

int CalFreqRecorder::ReadFreqFile()
{

    std::string   linestring;
    unsigned long line_count = 0;

    std::ifstream     textFile(m_recorderPath.c_str(), std::ifstream::in);
    std::stringstream data_stream(std::stringstream::out | std::stringstream::in);
    data_stream << textFile.rdbuf();

    while (getline(data_stream, linestring))
    {
        line_count++;

        if (!data_stream.good())
            break;

        CalPoint newPoint;
        newPoint.Read(linestring);
        AddCalPoint(newPoint);
    }
    textFile.close();

    return (0);
}
void CalFreqRecorder::SetCalPointExpirationPeriod(const unsigned &days)
{
    m_expirePeriodDays = days;

    for (int i = 0; i < m_CalPoints.size(); i++)
        m_CalPoints[i].SetParams(m_CalPoints[i].GetRfFreq(), m_CalPoints[i].GetPinName(), m_expirePeriodDays);
}
int CalFreqRecorder::ReadCalPoint(const int &index, CalPoint &point)
{
    if (index > m_CalPoints.size() - 1 || index < 0)
    {
        fprintf(stderr, "CalFreqRecorder::Invalid Cal Point Index\n");
        return (-1);
    }
    point = m_CalPoints[index];
    return (0);
}
void CalFreqRecorder::AddCalPoint(CalPoint &calpoint)
{

    // check to see if it has expired
    if (calpoint.IsExpired())
    {
        printf("Cal Point Expired!\n");

        return;
    }

    for (int i = 0; i < m_CalPoints.size(); i++)
    {
        if (m_CalPoints[i] == calpoint)
        {
            if (m_CalPoints[i].GetExpireTime() < calpoint.GetExpireTime())
            {
                // printf("Already exists...overwriting!\n");
                m_CalPoints[i] = calpoint;
            }
            return;
        }
    }
    // printf("New Cal Point!\n");

    m_CalPoints.push_back(calpoint);

    // printf("Num Cal Points = %u\n", m_CalPoints.size());
}
void CalFreqRecorder::PrintCalPoints()
{
    for (int i = 0; i < m_CalPoints.size(); i++)
    {
        m_CalPoints[i].Print();
    }
}
void CalFreqRecorder::AddCalPoint(const double &     rfFreq,
                                  const std::string &pinName) //, const unsigned &resolvedGenAwgId)
{
    CalPoint point;
    point.SetParams(rfFreq, pinName, m_expirePeriodDays);

    AddCalPoint(point);
}

    }; // namespace APPS
};     // namespace UTL         
