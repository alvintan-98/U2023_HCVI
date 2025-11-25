#pragma once

/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.


#include <vector>
#include <string>

void SetUnitTestCheckAdvisory(bool check);
bool CompilePatterns(const char* una_file_name, const char* dig_type_name = NULL,  
                     const char* opt = NULL, bool force_compile = false, const char* outfile = NULL);
bool CompilePattern(const char* unafile, const char* optional_arguments, const char* source_path,
                    const char* binary_path, const char* pattern_name, bool force_compile = false, 
		    const char* outfile = NULL);


//
// The remaining utilities in this file are invoked by the macros in
// UTL_UnitTestMacros.h and should NOT be called directly by the unit test code.
//
//
typedef bool (*UnitTestSetupFunc)();

int UTExecBuildnumUT( int argc, char** argv, const char* UTFileToRun, int phase = -1, int buildnum = 0 );

int UTSoftwareMainBody(int argc, char **argv,
                       const char *fileToLoad = NULL,
                       UnitTestSetupFunc preSetupFunc = NULL,
                       UnitTestSetupFunc postSetupFunc = NULL,
                       UnitTestSetupFunc preLoadFunc = NULL);

int UTSoftwareMainBody(int argc, char **argv,
                       const char *filesToLoad[] = NULL,
                       UnitTestSetupFunc preSetupFunc = NULL,
                       UnitTestSetupFunc postSetupFunc = NULL,
                       UnitTestSetupFunc preLoadFunc = NULL);



// single utso file, single evo file
int UTExternalMainBody( int argc, char** argv, const char* utso,
                        const char* evoFileToLoad = NULL, 
                        UnitTestSetupFunc preSetupFunc = NULL,
                        UnitTestSetupFunc postSetupFunc = NULL,
                        UnitTestSetupFunc preLoadFunc = NULL);

// multiple utso files, single evo file
int UTExternalMainBody( int argc, char** argv, const char* utso[],
                        const char* evoFileToLoad = NULL, 
                        UnitTestSetupFunc preSetupFunc = NULL,
                        UnitTestSetupFunc postSetupFunc = NULL,
                        UnitTestSetupFunc preLoadFunc = NULL);


// single utso file, multiple evo files
int UTExternalMainBody( int argc, char** argv, const char* utso,
                        const char* evoFilesToLoad[] = NULL, 
                        UnitTestSetupFunc preSetupFunc = NULL,
                        UnitTestSetupFunc postSetupFunc = NULL,
                        UnitTestSetupFunc preLoadFunc = NULL);


// multiple utso files, multiple evo files
int UTExternalMainBody( int argc, char** argv, const char* utso[],
                        const char* evoFilesToLoad[] = NULL, 
                        UnitTestSetupFunc preSetupFunc = NULL,
                        UnitTestSetupFunc postSetupFunc = NULL,
                        UnitTestSetupFunc preLoadFunc = NULL);

int UTHardwareMainBody( int argc, char** argv, const char* evaFileToLoad,
                        const char* utsoFileToLoad,
 			UnitTestSetupFunc preSetupFunc = NULL,
			UnitTestSetupFunc postSetupFunc = NULL, 
			int bin = -100);

int UTHardwareMainBody( int argc, char** argv, const char* evaFileToLoad,
                        const char* utsoFileToLoad[],
 			UnitTestSetupFunc preSetupFunc = NULL,
			UnitTestSetupFunc postSetupFunc = NULL, 
			int bin = -100);

int UTPerformanceMainBody( int argc, char** argv, const char* evaFileToLoad,
			   int bin, 
			   UnitTestSetupFunc preSetupFunc = NULL,
			   UnitTestSetupFunc postSetupFunc = NULL
			   );
int UTApplicationMainBody( int argc, char** argv, const char* evaFileToLoad,
			   int bin, 
			   UnitTestSetupFunc preSetupFunc = NULL,
			   UnitTestSetupFunc postSetupFunc = NULL
			   );


class UTLProgramSection;
class BaseSymbol;

class UnitTestSetupObjects
{
private:
    bool status;
    std::vector<const char *> objects;
    UTLProgramSection *dig_prog_sec;
    UTLProgramSection *test_group_sec;

    void SetupProgramSection (BaseSymbol* patSetup);
    void ReleaseProgramSection();

    static bool UnitTestSetupObjectsActive;
public:
    UnitTestSetupObjects(const char *arg1 = NULL, const char *arg2 = NULL, const char *arg3 = NULL, const char *arg4 = NULL, const char *arg5 = NULL, const char *arg6 = NULL, const char *arg7 = NULL, const char *arg8 = NULL, const char *arg9 = NULL, const char *arg10 = NULL);
    ~UnitTestSetupObjects();
    void UsePWTResolveFlow(bool flag = true); // by default any internal PWTResolve will be done using the same objects passed in
                                              // using the constructor. Set this flag to walk the flow for PWTResolve instead.
    bool Valid() { return status; }
};

bool SetActiveAdapterboard(const char *Name);
std::string UnitTestGetSystemTypeName(); // Return the system type name: PHX, XS, DMD
void LoadPlugins();

// For HUTs to identify valid load board(s)
struct UT_LoadBoard
{
    UT_LoadBoard(unsigned int prefix, unsigned int partNumber, unsigned int minVariation, unsigned int maxVariation);

    struct LoadBoard
    {
        unsigned int Prefix, PartNumber, MinVariation, MaxVariation;

        LoadBoard()
            : Prefix(0), PartNumber(0), MinVariation(0), MaxVariation(0) {}

        LoadBoard(unsigned int prefix, unsigned int partNumber, unsigned int minVariation, unsigned int maxVariation)
            : Prefix(prefix), PartNumber(partNumber), MinVariation(minVariation), MaxVariation(maxVariation) {}
    };
    std::vector<LoadBoard> LoadBoards;
};

UT_LoadBoard operator+(UT_LoadBoard lhs, const UT_LoadBoard& rhs);

void UT_LoadBoardInfo (); // print installed load board prefix, part number, and variation
bool UT_ValidateLoadBoard(UT_LoadBoard allowedLoadBoards); // Verify that allowed load board is installed
void UT_SetSimLoadBoardInfo(unsigned int prefix, unsigned int partnum, unsigned int var); // For SUT to test UT_ValidateLoadBoard
