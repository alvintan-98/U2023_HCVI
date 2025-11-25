/*
 * Copyright (c) 1999-2004 Ed Dean
 * All Rights Reserved
 *
 * This software has been provided as part of an overall software project
 * to StepTech Inc. of Hopkington Mass and LTX of Westwood Mass through a software license.
 *
 * This copyright may not be removed or altered in any way.
 */

#include "Array.h"

#include <string>
#include <stdlib.h>
#include <assert.h>

#include <cstring>


// create;
Array::Array(unsigned int  elementSize,
	     const    void *elements,
	     unsigned int  initialElements,
	     const    void *defaultElement)
{
     Init();

     Configure(elementSize, 
	       elements, 
	       initialElements, 
	       defaultElement);

}

// copy;
Array::Array(const Array &array) : Dlink()
{
     Init();

     try
     {
	  *this = array;
     }
     catch(...)
     {
	  throw;
     }
}

// destroy;
Array::~Array()
{
     DeleteAll();
}

void         
Array::Configure(unsigned int  elementSize,
		 const    void *elements,
		 unsigned int  initialElements,
		 const    void *defaultElement)
{
     DeleteAll();

     m_elementSize = elementSize;
    
     try
     {
	  SetDefaultElement(defaultElement);
	  AddElements      (elements, initialElements);
     }
     catch(...)
     {
	  DeleteAll();
	  throw;
     }
}

void         
Array::Resize   (unsigned int elements)
{

     if (elements > m_numElements)
     {
	  try
	  {
	       AddElements((const void *)0,
			   m_numElements - elements);
	  }
	  catch(...)
	  {
	       throw;
	  }
     }
     else if (elements < m_numElements)
     {
	  if (elements)
	  {
	       if (m_elements)
	       {
		    // shrink;
		    unsigned char *n = 
			 (unsigned char *)realloc(m_elements,
						  elements * m_elementSize);
		    if (n)
		    {
			 m_elements    = n;
			 m_numElements = elements;
		    }
		    else
		    {
			 //AfxThrowMemoryException();
			 return;
		    }
	       }
	       else
	       {
		    // Add - we were at zero size;
		    try
		    {
			 AddElements((const void *)0,
				     elements);
		    }
		    catch(...)
		    {
			 throw;
		    }
	       }
	  }
	  else
	  {
	       // free going to zero;
	       if (m_elements)
	       {
		    free(m_elements);
		    m_elements    = (unsigned char *)0;
		    m_numElements = 0;
	       }
	       // else going to zero - we are at zero;
	  }
     }
     // else stay the same size - nothing to do;
}

// members;
void *       
Array::GetElement(unsigned int index) const
{
     if (index < m_numElements)
     {
	  return (void *)(m_elements + (index * m_elementSize));
     }
     return (void *)0;
}

void *
Array::AddElements(const    void *elements,
		   unsigned int  numElements)
{
     unsigned char *ret = (unsigned char *)0;

     if (numElements)
     {
	  if (m_elements)
	  {
	       unsigned char *ne = (unsigned char *) 
		    realloc(m_elements, 
			    (m_numElements + numElements) * m_elementSize);
	       if (!ne)
	       {
		    //AfxThrowMemoryException();
		    return (void *)0;
	       }
	       m_elements     = ne;
	  }
	  else
	  {
	       m_elements = (unsigned char *)
		    malloc(numElements * m_elementSize);
	       if (!m_elements)
	       {
		    m_numElements = 0;
		    //AfxThrowMemoryException();
		    return (void *)0;
	       }
	  }

	  ret = m_elements + (m_numElements * m_elementSize);

	  if (elements)
	  {
	       // copy new elements into the new space;
	       memcpy(m_elements + (m_numElements * m_elementSize),
		      elements,
		      numElements * m_elementSize);
	  }
	  else if (m_defaultElement)
	  {
	       // assign the default values;
	       unsigned int i;
	       for(i=0; i < numElements; i++)
	       {
		    memcpy(m_elements + ((m_numElements + i) * m_elementSize),
			   m_defaultElement,
			   m_elementSize);
	       }
	  }
	  else
	  {
	       // assign object default values;
	       memset(m_elements + (m_numElements * m_elementSize),
		      0,
		      numElements * m_elementSize);
	  }
	  m_numElements += numElements;
     }
     return (void *)ret;
}

unsigned int
Array::NumElements(void) const
{
     return m_numElements;
}

unsigned int
Array::ElementSize(void) const
{
     return m_elementSize;
}

void *        
Array::GetDefaultElement(void) const
{
     return m_defaultElement;
}

void *        
Array::SetDefaultElement(const void *defaultElement)
{
     if (!m_defaultElement && defaultElement)
     {
	  m_defaultElement = new unsigned char [m_elementSize];
	  memset(m_defaultElement, 0, m_elementSize);
     }
     if (defaultElement)
     {
	  memcpy(m_defaultElement, 
		 defaultElement, 
		 m_elementSize);
     }
     return (void *)m_defaultElement;
}

void 
Array::DeleteAll(void)
{
     if (m_defaultElement)
     {
	  delete m_defaultElement;
	  m_defaultElement = (unsigned char *)0;
     }
     if (m_elements)
     {
	  free(m_elements);
	  m_elements    = (unsigned char *)0;
	  m_numElements = 0;
     }
}

void *       
Array::operator[](unsigned int index) const
{
     return GetElement(index);
}
    
const Array &
Array::operator=(const Array &array)
{
	if (this == &array) return *this;
     DeleteAll();

     m_elementSize = array.m_elementSize;

     try
     {
	  SetDefaultElement(array.m_defaultElement);
	  AddElements(array.m_elements,
		      array.m_numElements);
     }
     catch(...)
     {
	  DeleteAll();
	  throw;
     }
     return *this;
}

#ifdef TEST_Array

int
main(int argc, char **argv)
{
     typedef struct
     {
	  unsigned int l;
	  unsigned char c;
     } Data;

     Data data[] = 
     {
	  { 55, 'a' },
	  { 66, 'b' }
     };

     Array a1;
     a1.Configure(sizeof(Data),
		  &data,
		  sizeof(data) / sizeof(Data));

     Data *dp;

     unsigned int i;
     for(i = 0; i < sizeof(data) / sizeof(Data); i++)
     {
	  dp = (Data *)a1[i];

	  if (dp->l != data[i].l) assert(0);
	  if (dp->c != data[i].c) assert(0);
     }

     dp = (Data *)a1.GetElement(i);
     if (dp) assert(0);

     a1.Resize(1);
     for(i = 0; i < a1.NumElements(); i++)
     {
	  dp = (Data *)a1[i];

	  if (dp->l != data[i].l) assert(0);
	  if (dp->c != data[i].c) assert(0);
     }

     dp = (Data *)a1.GetElement(i);
     if (dp) assert(0);

     a1.Resize(0);
     dp = (Data *)a1.GetElement(0);
     if (dp) assert(0);

     return 0;
}

#endif
