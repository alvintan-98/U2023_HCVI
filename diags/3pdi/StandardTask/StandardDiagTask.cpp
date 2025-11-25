/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// Standard Diagnostic task for 3rd party diag development.
// This is part of the infrastructure code for 3rd party diag support.  The
// source code is not delivered as part of the 3rd party package.
//
// This is a UDStask derived class, that is, a native Unison diag task.
// It is the task that is invoked by SMC+ when a diag task is run.  It is
// responsible for setting up characterization parameters, and calling the
// appropriate diag code at the Unison physical driver level, via the 3rd
// party diag dispatcher.
// 
// 2012-04-20  B. White      Created
//

#include "StandardDiagTask.h"

using namespace UTL;
using namespace std;


// Initialize Task data, in particular, characterization parameters, task
// library name, and task (class) name.
void StandardDiagTask::InitParams()
{
    if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

    // DCV_TEST_LIB is a task parameter from the global task list (XML task
    // descriptions).  It specifies the name of the shared library that will
    // be dlopen'ed by the dispatcher.
    const char *DcvTestLibName = "DCV_TEST_LIB";
    if (!GetTaskParameter (StringS(DcvTestLibName), m_legacyLibraryName, "No String"))
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
            "StandardDiagTask::InitParams: DCV_TEST_LIB parameter not found.",
            NO_SITES, GetInternalName(), __FILE__, __LINE__);
    }
    else
    {
        m_legacyLibraryName += ".so";

        if (DCVTrace) cout << "Parameter " << DcvTestLibName  << ":" << m_legacyLibraryName << endl;
    }
    const char *DcvTestClassName = "DCV_TEST_CLASS";
    if (!GetTaskParameter (DcvTestClassName, m_legacyClassName, "No String"))
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
            "StandardDiagTask::InitParams: DCV_TEST_CLASS parameter not found.",
            NO_SITES, GetInternalName(), __FILE__, __LINE__);
    }
    else
    {
        if (DCVTrace) cout << "Parameter " << DcvTestClassName  << ":" << m_legacyClassName << endl;
    }

    // Characterization parameters will be created from a list of names
    // specified in the XML task description.
    // Parse the char parameter list to add the parameter to the char
    // parameter table.
    const char *DcvCharParamList = "DCV_CHAR_PARAM_LIST";
    StringS     CharParamList;
    if (GetTaskParameter (DcvCharParamList, CharParamList, "No String"))
    {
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
            IntS            int_data;
            UnsignedS       unsigned_data;
            FloatS          float_data;
            BoolS           bool_data;
            StringS         string_data;

            if (total_len == 0) {
                break;
            }

            // Char params are stored as a list of alpha-numberic names
            // separated by commas.  Discard whitespace.
            position = CharParamList.Find(",", position + 1);
            if (position == -1) {
                current_len = total_len - start + 1;
            }
            else {
                current_len = position - start;
            }

            substr = CharParamList.Substring(start, current_len);
            // This 'while' is needed because of the 'break' it encloses.
            while (1)
            {   
                space = substr.Find(" ", 0);
                if (space == -1) {
                    break;
                }
                substr.Erase(space, 1);
            }
            start  = position + 1;

            if (DCVTrace) cout << "CharParameter=" << substr << endl;

            if (substr != "")
            {
                UTL::SV_TYPE    parameter_type;

                if (GetTaskParamType(substr, parameter_type))
                {
                    // Now that the char param name and data type have been
                    // determined, create a new char param, and add it to the
                    // global task list.
                    switch (parameter_type)
                    {
                        case SV_INT:
                        default:
                            if (GetTaskParameter (substr, int_data, 0))
                            {
                                AddCharParameter (substr, substr, int_data);
                            }
                            break;
                        case SV_UINT:
                            if (GetTaskParameter (substr, unsigned_data, 0))
                            {
                                AddCharParameter (substr, substr, unsigned_data);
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
                else
                {
                    if (DCVTrace) cout << "Failed to find matchng char parameter " << substr << endl;
                }
            }
        } while (position != -1);
    }

    // Call the Init function in the dispatcher.  It will then call the init
    // function in the diag shared library.
    StringS hwtypeStr = GetHardwareTypeNames();  // new UDStask base class function
    const utl_IPinML taskFilteredIPinML = GetTaskFilteredPins();
    DcvDispatch(UTL_DCV_INIT_PARAMS,
           m_legacyClassName,
           m_legacyLibraryName,
           taskFilteredIPinML,
           hwtypeStr);
}

// The intent of TaskSetup() is to initialize the hardware. 
void StandardDiagTask::TaskSetup()
{
    if (DCVTrace)
    {
		std::cout << "\nExecuting -> " << GetInternalName() << "::TaskSetup();"
			<< " for HardwareTypeNames: " << GetHardwareTypeNames() << std::endl;
    }

    // Call the task's TaskSetup(iPins) function via the dispatcher.
    StringS hwtypeStr = GetHardwareTypeNames();
    const utl_IPinML taskFilteredIPinML = GetTaskFilteredPins();
    DcvDispatch(UTL_DCV_TASK_SETUP,
           m_legacyClassName,
           m_legacyLibraryName,
           taskFilteredIPinML,
           hwtypeStr);

}; // end TaskSetup()


// Call the task execute function in the diag task shared library.  This is
// accomplished by calling the dispatcher.
void StandardDiagTask::DCVTaskExecute()
{
    if (DCVTrace)
    {
        // Display basic task attributes
        cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;
        cout << " StandardDiagTask::BASIC TASK ATTRIBUTES" << endl;
        cout << "  InternalName: " << GetInternalName() << endl;
        cout << "  ExternalName: " << GetExternalName() << endl;
        cout << "  Description: " << GetDescription() << endl;
        cout << "  StdfName: " << GetSTDFName() << endl;
        cout << "  HardwareTypeNames: " << GetHardwareTypeNames() << endl;
    }

    // Get all selected tester pins for the current task.
    // GetTaskFilteredPins() will return only pins that match the hardware
    // type for the current task.
    const utl_IPinML taskFilteredIPinML = GetTaskFilteredPins();
    StringS hwtypeStr = GetHardwareTypeNames();  // new UDStask base class function
    DcvDispatch(UTL_DCV_TASK_EXECUTE,
           m_legacyClassName,
           m_legacyLibraryName,
           taskFilteredIPinML,
           hwtypeStr);
}

// Restore hardware settings after task execution.
// 'is_reset' indicates whether the reset button has been pressed.
// The parameter name is commented out to avoid compiler warnings re: unused args.
void StandardDiagTask::TaskCleanup(bool /*is_reset*/)
{
    // Undo your hardware setup here. This function will be called in case of
    // a user reset, as well as for normal task termination.

    if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

    // See comments in DCVTaskExecute().
    const utl_IPinML taskFilteredIPinML = GetTaskConfiguredPins();

    StringS hwtypeStr = GetHardwareTypeNames();  // new UDStask base class function
    DcvDispatch(UTL_DCV_TASK_CLEANUP,
           m_legacyClassName,
           m_legacyLibraryName,
           taskFilteredIPinML,
           hwtypeStr);
}

void StandardDiagTask::UpdateCharParams()
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    // The current characterization parameters values are always available by
    // calling GetCharParameter, regardless of whether any action is taken in
    // UpdateCharParams().

    if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

    // Call the task's UpdateCharParams(iPins) function via the dispatcher.
    StringS hwtypeStr = GetHardwareTypeNames();
    const utl_IPinML taskFilteredIPinML = GetTaskFilteredPins();
    DcvDispatch(UTL_DCV_UPDATE_CHAR_PARAMS,
           m_legacyClassName,
           m_legacyLibraryName,
           taskFilteredIPinML,
           hwtypeStr);
}


// This macro defines an 'instantiator' for the class.  This is necessary so
// the UDIAGS_ControlLayer (the native dispatcher for UDStasks) can lookup the
// class via dlsym(), using its un-mangled class name, and create an instance
// of the class.
UDSTASK_CLASS(StandardDiagTask)


