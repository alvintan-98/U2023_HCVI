//  secsapi_test.cpp

#pragma warning (disable : 4786)


#include "strMisc.h"
#include "secsapi_test.h"

#include <list>

//
/*
#ifdef WIN32
#define _CRTDBG_MAP_ALLOC
#include <crtdbg.h>

#ifdef DEBUG
#define new new(_NORMAL_BLOCK, THIS_FILE, __LINE__)
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#else
#include <netinet/in.h>
#include <dirent.h>
#endif
*/
#ifdef WIN32
#define SML_DIR_SOURCE          "Messages/SMLmsgs/"
#define SECS_DIR_DESTINATION    "Messages/SECSmsgs/"
#define SECS_DIR_SOURCE         "Messages/SECSmsgs/"
#define SML_DIR_DESTINATION     "Messages/SMLmsgs_Dest/"

#else
#define SML_DIR_SOURCE          "../Messages/SMLmsgs/"
#define SECS_DIR_DESTINATION    "../Messages/SECSmsgs/"
#define SECS_DIR_SOURCE         "../Messages/SECSmsgs/"
#define SML_DIR_DESTINATION     "../Messages/SMLmsgs_Dest/"
#endif

#define SML_MSG_LIST_FILE       "SML_File_List.txt"
#define SECS_MSG_LIST_FILE      "SECS_File_List.txt"

#define SML_FILE_MSG_EXT        "sml"
#define SECS_FILE_MSG_EXT       "scs"


typedef int (*funcptr)(); 

using namespace std;

int main()
{
    funcptr pfunctTest[10];
    std::vector<std::string> sTestName;

    int nTaskIndex = 0;
    int nTaskCount = 0;
#ifdef WIN32
    pfunctTest[nTaskIndex++] = BufferAccess;
    sTestName.push_back("Test of the Buffer Access                          - ");
#endif

    pfunctTest[nTaskIndex++] = TestDI;
    sTestName.push_back("Test of the class CDataItem                        - ");
    
    pfunctTest[nTaskIndex++] = InputSMLMsg;
    sTestName.push_back("Input SML messages and convert them to SECS format - ");
    
    pfunctTest[nTaskIndex++] = InputSECSMsg;
    sTestName.push_back("Input SECS messages and convert them to SML format - ");

    nTaskIndex++;
    sTestName.push_back("Implement all                                      - ");

    sTestName.push_back("QUIT if Task digit index is equal to 0 or is great than ");
    nTaskCount = nTaskIndex;

    do 
    {
        outputFuncs(sTestName);

        cout << "\nType Task digit index to test :";
        cin >> nTaskIndex;

        if (nTaskIndex == nTaskCount)
        {
            for (int i = 0; i < nTaskCount - 1; i++)
            {
                pfunctTest[i]();
                cout << "\n------------------------------------------------\n";
            }
        }
        else if (nTaskIndex && nTaskIndex < nTaskCount)
        {
            pfunctTest[nTaskIndex - 1]();
            cout << "\n---------------------------------------------------\n\n";
        }
    }
    while (nTaskIndex && nTaskIndex <= nTaskCount);

    cout << "*** THE END ***" << endl;
//    cin.clear();
    return 0;
}

void outputFuncs(std::vector<std::string>& sTestName)
{
    int nTaskCount = sTestName.size();

    cout << "   TEST FUNCTIONS" << endl;
    for (int i = 0; i < nTaskCount; i++)
    {
        cout << sTestName[i].c_str() << i + 1 << endl;
    }
}



int BufferAccess()
{
    unsigned long nlBufferStartAddress = 0x0052ec11;  //0x005bcc11;
    unsigned long nBufAddressStepIncreaseValue = 0x1000;
    int nSteps = 10;
    char cHex[20];

    cout << "\n* * * * * * * * * * * * * * * * * * * * * * * * * * *" << endl;
    cout <<   "*   Test of the Buffer Access                       *\n" << endl;

    sprintf(cHex, "0x%08x ", nlBufferStartAddress);
    cout << "* Buffer start address: " << cHex << endl;

    sprintf(cHex, "0x%08x ", nBufAddressStepIncreaseValue);
    cout << "* Address grow up by:   " << cHex<< endl;

    cout << "* Number of steps : " << nSteps << endl << endl;
    SECS_BYTE* pBufferAddress = (SECS_BYTE*)nlBufferStartAddress;
    int iRet = TestAccessBuffer(pBufferAddress, nSteps, nBufAddressStepIncreaseValue);

    cout << "Test of the Buffer Access is finished" << endl;
    cout << "\n* * * * * * * * * * * * * * * * * * * * * * * * * * *";// << endl;

    cin.get();
//    cin.clear();
    return true;
}


///////////////////////////////////////////////////////////////////////////////
//  int TestAccessBuffer(const SECS_BYTE* pBeginAddress,
//                       int nSteps,
//                       int nStepValue)
//
//  Description:		Convert messages from SML to SECS format.
//
//  Arguments:  IN      const SECS_BYTE* pBeginAddress -
//                      A pointer to a buffer of the assumed SECS Message buffer.
//
//                      int nSteps -
//                      The of SECS Message buffers.
//
//                      int nStepValue -
//                      The step to get next SECS Message buffer.
//
//              OUT		N/A
//
//  Return Value:		int: An index of exception level:
//                      0 - Successful Access,
//                      1 - Known Exception is occured,
//                      2 - Unknown Exception is occured,
//
//  Comments:			N/A
//
///////////////////////////////////////////////////////////////////////////////
//  Date:           January 15, 2004
///////////////////////////////////////////////////////////////////////////////
int TestAccessBuffer(const SECS_BYTE* pBeginAddress,
                     int nSteps,
                     unsigned long nStepValue)
{
    int aExceptions[10] = { 0 };
    int nExceptionLevel = 0;        // the highest exception level

    SECS_BYTE* pBuffer = (SECS_BYTE*)pBeginAddress;
    SECS_LENGTH nLength = 1000;
    int i = 0;
    for (i = 1; i <= nSteps; i++)
    {
        cout << "*** TEST:  Step: " << i << endl;
        pBuffer += nStepValue;
        try
        {
            char cHex[20];
            sprintf(cHex, "0x%08x ", pBuffer);
            cout << "=== Buffer address: " << cHex << "===  Step: " << i << endl;
            
            CSECSMsg  testSECSMsg(pBuffer, nLength);
            cout << "=== CSECSMsg  object is created. Length: ); = " << nLength << endl;
            
            SECS_TICKET nTicket = testSECSMsg.GetTicket();
            cout << "===  nTicket = " << nTicket  << endl;
            
            SECS_BYTE nS = testSECSMsg.GetStream();
            cout << "=== Stream = " << nS << endl;

            SECS_BYTE nF = testSECSMsg.GetFunction();
            cout << "=== Function = " << nF << endl;

            SECS_COUNT nCount = testSECSMsg.GetDataItemFirstValue(SEMI_L);
            cout << "=== Count = " << nCount << endl;

            SECS_U4  nVal;
            SECS_COUNT nCount2 = testSECSMsg.GetDataItemNextValue(SEMI_U4,&nVal);
            cout << "=== Count2 = " << nCount2 << endl;

            SECS_COUNT nCount3 = testSECSMsg.GetDataItemNextValue(SEMI_U4,&nVal);
            cout << "=== Count3 = " << nCount3 << endl;

            cout << "=== testSECSMsg.PrepareResponseBuffer(); = " << endl;
            testSECSMsg.PrepareResponseBuffer();
            nVal = 111;
            cout << "=== testSECSMsg.AddFirstDataItem(SEMI_L,NULL, 2); = " << endl;
            testSECSMsg.AddFirstDataItem(SEMI_L, NULL, 2);
            cout << "=== testSECSMsg.AddNextDataItem(SEMI_U4,&nVal, 1); = " << endl;
            testSECSMsg.AddNextDataItem(SEMI_U4, &nVal, 1);
            cout << "=== testSECSMsg.AddNextDataItem(SEMI_U4,&nVal, 1); = " << endl;
            testSECSMsg.AddNextDataItem(SEMI_U4, &nVal, 1);

            cout << "* Successful Access * " << endl << endl;
        }
        catch(SECSError::SECS_error& E)
        {
            aExceptions[4] ++;
            cout << "*** Known EXCEPTION *** " << endl;
            cout << "***      " << E.ExDescription() << endl << endl;
            if (nExceptionLevel < 1)
                nExceptionLevel = 1;
        }
        catch(...)
        {
            aExceptions[9] ++;
            cout << "*** Unknown EXCEPTION  *** " << endl << endl;
            char cHex[20];
            sprintf(cHex, "0x%08x ", pBuffer);
            cout << "*** Buffer: " << cHex << endl;
            if (nExceptionLevel< 2)
                nExceptionLevel = 2;
        }
   }

    return nExceptionLevel;
}



int TestDI01()
{
    CDataItem diItem;
    unsigned int uiValue = 11;
    diItem.SetFirstValue(SEMI_U4, &uiValue, 1);

    uiValue = 0;
    diItem.GetFirstValue(SEMI_U4, &uiValue);

    int a = 0;

    return 0;
}


int TestDI()
{
  //  std::list<CDataItem> lst;
    cout << "\n* * * * * * * * * * * * * * * * * * * * * * * * * * *" << endl;
    cout <<   "*   Test of of the class CDataItem                  *\n" << endl;

    CDataItem diItem;

    SECS_POSITION pBufPos = NULL;
    SECS_BYTE nLB = 0;
    SECS_LENGTH uidiValueLength = 0;

    diItem.SetFirstValue(SEMI_L, NULL, 7);
        unsigned int uiCode = 1157;
        const char* pszText = "PRD/New user def code 1157";
        diItem.SetNextValue(SEMI_L, NULL, 4);
            diItem.SetNextValue(SEMI_U4, &uiCode, 1);
            diItem.SetNextValue(SEMI_A, pszText, strlen(pszText));
            uiCode = 1158;
            diItem.SetNextValue(SEMI_U4, &uiCode, 1);
            uiCode = 1159;
            diItem.SetNextValue(SEMI_U4, &uiCode, 1);

        uiCode = 1024;
        pszText = "PRD/New user def code 1024";
        diItem.SetNextValue(SEMI_L, NULL, 2);
            diItem.SetNextValue(SEMI_U4, &uiCode, 1);
            diItem.SetNextValue(SEMI_A, pszText, strlen(pszText));

        const char* pszTextCol = "ColNum";
        unsigned int uiColNum = 2;
        diItem.SetNextValue(SEMI_A, pszTextCol, strlen(pszTextCol));
        diItem.SetNextValue(SEMI_U4, &uiColNum, 1);

        const char* pszTextRow = "RowNum";
        unsigned int uiRowNum = 2;
        diItem.SetNextValue(SEMI_A, pszTextRow, strlen(pszTextRow));
        diItem.SetNextValue(SEMI_U4, &uiRowNum, 1);

        diItem.SetNextValue(SEMI_L, NULL, 2);
            diItem.SetNextValue(SEMI_L, NULL, 2);
                diItem.SetNextValue(SEMI_A, pszTextCol, strlen(pszTextCol));
                diItem.SetNextValue(SEMI_U4, &uiColNum, 1);
            diItem.SetNextValue(SEMI_L, NULL, 2);
                diItem.SetNextValue(SEMI_A, pszTextRow, strlen(pszTextRow));
                diItem.SetNextValue(SEMI_U4, &uiRowNum, 1);

    try
    {
        cout << "\n\tNext test started\n"  << endl;
        CDataItem::Validate(diItem);

        pBufPos = diItem.GetBuffer();
        SECS_LENGTH uiLength = diItem.GetListLength(pBufPos);
        SECS_LENGTH uiActualLength = diItem.GetActualLength();

        diItem.SetBeginforGetValue();
        diItem.skipDataItem(1);

        unsigned int uiValue;
        eSEMISecsType semiSecsTypeDI = diItem.GetDataType();
        SECS_COUNT nCountL = diItem.GetFirstValue(semiSecsTypeDI);

        semiSecsTypeDI = diItem.GetCurDataType();
        nCountL = diItem.GetNextValue(semiSecsTypeDI);
       
        diItem.skipDataItem(3);
        eSEMISecsType semiSecsType = diItem.GetCurDataType();
        SECS_COUNT nCountV = diItem.GetNextValue(semiSecsType, &uiValue);

        semiSecsType = diItem.GetCurDataType();
        SECS_COUNT nCount = diItem.GetCurCount();
        nCountL = diItem.GetNextValue(semiSecsTypeDI);

        SECS_LENGTH uiLengthV = diItem.GetCurDataLength();
        semiSecsType = diItem.GetCurDataType();
        nCountV = diItem.GetNextValue(semiSecsType, &uiValue);

        semiSecsTypeDI = diItem.GetDataType();
        nCountL = diItem.GetFirstValue(semiSecsTypeDI);
        diItem.skipDataItem(3);
        {
            eSEMISecsType semiSecsType = diItem.GetCurDataType();
            SECS_COUNT nCount = diItem.GetCurCount();
            SECS_LENGTH uiLengthV = diItem.GetCurDataLength();
            SECS_COUNT nCountV = diItem.GetNextValueEx(semiSecsType, &uiValue,
                1); // 4  error
        }
        cout << "\n\tNext test ended\n"  << endl;
    }
    catch(SECSError::no_data_item& excS)
    {
        cout << excS.ExBaseDescription() << excS.ExDescription() << endl;
    }
    catch (SECSError::SECS_error& excS)
    {
        cout << excS.ExBaseDescription() << excS.ExDescription() << endl;
    }
    catch(...)
    {
        int i = 0;
    }

    cout << "\n* * * * * *  End of Test 2  * * * * * * * * * * * *";// << endl;
    return 0;
}


//  Input SML messages from files and convert them to SECS format.\n";
int InputSMLMsg()
{
    cout << "Convert SML messages from SML to SECS format.\n" << endl;

    cout << "* Attention." <<endl;
    cout << "*  File " << SML_MSG_LIST_FILE 
         << " has to contain a names of files with SML messages\n";
    cout << "*  Every file name holds one line. Blank line means the end of list" << endl;

    // SML
    // Generate  File Name for list of the original SML message files
    char* pszSML_Directory = new char[nFile_Name_Length];
    strcpy(pszSML_Directory, SML_DIR_SOURCE);
    //  ...
    char szSML_File_List[nFile_Name_Length];
    strcpy(szSML_File_List, pszSML_Directory);
    strcat(szSML_File_List, SML_MSG_LIST_FILE);
    //
    FILE* fSML_File_List = NULL;
    if ( !(fSML_File_List = fopen(szSML_File_List, "rt")) )
    {
        cout << "File " << szSML_File_List << " can not found\n" << endl;
        delete[] pszSML_Directory;
        return 1;
    }
    
    // SECS
    // Generate  File Name for list of SECS message files
    char* pszSECS_Directory = new char[nFile_Name_Length];
    strcpy(pszSECS_Directory, SECS_DIR_DESTINATION);
    char szSECS_File_List[nFile_Name_Length];
    strcpy(szSECS_File_List, pszSECS_Directory);
    strcat(szSECS_File_List, SECS_MSG_LIST_FILE);
    //  ...
    FILE* fSECS_File_List = NULL;
    if ( !(fSECS_File_List = fopen(szSECS_File_List, "wt")) )
    {
        cout << "File " << szSML_File_List << " can not opened\n";
        delete[] pszSML_Directory;  delete[] pszSECS_Directory;
        return 2;
    }

    ConvertSMLtoSECS(pszSML_Directory, fSML_File_List,
                     pszSECS_Directory, fSECS_File_List);

    fclose(fSML_File_List);         fclose(fSECS_File_List);

    cout << "\n\n The correct SECS messages are placed in folder \'" 
         << pszSECS_Directory << "\'" << endl;
    cout << "\n... END ...\n" << endl;
    cout << "\n... Press any key to continue. ...\n" << endl;
    cin.get();
    //cin.clear();
    
    delete[] pszSML_Directory;      delete[] pszSECS_Directory;
    return 0;
}

//  cout << "Convert SECS messages from SECS to SML format.\n";
int InputSECSMsg()
{
    cout << "Convert SECS messages from SECS to SML format.\n";
    cout << "File " SECS_MSG_LIST_FILE
         << " has to contain a names of files with SECS messages\n";

    // SML
    // Generate  File Name for list of the original SECS message files
    char* pszSECS_Directory = new char[nFile_Name_Length];
    strcpy(pszSECS_Directory, SECS_DIR_SOURCE);
    //  ...
    char szSECS_File_List[nFile_Name_Length];
    strcpy(szSECS_File_List, pszSECS_Directory);
    strcat(szSECS_File_List, "SECS_File_List.txt");
    //
    FILE* fSECS_File_List = NULL;
    if ( !(fSECS_File_List = fopen(szSECS_File_List, "rt")) )
    {
        cout << "File " << szSECS_File_List << " can not found\n" << endl;
        delete[] pszSECS_Directory;
        return 1;
    }

    // SML
    // Generate  File Name for list of SML message files
    char* pszSML_Directory = new char[nFile_Name_Length];
    strcpy(pszSML_Directory, SML_DIR_DESTINATION);
    char szSML_File_List[nFile_Name_Length];
    strcpy(szSML_File_List, pszSML_Directory);
    strcat(szSML_File_List, "SML_File_List.txt");
    //  ...
    FILE* fSML_File_List = NULL;
    if ( !(fSML_File_List = fopen(szSML_File_List, "wt")) )
    {
        cout << "File " << szSML_File_List << " can not opened\n" << endl;
        delete[] pszSECS_Directory;  delete[] pszSML_Directory;
        return 2;
    }

    ConvertSECStoSML(pszSML_Directory, fSML_File_List,
                     pszSECS_Directory, fSECS_File_List);

    fclose(fSML_File_List);         fclose(fSECS_File_List);

    cout << "\n\n The SML messages are placed in folder \'" 
         << pszSML_Directory << "\'" << endl;
    cout << "\n... END ...\n" << endl;
    cout << "\n... Press any key to continue. ...\n" << endl;
    cin.get();
//cin.clear();
    
    delete[] pszSML_Directory;      delete[] pszSECS_Directory;
    return 0;
}


///////////////////////////////////////////////////////////////////////////////
//  int ConvertSMLtoSECS(const char* pszSML_Directory,
//                       FILE* fSML_File_List,
//                       const char* pszSECS_Directory,
//                       FILE* fSECS_File_List)
//
//  Description:		Convert messages from SML to SECS format.
//
//  Arguments:  IN      const char* pszSML_Directory -
//                      Pointer to a character buffer of the name of Directory
//                      with SML messages
//
//                      FILE* fSML_File_List -
//                      Pointer to FILE structure. Associated file contains 
//                      the list of the files which hold SML messages.
//
//                      const char* pszSECS_Directory -
//                      Pointer to a character buffer of the name of Directory
//                      with SECS messages
//
//                      FILE* fSECS_File_List -
//                      Pointer to FILE structure. Associated file contains 
//                      the list of the files which will hold obtained SECS 
//                      messages.
//
//              OUT		N/A
//
//  Return Value:		long: file size
//
//  Comments:			Convert messages from SML to SECS format.
//
///////////////////////////////////////////////////////////////////////////////
//  Date:           Junary 15, 2004
///////////////////////////////////////////////////////////////////////////////
int ConvertSMLtoSECS(const char* pszSML_Directory,
                     FILE* fSML_File_List,
                     const char* pszSECS_Directory,
                     FILE* fSECS_File_List)
{
    cout << "Convert SML ->SECS is started.\n";

    SECS_LENGTH lMsgMaxLength = 10*1024;    //256;
	SECS_BYTE* pSendingMesgBuffer = new SECS_BYTE[lMsgMaxLength];
    memset(pSendingMesgBuffer, 0, lMsgMaxLength);

    char* pszSML_in_File_Name = new char[nFile_Name_Length];
    char* pszSML_in_File_Full_Name = new char[nFile_Name_Length];
    char* pszSECS_out_File_Name = new char[nFile_Name_Length];
    char* pszSECS_out_File_Full_Name = new char[nFile_Name_Length];
    bool bException = false;
    
    std::list<std::string> lstFileNames;
    std::list<bool> lstTestResults;
    int nCount_ErrorSMLs = 0;
    int nCount_CorrectSMLs = 0;
    while ( fgets(pszSML_in_File_Name, nFile_Name_Length, fSML_File_List) )
    {
        char* pChar = strrchr(pszSML_in_File_Name, '\r');
        if( pChar )
            *pChar = '\0';
        pChar = strrchr(pszSML_in_File_Name, '\n');
        if( pChar )
            *pChar = '\0';

        int nLen = strlen(pszSML_in_File_Name);
        if ( nLen <= 0)
            break;

        // Read the SML message from "SMLmsg.txt" file
        // File open
        FILE* fSML_in;
        sprintf(pszSML_in_File_Full_Name, "%s%s", pszSML_Directory, pszSML_in_File_Name);

        if ( !(fSML_in = fopen(pszSML_in_File_Full_Name, "rt")) )
        {
            cout << "File " << pszSML_in_File_Full_Name << " can not found\n";
            break;
        }
        cout << "\nFile \'" << pszSML_in_File_Full_Name << "\' is found\n";
        // Create buffer for SML message text
        long bufSize = GetFileSize(fSML_in);
        if ( bufSize <= 0)
            break;
        char* pfSML = new char[bufSize + 1];
        // Read SML message from file
        ReadSML(fSML_in, pfSML, bufSize);
        lstFileNames.push_back(pszSML_in_File_Full_Name);
        fclose(fSML_in);
        //

        // Display the read SML message
        cout << "\nReceived SML Message:\n";
        cout << pfSML << endl;  //"\n";
        // Validity check of SML message
        try
        {
            CSMLMsg::ValiditySMLMsg(pfSML);
            //              throw(SECSError::SML_stream_error,
            //                    SECSError::SML_function_error,
            //                    SECSError::SML_unknown_type_error,
            //                    SECSError::SML_list_count_error,
            //                    SECSError::SML_item_count_error,
            //                    SECSError::SML_item_value_error,
            //                    SECSError::SML_convert_from_SECS_error)
            cout << "SML Message is right. " << endl;
            nCount_CorrectSMLs ++;
            lstTestResults.push_back(true);
        }
        catch (SECSError::SML_error& E)
        {
            nCount_ErrorSMLs ++;
            lstTestResults.push_back(false);

            cout << E.ExBaseDescription() << E.ExDescription() << 
                    E.ExAdditionalDescription() << endl;
            delete[] pfSML;
            //cin.clear();
            cin.get(); //getchar();
            //cin.clear();
            bException = true;
        }
        if (bException)
        {
            bException = false;
            continue;
        }

        SECS_BYTE Stream   = CSMLMsg::GetStream(pfSML);
        SECS_BYTE Function = CSMLMsg::GetFunction(pfSML);
        SECS_BIT  WBit     = CSMLMsg::GetWBit(pfSML);
        cout << "*** SML Message Type : S" <<(int)Stream << 
                    "F"<<(int)Function<< " " << ((WBit)?"W":" ") << endl;

        CSECSMsg* pSECSMsg = NULL;
        // Create CSMLMsg object by read SML message text
        try
        {
            CSMLMsg aSMLMsg(pfSML, pSendingMesgBuffer, lMsgMaxLength);
            delete[] pfSML;

            // Create CSECSMsg object by SML message through CSMLMsg object
            pSECSMsg = aSMLMsg.GetSECSMessage();
        
            // Write obtained SECS Message into the file
            GenerateOutputFileName(pszSML_in_File_Name, 
                                   pszSECS_out_File_Name, 
                                   SECS_FILE_MSG_EXT);
            // File open
            FILE* fSECS_out;
            sprintf(pszSECS_out_File_Full_Name, "%s%s", 
                    pszSECS_Directory, pszSECS_out_File_Name);
            if ( !(fSECS_out = fopen(pszSECS_out_File_Full_Name, "wb")) )
            {
                cout << "File " << pszSECS_out_File_Full_Name << " can not opened\n";
                break;
            }
        
            WriteSECS(fSECS_out, pSECSMsg);
        
            fclose(fSECS_out);

            fprintf(fSECS_File_List, "%s\n", pszSECS_out_File_Name);

            // Test SML message
            cout << "\nResult SML Message:\n";

            TestSML(pSECSMsg);
        }
        catch (SECSError::SML_error& E)
        {
            delete[] pfSML;
            cout << E.ExBaseDescription() << E.ExDescription() << 
                    E.ExAdditionalDescription() << endl;
            //cin.clear();
            cin.get(); //getchar();
            //cin.clear();
        }
    }

    size_t uiCount = lstFileNames.size();
    if (uiCount)
    {
        cout << "\nThe following " << uiCount << " files are tested :" << endl;
        std :: list<std::string>::const_iterator it_FN = lstFileNames.begin();
        std :: list<bool>::const_iterator it_Res = lstTestResults.begin();
        //for (it = lstFileNames.begin(); it != lstFileNames.end(); it++)
        for (size_t ui = 0; ui < uiCount; ui++)
        {
            if (*it_Res)
                cout << "    Correct SML: ";// << *it << endl;
            else
                cout << "  Incorrect SML: ";// << *it << endl;

            cout << " " << *it_FN << endl;
            it_FN ++;
            it_Res ++;
        }
        cout << "\n  Incorrect SML message count is: " << nCount_ErrorSMLs << endl;
        cout <<   "    Correct SML message count is: " << nCount_CorrectSMLs << endl;
    }
    else
    {
        cout << "\nNo files are tested." << endl;
        cout << "The testing file list is empty." << endl;
    }
    delete[] pszSML_in_File_Name;     delete[] pszSML_in_File_Full_Name;
    delete[] pszSECS_out_File_Name;   delete[] pszSECS_out_File_Full_Name;

    delete[] pSendingMesgBuffer;

	return 0;
}

///////////////////////////////////////////////////////////////////////////////
//	long GetFileSize(FILE* stream)
//
//  Description:		Get file size.
//
//  Arguments:  IN		stream -
//                      Pointer to FILE structure 
//
//              OUT		N/A
//
//  Return Value:		long: file size
//
//  Comments:			N/A
//
///////////////////////////////////////////////////////////////////////////////
//  Date:           January 15, 2004
//
///////////////////////////////////////////////////////////////////////////////
long GetFileSize(FILE* stream)
{
    long lCurrentPos = ftell(stream);
    // Get File size
    long FileSize = -1;
    if ( fseek(stream, 0L, SEEK_END) == 0 )
    {
        FileSize = ftell(stream);
        fseek(stream, lCurrentPos, SEEK_SET);
    }

    return FileSize;
}

///////////////////////////////////////////////////////////////////////////////
//	void ReadSML(FILE* fSML, char*& pfSML)
//
//  Description:		Read the SML message from text file
//
//  Arguments:  IN		FILE* fSML -
//						A pointer to the file which contains SML Message.
//
//              OUT		char*& pfSML -
//                      The pointer to the character buffer for SML message. 
//
//  Return Value:		N/A
//
//  Comments:			N/A
//
///////////////////////////////////////////////////////////////////////////////
//  Date:           January 12, 2004
//
///////////////////////////////////////////////////////////////////////////////
void ReadSML(FILE* fSML, char* pfSML, long bufSize)
{
    // Read SML message from file
    char* pCurSMLSymbol = pfSML;
    long iL = 0; 
    for (iL=0L; iL < bufSize; iL++)
    {
        if ( fscanf(fSML, "%c", pCurSMLSymbol) == EOF)
            break;
        pCurSMLSymbol++;
    }
    *pCurSMLSymbol = '\0';
}

// Form a name of the output SECS Message file
void GenerateOutputFileName(const char* pszSML_in_File_Name,
                            char* pszSECS_out_File_Name,
                            const char* pFileType)
{
        // Form a name of the output SECS Message file
        strcpy(pszSECS_out_File_Name, pszSML_in_File_Name);
        char* pDot = strchr(pszSECS_out_File_Name, '.');
        if ( pDot )
            strcpy(pDot + 1, pFileType);   //"scs");
        else
        {
            strcat(pszSECS_out_File_Name, ".");
            strcat(pszSECS_out_File_Name, pFileType);
        }
}

///////////////////////////////////////////////////////////////////////////////
//	void WriteSECS(FILE* fSECS_out,
//                 const CSECSMsg* pSECSMsg)
//
//  Description:		Write SECS Message into the binary file
//
//  Arguments:  IN		FILE* fSECS_out -
//						A pointer to the file which will contain SECS Message.
//
//                      const CSECSMsg* pSECSMsg -
//						A pointer to the CSECSMsg object.
//
//              OUT		N/A
//
//  Return Value:		N/A
//
//  Comments:			N/A
//
///////////////////////////////////////////////////////////////////////////////
//  Date:           January 12, 2004
//
///////////////////////////////////////////////////////////////////////////////
void WriteSECS(FILE* fSECS_out, 
               const CSECSMsg* pSECSMsg)
{
    // Write obtained SECS Message into the file
    SECS_LENGTH SECSBufferLength = pSECSMsg->GetLength();
    SECS_BYTE* pSECSBuffer = pSECSMsg->GetBuffer();
    
    // Write SECS Message into the file
    fwrite(pSECSBuffer, sizeof(SECS_BYTE), SECSBufferLength, fSECS_out);
}


////////////////////////////////////////////////////////////////////////////////
//  void    TestSML(CSECSMsg* pSECSMsg)
//
//  Description:        Get SML message by SECS message
//                      (Get CSMLMsg object by pointer to a CSECSMsg object.
//
//  Arguments:  IN		CSECSMsg* pSECSMsg -
//						A pointer to CSECSMsc object which holds SECS Message.
//
//              OUT		N/A
//
//  Return Value:		N/A
//
//  Comments:			This function creates a new CSMLMsg object by pointer
//                      to CSECSMsg object, gets pointer to its SML message
//                      character buffer and display this SML message text.
//
////////////////////////////////////////////////////////////////////////////////
void    TestSML(CSECSMsg* pSECSMsg)
{
/*
    SECS_LENGTH nBufferMaxLength = pSECSMsg->GetBufferMaxLength();
    SECS_LENGTH nLength = pSECSMsg->GetLength();
    SECS_BYTE   nStream = pSECSMsg->GetStream();
    SECS_BYTE   nFunction = pSECSMsg->GetFunction();
    SECS_BIT    WBit = pSECSMsg->GetWBit();
    SECS_WORD   wDeviceId = pSECSMsg->GetDeviceId();

*/

    // Create CSMLMsg object by pointer to the given CSECSMsg object 
    CSMLMsg aSMLMsg(pSECSMsg);
    
    // Get SML message from created CSMLMsg object
    char* pSML = aSMLMsg.GetSMLMessage();

    cout << pSML << "\n";
}


///////////////////////////////////////////////////////////////////////////////
//  int ConvertSECStoSML(const char* pszSML_Directory,
//                       FILE* fSML_File_List,
//                       const char* pszSECS_Directory,
//                       FILE* fSECS_File_List)
//
//  Description:		Convert messages from SECS to SML format.
//
//  Arguments:  IN      const char* pszSML_Directory -
//                      Pointer to a character buffer of the name of Directory
//                      with SML messages
//
//                      FILE* fSML_File_List -
//                      Pointer to FILE structure. Associated file contains 
//                      the list of the files which hold SML messages.
//
//                      const char* pszSECS_Directory -
//                      Pointer to a character buffer of the name of Directory
//                      with SECS messages
//
//                      FILE* fSECS_File_List -
//                      Pointer to FILE structure. Associated file contains 
//                      the list of the files which will hold obtained SECS 
//                      messages.
//
//              OUT		N/A
//
//  Return Value:		long: file size
//
//  Comments:			Convert messages from SML to SECS format.
//
///////////////////////////////////////////////////////////////////////////////
//  Date:           January 15, 2004
///////////////////////////////////////////////////////////////////////////////
int ConvertSECStoSML(const char* pszSML_Directory,
                     FILE* fSML_File_List,
                     const char* pszSECS_Directory,
                     FILE* fSECS_File_List)
{
    cout << "Convert SECS messages from SECS to SML format.\n";

    char* pszSECS_in_File_Name = new char[nFile_Name_Length];
    char* pszSECS_in_File_Full_Name = new char[nFile_Name_Length];
    char* pszSML_out_File_Name = new char[nFile_Name_Length];
    char* pszSML_out_File_Full_Name = new char[nFile_Name_Length];

    while ( fgets(pszSECS_in_File_Name, nFile_Name_Length, fSECS_File_List) )
    {
        int nLen = strlen(pszSECS_in_File_Name);
        if ( nLen <= 1)
            break;
        if ( pszSECS_in_File_Name[nLen - 1] == '\n' )
            pszSECS_in_File_Name[nLen - 1] = '\0';

        // Read the SECS message from ".scs" file
        // File open
        FILE* fSECS_in;
        sprintf(pszSECS_in_File_Full_Name, "%s%s", 
                            pszSECS_Directory, pszSECS_in_File_Name);

        if ( !(fSECS_in = fopen(pszSECS_in_File_Full_Name, "rb")) )
        {
            cout << "File " << pszSECS_in_File_Full_Name << " can not found\n" << endl;
            break;
        }
        cout << "\nFile \'" << pszSECS_in_File_Full_Name << "\' is found\n" << endl;;
        // Create buffer for SECS message
        SECS_LENGTH bufSize = GetFileSize(fSECS_in);
        if ( bufSize <= 0)
            break;
        SECS_BYTE* pReceivedMesgBuffer = new SECS_BYTE[bufSize];
        memset(pReceivedMesgBuffer, 0, bufSize );

        // Read SECS message from file
        fread(pReceivedMesgBuffer, bufSize, 1, fSECS_in);
        fclose(fSECS_in);
        //

        // Display the read SML message
        cout << "Received SECS Message (bufSize = " << bufSize << ")" << endl;;
        DisplaySECSMsg(bufSize, pReceivedMesgBuffer);
        cout << endl;

        try
        {
                CSECSMsg::ValidityMsg(pReceivedMesgBuffer,bufSize);
            //        throw(SECSError::empty_message_error,
            //              SECSError::invalid_message_error,
            //              SECSError::stream_error,
            //              SECSError::function_error,
            //              SECSError::list_count_error,
            //              SECSError::message_item_error);
        }
        /*
        catch(SECSError::empty_message_error)
        {
            cout << "*** SECSError::empty_message_error" << endl << endl;
        }
        catch(SECSError::invalid_message_error)
        {
            cout << "*** SECSError::invalid_message_error" << endl << endl;
        }
        catch(SECSError::stream_error)
        {
            cout << "*** SECSError::stream_error" << endl << endl;
        }
        catch(SECSError::function_error)
        {
            cout << "*** SECSError::function_error" << endl << endl;
        }
        catch(SECSError::list_count_error)
        {
            cout << "*** SECSError::list_count_error" << endl << endl;
        }
        catch(SECSError::message_overflow_error)
        {
            cout << "*** SECSError::message_overflow_error" << endl << endl;
        }
        */
        catch(SECSError::SECS_error& E)
        {
            cout << "*** SECS_error" << endl;
            cout << "*** SECS_error" << E.ExDescription() << endl;
        }

        // Create CSECSMsg object by read SECS message
        CSECSMsg aSECSMsg(pReceivedMesgBuffer, bufSize);
        try
        {
            CSECSMsg aSECSMsg_1(pReceivedMesgBuffer, bufSize);
            CSECSMsg aSECSMsg_2 = aSECSMsg_1;
            CSECSMsg aSECSMsg = aSECSMsg_1;
            aSECSMsg = aSECSMsg_2;
        }
        catch(SECSError::SECS_error& E)
        {
            cout << "*** Exception: " << endl;
            cout << E.ExBaseDescription() << E.ExDescription() << endl;
        }
        catch(...)
        {
            cout << "*** Unknown exception " << endl;
        }
        
        // Decode Data Items as String
        cout << "*** Trace  Before DecodeItemsToString(&aSECSMsg);" << endl;
        try
        {
            DecodeItemsToString(&aSECSMsg);
            cout << "*** Trace  After DecodeItemsToString(&aSECSMsg);" << endl;
        }
        catch(SECSError::SECS_error& E)
        {
            cout << E.ExBaseDescription() << E.ExDescription() << endl;
        }
        catch(SECSError::SML_error& E)
        {
            cout << E.ExBaseDescription() << E.ExDescription() 
                 << E.ExAdditionalDescription() << endl;
        }
        catch(...)
        {
            cout << "*** Trace  catch(...)  due to DecodeItemsToString" << endl;
        }

        // Create CSMLMsg object by SECS message through CSECSMsg object
        CSMLMsg aSMLMsg(&aSECSMsg);

        // Write obtained SML Message into the file
        GenerateOutputFileName(pszSECS_in_File_Name,
                               pszSML_out_File_Name,
                               SML_FILE_MSG_EXT);
        // File open
        FILE* fSML_out;
        sprintf(pszSML_out_File_Full_Name, "%s%s", 
                            pszSML_Directory, pszSML_out_File_Name);
        if ( !(fSML_out = fopen(pszSML_out_File_Full_Name, "wt")) )
        {
            cout << "File " << pszSML_out_File_Full_Name << " can not opened\n";
            break;
        }

        WriteSML(fSML_out, &aSMLMsg);
        fclose(fSML_out);

        fprintf(fSML_File_List, "%s\n", pszSML_out_File_Name);

        // Test SML message
        cout << "\nResult SECS Message:\n";

        TestSECS(&aSMLMsg);
        cout << endl;
        delete[] pReceivedMesgBuffer;
    }
    delete[] pszSECS_in_File_Name;   delete[] pszSECS_in_File_Full_Name;
    delete[] pszSML_out_File_Name;   delete[] pszSML_out_File_Full_Name;

	return 0;
}

///////////////////////////////////////////////////////////////////////////////
//	void WriteSML(FILE* fSML_out, 
//                const CSMLMsg* pSMLMsg)
//
//  Description:		Write SML Message into the text file
//
//  Arguments:  IN		FILE* fSML_out -
//						A pointer to the file which will contain SML Message.
//
//                      const CSMLMsg* pSMLMsg -
//						A pointer to the CSMLMsg object.
//
//              OUT		N/A
//
//  Return Value:		N/A
//
//  Comments:			N/A
//
///////////////////////////////////////////////////////////////////////////////
//  Date:           January 15, 2004
//
///////////////////////////////////////////////////////////////////////////////
void WriteSML(FILE* fSML_out,
              CSMLMsg* pSMLMsg)
{
    // Write obtained SML Message into the file
    char* pSML = pSMLMsg->GetSMLMessage();
    // Write SML Message into the file
    fprintf(fSML_out, "%s", pSML);
}

///////////////////////////////////////////////////////////////////////////////
//	void TestSECS(CSMLMsg& secsMsg2)
//
//  Description:		Creates SML Message by given SECS Message.
//
//  Arguments:  IN		CSECSMsg& secsMsg2 -
//						A given SECS Message
//
//              OUT		N/A
//
//  Return Value:		N/A
//
//  Comments:			N/A
//
///////////////////////////////////////////////////////////////////////////////
void TestSECS(CSMLMsg* pSMLMsg)
{
    // Create CSMLMsg object by SECS message through CSECS object
    CSECSMsg aSECSMsg(pSMLMsg->GetSECSMessage());

    SECS_LENGTH nBufferMaxLength = aSECSMsg.GetBufferMaxLength();
    SECS_LENGTH nLength = aSECSMsg.GetLength();
    SECS_BYTE*  pBuffer = aSECSMsg.GetBuffer();

    SECS_BYTE   nStream = aSECSMsg.GetStream();
    SECS_BYTE   nFunction = aSECSMsg.GetFunction();
    SECS_BIT    WBit = aSECSMsg.GetWBit();
    SECS_WORD   wDeviceId = aSECSMsg.GetDeviceId();

    DisplaySECSMsg(nLength,pBuffer);
}

///////////////////////////////////////////////////////////////////////////////
//  void DisplaySECSMsg(SECS_LENGTH nLength, SECS_BYTE* pBuffer)
//
//  Description:		Display SECS message in hex format.
//
//  Arguments:  IN		SECS_LENGTH nLength - 
//                      SECS message buffer length in bytes.
//
//                      const SECS_BYTE* pBuffer -
//                      A pointer to the buffer of the given SECS Message
//
//              OUT		N/A
//
//  Return Value:		N/A
//
//  Comments:			N/A
//
///////////////////////////////////////////////////////////////////////////////
void DisplaySECSMsg(SECS_LENGTH nLength, const SECS_BYTE* pBuffer)
{
    SECS_LENGTH iByte = 0;
    SECS_BYTE* pCurPos = (SECS_BYTE*)pBuffer;
    char cHex[10];
    for (iByte = 0; iByte < nLength; iByte++)
    {
        sprintf(cHex, "%02X ", *pCurPos);
        cout << cHex;
        pCurPos++;
        if ( !((iByte + 1) % 20) )
            cout << endl;
    }
}


// Decode Data Items to String
void DecodeItemsToString(CSECSMsg* pSECSMsg)
{
    cout << "\n* Trace: into DecodeItemsToString()" << endl;

    cout << "* Trace: Detail Decoding Data Items to String" << endl;
    {
        CDataItem aDataItem;    // The alone Data Item of SECS message.
    
        bool bRetutrn = false;
        try
        {
            SECS_SIZE nSize = pSECSMsg->FillDataItem(&aDataItem);
            cout << "** Trace: SECS Date Item size : " << nSize << endl;
        }
        catch (SECSError::SECS_error& E)
        {
            cout << "** Exception: "
                 << E.ExBaseDescription() << E.ExDescription() << endl;
            bRetutrn = true;
        }

        if (bRetutrn)
            return;
    }


SECS_LENGTH lMsgMaxLength = 120*1024;
SECS_BYTE* pSendingMesgBuffer = new SECS_BYTE[lMsgMaxLength];
CSECSMsg    aSECSMsg2(0, 0, 1, pSendingMesgBuffer, lMsgMaxLength);

    CDataItem aDataItem2;   // object for all data items (sub-items) of the SECS message
    SECS_SIZE nSize = 0;
    int nStep = 10;
    for (int  nDICount = 1; ; nDICount++)
    {
        cout << "\n** Trace: Data Item number: " << nDICount << endl;
        if ( nDICount % nStep == 0 )
        {
            cout << "*** PAUSE.  Pause by 10th Data Item. Press  ENTER to continue" << endl;
            cin .get();
            //cin.clear();
        }
        
        SECS_SIZE nSize2 = 0;
        bool bBreak = false;
        try
        {
            nSize2 = pSECSMsg->GetCurDataItem(&aDataItem2);
        }
        catch (SECSError::no_data_item& E)
        {
            // There is Exception if nSize2 > 0.
            if (nSize2)
            {
                cout << "** Exception: "
                     << E.ExBaseDescription() << E.ExDescription() << endl;
            }
            bBreak = true;
        }
        catch (SECSError::SECS_error& E)
        {
            cout << "*** Exception: " << E.ExBaseDescription() << E.ExDescription() << endl;
		    bBreak = true;
        }
        catch(...)
        {
            cout << "*** Exception  (unknown)" << endl;
            cin .get(); //getchar();
            //cin.clear();
        }
        if (bBreak)
            break;

        cout << "** Trace: Data Item size: " << nSize2 << endl;
        
        // output current data item buffer
        cout << "** Trace: Data Item buffer: " << endl;
        SECS_BYTE* pBuffer2 = new unsigned char [nSize2 + 1];
        memset(pBuffer2, 0, nSize2 + 1);
        memcpy(pBuffer2, aDataItem2.GetBuffer(), nSize2);
        pBuffer2[nSize2] = 0x00;
        for( int i1 = 0; i1 < (int)nSize2; i1++)
        {
            char cHex[8];
            memset(cHex, 0, 8);
            sprintf(cHex, "%02X ", pBuffer2[i1]);
            cout << " " << cHex;
        }
        cout << endl;
        delete[] pBuffer2;  pBuffer2 = NULL;
        //
        
        // result size
        nSize += nSize2;
        cout << "** Trace: result size: " << nSize << endl;

        SECS_LENGTH nLength_2 = aDataItem2.GetActualLength();
        if ( nLength_2 == 0 )
            break;

        cout << "** Trace: Data Item length: " << nLength_2;    // << endl;        
        
        eSEMISecsType eType_2;
        SECS_COUNT nCount2;
        char cDelimiter = ',';
        
        std::string strValue;
        pSECSMsg->DecodeAsString(strValue, &eType_2, &nCount2, cDelimiter);
        strValue = "";

/*        
        cout << "*** Trace 030. DataItem = " << endl;        
        SECS_LENGTH nAvailableLength_2 = aDataItem2.GetAvailableLength();
*/
        eSEMISecsType eType2 = aDataItem2.GetCurDataType();
        SECS_COUNT nCount_2 = aDataItem2.GetCount();

        std::string strDataItem;
        char* szType = (char*)CSMLMsg::SecsTypetoText(eType2);        
        cout << ".      Data Item type: " << szType << endl;

        CDataItem aDataItem3;
        aDataItem3 = aDataItem2;
        CSMLMsg::ConvDItemToString(&aDataItem2, szType, strDataItem);

        std::string stringValue;
        aDataItem3.GetValueAsString(stringValue,':');

        if (!stringValue.c_str() && (stringValue.compare("invalid")==0) )
        {
            cout << "*** Trace: Invalid Value.  ";
            cout << "  " << strDataItem.c_str() << endl;
            cin.get(); //getchar();
            //cin.clear();
        }
        stringValue = "";

        // current Data Item result 
        cout << "** Trace: Data Item text: " << strDataItem.c_str() << endl;
        strDataItem = "";
    
//        eSEMISecsType eType2 = aDataItem2.GetCurDataType();
//        SECS_COUNT nCount_2 = aDataItem2.GetCount();

        // get next data item (position) in SECS message
        SECS_SIZE  nElSize = CDataItem::GetSECSTypeSize(eType2);
        unsigned char* pValue = (unsigned char*)calloc(nCount_2 + 1, nElSize);
        SECS_COUNT iRet = 0;
        if ( nDICount == 1)
            iRet = pSECSMsg->GetDataItemFirstValue(eType2, pValue);

        else 
            iRet = pSECSMsg->GetDataItemNextValue(eType2, pValue);
        free(pValue);
        pValue = NULL;


//aSECSMsg2.AddDataItem(&aDataItem3);
if ( nDICount == 1)
{
//    pSECSMsg->GetStream();
    aSECSMsg2.SetWBit(pSECSMsg->GetWBit());
    aSECSMsg2.SetStream(pSECSMsg->GetStream());
    aSECSMsg2.SetFunction(pSECSMsg->GetFunction());


/*
    //iRet = pSECSMsg->GetDataItemFirstValue(eType2, pValue);
    eSEMISecsType SEMISecsType = aDataItem3.GetDataType();
    SECS_POSITION   pos = aDataItem3.GetCurPosition();
    
    const void* pData = aDataItem3.GetValue(SEMISecsType, );
    SECS_COUNT lCount = aDataItem3.GetCount();
    aSECSMsg2.AddFirstDataItem(SEMISecsType, aDataItem3, lCount);
*/
}
/*
else 
    aSECSMsg2.AddDataItem(&aDataItem3);
    //iRet = pSECSMsg->GetDataItemNextValue(eType2, pValue);
*/

aSECSMsg2.AddDataItem(&aDataItem3);

SECS_LENGTH nLength2 = aSECSMsg2.GetLength();

TestSML(&aSECSMsg2);

        //
    }//for
 
    cout << "** Trace: END " << endl;
}


int TestDI02()
{
  //  std::list<CDataItem> lst;
    cout << "\n* * * * * * * * * * * * * * * * * * * * * * * * * * *" << endl;
    cout <<   "*   Test of of the class CDataItem                  *\n" << endl;

    list<CDataItem> lstDIRows;
    CDataItem diItem;
    unsigned int uiCode = 1185;
    const char*  pszText = "PRD/New user cdef code";

    diItem.SetFirstValue(SEMI_L, NULL, 3);
    diItem.SetNextValue(SEMI_U4, &uiCode, 1);
    diItem.SetNextValue(SEMI_A, pszText, strlen(pszText));
    diItem.SetNextValue(SEMI_U4, &uiCode, 1);

    SECS_POSITION pBufPos = NULL;
    SECS_BYTE nLB = 0;
    SECS_LENGTH uidiValueLength = 0;

    try
    {
        CDataItem diItem0;
        SECS_LENGTH uiDataLengthAll = diItem0.getAllDataLength();
        SECS_POSITION pFirstItemPos = diItem0.getFirstItemPos();
        pBufPos = pFirstItemPos;
        if (pBufPos)
        {
            SECS_LENGTH uiValuesLength = diItem0.getPosValuesLength(pFirstItemPos);

            SECS_BYTE nLBCount = diItem0.GetLengthBytesCount();
            nLB = nLBCount;
            uidiValueLength = CDataItem::GetDataValueLength(nLB, pBufPos + 1);
        }
    }
    catch (SECSError::SECS_error& E)
    {
        cout << E.ExBaseDescription() << E.ExDescription() << endl;
    }

    SECS_LENGTH uiDataLengthCal = 0;
    SECS_LENGTH uiDataLengthAll = 0;
    try
    {
        uiDataLengthAll = diItem.getAllDataLength();

        {
            SECS_POSITION pFirstItemPos = diItem.getFirstItemPos();
            pBufPos = pFirstItemPos;
            SECS_LENGTH uiDataLength = diItem.getPosValuesLength(pBufPos);
            uiDataLengthCal += uiDataLength;
            SECS_BYTE nLBCount = diItem.GetLengthBytesCount();
            nLB = nLBCount;
            uidiValueLength = CDataItem::GetDataValueLength(nLB, pBufPos + 1);
        }

        {
            SECS_POSITION pSecondItemPos = diItem.getNextItemPos();
            pBufPos = pSecondItemPos;
                SECS_LENGTH uiDataLength = diItem.getPosValuesLength(pBufPos);
                uiDataLengthCal += uiDataLength;
            SECS_BYTE nLBCount = diItem.GetLengthBytesCount();
            nLB = nLBCount;
            uidiValueLength = CDataItem::GetDataValueLength(nLB, pBufPos + 1);
        }

        {
            SECS_POSITION pThirdItemPos = diItem.getNextItemPos();
            pBufPos = pThirdItemPos;
                SECS_LENGTH uiDataLength = diItem.getPosValuesLength(pBufPos);
                uiDataLengthCal += uiDataLength;
            SECS_BYTE nLBCount = diItem.GetLengthBytesCount();
            nLB = nLBCount;
            uidiValueLength = CDataItem::GetDataValueLength(nLB, pBufPos + 1);
        }

        {  
            SECS_POSITION pFourthItemPos = diItem.getNextItemPos();
            pBufPos = pFourthItemPos;
                SECS_LENGTH uiDataLength = diItem.getPosValuesLength(pBufPos);
                uiDataLengthCal += uiDataLength;
            SECS_BYTE nLBCount = diItem.GetLengthBytesCount();
            nLB = nLBCount;
            uidiValueLength = CDataItem::GetDataValueLength(nLB, pBufPos + 1);
        }

        {  
            SECS_POSITION pFifthItemPos = diItem.getNextItemPos();
            pBufPos = pFifthItemPos;
            if (pBufPos)
            {
                SECS_LENGTH uiDataLength = diItem.getPosValuesLength(pBufPos);
                uiDataLengthCal += uiDataLength;
                SECS_BYTE nLBCount = diItem.GetLengthBytesCount();
                nLB = nLBCount;
                uidiValueLength = CDataItem::GetDataValueLength(nLB, pBufPos + 1);
            }
        }
    }
    catch(SECSError::no_data_item)
    {
        cout << "\n Data Length Cal = " << uiDataLengthCal <<
                "   Data Length All = " << uiDataLengthAll << endl;
    }
    catch (SECSError::SECS_error& E)
    {
        cout << E.ExBaseDescription() << E.ExDescription() << endl;
    }

    
    pBufPos = diItem.GetBuffer();
    SECS_LENGTH uiLength = diItem.GetListLength(pBufPos);
    
    //SECS_BYTE nLBCount = diItem.GetPosDataLBCount(pBufPos);
    SECS_BYTE nLBCount = diItem.GetLengthBytesCount();
    nLB = nLBCount;
    uidiValueLength = CDataItem::GetDataValueLength(nLB, pBufPos);

    lstDIRows.push_back(diItem);

    diItem.SetFirstValue(SEMI_L, NULL, 7);
        uiCode = 1157;
        pszText = "PRD/New user def code 1157";
        diItem.SetNextValue(SEMI_L, NULL, 4);
            diItem.SetNextValue(SEMI_U4, &uiCode, 1);
            diItem.SetNextValue(SEMI_A, pszText, strlen(pszText));
            uiCode = 1158;
            diItem.SetNextValue(SEMI_U4, &uiCode, 1);
            uiCode = 1159;
            diItem.SetNextValue(SEMI_U4, &uiCode, 1);

        uiCode = 1024;
        pszText = "PRD/New user def code 1024";
        diItem.SetNextValue(SEMI_L, NULL, 2);
            diItem.SetNextValue(SEMI_U4, &uiCode, 1);
            diItem.SetNextValue(SEMI_A, pszText, strlen(pszText));

        const char* pszTextCol = "ColNum";
        unsigned int uiColNum = 2;
        diItem.SetNextValue(SEMI_A, pszTextCol, strlen(pszTextCol));
        diItem.SetNextValue(SEMI_U4, &uiColNum, 1);

        const char* pszTextRow = "RowNum";
        unsigned int uiRowNum = 2;
        diItem.SetNextValue(SEMI_A, pszTextRow, strlen(pszTextRow));
        diItem.SetNextValue(SEMI_U4, &uiRowNum, 1);

        diItem.SetNextValue(SEMI_L, NULL, 2);
            diItem.SetNextValue(SEMI_L, NULL, 2);
                diItem.SetNextValue(SEMI_A, pszTextCol, strlen(pszTextCol));
                diItem.SetNextValue(SEMI_U4, &uiColNum, 1);
            diItem.SetNextValue(SEMI_L, NULL, 2);
                diItem.SetNextValue(SEMI_A, pszTextRow, strlen(pszTextRow));
                diItem.SetNextValue(SEMI_U4, &uiRowNum, 1);

    lstDIRows.push_back(diItem);

    try
    {
        cout << "\n\tNext test started\n"  << endl;
        CDataItem::Validate(diItem);

        pBufPos = diItem.GetBuffer();
        SECS_LENGTH uiLength = diItem.GetListLength(pBufPos);
        SECS_LENGTH uiActualLength = diItem.GetActualLength();

        unsigned int uiValue;
        diItem.SetBeginforGetValue();
        eSEMISecsType semiSecsTypeDI = diItem.GetDataType();
        SECS_COUNT nCountL = diItem.GetFirstValue(semiSecsTypeDI);

        semiSecsTypeDI = diItem.GetCurDataType();
        nCountL = diItem.GetNextValue(semiSecsTypeDI);
       
        diItem.skipDataItem(3);
        eSEMISecsType semiSecsType = diItem.GetCurDataType();
        SECS_COUNT nCountV = diItem.GetNextValue(semiSecsType, &uiValue);

        semiSecsType = diItem.GetCurDataType();
        SECS_COUNT nCount = diItem.GetCurCount();
        nCountL = diItem.GetNextValue(semiSecsTypeDI);

        SECS_LENGTH uiLengthV = diItem.GetCurDataLength();
        semiSecsType = diItem.GetCurDataType();
        nCountV = diItem.GetNextValue(semiSecsType, &uiValue);

        semiSecsTypeDI = diItem.GetDataType();
        nCountL = diItem.GetFirstValue(semiSecsTypeDI);
        diItem.skipDataItem(3);
        {
            eSEMISecsType semiSecsType = diItem.GetCurDataType();
            SECS_COUNT nCount = diItem.GetCurCount();
            SECS_LENGTH uiLengthV = diItem.GetCurDataLength();
            SECS_COUNT nCountV = diItem.GetNextValueEx(semiSecsType, &uiValue, 4);
        }
        int i = 0;
        cout << "\n\tNext test ended\n"  << endl;
    }
    catch(SECSError::no_data_item& excS)
    {
        cout << excS.ExBaseDescription() << excS.ExDescription() << endl;
    }
    catch (SECSError::SECS_error& excS)
    {
        cout << excS.ExBaseDescription() << excS.ExDescription() << endl;
    }
    catch(...)
    {
        int i = 0;
    }

    int nSize = lstDIRows.size();
    cout << "\n* * * * * *  End of Test 2  * * * * * * * * * * * *";// << endl;
    return 0;
}



//
////  Input SML messages from files and convert them to SECS format.\n";
//int InputSMLMsg()
//{
//    cout << "Convert SML messages from SML to SECS format.\n" << endl;
//
//    cout << "* Attention." <<endl;
//    cout << "*  File " << SML_MSG_LIST_FILE 
//         << " has to contain a names of files with SML messages\n";
//    cout << "*  Every file name holds one line. Blank line means the end of list" << endl;
//
//    // SML
//    // Generate  File Name for list of the original SML message files
//    char* pszSML_Directory = new char[nFile_Name_Length];
//    strcpy(pszSML_Directory, SML_DIR_SOURCE);
//    //  ...
//    char szSML_File_List[nFile_Name_Length];
//    strcpy(szSML_File_List, pszSML_Directory);
//    strcat(szSML_File_List, SML_MSG_LIST_FILE);
//    //
//    FILE* fSML_File_List = NULL;
//    if ( !(fSML_File_List = fopen(szSML_File_List, "rt")) )
//    {
//        cout << "File " << szSML_File_List << " can not found\n" << endl;
//        delete[] pszSML_Directory;
//        return 1;
//    }
//    
//
//    // SECS
//    // Generate  File Name for list of SECS message files
//    char* pszSECS_Directory = new char[nFile_Name_Length];
//    strcpy(pszSECS_Directory, SECS_DIR_DESTINATION);
//    char szSECS_File_List[nFile_Name_Length];
//    strcpy(szSECS_File_List, pszSECS_Directory);
//    strcat(szSECS_File_List, SECS_MSG_LIST_FILE);
//    //  ...
//    FILE* fSECS_File_List = NULL;
//    if ( !(fSECS_File_List = fopen(szSECS_File_List, "wt")) )
//    {
//        cout << "File " << szSML_File_List << " can not opened\n";
//        delete[] pszSML_Directory;  delete[] pszSECS_Directory;
//        return 2;
//    }
//
//    ConvertSMLtoSECS(pszSML_Directory, fSML_File_List,
//                     pszSECS_Directory, fSECS_File_List);
//
//    fclose(fSML_File_List);         fclose(fSECS_File_List);
//
//    cout << "\n\n The correct SECS messages are placed in folder \'" 
//         << pszSECS_Directory << "\'" << endl;
//    cout << "\n... END ...\n" << endl;
//    cout << "\n... Press any key to continue. ...\n" << endl;
//    cin.get();
//    
//    delete[] pszSML_Directory;      delete[] pszSECS_Directory;
//    return 0;
//}
