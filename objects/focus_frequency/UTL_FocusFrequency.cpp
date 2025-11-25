////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation   2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Denise Nguyen (dnguyen)
// Module:      UTL_FocusFrequency.cpp
// Created:     Friday Sept 23, 2010
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              09/23/10  DN   Initial implementation dnguyen_RF32_131543
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/4gl/class/UTLObjects/UTL_FocusFrequency.cxx
//
////////////////////////////////////////////////////////////////////////////////

#include "UTL_FocusFrequency.h"
#include "TestProg.hxx"
#include <iostream>
#include <sstream>
#include <fstream>
#include <string>         
#include <vector>       
#include <sys/stat.h>
#include <dirent.h>
#include <errno.h>
#include <unistd.h>
#include <fcntl.h>
#ifndef EV_STRING_HXX
#endif
#ifndef CFG_PROFILE_HXX
#endif

using namespace std;


UTL_FocusFreqData::UTL_FocusFreqData()
  : BaseSharedObject(),
    mode(),
    port(invalid_port),
    optionalPort(invalid_port),
    frequency(0.0),
	optionalStopFrequency(0.0),
	optionalFrequencyStep(0.0),
    powerLevel(invalid_power_level)
{
}

UTL_FocusFreqData::UTL_FocusFreqData(const UTL_FocusFreqData &obj)  
  : BaseSharedObject(),
    mode(obj.mode, BASE_SHARED_SHMINFO),
    port(obj.port), 
    optionalPort(obj.optionalPort),
    frequency(obj.frequency),
	optionalStopFrequency(obj.optionalStopFrequency),
	optionalFrequencyStep(obj.optionalFrequencyStep),
    powerLevel(obj.powerLevel)
{
}

UTL_FocusFreqData::~UTL_FocusFreqData()
{
    mode.free();
}

void UTL_FocusFreqData::SetMode(const char *newMode)
{
    mode.strcpy(newMode, BASE_SHARED_SHMINFO);
}

void UTL_FocusFreqData::SetPort(unsigned short newPort)
{
    port = newPort;
}

void UTL_FocusFreqData::SetOptionalPort(unsigned short optPort)
{
    optionalPort = optPort;
}

void UTL_FocusFreqData::SetFrequency(double freq)
{
    frequency = freq;
}

void UTL_FocusFreqData::SetStopFrequency(double freq)
{
    optionalStopFrequency = freq;
}

void UTL_FocusFreqData::SetFrequencyStep(double freq)
{
    optionalFrequencyStep = freq;
}

void UTL_FocusFreqData::SetPower(double power)
{
    powerLevel = power;
}

void UTL_FocusFreqData::DebugDump(FILE *fp, int indent)
{
    fprintf(fp, "%-25.25s, ", mode.dref());
    if (port == 0) // all
        fprintf(fp, "%-5.5s, ", "all"); 
    else
        fprintf(fp, "%5d, ", port);
    if (optionalPort == 0)
        fprintf(fp, "%-5.5s, ", "all");
    else {
        if (optionalPort != invalid_port)
            fprintf(fp, "%5d, ", optionalPort);
        else
            fprintf(fp, "     , ");
    }

    fprintf(fp, "%20.19sHz", f2eng(frequency, 16));

    if (powerLevel != invalid_power_level)
        fprintf(fp, ",   %5.5fdBm", powerLevel);
	else
		fprintf(fp, ",        ");
          
	if (optionalStopFrequency != 0.0)
		fprintf(fp, ", %20.19sHz", f2eng(optionalStopFrequency, 16));
	else
		fprintf(fp, ",                     ");

	if (optionalFrequencyStep != 0.0)
		fprintf(fp, ", %20.19sHz", f2eng(optionalFrequencyStep, 16));
	else
		fprintf(fp, ",                     ");

    fprintf(fp, "\n");
}

UTL_FocusFrequencies::UTL_FocusFrequencies()
    : BaseSharedObject(),
    FocusFreqArr(BASE_SHARED_SHMINFO, 1, 100)
{
    recordingFlag = false;
    sortedMode = SORTED_BY_MODE;
    numFFRecords = 0;
}

UTL_FocusFrequencies::~UTL_FocusFrequencies()
{
    cleanUp();
}


UTL_FocusFrequencies *UTL_FocusFrequencies::GetInstance()
{
    return EV_CURTP->GetFocusFrequencyObject();
}

void UTL_FocusFrequencies::cleanUp()
{
    for ( int idx = 0; idx < numFFRecords; idx++ )
    {
        UTL_FocusFreqData *FFData = FocusFreqArr[idx].dref();
        if (FFData) {
            delete FFData;
            FFData = NULL;
        }
    }
    FocusFreqArr.Zap();
    numFFRecords = 0;
}

bool UTL_FocusFrequencies::AmIRecording()
{
    return recordingFlag;
}


void UTL_FocusFrequencies::TerminateRecording()
{
    recordingFlag = false;
    cleanUp();
}

void UTL_FocusFrequencies::PrepareToRecord()
{
    cleanUp();
    recordingFlag = true;
}


bool UTL_FocusFrequencies::amIExisted(const char *mode, unsigned short port, unsigned short optPort, double freq, double optStopFreq, double optFreqStep, double power)
{
    for ( int idx = 0; idx < numFFRecords; idx++ )
    {
        UTL_FocusFreqData *FFData = FocusFreqArr[idx].dref();
        if (!strcmp(FFData->GetMode(), mode ) && (FFData->GetPort() == port) && (FFData->GetOptionalPort() == optPort) 
            && (FFData->GetFrequency() == freq) && (FFData->GetStopFrequency() == optStopFreq) && (FFData->GetFrequencyStep() == optFreqStep)
			&& (FFData->GetPower() == power)) 
            return true;
    }
    return false;
}

bool UTL_FocusFrequencies::amIExisted(const char *mode, unsigned short port, unsigned short optPort, double freq, double power)
{
    for ( int idx = 0; idx < numFFRecords; idx++ )
    {
        UTL_FocusFreqData *FFData = FocusFreqArr[idx].dref();
        if (!strcmp(FFData->GetMode(), mode ) && (FFData->GetPort() == port) && (FFData->GetOptionalPort() == optPort) 
            && (FFData->GetFrequency() == freq) && (FFData->GetPower() == power)) 
            return true;
    }
    return false;
}


bool UTL_FocusFrequencies::amIExisted(const char *mode, unsigned short port, unsigned short optPort, double freq)
{
    for ( int idx = 0; idx < numFFRecords; idx++ )
    {
        UTL_FocusFreqData *FFData = FocusFreqArr[idx].dref();
        if (!strcmp(FFData->GetMode(), mode) && (FFData->GetPort() == port) &&  
            (FFData->GetOptionalPort() == optPort) && (FFData->GetFrequency() == freq)) 
            return true;
    }
    return false;
}


void UTL_FocusFrequencies::AddFocusFreqData(const char *mode, unsigned short port, unsigned short optPort, double freq, double stopFreq, double freqStep, double power)
{
    EV_String msg("Error in AddFocusFreqData()\n");

    if (!recordingFlag) {
        // printf("Unable to AddFocusFreqData(): recordingFlag is off\n");
        return;
    }

    if ((port != 0) && (optPort != 0) && (port == optPort))
    {       
        msg.concatSprintf("Invalid Optional Port, Optional Port can not be the same as Port\n");
        tr_error_handler (EVERROR, CALIBRATION, ERR_TR,
                         "ERROR_1_STR",
                         0, __FILE__, __LINE__, msg.getString());
        return;
    }
    if ((mode == NULL) || (mode[0] == '\0'))
    {
        msg.concatSprintf("Focus Frequency File has empty Mode\n");
        tr_error_handler (EVERROR, CALIBRATION, ERR_TR,
                          "ERROR_1_STR",
                          0, __FILE__, __LINE__, msg.getString());
        return;

    }
    if (!amIExisted(mode, port, optPort, freq, stopFreq, freqStep, power))
    {
        UTL_FocusFreqData *newData = new(BASE_SHARED_SHMINFO) UTL_FocusFreqData(); 
        if (newData) {
            newData->SetMode(mode);
            newData->SetPort(port);
            newData->SetOptionalPort(optPort);
            newData->SetFrequency(freq);
			newData->SetStopFrequency(stopFreq);
			newData->SetFrequencyStep(freqStep);
            newData->SetPower(power);
            if (numFFRecords >= FocusFreqArr.GetSize()) 
                FocusFreqArr.PreSizeExact(numFFRecords + 100);
            FocusFreqArr[numFFRecords++] = newData;
        } else {
          // error: unable to allocate data
            msg.concatSprintf("Unable to allocate memory for UTL_FocusFreqData object\n");
            tr_error_handler (EVERROR, CALIBRATION, ERR_TR,
                             "ERROR_1_STR",
                             0, __FILE__, __LINE__, msg.getString());
        }
    } 
}

void UTL_FocusFrequencies::AddFocusFreqData(const char *mode, unsigned short port, unsigned short optPort, double freq, double stopFreq, double power)
{
    AddFocusFreqData(mode, port, optPort, freq, stopFreq, 0.0, power);
}

void UTL_FocusFrequencies::AddFocusFreqData(const char *mode, unsigned short port, double freq, double stopFreq, double power)
{
    AddFocusFreqData(mode, port, invalid_port, freq, stopFreq, 0.0, power);
}


void UTL_FocusFrequencies::AddFocusFreqData(const char *mode, unsigned short port, unsigned short optPort, double freq, double power)
{
    EV_String msg("Error in AddFocusFreqData()\n");

    if (!recordingFlag) {
        // printf("Unable to AddFocusFreqData(): recordingFlag is off\n");
        return;
    }

    if ((port != 0) && (optPort != 0) && (port == optPort))
    {       
        msg.concatSprintf("Invalid Optional Port, Optional Port can not be the same as Port\n");
        tr_error_handler (EVERROR, CALIBRATION, ERR_TR,
                         "ERROR_1_STR",
                         0, __FILE__, __LINE__, msg.getString());
        return;
    }
    if ((mode == NULL) || (mode[0] == '\0'))
    {
        msg.concatSprintf("Focus Frequency File has empty Mode\n");
        tr_error_handler (EVERROR, CALIBRATION, ERR_TR,
                          "ERROR_1_STR",
                          0, __FILE__, __LINE__, msg.getString());
        return;

    }
    if (!amIExisted(mode, port, optPort, freq, power))
    {
        UTL_FocusFreqData *newData = new(BASE_SHARED_SHMINFO) UTL_FocusFreqData(); 
        if (newData) {
            newData->SetMode(mode);
            newData->SetPort(port);
            newData->SetOptionalPort(optPort);
            newData->SetFrequency(freq);
			newData->SetStopFrequency(0.0);
            newData->SetPower(power);
            if (numFFRecords >= FocusFreqArr.GetSize()) 
                FocusFreqArr.PreSizeExact(numFFRecords + 100);
            FocusFreqArr[numFFRecords++] = newData;
        } else {
          // error: unable to allocate data
            msg.concatSprintf("Unable to allocate memory for UTL_FocusFreqData object\n");
            tr_error_handler (EVERROR, CALIBRATION, ERR_TR,
                             "ERROR_1_STR",
                             0, __FILE__, __LINE__, msg.getString());
        }
    } 
}


void UTL_FocusFrequencies::AddFocusFreqData(const char *mode, unsigned short port, double freq, double power)
{
    AddFocusFreqData(mode, port, invalid_port, freq, power);
}



bool UTL_FocusFrequencies::SaveFocusFreqFile(const char *fileName)
{
    bool status = false;
    EV_String msg("Error in SaveFocusFreqFile()\n");

    if (fileName && fileName[0] != '\0')
    {
        FILE *fp = fopen(fileName, "w+");
        if (!fp) {
            // errro create file
            msg.concatSprintf("Error, File %s can not be opened\n", fileName);
            tr_error_handler (EVERROR, CALIBRATION, ERR_TR,
                              "ERROR_1_STR",
                              0, __FILE__, __LINE__, msg.getString());

            return status;
        }
        for ( int i = 0; i < numFFRecords; i++ )
        {
            UTL_FocusFreqData *ffData = FocusFreqArr[i].dref();
            if (ffData) {
                fprintf(fp, "%-25.25s, ", ffData->GetMode());
                if (ffData->GetPort() == 0) // all
                    fprintf(fp, "%-5.5s, ", "all");  
                else
                    fprintf(fp, "%5d, ", ffData->GetPort());
                if (ffData->GetOptionalPort() == 0) // all
                    fprintf(fp, "%-5.5s, ", "all");
                else {
                    if (ffData->GetOptionalPort() != invalid_port)
                        fprintf(fp, "%5d, ", ffData->GetOptionalPort());
                    else
                        fprintf(fp, "     , ");
                }

                fprintf(fp, "%20.19sHz", f2eng(ffData->GetFrequency(), 16));

                if (ffData->GetPower() != invalid_power_level)
                    fprintf(fp, ", %5.5fdBm", ffData->GetPower());
				else
					fprintf(fp, ",         ");

				if (ffData->GetStopFrequency() != 0.0)
					fprintf(fp, ", %20.19sHz", f2eng(ffData->GetStopFrequency(), 16));
				else
					fprintf(fp, ",                     ");
                
                if (ffData->GetFrequencyStep() != 0.0)
					fprintf(fp, ", %20.19sHz", f2eng(ffData->GetFrequencyStep(), 16));
                
                fprintf(fp, "\n");
            }
        }
        status = true;
        fclose(fp);
    } else {
        // error: empty filename
         msg.concatSprintf("Invalid Save, FileName is Empty\n");
         tr_error_handler (EVERROR, CALIBRATION, ERR_TR,
                              "ERROR_1_STR",
                              0, __FILE__, __LINE__, msg.getString());

    }
    return status;
}


char *UTL_FocusFrequencies::strstrip(char *s)
{
    int size = strlen(s);

    if (!size)
        return s;

    char *end = s + size - 1;
    while (end >= s && isspace(*end))
        end--;
    *(end + 1) = '\0';

    while (*s && isspace(*s))
        s++;

    return s;
}


void UTL_FocusFrequencies::fillFocusFreqData(string data, int col, UTL_FocusFreqData *ffData)
{
    EV_String msg("Error in fillFocusFreqData()\n");

    int len = data.length();
    if (len == 0)
        return;
    char *tmp = new char[len + 1];
    char valueset[] = ".0123456789e";
    int i;
    char *valueStr = NULL;
    double value;
    strncpy(tmp, data.c_str(), len);
    tmp[len] = '\0';
    char *tmpStr = strstrip(tmp);
    if (!strlen(tmpStr))
    {
        delete []tmp;
        return;
    }

    switch (col) {
    case MODE_COL:
        ffData->SetMode(tmpStr);
        break;
    case PORT_COL:
        if (strcmp(tmpStr, "all") == 0)
            ffData->SetPort(0);
        else
            ffData->SetPort(atoi(tmpStr));
        break;
    case OPTPORT_COL:
        if (strcmp(tmpStr, "all") == 0)
            ffData->SetOptionalPort(0);
        else
            ffData->SetOptionalPort(atoi(tmpStr));
        if ((ffData->GetPort() != 0) && (ffData->GetOptionalPort() != 0) && (ffData->GetPort() == ffData->GetOptionalPort()))
        {       
            msg.concatSprintf("Invalid Optional Port, Optional Port can not be the same as Port\n");
            tr_error_handler (EVERROR, CALIBRATION, ERR_TR,
                              "ERROR_1_STR",
                              0, __FILE__, __LINE__, msg.getString());
            ffData->SetOptionalPort(invalid_port);
        }
        break;
    case FREQUENCY_COL:
        i = strspn(tmpStr, valueset);
        valueStr = new char[i + 1];
        strncpy(valueStr, tmpStr, i);
        valueStr[i] = '\0';
        value = atof(valueStr);
        if (tmpStr[i] == 'K' || tmpStr[i] == 'k')
            value *= 1e3;
        else if (tmpStr[i] == 'M')
            value *= 1e6;
        else if (tmpStr[i] == 'G') 
            value *= 1e9;
        else if (tmpStr[i] == 'T')
            value *= 1e12;
        ffData->SetFrequency(value);
        break;
    case POWER_COL:
        i = strspn(tmpStr, valueset);
        valueStr = new char[i + 1];
        strncpy(valueStr, tmpStr, i);
        valueStr[i] = '\0';
        value = atof(valueStr);
        ffData->SetPower(value);
        break;
	case STOP_FREQUENCY_COL:
		i = strspn(tmpStr, valueset);
		valueStr = new char[i + 1];
		strncpy(valueStr, tmpStr, i);
		valueStr[i] = '\0';
		value = atof(valueStr);
		if (tmpStr[i] == 'K' || tmpStr[i] == 'k')
			value *= 1e3;
		else if (tmpStr[i] == 'M')
			value *= 1e6;
		else if (tmpStr[i] == 'G') 
			value *= 1e9;
		else if (tmpStr[i] == 'T')
			value *= 1e12;
		ffData->SetStopFrequency(value);
		break;
	case STEP_FREQUENCY_COL:
		i = strspn(tmpStr, valueset);
		valueStr = new char[i + 1];
		strncpy(valueStr, tmpStr, i);
		valueStr[i] = '\0';
		value = atof(valueStr);
		if (tmpStr[i] == 'K' || tmpStr[i] == 'k')
			value *= 1e3;
		else if (tmpStr[i] == 'M')
			value *= 1e6;
		else if (tmpStr[i] == 'G') 
			value *= 1e9;
		else if (tmpStr[i] == 'T')
			value *= 1e12;
		ffData->SetFrequencyStep(value);
		break;
    default:
        // error: invalid column
        msg.concatSprintf("Invalid Column Data: %d\n", col);
        tr_error_handler (EVERROR, CALIBRATION, ERR_TR,
                              "ERROR_1_STR",
                              0, __FILE__, __LINE__, msg.getString());

    }
    delete []tmp;
    if (valueStr != NULL)
        delete [] valueStr;
}


bool UTL_FocusFrequencies::parseFFF(const char *fileName, bool ignoredPower)
{
    if( getenv("LTXC_DIAG_TRACE_LOAD") != NULL )
        printf( "\tParsing FFF File: %s\n", fileName ); // dlia 7/6/2011 debug trace

    bool status = true;
    EV_String msg("Error in parseFFF()\n");

    ifstream myFile(fileName, ifstream::in);
    if (!myFile.is_open()){
        msg.concatSprintf("Error: Unable to Open File %s\n", fileName);
        tr_error_handler (EVERROR, CALIBRATION, ERR_TR,
                               "ERROR_1_STR",
                               0, __FILE__, __LINE__, msg.getString());
        return false;
    }
    printf( "Loading Frequency File: %s\n", fileName );
    string csvLine;
    // read every line from the stream
    while( getline(myFile, csvLine) ){
	if (csvLine.empty() || csvLine[0] == ';' || (csvLine[0] == '/' && csvLine.size() > 1 && csvLine[1] == '/')) continue;
        stringstream csvStream(csvLine);
        string csvCol;
        // read every element from the line that is seperated by commas
        // and put it into the UTL_FocusFreqData structure
        int column = MODE_COL;
        UTL_FocusFreqData *data = new(BASE_SHARED_SHMINFO) UTL_FocusFreqData(); 
        bool alreadyExisted = false;
        if (data) {
            while( getline(csvStream, csvCol, ',') ) 
                fillFocusFreqData(csvCol, column++, data);
	    const char *mode = data->GetMode();
            if ((mode == NULL) || (mode[0] == '\0'))
    	    {
        	msg.concatSprintf("Focus Frequency File has empty Mode\n");
	        tr_error_handler (EVERROR, CALIBRATION, ERR_TR,
                          "ERROR_1_STR",
                          0, __FILE__, __LINE__, msg.getString());
		delete data;
		data = NULL;
        	status = false;
		continue; // ignore this line, continue to parse next data
	    }
			if (0 == compareMode(mode,"RF_SETUP_SWEPT"))
				alreadyExisted = amIExisted(data->GetMode(), data->GetPort(), data->GetOptionalPort(), data->GetFrequency(), data->GetStopFrequency(), data->GetFrequencyStep(), data->GetPower());
			else if (ignoredPower) 
                alreadyExisted = amIExisted(data->GetMode(), data->GetPort(), data->GetOptionalPort(), data->GetFrequency());
            else
                alreadyExisted = amIExisted(data->GetMode(), data->GetPort(), data->GetOptionalPort(), data->GetFrequency(), data->GetPower());
            if (alreadyExisted) {
                delete data;
                data = NULL;
            }
            else {
                if (numFFRecords >= FocusFreqArr.GetSize()) 
                    FocusFreqArr.PreSizeExact(numFFRecords + 100);
                FocusFreqArr[numFFRecords++] = data;
            }
        }
    } //end while
    myFile.close();
    return status;

}


bool UTL_FocusFrequencies::loadFFFDir(const char *fffDir, bool ignoredPower)
{
    bool status = true;

    if (fffDir && fffDir[0] != '\0')
    {
        DIR *dir = opendir (fffDir);
        if (dir != NULL) {    
            errno = 0;
            struct dirent *dent = NULL;
            while (status == true)
            {
                dent = readdir(dir);
                if (dent == NULL) 
                    break;
                if (errno == EINTR) 
                {                
                    errno = 0;
                    continue;
                }
                else if (errno != 0)
                    break;

                std::string fullPath = fffDir;
                const char *fileName = dent->d_name;	/* a short-cut name */
                if (fileName != NULL) {
                    int RFCALCFG_CSV_extensionOffset = strlen(fileName)-12;
                    if ((strcmp (fileName, ".") == 0) ||
                        (strcmp (fileName, "..") == 0)) 
                        continue;
                    else if (strncmp (fileName+RFCALCFG_CSV_extensionOffset, "RFCALCFG.csv", 12))
                    {
                        // Stat the entry to find out more about it 
                        // (is it a file or a directory) 
                        struct stat stat_struct;
                        char source_entry[PATH_MAX+1];
                        sprintf (source_entry, "%s/%s", fffDir, fileName);
                        int result = lstat (source_entry, &stat_struct);

                        if (S_ISDIR (stat_struct.st_mode)) {	// Is a directory 
                            // recursively call this routine on its sub-directory 
                            status = loadFFFDir(source_entry, ignoredPower);	
                        } else
                            continue;
                    }
                    else
                    {
                        fullPath += "/";
                        fullPath += fileName;
                        status = parseFFF(fullPath.c_str(), ignoredPower);
                    }
                }
            }
            closedir(dir);
        }
    } 
    return status;
}


int UTL_FocusFrequencies::compareMode(const char *src, const char *dest)
{
    return strcmp(src, dest);
}

int UTL_FocusFrequencies::comparePort(unsigned short src, unsigned short dest)
{
    return (int)(src - dest);
}

int UTL_FocusFrequencies::compareFrequency(double src, double dest)
{
    int status = 0;
    if (src < dest)
        status = -1;
    else if (src > dest)
        status = 1;
    return status;
}

bool UTL_FocusFrequencies::compareFocusFrequencies(const UTL_FocusFreqData *src, const UTL_FocusFreqData *dest)
{
    bool status = true;
    int result = 0;
    EV_String msg("Error in compareFocusFrequencies()\n");

    if (src == NULL || dest == NULL)
        return false;

    switch (GetSortedMode()) {
    case SORTED_BY_MODE:
        result = compareMode(src->GetMode(), dest->GetMode());
        break;
    case SORTED_BY_PORT:
        result = comparePort(src->GetPort(), dest->GetPort());
        break;
    case SORTED_BY_FREQ:
        result = compareFrequency(src->GetFrequency(), dest->GetFrequency());
        break;
    default:
         // error: wrong mode---> should never be here
        msg.concatSprintf("Invalid SortedMode\n");
        tr_error_handler (EVERROR, CALIBRATION, ERR_TR,
                             "ERROR_1_STR",
                             0, __FILE__, __LINE__, msg.getString());
    }
    if (result >= 0) status = false;
    return status;
}

void UTL_FocusFrequencies::SortFFArray()
{
    // Step through each element of the array
	for (int nStartIndex = 0; nStartIndex < numFFRecords; nStartIndex++)
	{
	    // nSmallestIndex is the index of the smallest element
	    // we've encountered so far.
	    int nSmallestIndex = nStartIndex;
	 
        // Search through every element starting at nStartIndex+1
	    for (int nCurrentIndex = nStartIndex + 1; nCurrentIndex < numFFRecords; nCurrentIndex++)
	    {
	        // If the current element is smaller than our previously found smallest
            if (compareFocusFrequencies(FocusFreqArr[nCurrentIndex].dref(), FocusFreqArr[nSmallestIndex].dref()) == true)
	            // Store the index in nSmallestIndex
	            nSmallestIndex = nCurrentIndex;                                                                 
	    }
	 
	    // Swap our start element with our smallest element
	    swap(FocusFreqArr[nStartIndex], FocusFreqArr[nSmallestIndex]);
	}

}


int UTL_FocusFrequencies::ReadFocusFreqFiles(FFSortedMode mode, const char* default_file, bool ignoredPower)
{
    // Cleanup everything are ready to read
    sortedMode = mode;
    cleanUp();
    TerminateRecording();
    bool status = true;

    const char *testerEnv = getenv("LTX_TESTER");
    static const char *ltxTester = "/ltx/testers/";
    if (testerEnv && *testerEnv != '\0')
    {
        std::string defaultDir = ltxTester;
        defaultDir += testerEnv;
        defaultDir += "/RFCALCFG";
        // First recursivly load all focus frequency files under default dir
        loadFFFDir(defaultDir.c_str(), ignoredPower);
        // if nothing found, then load default cal file
        if (!numFFRecords)   
        {
            std::string defaultFile = ltxTester; 
            defaultFile += testerEnv;
            defaultFile += "/calfiles/";
            defaultFile += default_file;
            //if (useHMMDefaultFFF)
            //{
            //    defaultFile += "/calfiles/DEFAULT_HMMCALCFG.csv";
            //}
            //else
            //{
            //    defaultFile += "/calfiles/DEFAULT_RFCALCFG.csv";
            //}
            // check if file is accessible
            if (access(defaultFile.c_str(), R_OK) == 0) 
                parseFFF(defaultFile.c_str(), ignoredPower);
        }
        SortFFArray();
    }
    return numFFRecords;
}


int UTL_FocusFrequencies::ReadFocusFreqFiles(FFSortedMode mode, bool ignoredPower, const char *fileName, const bool cleanupFirst)
{
    // If this request happend while in recording then terminate recording first, else continue to read
    if (recordingFlag) {
        TerminateRecording();
    }
    if( cleanupFirst ) {
        cleanUp();  // this allows the fileName to be read by itself by removing any privious data.
    }
    sortedMode = mode;
    //bool status = true;
    EV_String msg("Error in ReadFocusFreqFiles()\n");

    if (access(fileName, R_OK) == 0) {
        /*status =*/ parseFFF(fileName, ignoredPower);
        SortFFArray();
    }
    return numFFRecords;
}

UTL_FocusFreqData *UTL_FocusFrequencies::GetFocusFreqData(int index)
{
    if (index >= 0 && index < numFFRecords)
        return FocusFreqArr[index].dref();
    return NULL;
}



void UTL_FocusFrequencies::DebugDump(FILE *fp, int indent) 
{
    fprintf(fp, "Mode                         Port OptPort        Frequency          Power          Stop Freq\n");
    fprintf(fp, "====                         ==== =======        =========          =====          =========\n");
    for ( int i = 0; i < numFFRecords; i++) {
        UTL_FocusFreqData *data = FocusFreqArr[i].dref();
        data->DebugDump(fp, indent);
    }
}
