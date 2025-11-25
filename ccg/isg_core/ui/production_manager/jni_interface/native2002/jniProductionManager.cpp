#include <windows.h>
//#include <iostream>
//#include <vector>

#pragma warning (disable : 4251)  // Do not ignore this all the time, it has valid data, just when you are sure the warnings left are ok

#include <com_credence_apps_isg_production_manager_jniProductionManager.h>
#include <production_manager.h>



JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM *vm, void *reserved);
// JNIEXPORT void JNICALL JNI_OnUnload(JavaVM *vm, void *reserved);

JavaVM *g_vm = NULL;

jint JNI_OnLoad(JavaVM *vm, void *reserved)
{
    // vm->GetEnv((void **)(&g_env), JNI_VERSION_1_4);
	g_vm = vm;

	return JNI_VERSION_1_4;
}

/*
void JNI_OnUnload(JavaVM *vm, void *reserved)
{
}
*/



class cJni2pm : public production_manager_interface {
private:
	jobject m_eventInterface;

	jmethodID m_equipmentStatusChange;
	jmethodID m_lotStart;
	jmethodID m_subLotStart;
	jmethodID m_mapStart;
	jmethodID m_mapEnd;
	jmethodID m_subLotEnd;
	jmethodID m_lotEnd;
	jmethodID m_datalogUpdate;
	jmethodID m_modifySitesReady;
	jmethodID m_deviceStart;
	jmethodID m_deviceEnd;
	jmethodID m_onRobotCondition;
	jmethodID m_syncGroupStart;
	jmethodID m_syncGroupEnd;
	jmethodID m_onAlarm;

	bool m_eventInterfaceRegistered;

	jclass m_timeStampClass;
	jmethodID m_timeStampMethod;

	jclass m_siteDataClass;
	jmethodID m_siteDataMethod;

	jclass m_StringReferenceClass;
	jmethodID m_StringReferenceMethod;
public:
	jmethodID m_SetStringReferenceMethod;
private:
	jfieldID m_StringReferenceField;

	jclass m_longReferenceClass;
	jmethodID m_longReferenceMethod;
public:
	jfieldID m_longReferenceField;
private:

	void commonInit(void) {
		m_eventInterfaceRegistered = false;
		m_eventInterface = 0;
		globalStr = "";
		m_timeStampClass = (jclass) 0;
		m_timeStampMethod = (jmethodID) 0;
		m_equipmentStatusChange = (jmethodID) 0;
		m_lotStart              = (jmethodID) 0;
		m_subLotStart           = (jmethodID) 0;
		m_mapStart              = (jmethodID) 0;
		m_mapEnd                = (jmethodID) 0;
		m_subLotEnd             = (jmethodID) 0;
		m_lotEnd                = (jmethodID) 0;
		m_datalogUpdate         = (jmethodID) 0;
		m_modifySitesReady      = (jmethodID) 0;
		m_deviceStart           = (jmethodID) 0;
		m_deviceEnd             = (jmethodID) 0;
		m_onRobotCondition      = (jmethodID) 0;
		m_syncGroupStart        = (jmethodID) 0;
		m_syncGroupEnd          = (jmethodID) 0;
		m_onAlarm               = (jmethodID) 0;

	}

public:
	cJni2pm(void) {
		commonInit();
	}
	cJni2pm(JNIEnv *env, jobject jobj) {
		commonInit();
		registerEventInterface(env, jobj);
	}


	~cJni2pm() {
		// Must deal with this...
//		if (m_eventInterface != 0) env->DeleteGlobalRef(m_eventInterface);
		m_eventInterface = 0;

	}

private:
	bool getGlobalMethodID(jmethodID& jm, JNIEnv *env, jclass jc, const std::string& methodName, const std::string& signature) {
#if 0
		jmethodID l_jm;

		l_jm = env->GetMethodID(jc, methodName.c_str(), signature.c_str());

		jm = (jmethodID) env->NewGlobalRef((jobject) l_jm);
		env->DeleteLocalRef((jobject) l_jm);
#else
		jm = env->GetMethodID(jc, methodName.c_str(), signature.c_str());

#endif
		return true;
	}

	JNIEnv *attachAndGetEnv(jmethodID& whichMethod) {
		if ((g_vm == NULL) || (m_eventInterface == 0) || (whichMethod == 0)) return (JNIEnv *) NULL;

		JNIEnv* env;

		jint res = g_vm->AttachCurrentThread((void **)&env, NULL);
		if (res < 0) return (JNIEnv *) NULL;

		return env;
	}

	bool detachAndReleaseEnv(JNIEnv *env) {
		g_vm->DetachCurrentThread();

		return true;
	}

	jboolean registerEventInterface(JNIEnv *env, jobject jobj) {
		jboolean boolReturn = true;

		m_eventInterface = env->NewGlobalRef(jobj); // cei);
		jclass cei = env->GetObjectClass(m_eventInterface); // jobj);

	
		// Get signatures with: javap -s -private -classpath C:\cred_apps\dev\jni_interface\java\dbg_classes\;dbg_classes\;C:\cred_apps\dev\jni_interface\java\ com.credence.apps.isg.production_manager.onCommAction
		if (boolReturn) boolReturn = getGlobalMethodID(m_equipmentStatusChange, env, cei, "equipmentStatusChange", "(Ljava/lang/String;ZZLcom/credence/apps/isg/Tools/timeStamp;Lcom/credence/apps/isg/Tools/timeStamp;)Z");
		if (boolReturn) boolReturn = getGlobalMethodID(m_lotStart,              env, cei, "lotStart",              "(Lcom/credence/apps/isg/Tools/StringReference;Lcom/credence/apps/isg/Tools/timeStamp;Lcom/credence/apps/isg/Tools/timeStamp;)Z");
		if (boolReturn) boolReturn = getGlobalMethodID(m_subLotStart,           env, cei, "subLotStart",           "(Lcom/credence/apps/isg/Tools/StringReference;Lcom/credence/apps/isg/Tools/timeStamp;Lcom/credence/apps/isg/Tools/timeStamp;)Z");
		if (boolReturn) boolReturn = getGlobalMethodID(m_mapStart,              env, cei, "mapStart",              "(Lcom/credence/apps/isg/Tools/StringReference;Lcom/credence/apps/isg/Tools/longReference;Lcom/credence/apps/isg/Tools/timeStamp;Lcom/credence/apps/isg/Tools/timeStamp;)Z");
		if (boolReturn) boolReturn = getGlobalMethodID(m_mapEnd,                env, cei, "mapEnd",                "(Ljava/lang/String;JLcom/credence/apps/isg/Tools/timeStamp;Lcom/credence/apps/isg/Tools/timeStamp;)Z");
		if (boolReturn) boolReturn = getGlobalMethodID(m_subLotEnd,             env, cei, "subLotEnd",             "(Ljava/lang/String;Lcom/credence/apps/isg/Tools/timeStamp;Lcom/credence/apps/isg/Tools/timeStamp;)Z");
		if (boolReturn) boolReturn = getGlobalMethodID(m_lotEnd,                env, cei, "lotEnd",                "(Ljava/lang/String;Lcom/credence/apps/isg/Tools/timeStamp;Lcom/credence/apps/isg/Tools/timeStamp;)Z");
		if (boolReturn) boolReturn = getGlobalMethodID(m_datalogUpdate,         env, cei, "datalogUpdate",         "(JLjava/lang/String;Ljava/lang/String;Z)Z");
		// m_modifySitesReady      = env->GetMethodID(cei, "modifySitesReady", "");
		if (boolReturn) boolReturn = getGlobalMethodID(m_deviceStart,           env, cei, "deviceStart",           "(JLcom/credence/apps/isg/Tools/longReference;ZJJJLcom/credence/apps/isg/Tools/timeStamp;Lcom/credence/apps/isg/Tools/timeStamp;)Z");
		if (boolReturn) boolReturn = getGlobalMethodID(m_deviceEnd,             env, cei, "deviceEnd",             "(Lcom/credence/apps/isg/production_manager/siteData;Lcom/credence/apps/isg/Tools/longReference;Lcom/credence/apps/isg/Tools/longReference;Lcom/credence/apps/isg/Tools/longReference;Ljava/lang/String;Ljava/lang/String;ZLcom/credence/apps/isg/Tools/timeStamp;Lcom/credence/apps/isg/Tools/timeStamp;)Z");
		// m_onRobotCondition      = env->GetMethodID(cei, "onRobotCondition", "");
		// m_syncGroupStart        = env->GetMethodID(cei, "syncGroupStart", "");
		// m_syncGroupEnd          = env->GetMethodID(cei, "syncGroupEnd", "");
		// m_onAlarm               = env->GetMethodID(cei, "onAlarm", "");

		////////////////// timeStamp ///////////////////////////////

		jclass l_tsc = env->FindClass("com/credence/apps/isg/Tools/timeStamp");
		m_timeStampClass = (jclass) env->NewGlobalRef(l_tsc);

		env->DeleteLocalRef(l_tsc);

		m_timeStampMethod = env->GetMethodID(m_timeStampClass, "<init>", "(II)V");

		////////////////// siteData ///////////////////////////////

		jclass l_sdc = env->FindClass("com/credence/apps/isg/production_manager/siteData");
		m_siteDataClass = (jclass) env->NewGlobalRef(l_sdc);
		env->DeleteLocalRef(l_sdc);

		m_siteDataMethod = env->GetMethodID(m_siteDataClass, "<init>", "(JJJJ)V");

		////////////////// StringReference ///////////////////////////////

		jclass l_sr = env->FindClass("com/credence/apps/isg/Tools/StringReference");
		m_StringReferenceClass = (jclass) env->NewGlobalRef(l_sr);
		env->DeleteLocalRef(l_sr);

		m_StringReferenceMethod = env->GetMethodID(m_StringReferenceClass, "<init>", "(Ljava/lang/String;)V");
		m_SetStringReferenceMethod = env->GetMethodID(m_StringReferenceClass, "set", "(Ljava/lang/String;)Ljava/lang/String;");
		m_StringReferenceField = env->GetFieldID(m_StringReferenceClass, "m_str", "Ljava/lang/String;");

		////////////////// longReference ///////////////////////////////

		jclass l_lr = env->FindClass("com/credence/apps/isg/Tools/longReference");
		m_longReferenceClass = (jclass) env->NewGlobalRef(l_lr);
		env->DeleteLocalRef(l_lr);

		m_longReferenceMethod = env->GetMethodID(m_longReferenceClass, "<init>", "(J)V");
		m_longReferenceField = env->GetFieldID(m_longReferenceClass, "m_long", "J");

		return boolReturn;
	}

public:
	bool equipmentStatusChange(const std::string& ref, bool loadStatus, bool isMapping, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime) {
		JNIEnv *env = attachAndGetEnv(m_equipmentStatusChange);
		if (env == NULL) return false;
	
		jstring jstr;

		jstr = env->NewStringUTF(ref.c_str());

		jobject markTimeObj = env->NewObject(m_timeStampClass, m_timeStampMethod, (jint) (startTime.tv_sec), (jint) (startTime.tv_usec) );
		jobject runTimeObj = env->NewObject(m_timeStampClass, m_timeStampMethod, (jint) (runTime.tv_sec), (jint) (runTime.tv_usec) );

		jboolean jb = env->CallBooleanMethod(m_eventInterface, m_equipmentStatusChange, 
			jstr, 
			(jboolean) loadStatus,
			(jboolean) isMapping,
			markTimeObj,
			runTimeObj
			);

		env->DeleteLocalRef(markTimeObj);
		env->DeleteLocalRef(runTimeObj);

		detachAndReleaseEnv(env);
		return (jb ? true : false);
	}

private:
	bool strTimeTime(jmethodID& whichMethod, std::string &str, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime)
	{
		JNIEnv *env = attachAndGetEnv(whichMethod);
		if (env == NULL) return false;

		jstring jstr;

		jstr = env->NewStringUTF(str.c_str());

		jobject markTimeObj = env->NewObject(m_timeStampClass, m_timeStampMethod, (jint) (markTime.tv_sec), (jint) (markTime.tv_usec) );
		jobject runTimeObj = env->NewObject(m_timeStampClass, m_timeStampMethod, (jint) (runTime.tv_sec), (jint) (runTime.tv_usec) );

		jboolean jb = env->CallBooleanMethod(m_eventInterface, whichMethod, 
			jstr, 
			markTimeObj,
			runTimeObj
			);

		env->DeleteLocalRef(markTimeObj);
		env->DeleteLocalRef(runTimeObj);

		detachAndReleaseEnv(env);
		return (jb ? true : false);
	}

public:
	bool lotStart(std::string &lotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
	{
		JNIEnv *env = attachAndGetEnv(m_lotStart);
		if (env == NULL) return false;

		jstring jstr;

		jstr = env->NewStringUTF(lotID.c_str());

		jobject markTimeObj = env->NewObject(m_timeStampClass, m_timeStampMethod, (jint) (startTime.tv_sec), (jint) (startTime.tv_usec) );
		jobject runTimeObj = env->NewObject(m_timeStampClass, m_timeStampMethod, (jint) (runTime.tv_sec), (jint) (runTime.tv_usec) );
		jobject StrRefObj = env->NewObject(m_StringReferenceClass, m_StringReferenceMethod, jstr );

		jboolean jb = env->CallBooleanMethod(m_eventInterface, m_lotStart, 
			StrRefObj, 
			markTimeObj,
			runTimeObj
			);

		env->DeleteLocalRef(markTimeObj);
		env->DeleteLocalRef(runTimeObj);

		jstr = (jstring) env->GetObjectField(StrRefObj, m_StringReferenceField);

		const char *keyVar = env->GetStringUTFChars(jstr, NULL);
		if (lotID.compare(keyVar) != 0) lotID = std::string(keyVar);
 
		env->ReleaseStringUTFChars(jstr, keyVar);
		env->DeleteLocalRef(StrRefObj);

		detachAndReleaseEnv(env);
		return (jb ? true : false);
	}

	bool subLotStart(std::string &subLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
	{
		JNIEnv *env = attachAndGetEnv(m_subLotStart);
		if (env == NULL) return false;

		jstring jstr;

		jstr = env->NewStringUTF(subLotID.c_str());

		jobject markTimeObj = env->NewObject(m_timeStampClass, m_timeStampMethod, (jint) (startTime.tv_sec), (jint) (startTime.tv_usec) );
		jobject runTimeObj = env->NewObject(m_timeStampClass, m_timeStampMethod, (jint) (runTime.tv_sec), (jint) (runTime.tv_usec) );
		jobject StrRefObj = env->NewObject(m_StringReferenceClass, m_StringReferenceMethod, jstr );

		jboolean jb = env->CallBooleanMethod(m_eventInterface, m_lotStart, 
			StrRefObj, 
			markTimeObj,
			runTimeObj
			);

		env->DeleteLocalRef(markTimeObj);
		env->DeleteLocalRef(runTimeObj);

		jstr = (jstring) env->GetObjectField(StrRefObj, m_StringReferenceField);

		const char *keyVar = env->GetStringUTFChars(jstr, NULL);
		if (subLotID.compare(keyVar) != 0) subLotID = std::string(keyVar);
 
		env->ReleaseStringUTFChars(jstr, keyVar);
		env->DeleteLocalRef(StrRefObj);

		detachAndReleaseEnv(env);
		return (jb ? true : false);
	}

	bool mapStart(std::string &mapID, long &mapNumber, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
	{
		JNIEnv *env = attachAndGetEnv(m_mapStart);
		if (env == NULL) return false;

		jstring jstr;

		jstr = env->NewStringUTF(mapID.c_str());

		jobject markTimeObj = env->NewObject(m_timeStampClass, m_timeStampMethod, (jint) (startTime.tv_sec), (jint) (startTime.tv_usec) );
		jobject runTimeObj = env->NewObject(m_timeStampClass, m_timeStampMethod, (jint) (runTime.tv_sec), (jint) (runTime.tv_usec) );
		jobject StrRefObj = env->NewObject(m_StringReferenceClass, m_StringReferenceMethod, jstr );
		jobject longRefObj = env->NewObject(m_longReferenceClass, m_longReferenceMethod, (jlong) mapNumber );


		jboolean jb = env->CallBooleanMethod(m_eventInterface, m_mapStart, 
			StrRefObj,
			longRefObj,
			markTimeObj,
			runTimeObj
			);

		env->DeleteLocalRef(markTimeObj);
		env->DeleteLocalRef(runTimeObj);

		jstr = (jstring) env->GetObjectField(StrRefObj, m_StringReferenceField);

		const char *keyVar = env->GetStringUTFChars(jstr, NULL);
		if (mapID.compare(keyVar) != 0) mapID = std::string(keyVar);
 
		env->ReleaseStringUTFChars(jstr, keyVar);
		env->DeleteLocalRef(StrRefObj);

		jlong l_mapNo = env->GetLongField(longRefObj, m_longReferenceField);

		mapNumber = (long) l_mapNo;

		env->DeleteLocalRef(longRefObj);

		detachAndReleaseEnv(env);
		return (jb ? true : false);
	}

	bool mapEnd(const std::string &mapID, const long mapNumber, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
	{
		JNIEnv *env = attachAndGetEnv(m_mapEnd);
		if (env == NULL) return false;

		jstring jstr;

		jstr = env->NewStringUTF(mapID.c_str());

		jobject markTimeObj = env->NewObject(m_timeStampClass, m_timeStampMethod, (jint) (endTime.tv_sec), (jint) (endTime.tv_usec) );
		jobject runTimeObj = env->NewObject(m_timeStampClass, m_timeStampMethod, (jint) (runTime.tv_sec), (jint) (runTime.tv_usec) );

		jlong l_mapNumber = mapNumber;

		jboolean jb = env->CallBooleanMethod(m_eventInterface, m_mapEnd, 
			jstr,
			l_mapNumber,
			markTimeObj,
			runTimeObj
			);

		env->DeleteLocalRef(markTimeObj);
		env->DeleteLocalRef(runTimeObj);

		detachAndReleaseEnv(env);
		return (jb ? true : false);
	}

	bool subLotEnd(const std::string &subLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
	{
		std::string doBetterMethodLater(subLotID);
		return strTimeTime(m_subLotEnd, doBetterMethodLater, endTime, runTime);
	}

	bool lotEnd(const std::string &lotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
	{
		std::string doBetterMethodLater(lotID);
		return strTimeTime(m_lotEnd, doBetterMethodLater, endTime, runTime);
	}

	bool datalogUpdate(const long site, const std::string &token, const std::string &value, bool newToken)
	{
		JNIEnv *env = attachAndGetEnv(m_datalogUpdate);
		if (env == NULL) return false;

		jstring tokenStr;
		jstring valueStr;

		tokenStr = env->NewStringUTF(token.c_str());
		valueStr = env->NewStringUTF(value.c_str());

		jboolean jb = env->CallBooleanMethod(m_eventInterface, m_datalogUpdate, 
			(jlong) site,
			tokenStr,
			valueStr,
			(jboolean) newToken
			);

		detachAndReleaseEnv(env);
		return (jb ? true : false);
	}

//	bool modifySitesReady(const std::vector<sitesReady> &siteReadyList)
//	{
//		JNIEnv *env = attachAndGetEnv(m_modifySitesReady);
//		if (env == NULL) return false;
//
//		detachAndReleaseEnv(env);
//		return true;
//	}

	bool deviceStart(long site, long &deviceNumber, bool isMap, long x, long y, long z, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
	{
		JNIEnv *env = attachAndGetEnv(m_deviceStart);
		if (env == NULL) return false;

		jobject markTimeObj = env->NewObject(m_timeStampClass, m_timeStampMethod, (jint) (startTime.tv_sec), (jint) (startTime.tv_usec) );
		jobject runTimeObj = env->NewObject(m_timeStampClass, m_timeStampMethod, (jint) (runTime.tv_sec), (jint) (runTime.tv_usec) );
		jobject longRefObj = env->NewObject(m_longReferenceClass, m_longReferenceMethod, (jlong) deviceNumber );

		jboolean jb = env->CallBooleanMethod(m_eventInterface, m_deviceStart, 
			(jlong) site,
			longRefObj,
			(jboolean) isMap,
			(jlong) x,
			(jlong) y,
			(jlong) z,
			markTimeObj,
			runTimeObj
			);

		env->DeleteLocalRef(markTimeObj);
		env->DeleteLocalRef(runTimeObj);

		jlong l_devNo = env->GetLongField(longRefObj, m_longReferenceField);

		deviceNumber = (long) l_devNo;

		env->DeleteLocalRef(longRefObj);


		detachAndReleaseEnv(env);
		return (jb ? true : false);
	}

	bool deviceEnd(const production_manager_interface::sitesReady &siteInfo, long &status, long &softBin, long &hardBin, const std::string &softBinID, const std::string &hardBinID, bool isMap, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
	{
		JNIEnv *env = attachAndGetEnv(m_deviceEnd);
		if (env == NULL) return false;

		jobject markTimeObj = env->NewObject(m_timeStampClass, m_timeStampMethod, (jint) (endTime.tv_sec), (jint) (endTime.tv_usec) );
		jobject runTimeObj = env->NewObject(m_timeStampClass, m_timeStampMethod, (jint) (runTime.tv_sec), (jint) (runTime.tv_usec) );

		jobject siteDataObj = env->NewObject(m_siteDataClass, m_siteDataMethod, 
			(jlong) siteInfo.site(), 
			(jlong) siteInfo.x(),
			(jlong) siteInfo.y(),
			(jlong) siteInfo.z()
			);

		jstring jstr_sbin = env->NewStringUTF(softBinID.c_str());
		jstring jstr_hbin = env->NewStringUTF(hardBinID.c_str());
		jboolean l_isMap = isMap;

		jobject statRefObj = env->NewObject(m_longReferenceClass, m_longReferenceMethod, (jlong) status );
		jobject sbinRefObj = env->NewObject(m_longReferenceClass, m_longReferenceMethod, (jlong) softBin );
		jobject hbinRefObj = env->NewObject(m_longReferenceClass, m_longReferenceMethod, (jlong) hardBin );

		jboolean jb = env->CallBooleanMethod(m_eventInterface, m_deviceEnd, 
			siteDataObj,
			statRefObj,
			sbinRefObj,
			hbinRefObj,
			jstr_sbin,
			jstr_hbin,
			l_isMap,
			markTimeObj,
			runTimeObj
			);

		env->DeleteLocalRef(siteDataObj);
		env->DeleteLocalRef(markTimeObj);
		env->DeleteLocalRef(runTimeObj);

		jlong l_data;
		l_data = env->GetLongField(statRefObj, m_longReferenceField);
		status = (long) l_data;
		env->DeleteLocalRef(statRefObj);
		l_data = env->GetLongField(sbinRefObj, m_longReferenceField);
		softBin = (long) l_data;
		env->DeleteLocalRef(sbinRefObj);
		l_data = env->GetLongField(hbinRefObj, m_longReferenceField);
		hardBin = (long) l_data;
		env->DeleteLocalRef(hbinRefObj);

		detachAndReleaseEnv(env);
		return (jb ? true : false);
	}

//	bool onRobotCondition(ROBOT_SEQUENCE_CONDITION condition)
//	{
//		JNIEnv *env = attachAndGetEnv(m_onRobotCondition);
//		if (env == NULL) return false;
//
//		detachAndReleaseEnv(env);
//		return true;
//	}




	std::string globalStr;
};

cJni2pm *g_keep = NULL;

typedef std::vector<jstring> jStrVector;





/* DO NOT EDIT THIS FILE - it is machine generated */

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    initProductionManager
 * Signature: ()V
 */
void JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_initProductionManager(JNIEnv *env, jclass jc)
{
	return;
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    registerEventInterface
 * Signature: (Lcom/credence/apps/isg/production_manager/onCommAction;)Z
 */

jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_registerEventInterface(JNIEnv *env, jclass jc, jobject jobj)
{
	bool ok = ((g_keep = new cJni2pm(env, jobj)) != NULL);

	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    deRegisterEventInterface
 * Signature: ()Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_deRegisterEventInterface(JNIEnv *env, jclass jc)
{
	if (g_keep == NULL) return JNI_FALSE;
	delete g_keep;
	g_keep = NULL;
	return JNI_TRUE;
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    validatePath
 * Signature: (Ljava/lang/String;Lcom/credence/apps/isg/Tools/StringReference;)Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_validatePath(JNIEnv *env, jclass jc, jstring js, jobject jobj)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}

	const char *jsVar = env->GetStringUTFChars(js, NULL);
 
	std::string jsStr(jsVar);

	env->ReleaseStringUTFChars(js, jsVar);

	std::string l_valPath("");
	if (ok = g_keep->validatePath(jsStr, l_valPath)) {
		jstring jstr = env->NewStringUTF(l_valPath.c_str());
		env->CallObjectMethod(jobj, g_keep->m_SetStringReferenceMethod, jstr);
	}

	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    programState
 * Signature: ()Ljava/lang/String;
 */
jstring JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_programState(JNIEnv *env, jclass jc)
{
	jstring jstr;
	if (g_keep == NULL) {
		jstr = env->NewStringUTF("");
		return jstr;
	}

	jstr = env->NewStringUTF(g_keep->programState().c_str());
	return jstr;
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    status
 * Signature: ()Ljava/lang/String;
 */
jstring JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_status(JNIEnv *env, jclass jc)
{
	jstring jstr;
	if (g_keep == NULL) {
		jstr = env->NewStringUTF("MEMORY ERROR: No Production Manager Interface Available");
		return jstr;
	}

	jstr = env->NewStringUTF(g_keep->status().c_str());
	return jstr;
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    statusCode
 * Signature: ()J
 */
jlong JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_statusCode(JNIEnv *env, jclass jc)
{
	if (g_keep == NULL) {
		return -1;
	}

	return (jlong) g_keep->statusCode();
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    userName
 * Signature: ()Ljava/lang/String;
 */
jstring JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_userName__(JNIEnv *env, jclass jc)
{
	jstring jstr;
	if (g_keep == NULL) {
		jstr = env->NewStringUTF("MEMORY ERROR: No Production Manager Interface Available");
		return jstr;
	}

	jstr = env->NewStringUTF(g_keep->userName().c_str());
	return jstr;
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    domain
 * Signature: ()Ljava/lang/String;
 */
jstring JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_domain__(JNIEnv *env, jclass jc)
{
	jstring jstr;
	if (g_keep == NULL) {
		jstr = env->NewStringUTF("MEMORY ERROR: No Production Manager Interface Available");
		return jstr;
	}

	jstr = env->NewStringUTF(g_keep->domain().c_str());
	return jstr;
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    tester
 * Signature: ()Ljava/lang/String;
 */
jstring JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_tester__(JNIEnv *env, jclass jc)
{
	jstring jstr;
	if (g_keep == NULL) {
		jstr = env->NewStringUTF("MEMORY ERROR: No Production Manager Interface Available");
		return jstr;
	}

	jstr = env->NewStringUTF(g_keep->tester().c_str());
	return jstr;
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    port
 * Signature: ()J
 */
jlong JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_port__(JNIEnv *env, jclass jc)
{
	if (g_keep == NULL) {
		return (jlong) 0;
	}

	return (jlong) g_keep->port();
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    sapphireBasePath
 * Signature: ()Ljava/lang/String;
 */
jstring JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_sapphireBasePath__(JNIEnv *env, jclass jc)
{
	jstring jstr;
	if (g_keep == NULL) {
		jstr = env->NewStringUTF("MEMORY ERROR: No Production Manager Interface Available");
		return jstr;
	}

	jstr = env->NewStringUTF(g_keep->sapphireBasePath().c_str());
	return jstr;
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    userName
 * Signature: (Ljava/lang/String;)Ljava/lang/String;
 */
jstring JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_userName__Ljava_lang_String_2(JNIEnv *env, jclass jc, jstring js)
{
	jstring jstr;
	if (g_keep == NULL) {
		jstr = env->NewStringUTF("MEMORY ERROR: No Production Manager Interface Available");
		return jstr;
	}

	const char *l_js = env->GetStringUTFChars(js, NULL);
 
	std::string l_str(l_js);

	env->ReleaseStringUTFChars(js, l_js);

	jstr = env->NewStringUTF(g_keep->userName(l_str).c_str());

	return jstr;
}
/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    domain
 * Signature: (Ljava/lang/String;)Ljava/lang/String;
 */
jstring JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_domain__Ljava_lang_String_2(JNIEnv *env, jclass jc, jstring js)
{
	jstring jstr;
	if (g_keep == NULL) {
		jstr = env->NewStringUTF("MEMORY ERROR: No Production Manager Interface Available");
		return jstr;
	}

	const char *l_js = env->GetStringUTFChars(js, NULL);
 
	std::string l_str(l_js);

	env->ReleaseStringUTFChars(js, l_js);

	jstr = env->NewStringUTF(g_keep->domain(l_str).c_str());

	return jstr;
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    tester
 * Signature: (Ljava/lang/String;)Ljava/lang/String;
 */
jstring JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_tester__Ljava_lang_String_2(JNIEnv *env, jclass jc, jstring js)
{
	jstring jstr;
	if (g_keep == NULL) {
		jstr = env->NewStringUTF("MEMORY ERROR: No Production Manager Interface Available");
		return jstr;
	}

	const char *l_js = env->GetStringUTFChars(js, NULL);
 
	std::string l_str(l_js);

	env->ReleaseStringUTFChars(js, l_js);

	jstr = env->NewStringUTF(g_keep->tester(l_str).c_str());

	return jstr;
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    port
 * Signature: (J)J
 */
jlong JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_port__J(JNIEnv *env, jclass jc, jlong jl)
{
	if (g_keep == NULL) {
		return (jlong) 0;
	}

	return (jlong) g_keep->port((unsigned long) jl);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    sapphireBasePath
 * Signature: (Ljava/lang/String;)Ljava/lang/String;
 */
jstring JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_sapphireBasePath__Ljava_lang_String_2(JNIEnv *env, jclass jc, jstring js)
{
	jstring jstr;
	if (g_keep == NULL) {
		jstr = env->NewStringUTF("MEMORY ERROR: No Production Manager Interface Available");
		return jstr;
	}

	const char *l_js = env->GetStringUTFChars(js, NULL);
 
	std::string l_str(l_js);

	env->ReleaseStringUTFChars(js, l_js);

	jstr = env->NewStringUTF(g_keep->sapphireBasePath(l_str).c_str());

	return jstr;
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    programPaths
 * Signature: ()[Ljava/lang/String;
 */
jobjectArray JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_programPaths(JNIEnv *env, jclass jc)
{
	jobjectArray jStrArray;
	jclass strCls = env->FindClass("java/lang/String");
	if (strCls == NULL) return NULL;

	if (g_keep == NULL) {
		jStrArray = env->NewObjectArray(0, strCls, NULL);
		return jStrArray;
	}

	const std::vector<std::string>& l_strArray = g_keep->programPaths();
	
	jStrArray = env->NewObjectArray((jsize)l_strArray.size(), strCls, NULL);
	if (jStrArray == NULL) return NULL; // Ouch


	jstring jstr;
	for (size_t idx = 0; idx < l_strArray.size(); idx++) {
		jstr = env->NewStringUTF(l_strArray[idx].c_str());
		env->SetObjectArrayElement(jStrArray, (jsize) idx, jstr);
		env->DeleteLocalRef(jstr);
	}

	return jStrArray;
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    programClassPaths
 * Signature: ()[Ljava/lang/String;
 */
jobjectArray JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_programClassPaths(JNIEnv *env, jclass jc)
{
	jobjectArray jStrArray;
	jclass strCls = env->FindClass("java/lang/String");
	if (strCls == NULL) return NULL;

	if (g_keep == NULL) {
		jStrArray = env->NewObjectArray(0, strCls, NULL);
		return jStrArray;
	}

	const std::vector<std::string>& l_strArray = g_keep->programClassPaths();
	
	jStrArray = env->NewObjectArray((jsize) l_strArray.size(), strCls, NULL);
	if (jStrArray == NULL) return NULL; // Ouch


	jstring jstr;
	for (size_t idx = 0; idx < l_strArray.size(); idx++) {
		jstr = env->NewStringUTF(l_strArray[idx].c_str());
		env->SetObjectArrayElement(jStrArray, (jsize) idx, jstr);
		env->DeleteLocalRef(jstr);
	}

	return jStrArray;
}


/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    patternPaths
 * Signature: ()[Ljava/lang/String;
 */
jobjectArray JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_patternPaths(JNIEnv *env, jclass jc)
{
	jobjectArray jStrArray;
	jclass strCls = env->FindClass("java/lang/String");
	if (strCls == NULL) return NULL;

	if (g_keep == NULL) {
		jStrArray = env->NewObjectArray(0, strCls, NULL);
		return jStrArray;
	}

	const std::vector<std::string>& l_strArray = g_keep->patternPaths();
	
	jStrArray = env->NewObjectArray((jsize) l_strArray.size(), strCls, NULL);
	if (jStrArray == NULL) return NULL; // Ouch


	jstring jstr;
	for (size_t idx = 0; idx < l_strArray.size(); idx++) {
		jstr = env->NewStringUTF(l_strArray[idx].c_str());
		env->SetObjectArrayElement(jStrArray, (jsize) idx, jstr);
		env->DeleteLocalRef(jstr);
	}

	return jStrArray;
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    programLoaded
 * Signature: ()Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_programLoaded(JNIEnv *env, jclass jc)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}

	ok = g_keep->programLoaded();

	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    programPath
 * Signature: (Ljava/lang/String;)Ljava/lang/String;
 */
jstring JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_programPath(JNIEnv *env, jclass jc, jstring js)
{
	jstring jstr;
	if (g_keep == NULL) {
		jstr = env->NewStringUTF("MEMORY ERROR: No Production Manager Interface Available");
		return jstr;
	}

	const char *l_js = env->GetStringUTFChars(js, NULL);
 
	std::string l_str(l_js);

	env->ReleaseStringUTFChars(js, l_js);

	jstr = env->NewStringUTF(g_keep->programPath(l_str).c_str());

	return jstr;
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    addProgramPath
 * Signature: (Ljava/lang/String;)Ljava/lang/String;
 */
jstring JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_addProgramPath(JNIEnv *env, jclass jc, jstring js)
{
	jstring jstr;
	if (g_keep == NULL) {
		jstr = env->NewStringUTF("MEMORY ERROR: No Production Manager Interface Available");
		return jstr;
	}

	const char *l_js = env->GetStringUTFChars(js, NULL);
 
	std::string l_str(l_js);

	env->ReleaseStringUTFChars(js, l_js);

	jstr = env->NewStringUTF(g_keep->addProgramPath(l_str).c_str());

	return jstr;
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    patternPath
 * Signature: (Ljava/lang/String;)Ljava/lang/String;
 */
jstring JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_patternPath(JNIEnv *env, jclass jc, jstring js)
{
	jstring jstr;
	if (g_keep == NULL) {
		jstr = env->NewStringUTF("MEMORY ERROR: No Production Manager Interface Available");
		return jstr;
	}

	const char *l_js = env->GetStringUTFChars(js, NULL);
 
	std::string l_str(l_js);

	env->ReleaseStringUTFChars(js, l_js);

	jstr = env->NewStringUTF(g_keep->patternPath(l_str).c_str());

	return jstr;
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    addPatternPath
 * Signature: (Ljava/lang/String;)Ljava/lang/String;
 */
jstring JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_addPatternPath(JNIEnv *env, jclass jc, jstring js)
{
	jstring jstr;
	if (g_keep == NULL) {
		jstr = env->NewStringUTF("MEMORY ERROR: No Production Manager Interface Available");
		return jstr;
	}

	const char *l_js = env->GetStringUTFChars(js, NULL);
 
	std::string l_str(l_js);

	env->ReleaseStringUTFChars(js, l_js);

	jstr = env->NewStringUTF(g_keep->addPatternPath(l_str).c_str());

	return jstr;
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    classPath
 * Signature: (Ljava/lang/String;)Ljava/lang/String;
 */
jstring JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_classPath(JNIEnv *env, jclass jc, jstring js)
{
	jstring jstr;
	if (g_keep == NULL) {
		jstr = env->NewStringUTF("MEMORY ERROR: No Production Manager Interface Available");
		return jstr;
	}

	const char *l_js = env->GetStringUTFChars(js, NULL);
 
	std::string l_str(l_js);

	env->ReleaseStringUTFChars(js, l_js);

	jstr = env->NewStringUTF(g_keep->classPath(l_str).c_str());

	return jstr;
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    addClassPath
 * Signature: (Ljava/lang/String;)Ljava/lang/String;
 */
jstring JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_addClassPath(JNIEnv *env, jclass jc, jstring js)
{
	jstring jstr;
	if (g_keep == NULL) {
		jstr = env->NewStringUTF("MEMORY ERROR: No Production Manager Interface Available");
		return jstr;
	}

	const char *l_js = env->GetStringUTFChars(js, NULL);
 
	std::string l_str(l_js);

	env->ReleaseStringUTFChars(js, l_js);

	jstr = env->NewStringUTF(g_keep->addClassPath(l_str).c_str());

	return jstr;
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    recipeFile
 * Signature: ()Ljava/lang/String;
 */
jstring JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_recipeFile__(JNIEnv *env, jclass jc)
{
	jstring jstr;
	if (g_keep == NULL) {
		jstr = env->NewStringUTF("MEMORY ERROR: No Production Manager Interface Available");
		return jstr;
	}

	jstr = env->NewStringUTF(g_keep->recipeFile().c_str());
	return jstr;
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    recipeFile
 * Signature: (Ljava/lang/String;)Ljava/lang/String;
 */
jstring JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_recipeFile__Ljava_lang_String_2(JNIEnv *env, jclass jc, jstring js)
{
	jstring jstr;
	if (g_keep == NULL) {
		jstr = env->NewStringUTF("MEMORY ERROR: No Production Manager Interface Available");
		return jstr;
	}

	const char *l_js = env->GetStringUTFChars(js, NULL);
 
	std::string l_str(l_js);

	env->ReleaseStringUTFChars(js, l_js);

	jstr = env->NewStringUTF(g_keep->recipeFile(l_str).c_str());

	return jstr;
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    baseDatalogPath
 * Signature: ()Ljava/lang/String;
 */
jstring JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_baseDatalogPath__(JNIEnv *env, jclass jc)
{
	jstring jstr;
	if (g_keep == NULL) {
		jstr = env->NewStringUTF("MEMORY ERROR: No Production Manager Interface Available");
		return jstr;
	}

	jstr = env->NewStringUTF(g_keep->baseDatalogPath().c_str());
	return jstr;
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    baseDatalogPath
 * Signature: (Ljava/lang/String;)Ljava/lang/String;
 */
jstring JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_baseDatalogPath__Ljava_lang_String_2(JNIEnv *env, jclass jc, jstring js)
{
	jstring jstr;
	if (g_keep == NULL) {
		jstr = env->NewStringUTF("MEMORY ERROR: No Production Manager Interface Available");
		return jstr;
	}

	const char *l_js = env->GetStringUTFChars(js, NULL);
 
	std::string l_str(l_js);

	env->ReleaseStringUTFChars(js, l_js);

	jstr = env->NewStringUTF(g_keep->baseDatalogPath(l_str).c_str());

	return jstr;
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    dutFlow
 * Signature: ()Ljava/lang/String;
 */
jstring JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_dutFlow__(JNIEnv *env, jclass jc)
{
	jstring jstr;
	if (g_keep == NULL) {
		jstr = env->NewStringUTF("MEMORY ERROR: No Production Manager Interface Available");
		return jstr;
	}

	jstr = env->NewStringUTF(g_keep->dutFlow().c_str());
	return jstr;
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    dutFlow
 * Signature: (Ljava/lang/String;)Ljava/lang/String;
 */
jstring JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_dutFlow__Ljava_lang_String_2(JNIEnv *env, jclass jc, jstring js)
{
	jstring jstr;
	if (g_keep == NULL) {
		jstr = env->NewStringUTF("MEMORY ERROR: No Production Manager Interface Available");
		return jstr;
	}

	const char *l_js = env->GetStringUTFChars(js, NULL);
 
	std::string l_str(l_js);

	env->ReleaseStringUTFChars(js, l_js);

	jstr = env->NewStringUTF(g_keep->dutFlow(l_str).c_str());

	return jstr;
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    connect
 * Signature: (ZLjava/lang/String;)Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_connect(JNIEnv *env, jclass jc, jboolean jb, jstring js)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}

	const char *jsVar = env->GetStringUTFChars(js, NULL);
 
	std::string jsStr(jsVar);

	env->ReleaseStringUTFChars(js, jsVar);


	if (jsStr.length() > 0) ok = g_keep->connect((jb == JNI_FALSE ? false : true), (char *)jsStr.c_str());
	else ok = g_keep->connect((jb == JNI_FALSE ? false : true));

	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    loadProgram
 * Signature: ()Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_loadProgram__(JNIEnv *env, jclass jc)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}

	ok = g_keep->loadProgram();

	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    loadProgram
 * Signature: (Ljava/lang/String;)Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_loadProgram__Ljava_lang_String_2(JNIEnv *env, jclass jc, jstring js)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}

	const char *jsVar = env->GetStringUTFChars(js, NULL);
 
	std::string jsStr(jsVar);

	env->ReleaseStringUTFChars(js, jsVar);

	ok = g_keep->loadProgram(jsStr);

	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    loadProgram
 * Signature: (Ljava/lang/String;Ljava/lang/String;)Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_loadProgram__Ljava_lang_String_2Ljava_lang_String_2(JNIEnv *env, jclass jc, jstring js, jstring js2)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}

	const char *jsVar = env->GetStringUTFChars(js, NULL);
 
	std::string jsStr(jsVar);

	env->ReleaseStringUTFChars(js, jsVar);

	jsVar = env->GetStringUTFChars(js2, NULL);
 
	std::string jsStr2(jsVar);

	env->ReleaseStringUTFChars(js2, jsVar);

	ok = g_keep->loadProgram(jsStr, jsStr2);

	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    runToReadyState
 * Signature: ()Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_runToReadyState(JNIEnv *env, jclass jc)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}

	ok = g_keep->runToReadyState();

	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    unloadProgram
 * Signature: ()Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_unloadProgram(JNIEnv *env, jclass jc)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}

	ok = g_keep->unloadProgram();

	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    autoTest
 * Signature: (Z)Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_autoTest__Z(JNIEnv *env, jclass jc, jboolean jb)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}

	ok = g_keep->autoTest((jb == JNI_FALSE ? false : true));

	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    autoTest
 * Signature: (Ljava/lang/String;Z)Z
 */

jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_autoTest__Ljava_lang_String_2Z(JNIEnv *env, jclass jc, jstring js, jboolean jb)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}
	const char *l_js = env->GetStringUTFChars(js, NULL);
 
	std::string l_str(l_js);

	env->ReleaseStringUTFChars(js, l_js);

	if (g_keep->dutFlow(l_str).compare(l_str) == 0) ok = true;

	if (ok) ok = g_keep->autoTest((jb == JNI_FALSE ? false : true));

	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    endAutoTest
 * Signature: ()Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_endAutoTest__(JNIEnv *env, jclass jc)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}

	ok = g_keep->endAutoTest();

	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    endAutoTest
 * Signature: (Z)Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_endAutoTest__Z(JNIEnv *env, jclass jc, jboolean jb)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}

	ok = g_keep->endAutoTest((jb == JNI_FALSE ? false : true));

	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    dutTestTimeout
 * Signature: ()D
 */
jdouble JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_dutTestTimeout__(JNIEnv *env, jclass jc)
{
	if (g_keep == NULL) {
		return jdouble (0.0);
	}

	return (jdouble) g_keep->dutTestTimeout();
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    dutTestTimeout
 * Signature: (D)D
 */
jdouble JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_dutTestTimeout__D(JNIEnv *env, jclass jc, jdouble jd)
{
	if (g_keep == NULL) {
		return jdouble (0.0);
	}

	// GIL IMPLEMENT IN PM
	return (jdouble) (-1.0); // g_keep->dutTestTimeout((double) jd);
}


/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    pause
 * Signature: ()Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_pause(JNIEnv *env, jclass jc)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}

	ok = g_keep->pause();

	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    resume
 * Signature: ()Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_resume(JNIEnv *env, jclass jc)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}

	ok = g_keep->resume();

	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    endLot
 * Signature: ()Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_endLot(JNIEnv *env, jclass jc)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}

	ok = g_keep->endLot();

	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    currentCuriEquipment
 * Signature: (Lcom/credence/apps/isg/Tools/StringReference;)Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_currentCuriEquipment(JNIEnv *env, jclass jc, jobject jobj)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}

	std::string l_str;
	ok = g_keep->currentCuriEquipment(l_str);

	if (ok) {
		jstring jstr = env->NewStringUTF(l_str.c_str());
		env->CallObjectMethod(jobj, g_keep->m_SetStringReferenceMethod, jstr);

	}

	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    getCuriEquipmentList
 * Signature: ([Ljava/lang/String;)Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_getCuriEquipmentList(JNIEnv *env, jclass jc, jobjectArray jobj)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}

	// GILGIL IMPLEMENT

	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    setCuriEquipment
 * Signature: (Ljava/lang/String;)Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_setCuriEquipment(JNIEnv * env, jclass jc, jstring js)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}

	const char *l_js = env->GetStringUTFChars(js, NULL);
 
	std::string l_str(l_js);

	env->ReleaseStringUTFChars(js, l_js);

	ok = g_keep->setCuriEquipment(l_str);

	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    testProgram_IO_Window
 * Signature: ()Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_testProgram_1IO_1Window__(JNIEnv *env, jclass jc)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}

	ok = g_keep->testProgram_IO_Window();

	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    testProgram_IO_Window
 * Signature: (Z)Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_testProgram_1IO_1Window__Z(JNIEnv *env, jclass jc, jboolean jb)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}

	ok = g_keep->testProgram_IO_Window((jb == JNI_FALSE ? false : true));

	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    setLotParam
 * Signature: (Ljava/lang/String;Ljava/lang/String;)Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_setLotParam(JNIEnv * env, jclass jc, jstring js, jstring js2)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}
	const char *l_js = env->GetStringUTFChars(js, NULL);
 
	std::string token(l_js);

	env->ReleaseStringUTFChars(js, l_js);
	
	l_js = env->GetStringUTFChars(js2, NULL);
 
	std::string value(l_js);

	env->ReleaseStringUTFChars(js2, l_js);

	if (ok) ok = g_keep->setLotParam(token, value);

	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    getLotParam
 * Signature: (Ljava/lang/String;Lcom/credence/apps/isg/Tools/StringReference;)Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_getLotParam(JNIEnv *env, jclass jc, jstring js, jobject jobj)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}

	const char *l_js = env->GetStringUTFChars(js, NULL);
 
	std::string token(l_js);

	env->ReleaseStringUTFChars(js, l_js);

	std::string value("");

	ok = g_keep->getLotParam(token, value);

	if (ok) {
		jstring jstr = env->NewStringUTF(value.c_str());
		env->CallObjectMethod(jobj, g_keep->m_SetStringReferenceMethod, jstr);
		env->DeleteLocalRef(jstr);
	}

	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    setWaferParam
 * Signature: (Ljava/lang/String;Ljava/lang/String;)Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_setWaferParam(JNIEnv * env, jclass jc, jstring js, jstring js2)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}
	const char *l_js = env->GetStringUTFChars(js, NULL);
 
	std::string token(l_js);

	env->ReleaseStringUTFChars(js, l_js);
	
	l_js = env->GetStringUTFChars(js2, NULL);
 
	std::string value(l_js);

	env->ReleaseStringUTFChars(js2, l_js);

	if (ok) ok = g_keep->setWaferParam(token, value);

	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    getWaferParam
 * Signature: (Ljava/lang/String;Lcom/credence/apps/isg/Tools/StringReference;)Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_getWaferParam(JNIEnv *env, jclass jc, jstring js, jobject jobj)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}

	const char *l_js = env->GetStringUTFChars(js, NULL);
 
	std::string token(l_js);

	env->ReleaseStringUTFChars(js, l_js);

	std::string value("");

	ok = g_keep->getWaferParam(token, value);

	if (ok) {
		jstring jstr = env->NewStringUTF(value.c_str());
		env->CallObjectMethod(jobj, g_keep->m_SetStringReferenceMethod, jstr);
		env->DeleteLocalRef(jstr);
	}

	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    start_datalog
 * Signature: (Ljava/lang/String;Ljava/lang/String;Z)Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_start_1datalog(JNIEnv *env, jclass jc, jstring js, jstring js2, jboolean jb)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}
	const char *l_js = env->GetStringUTFChars(js, NULL);
 
	std::string token(l_js);

	env->ReleaseStringUTFChars(js, l_js);
	
	l_js = env->GetStringUTFChars(js2, NULL);
 
	std::string value(l_js);

	env->ReleaseStringUTFChars(js2, l_js);

	bool perSite = (jb == JNI_FALSE ? false : true);

	if (ok) ok = g_keep->start_datalog(token, value, perSite);

	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    stop_datalog
 * Signature: (Ljava/lang/String;)Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_stop_1datalog(JNIEnv * env, jclass jc, jstring js)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}
	const char *l_js = env->GetStringUTFChars(js, NULL);
 
	std::string token(l_js);

	env->ReleaseStringUTFChars(js, l_js);
	
	if (ok) ok = g_keep->stop_datalog(token);

	return (ok ? JNI_TRUE : JNI_FALSE);
}


/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    setDatalogSwitchEntry
 * Signature: (Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;)Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_setDatalogSwitchEntry(JNIEnv *env, jclass jc, jstring js1, jstring js2, jstring js3, jstring js4)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}
	const char *l_js = env->GetStringUTFChars(js1, NULL);
 
	std::string id(l_js);

	env->ReleaseStringUTFChars(js1, l_js);
	
	l_js = env->GetStringUTFChars(js2, NULL);
 
	std::string token(l_js);

	env->ReleaseStringUTFChars(js2, l_js);

	l_js = env->GetStringUTFChars(js3, NULL);
 
	std::string value(l_js);

	env->ReleaseStringUTFChars(js3, l_js);

	l_js = env->GetStringUTFChars(js4, NULL);
 
	std::string test(l_js);

	env->ReleaseStringUTFChars(js4, l_js);

	if (ok) ok = g_keep->setDatalogSwitchEntry(id, token, value, test);

	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    setSwitchTableEntry
 * Signature: (Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;)Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_setSwitchTableEntry(JNIEnv *env, jclass jc, jstring js1, jstring js2, jstring js3, jstring js4)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}
	const char *l_js = env->GetStringUTFChars(js1, NULL);
 
	std::string id(l_js);

	env->ReleaseStringUTFChars(js1, l_js);
	
	l_js = env->GetStringUTFChars(js2, NULL);
 
	std::string token(l_js);

	env->ReleaseStringUTFChars(js2, l_js);

	l_js = env->GetStringUTFChars(js3, NULL);
 
	std::string value(l_js);

	env->ReleaseStringUTFChars(js3, l_js);

	l_js = env->GetStringUTFChars(js4, NULL);
 
	std::string test(l_js);

	env->ReleaseStringUTFChars(js4, l_js);

	if (ok) ok = g_keep->setSwitchTableEntry(id, token, value, test);

	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    getDatalogDestinationList
 * Signature: ([Ljava/lang/String;)Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_getDatalogDestinationList(JNIEnv *env, jclass jc, jobjectArray jobj)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}

	// GILGIL IMPLEMENT

	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    getDatalogSwitchEntry
 * Signature: (Ljava/lang/String;Ljava/lang/String;Lcom/credence/apps/isg/Tools/StringReference;Ljava/lang/String;)Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_getDatalogSwitchEntry(JNIEnv *env, jclass jc, jstring js1, jstring js2, jobject jobj, jstring js4)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}
	const char *l_js = env->GetStringUTFChars(js1, NULL);
 
	std::string id(l_js);

	env->ReleaseStringUTFChars(js1, l_js);
	
	l_js = env->GetStringUTFChars(js2, NULL);
 
	std::string token(l_js);

	env->ReleaseStringUTFChars(js2, l_js);

	l_js = env->GetStringUTFChars(js4, NULL);
 
	std::string test(l_js);

	env->ReleaseStringUTFChars(js4, l_js);

	std::string value("");

	ok = g_keep->getDatalogSwitchEntry(id, token, value, test);

	if (ok) {
		jstring jstr = env->NewStringUTF(value.c_str());
		env->CallObjectMethod(jobj, g_keep->m_SetStringReferenceMethod, jstr);
	}
	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    getSwitchTableEntry
 * Signature: (Ljava/lang/String;Ljava/lang/String;Lcom/credence/apps/isg/Tools/StringReference;Ljava/lang/String;)Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_getSwitchTableEntry(JNIEnv *env, jclass jc, jstring js1, jstring js2, jobject jobj, jstring js4)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}
	const char *l_js = env->GetStringUTFChars(js1, NULL);
 
	std::string id(l_js);

	env->ReleaseStringUTFChars(js1, l_js);
	
	l_js = env->GetStringUTFChars(js2, NULL);
 
	std::string token(l_js);

	env->ReleaseStringUTFChars(js2, l_js);

	l_js = env->GetStringUTFChars(js4, NULL);
 
	std::string test(l_js);

	env->ReleaseStringUTFChars(js4, l_js);

	std::string value("");

	ok = g_keep->getSwitchTableEntry(id, token, value, test);

	if (ok) {
		jstring jstr = env->NewStringUTF(value.c_str());
		env->CallObjectMethod(jobj, g_keep->m_SetStringReferenceMethod, jstr);
	}
	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    setDatalogSampling
 * Signature: ([Lcom/credence/apps/isg/production_manager/sampleData;)Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_setDatalogSampling(JNIEnv *env, jclass jc, jobjectArray jobj)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}

	// GILGIL IMPLEMENT

	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    getDatalogSampling
 * Signature: ([Lcom/credence/apps/isg/production_manager/sampleData;)Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_getDatalogSampling(JNIEnv *env, jclass jc, jobjectArray jobj)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}

	// GILGIL IMPLEMENT

	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    autoUnloadWafer
 * Signature: (Z)Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_autoUnloadWafer(JNIEnv *env, jclass jc, jboolean jb)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}

	ok = g_keep->autoUnloadWafer((jb == JNI_FALSE ? false : true));

	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    autoEndLot
 * Signature: (Z)Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_autoEndLot(JNIEnv *env, jclass jc, jboolean jb)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}

	ok = g_keep->autoEndLot((jb == JNI_FALSE ? false : true));

	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    autoIndexDUT
 * Signature: (Z)Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_autoIndexDUT(JNIEnv *env, jclass jc, jboolean jb)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}

	ok = g_keep->autoIndexDUT((jb == JNI_FALSE ? false : true));

	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    indexTo
 * Signature: (JJJ)Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_indexTo(JNIEnv *env, jclass jc, jlong x, jlong y, jlong site)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}

	ok = g_keep->indexTo((long) x, (long) y, (long) site);

	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    robotInvoke
 * Signature: (Ljava/lang/String;)Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_robotInvoke__Ljava_lang_String_2(JNIEnv *env, jclass jc, jstring js)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}

	const char *l_js = env->GetStringUTFChars(js, NULL);
 
	std::string token(l_js);

	env->ReleaseStringUTFChars(js, l_js);

	ok = g_keep->robotInvoke(token);

	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    robotInvoke
 * Signature: (Ljava/lang/String;Ljava/lang/String;)Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_robotInvoke__Ljava_lang_String_2Ljava_lang_String_2(JNIEnv *env, jclass jc, jstring js1, jstring js2)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}

	const char *l_js = env->GetStringUTFChars(js1, NULL);
 
	std::string token(l_js);

	env->ReleaseStringUTFChars(js1, l_js);

	l_js = env->GetStringUTFChars(js2, NULL);
 
	std::string param(l_js);

	env->ReleaseStringUTFChars(js2, l_js);

	ok = g_keep->robotInvoke(token, param);

	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    robotGet
 * Signature: (Ljava/lang/String;)Ljava/lang/String;
 */
jstring JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_robotGet(JNIEnv *env, jclass jc, jstring js)
{
	jstring jstr;
	if (g_keep == NULL) {
		jstr = env->NewStringUTF("MEMORY ERROR: No Production Manager Interface Available");
		return jstr;
	}

	const char *l_js = env->GetStringUTFChars(js, NULL);
 
	std::string l_str(l_js);

	env->ReleaseStringUTFChars(js, l_js);

	jstr = env->NewStringUTF(g_keep->robotGet(l_str).c_str());

	return jstr;
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    robotSet
 * Signature: (Ljava/lang/String;Ljava/lang/String;)Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_robotSet(JNIEnv *env, jclass jc, jstring js1, jstring js2)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}

	const char *l_js = env->GetStringUTFChars(js1, NULL);
 
	std::string token(l_js);

	env->ReleaseStringUTFChars(js1, l_js);

	l_js = env->GetStringUTFChars(js2, NULL);
 
	std::string value(l_js);

	env->ReleaseStringUTFChars(js2, l_js);

	ok = g_keep->robotSet(token, value);

	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    getSiteInfo
 * Signature: (Lcom/credence/apps/isg/Tools/longReference;Lcom/credence/apps/isg/Tools/longReference;)Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_getSiteInfo(JNIEnv *env, jclass jc, jobject jobj1, jobject jobj2)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}

	long testerSites = 0, robotSites = 0;

	ok = g_keep->getSiteInfo(testerSites, robotSites);

	if (ok) {
		env->SetLongField(jobj1, g_keep->m_longReferenceField, (jlong) testerSites);
		env->SetLongField(jobj2, g_keep->m_longReferenceField, (jlong) robotSites);
	}

	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    getMapInfo
 * Signature: (Lcom/credence/apps/isg/Tools/StringReference;Lcom/credence/apps/isg/Tools/doubleReference;Lcom/credence/apps/isg/Tools/doubleReference;Lcom/credence/apps/isg/Tools/doubleReference;Lcom/credence/apps/isg/Tools/StringReference;Lcom/credence/apps/isg/Tools/longReference;Lcom/credence/apps/isg/Tools/longReference;Lcom/credence/apps/isg/Tools/booleanReference;Lcom/credence/apps/isg/Tools/booleanReference;)Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_getMapInfo(JNIEnv *env, jclass jc, jobject jobj1, jobject jobj2, jobject jobj3, jobject jobj4, jobject jobj5, jobject jobj6, jobject jobj7, jobject jobj8, jobject jobj9)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}

	std::string units;
	double mapSize;
	double dieHeight;
	double dieWidth;
	std::string mapOrientation;
	long centerX;
	long centerY;
	bool upPositive;
	bool rightPositive;
	ok = g_keep->getMapInfo(units, mapSize, dieHeight, dieWidth, mapOrientation, centerX, centerY, upPositive, rightPositive);

	if (ok) {
		// For bool and double references, we just get the class locally as this function
		// should not be called that often.
		jclass l_dc = env->FindClass("com/credence/apps/isg/Tools/doubleReference");
		jfieldID l_df = env->GetFieldID(l_dc, "m_double", "D");
		env->DeleteLocalRef(l_dc);

		jclass l_bc = env->FindClass("com/credence/apps/isg/Tools/booleanReference");
		jfieldID l_bf = env->GetFieldID(l_bc, "m_boolean", "Z");
		env->DeleteLocalRef(l_bc);

		jstring jstr = env->NewStringUTF(units.c_str());
		env->CallObjectMethod(jobj1, g_keep->m_SetStringReferenceMethod, jstr);
		env->DeleteLocalRef(jstr);

		env->SetDoubleField(jobj2, l_df, (jdouble) mapSize);
		env->SetDoubleField(jobj3, l_df, (jdouble) dieHeight);
		env->SetDoubleField(jobj4, l_df, (jdouble) dieWidth);

		jstr = env->NewStringUTF(mapOrientation.c_str());
		env->CallObjectMethod(jobj5, g_keep->m_SetStringReferenceMethod, jstr);
		env->DeleteLocalRef(jstr);

		env->SetLongField(jobj6, g_keep->m_longReferenceField, (jlong) centerX);
		env->SetLongField(jobj7, g_keep->m_longReferenceField, (jlong) centerY);

		env->SetBooleanField(jobj8, l_bf, (upPositive ? JNI_FALSE : JNI_TRUE));
		env->SetBooleanField(jobj9, l_bf, (rightPositive ? JNI_FALSE : JNI_TRUE));
	}



	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    startApplication
 * Signature: (Ljava/lang/String;Lcom/credence/apps/isg/Tools/longReference;)Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_startApplication(JNIEnv *env, jclass jc, jstring js, jobject jobj)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}

	const char *l_js = env->GetStringUTFChars(js, NULL);
 
	std::string token(l_js);

	env->ReleaseStringUTFChars(js, l_js);

	long pid = 0;

	ok = g_keep->startApplication(token, pid);

	if (ok) env->SetLongField(jobj, g_keep->m_longReferenceField, (jlong) pid);


	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    executeManualFlow
 * Signature: (Ljava/lang/String;)Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_executeManualFlow(JNIEnv *env, jclass jc, jstring js)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}

	const char *l_js = env->GetStringUTFChars(js, NULL);
 
	std::string token(l_js);

	env->ReleaseStringUTFChars(js, l_js);

	ok = g_keep->executeManualFlow(token);


	return (ok ? JNI_TRUE : JNI_FALSE);
}

/*
 * Class:     com_credence_apps_isg_production_manager_jniProductionManager
 * Method:    getTestList
 * Signature: ([Ljava/lang/String;Ljava/lang/String;)Z
 */
jboolean JNICALL Java_com_credence_apps_isg_production_1manager_jniProductionManager_getTestList(JNIEnv *env, jclass jc, jobjectArray jobjArr, jstring js)
{
	bool ok = false;

	if (g_keep == NULL) {
		return JNI_FALSE;
	}

	// GILGIL IMPLEMENT

	return (ok ? JNI_TRUE : JNI_FALSE);
}
