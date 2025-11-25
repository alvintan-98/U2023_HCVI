#ifndef MemPool_h_included
#define MemPool_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       MemPool.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        18/2/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    memory pool classes.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           18/2/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/**
* Fixed-size memory pool.
*/
template <class T>
class MemPoolFixed 
{
public:
    /**
    * Constructor.
    */
    explicit MemPoolFixed(size_t initCount = MPF_INITIAL_COUNT,
                 size_t expandCount = MPF_EXPAND_COUNT)
        : m_pNext(NULL)
        , m_expandCount(expandCount)
    {
        expand(initCount);
    }
    
    /**
    * Destructor.
    */
    ~MemPoolFixed()
    {
        MemPoolFixed<T>* pNext = NULL;

        while (m_pNext != NULL)
        {
            pNext = m_pNext;
            m_pNext = m_pNext->m_pNext;
            
            delete[] (char*)pNext;
        }
    }
    
    /**
    * Allocates a T element.
    *
    * @return   pointer to the T element.
    */
    inline T* alloc()
    {
        if (!m_pNext) 
        {
            expand(m_expandCount);
        }
        
        MemPoolFixed<T>* pHead = m_pNext;
        m_pNext = pHead->m_pNext;
        
        return (T*)pHead;        
    }
    
    /**
    * Frees(deallocates) a T element.
    *
    * @param    pointer to the T element.
    */
    inline void free(T* pT)
    {
        MemPoolFixed<T>* pHead = (MemPoolFixed<T>*)pT;
        pHead->m_pNext = m_pNext;
        
        m_pNext = pHead;
    }

private:
    enum {MPF_INITIAL_COUNT = 32, MPF_EXPAND_COUNT = 16};
    void expand(size_t expandCount = MPF_EXPAND_COUNT)
    {
        // The allocated object should be large enough to contain the
        // next pointer.
        size_t adjSize = getAdjustedSize();

        MemPoolFixed<T>* pNew = (MemPoolFixed<T>*)new char[adjSize];
        
        m_pNext = pNew;
        for (size_t i = 0; i < expandCount ; ++i) 
        {
            pNew->m_pNext = (MemPoolFixed<T>*)new char[adjSize];
            pNew = pNew->m_pNext;
        }
        pNew->m_pNext = NULL;
    }

    inline size_t getAdjustedSize()
    {
        if(sizeof(T) > sizeof(MemPoolFixed<T>*))
        {
            return sizeof(T);
        }
        return sizeof(MemPoolFixed<T>*);
    }
    
    MemPoolFixed<T>* m_pNext;
    size_t m_expandCount;
};

/**
* Helper class for MemPoolDyn class.
*/
class MemChunk 
{
public:

    enum {MC_DEFAULT_CHUNK_SIZE = 4096};

    /**
    * Constructor.
    */
    MemChunk(MemChunk* pNext, size_t size)
        : m_pNext(NULL)
        , m_pMem(NULL) 
        , m_chunkSize(0)
        , m_allocBytes(0)
    {
        m_chunkSize = (size > MC_DEFAULT_CHUNK_SIZE) ? 
                       size : MC_DEFAULT_CHUNK_SIZE;
        m_pNext = pNext;
        m_pMem = new char[m_chunkSize];
    }

    /**
    * Destructor.
    */
    ~MemChunk() 
    {
        delete[] m_pMem; 
    }
    
    /**
    * Allocates a memory of given size.
    *
    * @param    size the size of memory block to be allocated.
    *
    * @return   pointer to allocated memory block.
    */
    inline void* alloc(size_t size)
    {
        void* pAddr = (void*)((size_t)m_pMem + m_allocBytes);
        m_allocBytes += size;
        
        return pAddr;
    }

    /**
    * Frees (deallocates) a previously allocated memory block.
    *
    * @param    pointer to previously allocated memory block.
    */
    inline void free(void* pElem)
    {
    }

    /**
    * Get the pointer to next memory chunk on the list.
    *
    * @return   pointer to next memory chunk on the list.
    */
    MemChunk* nextChunk() 
    {
        return m_pNext;
    }
    
    /**
    * Get the space available in the memory chunk.
    *
    * @return   the space available in the memory chunk.
    */
    size_t spaceAvailable()
    { 
        return (m_chunkSize - m_allocBytes); 
    }
    
private:

    MemChunk* m_pNext;
    char* m_pMem;
    size_t m_chunkSize;
    size_t m_allocBytes;
};

/**
* Variable-size memory pool.
*/
class MemPoolDyn 
{

public:
    
    /**
    * Constructor.
    */
    MemPoolDyn(size_t initSize = MemChunk::MC_DEFAULT_CHUNK_SIZE)
        : m_lstChunks(NULL)
    {
        expand(initSize);
    }
    
    /**
    * Destructor.
    */
    ~MemPoolDyn()
    {
        MemChunk* pChunk = m_lstChunks;
        while (pChunk) 
        {
            m_lstChunks = pChunk->nextChunk();
            delete pChunk;
            
            pChunk = m_lstChunks;
        }
    }
    
    /**
    * Allocates a memory of given size.
    *
    * @param    size the size of memory block to be allocated.
    *
    * @return   pointer to allocated memory block.
    */
    inline void* alloc(size_t size)
    {
        size_t space = m_lstChunks->spaceAvailable();
        if (space < size) 
        {
            expand(size);
        }
        return m_lstChunks->alloc(size);
    }

    /**
    * Frees (deallocates) a previously allocated memory block.
    *
    * @param    pointer to previously allocated memory block.
    */
    inline void free(void* pElem)
    {
        m_lstChunks->free(pElem);
    }

private:
    
    void expand(size_t expandSize)
    {
        m_lstChunks = new MemChunk(m_lstChunks, expandSize);
    }
    
    MemChunk* m_lstChunks;
};




#endif // #ifndef MemPool_h_included
