// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: Dennis Lia
// Date: Mar 2 2016
// File: ViperUDSDiagSupportBase.cpp
// Description: ViperUDSDiagSupportBase DCV source file
//

//#include "UDSTask.h"
//#include "UDSDiagSupport.h"
#include "dev/DcvApiDiagSupport.h"
#include "dev/DcvApiGenericDlog.h"
#include "ViperUDSDiagSupportBase.h"

//using namespace UDS;
using namespace std;

ViperUDSDiagSupportBase::ViperUDSDiagSupportBase()
{
}
//----------------------------------------------------------------------------
ViperUDSDiagSupportBase::~ViperUDSDiagSupportBase()
{
}



//----------------------------------------------------------------------------
// SMC+ APIs     C Args
//----------------------------------------------------------------------------

bool ViperUDSDiagSupportBase::IsUDSProgram()
{
    return( LTXC::DCVAPI::DiagSupportAPI::IsUDSProgram() );
}

bool ViperUDSDiagSupportBase::GetTargetLocation(std::vector<int>& iSlot)
{
    return( LTXC::DCVAPI::DiagSupportAPI::GetTargetLocation(iSlot) );
}

std::vector<int> ViperUDSDiagSupportBase::GetSlotVector()
{
    return( LTXC::DCVAPI::DiagSupportAPI::GetSlotVector() );
}

int ViperUDSDiagSupportBase::GetSlotNumber()
{
    return( LTXC::DCVAPI::DiagSupportAPI::GetSlotNumber() );
}

void ViperUDSDiagSupportBase::SetSlotNumber(int slot)
{
    return( LTXC::DCVAPI::DiagSupportAPI::SetSlotNumber(slot) );
}

bool ViperUDSDiagSupportBase::DiagUserReset()
{
    return( LTXC::DCVAPI::DiagSupportAPI::DiagUserReset() );
}

const char* ViperUDSDiagSupportBase::GetExternalName()
{
    return( LTXC::DCVAPI::DiagSupportAPI::GetExternalName() );
}

const char* ViperUDSDiagSupportBase::GetDescription()
{
    return( LTXC::DCVAPI::DiagSupportAPI::GetDescription() );
}

const char* ViperUDSDiagSupportBase::GetAttributes()
{
    return( LTXC::DCVAPI::DiagSupportAPI::GetAttributes() );
}

bool ViperUDSDiagSupportBase::GetFactoryMode()
{
    return( LTXC::DCVAPI::DiagSupportAPI::GetFactoryMode() );
}

//----------------------------------------------------------------------------
// Task Parameter APIs     C Args
//----------------------------------------------------------------------------

bool ViperUDSDiagSupportBase::GetTaskParameter(const char *Name,  int& Value,  int Default)
{
    return( LTXC::DCVAPI::DiagSupportAPI::GetTaskParameter(Name, Value, Default) );
}

bool ViperUDSDiagSupportBase::GetTaskParameter(const char *Name,  unsigned int& Value,  unsigned int Default)
{
    return( LTXC::DCVAPI::DiagSupportAPI::GetTaskParameter(Name, Value, Default) );
}

bool ViperUDSDiagSupportBase::GetTaskParameter(const char *Name,  double& Value,  double Default)
{
    return( LTXC::DCVAPI::DiagSupportAPI::GetTaskParameter(Name, Value, Default) );
}

bool ViperUDSDiagSupportBase::GetTaskParameter(const char *Name,  const char *& Value,  const char *Default)
{
    return( LTXC::DCVAPI::DiagSupportAPI::GetTaskParameter(Name, Value, Default) );
}

bool ViperUDSDiagSupportBase::GetTaskParameter(const char *Name,  bool& Value,  bool Default)
{
    return( LTXC::DCVAPI::DiagSupportAPI::GetTaskParameter(Name, Value, Default) );
}



//----------------------------------------------------------------------------
// Char Parameters   C Args
//----------------------------------------------------------------------------

bool ViperUDSDiagSupportBase::GetCharParameter(const char *Name,  int& Value)
{
    return( LTXC::DCVAPI::DiagSupportAPI::GetCharParameter(Name, Value) );
}

bool ViperUDSDiagSupportBase::GetCharParameter(const char *Name,  unsigned int& Value)
{
    return( LTXC::DCVAPI::DiagSupportAPI::GetCharParameter(Name, Value) );
}

bool ViperUDSDiagSupportBase::GetCharParameter(const char *Name,  double& Value)
{
    return( LTXC::DCVAPI::DiagSupportAPI::GetCharParameter(Name, Value) );
}

bool ViperUDSDiagSupportBase::GetCharParameter(const char *Name,  bool& Value)
{
    return( LTXC::DCVAPI::DiagSupportAPI::GetCharParameter(Name, Value) );
}

bool ViperUDSDiagSupportBase::GetCharParameter(const char *Name,  const char *& Value)
{
    return( LTXC::DCVAPI::DiagSupportAPI::GetCharParameter(Name, Value) );
}

bool ViperUDSDiagSupportBase::GetCharParamType(const char *Name,  int& type)
{
    return( LTXC::DCVAPI::DiagSupportAPI::GetCharParamType(Name, type) );
}


//----------------------------------------------------------------------------
// Limits APIs   C args
//----------------------------------------------------------------------------

bool ViperUDSDiagSupportBase::GetTaskLimits(          // will return true if found
   const char *Name,           // Limit Name
   int& Expected,              // Expected value
   int& LoLimit,               // Low limit value
   int& HiLimit,               // High limit value
   const int& ExDef,           // Expect default value
   const int& LoDef,           // Low default value
   const int& HiDef)          // High default value
{
    return( LTXC::DCVAPI::DiagSupportAPI::GetTaskLimits(Name, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef) );
}

bool ViperUDSDiagSupportBase::GetTaskLimits(          // will return true if found
   const char *Name,           // Limit Name
   unsigned& Expected,         // Expected value
   unsigned& LoLimit,          // Low limit value
   unsigned& HiLimit,          // High limit value
   const unsigned& ExDef,      // Expect default value
   const unsigned& LoDef,      // Low default value
   const unsigned& HiDef)     // High default value
{
    return( LTXC::DCVAPI::DiagSupportAPI::GetTaskLimits(Name, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef) );
}

bool ViperUDSDiagSupportBase::GetTaskLimits(                // will return true if found
   const char *Name,           // Limit Name
   double& Expected,           // Expected value
   double& LoLimit,            // Low limit value
   double& HiLimit,            // High limit value
   const double& ExDef,        // Expect default value
   const double& LoDef,        // Low default value
   const double& HiDef)       // High default value
{
    return( LTXC::DCVAPI::DiagSupportAPI::GetTaskLimits(Name, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef) );
}

bool ViperUDSDiagSupportBase::GetTaskLimits(          // will return true if found
   const char *Name,           // Limit Name
   std::string& Expected,      // Expected value
   std::string& LoLimit,       // Low limit value
   std::string& HiLimit,       // High limit value
   const std::string& ExDef,   // Expect default value
   const std::string& LoDef,   // Low default value
   const std::string& HiDef)  // High default value
{
    return( LTXC::DCVAPI::DiagSupportAPI::GetTaskLimits(Name, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef) );
}


bool ViperUDSDiagSupportBase::GetTaskLimits(          // will return true if found
   const char *Name,           // Limit Name
   int& Condition,             // Condition value
   int& Expected,              // Expected value
   int& LoLimit,               // Low limit value
   int& HiLimit,               // High limit value
   const int& CondDef,         // Condition Default value
   const int& ExDef,           // Expect default value
   const int& LoDef,           // Low default value
   const int& HiDef)           // High default value
{
    return( LTXC::DCVAPI::DiagSupportAPI::GetTaskLimits(Name, Condition, Expected, LoLimit, HiLimit, CondDef, ExDef, LoDef, HiDef) );
}

bool ViperUDSDiagSupportBase::GetTaskLimits(          // will return true if found
   const char *Name,           // Limit Name
   unsigned& Condition,        // Condition value
   unsigned& Expected,         // Expected value
   unsigned& LoLimit,          // Low limit value
   unsigned& HiLimit,          // High limit value
   const unsigned& CondDef,    // Condition Default value
   const unsigned& ExDef,      // Expect default value
   const unsigned& LoDef,      // Low default value
   const unsigned& HiDef)     // High default value
{
    return( LTXC::DCVAPI::DiagSupportAPI::GetTaskLimits(Name, Condition, Expected, LoLimit, HiLimit, CondDef, ExDef, LoDef, HiDef) );
}

bool ViperUDSDiagSupportBase::GetTaskLimits(          // will return true if found
   const char *Name,           // Limit Name
   double& Condition,          // condition value
   double& Expected,           // Expected value
   double& LoLimit,            // Low limit value
   double& HiLimit,            // High limit value
   const double& CondDef,      // condition default value
   const double& ExDef,        // Expect default value
   const double& LoDef,        // Low default value
   const double& HiDef)        // High default value
{
    return( LTXC::DCVAPI::DiagSupportAPI::GetTaskLimits(Name, Condition, Expected, LoLimit, HiLimit, CondDef, ExDef, LoDef, HiDef) );
}

bool ViperUDSDiagSupportBase::GetTaskLimits(          // will return true if found
   const char *Name,           // Limit Name
   std::string& Condition,     // condition value
   std::string& Expected,      // Expected value
   std::string& LoLimit,       // Low limit value
   std::string& HiLimit,       // High limit value
   const std::string& CondDef, // condition default value
   const std::string& ExDef,   // Expect default value
   const std::string& LoDef,   // Low default value
   const std::string& HiDef)   // High default value
{
    return( LTXC::DCVAPI::DiagSupportAPI::GetTaskLimits(Name, Condition, Expected, LoLimit, HiLimit, CondDef, ExDef, LoDef, HiDef) );
}

//----------------------------------------------------------------------------
bool ViperUDSDiagSupportBase::GetTaskParameterArrayValueByIndex( const char *ArrayBaseName, int Index, double& Value,  double Default)
{
    bool rtnStatus = true;
    bool getStatus = false;

    // get N 
    char NSuffix[10] = "_N";
    int N = 0;
    char NumberOfParamsName[256] = "";
    strcpy( NumberOfParamsName, ArrayBaseName);
    strcat( NumberOfParamsName, NSuffix);
    rtnStatus &= getStatus = GetTaskParameter(NumberOfParamsName, N, N);
    if( getStatus==false ) cout << "Internal Error:  ViperUDSDiagSupportBase::GetTaskParameterArrayValueByIndex Parameter: " << NumberOfParamsName << " not in Global Task List." << endl;

    // check Index 
    if( Index > N || Index < 1)
    {
        // Bad Index
        cout << "Internal Error:  ViperUDSDiagSupportBase::GetTaskParameterArrayValueByIndex Index " << Index << " is > " << N << " or less than 0." << endl;
        rtnStatus = false;
    }
    else
    {
        // valid Index
        // Get Value
        char IndexParamName[256] = "";
        strcpy( IndexParamName, ArrayBaseName);
        sprintf( IndexParamName, "%s_%i", IndexParamName, Index);
        rtnStatus &= GetTaskParameter( IndexParamName, Value, Value);
        if( getStatus==false ) cout << "Internal Error:  ViperUDSDiagSupportBase::GetTaskParameterArrayValueByIndex Parameter: " << IndexParamName << " not in Global Task List." << endl;
    }

    return( rtnStatus);
} // GetTaskParameterArrayValueByIndex

//----------------------------------------------------------------------------
bool ViperUDSDiagSupportBase::GetPWLTaskLimits(    // will return true if found
   const char *BaseLimitName,  // Limit BaseName for BaseLimitName_N number of conditions. Limit names are BaseLimitName_LIM<1..N>
   double& XVal,                // Get Limit at XVal
   double& Expected,           // Expected value
   double& LoLimit,            // Low limit returned value
   double& HiLimit,            // High limit returned value
   const double& ExDef,        // Expect default value
   const double& LoDef,        // Low default value
   const double& HiDef)        // High default value
{

    bool rtnStatus = true;
    bool getStatus = false;
    char LimitSuffix[10] = "_LIM";
    char NSuffix[10] = "_N";
    int N = 0;
    char NumberOfPointsName[256] = "";
    strcpy( NumberOfPointsName, BaseLimitName);
    strcat( NumberOfPointsName, NSuffix);

    Expected = ExDef;
    LoLimit = LoDef;
    HiLimit = HiDef;

    // get N from the Global Task List
    rtnStatus &= getStatus = GetTaskParameter(NumberOfPointsName, N, N);
    if(getStatus == false) cout << "Internal Error:  ViperUDSDiagSupportBase::GetPWLTaskLimits Parameter: " << NumberOfPointsName << " not in Global Task List." << endl;
    if(N >= 2)
    {
        double PointsArrays[N][4];
        double X = 0.0, Y = 0.0, L = 0.0, H = 0.0;
        for( int ipoint = 0; ipoint < N; ipoint++ )
        {
            int limNum = ipoint + 1;
            char limNumStr[256] = "";
            sprintf( limNumStr, "%i", limNum);

            // get limits Y, L, H from Global Task List
            X = 0.0, Y = 0.0, L = 0.0, H = 0.0;
            char limitName[256] = "";
            strcpy( limitName, LimitSuffix);
            strcat( limitName, limNumStr);
            rtnStatus &= getStatus = GetTaskLimits( limitName, X, Y, L, H, X, Y, L, H);
            if(getStatus == false) cout << "Internal Error:  ViperUDSDiagSupportBase::GetPWLTaskLimits Limit: " << limitName << " not in Global Task List." << endl;

            PointsArrays[ipoint][0] = X;
            PointsArrays[ipoint][1] = Y;
            PointsArrays[ipoint][2] = L;
            PointsArrays[ipoint][3] = H;
            //cout << "X,Y,L,H = " << X << ", " << Y << ", " << L << ", " << H <<  endl;
        } // for

        int ipoint1 = 0;
        int ipoint2 = 0;
        int i = 0;
        for( i = 0; i < N; i++ )
        {
            if(XVal < PointsArrays[i][0]) // X value
                break;
        }
        if(i == 0)
        {
            ipoint1 = 0; ipoint2 = 1;
        }
        else if(i >= N)
        {
            ipoint1 = N - 2; ipoint2 = N - 1;
        }
        else
        {
            ipoint1 = i - 1; ipoint2 = i;
        }
        //cout << "point 1, 2 = " << ipoint1 << ", " << ipoint2 << endl;

        // calculate Y, H, and L based on lines between point1 and point2
        double deltaX = PointsArrays[ipoint2][0] - PointsArrays[ipoint1][0]; // X2-X1
        double deltaY = PointsArrays[ipoint2][1] - PointsArrays[ipoint1][1]; // Y2-Y1
        double deltaL = PointsArrays[ipoint2][2] - PointsArrays[ipoint1][2]; // L2-L1
        double deltaH = PointsArrays[ipoint2][3] - PointsArrays[ipoint1][3]; // H2-H1
        double mH = deltaH / deltaX;
        double mL = deltaL / deltaX;
        double mY = deltaY / deltaX;
        double bH = PointsArrays[ipoint1][3] - mH * PointsArrays[ipoint1][0]; // H1-mH*X1
        double bL = PointsArrays[ipoint1][2] - mL * PointsArrays[ipoint1][0]; // L1-mL*X1
        double bY = PointsArrays[ipoint1][1] - mY * PointsArrays[ipoint1][0]; // Y1-mY*X1

        HiLimit = mH * XVal + bH;
        LoLimit = mL * XVal + bL;
        Expected = mY * XVal + bY;

    } // if( N>=2 )

    return( rtnStatus );
}

/*
//----------------------------------------------------------------------------
const utl_IPinML ViperUDSDiagSupportBase::GetTaskFilteredPins()
{
    DCV_TRACE_BEGIN("ViperUDSDiagSupportBase::GetTaskFilteredPins")

    utl_IPinML rtnIPinML = UDSTask::GetTaskFilteredPins();

    DCV_TRACE_VAR("rtnIPinML", rtnIPinML)
    DCV_TRACE_END("ViperUDSDiagSupportBase::GetTaskFilteredPins")
    return( rtnIPinML );
}
*/
/*
//----------------------------------------------------------------------------
void ViperUDSDiagSupportBase::GetPinMFromIPinMLIter(utl_IPinMLIter& iter, UTL::PinM& pinm)
{
    DCV_TRACE_BEGIN("ViperUDSDiagSupportBase::GetPinMFromIPinMLIter")

    PinML pinml = EV_Pgid((*iter).GetPgid()).GetName();
    pinm = pinml[0];

    DCV_TRACE_VAR("pinm", pinm)
    DCV_TRACE_END("ViperUDSDiagSupportBase::GetPinMFromIPinMLIter")
}
*/
//----------------------------------------------------------------------------
int ViperUDSDiagSupportBase::GetChanFromPinM(const PinM& pinm) // Returns the channel number for pinm passed in
{
       int chan = 0;

    // determine channel
    const utl_IPinML& ipins = UTL_GetInternalPinML(pinm);
    utl_IPinMLIter ipinsIter = ipins.Begin();
    if(!ipinsIter.End())
    {
        chan = (*ipinsIter).GetBoardChannel();
    }

    return( chan );
}
/*
//----------------------------------------------------------------------------
void ViperUDSDiagSupportBase::GetPinMLFromIPinML(const utl_IPinML& ipinml, PinML& pinml) // Returns pinml that corresponds to ipinml passed in
{
    DCV_TRACE_BEGIN("ViperUDSDiagSupportBase::GetPinMLFromIPinML")

    string tempStr = " ";
    bool isFirstPin = true;
    for( utl_IPinMLIter iter = ipinml.Begin(); !iter.End(); iter++ )
    {
        if(isFirstPin == true)
        {
            isFirstPin = false;
        }
        else
        {
            tempStr += "+";
        }
        tempStr += EV_Pgid((*iter).GetPgid()).GetName();
    }
    pinml = tempStr.c_str();

    DCV_TRACE_VAR("pinml", pinml)
    DCV_TRACE_END("ViperUDSDiagSupportBase::GetPinMLFromIPinML")
}
*/
/*
//----------------------------------------------------------------------------
const UTL::StringS& ViperUDSDiagSupportBase::GetInternalName()
{
    //DCV_TRACE_BEGIN("ViperUDSDiagSupportBase::GetInternalName")

    const UDSTask *currentTask = UDSTask::GetCurrentTask();
    if(currentTask)
    {
        //DCV_TRACE_VAR("currentTask->GetInternalName()",currentTask->GetInternalName())
        //DCV_TRACE_END("ViperUDSDiagSupportBase::GetInternalName")
        return( currentTask->GetInternalName() );
    }
    static StringS NoInternalNameS("Internal Error: No InternalName");
    //DCV_TRACE_STR( "Internal Error: No InternalName")
    //DCV_TRACE_END("ViperUDSDiagSupportBase::GetInternalName")
    return( NoInternalNameS );
}
*/
//--------------------------------------------------------------------------------------------------------
unsigned int ViperUDSDiagSupportBase::GetDlogTestID(
   unsigned int multiplyby100M,
   unsigned int multiplyby10M,
   unsigned int multiplyby1M,
   unsigned int multiplyby100K,
   unsigned int multiplyby10K,
   unsigned int multiplyby1K,
   unsigned int multiplyby100,
   unsigned int multiplyby10,
   unsigned int multiplyby1
   )
{
    unsigned int rtnUInt = 100000000 * multiplyby100M + 10000000 * multiplyby10M + 1000000 * multiplyby1M + 100000 * multiplyby100K + 10000 * multiplyby10K + 1000 * multiplyby1K + 100 * multiplyby100 + 10 * multiplyby10 + multiplyby1;
    return( rtnUInt );

} // GetDlogTestID

