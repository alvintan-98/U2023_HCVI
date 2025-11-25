/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "JNICubic.h"

/*-----------------------------------------------------------------------------
 * CJNICubic::CJNICubic()
 *
 * Description
 *
 *  This is the default constructor for the CJNICubic class.
 */

CJNICubic::CJNICubic()
{
	m_quadCount = 0;
}

/*-----------------------------------------------------------------------------
 * CJNICubic::CJNICubic(JNIEnv* jenv)
 *
 * Description:
 *
 *  This constructor is used to build an object initialized only with a pointer
 *  to the JNI environment block.
 */

CJNICubic::CJNICubic(JNIEnv* jenv) : m_pCubic(NULL), m_pJNIEnv(jenv), m_jmidSet(NULL),
    m_javaCubic(NULL)
{
    InitCubicObject(0);
}

/*-----------------------------------------------------------------------------
 * CJNICubic::CJNICubic(JNIEnv* jenv, CUBIC* pCubic)
 *
 * Descrption:
 *
 *  This constructor is used to build an object initialized with a pointer to
 *  the JNI environment block and a pointer to a DSP CUBIC structure.
 */

CJNICubic::CJNICubic(JNIEnv* jenv, CUBIC* pCubic, int quadCount) : m_pCubic(pCubic), m_pJNIEnv(jenv),
    m_jmidSet(NULL), m_javaCubic(NULL)
{
    InitCubicObject(quadCount);
}

/*-----------------------------------------------------------------------------
 * CJNICubic::~CJNICubic(void)
 *
 * Description:
 *
 *  This is the destructor for a CJNICubic object. If it contains a pointer to
 *  a DSP CUBIC structure, then it calls the DSP library to free the memory
 *  holding the structure.
 */

CJNICubic::~CJNICubic(void)
{
    if (m_pCubic)
    {
        fr_poly(m_pCubic);
    }
}

/*-----------------------------------------------------------------------------
 * CJNICubic::InitCubicObject(void)
 *
 * Description:
 *  Initialize a Java object that can hold information in one CUBIC structure
 *  defined in the DSP library. It also obtains a method ID for the Java
 *  object's "set" method. When the jobject conversion operator is used on this
 *  object, then the "set" method is called and the Java object is populated
 *  with the information from the DSP structure.
 */

void
CJNICubic::InitCubicObject(int quadCount)
{
	m_quadCount = quadCount;
    m_jclsCubic = m_pJNIEnv->FindClass(CUBIC_CLASS_NAME);

    if (NULL != m_jclsCubic)
    {
        jmethodID jmidConstructor = m_pJNIEnv->GetMethodID(m_jclsCubic, CONSTRUCTOR_METHOD, "(I)V");
        if (NULL != jmidConstructor)
        {
            m_javaCubic = m_pJNIEnv->NewObject(m_jclsCubic, jmidConstructor, quadCount);

            if (NULL != m_javaCubic)
            {
                m_jmidSet = m_pJNIEnv->GetMethodID(m_jclsCubic, CUBIC_SET_METHOD, "(IDDDD)V");
            }
        }
    }

    if (NULL == m_javaCubic || NULL == m_jmidSet)
    {
        throw(new CJNIException(m_pJNIEnv, m_pJNIEnv->ExceptionOccurred()));
    }
}

/*-----------------------------------------------------------------------------
 * CJNICubic::operator jobject ()
 *
 * Description:
 *
 *  This conversion operator sets the Java Cubic object associated with this
 *  CJNICubic object to the values contained in the associated DSP CUBIC
 *  structure.
 */

CJNICubic::operator jobject ()
{
	for (int index = 0; index < m_quadCount; index++) {
		m_pJNIEnv->CallVoidMethod(m_javaCubic, m_jmidSet, index, 
				m_pCubic[index].a, m_pCubic[index].b,
			    m_pCubic[index].c, m_pCubic[index].d);
	}

    return m_javaCubic;
}

/*-----------------------------------------------------------------------------
 * CJNICubic::GetJavaCubicObject(void)
 *
 * Description:
 *
 *  This method returns a reference to the associated Java Cubic object.
 */

jobject
CJNICubic::GetJavaCubicObject(void)
{
    return m_javaCubic;
}

/*-----------------------------------------------------------------------------
 * CJNICubic::GetDSPCubicPtr(void)
 *
 * Description:
 *
 *  This method returns a pointer to the associated DSP CUBIC structure.
 */

CUBIC*
CJNICubic::GetDSPCubicPtr(void)
{
    return m_pCubic;
}

