
#ifndef ResultVector_H
#define ResultVector_H

/*======================================================================*
 |                                                                      |
 | Copyright (C) 2003, Credence Systems Corp.                           |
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


/*======================================================================*
 | Purpose:
 |     Lightweight template class to manage result vectors
 |     Objects must have a default constructor
 |
 *======================================================================*/

#include <stdio.h>

#include "RFTools/CSStatus.h"
#include "RFTools/CSTypes.h"

INTERNAL_USE_FILE

#define MUCH_TOO_BIG 256

template <class T> class ResultVector
{

public:

/*======================================================================*
    Default Constructor
 *======================================================================*/
    ResultVector
    (
        CSUInt32 initialLength = 4
    ) : m_count(0),
        m_ppT(0)
    {
        Resize(initialLength);
    }

/*======================================================================*
    Destructor
 *======================================================================*/
   ~ResultVector()
    {
        for (CSUInt32 i=0; i<m_count; i++)
        {
            delete m_ppT[i];
        }

        if (m_ppT != 0) delete[] m_ppT;
    }

/*======================================================================*
    array operator
    Returns: T& (for LHS of non-const objects)
 *======================================================================*/
    T& operator[]
    (
        CSUInt32 i
    )
    {
    
    // if they ask for this much, a bad thing is happening
    
        if (i > MUCH_TOO_BIG)
        {
            CSChar error[512];
            sprintf(error, "Subscript [%lu] is much too big (> %d)",
                i, MUCH_TOO_BIG);
            throw new CSStatus(CS_INVALID_VALUE, error, "");
        }

    // if they ask for beyond what we have, resize

        if (i >= m_count)
        {
            Resize(i+1);
        }

        return *m_ppT[i];
    }

private:

    CSUInt32    m_count;
    T**         m_ppT;

/*======================================================================*
    Resize the result array
 *======================================================================*/
    void Resize
    (
        CSUInt32 newSize
    )
    {
        if (newSize > m_count)
        {
        
        // get a new array of pointers
        
            T** ppNewData = new T*[newSize];

        // if there was an old one, copy its pointers
        // this way it is not a deep copy
        
            if (m_ppT != 0)
            {
                memcpy(ppNewData, m_ppT, m_count*sizeof(T*));
                delete[] m_ppT;
            }
            
            m_ppT = ppNewData;

        // create the new objects (past the end of the old size)
        
            for (CSUInt32 i=m_count; i<newSize; i++)
            {   
                m_ppT[i] = new T;
            }
        
        // save the new count
        
            m_count = newSize;
        }
    }
};

#endif   // ifndef ResultVector_H

