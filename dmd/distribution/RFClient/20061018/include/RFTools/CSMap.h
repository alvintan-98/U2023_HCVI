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

#ifndef CSMap_H
#define CSMap_H

// Credence headers
#include "RFToolsLibrary.h"
#include "CSList.h"
#include "CSStatus.h"
#include "CSString.h"
#include "CSTypes.h"

// C Run-Time Headers
#include <stdio.h>

// Forward declarations
template <class TYPE> class CSMap;

INTERNAL_USE_FILE

/*======================================================================*
    
    CSAssociation<TYPE>
    
    Templated helper class that associates a key and a value.
    
 *======================================================================*/
template <class TYPE>
class CSAssociation
{
    friend class CSMap<TYPE>;

public:

    CSAssociation<TYPE>()
    :   m_pNext(0),
        m_pPrev(0),
        m_pMap(0)
    {
    }

    ~CSAssociation<TYPE>()
    {
        if (m_pMap) 
        {
            if (this == m_pMap->m_pHead)
            {
                m_pMap->m_pHead = m_pNext;
            }
            else
            {
                m_pPrev->m_pNext = m_pNext;
            }

            if (this == m_pMap->m_pTail)
            {
                m_pMap->m_pTail = m_pPrev;
            }
            else
            {
                m_pNext->m_pPrev = m_pPrev;
            }

            m_pMap->m_count--;
            m_pPrev = 0;
            m_pNext = 0;
            m_pMap = 0;
        }
    }

    const CSChar* GetKey() const { return m_key.c_str(); }
    CSAssociation<TYPE>* GetNextAssociation() const { return m_pNext; }
    TYPE& GetValue() { return m_value; }

private:

    CSString                m_key;
    TYPE                    m_value;
    CSAssociation<TYPE>*    m_pNext;
    CSAssociation<TYPE>*    m_pPrev;
    CSMap<TYPE>*            m_pMap;
};

/*======================================================================*
    
    CSMap
    
    Templated map class that allows non-sorted associations between a 
    string key and any other typed value.

    NOTE: This container uses the default member wise assignment operator, 
          comparison operator and default constructor unless you override 
          these for your classes.
    
 *======================================================================*/
template <class TYPE>
class CSMap
{
    friend class CSAssociation<TYPE>;

public:

/*======================================================================*
    Constructor
 *======================================================================*/
    CSMap()
    :   m_pHead(0),
        m_pTail(0),
        m_count(0)
    {
    }

/*======================================================================*
    Destructor
 *======================================================================*/
    ~CSMap()
    {
        Clear();
    }

/*======================================================================*
    Subscript operator used for creating a new association.  By default
    this method will overwrite the value for any existing association
    with passed key.  If you want to specify whether overwrites are 
    allowed, then use the Add() method.
 *======================================================================*/
    TYPE& operator[]
    (
        const CSChar*   key             // [in] Association key 
    )
    {
        return GetValueReference(key, false);
    }

/*======================================================================*
    Const subscript operator used to lookup a value for passed key.
    
    NOTE: Throws an exception if there is no association with passed key. 
 *======================================================================*/
    const TYPE& operator[]
    (
        const CSChar*   key             // [in] Association key 
    ) const
    {
        CSAssociation<TYPE>*  pAssociation = FindAssociation(key, true);
        return pAssociation->m_value;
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
        const CSChar*   key,            // [in] Association key 
        TYPE            value,          // [in] Value of association
        CSBoolean       throwIfExists=0 // [in] True to throw exception on duplicates
    )
    {
        try
        {
            CSAssociation<TYPE>*    pAssociation = FindAssociation(key, CS_FALSE);

            if (pAssociation && throwIfExists)
            {
                throw new CSStatus(CS_ASSERTION_FAILED, "Duplicate key found.", "");
            }

            if (pAssociation == NULL)
            {
                pAssociation = CreateNewAssociation(key);
            }

            pAssociation->m_value = value;
        }
        catch (CSStatus* pStatus)
        {
            pStatus->AddToCallStack("CSMap::Add(key=%s)", key);
            throw;
        }
    }

/*======================================================================*
    Removes all associations from internal list
 *======================================================================*/
    void Clear()
    {
        CSAssociation<TYPE>*    pAssociation = m_pHead;
        while (pAssociation != 0)
        {
            delete pAssociation;
            pAssociation = m_pHead;
        }
    }

/*======================================================================*
    Returns true if set contains passed key
 *======================================================================*/
    CSBoolean Contains
    (
        const CSChar*   key             // [in] Association key 
    ) const
    {
        return (FindAssociation(key, false) != NULL);
    }

/*======================================================================*
    Retrieves a value associated with a passed key.

    Returns true if there is an element associated with passed key else
    returns false if not.  The value is returned via parameter.  
    
    NOTE: This method is the same as the [] operator except that it has a 
    slightly more complex signature but it is "gentler" as it doesn't 
    throw an exception if there is no association for passed key.
 *======================================================================*/
    CSBoolean Get
    (
        const CSChar*   key,            // [in] Association key 
        TYPE&           value           // [out] Ref to value to be returned
    ) const
    {
        CSBoolean               wasFound = false;
        CSAssociation<TYPE>*    pAssociation = FindAssociation(key, false);

        if (pAssociation)
        {
            value = pAssociation->GetValue();
            wasFound = true;
        }

        return wasFound;
    }

/*======================================================================*
    Returns number of associations in map
 *======================================================================*/
    CSUInt32 GetCount() const 
    { 
        return m_count; 
    }

/*======================================================================*
    Returns pointer to first association (or NULL).
 *======================================================================*/
    CSAssociation<TYPE>* GetFirstAssociation() const
    { 
        return m_pHead; 
    }

/*======================================================================*
    Returns true if there are no associations in map
 *======================================================================*/
    CSBoolean IsEmpty() const 
    { 
        return m_count == 0; 
    }

/*======================================================================*
    Removes association specified with passed key.  
    
    NOTE: Throws an exception if there is no association with passed key 
    when the throwIfNotFound argument is true.
 *======================================================================*/
    void Remove
    (
        const CSChar*   key,            // [in] Association key 
        CSBoolean       throwNotFound=0 // [in] True to throw exception if not found
    )
    {
        try
        {
            CSAssociation<TYPE>*  pAssociation = FindAssociation(key, throwNotFound);

            if (pAssociation)
            {
                delete pAssociation;
            }
        }
        catch (CSStatus* pStatus)
        {
            pStatus->AddToCallStack("CSMap::Remove(key=%s)", key);
            throw;
        }
    }

private:

    CSAssociation<TYPE>*    m_pHead;
    CSAssociation<TYPE>*    m_pTail;
    CSUInt32                m_count;

/*======================================================================*
    Creates a new association for passed key.  Value will be set elsewhere.
 *======================================================================*/
    CSAssociation<TYPE>* CreateNewAssociation
    (
        const CSChar*   key             // [in] Association key 
    )
    {
        CSAssociation<TYPE>*  pAssociation = new CSAssociation<TYPE>();
        pAssociation->m_key = key;
        pAssociation->m_pMap = this;
        if (m_pTail == 0)
        {
            m_pTail = pAssociation;
            m_pHead = pAssociation;
        }
        else
        {
            m_pTail->m_pNext = pAssociation;
            pAssociation->m_pPrev = m_pTail;
            m_pTail = pAssociation;
        }
        m_count++;
        return pAssociation;
    }

/*======================================================================*
    Finds the association specified with passed key.

    Returns the pointer to the association if there is an element associated 
    with passed key else returns NULL.
 *======================================================================*/
    CSAssociation<TYPE>* FindAssociation
    (
        const CSChar*   key,            // [in] Association key 
        CSBoolean       throwNotFound=0 // [in] True to throw exception if not found
    ) const
    {
        CSAssociation<TYPE>*  pAssociation = m_pHead;

        while (pAssociation)
        {
            if (pAssociation->m_key == key)
            {
                return pAssociation;
            }
            pAssociation = pAssociation->GetNextAssociation();
        }

        if (throwNotFound)
        {
            CSChar  error[512];
            sprintf(error, "Could not find association with key of \"%s\".", key);
            throw new CSStatus(CS_ASSERTION_FAILED, error, "");
        }
        
        return NULL;
    }

/*======================================================================*
    Returns a reference to the value member of the association with the 
    passed key.  
    
    If the association does not exist then a new one is created and a 
    reference to the value for that new association is returned.

    If the association does exist, then based upon the throwIfExists
    parameter, we either throw an exception or return a reference to the
    value for the existing association.
 *======================================================================*/
    TYPE& GetValueReference
    (
        const CSChar*   key,            // [in] Association key 
        CSBoolean       throwIfExists=0 // [in] True to throw exception if exists
    )
    {
        CSAssociation<TYPE>*  pAssociation = FindAssociation(key, false);

    // Does an association with this key already exist?
        
        if (pAssociation)
        {

        // Are we disallowing overwrite of existing assocation's value?

            if (throwIfExists)
            {
                CSChar  error[512];
                sprintf(error, "Association with key of \"%s\" already exists.", key);
                throw new CSStatus(CS_ASSERTION_FAILED, error, "");
            }
        }
        else
        {

        // No association exists so create a new one and add it to list

            CSAssociation<TYPE>*  pNewAssociation = new CSAssociation<TYPE>();
            pNewAssociation->m_key = key;
            pNewAssociation->m_pMap = this;
            if (m_pTail == 0)
            {
                m_pTail = pNewAssociation;
                m_pHead = pNewAssociation;
            }
            else
            {
                m_pTail->m_pNext = pNewAssociation;
                pNewAssociation->m_pPrev = m_pTail;
                m_pTail = pNewAssociation;
            }
            m_count++;
            pAssociation = pNewAssociation;
        }

        return pAssociation->m_value;
    }
};

#endif
