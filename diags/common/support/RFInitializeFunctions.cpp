#include "RFCommonFunctions.h"
#include "common/support/RFMacrosFunctions.h"

//#include "utl_PinML.h"
//#include "UDSTask.h"
//#include "UDSDiagSupport.h"


//#include "UTL_UDSTaskDescription.h"

//#include "DCVDatalog/DcvDlogControl.h"
//#include "UTL_ModelInterface.h"

//#include "DCVBase.h"

using namespace std;

namespace RFFunctions
{
/*
    UDS::DlogLevel GetCallback_GetDlogLevel()       // Datalog collection
    {
        UDS::DlogLevel rval = DLOG_OFF;
        UTL_UDSGlobalOptions *global = EV_CURTP->GetUDSGlobalOptions();
        if (global)
            rval = global->GetDlogLevel();
        return rval;
    }
*/
    //-----------------------------
    // RFFunctions Global Variables
    //-----------------------------

    UTL_CAL_OBJECT*  pCalObject = NULL;     // new'd and setup in Initialize for use by subsequent functions
    DCV::UnisonDlog* pDatalogger = NULL;    // new'd in Initialize for use by subsequent functions 
    BoolS InCalMode;                        // Set in Initialize and avaialble in other functions
    extern RFDIAGDigitizer *pRFDiagDig;     // newed in Initialize defined in RFCommonFunctions
    extern CSVFile* pcsvFile;               // newed in Initialize defined in RFCommonFunctions

    //-------------------------------------------------------------------------------------------------
    // Prerequisites:
    //   NONE
    BoolS Initialize(
                        RFSystemS           rfSysType,      // RF_SYSTEM_DRAGON, RF_SYSTEM_RAVEN, RF_SYSTEM_CARDINAL
                        RFInitializeS       initType,       // RF_INITIALIZE_FULL, RF_INITIALIZE_PARTIAL
                        BoolS               inCalMode,      // True=CalMode, False=VerifyMode
                        RFNominalCalFactorS nomCalFac,      // RF_NOMINAL_CAL_FACTOR_NONE ...
                        FloatS              rfInitDelay,    // Delay after RFInitialize
                        FloatS              dspTimeOut,     // 0.001 sec
                        BoolS               resumeCal,      // True=resume current cal, False=start new cal
                        BoolS               forceFullCal,   // True=FullCal, False=IncrementalCal
                        BoolS               useServiceFFF,  // True=Use the ServiceFFF, False=Use DefaultFFF plus customerFFFs
                        BoolS               useDefaultFFF,  // True=Use the DefaultFFF only, False=Use DefaultFFF plus customerFFFs
                        BoolS               doSerialMeasure,// True=Get one pin at a time from the CalObject, False=multiple pins
                        BoolS               expandedDatalog,// True=datalog supporting information, False=do not
                        BoolS               dcvTrace,       // True=call trace macros, False= don't call trace macros
                        BoolS               drvTrace,        // True=setup driver debug tracing, False=turn off drive debug tracing
                        BoolS               useAppsDlog     // True=Use the Apps Datalogger format, False= Use DCV Datalogger format                      )
                    )
    {
        //---------------
        // Trace variable
        //---------------
        RFFunctions::Trace = dcvTrace;
        TRACE_VAR( RFFunctions::Trace)

       if(Trace) cout << "\nInitialize( " << rfSysType << ", " << initType << ", " << "inCalMode=" << inCalMode << ", " << nomCalFac << ", " 
            << "rfInitDelay=" << rfInitDelay << ", " << "dspTimeOut=" << dspTimeOut << ", " << "resumeCal=" << resumeCal << ", " 
            << "forceFullCal=" << forceFullCal << ", " << "useServiceFFF=" << useServiceFFF << ", " << "useDefaultFFF=" << useDefaultFFF << ", " 
            << "doSerialMeasure=" << doSerialMeasure << ", " << "expandedDatalog=" << expandedDatalog << ", " 
            << "dcvTrace=" << dcvTrace << ", " << "drvTrace=" << drvTrace << " ) ENTER" << endl; 

        TRACE_COUT << "IS_TESTER=" << IS_TESTER << endl;

        BoolS IsInitialized = true;

        RFFunctions::InCalMode = inCalMode;
        TRACE_VAR( inCalMode)
      
        //-------------
        // Driver Trace
        //-------------
        if(drvTrace)
        {
            TRACE_COUT << "RFDIAG.SetDebug(" << (UTL::RF_DEBUG)( RF_DEBUG_TRACE | RF_DEBUG_HARDWARE | RF_DEBUG_INFO | RF_DEBUG_GENERATORS | RF_DEBUG_AUTOCAL |RF_DEBUG_MODULE ) << " );" << endl;
            RFDIAG.SetDebug( (UTL::RF_DEBUG)( RF_DEBUG_TRACE | RF_DEBUG_HARDWARE | RF_DEBUG_INFO | RF_DEBUG_GENERATORS | RF_DEBUG_AUTOCAL |RF_DEBUG_MODULE) );
        }

        //------------
        // System Type
        //------------
        TRACE_COUT << "IF_TESTER RFDIAG.SetRFSystem(" << rfSysType << ")" << endl;
        IF_TESTER RFDIAG.SetRFSystem(rfSysType);
       
        //-----------
        // Initialize
        //-----------
        TRACE_COUT << "IF_TESTER RF.Initialize(" << initType << ");" << endl;
        IF_TESTER RF.Initialize( initType);
        TIME.Wait( rfInitDelay );
        
        //-------------------
        // Nominal Calfactors
        //-------------------
        TRACE_COUT << "IF_TESTER RFDIAG.UseNominalCalFactor(" << nomCalFac << ");" << endl;
        IF_TESTER RFDIAG.UseNominalCalFactor( nomCalFac);
        
        //------------
        // DSP Timeout
        //------------
        TRACE_COUT << "IF_TESTER DSP.SetTimeout(" << dspTimeOut << ");" << endl;
        IF_TESTER DSP.SetTimeout( dspTimeOut);

        //----------
        // CalObject
        //----------

        StringS userCalModeString;                      
        RFCalibrationScopeS userCalMode; 
        TRACE_COUT << "pCalObject = RFDIAG.GetCalObject(" << rfSysType << ");" << endl;              
        pCalObject = RFDIAG.GetCalObject(rfSysType);
        if( pCalObject == NULL)
        {
            IsInitialized = false;
        }
        else
        {
            // There Resume feature has not been implemented yet.  When implemented IsResumeAvailable() will return true
            BoolS resumeIsAvailable = pCalObject->IsResumeAvailable(); 

            // Determine arguments and call SetupCalObject()
            if( inCalMode)
            {
                if(resumeCal == true && resumeIsAvailable == true)
                {
                    userCalMode = RF_CALIBRATION_RESUME_CAL;
                    userCalModeString = "RESUME";
                }
                else
                {
                    if(forceFullCal == true)
                    {
                        userCalMode = RF_CALIBRATION_FULL_CAL;
                        userCalModeString = "FULL";
                    }
                    else
                    {
                        userCalMode = RF_CALIBRATION_SMART_CAL;
                        userCalModeString = "SMART";
                    }
                }
            }
            else
            {
                userCalMode = RF_CALIBRATION_VERIFY;
                userCalModeString = "FULL";
            }

            // Determine to Resume Cal
            TRACE_COUT << "pCalObject->SetupCalObject(" << userCalMode << ", UTL_VOID/*not used*/," << useServiceFFF << ", " << useDefaultFFF << ");" << endl;
            BoolS resumeStatus = pCalObject->SetupCalObject(userCalMode, UTL_VOID/*not used*/, useServiceFFF, useDefaultFFF);
            if(userCalMode == RF_CALIBRATION_RESUME_CAL && resumeStatus == false) 
            {
                cout << "Setup Cal Object can not Resume." << endl;
                return false;
            }

            // Determine the arguments and call LoadEngineeringCalMode
            StringS engineeringCalModeString;              
            RFEngineeringCalibrationModeS engineeringCalMode; 
            if(doSerialMeasure == true)
            {
                engineeringCalMode = RF_ENG_CAL_SERIAL;
                engineeringCalModeString = "SERIAL";
            }
            else
            {
                engineeringCalMode = RF_ENG_CAL_PARALLEL;
                engineeringCalModeString = "PARALLEL";
            }
            TRACE_COUT << "pCalObject->LoadEngineeringCalMode(" << engineeringCalMode << ");" << endl;
            pCalObject->LoadEngineeringCalMode( engineeringCalMode);  // SERIAL or PARALLEL

        }

        //------------
        // Dlog Format
        //------------
        RFFunctions::UseAppsDlog = useAppsDlog;
        TRACE_VAR( RFFunctions::UseAppsDlog)
      
        //---------------
        // DCV Datalogger
        //---------------

        if( !UseAppsDlog)
        {
            TRACE_COUT << "pDatalogger = new DCV::UnisonDlog();" << endl;
            pDatalogger = new DCV::UnisonDlog();
            if( pDatalogger==NULL)
            {
                IsInitialized = false;
            }
            delete pDatalogger;
        }
        
        //----------------
        // ExpandedDatalog
        //----------------
        RFFunctions::ExpandedDatalog = expandedDatalog;
        TRACE_VAR(RFFunctions::ExpandedDatalog)
        

        //-------------------------------
        // RFDIAGDigitizer Class Singlton
        //-------------------------------

        if( pRFDiagDig==NULL)
            pRFDiagDig = new RFDIAGDigitizer;
          // pRFDiagDig = RFDIAGDigitizer::Instance();
          
        //--------------------------
        // Characterization CSVFile
        //--------------------------
        if( pcsvFile==NULL)
            pcsvFile = new CSVFile(10);


        TRACE_COUT << "return IsInitialized=" << IsInitialized << ";" << endl;
        if(Trace) cout << "\nInitialize(...) END"  << endl;
        return IsInitialized;
    } // Initialize
    
    
    BoolS Initialize(
                        RFSystemS           rfSysType,      // RF_SYSTEM_DRAGON, RF_SYSTEM_RAVEN, RF_SYSTEM_CARDINAL
                        RFInitializeS       initType,       // RF_INITIALIZE_FULL, RF_INITIALIZE_PARTIAL
                        BoolS               inCalMode,      // True=CalMode, False=VerifyMode
                        RFNominalCalFactorS nomCalFac,      // RF_NOMINAL_CAL_FACTOR_NONE ...
                        FloatS              rfInitDelay,    // Delay after RFInitialize
                        FloatS              dspTimeOut,     // 0.001 sec
                        BoolS               resumeCal,      // True=resume current cal, False=start new cal
                        BoolS               forceFullCal,   // True=FullCal, False=IncrementalCal
                        BoolS               useServiceFFF,  // True=Use the ServiceFFF, False=Use DefaultFFF plus customerFFFs
                        BoolS               useDefaultFFF,  // True=Use the DefaultFFF only, False=Use DefaultFFF plus customerFFFs
                        BoolS               useIncrementalFFF,
                        BoolS               doSerialMeasure,// True=Get one pin at a time from the CalObject, False=multiple pins
                        BoolS               expandedDatalog,// True=datalog supporting information, False=do not
                        BoolS               dcvTrace,       // True=call trace macros, False= don't call trace macros
                        BoolS               drvTrace,        // True=setup driver debug tracing, False=turn off drive debug tracing
                        BoolS               useAppsDlog     // True=Use the Apps Datalogger format, False= Use DCV Datalogger format                      )
                    )
    {
        //---------------
        // Trace variable
        //---------------
        RFFunctions::Trace = dcvTrace;
        TRACE_VAR( RFFunctions::Trace)

       if(Trace) cout << "\nInitialize( " << rfSysType << ", " << initType << ", " << "inCalMode=" << inCalMode << ", " << nomCalFac << ", " 
            << "rfInitDelay=" << rfInitDelay << ", " << "dspTimeOut=" << dspTimeOut << ", " << "resumeCal=" << resumeCal << ", " 
            << "forceFullCal=" << forceFullCal << ", " << "useServiceFFF=" << useServiceFFF << ", " << "useDefaultFFF=" << useDefaultFFF << ", " 
            << "doSerialMeasure=" << doSerialMeasure << ", " << "expandedDatalog=" << expandedDatalog << ", " 
            << "dcvTrace=" << dcvTrace << ", " << "drvTrace=" << drvTrace << " ) ENTER" << endl; 

        TRACE_COUT << "IS_TESTER=" << IS_TESTER << endl;

        BoolS IsInitialized = true;

        RFFunctions::InCalMode = inCalMode;
        TRACE_VAR( inCalMode)
      
        //-------------
        // Driver Trace
        //-------------
        if(drvTrace)
        {
            TRACE_COUT << "RFDIAG.SetDebug(" << (UTL::RF_DEBUG)( RF_DEBUG_TRACE | RF_DEBUG_HARDWARE | RF_DEBUG_INFO | RF_DEBUG_GENERATORS | RF_DEBUG_AUTOCAL |RF_DEBUG_MODULE ) << " );" << endl;
            RFDIAG.SetDebug( (UTL::RF_DEBUG)( RF_DEBUG_TRACE | RF_DEBUG_HARDWARE | RF_DEBUG_INFO | RF_DEBUG_GENERATORS | RF_DEBUG_AUTOCAL |RF_DEBUG_MODULE) );
        }

        //------------
        // System Type
        //------------
        TRACE_COUT << "IF_TESTER RFDIAG.SetRFSystem(" << rfSysType << ")" << endl;
        IF_TESTER RFDIAG.SetRFSystem(rfSysType);
       
        //-----------
        // Initialize
        //-----------
        TRACE_COUT << "IF_TESTER RF.Initialize(" << initType << ");" << endl;
        IF_TESTER RF.Initialize( initType);
        TIME.Wait( rfInitDelay );
        
        //-------------------
        // Nominal Calfactors
        //-------------------
        TRACE_COUT << "IF_TESTER RFDIAG.UseNominalCalFactor(" << nomCalFac << ");" << endl;
        IF_TESTER RFDIAG.UseNominalCalFactor( nomCalFac);
        
        //------------
        // DSP Timeout
        //------------
        TRACE_COUT << "IF_TESTER DSP.SetTimeout(" << dspTimeOut << ");" << endl;
        IF_TESTER DSP.SetTimeout( dspTimeOut);

        //----------
        // CalObject
        //----------

        StringS userCalModeString;                      
        RFCalibrationScopeS userCalMode; 
        TRACE_COUT << "pCalObject = RFDIAG.GetCalObject(" << rfSysType << ");" << endl;              
        pCalObject = RFDIAG.GetCalObject(rfSysType);
        if( pCalObject == NULL)
        {
            IsInitialized = false;
        }
        else
        {
            // There Resume feature has not been implemented yet.  When implemented IsResumeAvailable() will return true
            BoolS resumeIsAvailable = pCalObject->IsResumeAvailable(); 

            // Determine arguments and call SetupCalObject()
            if( inCalMode)
            {
                if(resumeCal == true && resumeIsAvailable == true)
                {
                    userCalMode = RF_CALIBRATION_RESUME_CAL;
                    userCalModeString = "RESUME";
                }
                else
                {
                    if(forceFullCal == true)
                    {
                        userCalMode = RF_CALIBRATION_FULL_CAL;
                        userCalModeString = "FULL";
                    }
                    else
                    {
                        userCalMode = RF_CALIBRATION_SMART_CAL;
                        userCalModeString = "SMART";
                    }
                }
            }
            else
            {
                userCalMode = RF_CALIBRATION_VERIFY;
                userCalModeString = "FULL";
            }

            // Determine to Resume Cal
            TRACE_COUT << "pCalObject->SetupCalObject(" << userCalMode << ", UTL_VOID/*not used*/," << useServiceFFF << ", " << useDefaultFFF << ");" << endl;
            BoolS resumeStatus = pCalObject->SetupCalObject(userCalMode, UTL_VOID/*not used*/, useServiceFFF, useDefaultFFF, useIncrementalFFF);
            if(userCalMode == RF_CALIBRATION_RESUME_CAL && resumeStatus == false) 
            {
                cout << "Setup Cal Object can not Resume." << endl;
                return false;
            }

            // Determine the arguments and call LoadEngineeringCalMode
            StringS engineeringCalModeString;              
            RFEngineeringCalibrationModeS engineeringCalMode; 
            if(doSerialMeasure == true)
            {
                engineeringCalMode = RF_ENG_CAL_SERIAL;
                engineeringCalModeString = "SERIAL";
            }
            else
            {
                engineeringCalMode = RF_ENG_CAL_PARALLEL;
                engineeringCalModeString = "PARALLEL";
            }
            TRACE_COUT << "pCalObject->LoadEngineeringCalMode(" << engineeringCalMode << ");" << endl;
            pCalObject->LoadEngineeringCalMode( engineeringCalMode);  // SERIAL or PARALLEL

        }

        //------------
        // Dlog Format
        //------------
        RFFunctions::UseAppsDlog = useAppsDlog;
        TRACE_VAR( RFFunctions::UseAppsDlog)
      
        //---------------
        // DCV Datalogger
        //---------------

        if( !UseAppsDlog)
        {
            TRACE_COUT << "pDatalogger = new DCV::UnisonDlog();" << endl;
            pDatalogger = new DCV::UnisonDlog();
            if( pDatalogger==NULL)
            {
                IsInitialized = false;
            }
            delete pDatalogger;
        }
        
        //----------------
        // ExpandedDatalog
        //----------------
        RFFunctions::ExpandedDatalog = expandedDatalog;
        TRACE_VAR(RFFunctions::ExpandedDatalog)
        

        //-------------------------------
        // RFDIAGDigitizer Class Singlton
        //-------------------------------

        if( pRFDiagDig==NULL)
            pRFDiagDig = new RFDIAGDigitizer;
          // pRFDiagDig = RFDIAGDigitizer::Instance();
          
        //--------------------------
        // Characterization CSVFile
        //--------------------------
        if( pcsvFile==NULL)
            pcsvFile = new CSVFile(10);


        TRACE_COUT << "return IsInitialized=" << IsInitialized << ";" << endl;
        if(Trace) cout << "\nInitialize(...) END"  << endl;
        return IsInitialized;
    } // Initialize
    

    // ---------------------------------------------------------------------------
    // Restored the original U1909 usage signature back for TPRA compatibility with U1909 (U1909-UD20190901)
    BoolS Initialize( 
                        RFSystemS           rfSysType,      // RF_SYSTEM_DRAGON, RF_SYSTEM_RAVEN, RF_SYSTEM_CARDINAL
                        RFInitializeS       initType,       // RF_INITIALIZE_FULL, RF_INITIALIZE_PARTIAL
                        BoolS               inCalMode,      // True=CalMode, False=VerifyMode
                        RFNominalCalFactorS nomCalFac,      // RF_NOMINAL_CAL_FACTOR_NONE ...
                        FloatS              rfInitDelay,    // Delay after RFInitialize
                        FloatS              dspTimeOut,     // 0.001 sec
                        BoolS               resumeCal,      // True=resume current cal, False=start new cal
                        BoolS               forceFullCal,   // True=FullCal, False=IncrementalCal
                        BoolS               useServiceFFF,  // True=Use the ServiceFFF, False=Use DefaultFFF plus customerFFFs
                        BoolS               useDefaultFFF,  // True=Use the DefaultFFF only, False=Use DefaultFFF plus customerFFFs
                        BoolS               doSerialMeasure // True=Get one pin at a time from the CalObject, False=multiple pins        
                      )
    {
        // call the new method with additional parameters defaulted.
        return Initialize(rfSysType, initType, inCalMode, nomCalFac, rfInitDelay, dspTimeOut, resumeCal, forceFullCal, useServiceFFF, useDefaultFFF, doSerialMeasure, false, false, false, false);
    } // Initialize

} // namespace RFFunctions

