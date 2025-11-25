#include <Windows.h>
#include <iostream>
#include <vector>
#include <sharedMem.h>
#include <com_credence_apps_isg_Tools_cWinLauncher.h>


typedef std::vector<jstring> jStrVector;

const char mutexID[] = "MUTEX";
const char bridgeWinID[] = "INTERNAL_SEND_MESSAGE_BRIDGE";

JNIEXPORT void JNICALL Java_com_credence_apps_isg_Tools_cWinLauncher_shutdown(JNIEnv *env, jclass jc, jstring key)
{
	const char *keyVar = env->GetStringUTFChars(key, NULL);
    size_t comBlen = strlen(keyVar) + strlen(bridgeWinID);
	char *commBuf = new char [comBlen+16];
	sprintf(commBuf, "_%s_%s_", keyVar, bridgeWinID);

	HWND hWnd = ::FindWindow(NULL, commBuf);
	if (hWnd) { 
		// SendMessage waits, PostMessage() does not wait, we dont need to wait so using post.
//		std::cout << "Quiting server" << std::endl;
		::PostMessage(hWnd, WM_CLOSE, (WPARAM) 0, (LPARAM) 0);
	}

	env->ReleaseStringUTFChars(key, keyVar);

}

JNIEXPORT jboolean JNICALL Java_com_credence_apps_isg_Tools_cWinLauncher_attach(JNIEnv *env, jclass jc, jstring orbIOR, jstring app, jstring key)
{
	jboolean boolReturn = false;
	const char *keyVar = env->GetStringUTFChars(key, NULL);

	// Check against the mutex to see if we need to start the process.
	size_t len = strlen(keyVar) + strlen(mutexID);

	char *mutexBuf = new char [len+16];
	sprintf(mutexBuf, "_%s_%s_", keyVar, mutexID);

	HANDLE appMutex;

	if (!(appMutex = CreateMutex(NULL, FALSE, mutexBuf)))
	{
		boolReturn =  false;
	}
	else {
		if (GetLastError() == ERROR_ALREADY_EXISTS) {
			size_t comBlen = strlen(keyVar) + strlen(bridgeWinID);
			char *commBuf = new char [comBlen+16];
			sprintf(commBuf, "_%s_%s_", keyVar, bridgeWinID);

			int maxTry = 10;
			boolReturn = false;

			while (maxTry) {
				HWND hWnd = ::FindWindow(NULL, commBuf);
				if (hWnd) { boolReturn = true; maxTry = 0; }
				else { Sleep(500);  maxTry--; }
			}
			delete [] commBuf;

		}
		else { // Need to start the application.
			// Release the mutex first so the app can start!
			ReleaseMutex(appMutex);
			CloseHandle(appMutex);
			size_t comBlen = strlen(keyVar) + strlen(bridgeWinID);
			char *commBuf = new char [comBlen+16];
			sprintf(commBuf, "_%s_%s_", keyVar, bridgeWinID);


			// Start the process:

			PROCESS_INFORMATION piProcInfo; 
			STARTUPINFO siStartInfo; 
			// Set up members of the PROCESS_INFORMATION structure. 
			ZeroMemory( &piProcInfo, sizeof(PROCESS_INFORMATION) );
            // Set up members of the STARTUPINFO structure. 
			ZeroMemory( &siStartInfo, sizeof(STARTUPINFO) );
            siStartInfo.cb = sizeof(STARTUPINFO); 

		    // Create the child process. 

			char *postCommand;
			const char *iorVar = env->GetStringUTFChars(orbIOR, NULL);
			const char *appVar = env->GetStringUTFChars(app, NULL);
			
			size_t appLen = strlen(appVar);
			size_t orbLen = strlen(iorVar);

			postCommand = new char [(appLen + orbLen + strlen(commBuf) + strlen(mutexBuf) + 128)];

			sprintf(postCommand, "\"%s\" %s /m %s /b %s", appVar, iorVar, mutexBuf, commBuf);

			// std::cout << postCommand << std::endl;

			BOOL cp = CreateProcess(
				NULL, 
				postCommand,   // command line 
				NULL,          // process security attributes 
				NULL,          // primary thread security attributes 
				FALSE,         // handles are inherited 
				0,             // creation flags 
				NULL,          // use parent's environment 
				NULL,          // use parent's current directory 
				&siStartInfo,  // STARTUPINFO pointer 
				&piProcInfo);  // receives PROCESS_INFORMATION 


			

			boolReturn = true;

			env->ReleaseStringUTFChars(orbIOR, iorVar);
			env->ReleaseStringUTFChars(app, appVar);

			delete [] postCommand;


			// Now find the window to insure all is up and running. CreateProcess does not wait for
			// complete start for flexability.

			int maxTry = 10;

			boolReturn = false;

			while (maxTry) {
				HWND hWnd = ::FindWindow(NULL, commBuf);
				if (hWnd) { boolReturn = true; maxTry = 0; }
				else { Sleep(500);  maxTry--; }
			}

			delete [] commBuf;


		}
	}

	// Clean Up.
	delete [] mutexBuf;

	env->ReleaseStringUTFChars(key, keyVar);


	return boolReturn;
}

JNIEXPORT jstring JNICALL Java_com_credence_apps_isg_Tools_cWinLauncher_getIOR(JNIEnv *env, jclass jc, jstring key)
{
	jstring jstr;
	const char *keyVar = env->GetStringUTFChars(key, NULL);
 
    TCHAR buf[] = "Must do a check accross bounds";

	env->ReleaseStringUTFChars(key, keyVar);

	jstr = env->NewStringUTF(getIOR());

	return jstr;

}


/*
JNIEXPORT jstring JNICALL Java_com_credence_apps_isg_Tools_cWinHooks_getEnv (JNIEnv *env, jclass jc, jstring js)
{
	jstring jstr;
	const char *eVar = env->GetStringUTFChars(js, NULL);
 
	int l = GetEnvironmentVariable(eVar, NULL, 0);
    TCHAR *buf;

	if (l > 0) {
		buf = new TCHAR [l+2];
		if (l < (l = GetEnvironmentVariable(eVar, buf, l+2))) l = 0;
	}
	if (l == 0) {
		buf = new TCHAR [8];
		buf[0] = '\0';
	}

	env->ReleaseStringUTFChars(js, eVar);

	jstr = env->NewStringUTF(buf);

	return jstr;
}


JNIEXPORT jobjectArray JNICALL Java_com_credence_apps_isg_Tools_cWinHooks_getAllEnvVars(JNIEnv *env, jclass jc)
{
	LPVOID lpvEnv; 
 
// Get a pointer to the environment block. 
 
	lpvEnv = GetEnvironmentStrings();

// If the returned pointer is NULL, exit.
	if (lpvEnv == NULL) return (jobjectArray) NULL;
 
// Variable strings are separated by NULL byte, and the block is 
// terminated by a NULL byte. 

	char *p = (char *)lpvEnv;

	jStrVector jVec;

	int l = 0;

	while (*p != '\0') {
		jVec.push_back(env->NewStringUTF(p));
		l = (int) strlen(p); p += (l+1);
	};

	FreeEnvironmentStrings((LPTSTR)lpvEnv);

	int i, n;
	if ((n = (int) jVec.size()) < 1) return (jobjectArray) NULL;

    jclass str_class = env->FindClass("java/lang/String");
    jobjectArray str_array = env->NewObjectArray(n, str_class, NULL);

//   Fill the array with elements:

    for (i=0; i<n; i++) {
        env->SetObjectArrayElement(str_array,i,jVec[i]);
    }

	return str_array;
}
*/