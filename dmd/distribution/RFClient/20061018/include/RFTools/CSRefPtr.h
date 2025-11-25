
/*=======================================================*
 |                                                       |
 |  Copyright (C) 2000, Modulation Instruments, Inc.     |
 |  7606 N Union Blvd                                    |
 |  Colorado Springs, CO 80920                           |
 |                                                       |
 |  All rights reserved.                                 |
 |  The source code contained in this file is a          |
 |  proprietary trade secret of Modulation Instruments   |
 |  No part of this program may be copied,               |
 |  transmitted, or duplicated by any means without      |
 |  prior written approval of Modulation Instruments     |
 |                                                       |
 *=======================================================*/

/*============================================================*
    Smart pointer to referenced objects
    The pointed to object must be derived from CSReferenced
 *============================================================*/

#ifndef CSRefPtr_H
#define CSRefPtr_H

#include "RFToolsLibrary.h"     // Place before all other Credence header files!
#include "CSStatus.h"
#include "CSReferenced.h"

INTERNAL_USE_FILE

template <class T> class CSRefPtr  
{

public:

/*============================================================*
    Constructor
 *============================================================*/

	CSRefPtr(T* pT = 0)
    {
        if (pT != 0)
        {
            pT->Reference();
        }
        m_pT = pT;
    }

/*============================================================*
    Copy constructor
 *============================================================*/

	CSRefPtr(const CSRefPtr<T>& rT)
    {
        m_pT = rT.m_pT;

        if (m_pT != 0)
        {
            m_pT->Reference();
        }
    }

/*============================================================*
    destructor
 *============================================================*/

	~CSRefPtr()
    {
        if (m_pT != 0)
        {
            m_pT->Dereference();
        }
    }

/*============================================================*
    assignment operator
 *============================================================*/

    CSRefPtr<T>& operator=(T* pT)
    {
        SetPtr(pT);
        return *this;
    }

/*============================================================*
    assignment operator
 *============================================================*/

    CSRefPtr<T>& operator=(const CSRefPtr<T>& rT)
    {
        SetPtr(rT.m_pT);
        return *this;
    }

/*============================================================*
    access operator
 *============================================================*/

    T* operator->()
    {
        if (m_pT == 0)
        {
            throw new CSStatus(CS_NULL_POINTER, "Attempt to use NULL pointer", "");
        }
        return m_pT;
    }

/*======================================================================*
    Comparison operator
 *======================================================================*/
    int operator==
    (
        const CSReferenced* pMeas       // [in] RHS of ==
    ) const
    {
        return m_pT == pMeas;
    }


/*======================================================================*
    Comparison operator
 *======================================================================*/
    int operator==
    (
        const CSRefPtr& rhs             // [in] RHS of ==
    ) const
    {
        return m_pT == rhs.m_pT;
    }

/*======================================================================*
    Comparison operator
 *======================================================================*/
    int operator!=
    (
        const CSReferenced* pMeas       // [in] RHS of !=
    ) const
    {
        return m_pT != pMeas;
    }

/*======================================================================*
    Comparison operator
 *======================================================================*/
    int operator!=
    (
        const CSRefPtr& rhs             // [in] RHS of !=
    ) const
    {
        return m_pT != rhs.m_pT;
    }

/*======================================================================*
    Cast/conversion operator
 *======================================================================*/
    operator T* () const 
    {
        return m_pT;
    }

/*======================================================================*
    Not operator.  Returns true if underlying pointer is NULL.
 *======================================================================*/
    CSBoolean operator!() const 
    { 
        return IsNull(); 
    }
    
/*======================================================================*
    Test for null
 *======================================================================*/
    CSBoolean IsNull() const
    {
        return m_pT == 0;
    }

/*======================================================================*
    Test for null
 *======================================================================*/
    CSBoolean IsNotNull() const
    {
        return m_pT != 0;
    }

/*======================================================================*
    Get the underlying pointer
 *======================================================================*/
    T* GetPtr() const
    {
        return m_pT;
    }

/*============================================================*
    assignment operator
 *============================================================*/

    void SetPtr
    (
        T* pT
    )
    {

    // check for same assignment

        if (pT != m_pT)
        {

        // deref the old if needed

            if (m_pT != 0)
            {
                m_pT->Dereference();
            }
    
            m_pT = pT;

        // ref the new as needed
    
            if (m_pT != 0)
            {
                m_pT->Reference();
            }
        }
    }

private:
    
    T* m_pT;
};

#endif
