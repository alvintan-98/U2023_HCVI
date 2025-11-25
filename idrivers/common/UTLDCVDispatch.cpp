/*************************************************************************\
* (c) Copyright 2002-2017, LTX-Credence Corporation                       *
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
//		UTL DCV DISPATCH
//
//	The internal standard DCV dispatcher class
///////////////////////////////////////////////////////

#include "UnisonDriver.h"
#include "UnisonPlugin.h"
#include "UTLDCVDispatch.h"

#include "instrument_generic/generic/Instrument.h"


namespace UTL {

UTL_DCV_DISPATCH* UTL_DCV_DISPATCH::m_instance = NULL;

UTL_DCV_DISPATCH* UTL_DCV_DISPATCH::GetInstance()
{
	if(!m_instance)
		m_instance = new UTL_DCV_DISPATCH();

	return m_instance;
}

LTXC::DCVAPI::DiagStatus UTL_DCV_DISPATCH::Dispatch (const utl_IPinML& pins, UTL_DISPATCH_ACTION Action, const char* LibName, const char* TaskName, const char* HardwareType)
{
	if (!UpdateLibrary(LibName, HardwareType))
	{
		//opening a lib or calling OnLibraryLoad failed
		return LTXC::DCVAPI::DIAGSTATUS_ERROR;
	}

	DcvTaskBase * task = m_taskFactory.GetTask(TaskName);
	if (!task)
	{
		// Can't find task name in the factory
		std::string buff("In UTL_DCV_DISPATCH:Dispatch():\n  ");
		buff += "DCV_TEST_CLASS('";
		buff += TaskName;
		buff += "') was not registered by DCV_TEST_LIB '";
		buff += LibName;
		buff += "'\n";

		UTL_ReportError(UTL_ERR_INTERNAL, buff.c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return LTXC::DCVAPI::DIAGSTATUS_ERROR;
	}

	LTXC::DCVAPI::DiagStatus result = LTXC::DCVAPI::DIAGSTATUS_DONE;
	switch(Action)
	{
		case UTL_DCV_INIT_PARAMS:
			DebugPrint("UTL_DCV_DISPATCH::Read, UTL_DCV_INIT_PARAMS event.");
			task->InitParams(pins);
			break;
		case UTL_DCV_TASK_SETUP:
			DebugPrint("UTL_DCV_DISPATCH::Read, UTL_DCV_TASK_SETUP event.");
			task->TaskSetup(pins);
			break;
		case UTL_DCV_TASK_EXECUTE:
			DebugPrint("UTL_DCV_DISPATCH::Read, UTL_DCV_TASK_EXECUTE event.");
			// Only task->Execute method return value is taken.
			result = task->Execute(pins);
			break;
		case UTL_DCV_TASK_CLEANUP:
			DebugPrint("UTL_DCV_DISPATCH::Read, UTL_DCV_TASK_CLEANUP event.");
			task->TaskCleanup(pins);
			break;
		case UTL_DCV_UPDATE_CHAR_PARAMS:
			DebugPrint("UTL_DCV_DISPATCH::Read, UTL_DCV_UPDATE_CHAR_PARAMS event.");
			task->UpdateCharParams(pins);
			break;
		case UTL_DCV_UNLOAD_LIBRARY:
			DebugPrint("UTL_DCV_DISPATCH::Read, UTL_DCV_UNLOAD_LIBRARY event.");
			CloseLibrary();
			break;
		// Note from Lew:
		// Do not put a "default" here.  (Let the compiler complain about missing enum's).
	}

	return result;
}

// find diagnostic DLL file in the standard locations.
// Returns an empty string if the file is not found.
// The standard locations, in the order they are searched, are:
//    The software installation directory for the current instrument.
//    $LTXC_DIAG_PATH
//    $CUSTOMER_DIR/unison/dcv/tasklibs
//    $CUSTOMER_DIR/plugins/diagnostics/tasklibs
//    $CUSTOMER_DIR/plugins/idrivers/required/system/diag/M.n
//    $TRILLIUM_DIR/unison/dcv/tasklibs
// Sub-directories in each path will be searched recursively before proceeding to the next top-level path.
// LTXC_DIAG_PATH is optional, and allows developers to test a new library without running a private build.
// $CUSTOMER_DIR/unison/dcv/tasklibs and $CUSTOMER_DIR/plugins/diagnostics/tasklibs
// are the "standard" locations for the diag libraries.
// $CUSTOMER_DIR/plugins/idrivers/required/system/diag/M.n is needed so 3rd party diags can find
// the StandardDiagTask object in libsystem.so.
// There's no way to get from /opt/unison_addons to $CUSTOMER_DIR using a relative path in the libName.
// $TRILLIUM_DIR/unison/dcv/tasklibs is deprecated, and should be removed from the list in U5.0.

std::string UTL_DCV_DISPATCH::FindLib(std::string const &libName, std::string const &hwTypes)
{
    std::string diagPath(getInstallDir(hwTypes.c_str()));

    char *ltxc_diag_path = getenv("LTXC_DIAG_PATH");
    if ( ltxc_diag_path ) {
      if ( !diagPath.empty() )
        diagPath += ":";
      diagPath += ltxc_diag_path;
    }

    std::string file(FindLibInPath(diagPath, libName));
    if ( file.empty() ) {
      // search $CUSTOMER_DIR/unison/dcv/tasklibs
      const char *cdEnv = getenv("CUSTOMER_DIR");
      if ( cdEnv ) {
        std::string dcvPath = std::string(cdEnv) + "/unison/dcv/tasklibs";
        file = UTL::Plugin::FindPathFile(UTL::Plugin::GetPathFiles(dcvPath), libName);

        if ( file.empty() ) {
          // search $CUSTOMER_DIR/plugins/diagnostics/tasklibs
          file = UTL::Plugin::FindPathFile(UTL::Plugin::GetPathFiles(UTL::Plugin::GetDiagnosticTasklibPaths()), libName);

          if ( file.empty() ) {
            // Get libsystem.so 
            std::vector<UTL::Plugin::PathInfo> systemDiag = UTL::Plugin::GetRequiredInstrumentDriverPaths("system", "diag");
            if ( !systemDiag.empty() ) {
              file = UTL::Plugin::FindPathFile(UTL::Plugin::GetPathFiles(systemDiag[0].libPath), libName);
            }
          }
        }
      }
    }

    return file;
}

void UTL_DCV_DISPATCH::DebugPrint(const char * Message)
{
	if (m_dispatchTrace)
	{
		std::cout << Message << std::endl;
	}
}

// Checks if 'LibName' library is already loaded. 
// If not loads the library and causes task factory be initialized.
// If there was different library loaded before it will be closed.
bool UTL_DCV_DISPATCH::UpdateLibrary(const char * LibName,
	const char *hwType)
{
	DebugPrint("UTL_DCV_DISPATCH::UpdateLibrary.");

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
std::string UTL_DCV_DISPATCH::GetFirstHwTypeName(const char * hwTypeName)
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

// Get the software installation directory for the current instrument.  This
// works for both LTXC and third-party instruments.
std::string &UTL_DCV_DISPATCH::getInstallDir(const char *hwtype)
{
	using namespace LTXC;
	static std::string installDir = "";  // Clear the string on each entry to this function

	std::string hwtypeStr(hwtype);
	// Comma and space are the allowed delimiters in the hwtype string.
	std::string delimiters = ", ";
	// Skip delimiters at beginning, then find first "non-delimiter".
	std::string::size_type lastPos = hwtypeStr.find_first_not_of(delimiters, 0);
	std::string::size_type pos = hwtypeStr.find_first_of(delimiters, lastPos);
	while (std::string::npos != pos || std::string::npos != lastPos)
	{
		std::string oneName( hwtypeStr.substr(lastPos, (pos-lastPos)).c_str() );
		// Get the resource group (list) corresponding to the current hardware
		// type (e.g. EXP48, VIS16, DPIN96).  The group will have one resource per
		// installed pin of that hardware type.
		LTXC::Core::Resource resourceGroup(oneName);
		if (resourceGroup.isEquivalent(Core::Resource("Core::NullResourceGroup"))) {
			// If the resource group is null (empty), the hardware type name
			// corresponds to an uninstalled instrument.  Find the next hardware
			// type name, resuming where the last search stopped.  Once again, skip
			// delimiters, and then find the first non-delimiter.  
			lastPos = hwtypeStr.find_first_not_of(delimiters, pos);
			pos = hwtypeStr.find_first_of(delimiters, lastPos);
			continue;
		}

		// Get the Instrument object that this resource group belongs to.
		try {
			Core::Instrument &inst = resourceGroup.getInstrument();

			// Finally, get the software install directory root for this instrument,
			// and append the sub-directory name where the diag library(s) are found.
			installDir = inst.getInstallDir();
			installDir += "/diagnostics";
		}
		catch (Cosmos::RuntimeError const&) {
			// This is here to handle the case of FXTMU, where one resource group is
			// associated with multiple instrument names, for example:
			//   TH_TMBD_DIR_REFCLK
			//   TH_TMBD_DIR
			// For exception cases like this, the only supported install dir is the
			// default dir.
			// FX digital is another example:
			//   TH_PECFX
			//   TH_TMBD_DIR
			const char *customerDir = getenv("CUSTOMER_DIR");
			if (! customerDir) {
				// Did not expect this; since we're already in a catch block, just
				// re-throw the first exception.
			throw;
			}
		}

		break;
	}  // while

	// In the case where no installed instruments were found for listed hardware
	// types, this will return the empty string.
	return installDir;
}

std::string UTL_DCV_DISPATCH::FindLibInPath (std::string path, std::string libName)
{
    std::string delimiters = ":";
    //
    // tokenize the path string

    // skip delimiters at beginning.
    std::string::size_type lastPos = path.find_first_not_of(delimiters, 0);

    // find first "non-delimiter".
    std::string::size_type pos = path.find_first_of(delimiters, lastPos);

    while (std::string::npos != pos || std::string::npos != lastPos)    // loop over individual directories
    {
        std::string subPath = path.substr(lastPos, pos - lastPos); // one directory from path
        std::string fullPath = subPath + "/" + libName;            // directory + libname is the full path to check for the file
        if (access(fullPath.c_str(), X_OK) == 0)                   // check for executable file at that location
        {
             return fullPath;         // found it
        }

        //
        // File wasn't in this directory, so we are going to recursively search its subdirectories
        DIR *dir = opendir(subPath.c_str());
        if (dir)
        {
            //
            // build a path out of subdirectories
            std::string subdirPath;
            struct dirent *dp;
            errno = 0;
            while (true)
            {
                dp = readdir(dir);
                if (dp == NULL || errno != 0)
                    break;

                if (!strcmp(dp->d_name, ".") || !strcmp(dp->d_name, ".."))
                    continue;
                std::string subDir = subPath + "/" + dp->d_name;
                struct stat statbuf;
                stat (subDir.c_str(), &statbuf);
                if (S_ISDIR(statbuf.st_mode))
                    subdirPath += ":" + subDir;
            }
            closedir (dir);
            //
            // recursively call this function on subdirPath
            if (!subdirPath.empty())
            {
                std::string subdirFile = FindLibInPath (subdirPath, libName);
                if (!subdirFile.empty())
                    return subdirFile; // found it
            }
        }

        // skip delimiters.  Note the "not_of"
        lastPos = path.find_first_not_of(delimiters, pos);

        // find next "non-delimiter"
        pos = path.find_first_of(delimiters, lastPos);
    }
    return std::string(); // failed, return empty string
}

bool UTL_DCV_DISPATCH::OpenLibrary(const char * LibName,
	const char *hwType)
{
	DebugPrint("UTL_DCV_DISPATCH::OpenLibrary.");

	// 1. Open the shared library.  The library name comes from the XML task
	// description file.  The path name must be constructed first, and then the
	// library name is appended to the path name.

	// 1a. First look in LD_LIBRARY_PATH, which by definition overrides all other paths
	std::string pathName(LibName);
	m_libHandle = dlopen(pathName.c_str(), (RTLD_NOW | RTLD_LOCAL));
	if (m_libHandle == 0) 
	{
		// 1b. try to look in the 3rd party install directory or
		// in the install directory for internal DCV instruments
		pathName = FindLib(LibName, hwType);
		if (pathName.length() != 0)
		{
			//printf( "\tLoading diag library from install directory for internal DCV instruments: %s\n", pathName.c_str() ); // dg 10/09/2013 debug trace
			m_libHandle = dlopen(pathName.c_str(), (RTLD_NOW | RTLD_LOCAL));
		}
		else {
			//Still can't find it. Restore the pathName variable so the error messages make sense.
			pathName = LibName;
		}
    }

	if (m_libHandle == 0) 
	{
		std::string buff("In UTL_DCV_DISPATCH::OpenLibrary():\n  ");
		buff += "Unable to open DCV_TEST_LIB('";
		buff += pathName + "').\n  ";
		buff += dlerror();
		buff += "\n";
		// Lack of /path/name in the error message implies it was looking in LD_LIBRARY_PATH
		UTL_ReportError(UTL_ERR_INTERNAL, buff.c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return false;
	}

	// 2. Run the instantiator function, "OnLibraryLoadUnison()", which is an "extern C" (symbol has no parameters)
	// which registers each wrapper class in factory object,
	bool (*ptr_OnLibraryLoad)(TaskFactory<DcvTaskBase>&);
	ptr_OnLibraryLoad = (bool (*)(TaskFactory<DcvTaskBase>&)) dlsym(m_libHandle, "OnLibraryLoad");
	if (!ptr_OnLibraryLoad)
	{
		std::string buff("In UTL_DCV_DISPATCH::OpenLibrary():\n  ");
		buff += "Unable to find dlsym 'OnLibraryLoad()' in DCV_TEST_LIB '";
		buff += LibName;
		buff += "'\n  ";
		buff += dlerror();
		buff += "\n";

		// Close now, in case UTL_ReportError() does not return.
		int closeStatus = dlclose(m_libHandle);
		m_libHandle = 0;
		UTL_ReportError(UTL_ERR_INTERNAL, buff.c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
		if (closeStatus != 0)
		{
			UTL_ReportError(UTL_ERR_INTERNAL, "Unable to close shared library",
				NO_SITES, StringS(pathName.c_str()), __FILE__, __LINE__);
		}
		return false;
	}
	// register tasks in m_taskFactory
	(*ptr_OnLibraryLoad)(m_taskFactory);

	// m_taskFactory will be freed in CloseLibrary

	return true;
}

void UTL_DCV_DISPATCH::CloseLibrary()
{
	DebugPrint("UTL_DCV_DISPATCH::CloseLibrary.");

    // Make sure the library has already been opened 163665
    if (!m_libHandle)
        return;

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
		std::string buff("In UTL_DCV_DISPATCH::CloseLibrary():\n  ");
		buff += "Unable to close shared library '";
		buff += m_previousLibName.c_str();
		buff += "'\n";
		UTL_ReportError(UTL_ERR_INTERNAL, buff.c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return;
	}
}

} // end of namespace UTL
