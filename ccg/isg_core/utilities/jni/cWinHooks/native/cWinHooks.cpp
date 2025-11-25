#include "com_credence_apps_isg_Tools_cWinHooks.h"
#include "Windows.h"
#include <vector>


typedef std::vector<jstring> jStrVector;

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
