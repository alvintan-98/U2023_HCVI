////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation   2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Denise Nguyen (dnguyen)
// Module:      FocusFrequencyTest.cpp
// Created:     Tuesday Oct 1, 2010
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              10/01/10   DN  Initial implementation dnguyen_RF32_131543
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************
#include <unistd.h>
#include <unit_test/LtxSutMacros.h>
#include <UTL_FocusFrequency.h>
#include <stdio.h>
#include <sys/types.h>
#include <dirent.h>
#include <sys/stat.h>
using namespace std;

const char *modes[] = {
       "RF_SETUP_SOURCE",
       "RF_SETUP_1TONE",
       "RF_SETUP_2TONE",
       "RF_SETUP_CW",
       "RF_SETUP_MOD",
       "RF_SETUP_MEASURE",
       "RF_SOURCE_2TONE_MODE",
       "RF_SOURCE_2TONE_CW_MODE",
       "RF_SOURCE_MODE",
       "RF_SOURCE_2TONE",
       "RF_SOURCE_CW",
       "RF_SETUP_CW",
       "RF_SOURCE_NOISE",
       "RF_MEASURE_2PORT_VECTOR",
       "RF_MEASURE_1PORT_VECTOR",
       "RF_SOURCE_1TONE",
	   "RF_SETUP_SWEPT"
};

#define START_PROCESS                  0x0
#define BACKUP_PATHS_CONFIG_FILE       0x1
#define CREATE_PATH_CONFIG_DIR         0x2
#define CREATE_PATH_CONFIG_FILE        0x4
#define BACKUP_DEFAULT_DIR             0x8
#define CREATE_DEFAULT_CAL_DIR         0x10
#define CREATE_DEFAULT_TESTER_DIR      0x20
#define CREATE_DEFAULT_CAL_FILE_DIR    0x40

double freqs[] = { 1.2345e6, 5.123456789e6, 3e6, 3e6, 4e6, 5e6, 4e6, 956e6, 8e6, 6789e6, 6e6, 10e6, 2e6, 10e6, 4e6, 11e6, 9876e6 };
static FILE *thefile = stdout;
static int stateFlag = START_PROCESS;
static const char *testersDir = "/ltx/testers/";
static const char *tmpWrFile = "WriteFocusFreq_RFCALCFG.csv";
static const char *tmpRdFile = "ReadFocusFreq_RFCALCFG.csv";
static const char *defaultFile = "/DEFAULT_RFCALCFG.csv";

TEST(PathsConfigFocusFrequencyTesting)
{
    bool status = true; // assuming everything is ok
    char cmd[BUFSIZ];
    // prepareToRecord which clean out data to start recording
    // AddFocusFreqData will record one record at a time and then SaveFocusFreqFile will
    // transfer these data to file
    // After the save, we will call ReadFocusFreqFiles which will clean out the record
    // data and start parsing and adding data to the array for user to get; we can dump it
    // out to see if the data read in corectly
    if (status == true) {  // if everything ok record data and read back out 
        UTL_FocusFrequencies *myFocusFreq = UTL_FocusFrequencies::GetInstance();
        int i;
        myFocusFreq->PrepareToRecord();
        for (i = 0; i < 16; i++)
            myFocusFreq->AddFocusFreqData(modes[i], (unsigned short)(i + 1), freqs[i], -999.0); 

		//Add RF_SETUP_SWEPT
		i = 16;
		myFocusFreq->AddFocusFreqData(modes[i], (unsigned short)(i + 1), freqs[i], freqs[i]+300e6, -999.0); 
		myFocusFreq->AddFocusFreqData(modes[i], (unsigned short)((i + 1)*2), (unsigned short)(i+1), freqs[i]*2, freqs[i]+600e6, -999.0);

        for (i = 15; i >= 0; i--) 
            myFocusFreq->AddFocusFreqData(modes[i], (unsigned short)((i + 1)*2), (unsigned short)(i+1), freqs[i]*2, -999.0);
        myFocusFreq->SortFFArray(); // sorted by mode prior to save to compare with read
        myFocusFreq->SaveFocusFreqFile(tmpWrFile);
        // now read back then save data to another file
        int numFFRecord = UTLFocusFrequencySupport::ReadFocusFreqFiles(SORTED_BY_MODE, "DEFAULT_RFCALCFG.csv", true, tmpWrFile);
        myFocusFreq->SaveFocusFreqFile(tmpRdFile);
        sprintf(cmd, "diff %s %s", tmpWrFile, tmpRdFile);
        int diffStat = system(cmd);
        CHECK_EQUAL(0, diffStat);
    }
}

TEST(DefaultFocusFrequencyTesting)
{

    bool status = true; // assuming everything is ok
    // Search if paths.cfg exist, then back this up, create temp paths.cfg
    char cmd[BUFSIZ];

    std::string testerEnvDir;
    std::string defaultDir;
    std::string orgDefaultDir;
    std::string tmpCalFile;
    std::string bckupTmpCalFile;
    if (stateFlag == START_PROCESS)
    {
        const char *testerEnv = getenv("LTX_TESTER");
        if (!testerEnv) { // create a temp one
            char hostname[256];
            memset(hostname, 0, sizeof(hostname));
            gethostname(hostname, sizeof(hostname));
            sprintf(cmd, "focusfreq_unittest_sim_%s_%d", hostname, getpid());
            setenv ("LTX_TESTER", cmd, 1);
            testerEnv = getenv("LTX_TESTER");
        }
        testerEnvDir = testersDir;        // /ltx/testers
        testerEnvDir += testerEnv;        // /ltx/testers/<MyTester>
        defaultDir = testerEnvDir;
        defaultDir += "/calfiles";       // /ltx/testers/<MyTester>/calfiles/
        if (opendir(testerEnvDir.c_str()))
        {
            orgDefaultDir = defaultDir;
            orgDefaultDir += "_ut_org";      // /ltx/testers/<MyTester>/calfiles_ut_org/
            // if found, backup calfiles dir
            if (opendir(defaultDir.c_str()))
            {
                sprintf(cmd, "mv %s %s", defaultDir.c_str(), orgDefaultDir.c_str());
                system(cmd);
                stateFlag |= BACKUP_DEFAULT_DIR;
            } else { 
                // create calfiles dir
                if (mkdir(defaultDir.c_str(), 0777) == 0)
                    stateFlag |= CREATE_DEFAULT_CAL_DIR;
                else
                    status = false;
            }
        } else {
            // create envTester dir
            if (mkdir(testerEnvDir.c_str(), 0777) == 0) {
                stateFlag |= CREATE_DEFAULT_TESTER_DIR;
                // create calfiles dir
                if (mkdir(defaultDir.c_str(), 0777) == 0) 
                    stateFlag |= CREATE_DEFAULT_CAL_FILE_DIR;
                else
                    status = false;
            } else
                status = false;
        }

        // if everything is ok, then prepareToRecord which clean out data to start recording
        // AddFocusFreqData will record one record at a time and then SaveFocusFreqFile will
        // transfer these data to file
        // After the save, we will call ReadFocusFreqFiles which will clean out the record
        // data and start parsing and adding data to the array for user to get; we can dump it
        // out to see if the data read in corectly
        if (status == true) {
            tmpCalFile = defaultDir;
            tmpCalFile += defaultFile;
            UTL_FocusFrequencies *myFocusFreq = UTL_FocusFrequencies::GetInstance();
            int i;
            myFocusFreq->PrepareToRecord();
            for (i = 0; i < 16; i++)
                myFocusFreq->AddFocusFreqData(modes[i], (unsigned short)(i + 1), freqs[i], -999.0); 

			//Add RF_SETUP_SWEPT
			i = 16;
			myFocusFreq->AddFocusFreqData(modes[i], (unsigned short)(i + 1), freqs[i], freqs[i]+300e6, -999.0); 
			myFocusFreq->AddFocusFreqData(modes[i], (unsigned short)((i + 1)*2), (unsigned short)(i+1), freqs[i]*2, freqs[i]+600e6, -999.0);

            for (i = 15; i >= 0; i--) 
                myFocusFreq->AddFocusFreqData(modes[i], (unsigned short)((i + 1)*2), (unsigned short)(i+1), freqs[i]*2, -999.0);
            myFocusFreq->SortFFArray(); // sorted by mode prior to save to compare with read
            myFocusFreq->SaveFocusFreqFile(tmpCalFile.c_str());
            // now read back then save data to another file
            int numFFRecord = UTLFocusFrequencySupport::ReadFocusFreqFiles(SORTED_BY_MODE, "DEFAULT_RFCALCFG.csv", true);
            bckupTmpCalFile = tmpCalFile;
            bckupTmpCalFile += ".org";
            // rename tmpCalFile to tmpCalFile.org
            sprintf(cmd, "mv %s %s", tmpCalFile.c_str(), bckupTmpCalFile.c_str());
            system(cmd);
            myFocusFreq->SaveFocusFreqFile(tmpCalFile.c_str());
            sprintf(cmd, "diff %s %s", tmpCalFile.c_str(), bckupTmpCalFile.c_str());
            int diffStat = system(cmd);
            CHECK_EQUAL(0, diffStat);
        }
    }

    // Cleanup
    cmd[0] = '\0';
    if (stateFlag & CREATE_DEFAULT_CAL_FILE_DIR) {
        sprintf(cmd, "rm -rf %s;", defaultDir.c_str());
        stateFlag -= CREATE_DEFAULT_CAL_FILE_DIR;
    }
    if (stateFlag & CREATE_DEFAULT_CAL_DIR) {
	strcat(cmd, "rm -rf ");
	strcat(cmd, defaultDir.c_str());
	strcat(cmd, ";");
        stateFlag -= CREATE_DEFAULT_CAL_DIR;
    }
    if (stateFlag & CREATE_DEFAULT_TESTER_DIR) {
	strcat(cmd, "rm -rf ");
	strcat(cmd, testerEnvDir.c_str());
	strcat(cmd, ";");
        stateFlag -= CREATE_DEFAULT_TESTER_DIR;
    }
    if (stateFlag & BACKUP_DEFAULT_DIR)     {
	strcat(cmd, "mv ");
	strcat(cmd, orgDefaultDir.c_str());
	strcat(cmd, " ");
	strcat(cmd, defaultDir.c_str());
        stateFlag -= BACKUP_DEFAULT_DIR;
    }

    if (*cmd != '\0')
        system(cmd);
}


SIMPLE_RUN_ALL()
                                                      

