
#ifndef CSList_H
#define CSList_H

/*=======================================================*
 |                                                       |
 |  Copyright (C) 2000, 2001 Credence Systems Corp.      |
 |  7899 Lexington Drive, Suite 201                      |
 |  Colorado Springs, CO 80920                           |
 |                                                       |
 |  All rights reserved.                                 |
 |  The source code contained in this file is a          |
 |  proprietary trade secret of Modulation Instruments.  |
 |  No part of this program may be copied,               |
 |  transmitted, or duplicated by any means without      |
 |  prior written approval of Modulation Instruments.    |
 |                                                       |
 *=======================================================*/

/*============================================================*

    All objects to be put in the list must inherit from CSLink

    A list is used in the following ways:

    for (CSLink* pLink = list.GetHead();
        pLink != 0;
        pLink = pLink->GetNext())
    {
        pLink->doSomething();
    }

    you can add to a list:

        list.AddToTail(pLink);
        list.AddToHead(pLink);

    pLink->Unlink();

 *============================================================*/



/*============================================================*
    CSLink link list element

  Typically you will inherit from this, and use this method
  when the object will never concurrently reside in multiple lists

    class X : public MTLink
    {
    }

    for (X* pLink = (X*) list1.GetHead();
        pLink != 0;
        pLink = (X*) pLink->GetNext())
    {
        pLink->DoAnXFunction();
    }

 *============================================================*/

#include "RFToolsLibrary.h"     // Place before all other Credence header files!
#include "CSTypes.h"

#ifdef MSVC
#pragma warning( disable : 4514)  
#endif

class CSList;

INTERNAL_USE_FILE

class RFTOOLS_LINKSPEC CSLink
{
    friend class CSList;

public:


/*============================================================*
    Constructor 
 *============================================================*/
    CSLink();

/*============================================================*
    Destructor 
 *============================================================*/
    virtual ~CSLink();

/*============================================================*
    remove from a list 
 *============================================================*/
    virtual void Unlink();

/*============================================================*
    Get the next item in the list
    Returns: pointer to item (or NULL at end of list)
 *============================================================*/
    CSLink* GetNext() const {return m_pNext;}

/*============================================================*
    Get the previous item in the list
    Returns: pointer to item (or NULL at end of list)
 *============================================================*/
    CSLink* GetPrev() const {return m_pPrev;}

/*============================================================*
    Get the pointer to the list that this link is in
    Returns: pointer to list (or NULL if not in list)
 *============================================================*/
    CSList* GetList() const {return m_pList;}

/*============================================================*
    Override this to allow insertion into list to work
 *============================================================*/
    virtual const CSChar* GetKey();
    
private:

    CSLink*     m_pPrev;
    CSLink*     m_pNext;
    CSList*     m_pList;
};



/*============================================================*
    CSLinkT link list element
 *============================================================*/

template <class T> class CSLinkT : public CSLink
{

public:

/*============================================================*
    Get the previous item in the list
    Returns: pointer to item (or NULL at end of list)
 *============================================================*/
    T* GetNext() const {return (T*) CSLink::GetNext();}

/*============================================================*
    Get the previous item in the list
    Returns: pointer to item (or NULL at end of list)
 *============================================================*/
    T* GetPrev() const {return (T*) CSLink::GetPrev();}

};



/*============================================================*
    CSLink link list
 *============================================================*/
class RFTOOLS_LINKSPEC CSList  
{
    friend class CSLink;

public:

/*============================================================*
    Constructor
 *============================================================*/
    CSList
    (
        bool destroyElements = true		// (Input) destroy all elements when list is destroyed	
    );

/*============================================================*
    Destructor
 *============================================================*/
    ~CSList();

/*============================================================*
    Get the item in the list whose key is "key"
    this acts like an associative array
    throws if key is not found
 *============================================================*/
    CSLink* operator[]
    (
        const CSChar* key
    ) const;
    
/*============================================================*
    Get the indexth item in the list
    zero based
    throws if index is out of range
 *============================================================*/
    CSLink* operator[]
    (
        CSUInt32 index
    ) const;
    
/*============================================================*
    Get the first item in the list
    Returns: pointer to first item (or NULL if empty list)
 *============================================================*/
    CSLink* GetHead() const {return m_pHead;}

/*============================================================*
    Get the last item in the list
    Returns: pointer to last item (or NULL if empty list)
 *============================================================*/
    CSLink* GetTail() const {return m_pTail;}

/*============================================================*
    Get the number of items in the list
 *============================================================*/
    CSUInt32 GetCount() const {return m_count;}

/*============================================================*
    add an element to the head of the list
 *============================================================*/
    void AddToHead(CSLink* pLink);

/*============================================================*
    add an element to the tail of the list
 *============================================================*/
    void AddToTail(CSLink* pLink);

/*============================================================*
    Find an item in the list by a key
    This requires that GetKey() be overridden
 *============================================================*/
    CSLink* Find
    (
        const CSChar* key,
        CSBoolean throwIfNotFound = true
    ) const;
    
/*============================================================*
    insert an element into the list
    The item is inserted ahead of the specified link
 *============================================================*/
    void Insert(CSLink* pNewLink, CSLink* pExistingLink);

/*============================================================*
    insert an element into the list
    This uses the GetKey() function, 
    so if you want this to work,
    Your link should have a GetKey() function
 *============================================================*/
    void Insert(CSLink* pNewLink);

/*============================================================*
    enqueue an element to the list
 *============================================================*/
    void Enqueue(CSLink* pLink){AddToTail(pLink);}

/*============================================================*
    dequeue from the list (removes item from list)
 *============================================================*/
    CSLink* Dequeue();

/*============================================================*
    push an element to the list
 *============================================================*/
    void Push(CSLink* pLink){AddToHead(pLink);}

/*============================================================*
    pops from the list (removes item from list)
 *============================================================*/
    CSLink* Pop(){return Dequeue();}

/*============================================================*
    remove all elements from a list (does not destroy objects)
 *============================================================*/
    void RemoveAll();

/*============================================================*
    destroy all elements from a list 
 *============================================================*/
    void DestroyAll();

/*============================================================*
    clears all elements from a list (and optionally deletes 
    them based upon the "m_destroyElements" flag).
 *============================================================*/
    void Clear();

	CSBoolean	m_destroyElements;		// destroy elements when list is destroyed

private:

    CSLink*     m_pHead;
    CSLink*     m_pTail;
    CSUInt32    m_count;
};



/*============================================================*
    This just handles all the casting for you
 *============================================================*/
template <class T> class CSListT : public CSList
{

public:

/*============================================================*
    constructor
 *============================================================*/
    CSListT
    (
        bool destroyElements = true		// (Input) destroy all elements when list is destroyed	
    ) : CSList(destroyElements){}

/*============================================================*
    destructor
 *============================================================*/
    ~CSListT(){}

/*============================================================*
    Get the item in the list whose key is "key"
    this acts like an associative array
    throws if key is not found
 *============================================================*/
    T* operator[]
    (
        const CSChar* key
    ) const
    { return (T*) CSList::operator[](key); }
    
/*============================================================*
    Get the indexth item in the list
    zero based
    throws if index is out of range
 *============================================================*/
    T* operator[]
    (
        CSUInt32 arrayIndex
    ) const
    { return (T*) CSList::operator[](arrayIndex); }
    
/*============================================================*
    Get the head of the list
 *============================================================*/
    T* GetHead() const {return (T*) CSList::GetHead();}

/*============================================================*
    Get the tail of the list
 *============================================================*/
    T* GetTail() const {return (T*) CSList::GetTail();}

/*============================================================*
    Dequeue an item from the list
 *============================================================*/
    T* Dequeue(){return (T*) CSList::Dequeue();}

/*============================================================*
    pop an item from the list
 *============================================================*/
    T* Pop(){return (T*) CSList::Dequeue();}

/*============================================================*
    Find an item in the list by a key
    This requires that GetKey() be overridden
 *============================================================*/
    T* Find
    (
        const CSChar* key,
        CSBoolean throwIfNotFound = true
    ) const
    {
        return (T*) CSList::Find(key, throwIfNotFound);
    }
};


#endif
