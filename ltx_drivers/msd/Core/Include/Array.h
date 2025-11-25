/*
 * Copyright (c) 1999-2004 Ed Dean
 * All Rights Reserved
 *
 * This software has been provided as part of an overall software project
 * to StepTech Inc. of Hopkington Mass and LTX of Westwood Mass through a software license.
 *
 * This copyright may not be removed or altered in any way.
 */

#ifndef __Array_h__
#define __Array_h__

#include "Dlink.h"

class ClassUtilsExport Array : public Dlink
{
 public:

     // create;
     Array(unsigned int  elementSize     = 0,
	   const    void *elements        = (const void *)0,
	   unsigned int  initialElements = 0,
	   const    void *defaultElement  = (const void *)0);

     // copy;
     Array(const Array &array);

     // destroy;
     ~Array();

     // delayed constructor
     void         Configure(unsigned int  elementSize     = 0,
			    const    void *elements        = (const void *)0,
			    unsigned int  initialElements = 0,
			    const    void *defaultElement  = (const void *)0);


     void         Resize   (unsigned int elements);

     // members;
     void *       GetElement (unsigned int  index) const;
     void *       AddElements(const    void *elements    = (const void *)0,
			      unsigned int  numElements = 1);

     unsigned int NumElements(void)       const;
     unsigned int ElementSize(void)       const;

     void *        GetDefaultElement  (void) const;
     void *        SetDefaultElement  (const void *defaultElement);
     void DeleteAll(void);

     void *       operator[](unsigned int index) const;
     const Array &operator=(const Array &array);


 protected:


 private:

     void Init(void) { m_elements       = (unsigned char *)0; 
     m_defaultElement = (unsigned char *)0; 
     m_elementSize    = sizeof(unsigned int);
     m_numElements    = 0;
     }

     unsigned char *m_elements;
     unsigned char *m_defaultElement;
     unsigned int  m_elementSize;
     unsigned int  m_numElements;
};

#endif
