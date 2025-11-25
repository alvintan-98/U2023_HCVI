/*======================================================================*
 |                                                                      |
 | Copyright (C) 2002, Credence Systems Corp.                           |
 | 7899 Lexington Drive, Suite 201                                      |
 | Colorado Springs, CO 80920                                           |
 |                                                                      |
 | All rights reserved.                                                 |
 | The source code contained in this file is a proprietary trade secret |
 | of Credence Systems Corp. No part of this program may be copied,     |
 | transmitted, or duplicated by any means without prior written        |
 | approval of Credence Systems Corp.                                   |
 |                                                                      |
 *======================================================================*/

#ifndef CSVector_H
#define CSVector_H

#include "RFToolsLibrary.h"

#include <stdio.h>

#include "CSStatus.h"
#include "CSTypes.h"

INTERNAL_USE_FILE

/*======================================================================*
    
    CSVector
    
    Templated vector class that defines a container of non-sorted elements 
    of any type indexed by a CSUInt32 number and allowing duplicate entries.

    NOTE: This container uses the default member wise assignment operator, 
          comparison operator and default constructor unless you override 
          these for your classes.
    
 *======================================================================*/
template <class T> 
class CSVector
{

public:

/*======================================================================*
    Constructor
 *======================================================================*/
    CSVector
    (
        CSUInt32 initialLength = 0
    ) 
    :   m_count(initialLength),
        m_pData(0)
    {
        if (initialLength != 0)
        {
            m_pData = new T[initialLength];
        }
    }

/*======================================================================*
    Copy constructor
 *======================================================================*/
    CSVector
    (
        const CSVector& source      // [in] object to copy
    ) 
    :   m_count(0),
        m_pData(0)
    {
        if (this != &source) 
        {
            *this = source;
        }
    }

/*======================================================================*
    T vector constuctor
 *======================================================================*/
    CSVector
    (
        const T* pTData,        // [in] pointer to array of T's
        CSUInt32 count          // [in] count of elements
    ) 
    :   m_count(0),
        m_pData(0)
    {
        SetVector(pTData, count);
    }

/*======================================================================*
    Destructor
 *======================================================================*/
   ~CSVector()
    {
        Clear();
    }

/*======================================================================*
    Assignment operator
 *======================================================================*/
    CSVector& operator=
    (
        const CSVector& source      // [in] object to copy
    )
    {
        SetVector(source.m_pData, source.m_count);
        return *this;
    }

/*======================================================================*
    Subscript operator
    Returns: const T& (for RHS of const objects)
 *======================================================================*/
    const T& operator[]
    (
        CSUInt32 subscript
    ) const
    {
        CheckSubscript(subscript);
        return m_pData[subscript];
    }

/*======================================================================*
    Subscript operator
    Returns: T& (for LHS of non-const objects)
 *======================================================================*/
    T& operator[]
    (
        CSUInt32 subscript
    )
    {
        CheckSubscript(subscript);
        return m_pData[subscript];
    }

/*======================================================================*
    Appends an element onto end of vector expanding as necessary
    and returning the index of new element.
 *======================================================================*/
    CSUInt32 Append
    (
        const T&    element         // [in] Element to append
    )
    {
        CSUInt32    index = m_count;

        Resize(m_count + 1);
        m_pData[index] = element;
        return index;
    }

/*======================================================================*
    Throws exception if subscript is invalid
 *======================================================================*/
    void CheckSubscript
    (
        CSUInt32    subscript
    ) const
    {
        if (subscript >= m_count)
        {
            CSChar error[512];
            sprintf(error, "Subscript [%lu] out of range [0..%lu]",
                subscript, m_count-1);
            throw new CSStatus(CS_INVALID_VALUE, error, "");
        }
    }

/*======================================================================*
    Clears the vector and deletes the memory for the elements
 *======================================================================*/
    void Clear()
    {
        if (m_pData != 0)
        {
            delete[] m_pData;
        }
        m_pData = 0;
        m_count = 0;
    }

/*======================================================================*
    Returns true if passed element is in array
 *======================================================================*/
    CSBoolean Contains
    (
        T           test
    ) const
    {
        for (CSUInt32 i = 0; i < m_count; i++)
        {
            if (m_pData[i] == test)
            {
                return true;
            }
        }
        return false;
    }

/*======================================================================*
    Copies "count" number of elements.
 *======================================================================*/
    void CopyElements
    (
        CSUInt32    count,
        const T*    source,
        T*          dest
    )
    {
        for (CSUInt32 i = 0; i < count; i++)
        {
            dest[i] = source[i];
        }
    }

/*======================================================================*
    Get the count of elements
    Returns: count (number) of elements
 *======================================================================*/
    CSUInt32 GetCount() const {return m_count;}

/*======================================================================*
    Returns a const pointer to the underlying data
 *======================================================================*/
    const T* GetData() const { return m_pData; }

/*======================================================================*
    Gets the element at specified index
    Returns: T& (for LHS of non-const objects)
 *======================================================================*/
    T& GetElementAt
    (
        CSUInt32 subscript
    ) const
    {
        CheckSubscript(subscript);
        return m_pData[subscript];
    }

/*======================================================================*
    Returns true if vector is empty (has no elements)
 *======================================================================*/
    CSBoolean IsEmpty() const { return m_count == 0; }

/*======================================================================*
    Removes the element at passed subscript.  If it doesn't exist
    then an exception is thrown.  If it does exist, then the
    vector is contracted to eliminate the element.
 *======================================================================*/
    void Remove
    (
        CSUInt32 subscript      // [in] index of element to remove
    )
    {
        CheckSubscript(subscript);
        for (CSUInt32 i = subscript; i < m_count-1; i++)
        {
            m_pData[i] = m_pData[i+1];
        }
        
        m_count--;
    }

/*======================================================================*
    Resizes the vector if the passed size is greater than the
    current size.  Any elements already existing are copied over
    to the new vector allocation.
 *======================================================================*/
    void Resize
    (
        CSUInt32 count          // [in] count of elements
    )
    {
        T*          pOldVector = m_pData;
        CSUInt32    oldCount = m_count;

    // Reallocate only if we need more elements than currently allocated

        if (count > m_count)
        {

        // Allocate vector that encompasses the new size

            m_pData = new T[count];

        // If we have an existing vector, then copy its elements
        // over to the new vector and then delete the old vector

            if (pOldVector != 0)
            {
                CopyElements(oldCount, pOldVector, m_pData);
                delete[] pOldVector;
            }
        }

    // Adjust the count regardless of new allocation or not

        m_count = count;
    }

/*======================================================================*
    Sets the underlying vector with passed data array
 *======================================================================*/
    void SetVector
    (
        const T* pTData,        // [in] pointer to array of T's
        CSUInt32 count          // [in] count of elements
    )
    {

    // Reallocate only if we need more elements than currently allocated

        Resize(count);

    // Copy over the passed data array via memcpy()

        CopyElements(count, pTData, m_pData);
    }

private:

    CSUInt32                m_count;
    T*                      m_pData;
};

// Type definitions
typedef CSVector<CSBoolean> CSBooleanVector;
typedef CSVector<CSFloat32> CSFloat32Vector;
typedef CSVector<CSFloat64> CSFloat64Vector;
typedef CSVector<CSInt8>    CSInt8Vector;
typedef CSVector<CSInt16>   CSInt16Vector;
typedef CSVector<CSInt32>   CSInt32Vector;
typedef CSVector<CSString>  CSStringVector;
typedef CSVector<CSUInt8>   CSUInt8Vector;
typedef CSVector<CSUInt16>  CSUInt16Vector;
typedef CSVector<CSUInt32>  CSUInt32Vector;
typedef CSVector<CSUInt64>  CSUInt64Vector;

#endif

