#include <cmos_curi_platform.h>
#include <com_ltxc_tester_connection_cadence_awtToLed.h>

#include "awt2led.h"


JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM *jvm, void *reserved);
JNIEXPORT void JNICALL JNI_OnUnload(JavaVM *jvm, void *reserved);

class CjniAwtConnection : public CawtConnection {
private:
        curi::utilities::CStack<LedConnectionStatus> m_serverNotices;
public:
	CjniAwtConnection() {}
	virtual ~CjniAwtConnection() {}

        bool onServerEvent(LedConnectionStatus event) {
            m_serverNotices.push(event);
            return true;
        }

        curi::utilities::CStack<LedConnectionStatus>& serverNotices(void) { return m_serverNotices; }

        const std::vector<jint>& tojIntVector(std::vector<jint>& jData, CawtConnection::CtesterArray& a)
        {
            size_t aSize = a.arraySize();

            jData.resize(aSize, 0);
            switch (a.arrayType()) {
            case ST_INTEGER:
                _2jInt(aSize, a.getArrayConvert().pInt, jData);
                break;
            case ST_LWORD:
                _2jInt(aSize, a.getArrayConvert().puInt, jData);
                break;
            case ST_WORD:
                _2jInt(aSize, a.getArrayConvert().puShort, jData);
                break;
            case ST_SHORT:
                _2jInt(aSize, a.getArrayConvert().pShort, jData);
                break;
//            case ST_UNSIGNED:
//                _2jInt(aSize, arrayData.pInt, jData);
//                break;
            case ST_FLOAT:
                _2jInt(aSize, a.getArrayConvert().pFloat, jData);
                break;
            case ST_DOUBLE:
                _2jInt(aSize, a.getArrayConvert().pDouble, jData);
                break;
            }
            return jData;
        }

        const std::vector<jdouble>& tojDoubleVector(std::vector<jdouble>& jData, CawtConnection::CtesterArray& a)
        {
            size_t aSize = a.arraySize();

            jData.resize(aSize, 0);
            switch (a.arrayType()) {
            case ST_INTEGER:
                _2jDouble(aSize, a.getArrayConvert().pInt, jData);
                break;
            case ST_LWORD:
                _2jDouble(aSize, a.getArrayConvert().puInt, jData);
                break;
            case ST_WORD:
                _2jDouble(aSize, a.getArrayConvert().puShort, jData);
                break;
            case ST_SHORT:
                _2jDouble(aSize, a.getArrayConvert().pShort, jData);
                break;
//            case ST_UNSIGNED:
//                _2jInt(arraySize(), m_arrayData.pInt, jData);
//                break;
            case ST_FLOAT:
                _2jDouble(aSize, a.getArrayConvert().pFloat, jData);
                break;
            case ST_DOUBLE:
                _2jDouble(aSize, a.getArrayConvert().pDouble, jData);
                break;
            }
            return jData;
        }


        bool fromjInt(jint *jData, jsize jArraySize, CawtConnection::CtesterArray& a) {
            if (jArraySize > (int) a.arraySize()) { // prevent overflows.
                jArraySize = (int) a.arraySize();
            }
            bool ok = false;

            switch (a.arrayType()) {
            case ST_INTEGER:
                ok = _fromjInt(jArraySize, a.getArrayConvert().pInt, jData);
                break;
            case ST_LWORD:
                ok = _fromjInt(jArraySize, a.getArrayConvert().puInt, jData);
                break;
            case ST_WORD:
                ok = _fromjInt(jArraySize, a.getArrayConvert().puShort, jData);
                break;
            case ST_SHORT:
                ok = _fromjInt(jArraySize, a.getArrayConvert().pShort, jData);
                break;
//            case ST_UNSIGNED:
//                _2jInt(jArraySize, a.getArrayConvert().pInt, jData);
//                break;
            case ST_FLOAT:
                ok = _fromjInt(jArraySize, a.getArrayConvert().pFloat, jData);
                break;
            case ST_DOUBLE:
                ok = _fromjInt(jArraySize, a.getArrayConvert().pDouble, jData);
                break;
            }
            if (ok) a.exiternalChange();

            return ok;
        }

        bool fromjDouble(jdouble *jData, jsize jArraySize, CawtConnection::CtesterArray& a) {
            if (jArraySize > (int) a.arraySize()) { // prevent overflows.
                jArraySize = (int) a.arraySize();
            }
            bool ok = false;

            switch (a.arrayType()) {
            case ST_INTEGER:
                ok = _fromjDouble(jArraySize, a.getArrayConvert().pInt, jData);
                break;
            case ST_LWORD:
                ok = _fromjDouble(jArraySize, a.getArrayConvert().puInt, jData);
                break;
            case ST_WORD:
                ok = _fromjDouble(jArraySize, a.getArrayConvert().puShort, jData);
                break;
            case ST_SHORT:
                ok = _fromjDouble(jArraySize, a.getArrayConvert().pShort, jData);
                break;
//            case ST_UNSIGNED:
//                _2jInt(jArraySize, m_arrayData.pInt, jData);
//                break;
            case ST_FLOAT:
                ok = _fromjDouble(jArraySize, a.getArrayConvert().pFloat, jData);
                break;
            case ST_DOUBLE:
                ok = _fromjDouble(jArraySize, a.getArrayConvert().pDouble, jData);
                break;
            }
            if (ok) a.exiternalChange();
            return ok;
        }
private:

        void _2jInt(size_t elems, int *data, std::vector<jint>& jData)
        {
            for (size_t idx = 0; idx < jData.size(); idx++) {
                jData[idx] = (jint) data[idx];
            }
        }

        void _2jInt(size_t elems, unsigned int *data, std::vector<jint>& jData)
        {
            for (size_t idx = 0; idx < jData.size(); idx++) {
                jData[idx] = (jint) data[idx];
            }
        }

        void _2jInt(size_t elems, short *data, std::vector<jint>& jData)
        {
            for (size_t idx = 0; idx < jData.size(); idx++) {
                jData[idx] = (jint) data[idx];
            }
        }

        void _2jInt(size_t elems, unsigned short *data, std::vector<jint>& jData)
        {
            for (size_t idx = 0; idx < jData.size(); idx++) {
                jData[idx] = (jint) data[idx];
            }
        }

        void _2jInt(size_t elems, float *data, std::vector<jint>& jData)
        {
            for (size_t idx = 0; idx < jData.size(); idx++) {
                jData[idx] = (jint) data[idx];
            }
        }
        void _2jInt(size_t elems, double *data, std::vector<jint>& jData)
        {
            for (size_t idx = 0; idx < jData.size(); idx++) {
                jData[idx] = (jint) data[idx];
            }
        }

        bool _fromjInt(size_t elems, int *data, jint *jData)
        {
            bool ok = true;
            try {
                for (size_t idx = 0; idx < elems; idx++) {
                    data[idx] = (int) jData[idx];
                }
            }
            catch (...) {
                ok = false;
            }
            return ok;
        }

        bool _fromjInt(size_t elems, short *data, jint * jData)
        {
            bool ok = true;
            try {
                for (size_t idx = 0; idx < elems; idx++) {
                    data[idx] = (short) jData[idx];
                }
            }
            catch (...) {
                ok = false;
            }
            return ok;
        }

        bool _fromjInt(size_t elems, unsigned int *data, jint *jData)
        {
            bool ok = true;
            try {
                for (size_t idx = 0; idx < elems; idx++) {
                    data[idx] = (unsigned int) jData[idx];
                }
            }
            catch (...) {
                ok = false;
            }
            return ok;
        }

        bool _fromjInt(size_t elems, unsigned short *data, jint * jData)
        {
            bool ok = true;
            try {
                for (size_t idx = 0; idx < elems; idx++) {
                    data[idx] = (unsigned short) jData[idx];
                }
            }
            catch (...) {
                ok = false;
            }
            return ok;
        }

        bool _fromjInt(size_t elems, float *data, jint * jData)
        {
            bool ok = true;
            try {
                for (size_t idx = 0; idx < elems; idx++) {
                    data[idx] = (float) jData[idx];
                }
            }
            catch (...) {
                ok = false;
            }
            return ok;
        }
        bool _fromjInt(size_t elems, double *data, jint * jData)
        {
            bool ok = true;
            try {
                for (size_t idx = 0; idx < elems; idx++) {
                    data[idx] = (double) jData[idx];
                }
            }
            catch (...) {
                ok = false;
            }
            return ok;
        }


        void _2jDouble(size_t elems, int *data, std::vector<jdouble>& jData)
        {
            for (size_t idx = 0; idx < jData.size(); idx++) {
                jData[idx] = (jdouble) data[idx];
            }
        }
        void _2jDouble(size_t elems, short *data, std::vector<jdouble>& jData)
        {
            for (size_t idx = 0; idx < jData.size(); idx++) {
                jData[idx] = (jdouble) data[idx];
            }
        }
        void _2jDouble(size_t elems, unsigned int *data, std::vector<jdouble>& jData)
        {
            for (size_t idx = 0; idx < jData.size(); idx++) {
                jData[idx] = (jdouble) data[idx];
            }
        }
        void _2jDouble(size_t elems, unsigned short *data, std::vector<jdouble>& jData)
        {
            for (size_t idx = 0; idx < jData.size(); idx++) {
                jData[idx] = (jdouble) data[idx];
            }
        }
        void _2jDouble(size_t elems, float *data, std::vector<jdouble>& jData)
        {
            for (size_t idx = 0; idx < jData.size(); idx++) {
                jData[idx] = (jdouble) data[idx];
            }
        }
        void _2jDouble(size_t elems, double *data, std::vector<jdouble>& jData)
        {
            for (size_t idx = 0; idx < jData.size(); idx++) {
                jData[idx] = (jdouble) data[idx];
            }
        }

        bool _fromjDouble(size_t elems, int *data, jdouble *jData)
        {
            bool ok = true;
            try {
                for (size_t idx = 0; idx < elems; idx++) {
                    data[idx] = (int) jData[idx];
                }
            }
            catch (...) {
                ok = false;
            }
            return ok;
        }

        bool _fromjDouble(size_t elems, short *data, jdouble * jData)
        {
            bool ok = true;
            try {
                for (size_t idx = 0; idx < elems; idx++) {
                    data[idx] = (short) jData[idx];
                }
            }
            catch (...) {
                ok = false;
            }
            return ok;
        }
        bool _fromjDouble(size_t elems, unsigned int *data, jdouble *jData)
        {
            bool ok = true;
            try {
                for (size_t idx = 0; idx < elems; idx++) {
                    data[idx] = (unsigned int) jData[idx];
                }
            }
            catch (...) {
                ok = false;
            }
            return ok;
        }

        bool _fromjDouble(size_t elems, unsigned short *data, jdouble * jData)
        {
            bool ok = true;
            try {
                for (size_t idx = 0; idx < elems; idx++) {
                    data[idx] = (unsigned short) jData[idx];
                }
            }
            catch (...) {
                ok = false;
            }
            return ok;
        }
        bool _fromjDouble(size_t elems, float *data, jdouble * jData)
        {
            bool ok = true;
            try {
                for (size_t idx = 0; idx < elems; idx++) {
                    data[idx] = (float) jData[idx];
                }
            }
            catch (...) {
                ok = false;
            }
            return ok;
        }
        bool _fromjDouble(size_t elems, double *data, jdouble * jData)
        {
            bool ok = true;
            try {
                for (size_t idx = 0; idx < elems; idx++) {
                    data[idx] = (double) jData[idx];
                }
            }
            catch (...) {
                ok = false;
            }
            return ok;
        }
};

CjniAwtConnection g_awtConnection;

JNIEXPORT jint JNICALL Java_com_ltxc_tester_connection_cadence_awtToLed__1_1pollForEvent
(JNIEnv *env, jclass jc, jlong timeout)
{
    jint nextEvent = com_ltxc_tester_connection_cadence_awtToLed_NO_EVENT_UPDATE;
    CawtConnection::LedConnectionStatus l_status = CawtConnection::NO_UPDATE;

    bool didPop = g_awtConnection.serverNotices().pop(l_status, (long) timeout);

    if (didPop) {
        switch (l_status) {
    //    case CawtConnection::LED_CONNECT:
    //        nextEvent = com_ltxc_tester_connection_cadence_awtToLed_LED_CONNECT; // Not using at the moment.
    //        break;
        case CawtConnection::RW_ENABLE:
            nextEvent = com_ltxc_tester_connection_cadence_awtToLed_RW_ENABLE;
            break;
        case CawtConnection::RW_DISABLE:
            nextEvent = com_ltxc_tester_connection_cadence_awtToLed_RW_DISABLE;
            break;
        case CawtConnection::UPDATED_ARRAYS:
            nextEvent = com_ltxc_tester_connection_cadence_awtToLed_UPDATED_ARRAY;
            break;
        case CawtConnection::LED_DISCONNECT:
            nextEvent = com_ltxc_tester_connection_cadence_awtToLed_LED_DISCONNECT;
            break;
        default:
            nextEvent = com_ltxc_tester_connection_cadence_awtToLed_NO_EVENT_UPDATE;
        }
    }

    return nextEvent;
}

JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM *jvm, void *reserved)
{
//     g_awtConnection.JVM(jvm);
    return JNI_VERSION_1_4;
}

JNIEXPORT void JNICALL JNI_OnUnload(JavaVM *jvm, void *reserved)
{
//     g_awtConnection.JVM(NULL);
    g_awtConnection.disconnect();
}

JNIEXPORT jboolean JNICALL Java_com_ltxc_tester_connection_cadence_awtToLed__1_1connect__Ljava_lang_String_2
(JNIEnv *env, jclass jc, jstring testerName)
{
    const char * whichTester = env->GetStringUTFChars(testerName, NULL);

    bool ok = (NULL != whichTester);
    if (ok) ok = g_awtConnection.connect(whichTester);

    env->ReleaseStringUTFChars(testerName, whichTester);

    return(jboolean) ok;
}

JNIEXPORT jboolean JNICALL Java_com_ltxc_tester_connection_cadence_awtToLed__1_1connect__Ljava_lang_String_2I
(JNIEnv *env, jclass jc, jstring host, jint port)
{
    const char *whichHost = env->GetStringUTFChars(host, NULL);

    bool ok = (NULL != whichHost);
    if (ok) ok = g_awtConnection.connect(whichHost, port);

    env->ReleaseStringUTFChars(host, whichHost);
    return(jboolean) ok;
}

JNIEXPORT jboolean JNICALL Java_com_ltxc_tester_connection_cadence_awtToLed__1_1isConnected
(JNIEnv *env, jclass jc)
{
    return(jboolean) g_awtConnection.isConnected();
}

JNIEXPORT jboolean JNICALL Java_com_ltxc_tester_connection_cadence_awtToLed__1_1disconnect
(JNIEnv *env, jclass jc)
{
    return(jboolean) g_awtConnection.disconnect();
}

JNIEXPORT jobjectArray JNICALL Java_com_ltxc_tester_connection_cadence_awtToLed__1_1getArrayList
(JNIEnv *env, jclass jc, jstring pathSeed)
{
    jobjectArray strList = NULL;
    std::string whichPathSeed("");
    if (NULL != pathSeed) {
        const char *p = env->GetStringUTFChars(pathSeed, NULL);
        if (p) whichPathSeed = p;
        env->ReleaseStringUTFChars(pathSeed, p);
    }

    std::vector<std::string> l_arrayNames;
    if (g_awtConnection.getArrayNames(l_arrayNames, whichPathSeed)) {
        strList = (jobjectArray) env->NewObjectArray(l_arrayNames.size(), env->FindClass("java/lang/String"), env->NewStringUTF(""));
        if (NULL  == strList) return NULL; // Out of memory error thrown.

        for (size_t idx = 0; idx < l_arrayNames.size(); idx++) {
            env->SetObjectArrayElement(strList, idx, env->NewStringUTF(l_arrayNames[idx].c_str()));
        }
    }

    return strList;
}

JNIEXPORT jobjectArray JNICALL Java_com_ltxc_tester_connection_cadence_awtToLed__1_1getUpdateArrayList
(JNIEnv *env, jclass jc, jstring pathSeed)
{
    jobjectArray strList = NULL;

    std::string whichPathSeed("");
    if (NULL != pathSeed) {
        const char *p = env->GetStringUTFChars(pathSeed, NULL);
        if (p) whichPathSeed = p;
        env->ReleaseStringUTFChars(pathSeed, p);
    }

    std::vector<std::string> l_arrayNames;
    if (g_awtConnection.getUpdatedArrayNames(l_arrayNames, whichPathSeed)) {
        strList = (jobjectArray) env->NewObjectArray(l_arrayNames.size(), env->FindClass("java/lang/String"), env->NewStringUTF(""));
        if (NULL  == strList) return NULL; // Out of memory error thrown.

        for (size_t idx = 0; idx < l_arrayNames.size(); idx++) {
            env->SetObjectArrayElement(strList, idx, env->NewStringUTF(l_arrayNames[idx].c_str()));
        }
    }

    return strList;
}


JNIEXPORT jstring JNICALL Java_com_ltxc_tester_connection_cadence_awtToLed__1_1defaultArrayName
(JNIEnv *env, jclass jc, jstring js)
{
    if (!g_awtConnection.isConnected()) return(jstring) NULL;
    const std::string& defName = g_awtConnection.getDefaultArrayName();

    jstring jsReturn = env->NewStringUTF(defName.c_str());

    return jsReturn;
}


JNIEXPORT jlong JNICALL Java_com_ltxc_tester_connection_cadence_awtToLed__1_1getArrayType
(JNIEnv *env , jclass jc, jstring path)
{
    std::string whichPath("");
    if (NULL != path) {
        const char *p = env->GetStringUTFChars(path, NULL);
        if (p) whichPath = p;
        env->ReleaseStringUTFChars(path, p);
    }

    jlong l_jl =  com_ltxc_tester_connection_cadence_awtToLed_ST_UNKNOWN_TYPE;

    CawtConnection::CtesterArray& ta = g_awtConnection.get(whichPath);

    switch (ta.arrayType()) {
    case ST_INTEGER:
        l_jl = com_ltxc_tester_connection_cadence_awtToLed_ST_INTEGER;
        break;
    case ST_WORD:
        l_jl = com_ltxc_tester_connection_cadence_awtToLed_ST_WORD;
        break;
    case ST_LWORD:
//    case ST_UNSIGNED:
        l_jl = com_ltxc_tester_connection_cadence_awtToLed_ST_LWORD;
        break;
    case ST_FLOAT:
        l_jl = com_ltxc_tester_connection_cadence_awtToLed_ST_FLOAT;
        break;
    case ST_DOUBLE:
        l_jl = com_ltxc_tester_connection_cadence_awtToLed_ST_DOUBLE;
        break;
    }
    return l_jl;
}


JNIEXPORT jint JNICALL Java_com_ltxc_tester_connection_cadence_awtToLed__1_1getArraySize
(JNIEnv *env, jclass jc, jstring path)
{
    std::string whichPath("");
    if (NULL != path) {
        const char *p = env->GetStringUTFChars(path, NULL);
        if (p) whichPath = p;
        env->ReleaseStringUTFChars(path, p);
    }

    int tSize = g_awtConnection.get(whichPath).arraySize();
    return tSize;
}

#if 0
JNIEXPORT jobjectArray JNICALL Java_com_ltxc_tester_connection_cadence_awtToLed_getArray
(JNIEnv *env, jclass jc, jstring path)
{
#if 0
    std::string whichPath("");
    if (NULL != path) {
        const char *p = env->GetStringUTFChars(path, NULL);
        if (p) whichPath = p;
    }

    CawtConnection::CtesterArray& ta = g_awtConnection.get(whichPath);

    jobjectArray dataPoints = NULL;

    if (ta.arraySize() == 0) {
        return NULL;
    }

    // We are not dealing with CRECT or POLAR at the moment.

    if ((ST_DOUBLE == ta.arrayType()) || (ST_FLOAT == ta.arrayType())) { // RRECT
        dataPoints = env->NewObjectArray(ta.arraySize(), env->FindClass("java/lang/Double"), NULL);
        if (NULL == dataPoints) return NULL;
        for (size_t idx = 0; idx < ta.arraySize(); idx++) {
            env->SetObjectArrayElement(dataPoints, idx, ta.getDoubleValue(idx));
        }
    }
    else { // RLONG
        dataPoints = env->NewObjectArray(ta.arraySize(), env->FindClass("java/lang/Integer"), NULL);
        if (NULL == dataPoints) return NULL;
        for (size_t idx = 0; idx < ta.arraySize(); idx++) {
            env->SetObjectArrayElement(dataPoints, idx, ta.getIntValue(idx));
        }
    }

    return dataPoints;
#else
    return NULL;
#endif
}
#endif


//JNIEXPORT jfloatArray JNICALL Java_com_ltxc_tester_connection_cadence_awtToLed_getFloatArray
//  (JNIEnv *env , jclass jc, jstring path)
//{
//    return NULL;
//}
//
//JNIEXPORT jlongArray JNICALL Java_com_ltxc_tester_connection_cadence_awtToLed_getLongArray
//  (JNIEnv *env , jclass jc, jstring path)
//{
//    return NULL;
//}


/*
 * Class:     com_ltxc_tester_connection_cadence_awtToLed
 * Method:    __setReadNotify
 * Signature: (Ljava/lang/String;Z)Z
 */
JNIEXPORT jboolean JNICALL Java_com_ltxc_tester_connection_cadence_awtToLed__1_1setReadNotify
(JNIEnv *env, jclass jc, jstring path, jboolean notifyOnChange)
{
    std::string whichPath("");
    if (NULL != path) {
        const char *p = env->GetStringUTFChars(path, NULL);
        if (p) whichPath = p;
        env->ReleaseStringUTFChars(path, p);
    }

    if (whichPath.length() <1) return(jboolean) false;

    CawtConnection::CtesterArray& ta = g_awtConnection.get(whichPath);
    return(jboolean) ta.notifyOnChange(notifyOnChange ? true : false);
}

JNIEXPORT jintArray JNICALL Java_com_ltxc_tester_connection_cadence_awtToLed__1_1getIntArray
(JNIEnv *env , jclass jc, jstring path)
{
    std::string whichPath("");
    if (NULL != path) {
        const char *p = env->GetStringUTFChars(path, NULL);
        if (p) whichPath = p;
        env->ReleaseStringUTFChars(path, p);
    }

    if (whichPath.length() <1) return NULL;

    CawtConnection::CtesterArray& ta = g_awtConnection.get(whichPath);

    if (ta.arraySize() < 1) return NULL;

    jintArray dataPoints = NULL;

    dataPoints = env->NewIntArray(ta.arraySize());

    if (NULL == dataPoints) return NULL;

    std::vector<jint> l_jintData;

    g_awtConnection.tojIntVector(l_jintData, ta);

    env->SetIntArrayRegion(dataPoints, 0, l_jintData.size(), &(l_jintData[0]));

    return dataPoints;
}

JNIEXPORT jdoubleArray JNICALL Java_com_ltxc_tester_connection_cadence_awtToLed__1_1getDoubleArray
(JNIEnv *env , jclass jc, jstring path)
{
    std::string whichPath("");
    if (NULL != path) {
        const char *p = env->GetStringUTFChars(path, NULL);
        if (p) whichPath = p;
        env->ReleaseStringUTFChars(path, p);
    }

    if (whichPath.length() <1) return NULL;

    CawtConnection::CtesterArray& ta = g_awtConnection.get(whichPath);

    if (ta.arraySize() < 1) return NULL;

    jdoubleArray dataPoints = NULL;

    dataPoints = env->NewDoubleArray(ta.arraySize());

    if (NULL == dataPoints) return NULL;

    std::vector<jdouble> l_jdoubleData;

    g_awtConnection.tojDoubleVector(l_jdoubleData, ta);

    env->SetDoubleArrayRegion(dataPoints, 0, l_jdoubleData.size(), &(l_jdoubleData[0]));

    return dataPoints;
}

JNIEXPORT jboolean JNICALL Java_com_ltxc_tester_connection_cadence_awtToLed__1_1putIntArray
(JNIEnv *env, jclass jc, jstring path, jintArray data)
{
    if (!g_awtConnection.isConnected()) return(jboolean) false;

    std::string whichPath("");
    if (NULL != path) {
        const char *p = env->GetStringUTFChars(path, NULL);
        if (p) whichPath = p;
        env->ReleaseStringUTFChars(path, p);
        if (!p) return(jboolean) false;
    }

    CawtConnection::CtesterArray& ta = g_awtConnection.get(whichPath);
    if (ta.name().length() < 1) return(jboolean) false; // Got the emptyArray, so could not match with tester array.

    jint *dataArray = env->GetIntArrayElements(data, 0);


    if (NULL == dataArray) return(jboolean) false;

    jsize dataSize = env->GetArrayLength(data);

    if (0 == dataSize) return(jboolean) false;

    g_awtConnection.fromjInt(dataArray, dataSize, ta);

    if (data) {
        env->ReleaseIntArrayElements(data, dataArray, 0);
    }

    return(jboolean) g_awtConnection.put(whichPath);
}

JNIEXPORT jboolean JNICALL Java_com_ltxc_tester_connection_cadence_awtToLed__1_1putDoubleArray
(JNIEnv *env, jclass jc, jstring path, jdoubleArray data)
{
    if (!g_awtConnection.isConnected()) return(jboolean) false;

    std::string whichPath("");
    if (NULL != path) {
        const char *p = env->GetStringUTFChars(path, NULL);
        if (p) whichPath = p;
        env->ReleaseStringUTFChars(path, p);
        if (!p) return(jboolean) false;
    }

    CawtConnection::CtesterArray& ta = g_awtConnection.get(whichPath);
    if (ta.name().length() < 1) return(jboolean) false; // Got the emptyArray, so could not match with tester array.

    jdouble *dataArray = env->GetDoubleArrayElements(data, 0);


    if (NULL == dataArray) return(jboolean) false;

    jsize dataSize = env->GetArrayLength(data);

    if (0 == dataSize) return(jboolean) false;

    g_awtConnection.fromjDouble(dataArray, dataSize, ta);

    if (data) {
        env->ReleaseDoubleArrayElements(data, dataArray, 0);
    }

    return(jboolean) g_awtConnection.put(whichPath);
}

