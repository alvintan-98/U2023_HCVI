//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2010 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Michael P. Bruno
// Module: HsioTasks.cpp
// Created: January 18, 2011
// Description:
//             Implementation of HSIO tasks.
//
// History:
//            2010/09/30  -mpb- Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#if !defined(PIN_GROUP_ID_HXX)
#endif

#if !defined(INCLUDED_DCVBASE_H)
#include<DCVBase.h>
#endif

#if !defined(UDSDIAGSUPPORT_H)
#endif

#if !defined(SYSTEM_APPS_DRVR_H)
#endif

#if !defined(SYSTEM_DIAG_H)
#include "SYSTEMDiag.h"  //for UTL_SYSTEMDIAG access
#endif

#include <string.h>

using namespace UTL;
using namespace std;

class HsioTasks : public DCVBase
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
         if(DCVTrace) std::cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

         //Find DCV_TEST_LIB parameter.
         const StringS DcvTestLibName = "DCV_TEST_LIB";
         if (!GetTaskParameter (DcvTestLibName, m_legacyLibraryName, "No String"))
         {
            // TODO:  replace with call to UTL_ReportError
            std::cout << "Parameter " << DcvTestLibName << " not found." << endl;
            //rval = UDS::ERROR;
         }
         else
         {
            m_legacyLibraryName += ".so";

            if(DCVTrace) std::cout << "Parameter " << DcvTestLibName  << ":" << m_legacyLibraryName << endl;

         }

         //Find DCV_TEST_FUNCTION parameter.
         //This parameter points to the proper function in the legacy
         //library that is required by the current task.
         const StringS DcvTestFuncName = "DCV_TEST_FUNCTION";
         if (!GetTaskParameter (DcvTestFuncName, m_legacyTestFunc, "No String"))
         {
            std::cout << "Parameter " << DcvTestFuncName << " not found." << endl;
            //rval = UDS::ERROR;
         }
         else
         {
            if(DCVTrace) std::cout << "Parameter " << DcvTestFuncName  << ":" << m_legacyTestFunc << endl;

         }
#if 0 //HSIO doesn't have DCV_INIT_FUNCTION and DCV_CLEANUP_FUNCTION functions
         //Find DCV_INIT_FUNCTION parameter.
         const StringS DcvInitFuncName = "DCV_INIT_FUNCTION";
         if (!GetTaskParameter (DcvInitFuncName, m_legacyInitFunc, "No String"))
         {
            std::cout << "Parameter " << DcvInitFuncName << " not found." << endl;
            //rval = UDS::ERROR;
         }
         else
         {
            if(DCVTrace) std::cout << "Parameter " << DcvInitFuncName  << ":" << m_legacyInitFunc << endl;
         }

         //Find DCV_CLEANUP_FUNCTION parameter.
         const StringS DcvCleanupFuncName = "DCV_CLEANUP_FUNCTION";
         if (!GetTaskParameter (DcvCleanupFuncName, m_legacyCleanupFunc, "No String"))
         {
            std::cout << "Parameter " << DcvCleanupFuncName << " not found." << endl;
            //rval = UDS::ERROR;
         }
         else
         {
            if(DCVTrace) std::cout << "Parameter " << DcvCleanupFuncName  << ":" << m_legacyCleanupFunc << endl;
         }
#endif
         // ============ Char Parameters
         // Parse the char parameter list to add the parameter to the char
         // parameter table.
         const StringS DcvCharParamList = "DCV_CHAR_PARAM_LIST";
         StringS     CharParamList;
         if (GetTaskParameter (DcvCharParamList, CharParamList, "No String"))
         {
            AddCharParameter (DcvCharParamList, DcvCharParamList, CharParamList);
            
            IntS    position;
            IntS    start;
            IntS    total_len;
            IntS    current_len;
            IntS    space;
            StringS substr;

            if(DCVTrace) std::cout << "Parameter " << DcvCharParamList  << ":" << CharParamList << endl;

            position    = -1;
            start       = 0;
            total_len   = CharParamList.Length();

            do
            {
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

               if(DCVTrace) std::cout << "sub_str=" << substr << endl;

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
      }   //InitParams

      void TaskSetup() // Hardware setup
      {
         // Hardware setup should be done here.
         if(DCVTrace) std::cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
      }

      void DCVTaskExecute()        // Used to execute a Task
      {

         //
         // Basic task attributes
         if(DCVTrace) std::cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

         // Get all pins that match the Hardware Type Attribute in Task Description
         const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();
         PinML pins = convertIPinML_to_PinML(taskConfiguredIPinML);
         UTL_SYSTEMDIAG::CallDcvTask(m_legacyTestFunc, m_legacyLibraryName,
                                     UTL_SYSTEMDIAG::dcv_Legacy_HSIO, pins);

      }

      // The parameter is commented out to avoid compiler warnings re: unused args.
      void TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
      {
	 //
	 // Undo your hardware setup here. This function will be called in case of a user reset.

	 if(DCVTrace) std::cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

      }

      void UpdateCharParams()         // Used to update Char parameters
      {
	 //
	 // This function is called when the characterization parameters are
	 // modified and should be used to validate the input values for the
	 // characterization parameters.

	 if(DCVTrace) std::cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

      }
};

UDSTASK_CLASS(HsioTasks)
