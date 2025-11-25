// secsapi_example.cpp : Defines the entry point for the console application.
//

#include "secsapi_example.h"

int main(int argc, char* argv[])
{
    // Define in C types
    int nValues = 8;

    char* pDescription = "Process Description Parameters";
    unsigned char ucShift = 2;

    short int nProcessNumber = 19;
    #ifdef  WIN32
        __int64 lHugeNumber = 30012004;
        unsigned __int64 uHugeNumber = 0x3EEFCE8801F6418UL;
    #else
        long long lHugeNumber = 30012004;
        unsigned long long uHugeNumber = 0x3EEFCE88UL;
    #endif

    unsigned int uiProcessCode = 7111949;
    float fTemperature = 83.5;
    double dPressure = 2.5;

    // Create CDataItem object and
    // Add Items to CDataItem object
    CDataItem aDItem;

    aDItem.SetFirstValue(SEMI_L, NULL, nValues);
    aDItem.SetNextValue(SEMI_A, pDescription, strlen(pDescription));
    aDItem.SetNextValue(SEMI_U1, &ucShift, 1);
    aDItem.SetNextValue(SEMI_I2, &nProcessNumber, 1);
    aDItem.SetNextValue(SEMI_I8, &lHugeNumber, 1);
    aDItem.SetNextValue(SEMI_U8, &uHugeNumber, 1);
    aDItem.SetNextValue(SEMI_U4, &uiProcessCode, 1);
    aDItem.SetNextValue(SEMI_F4, &fTemperature, 1);
    aDItem.SetNextValue(SEMI_F8, &dPressure, 1);
    

std::string stringValue;
aDItem.GetValueAsString(stringValue);

    // Create CSECSMsg object and
    // Add Data Item to SECS Message
    SECS_LENGTH lMsgMaxLength = 10*1024;
	SECS_BYTE* pSECSMsgBuffer = new SECS_BYTE[lMsgMaxLength];
    memset(pSECSMsgBuffer, 0, lMsgMaxLength);

    CSECSMsg aSECSMsg(73, 66, 1, pSECSMsgBuffer, lMsgMaxLength);
    aSECSMsg.AddDataItem(&aDItem);
    
    // Dump SECS Message
    std::cout << "Dump SECS Message" << std::endl;
    SECS_LENGTH nLength = aSECSMsg.GetLength();
    SECS_BYTE* pBuffer = aSECSMsg.GetBuffer();
    DisplaySECSMsg(nLength, pBuffer);
    std::cout << std::endl;
    
    // Display SECS Message in SML notation
    std::cout << std::endl << "Display SML Message" << std::endl;
    CSMLMsg aSMLMsg(&aSECSMsg);
    char* pSMLMessage = aSMLMsg.GetSMLMessage();
    std::cout << pSMLMessage << std::endl;

    // Get SECS message Header parameters
    std::cout << std::endl << "SECS message Header parameters:" << std::endl;
    SECS_BYTE Stream = aSECSMsg.GetStream();
    SECS_BYTE Function = aSECSMsg.GetFunction();
    SECS_BIT  Wbit = aSECSMsg.GetWBit();
    std::cout << "Stream = " << (int)Stream 
         << ", Function = " << (int)Function
         << ", Wbit = " << (int)Wbit << std::endl;
    
    // Get SECS message Items
    std::cout << std::endl << "SECS message data values:" << std::endl;
    SECS_COUNT nDescriptors = 0;
    eSEMISecsType eType = aSECSMsg.GetCurDataType();
    if ( eType != SEMI_L )
    {
        std::cout << "*** Error - Message structure error." << std::endl;
        return 1;
    }
    // <L 8
    nDescriptors = aSECSMsg.GetDataItemFirstValue(SEMI_L);
    // <A text>
    SECS_COUNT nCount = aSECSMsg.GetCurDataCount();
    char* pDescr = new char[nCount + 1];
    aSECSMsg.GetDataItemNextValue(SEMI_A,pDescr);
    pDescr[nCount]= '\0';
    // <U1 shift>
    unsigned char Shift = 0;
    aSECSMsg.GetDataItemNextValue(SEMI_U1,&Shift);
    // <I2 number>
    unsigned short nProcNumber = 0;
    aSECSMsg.GetDataItemNextValue(SEMI_I2,&nProcNumber);
    // <I8 number>
    #ifdef  WIN32
        __int64 lHgNumber = 0;
    #else
        long long lHgNumber = 0;
    #endif
    aSECSMsg.GetDataItemNextValue(SEMI_I8,&lHgNumber);
    // <U8 number>
    #ifdef  WIN32
        unsigned __int64 uHgNumber = 0;
    #else
        unsigned long long uHgNumber = 0;
    #endif
    aSECSMsg.GetDataItemNextValue(SEMI_U8,&uHgNumber);
    // <U4 code>
    unsigned int uiCode = 0;
    aSECSMsg.GetDataItemNextValue(SEMI_U4,&uiCode);
    // <F4 temperature>
    float fT = 0.; 
    aSECSMsg.GetDataItemNextValue(SEMI_F4, &fT);
    // <F8 pressure>
    double dP = 0.;
    aSECSMsg.GetDataItemNextValue(SEMI_F8, &dP);

    std::cout << std::endl << "Show SECS message parameters:" << std::endl;
    std::cout << pDescr << std::endl;
    std::cout << "Shift:                " << int(Shift) << std::endl;
    std::cout << "Number:               " << nProcNumber << std::endl;

    char sValue[64];
    #ifdef  WIN32
        sprintf(sValue, "%I64d", lHgNumber);
    #else
        sprintf(sValue, "%ld", lHgNumber);
    #endif
    std::cout << "signed Huge Number:   " << sValue << std::endl;

    #ifdef  WIN32
        sprintf(sValue, "%I64u", uHgNumber);
    #else
        sprintf(sValue, "%lu", uHgNumber);
    #endif
    std::cout << "unsigned Huge Number: " << sValue << std::endl;

    std::cout << "Code:                 " << uiCode << std::endl;
    std::cout << "Temperature:          " << fT << std::endl;
    std::cout << "Pressure:             " << dP << std::endl;

    delete[] pSECSMsgBuffer;
    delete[] pDescr;
    return 0;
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
        std::cout << cHex;
        pCurPos++;
        if ( !((iByte + 1) % 20) )
            std::cout << std::endl;
    }
}
