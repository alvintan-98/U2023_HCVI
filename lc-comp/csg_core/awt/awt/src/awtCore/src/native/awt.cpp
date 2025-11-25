#include "stgcore/licensing/client/Check.h"
LICENSE_CHECK_WITH_GUI_ERROR("Development");

// Will add arg monitor class later, for now just getting the build and launch running again.
// it is also planned to make this a generic loader, so awt references will be removed when
// time permits.

#if (defined(WIN32) || defined(_WINDOWS)) // Might move to header define

// Used later to allow quick os check without muiltiple defined check.
	#define WINDOWS_WAVETOOL

	#define _CRT_SECURE_NO_DEPRECATE // Prevent some of the strict string() function checks.
	#define _USE_32BIT_TIME_T // For Visual Studio 2005: Use 32bit timeb until 64bit version is verified.

	#define AWT_VERSION_INSTALL_PREFIX ""
	#define AWT_VERSION ""
	#define BUILD_OS ""
	#define	AWT_VERSION_DSP_LIBRARY_PATH ""
	#define AWT_VERSION_SELECT_BIN ""
	#define AWT_JRE_RUNTIME ""

	#include <windows.h>
	#include <process.h>
#endif


#include <stdexcept>
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <sstream>
#include <cstring>

#ifdef WINDOWS_WAVETOOL

	#define _TEST_FILE_EXIST_(f, b) { DWORD dwAttrib = GetFileAttributes(f); b = (((dwAttrib != FILE_ATTRIBUTE_DIRECTORY) && (dwAttrib != 0xffffffff)) ? true : false); }
	#define _TEST_IS_DIRECTORY_(f, b) { DWORD dwAttrib = GetFileAttributes(f); b = (((dwAttrib == FILE_ATTRIBUTE_DIRECTORY) && (dwAttrib != 0xffffffff)) ? true : false); }

	#define _LOAD_DYNAMIC_LIBRARY_          LoadLibrary
	#define _GET_DYNAMIC_LIB_FUNCTION_      GetProcAddress
	#define _UNLOAD_DYNAMIC_LIBRARY_        FreeLibrary

	#define SYSTEM_JAVA "javaw.exe"
	#define GETCWD _getcwd
	#define EXECVE _execve

	const std::string dirSep("\\");

#else

	#define UNIX_WAVETOOL

	#include <dlfcn.h>
	#include <sys/stat.h>
	#include <unistd.h>

	#define _TEST_FILE_EXIST_(f, b) { struct stat lbuf;  b = (stat(f, &lbuf) ? false : true); if (b) b = (S_IFDIR != (lbuf.st_mode & S_IFDIR)); }
	#define _TEST_IS_DIRECTORY_(f, b) { struct stat lbuf;  b = (stat(f, &lbuf) ? false : true); if (b) b = (S_IFDIR == (lbuf.st_mode & S_IFDIR)); }

	#define _LOAD_DYNAMIC_LIBRARY_(n)       dlopen(n, RTLD_LOCAL | RTLD_LAZY)
	#define _GET_DYNAMIC_LIB_FUNCTION_      dlsym
	#define _UNLOAD_DYNAMIC_LIBRARY_        dlclose

	#define SYSTEM_JAVA "java"
	#define GETCWD getcwd
	#define EXECVE execve

    const std::string dirSep("/");

#endif

#define SHOW_DEBUG false

const std::string& convertToShortFileName(std::string& fileName);


int main(int argc, char *argv[], char *envp[]);

bool testFileExists(std::string& fileName, bool convertFirst = false);
bool fullBaseDir(const std::string& testStr, std::string& baseDir);
void strReplace(std::string& str, int fromCh, int toCh);
bool findLaunchInfo(std::string& shortLaunchName, std::string& fullLaunchName, std::string& launchFrom);
bool findLauchFile(const std::string& toLaunch, std::string& launchFile, const std::string& launchFrom, const std::string& altSearchPath, const std::string& versionSelector = "");

char * const * toConstCharArray(std::vector<char *>& inArray)
{
 	return &inArray[0];
}

int main(int argc, char *argv[], char *envp[])
{
	// Will add arg monitor class later, for now just getting the build and launch running again.
	bool showDebug = SHOW_DEBUG;

	std::map<std::string, std::string, std::less<std::string> > l_envArgs;
	size_t idx = 0;
	if (envp != NULL) {
		while (envp[idx] != NULL) {
			std::string testEnv(envp[idx]);
			size_t curPos = testEnv.find_first_of("=");
			if (std::string::npos == curPos) l_envArgs[testEnv] = std::string("");
			else l_envArgs[testEnv.substr(0, curPos)] = testEnv.substr(curPos+1, std::string::npos);
			idx++;
		}
	}

	std::map<std::string, std::string, std::less<std::string> >::iterator l_envIter;

    std::string l_javaCmd(SYSTEM_JAVA);
    std::string l_jarFile("");
	std::string l_awtStartDir, l_awtCmd, l_awtLongCmd;

    findLaunchInfo(l_awtCmd, l_awtLongCmd, l_awtStartDir);
    bool l_foundAwtJar = findLauchFile("awt.jar", l_jarFile, l_awtStartDir, AWT_VERSION_INSTALL_PREFIX);

    std::string l_findJavaDir("");
#ifdef WINDOWS_WAVETOOL
	if (l_envArgs.end() != (l_envIter = l_envArgs.find("JAVA_HOME"))) {
		l_findJavaDir = l_envIter->second;
		l_findJavaDir += dirSep + "bin";
 	}
#else
// LinuxNext we need 64 bit version so lets use the one on the system
/*	if (l_envArgs.end() != (l_envIter = l_envArgs.find("LTXHOME"))) {
		l_findJavaDir = l_envIter->second;
		l_findJavaDir += "/vendor/jre/bin";
 	}
    else {
        size_t l_lastDirLoc = l_awtStartDir.find_last_of("/\\");
		if ((l_awtStartDir.length() > 0) && (std::string::npos != l_lastDirLoc)) {
		    l_findJavaDir = l_awtStartDir.substr(0, l_lastDirLoc) + "/vendor/jre/bin";
		}
	}
*/
#endif
    bool l_foundJava = findLauchFile(SYSTEM_JAVA, l_javaCmd, l_findJavaDir, "");

	if (showDebug) {
		std::cout << "AWT Version          : " << AWT_VERSION << std::endl;
		std::cout << "AWT Build Date       : " << __DATE__ << std::endl;
		std::cout << "AWT Build Time       : " << __TIME__ << std::endl;
		std::cout << "AWT Build OS         : " << BUILD_OS << std::endl;
		std::cout << "AWT DSP PATH         : " << AWT_VERSION_DSP_LIBRARY_PATH << std::endl;
		std::cout << "AWT VERSION PATH     : " << AWT_VERSION_INSTALL_PREFIX << std::endl;
		std::cout << "AWT VERSION SELECTOR : " << AWT_VERSION_SELECT_BIN << std::endl;
		std::cout << "AWT JAVA RUNTIME     : " << AWT_JRE_RUNTIME << std::endl;
		std::cout << "Start Directory      : " << l_awtStartDir << std::endl;
		std::cout << "Found awt.jar in     : " << l_jarFile << std::endl;
		std::cout << "Found java in        : " << l_javaCmd << std::endl;
	}


	// Lets build up the exec script now


	//std::string l_awtTool("com.credence.tool.awt.AnalogWavetool");


	if ((!l_foundJava) && (l_envArgs.end() != (l_envIter = l_envArgs.find("PATH")))) {
		std::string l_path(l_envIter->second);
                strReplace(l_path, ':', ' ');
                std::istringstream l_is(l_path);
                while (!l_foundJava && !l_is.eof()) {
                        std::string l_test("");
                        l_is >> l_test;
                        l_test += dirSep + SYSTEM_JAVA;
                        l_foundJava = testFileExists(l_test);
                        if (l_foundJava) l_javaCmd = l_test;
                }
	}

	if (!l_foundJava) l_javaCmd = SYSTEM_JAVA;

	// Not finding the exact Java is no biggie, however not finding the awt.jar is a terminiation error.

	if (!l_foundAwtJar) {
		// lets try the command line to see if that lets us know where the jar is.
		if ((!l_foundAwtJar) && (l_envArgs.end() != (l_envIter = l_envArgs.find("PATH")))) {
			// Time to scan the path.
			std::string l_path(l_envIter->second);
			strReplace(l_path, ':', ' ');
			std::istringstream l_is(l_path);
			while (!l_foundAwtJar && !l_is.eof()) {
				std::string l_test("");
				l_is >> l_test;
				l_test += dirSep + "awt.jar";
				l_foundAwtJar = testFileExists(l_test);
				if (l_foundAwtJar) {
                    l_jarFile = l_test;
                    l_foundAwtJar = findLauchFile("awt.jar", l_jarFile, l_awtStartDir, "");
                }
			}
		}
	}

	if (!l_foundAwtJar) {
		std::cerr << "ERROR: Cannot find AWT component: " << l_jarFile << std::endl;
		return 1;
	}

    if ((l_envArgs.end() == l_envArgs.find("AWT_CONFIG_PATH")) && (l_envArgs.end() == l_envArgs.find("AWT_CUSTOM_PROPERTIES_PATH"))) {
		l_envArgs["AWT_CONFIG_PATH"] = l_awtStartDir + dirSep;
		l_envArgs["AWT_CUSTOM_PROPERTIES_PATH"] = l_awtStartDir + dirSep + "AwtCustomizations.properties";
	}

	std::vector<std::string> l_cmdArgs;

	l_cmdArgs.push_back(convertToShortFileName(l_javaCmd));

	//l_cmdArgs.push_back("-version");

	l_cmdArgs.push_back("-jar");
	l_cmdArgs.push_back(convertToShortFileName(l_jarFile));
	// The tool is declared in the manifiest, so no need to include it here.
	//l_cmdArgs.push_back(l_awtTool);

	if ((l_envIter = l_envArgs.find("LTX_TESTER")) != l_envArgs.end()) l_cmdArgs.push_back(l_envIter->second);

	// Fork and exec so as to insure any memory from this process is cleaned up, for now just exec.

	// This is linux specific, will follow with Windows code once enVision delivery is complete, ASL is waiting on Win32.


	idx = 0;

	std::vector<char *> l_execve_argc;

	for (idx = 0; idx < l_cmdArgs.size(); idx++) l_execve_argc.push_back((char *)l_cmdArgs[idx].c_str());
	l_execve_argc.push_back(NULL); // Terminate


    // GNOME_DESKTOP_SESSION_ID env is now deprecated in later GNOME releases
    // New issue is XDG_CURRENT_DESKTOP bug with java swing/awt by removing from the
	// environment variable list.
	l_envIter = l_envArgs.find("XDG_CURRENT_DESKTOP");
	if (l_envIter != l_envArgs.end()) l_envArgs.erase(l_envIter);

	std::string l_dspPath(AWT_VERSION_DSP_LIBRARY_PATH);
// test lenght
	bool l_foundDsp = false;

	
	if (l_dspPath.length() > 0) {
                std::string l_test(l_dspPath);
		l_test += "/libawtdsp.so";
		l_foundDsp = testFileExists(l_test);
	}

    size_t l_lastDirLoc = l_awtStartDir.find_last_of("/\\");
	if (!l_foundDsp && (l_awtStartDir.length() > 0) && (std::string::npos != l_lastDirLoc)) {
        l_dspPath = l_awtStartDir.substr(0, l_lastDirLoc) + "/lib64";
        std::string l_test = l_dspPath + "/libawtdsp.so";
        l_foundDsp = testFileExists(l_test);
    }

    if (!l_foundDsp) {
		l_dspPath="/ltx";
		if (l_envArgs.end() != (l_envIter = l_envArgs.find("LTXHOME"))) l_dspPath = l_envIter->second;
		if (l_dspPath.length() > 0) {
			l_dspPath += "/lib64";
			std::string l_test(l_dspPath);
			l_test += "/libawtdsp.so";
               	 	l_foundDsp = testFileExists(l_test);
		}
	}

	if (l_foundDsp) {
		l_envIter = l_envArgs.find("LD_LIBRARY_PATH");
		if (l_envArgs.end() == l_envIter) l_envArgs["LD_LIBRARY_PATH"] = l_dspPath; // Just be done with it
		else {
			if (std::string::npos == l_envIter->second.find(l_dspPath)) { // Not already in the path, so add to the start.
				l_dspPath += std::string(":") + l_envIter->second;
				l_envArgs["LD_LIBRARY_PATH"] = l_dspPath;
			}
		}
	}

	// Convert back to a vector list.
	std::vector<std::string> l_envArgsVector;
	for (l_envIter = l_envArgs.begin(); l_envIter != l_envArgs.end(); l_envIter++) {
		l_envArgsVector.push_back(l_envIter->first + std::string("=") + l_envIter->second);
	}


	std::vector<char *> l_execve_envp;
	for (idx = 0; idx < l_envArgsVector.size(); idx++) l_execve_envp.push_back((char *)l_envArgsVector[idx].c_str());
	
	l_execve_envp.push_back(NULL);

	EXECVE(l_execve_argc[0], toConstCharArray(l_execve_argc), toConstCharArray(l_execve_envp));

	std::cerr << "Failed to start AWT, please check correct version of java is installed, " << l_javaCmd << std::endl;

	return 2; // If we get here, then we failed to exec.
}

bool testFileExists(std::string& fileName, bool convertFirst)
{
	if (convertFirst) strReplace(fileName, '\\', '/');
	bool exists = false;
	_TEST_FILE_EXIST_(fileName.c_str(), exists);
	return exists;
}

void strReplace(std::string& str, int fromCh, int toCh)
{
	std::string::iterator sIter;
	for (sIter = str.begin(); sIter != str.end(); sIter++) if (*sIter == fromCh) *sIter = toCh;
}


bool fullBaseDir(const std::string& testStr, std::string& baseDir)
{
	bool ok = false;
	char buffer[4096];

#ifdef WINDOWS_WAVETOOL

	if (GetFullPathName(((testStr.length() == 0) ? "." : testStr.c_str()), 4096, buffer, NULL) > 0) {
		baseDir = buffer;
		ok = true;
	}

#else
		ok = true; // for now
		if ((testStr.length() == 0) || (testStr.compare(".") == 0) || (std::string::npos == testStr.find_first_of("\\/"))) {
			if (getcwd(buffer, 4096)) baseDir = buffer;
		}
		else { // Time to stat the file and find it.
			baseDir = testStr;
		}
#endif

	bool isDir = false;
	_TEST_IS_DIRECTORY_(baseDir.c_str(), isDir);
	if (ok && !isDir) {
		size_t pos = baseDir.find_last_of("\\/");
		baseDir = baseDir.substr(0, pos);
	}
		
	return ok;
}

#ifdef UNIX_WAVETOOL
#include <sys/utsname.h>
#endif

bool findLaunchInfo(std::string& shortLaunchName, std::string& fullLaunchName, std::string& launchFrom)
{
    bool foundIt = false;
    char rdLinkBuf[4096];
    memset(rdLinkBuf, 0, sizeof(rdLinkBuf));

#ifdef UNIX_WAVETOOL
    struct utsname sysInfo;
    uname(&sysInfo);

    std::string sysType(sysInfo.sysname);
    
    if (sysType.compare("SunOS") == 0) {
#ifdef _SunOS_
        fullLaunchName = getexecname();
#endif
    }
    else if (sysType.compare("Linux") == 0) {
        readlink("/proc/self/exe", rdLinkBuf, sizeof(rdLinkBuf));
        fullLaunchName = rdLinkBuf;
    }
    else if (sysType.compare("FreeBSD") == 0) {
        readlink("/proc/curproc/file", rdLinkBuf, sizeof(rdLinkBuf));
        fullLaunchName = rdLinkBuf;
    }
#else

    int nBytes = GetModuleFileName(NULL, rdLinkBuf, sizeof(rdLinkBuf)); //hModule set to NULL
	if (nBytes) fullLaunchName = rdLinkBuf; // for windows, quote all files

#endif

    fullBaseDir(fullLaunchName, launchFrom);
    size_t pos = fullLaunchName.find_last_of("\\/");
    if (std::string::npos != pos) shortLaunchName = fullLaunchName.substr(pos+1);

    return foundIt;
}


bool findLauchFile(const std::string& toLaunch, std::string& launchFile, const std::string& launchFrom, const std::string& altSearchPath, const std::string& versionSelector)
{
    std::string localLaunch(launchFrom);
    if (versionSelector.length() > 0) {
        // allow tool to use env's, or other style programs to select the jave version, for now, ignoring.

    }

    size_t llen = localLaunch.length();
    if (llen > 0) {
        if (('/' != localLaunch[llen-1]) && ('\\' != localLaunch[llen-1])) localLaunch += dirSep;
    }
    launchFile = localLaunch + toLaunch;
    if (testFileExists(launchFile)) return true;
    if (altSearchPath.length() == 0) return false;

    if (('/' == altSearchPath[0]) || ('\\' == altSearchPath[0])) localLaunch = altSearchPath;
    else localLaunch = launchFrom + dirSep + altSearchPath;

    llen = localLaunch.length();
    if (llen > 0) {
        if (('/' != localLaunch[llen-1]) && ('\\' != localLaunch[llen-1])) localLaunch += dirSep;
    }

    launchFile = localLaunch + toLaunch;
    return testFileExists(launchFile, true);
}

const std::string& convertToShortFileName(std::string& fileName)
{
#ifdef WINDOWS_WAVETOOL
	char ccShortName[4096];
	memset(ccShortName, 0, sizeof(ccShortName));
	if (GetShortPathName(fileName.c_str(), ccShortName, sizeof(ccShortName))) fileName = ccShortName;
//	fileName = std::string("\"") + fileName + std::string("\"");
#endif

	return fileName;
}
