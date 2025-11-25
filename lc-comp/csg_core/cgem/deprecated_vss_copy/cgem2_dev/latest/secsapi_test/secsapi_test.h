//  secsapi_test.h

#include <iostream>

#include "secsapi.h"
#include "SMLMsg.h"

typedef unsigned int VARID;

const int nFile_Name_Length = 256;

void outputFuncs(std::vector<std::string>& sTestName);

int TestDI();
int TestDI01();
int TestDI02();

int BufferAccess();

int TestAccessBuffer(const SECS_BYTE* pBeginAddress,
                     int nSteps,
                     unsigned long nStepValue);

int InputSMLMsg();
int InputSECSMsg();

/**
*   Convert messages from SML to SECS format.
*
* @param    pszSML_Directory A pointer to a character buffer of the name of 
*           Directory with SML messages.
*
* @param    fSML_File_List A pointer to FILE structure. Associated file 
*           contains the list of the files which hold SML messages.
*
* @param    pszSECS_Directory A pointer to a character buffer of the name of 
*           Directory with SECS messages.
*
* @param    fSECS_File_List A pointer to FILE structure. Associated file 
*           contains the list of the files which will hold obtained SECS 
*           messages.
*
* @return   file size
*
*
* @omment   Convert messages from SML to SECS format.
*/
int ConvertSMLtoSECS(const char* pszSML_Directory,
                     FILE* fSML_File_List,
                     const char* pszSECS_Directory,
                     FILE* fSECS_File_List);

long GetFileSize(FILE* stream);

void GenerateOutputFileName(const char* pszSML_in_File_Name,
                            char* pszSECS_out_File_Name,
                            const char* type);

int ConvertSECStoSML(const char* pszSML_Directory,
                     FILE* fSML_File_List,
                     const char* pszSECS_Directory,
                     FILE* fSECS_File_List);


void DisplaySECSMsg(SECS_LENGTH nLength,
                    const SECS_BYTE* pBuffer);
void ReadSML(FILE* fSML, char* pfSML, long bufSize);
void WriteSML(FILE* fSML_out,
              CSMLMsg* pSMLMsg);
void WriteSECS(FILE* fSECS_out, 
               const CSECSMsg* pSECSMsg);

void DecodeItemsToString(CSECSMsg* pSECSMsg);

void TestSML(CSECSMsg* pSECSMsg);

void TestSECS(CSMLMsg* pSMLMsg);


//bool /*CGemS5::*/CreateS5F1(CSECSMsg* pSecsMsg, SECS_B ALCD, SECS_ALID ALID, SECS_A ALTX);

void Test(CSECSMsg& secsMsg2);



