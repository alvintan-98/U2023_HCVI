//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2012 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: XSTestscapeTask.cpp
// Description:
//         Native UDSTask object for use with all XSeries (Testscape) tasks.
//
//////////////////////////////////////////////////////////////////////////////////////

#include "DCVBase.h"
#include "SYSTEM.h"
#include "SYSTEMDiag.h"  // for UTL_SYSTEMDIAG access

#include <string.h>
#include <sstream>

using namespace DCV;
using namespace UTL;
using namespace std;

class XSTestscapeTask : public DCVBase
{
   private:
      StringS m_legacyInitFunc;
      StringS m_legacyTestFunc;
      StringS m_legacyCleanupFunc;
      StringS m_legacyLibraryName;

   public:
      // Used to initialize Task class member data
      void InitParams()
      {
         if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

         const char *DcvTestLibName = "DCV_TEST_LIB";
         if (!GetTaskParameter (DcvTestLibName, m_legacyLibraryName, "No String"))
         {
            ostringstream buff;
            buff << "Parameter " << DcvTestLibName << " not found." << endl;
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff.str().c_str(), NO_SITES, StringS(""), __FILE__, __LINE__);
         }
         else
         {
            //X-series Testscape legacy CCV libs don't have .so
            //m_legacyLibraryName += ".so";

            if (DCVTrace) cout << "Parameter " << DcvTestLibName  << ":" << m_legacyLibraryName << endl;
         }

         //Find DCV_TEST_FUNCTION parameter.
         //This parameter points to the proper function in the legacy
         //library that is required by the current task.
         const char *DcvTestFuncName = "DCV_TEST_FUNCTION";
         if (!GetTaskParameter (DcvTestFuncName, m_legacyTestFunc, "No String"))
         {
            ostringstream buff;
            buff << "Parameter " << DcvTestFuncName << " not found." << endl;
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff.str().c_str(), NO_SITES, StringS(""), __FILE__, __LINE__);
         }
         else
         {
            if (DCVTrace) cout << "Parameter " << DcvTestFuncName  << ":" << m_legacyTestFunc << endl;
         }

         const char *DcvInitFuncName = "DCV_INIT_FUNCTION";
         if (!GetTaskParameter (DcvInitFuncName, m_legacyInitFunc, "No String"))
         {
            // DCV_INIT_FUNCTION function is not required for all Xseries
            // diags, so do not treat it as an error if undefined.
            if (DCVTrace) cout << "Parameter " << DcvInitFuncName << " not found." << endl;
         }
         else
         {
            if (DCVTrace) cout << "Parameter " << DcvInitFuncName  << ":" << m_legacyInitFunc << endl;
         }

         const char *DcvCleanupFuncName = "DCV_CLEANUP_FUNCTION";
         if (!GetTaskParameter (DcvCleanupFuncName, m_legacyCleanupFunc, "No String"))
         {
            // DCV_CLEANUP_FUNCTION function is not required for all Xseries
            // diags, so do not treat it as an error if undefined.
            if (DCVTrace) cout << "Parameter " << DcvCleanupFuncName << " not found." << endl;
         }
         else
         {
            if (DCVTrace) cout << "Parameter " << DcvCleanupFuncName  << ":" << m_legacyCleanupFunc << endl;
         }

         // Parse the characterization parameter list to add the parameter to
         // the characterization parameter table.
         const char *DcvCharParamList = "DCV_CHAR_PARAM_LIST";
         StringS     CharParamList;
         if (GetTaskParameter (DcvCharParamList, CharParamList, "No String"))
         {
            AddCharParameter (DcvCharParamList, DcvCharParamList, CharParamList);
            
            int     position;
            int     start;
            int     total_len;
            int     current_len;
            int     space;
            StringS substr;

            if (DCVTrace) cout << "Parameter " << DcvCharParamList  << ":" << CharParamList << endl;

            position    = -1;
            start       = 0;
            total_len   = CharParamList.Length();

            do {
               IntS        int_data;
               UnsignedS   unsign_data;
               FloatS      float_data;
               BoolS       bool_data;
               StringS     string_data;

               if (total_len == 0) break;

               position = CharParamList.Find(",", position + 1);
               if (position == -1) current_len = total_len - start + 1;
               else                current_len = position - start;

               substr = CharParamList.Substring(start, current_len);
               while (1)
               {   
                  space = substr.Find(" ", 0);
                  if (space == -1) break;
                  substr.Erase(space, 1);
               }
               start  = position + 1;

               if (DCVTrace) cout << "sub_str=" << substr << endl;

               if (substr != "")
               {
                  UTL::SV_TYPE    par_type;

                  if (GetTaskParamType(substr, par_type))
                  {
                     switch (par_type)
                     {
                        case SV_INT:
                        default:
                           if (GetTaskParameter (substr, int_data, 0))
                           {
                              AddCharParameter (substr, substr, int_data);
                           }
                           break;
                        case SV_UINT:
                           if (GetTaskParameter (substr, unsign_data, 0))
                           {
                              AddCharParameter (substr, substr, unsign_data);
                           }
                           break;
                        case SV_FLOAT:
                           if (GetTaskParameter (substr, float_data, 0.0))
                           {
                              AddCharParameter (substr, substr, float_data);
                           }
                           break;
                        case SV_BOOL:
                           if (GetTaskParameter (substr, bool_data, 0))
                           {
                              AddCharParameter (substr, substr, bool_data);
                           }
                           break;
                        case SV_STRING:
                           if (GetTaskParameter (substr, string_data, 0))
                           {
                              AddCharParameter (substr, substr, string_data);
                           }
                           break;
                     }
                  }
               }
            } while (position != -1);
         }

         if (!LegacySetupDone())
         {
            UTL_SYSTEMDIAG::InitDcvTask(
               m_legacyInitFunc,
               m_legacyTestFunc,
               m_legacyCleanupFunc,
               m_legacyLibraryName,
               UTL_SYSTEMDIAG::dcv_Legacy_XS_MS);  // Pins s/b irrelevant at task init time.
            LegacySetupDone(true);
         }
      }  //InitParams()

      void TaskSetup()                // Hardware setup
      {
         // Hardware setup should be done here.
         if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
      }

      void DCVTaskExecute()        // Used to execute a Task
      {
         if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

         //For the bridge environment, calling this function once in the
         //above init function worked fine.  In the SMC+ environment this
         //does not work because we need to change which library is open as
         //we're cycling through tasks, therefore we need to call the init
         //function here when the library changes.

         //The physical driver that this function calls does the following:
         //If the library specified for the current task doesn't match the current open
         //library it closes the current open library and opens the requested library.

         UTL_SYSTEMDIAG::InitDcvTask(
               m_legacyInitFunc,
               m_legacyTestFunc,
               m_legacyCleanupFunc,
               m_legacyLibraryName,
               UTL_SYSTEMDIAG::dcv_Legacy_XS_MS);  // Pins s/b irrelevant at task init time.
         
          // Get all pins that match the Hardware Type Attribute in Task Description
         const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();
         PinML pins = convertIPinML_to_PinML(taskConfiguredIPinML);
         UTL_SYSTEMDIAG::CallDcvTask(m_legacyTestFunc, m_legacyLibraryName,
                                     UTL_SYSTEMDIAG::dcv_Legacy_XS_MS, pins);
      }

      // The parameter is commented out to avoid compiler warnings re: unused args.
      void TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
      {
	 //
	 // Undo your hardware setup here. This function will be called in case of a user reset.

	 if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;
      }

      void UpdateCharParams()         // Used to update Char parameters
      {
	 //
	 // This function is called when the characterization parameters are
	 // modified and should be used to validate the input values for the
	 // characterization parameters.

	 if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

      }
};

UDSTASK_CLASS(XSTestscapeTask)


