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

#ifndef CSSet_H
#define CSSet_H

// Credence headers
#include "RFToolsLibrary.h"
#include "CSStatus.h"
#include "CSTypes.h"
#include "CSVector.h"

// Standard C headers
#include <stdio.h>

// Defines
#define INDEX_NOT_FOUND     0xFFFFFFFF

INTERNAL_USE_FILE

/*======================================================================*
    
    CSSet
    
    Templated map class that defines a container of non-sorted elements 
    of any type disallowing duplicate entries.

    NOTE: This container uses the default member wise assignment operator, 
          comparison operator and default constructor unless you override 
          these for your classes.
    
 *======================================================================*/
template <class TYPE>
class CSSet
{

public:

/*======================================================================*
    Constructor
 *======================================================================*/
    CSSet() {}

/*======================================================================*
    Destructor
 *======================================================================*/
    ~CSSet() {}

/*======================================================================*
    Subscript operator used for creating a new association.  By default
    this method will overwrite the value for any existing association
    with passed key.  If you want to specify whether overwrites are 
    allowed, then use the Add() method.
 *======================================================================*/
    TYPE& operator[]
    (
        const TYPE&     key                 // Key 
    )
    {
        return GetElementReference(key, false);
    }

/*======================================================================*
    Adds an association between passed key and passed value.  
    
    If there is no existing association with this key, then a new one is 
    created and a reference to the value of that new association is returned.  
    
    If there is an existing association, then a reference to the existing 
    association's value is returned.
 *======================================================================*/
    void Add
    (
        const TYPE&     key,                // Key 
        CSBoolean       throwIfExists=0     // True to throw exception on duplicates
    )
    {
        try
        {
            GetElementReference(key, throwIfExists);
        }
        catch (CSStatus* pStatus)
        {
            pStatus->AddToCallStack("CSSet::Add()");
            throw;
        }
    }

/*======================================================================*
    Removes all associations from internal list
 *======================================================================*/
    void Clear()
    {
        m_elements.Clear();
    }

/*======================================================================*
    Returns true if set contains passed key
 *======================================================================*/
    CSBoolean Contains
    (
        const TYPE&     key                 // Key 
    ) const
    {
        return (FindElement(key, false) != INDEX_NOT_FOUND);
    }

/*======================================================================*
    Returns number of associations in map
 *======================================================================*/
    CSUInt32 GetCount() const { return m_elements.GetCount(); }

/*======================================================================*
    Returns const reference to underlying elements so that you can
    traverse the set from start to end.
 *======================================================================*/
    const CSVector<TYPE>& GetSet() const { return m_elements; }

/*======================================================================*
    Returns true if there are no associations in map
 *======================================================================*/
    CSBoolean IsEmpty() const { return m_elements.GetCount() == 0; }

/*======================================================================*
    Removes element specified with passed key.  
    
    NOTE: Throws an exception if there is no association with passed key 
    when the throwIfNotFound argument is true.
 *======================================================================*/
    void Remove
    (
        const TYPE&     key,                // Key 
        CSBoolean       throwIfNotFound=0   // True to throw exception if not found
    )
    {
        try
        {
            CSUInt32 index = FindElement(key, throwIfNotFound);

            if (index != INDEX_NOT_FOUND)
            {
                m_elements.Remove(index);
            }
        }
        catch (CSStatus* pStatus)
        {
            pStatus->AddToCallStack("CSSet::Remove()");
            throw;
        }
    }

private:

    CSVector<TYPE>          m_elements;

/*======================================================================*
    Returns the index of the element with passed key.
 *======================================================================*/
    CSUInt32 FindElement
    (
        const TYPE&     key,                // Key 
        CSBoolean       throwIfNotFound=0   // True to throw exception if not found
    ) const
    {
        CSUInt32    elementIndex = INDEX_NOT_FOUND;
        
        for (CSUInt32 index = 0; index < m_elements.GetCount(); index++)
        {
            if (m_elements[index] == key)
            {
                elementIndex = index;
                break;
            }
        }

        if (elementIndex == INDEX_NOT_FOUND && throwIfNotFound)
        {
            CSChar  error[512];
            sprintf(error, "Could not find element with this key.");
            throw new CSStatus(CS_ASSERTION_FAILED, error, "");
        }
        
        return elementIndex;
    }

/*======================================================================*
    Returns a reference to the element with passed key.  
    
    If the element does not exist then a new one is created and a 
    reference to the element is returned.

    If the element does exist, then based upon the throwIfExists
    parameter, we either throw an exception or return a reference to the
    existing element.
 *======================================================================*/
    TYPE& GetElementReference
    (
        const TYPE&     key,                // Key 
        CSBoolean       throwIfExists=0     // True to throw exception if exists
    )
    {
        CSUInt32 index = FindElement(key, false);

    // Does an element with this key already exist?
        
        if (index != INDEX_NOT_FOUND)
        {

        // Are we disallowing overwrite of existing element?

            if (throwIfExists)
            {
                CSChar  error[512];
                sprintf(error, "Element with this key already exists.");
                throw new CSStatus(CS_ASSERTION_FAILED, error, "");
            }
        }
        else
        {

        // No element with this key exists so create a new one

            index = m_elements.Append(key);
        }

    // Return a reference to the element at this key's index

        return m_elements[index];
    }
};

#endif
