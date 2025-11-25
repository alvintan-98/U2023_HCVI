/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

// This could be in a copyright resource.
static char* copyright = "Copyright (C) 2001 Credence Systems Corporation.\nAll Rights Reserved.";

#include <stdlib.h>
#include <malloc.h>
#include <string.h>
#include "JNIString.h"
#include "JNIWaveform.h"
#include "JNIDSP.h"

//
// Define static class members.
//

CJNIWaveform::WAVEFORM_FIELD CJNIWaveform::m_WaveformFields[] = {
    {NULL, "asize",     INT_FIELD_DESCRIPTOR},
    {NULL, "type",      INT_FIELD_DESCRIPTOR},
    {NULL, "flags",     INT_FIELD_DESCRIPTOR},
    {NULL, "aptr",      OBJECT_FIELD_DESCRIPTOR},
    {NULL, "name",      STRING_FIELD_DESCRIPTOR},
    {NULL, "xunits",    STRING_FIELD_DESCRIPTOR},
    {NULL, "yunits",    STRING_FIELD_DESCRIPTOR},
    {NULL, "phunits",   STRING_FIELD_DESCRIPTOR},
    {NULL, "xscale",    DOUBLE_FIELD_DESCRIPTOR},
    {NULL, "xoffset",   DOUBLE_FIELD_DESCRIPTOR},
    {NULL, "prev",      WAVEFORM_FIELD_DESCRIPTOR},
    {NULL, "subcnt",    INT_FIELD_DESCRIPTOR},
    {NULL, "markerList",MARKERLIST_FIELD_DESCRIPTOR},
};


/*-----------------------------------------------------------------------------
 * CJNIWaveform::CheckDSPError(ERRORTYPE error)
 *
 * Description:
 *
 *  Check the given DSP error severity type for a warning or a fatal (or worse)
 *  error. If there is error information available by calling get_error_status()
 *  then this method remembers error the information if the severity is WARN and
 *  throws a CJNIException if the severity is FATAL or worse. It does nothing if 
 *  the severity is NOERROR. The warning information is saved for use by 
 *  GetLastError() in the CJNIDSP class.
 */

void
CJNIWaveform::CheckDSPError(ERRORTYPE error)
{
    // Handle any warning or higher level error types.
    if (NOERROR != error)
    {
        // Remember the error status information.
        ERRORTYPE_t*    pDSPErrorStatus = get_error_status();

        if (NULL != pDSPErrorStatus)
        {
            CJNIDSP::m_DSPErrorStatus = *pDSPErrorStatus;

            // Throw an exception if the DSP error is worse than a warning.
            if (WARN < error)
            {
                throw(new CJNIException(m_pJNIEnv, error, CJNIDSP::m_DSPErrorStatus.et_msg_number));
            }
        }
    }
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::CJNIWaveform(JNIEnv* jenv)
 *
 * Parameters:
 *
 * jenv - pointer to the JNI environment block for making calls to JNI
 *        functions.
 *
 * Description:
 *
 * Use the given pointer to the JNI environment to create a JNI waveform that
 * has an associated Java waveform but no associated DSP waveform.
 *
 * Return value:
 *
 * There is no return value for this method.
 */

CJNIWaveform::CJNIWaveform(JNIEnv* jenv) : m_pDSPWaveform(NULL),
    m_javaWaveform(NULL), m_pJNIEnv(jenv), m_pPointsArray(NULL),
    m_nSize(0), m_pMarkerList(NULL), m_pDSPData(NULL), m_pXUnits(NULL),
    m_pYUnits(NULL), m_pPHUnits(NULL)
{
    InitWaveform();
    InitJNIIdentifiers(jenv);
    m_javaWaveform = NewJavaWaveform();
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::CJNIWaveform(JNIEnv* jenv, jobject javaWaveform)
 *
 * Parameters:
 *
 * jenv     - pointer to the JNI environment block for making calls to
 *            JNI functions.
 * javaWaveform - this can be thought of as a reference to a waveform in Java
 *                space that can be manipulated with JNI function calls.
 *
 * Description:
 *
 * Non-default JNI wavefrom constructor that takes a pointer to the JNI
 * environment and a reference to a Java object that is a waveform in the JVM.
 * It calls functions in the JNI environment to obtain information from the java
 * waveform that is used to create a waveform that the DSP utility library can
 * work with.
 *
 * The JNI environment doesn't have the notion of a waveform, so a JNI waveform
 * refers to one that the this native layer uses to bridge the gap between the
 * Java DSP interface class and the C DSP utility library.
 *
 * Return value:
 *
 * There is no return value for this method.
 */

CJNIWaveform::CJNIWaveform(JNIEnv* jenv, jobject javaWaveform) : m_pDSPWaveform(NULL),
    m_javaWaveform(NULL), m_pJNIEnv(jenv), m_pPointsArray(NULL), m_nSize(0),
    m_pMarkerList(NULL), m_pDSPData(NULL), m_pXUnits(NULL), m_pYUnits(NULL),
    m_pPHUnits(NULL)
{
    InitWaveform();
    InitJNIIdentifiers(jenv);

    m_javaWaveform = javaWaveform;
    m_pPointsArray = m_pJNIEnv->GetObjectField(m_javaWaveform, m_WaveformFields[APTR_FIELD].fieldID);

    int nSize = m_pJNIEnv->GetIntField(m_javaWaveform, m_WaveformFields[ASIZE_FIELD].fieldID);
    int nType = m_pJNIEnv->GetIntField(m_javaWaveform, m_WaveformFields[TYPE_FIELD].fieldID);

    CJNIString  JNIStringName(m_pJNIEnv,GetStringData (NAME_FIELD));

    ERRORTYPE   error = create_wf(MIN_WAVEFORM_SIZE, nType, JNIStringName, &m_pDSPWaveform);
    if (error > WARN)
    {
        throw (new CJNIException(jenv, error));
    }

    m_pDSPWaveform->w_xscale = m_pJNIEnv->GetDoubleField(m_javaWaveform,
                                                         m_WaveformFields[XSCALE_FIELD].fieldID);
    m_pDSPWaveform->w_xoffset = m_pJNIEnv->GetDoubleField(m_javaWaveform,
                                                          m_WaveformFields[XOFFSET_FIELD].fieldID);

    // The data array pointer in the DSP is just a placeholder right now. It
    // points to an array MIN_WAVEFORM_SIZE long. This array will never be
    // used. The array pointer will be set to the real data in JVM space
    // just before calling the DSP utility library. It will be restored
    // afterwards, so that free_wf will work correctly when the JNI
    // waveform is destroyed.
    //
    // The waveform size is relevant, because it reflects how many points
    // are in the Java waveform.

    m_nSize = nSize;

    SetWaveformUnits(XUNITS_FIELD);
    SetWaveformUnits(YUNITS_FIELD);
    SetWaveformUnits(PHUNITS_FIELD);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::~CJNIWaveform()
 *
 * Description:
 *
 * The destructor for objects of the JNI waveform class. Anything that needs to
 * be copied from the DSP waveform to the Java waveform is done here. This
 * covers those situations where the DSP utility library makes changes to header
 * information that needs to be reflected in the Java waveform.
 *
 * The JNI waveform object must be destroyed by the code that created it before
 * returning to the Java environment. Typically, that will be done by leaving
 * the scope of the code block that created the waveform in the first place. If
 * the waveform is created by calling new, then it must be deleted before
 * returning control to the JVM.
 *
 * This is also where the DSP version of the waveform is destroyed.
 *
 * No exceptions are thrown from this destructor. It will not copy header from a
 * DSP waveform to its corresponding Java waveform if an exception is pending.
 *
 * Return value:
 *
 * There is no return value for this method.
 */

CJNIWaveform::~CJNIWaveform()
{
    if (NULL == m_javaWaveform || NULL == m_pDSPWaveform)
    {
        return;
    }

    // During exception processing, the waveform's data pointer may not have
    // been released. That's indicated when m_pDSPData is non-NULL. In that
    // case, release the data pointer back to the JVM.
    if (NULL != m_pDSPData)
    {
        ReleaseWaveformData();
    }

    CJNIException*  pe = NULL;

    if (JNI_FALSE == m_pJNIEnv->ExceptionCheck())
    {
        // Copy fields back to the Java waveform before destroying this JNI
        // waveform. JNI calls can only be made if there is no exception
        // pending.
        m_pJNIEnv->SetIntField(m_javaWaveform, m_WaveformFields[TYPE_FIELD].fieldID,
                               m_pDSPWaveform->w_type);

        m_pJNIEnv->SetDoubleField(m_javaWaveform, m_WaveformFields[XSCALE_FIELD].fieldID,
                                  m_pDSPWaveform->w_xscale);
        m_pJNIEnv->SetDoubleField(m_javaWaveform, m_WaveformFields[XOFFSET_FIELD].fieldID,
                                  m_pDSPWaveform->w_xoffset);
        try
        {
            SetStringObjectField(NAME_FIELD, m_pDSPWaveform->w_name);
            SetStringObjectField(XUNITS_FIELD, m_pDSPWaveform->w_xunits);
            SetStringObjectField(YUNITS_FIELD, m_pDSPWaveform->w_yunits);
            SetStringObjectField(PHUNITS_FIELD, m_pDSPWaveform->w_phunits);
        }
        catch(CJNIException* e)
        {
            pe = e;
        }
    }

    //
    // Clean up the DSP waveform memory.
    //
    free_wf(m_pDSPWaveform);
    m_pDSPWaveform = NULL;
    delete m_pXUnits;
    delete m_pYUnits;
    delete m_pPHUnits;

    // Rethrow any exception caught above.
    if (NULL != pe)
    {
        throw(pe);
    }
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::InitJNIIdentifiers(JNIEnv* jenv)
 *
 * Parameters:
 *
 *  jenv - pointer to the JNI environment block for making calls to JNI
 *         functions.
 *
 * Description:
 *
 *  Obtain IDs for the fields in the Java version of a waveform object. It only
 *  has to be done once.
 *
 *  Exceptions can be thrown from the JNI functions that are called, so the
 *  caller should check for any pending exceptions before calling any other JNI
 *  functions.
 *
 * Return value:
 *
 *  true - JNI identifiers have been initialize successfully.
 *
 *  false - JNI identifiers have not been initialized.
 *
 *  On failure a CJNIException is pending.
 */

bool
CJNIWaveform::InitJNIIdentifiers(JNIEnv* jenv)
{
	if (!m_WaveformFields[0].fieldID) { // unpopulated table...
		jclass cls;
        int i = 0;

		// Get Java waveform class reference...
		if (cls = jenv->FindClass(WAVEFORM_CLASS_NAME)) {

			// For each field to access, get an id for referencing it...
			for (i = 0; i < _countof(m_WaveformFields); i++) {

				if (!(m_WaveformFields[i].fieldID = jenv->GetFieldID(
						cls,m_WaveformFields[i].name,m_WaveformFields[i].descriptor
					))
				) { // failed to get field reference - a pending exception is thrown...
					m_WaveformFields[0].fieldID = NULL;	// ensure rescan next time
                    break;
				}
			}
		}

        if (NULL == cls || _countof(m_WaveformFields) != i)
        {
            throw(new CJNIException(jenv, jenv->ExceptionOccurred()));
        }
	}

	return (true);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::NewJavaWaveform(void);
 *
 * Parameters:
 *
 *
 *
 * Description:
 *
 * Create an unitialized Java waveform object. Exceptions may be thrown from
 * JNI environment functions that are called.
 *
 * Return value:
 *
 * Java waveform reference:
 *
 *    non-NULL - valid reference to a Java waveform object.
 *
 *    NULL - creation failed
 *
 * On failure, throw a CJNIException.
 */

jobject
CJNIWaveform::NewJavaWaveform(void)
{
    jclass  cls = NULL;
    jobject jobjWaveform = NULL;
    jmethodID   jmidConstructor = NULL;

    if (!(cls = m_pJNIEnv->FindClass(WAVEFORM_CLASS_NAME)) ||
        !(jmidConstructor = m_pJNIEnv->GetMethodID(cls, CONSTRUCTOR_METHOD, "()V")) ||
        !(jobjWaveform = m_pJNIEnv->NewObject(cls, jmidConstructor)))
    {
        throw(new CJNIException(m_pJNIEnv, m_pJNIEnv->ExceptionOccurred()));
    }

    return jobjWaveform;
}


/*-----------------------------------------------------------------------------
 * CJNIWaveform::SetJavaWaveformData(void)
 *
 * Parameters:
 *
 * There are no parameters to this method.
 *
 * Description:
 *
 *  Copy the points from a DSP waveform to a Java waveform. Both are assumed to
 *  exist, and both are assumed to correspond to the JNI waveform in whose
 *  context this method was called. The array for the Java waveform has to be
 *  created by this method.
 *
 *  The JNI environment can throw an exception, so the caller of this method
 *  needs to check for one before calling any other JNI function.
 *
 */

void
CJNIWaveform::SetJavaWaveformData(void)
{
    if (NULL == m_javaWaveform || NULL == m_pDSPWaveform)
    {
        return;
    }

    __int32 nType = (m_pDSPWaveform->w_type == RLONG) ? CJNIDSP::INT_ARRAY : CJNIDSP::DOUBLE_ARRAY;
    __int32 aSize = m_pDSPWaveform->w_asize;
    jint    jSize = aSize;

    if (CRECT == m_pDSPWaveform->w_type || POLAR == m_pDSPWaveform->w_type)
    {
        aSize <<= 1;
    }

    // Create the Java array for the data points and copy the DSP points to it.
    jarray  jarrPoints = CJNIDSP::CreateJavaArray(m_pJNIEnv, nType, m_pDSPWaveform->w_aptr, aSize);

    // Put a reference to the Java array into the Java waveform, and store its size.
    m_pJNIEnv->SetObjectField(m_javaWaveform, m_WaveformFields[APTR_FIELD].fieldID,
                              static_cast<jobject>(jarrPoints));
    m_pJNIEnv->SetIntField(m_javaWaveform, m_WaveformFields[ASIZE_FIELD].fieldID, jSize);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::NewJavaMarkerList(mk_list* pMarkerList)
 *
 * Parmeters:
 *
 * pMarketList - pointer to the list of markers for a DSP waveform.
 *
 * Description:
 *
 *  This method creates a new marker list in the JVM, a reference to which can
 *  be set in the Java waveform associated with the JNI waveform in whose
 *  context this method is called. The list is initialized with the data in the
 *  given pointer to a DSP marker list. This method does not walk the marker
 *  list to add markers. It merely creates the list.
 *
 * Return value:
 *
 *  Java marker list reference:
 *
 *    non-NULL - value reference to a Java marker list object.
 *
 *    NULL - creation failed.
 *
 *  On failure a CJNIException is pending.
 */
jobject
CJNIWaveform::NewJavaMarkerList(mk_list* pMarkerList)
{
    jobject javaMarkerList = NULL;

    jclass  cls = NULL;
    jmethodID   jmidConstructor = NULL;

    if (!(cls = m_pJNIEnv->FindClass(MARKER_LIST_CLASS_NAME)) ||
        !(jmidConstructor = m_pJNIEnv->GetMethodID(cls, CONSTRUCTOR_METHOD, "()V")))
    {
        throw(new CJNIException(m_pJNIEnv, m_pJNIEnv->ExceptionOccurred()));
    }

    if (!(javaMarkerList = m_pJNIEnv->NewObject(cls, jmidConstructor)))
    {
        throw(new CJNIException(m_pJNIEnv, m_pJNIEnv->ExceptionOccurred()));
    }

    m_pJNIEnv->DeleteLocalRef(cls);

    return javaMarkerList;
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::SetJavaMarkerList(jobject javaMarkerList)
 *
 * Parameters:
 *
 * javaMarkerList - reference to a Java marker list collection.
 *
 * Description:
 *
 * Set the marker list in the Java waveform associated with the JNI waveform in
 * whose context this method is called. The list is set to the given marker list
 * reference.
 *
 * Return value:
 *
 *    true - the Java marker list was successfully set in the Java waveform
 *           object.
 *
 *    false - the Java marker list was not set.
 */

void
CJNIWaveform::SetJavaMarkerList(jobject javaMarkerList)
{
    m_pJNIEnv->SetObjectField(m_javaWaveform, m_WaveformFields[MARKERLIST_FIELD].fieldID,
                              javaMarkerList);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::NewJavaMarker(void)
 *
 * Parameters:
 *
 *  pMarkerNode - pointer to a DSP marker.
 *
 * Description:
 *
 *  This method creates a new marker object in the JVM, a reference to which
 *  can be added to a Java marker list collection. The marker is created
 *  uninitialized. Data can be added to it later.
 *
 * Return value:
 *
 *  Java marker object reference:
 *
 *      non-NULL - value reference to a Java marker object.
 *      NULL - creation of the Java marker object failed.
 *
 *  Throws a CJNIException on failure.
 */

jobject
CJNIWaveform::NewJavaMarker(mk_list* pMarkerList, mk_node* pMarkerNode)
{
    jobject javaMarker = NULL;

    jclass  cls = NULL;
    jmethodID   jmidConstructor = NULL;

    if (!(cls = m_pJNIEnv->FindClass(MARKER_CLASS_NAME)) ||
        !(jmidConstructor = m_pJNIEnv->GetMethodID(cls, CONSTRUCTOR_METHOD,
                                   "(DDLjava/lang/String;Ljava/lang/String;[Lcom/credence/dsp/MarkerData;)V")))
    {
        throw(new CJNIException(m_pJNIEnv, m_pJNIEnv->ExceptionOccurred()));
    }

    jstring jstrLabel = NULL;
    if (!(jstrLabel = m_pJNIEnv->NewStringUTF(pMarkerNode->label)))
    {
        throw(new CJNIException(m_pJNIEnv, m_pJNIEnv->ExceptionOccurred()));
    }

    ERRORTYPE error = Mk_setCurr(pMarkerList, pMarkerNode);
    CheckDSPError(error);

    char*   szType;
    error = Mk_viewType(pMarkerList, &szType);
    CheckDSPError(error);

    jstring jstrType = NULL;

    if (!(jstrType = m_pJNIEnv->NewStringUTF(szType)) ||
        !(javaMarker = m_pJNIEnv->NewObject(cls, jmidConstructor,
                                            pMarkerNode->xCoord, pMarkerNode->yCoord,
                                            jstrLabel, jstrType, NULL)))
    {
        throw(new CJNIException(m_pJNIEnv, m_pJNIEnv->ExceptionOccurred()));
    }

    m_pJNIEnv->DeleteLocalRef(cls);

    return javaMarker;
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::NewJavaMarkerData(mk_data_node* pDataNode)
 *
 * Parameters:
 *
 * pDataNode - pointer to a node of DSP marker data.
 *
 * Description:
 *
 *  This method creates a new marker data object in the JVM, a reference to
 *  which can be added to a Java marker object. The marker data is initialized
 *  with the information pointed to by pDataNode.
 *
 * Return value:
 *
 *  Reference to a Java marker data object:
 *
 *      non-NULL - value reference to a Java marker data object.
 *      NULL - creation failed.
 *
 *  On failure a CJNIException is pending.
 */

typedef union JAVA_MARKER_DATA
{
    int     jmk_int;
    double  jmk_double;
    jstring jmk_string;
} JAVA_MARKER_DATA, *PJAVA_MARKER_DATA;

jobject
CJNIWaveform::NewJavaMarkerData(mk_data_node* pDataNode)
{
    jobject javaMarkerData = NULL;
    JAVA_MARKER_DATA    jmd;

    const char* szSignature = NULL;

    switch (pDataNode->type)
    {
    case MK_TEXT_DATA:
        szSignature = "(Ljava/lang/String;Ljava/lang/String;)V";
        jmd.jmk_string = m_pJNIEnv->NewStringUTF(pDataNode->data.mk_text);
        if (NULL == jmd.jmk_string)
        {
            throw(new CJNIException(m_pJNIEnv, m_pJNIEnv->ExceptionOccurred()));
        }
        break;
    case MK_INT_DATA:
        szSignature = "(Ljava/lang/String;I)V";
        jmd.jmk_int = pDataNode->data.mk_int;
        break;
    case MK_DBL_DATA:
        szSignature = "(Ljava/lang/String;D)V";
        jmd.jmk_double = pDataNode->data.mk_dbl;
        break;
    default:
        break;
    }

    jclass  cls = NULL;
    jstring jstrLabel = NULL;
    jmethodID   jmidConstructor = NULL;

    if (!(cls = m_pJNIEnv->FindClass(MARKER_DATA_CLASS_NAME)) ||
        !(jmidConstructor = m_pJNIEnv->GetMethodID(cls, CONSTRUCTOR_METHOD, szSignature)) ||
        !(jstrLabel = m_pJNIEnv->NewStringUTF(pDataNode->label)))
    {
        throw(new CJNIException(m_pJNIEnv, m_pJNIEnv->ExceptionOccurred()));
    }

    switch (pDataNode->type)
    {
    case MK_TEXT_DATA:
        if (!(javaMarkerData = m_pJNIEnv->NewObject(cls, jmidConstructor, jstrLabel, jmd.jmk_string))) {
            throw(new CJNIException(m_pJNIEnv, m_pJNIEnv->ExceptionOccurred()));
        }
        break;
    case MK_INT_DATA:
        if (!(javaMarkerData = m_pJNIEnv->NewObject(cls, jmidConstructor, jstrLabel, jmd.jmk_int))) {
            throw(new CJNIException(m_pJNIEnv, m_pJNIEnv->ExceptionOccurred()));
        }
        break;
    case MK_DBL_DATA:
        if (!(javaMarkerData = m_pJNIEnv->NewObject(cls, jmidConstructor, jstrLabel, jmd.jmk_double))) {
            throw(new CJNIException(m_pJNIEnv, m_pJNIEnv->ExceptionOccurred()));
        }
        break;
    }

    m_pJNIEnv->DeleteLocalRef(cls);

    return javaMarkerData;
}


/*-----------------------------------------------------------------------------
 * CJNIWaveform::AddJavaMarker(jobject javaMarkerList, jobject javaMarker)
 *
 * Parameters:
 *
 *  javaMarkerList - JNI reference to a Java marker list.
 *  javaMarker - JNI reference to a Java marker to add to javaMarkerList.
 *
 * Description:
 *
 *  This method adds the given Java marker to the given Java marker list, using
 *  JNI procedures.
 *
 * Return value:
 *
 *  On failure a CJNIException is pending.
 */

void
CJNIWaveform::AddJavaMarker(jobject javaMarkerList, jobject javaMarker)
{
    jclass  cls = NULL;
    jmethodID   jmidAdd = NULL;

    if (!(cls = m_pJNIEnv->FindClass(MARKER_LIST_CLASS_NAME)) ||
        !(jmidAdd = m_pJNIEnv->GetMethodID(cls, "add", "(Lcom/credence/dsp/Marker;)Z")))
    {
        throw(new CJNIException(m_pJNIEnv, m_pJNIEnv->ExceptionOccurred()));
    }

    m_pJNIEnv->CallBooleanMethod(javaMarkerList, jmidAdd, javaMarker);
    if (jthrowable je = m_pJNIEnv->ExceptionOccurred())
    {
        throw(new CJNIException(m_pJNIEnv, je));
    }

    m_pJNIEnv->DeleteLocalRef(cls);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::AddJavaMarkerData(jobject javaMarker, jobject javaMarkerData)
 *
 * Parameters:
 *
 * javaMarker - a reference to a Java marker object.
 *
 * javaMarkerData - a reference to a Java marker data object that is to be
 *                  added to javaMarker.
 *
 * Description:
 *
 * This method adds the given Java marker data object to the given Java marker,
 * using JNI procedures.
 *
 * Return value:
 *
 *  true - Java marker data successfully added to Java marker object
 *  false - operation failed.
 *
 *  On failure a CJNIException is pending.
 */
void
CJNIWaveform::AddJavaMarkerData(jobject javaMarker, jobject javaMarkerData)
{

    jclass  cls = NULL;
    jmethodID   jmidAddData = NULL;

    if (!(cls = m_pJNIEnv->FindClass(MARKER_CLASS_NAME)) ||
        !(jmidAddData = m_pJNIEnv->GetMethodID(cls, "addData", "(Lcom/credence/dsp/MarkerData;)V")))
    {
        throw(new CJNIException(m_pJNIEnv, m_pJNIEnv->ExceptionOccurred()));
    }

    m_pJNIEnv->CallVoidMethod(javaMarker, jmidAddData, javaMarkerData);

    if (jthrowable je = m_pJNIEnv->ExceptionOccurred())
    {
        throw(new CJNIException(m_pJNIEnv, je));
    }

    m_pJNIEnv->DeleteLocalRef(cls);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::SetJavaMarkerData(mk_list* pMarkerList)
 *
 * Parameters:
 *
 * pMarkerList - pointer to the list of markers for a DSP waveform.
 *
 * Description:
 *
 *  This method creates the necessary Java Marker classes and stores the data
 *  in the given marker list into them. Then it stores a reference to the list
 *  in the Java waveform associated with the JNI waveform in whose context this
 *  method is called.
 *
 *  The given marker list comes from the DSP utility library, typically when a
 *  waveform data file is read into memory. Certain types of files can contain
 *  marker data. That is the data that this method copies.
 *
 * Return value:
 *
 *  true - reference to a Java marker data successfully stored in Java waveform.
 *  false - operation failed.
 *
 *  On failure a CJNIException is pending.
 */
void
CJNIWaveform::SetJavaMarkerData(mk_list* pMarkerList)
{
    if (NULL == pMarkerList)
    {
        return;
    }

    // Create the marker list in Java.
    jobject javaMarkerList = NewJavaMarkerList(pMarkerList);

    mk_node*        pMarkerNode;
    for (pMarkerNode = pMarkerList->root; NULL != pMarkerNode;
         pMarkerNode = pMarkerNode->next)
    {
        // Create a marker in Java and add it to the marker list.
        jobject javaMarker = NewJavaMarker(pMarkerList, pMarkerNode);
        AddJavaMarker(javaMarkerList, javaMarker);

        mk_data_node*   pDataNode;
        for (pDataNode = pMarkerNode->data; NULL != pDataNode;
             pDataNode = pDataNode->next)
        {
            // Create a marker node in Java and add it to the marker.
            jobject javaMarkerData = NewJavaMarkerData(pDataNode);
            AddJavaMarkerData(javaMarker, javaMarkerData);
        }
    }

    // Done with the DSP's marker list, so delete it.
    ERRORTYPE   error = Mk_deleteList(pMarkerList);
    CheckDSPError(error);

    SetJavaMarkerList(javaMarkerList);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::SetWaveformData()
 *
 * Description:
 *
 *  This method points the data array field in the DSP version of the waveform at
 *  the data in the Java version of the waveform. This method should not be
 *  called until just before the DSP utility library is called, because it causes
 *  the JNI environment to enter a critical section, where no other JNI function
 *  calls (except those dealing with checking and clearing exceptions) are
 *  allowed. The particular JNI function used to obtain a pointer to the
 *  waveform's point data reduces the likelihood that the array has to be copied
 *  into a temporary memory location for the this native layer to access. That's
 *  why it marks the start of a critical section.
 *
 *  The ReleaseWaveformData method must be called to release the pointer to the
 *  Java point array and to restore the DSP version of the waveform to its
 *  original state.
 *
 * Return value:
 *
 *  true - DSP waveform points to data array in Java waveform.
 *  false - operation failed.
 *
 * On failure a CJNIException is thrown.
 */

void
CJNIWaveform::SetWaveformData(void)
{
    // Remember the DSP waveform's original data pointer.
    m_pDSPData = m_pDSPWaveform->w_aptr;

    // Point the waveform at the point data in JVM space.
    m_pDSPWaveform->w_aptr =
        m_pJNIEnv->GetPrimitiveArrayCritical(static_cast<jarray>(m_pPointsArray), NULL);

    if (NULL != m_pDSPWaveform->w_aptr)
    {
        // Set the DSP waveform's size to reflect the size in JVM space.
        int nSize = m_pDSPWaveform->w_asize;
        m_pDSPWaveform->w_asize = m_nSize;
        m_nSize = nSize;
    }
    else
    {
        throw(new CJNIException(m_pJNIEnv, m_pJNIEnv->ExceptionOccurred()));
    }
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::ReleaseWaveformData(void)
 *
 * Description:
 *
 * This method releases the memory in the JVM that contains the point data for
 * the waveform in whose context this method is called. It also restores the DSP
 * version of the waveform to its original state so that free_wf() can be called
 * on it when the JNI waveform is destroyed.
 *
 * Return value:
 *
 * There is no return value from this method.
 */

void
CJNIWaveform::ReleaseWaveformData(void)
{
    // Don't do anything of the data's already been released (could happen in
    // exception processing).
    if (NULL == m_pDSPData)
    {
        return;
    }

    // "Normal" JNI functions can't be called with an exception pending. In
    // that case, the exception must be cleared, the waveform data array
    // released, and then the exception rethrown.
    jthrowable jexc;
    if (jexc = m_pJNIEnv->ExceptionOccurred())
    {
        m_pJNIEnv->ExceptionClear();
    }
    m_pJNIEnv->ReleasePrimitiveArrayCritical(static_cast<jarray>(m_pPointsArray),
                                             m_pDSPWaveform->w_aptr, 0);
    if (NULL != jexc)
    {
        m_pJNIEnv->Throw(jexc);
    }

    // Restore the waveform's original size.
    int nSize = m_pDSPWaveform->w_asize;
    m_pDSPWaveform->w_asize = m_nSize;
    m_nSize = nSize;

    // Point the waveform at its original data array, so free_wf will work.
    m_pDSPWaveform->w_aptr = m_pDSPData;
    m_pDSPData = NULL;
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::GetStringData(WAVEFORM_FIELDS field)
 *
 * Parameters
 *
 * field - an indicator specifying which Java waveform field to get string data
 *         from.
 *
 * Description:
 *
 *  Return the jstring object reference for the indicated Java waveform field
 *  name.
 */

jstring
CJNIWaveform::GetStringData(WAVEFORM_FIELDS field)
{
    return static_cast<jstring>(m_pJNIEnv->GetObjectField(m_javaWaveform,
                                                          m_WaveformFields[field].fieldID));
}

jobjectArray
CJNIWaveform::NewJavaWaveformArray(JNIEnv* jenv, CJNIWaveform** ppJNIWaveforms, __int32 nCount)
{
    bool    success = false;        // Assume there'll be an error.
    jclass  jcls = NULL;
    jobjectArray    joaWaveforms = NULL;

    if (!(jcls = jenv->FindClass(WAVEFORM_CLASS_NAME)) ||
        !(joaWaveforms = jenv->NewObjectArray(nCount, jcls, NULL)))
    {
        throw(new CJNIException(jenv, jenv->ExceptionOccurred()));
    }

    jenv->DeleteLocalRef(jcls);

    for (int i = 0; i < nCount; i++)
    {
        jenv->SetObjectArrayElement(joaWaveforms, i,
                                    static_cast<jobject>(*ppJNIWaveforms[i]));
        if (jthrowable je = jenv->ExceptionOccurred())
        {
            throw(new CJNIException(jenv, je));
        }
    }

    return joaWaveforms;
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::SetWaveformUnits(WAVEFORM_FIELDS field)
 *
 * Parameters:
 *
 * field - an indicator specifying which units field to copy.
 *
 * Description:
 *
 * This method copies the string data for the given units field from the header
 * of the Java waveform to the header of the DSP version of the waweform. It
 * calls the DSP utility library to set the field in the DSP version of the
 * waveform. Therefore, the DSP utility library owns the resulting pointer and
 * must be the one that frees it when the waveform is no longer needed.
 *
 * Return value:
 *
 *    true - specified units have been set in the DSP waveform.
 *
 *    false - operation failed.
 *
 * On failure a DSP exception is pending.
 */

void
CJNIWaveform::SetWaveformUnits(WAVEFORM_FIELDS field)
{
    CJNIString* pJNIStringUnits = new CJNIString(m_pJNIEnv, GetStringData(field));

    ERRORTYPE   error = NOERROR;

    // Copy string data from the Java waveform to the DSP waveform. Use the
    // DSP utility library to do the actual copying, so that it owns the
    // memory pointers when it comes to freeing up the DSP waveform.
    switch (field)
    {
    case XUNITS_FIELD:
        m_pXUnits = pJNIStringUnits;
        error = wf_xunits(*m_pXUnits, m_pDSPWaveform);
        break;
    case YUNITS_FIELD:
        m_pYUnits = pJNIStringUnits;
        error = wf_yunits(*m_pYUnits, m_pDSPWaveform);
        break;
    case PHUNITS_FIELD:
        m_pPHUnits = pJNIStringUnits;
        error = wf_phunits(*m_pPHUnits, m_pDSPWaveform);
        break;
    default:
        break;
    }

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::SetStringObjectField(WAVEFORM_FIELDS field, char* szStr)
 *
 * Parameters:
 *
 *  field - indicates which string field in the Java waveform to
 *          copy the given string data to.
 *
 *  szStr - a pointer to string data.
 *
 * Description:
 *
 *  This method copies the given string data to the indicated field of the Java
 *  waveform associated with the JNI waveform in whose context this method is
 *  called.
 *
 *  If the string passed in contains more trailing spaces than the original
 *  string, then the excess trailing spaces will be removed.  This is to 
 *  prevent the DSP library from adding a trailing space, as it is known to
 *  do.  The addition of extra trailing spaces can cause problems for the
 *  Java layer.
 *
 * Return value:
 *
 *  true - given string has been copied to the Java waveform.
 *  false - operation failed.
 *
 *  Throws a CJNIException if a Java exception is detected during execution.
 */

void
CJNIWaveform::SetStringObjectField(WAVEFORM_FIELDS field, char* szStr)
{
    if (NULL == szStr)
    {
        return;         // Leave string field as is.
    }

    // The original unit string from the Java waveform.
    char*   pszJavaUnit = NULL;

    switch (field)
    {
    case XUNITS_FIELD:
        if (NULL != m_pXUnits)
        {
            pszJavaUnit = *m_pXUnits;
        }
        break;
    case YUNITS_FIELD:
        if (NULL != m_pYUnits)
        {
            pszJavaUnit = *m_pYUnits;
        }
        break;
    case PHUNITS_FIELD:
        if (NULL != m_pPHUnits)
        {
            pszJavaUnit = *m_pPHUnits;
        }
        break;
    default:
        break;
    }

    if (NULL != pszJavaUnit)
    {
        // We don't want the dsp layer to add any trailing spaces to
        // the new label, so we are going to remove any trailing spaces
        // above and beyond the number of trailing spaces that the 
        // original label had.  Normally, this means that any trailing
        // spaces are removed.  However, if the user chose to add a 
        // number of trailing spaces to the waveform before invoking
        // this method, we want to preserve those.

        int iString;
        char c;

        // Find the number of trailing spaces in the original label.
        size_t lenOriginal = strlen( pszJavaUnit );
        iString = lenOriginal;
        c = '\0';
        do
        {
            c = pszJavaUnit[ --iString ];
        }
        while( (c == ' ') && (iString > 0) );
        int trailingSpacesOriginal = lenOriginal - iString - 1;

        // Find the number of trailing spaces in the new label.
        size_t lenNew = strlen( szStr );
        iString = lenNew;
        c = '\0';
        do
        {
            c = szStr[ --iString ];
        }
        while( (c == ' ') && (iString > 0) );
        int trailingSpacesNew = lenNew - iString - 1;

        // Remove any additional trailing spaces.
        if( trailingSpacesOriginal < trailingSpacesNew )
        {
            szStr[ lenNew - (trailingSpacesNew - trailingSpacesOriginal) ] = '\0';
        }
    }

    jstring str = m_pJNIEnv->NewStringUTF(szStr);
    if (NULL == str)
    {
        throw(new CJNIException(m_pJNIEnv, m_pJNIEnv->ExceptionOccurred()));
    }

    m_pJNIEnv->SetObjectField(m_javaWaveform, m_WaveformFields[field].fieldID,
                              static_cast<jobject>(str));
}

void
CJNIWaveform::ReleaseNativeMemory(void)
{
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::GetJavaWaveformObject(void) -- decprecated
 *
 * Description:
 *
 *  This method returns the reference to the Java waveform associated with the
 *  CJNIWaveform in whose context it is called. (NOTE: This method has been
 *  deprecated in favor of the jobect() conversion operator.)
 */

jobject
CJNIWaveform::GetJavaWaveformObject(void)
{
    return m_javaWaveform;
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::GetDSPWaveformPtr(void)
 *
 * Description:
 *
 *  This method returns a pointer to the DSP waveform associated with this
 *  CJNIWaveform object.
 */

WavePtr_t
CJNIWaveform::GetDSPWaveformPtr(void)
{
    return m_pDSPWaveform;
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::SetDSPWaveformPtr(WavePtr_t pWaveform)
 *
 * Parameters:
 *
 *  pWaveform - pointer to a DSP waveform
 *
 * Description:
 *
 *  This method sets the DSP waveform associated with this CJNIWaveform object.
 */

void
CJNIWaveform::SetDSPWaveformPtr(WavePtr_t pWaveform)
{
    m_pDSPWaveform = pWaveform;
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::CreateMarkerList(void)
 *
 * Parameters:
 *
 * There are no parameters to this method.
 *
 * Description:
 *
 * This method obtains a reference to the marker list of the Java waveform
 * associated with the context JNI waveform. It then iterates the list which
 * builds the DSP marker list. After the Java marker list is iterated, the
 * marker list member variable of the context JNI waveform is set to point
 * to the resulting DSP marker list.
 *
 * Return value:
 *
 *  Pointer to a marker list in DSP format:
 *
 *      non-NULL - valid pointer to a marker list.
 *      NULL - there is no marker list associated with the Java waveform.
 *
 */

mk_list*
CJNIWaveform::CreateMarkerList(void)
{
    if (NULL != m_pMarkerList)
    {
        return m_pMarkerList;
    }

    jobject jobjMarkerList = GetJavaMarkerList();
    IterateJavaMarkerList(jobjMarkerList);

    return m_pMarkerList;
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::SetMarkerList(mk_list* pMarkerList)
 *
 * Parameters:
 *
 *  pMarkerList - pointer to a marker list in DSP utility library format
 *
 * Description:
 *
 *  Set this waveform's marker list pointer to the pointer passed in.
 *
 * Return value:
 *
 *  There are no return values from this method.
 */

void
CJNIWaveform::SetMarkerList(mk_list* pMarkerList)
{
    if (NULL != pMarkerList)
    {
        m_pMarkerList = pMarkerList;
    }
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::GetMarkerList(void)
 *
 * Parameters:
 *
 * There are no parameters to this method.
 *
 * Description:
 *
 * Return a pointer to this JNI waveform's marker list that is in a format for
 * the DSP utility library to use.
 *
 * Return value:
 *
 *  Pointer to a marker list in DSP format:
 *
 *      non-NULL - valid pointer to a marker list.
 *
 *      NULL - the marker list has not yet been set.
 */

mk_list*
CJNIWaveform::GetMarkerList(void)
{
    return m_pMarkerList;
}


/*-----------------------------------------------------------------------------
 * CJNIWaveform::ReleaseMarkerList(void)
 *
 * Parameters:
 *
 * There are no parameters to this method.
 *
 * Description:
 *
 * Call the DSP utility library to release the memory allocated to the marker
 * list associated with this JNI waveform.
 *
 * Return value:
 *
 *  There is no return value from this method.
 */

void
CJNIWaveform::ReleaseMarkerList(void)
{
    if (NULL != m_pMarkerList)
    {
        Mk_deleteList(m_pMarkerList);
        m_pMarkerList = NULL;
    }
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::GetJavaMarkerList(void)
 *
 * Parameters:
 *
 * There are no parameters to this method.
 *
 * Description:
 *
 * Query the Java waveform associated with the context waveform for a reference
 * to its marker list.
 *
 * Return value:
 *
 *  Reference to the Java waveform's marker list:
 *
 *      non-NULL - marker list reference
 *      NULL - there is no marker list associated with the waveform.
 *
 *  Throws a CJNIException if a Java exception is detected during execution.
 */

jobject
CJNIWaveform::GetJavaMarkerList(void)
{
    jobject jobjMarkerList = NULL;
    jclass  cls = NULL;
    jmethodID   jmidGetMarkerList = NULL;

    if (!(cls = m_pJNIEnv->FindClass(WAVEFORM_CLASS_NAME)) ||
        !(jmidGetMarkerList = m_pJNIEnv->GetMethodID(cls, "getMarkerList",
                                                     "()Lcom/credence/dsp/MarkerList;")))
    {
        throw(new CJNIException(m_pJNIEnv, m_pJNIEnv->ExceptionOccurred()));
    }

    jobjMarkerList = m_pJNIEnv->CallObjectMethod(m_javaWaveform, jmidGetMarkerList);
    m_pJNIEnv->DeleteLocalRef(cls);

    return jobjMarkerList;
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::IterateJavaMarkerList(jobject jobjMarkerList)
 *
 * Parameters:
 *
 *  jobjMarkerList - reference to a Java waveform's marker list object.
 *
 * Description:
 *
 *  This method calls back into Java to iterate the marker list in Java. The
 *  JNI layer uses the DSP utility library to build a marker list that can be
 *  passed along to other functions in the DSP utility library. A pointer to
 *  the context JNI waveform is passed around so that when Java returns control
 *  here, the marker list member variable is set to point to the created DSP
 *  marker list.
 *
 * Return value:
 *
 *  There are no return values from this method. The marker list member
 *  variable of the context JNI waveform is set upon completion of this method.
 *  Throws a CJNIException if a Java exception is detected during execution.
 */

void
CJNIWaveform::IterateJavaMarkerList(jobject jobjMarkerList)
{
    if (NULL == jobjMarkerList)
        return;

	jobject   markersIterator = getMarkersIterator(jobjMarkerList);
	jclass    iteratorClass   = m_pJNIEnv->GetObjectClass(markersIterator);
	jclass    markerClass     = m_pJNIEnv->FindClass("com/credence/dsp/Marker");
	jmethodID hasNext_id      = m_pJNIEnv->GetMethodID(iteratorClass, "hasNext", "()Z");
	jmethodID next_id         = m_pJNIEnv->GetMethodID(iteratorClass, "next", "()Lcom/credence/dsp/Marker;");
	jmethodID getLabel_id     = m_pJNIEnv->GetMethodID(markerClass, "getLabel", "()Ljava/lang/String;");
	jmethodID getType_id      = m_pJNIEnv->GetMethodID(markerClass, "getType", "()Ljava/lang/String;");
	jmethodID getX_id         = m_pJNIEnv->GetMethodID(markerClass, "getX", "()D");
	jmethodID getY_id         = m_pJNIEnv->GetMethodID(markerClass, "getY", "()D");
	jobject   marker          = NULL;
	jobject   object          = NULL;
	jobject   dataIterator    = NULL;
	jstring   label           = NULL;
	jstring   type            = NULL;
	jdouble   x_coord         = 0.0;
	jdouble   y_coord         = 0.0;
    mk_list*  markerList      = NULL;
    ERRORTYPE error           = Mk_createMarkerList(&markerList);

    CheckDSPError(error);

	while (m_pJNIEnv->CallBooleanMethod(markersIterator, hasNext_id)) {
		// get the next marker
		marker = m_pJNIEnv->CallObjectMethod(markersIterator, next_id);

		// get the label
		object = m_pJNIEnv->CallObjectMethod(marker, getLabel_id);
		label  = (jstring) object;
		const char * labelString = m_pJNIEnv->GetStringUTFChars(label, NULL);

		// get the type
		object = m_pJNIEnv->CallObjectMethod(marker, getType_id);
		type  = (jstring) object;
		const char * typeString = m_pJNIEnv->GetStringUTFChars(type, NULL);

		// get the coords
		x_coord = m_pJNIEnv->CallDoubleMethod(marker, getX_id);
		y_coord = m_pJNIEnv->CallDoubleMethod(marker, getY_id);

		// add marker to list
		error = Mk_addMarker (markerList, x_coord, y_coord, (char*)typeString, (char*)labelString);

		// There seems to be a bug in Mk_addMarker wherein it sets a warning
		// when adding the first element, but does not set any error info
		// this causes an assertion failure.  Check for warning avoids this.
		if (error > WARN)
			CheckDSPError(error);

		// add data
		addMarkerData (markerList, marker);

		// release strings
		m_pJNIEnv->ReleaseStringUTFChars(label, labelString);
		m_pJNIEnv->ReleaseStringUTFChars(type, typeString);
	}

	SetMarkerList(markerList);
}


/*-----------------------------------------------------------------------------
 * CJNIWaveform::addMarkerData(
 *	mk_list    * markerList,
 *	jobject      marker
 *
 * Parameters:
 *
 *  markerList - pointe to a dsp marker list to which data will be added
 *  marker     - reference to a Java marker from which data will come.
 *
 * Description:
 *
 *  This method calls back into Java to iterate the marker data in Java. The
 *  JNI layer uses the DSP utility library to add marker data to the specified 
 *  marker list. 
 *
 * Return value:
 *
 *  There are no return values from this method. 
 *  Throws a CJNIException if a Java exception is detected during execution.
*/
void CJNIWaveform::addMarkerData(
	mk_list    * markerList,
	jobject      marker)
{
	jclass    markerClass     = m_pJNIEnv->GetObjectClass(marker);
	jclass    iteratorClass   = m_pJNIEnv->FindClass("com/credence/dsp/Marker$DataIterator");
	jclass    dataClass       = m_pJNIEnv->FindClass("com/credence/dsp/MarkerData");
	jmethodID dataIterator_id = m_pJNIEnv->GetMethodID(markerClass, "dataIterator", "()Lcom/credence/dsp/Marker$DataIterator;");
	jmethodID hasNext_id      = m_pJNIEnv->GetMethodID(iteratorClass, "hasNext", "()Z");
	jmethodID next_id         = m_pJNIEnv->GetMethodID(iteratorClass, "next", "()Lcom/credence/dsp/MarkerData;");
	jmethodID getType_id      = m_pJNIEnv->GetMethodID(dataClass, "getType", "()I");
	jmethodID getLabel_id     = m_pJNIEnv->GetMethodID(dataClass, "getLabel", "()Ljava/lang/String;");
	jmethodID getIntData_id   = m_pJNIEnv->GetMethodID(dataClass, "getIntegerData", "()I");
	jmethodID getDblData_id   = m_pJNIEnv->GetMethodID(dataClass, "getDoubleData", "()D");
	jmethodID getTextData_id  = m_pJNIEnv->GetMethodID(dataClass, "getTextData", "()Ljava/lang/String;");
	jobject   dataIterator    = m_pJNIEnv->CallObjectMethod(marker, dataIterator_id);
	jobject   object          = NULL;
	jobject   data            = NULL;
	jstring   label           = NULL;
	jstring   textData        = NULL;
	jdouble   doubleData      = NULL;
	jint      intData         = NULL;
	jint      type            = NULL;
	ERRORTYPE error           = NOERROR;

	while (m_pJNIEnv->CallBooleanMethod(dataIterator, hasNext_id)) {
		data = m_pJNIEnv->CallObjectMethod(dataIterator, next_id);

		object = m_pJNIEnv->CallObjectMethod(data, getLabel_id);
		label  = (jstring) object;
		const char * labelString = m_pJNIEnv->GetStringUTFChars(label, NULL);
		
		type = m_pJNIEnv->CallIntMethod(data, getType_id);

		switch (type) {
			case MK_TEXT_DATA: 
				{
					object   = m_pJNIEnv->CallObjectMethod(data, getTextData_id);
					textData = (jstring) object;
					const char * dataString = m_pJNIEnv->GetStringUTFChars(textData, NULL);
					error    = Mk_addTextData(markerList, (char*)labelString, (char*)dataString);
					m_pJNIEnv->ReleaseStringUTFChars(textData, dataString);
				}
				break;
			case MK_INT_DATA:
				intData = m_pJNIEnv->CallIntMethod(data, getIntData_id);
				error = Mk_addIntData(markerList, (char*)labelString, intData);
				break;
			case MK_DBL_DATA:
				doubleData = m_pJNIEnv->CallDoubleMethod(data, getDblData_id);
				error = Mk_addDblData(markerList, (char*)labelString, doubleData);
				break;
			default:
				break;
		}

		m_pJNIEnv->ReleaseStringUTFChars(label, labelString);
		CheckDSPError(error);
	}
}


jobject CJNIWaveform::getMarkersIterator (jobject markerList)
{
    jclass    markersClass = m_pJNIEnv->GetObjectClass(markerList);
    jmethodID iterator_id  = NULL;
	jobject   iterator     = NULL;


	if (markersClass != NULL) {
		iterator_id = m_pJNIEnv->GetMethodID(markersClass, 
				"markerIterator", "()Lcom/credence/dsp/MarkerList$MarkerIterator;");

		if (iterator_id != NULL) {
			iterator = m_pJNIEnv->CallObjectMethod(markerList,iterator_id);
			m_pJNIEnv->DeleteLocalRef(markersClass);
			return iterator;
		}
	}

	throw(new CJNIException(m_pJNIEnv, m_pJNIEnv->ExceptionOccurred()));
	return NULL;
}

