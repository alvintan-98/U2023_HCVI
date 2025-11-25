//******************************************************************************
//
//  Module : CalStructWrapper.cpp.cxx
//  Purpose: CalStructWrapper.cpp
//
// 20110709 armkhach Created
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "UDSDiagSupport.h"  //For UDS Diag Support Lib

#include "TestHsioXMLStructures.hxx" 
#include "PpmuClampCal.hxx"
#include "HsioCal.h" //for dlogPassing

#include <map>
#include <string>

using namespace std;

namespace 
{
    enum CalStruct_OpSelection
    {
        SetDefaults = 0,
        SaveData = 1,
        TestSave = 2,
        TestReadBack = 3,
        WriteHardware = 4,
        CalcIClamps = 5
    };
};

CCV_STATE HSIO_CalStruct_Test(int intPgid)
{
    evc_Pgid testPins(intPgid);
    const char *taskOperationName;
    if (!DiagSupportLib::GetTaskParameter("DCV_TASK_OPERATION", taskOperationName, "_NO_TASK_OPERATION")){
        cout << "DiagSupportLib::GetTaskParameter() for DCV_TASK_OPERATION could not be found" << endl ;
        return CCV_NOT_RUN;
    }

    typedef map <std::string, CalStruct_OpSelection> nameTrans_type;
    nameTrans_type nameTrans;
    //Build translation table of task names to enums
    nameTrans["SetDefaults"]    = SetDefaults;
    nameTrans["SaveData"]       = SaveData;
    nameTrans["TestSave"]       = TestSave;
    nameTrans["TestReadBack"]   = TestReadBack;
    nameTrans["WriteHardware"]  = WriteHardware;
    nameTrans["CalcIClamps"]    = CalcIClamps;
    
    CalStruct_OpSelection taskOperation;
    nameTrans_type::const_iterator it = nameTrans.find(taskOperationName);
    if (it != nameTrans.end())
    {
        taskOperation = it->second;
    }
    else
    {
        cout << taskOperationName << " is not found in nameTrans table" << endl ;
        return CCV_NOT_RUN;
    }

    try
    {
        switch (taskOperation)
        {
            case SetDefaults: 
                HsioDCVcalData::loadFile(testPins);
                dlogPassing();
                return CCV_PASSED ;
            case SaveData: 
                if ( HsioDCVcalData::saveFile(testPins))
                    return CCV_PASSED;
                else 
                    return CCV_FAILED;
            case TestSave:
                TryStoreXML (testPins); 
                return CCV_PASSED ;
            case TestReadBack:
                TryDumpXML  (testPins);
                return CCV_PASSED ;
            case WriteHardware:
                TryWrHardware (testPins);
                return CCV_PASSED;
            case CalcIClamps :
                EstimateIClamps (testPins);
                return CCV_PASSED;
        }
    }
    catch (std::exception &err)
    {
        std::cout << err.what() << std::endl;
        return CCV_FAILED;
    }
    return CCV_NOT_RUN;
}
