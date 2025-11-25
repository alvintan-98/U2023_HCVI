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

///////////////////////////////////////////////////////
//
//		EXAMPLE VI DCV  CUSTOM DISPATCH
//
//	replace "dummy" below with the name of your driver
//	resources, hardware type, and properties below are 
//	examples only and should be modified and added to 
//	the driver being created
//
///////////////////////////////////////////////////////

#include "UnisonDriver.h"
#include "vi_custom_dispatch_template.h"

// Uncomment the following line if you need to call the standard dispatcher
//#include "dev/DcvApiDispatch.h"

#include "instrument_generic/generic/Instrument.h"

namespace dummy_VI {

void dummy_VI_DCV_CUSTOM_DISPATCH::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value) 
{
	UTLDCVDispatchStruct& st =(UTLDCVDispatchStruct&) value;

	// If for some cases it is better to use standard dispatcher rather custom 
	// then you need to #include "dev/UTLDCVDispatch.h" and can do this:
	//
	// if(this task needs to be processed by standard dispatcher)
	// {
	//     st.Result = LTXC::DCVAPI::DcvStandardDispatch(pins, st.Action, st.LibName, st.TaskName, st.HardwareType);
	//     return;
	// }

	
	if (!UpdateLibrary(st.LibName, st.HardwareType))
	{
		//opening a lib or calling OnLibraryLoad failed
		st.Result = LTXC::DCVAPI::DIAGSTATUS_ERROR;
		return;
	}

	DcvTaskBase * task = m_taskFactory.GetTask(st.TaskName);
	if (!task)
	{
		// Can't find task name in the factory
		std::ostringstream buff;
		buff << "'" << st.TaskName << "'" << " task name is not registered." << std::endl;
		
		UTL_ReportError(UTL_ERR_GENERIC_WARNING, buff.str().c_str(), NO_SITES, StringS(st.LibName), __FILE__, __LINE__);
		st.Result = LTXC::DCVAPI::DIAGSTATUS_ERROR;
		return;
	}

	LTXC::DCVAPI::DiagStatus result = LTXC::DCVAPI::DIAGSTATUS_DONE;
	switch(st.Action)
	{
		case UTL_DCV_INIT_PARAMS:
			DebugPrint("dummy_VI_DCV_CUSTOM_DISPATCH::Read, UTL_DCV_INIT_PARAMS event.");
			task->InitParams(pins);
			break;
		case UTL_DCV_TASK_SETUP:
			DebugPrint("dummy_VI_DCV_CUSTOM_DISPATCH::Read, UTL_DCV_TASK_SETUP event.");
			task->TaskSetup(pins);
			break;
		case UTL_DCV_TASK_EXECUTE:
			DebugPrint("dummy_VI_DCV_CUSTOM_DISPATCH::Read, UTL_DCV_TASK_EXECUTE event.");
			// Only task->Execute method return value is taken.
			result = task->Execute(pins);
			break;
		case UTL_DCV_TASK_CLEANUP:
			DebugPrint("dummy_VI_DCV_CUSTOM_DISPATCH::Read, UTL_DCV_TASK_CLEANUP event.");
			task->TaskCleanup(pins);
			break;
		case UTL_DCV_UPDATE_CHAR_PARAMS:
			DebugPrint("dummy_VI_DCV_CUSTOM_DISPATCH::Read, UTL_DCV_UPDATE_CHAR_PARAMS event.");
			task->UpdateCharParams(pins);
			break;
		default:
			UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Diagnostic Dispatch: unknown event.", NO_SITES, StringS(st.LibName), __FILE__, __LINE__);
			result = LTXC::DCVAPI::DIAGSTATUS_ERROR;
	}

	st.Result = result;
}

void dummy_VI_DCV_CUSTOM_DISPATCH::DebugPrint(const char * Message)
{
	if (m_dispatchTrace)
	{
		std::cout << Message << std::endl;
	}
}

// Checks if 'LibName' library is already loaded. 
// If not loads the library and causes task factory be initialized.
// If there was different library loaded before it will be closed.
bool dummy_VI_DCV_CUSTOM_DISPATCH::UpdateLibrary(const char * LibName,
	const char *hwType)
{
	DebugPrint("dummy_VI_DCV_CUSTOM_DISPATCH::UpdateLibrary.");

	bool result = true;
	// Close the previous shared library if differs from 'LibName'
	if ((m_libHandle) && (m_previousLibName != LibName))
	{
		CloseLibrary();
	}

	// Open shared library, if it is not already open.
	if ((m_libHandle == 0) || (m_previousLibName != LibName)) 
	{
		result = OpenLibrary(LibName, hwType);
		m_previousLibName = LibName;
	}

	return result;
}

// Returns first hw type name from hwTypeName string
std::string dummy_VI_DCV_CUSTOM_DISPATCH::GetFirstHwTypeName(const char * hwTypeName)
{
	std::string hwTypeNameString(hwTypeName);
	size_t pos = hwTypeNameString.find_first_of(",");

	if ( pos != std::string::npos)
	{
		return hwTypeNameString.substr(0, pos);
	}

	//returns whole hw type string if there is not ',' char
	return hwTypeNameString;
};

// Get the sofotware installation directory for the current instrument.  This
// works for both LTXC and third-party instruments.
std::string &dummy_VI_DCV_CUSTOM_DISPATCH::getInstallDir(const char *hwtype)
{
	using namespace LTXC;
	static std::string installDir = "";  // Clear the string on each entry to this function
	
	// Install dir should be the same for all hw type names from hwtype string.
	// And so we can take first hw type name.
	std::string firstHwTypeName = GetFirstHwTypeName(hwtype);
	// Get the resource group (list) corresponding to the current hardware
	// type (e.g. EXP48, VIS16, DPIN96).  The group will have one resource per
	// installed pin of that hardware type.
	LTXC::Core::Resource resourceGroup(firstHwTypeName.c_str());

	// Get the Instrument object that this resource group belongs to.
	Core::Instrument &inst = resourceGroup.getInstrument();

	// Finally, get the software install directory root for this instrument,
	// and append the sub-directory name where the diag library(s) are found.
	installDir = inst.getInstallDir();
	installDir += "/diagnostics";

	return installDir;
}

bool dummy_VI_DCV_CUSTOM_DISPATCH::OpenLibrary(const char * LibName,
	const char *hwType)
{
	DebugPrint("dummy_VI_DCV_CUSTOM_DISPATCH::OpenLibrary.");

	// 1. Open the shared library.  The library name comes from the XML task
	// description file.  The path name must be constructed first, and then the
	// library name is appended to the path name.
	std::string pathName = getInstallDir(hwType) + "/" + std::string(LibName);
	m_libHandle = dlopen(pathName.c_str(), (RTLD_NOW | RTLD_LOCAL));
	if (m_libHandle == 0) 
	{
		std::ostringstream buff;
		buff << "Unable to open shared library " << LibName <<
			std::endl << dlerror() << std::endl;
		UTL_ReportError(UTL_ERR_GENERIC_WARNING, buff.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return false;
	}

	// 2. Run the instantiator function, "OnLibraryLoadUnison(Factory<DcvTaskBase>&)"
	// which registers each wrapper class in factory object,
	bool (*ptr_OnLibraryLoad)(TaskFactory<DcvTaskBase>&);
	ptr_OnLibraryLoad = (bool (*)(TaskFactory<DcvTaskBase>&)) dlsym(m_libHandle, "OnLibraryLoad");
	if (!ptr_OnLibraryLoad)
	{
		UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Unable to find 'OnLibraryLoad(TaskFactory<DcvTaskBase>&)' in shared library", NO_SITES, StringS(LibName), __FILE__, __LINE__);
		int closeStatus = dlclose(m_libHandle);
		m_libHandle = 0;
		if (closeStatus != 0)
		{
			UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Unable to close shared library", NO_SITES, StringS(LibName), __FILE__, __LINE__);
		}
		return false;
	}
	// register tasks in m_taskFactory
	(*ptr_OnLibraryLoad)(m_taskFactory);

	// m_taskFactory will be freed in CloseLibrary

	return true;
}

void dummy_VI_DCV_CUSTOM_DISPATCH::CloseLibrary()
{
	DebugPrint("dummy_VI_DCV_CUSTOM_DISPATCH::CloseLibrary.");

	// Look if optional OnLibraryUnload() function is exported by the library
	// and call one if found. Useful to let necessary cleanups take place.
	bool (*ptr_OnLibraryUnload)(void);
	ptr_OnLibraryUnload = (bool (*)(void)) dlsym(m_libHandle, "OnLibraryUnload");
	if (ptr_OnLibraryUnload)
	{
		(*ptr_OnLibraryUnload)();
	}

	m_taskFactory.Clear();

	// Close the shared library
	int closeStatus = dlclose(m_libHandle);
	m_libHandle = 0;
	if (closeStatus != 0)
	{
		UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Unable to close shared library", 
						NO_SITES, StringS(m_previousLibName.c_str()), __FILE__, __LINE__);
		return;
	}
}

} // end of namespace dummy_VI
