// Will add arg monitor class later, for now just getting the build and launch running again.
// it is also planned to make this a generic loader, so awt references will be removed when
// time permits.

#if (defined(WIN32) || defined(_WINDOWS)) // Might move to header define

// Used later to allow quick os check without muiltiple defined check.
	#define WINDOWS_WAVETOOL

	#define _CRT_SECURE_NO_DEPRECATE // Prevent some of the strict string() function checks.
	#define _USE_32BIT_TIME_T // For Visual Studio 2005: Use 32bit timeb until 64bit version is verified.

	#include <windows.h>
#endif


#include <stdexcept>
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <sstream>


#ifdef WINDOWS_WAVETOOL

	#define _TEST_FILE_EXIST_(f, b) { DWORD dwAttrib = GetFileAttributes(f); b = (((dwAttrib != FILE_ATTRIBUTE_DIRECTORY) && (dwAttrib != 0xffffffff)) ? true : false); }

	#define _LOAD_DYNAMIC_LIBRARY_          LoadLibrary
	#define _GET_DYNAMIC_LIB_FUNCTION_      GetProcAddress
	#define _UNLOAD_DYNAMIC_LIBRARY_        FreeLibrary

	#define SYSTEM_JAVA "javaw"
	#define GETCWD _getcwd

#else

	#define UNIX_WAVETOOL

	#include <dlfcn.h>
	#include <sys/stat.h>
	#include <unistd.h>

	#define _TEST_FILE_EXIST_(f, b) { struct stat lbuf;  b = (stat(f, &lbuf) ? false : true); if (b) b = (S_IFDIR != (lbuf.st_mode & S_IFDIR)); }

	#define _LOAD_DYNAMIC_LIBRARY_(n)       dlopen(n, RTLD_LOCAL | RTLD_LAZY)
	#define _GET_DYNAMIC_LIB_FUNCTION_      dlsym
	#define _UNLOAD_DYNAMIC_LIBRARY_        dlclose

	#define SYSTEM_JAVA "java"
	#define GETCWD getcwd

#endif

#define SHOW_DEBUG false

int main(int argc, char *argv[], char *envp[]);

bool testFileExists(std::string& fileName, bool convertFirst = false);
void strReplace(std::string& str, int fromCh, int toCh);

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

	if (showDebug) {
		std::cout << "AWT Version          : " << AWT_VERSION << std::endl;
		std::cout << "AWT Build Date       : " << BUILD_DATE << std::endl;
		std::cout << "AWT Build Host       : " << BUILD_HOST << std::endl;
		std::cout << "AWT Build OS         : " << BUILD_OS << std::endl;
		std::cout << "AWT Build Kernel     : " << BUILD_KERNEL << std::endl;
		std::cout << "AWT DSP PATH         : " << AWT_VERSION_DSP_LIBRARY_PATH << std::endl;
		std::cout << "AWT VERSION PATH     : " << AWT_VERSION_INSTALL_PREFIX << std::endl;
		std::cout << "AWT VERSION SELECTOR : " << AWT_VERSION_SELECT_BIN << std::endl;
		std::cout << "AWT JAVA RUNTIME     : " << AWT_JRE_RUNTIME << std::endl;
	}


	// Lets build up the exec script now

	std::string l_javaCmd(AWT_JRE_RUNTIME);
	std::string l_jarFile(AWT_VERSION_INSTALL_PREFIX);


	if (l_jarFile.length() > 0) {
		size_t l_pos = l_jarFile.length() -1;
		if (('\\' != l_jarFile.at(l_pos)) && ('/' != l_jarFile.at(l_pos))) l_jarFile += "/";
	}
        l_jarFile += "awt.jar";

	std::string l_awtTool("com.credence.tool.awt.AnalogWavetool");

	if (!testFileExists(l_javaCmd, true)) {
		// Java does not exist, lets see if adding "bin/java[w] exists
		l_javaCmd += "/bin/"; l_javaCmd += SYSTEM_JAVA;
		if (!testFileExists(l_javaCmd))	l_javaCmd = SYSTEM_JAVA;
	}

	// Not finding the exact Java is no biggie, however not finding the awt.jar is a terminiation error.

	bool l_foundJar = true;
	if (!testFileExists(l_jarFile, true)) {
		l_foundJar = false;
		// lets try the command line to see if that lets us know where the jar is.
		std::string l_testForJar(argv[0]);

		strReplace(l_testForJar, '\\', '/');
                size_t curPos = std::string::npos;
		if (std::string::npos != (curPos = l_testForJar.find_last_of("/"))) {
			curPos++;
			l_testForJar = l_testForJar.substr(0, curPos) += "awt.jar";
			if (testFileExists(l_testForJar)) {
				l_foundJar = true;
				l_jarFile = l_testForJar;
			}
		}
		if ((!l_foundJar) && (l_envArgs.end() != (l_envIter = l_envArgs.find("PATH")))) {
			// Time to scan the path.
			std::string l_path(l_envIter->second);
			strReplace(l_path, ':', ' ');
			std::istringstream l_is(l_path);
			while (!l_foundJar && !l_is.eof()) {
				std::string l_test("");
				l_is >> l_test;
				l_test += "/awt.jar";
				l_foundJar = testFileExists(l_test);
				if (l_foundJar) l_jarFile = l_test;
			}
		}
	}

	if (!l_foundJar) {
		std::cerr << "ERROR: Cannot find AWT component: " << l_jarFile << std::endl;
		return 1;
	}

	std::vector<std::string> l_cmdArgs;

	// l_cmdArgs.push_back(SYSTEM_JAVA);
	l_cmdArgs.push_back(l_javaCmd);
	l_cmdArgs.push_back("-jar");
	l_cmdArgs.push_back(l_jarFile);
	// The tool is declared in the manifiest, so no need to include it here.
	// l_cmdArgs.push_back(l_awtTool);


	// Fork and exec so as to insure any memory from this process is cleaned up, for now just exec.

	// This is linux specific, will follow with Windows code once enVision delivery is complete, ASL is waiting on Win32.


	idx = 0;

	std::vector<char *> l_execve_argc;

	for (idx = 0; idx < l_cmdArgs.size(); idx++) l_execve_argc.push_back((char *)l_cmdArgs[idx].c_str());
	l_execve_argc.push_back(NULL); // Terminate


	std::string l_dspPath(AWT_VERSION_DSP_LIBRARY_PATH);
// test lenght
	
	if (l_dspPath.length() > 0) {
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

	execve(l_javaCmd.c_str(), toConstCharArray(l_execve_argc), toConstCharArray(l_execve_envp));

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
