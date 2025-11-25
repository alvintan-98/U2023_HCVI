/*
 * Copyright (c) 1999-2004 Ed Dean
 * All Rights Reserved
 *
 * This software has been provided as part of an overall software project
 * to StepTech Inc. of Hopkington Mass and LTX of Westwood Mass through a software license.
 *
 * This copyright may not be removed or altered in any way.
 */

#ifndef __FuncApiImpl_h__
#define __FuncApiImpl_h__

#include "CritSec.h"
#include "TypedValue.h"

#include <vector>
#include <string>
#include <assert.h>

#ifdef WS6
using std::string;
using std::vector;
#else
using namespace std;
#endif


template <class T> class ObjectList : public CriticalSection
{
 public:

     ObjectList()  { Init(); }
     ~ObjectList() { RemoveAll(); }

     signed int NumActiveObjs(void)
	  {
	       signed int ret = 0;

	       Enter();
	       if (m_objList.size())
	       {
		    typename vector<T *>::iterator p;
		    p = m_objList.begin();
		    do
		    {
			 if (p && *p)
			 {
			      ret++;
			 }
			 p++;
		    } while (p != m_objList.end());
	       }
	       Leave();

	       return ret;
	  }

     unsigned int NumObjs(void)
	  {
	       unsigned int ret = 0;

	       Enter();
	       ret = m_objList.size();
	       Leave();

	       return ret;
	  }

     T* GetObj(signed int n)
	  {
	       T *obj = (T *)0;

	       Enter();
	       if ((n >= 0) && ((unsigned int)n < m_objList.size()))
	       {
		    obj = m_objList[n];
	       }
	       Leave();
	       return obj;
	  }

     T* GetObjAndLock(signed int n)
	  {
	       T *obj = (T *)0;

	       Enter();
	       if (n >= 0 && n < m_objList.size())
	       {
		    T *obj = m_objList[n];
		    if (obj)
		    { 
			 obj->Enter();
		    }
	       }
	       Leave();
	       return obj;
	  }

     void UnLock(signed int n)
	  {
	       T *obj = (T *)0;

	       Enter();
	       if (n >= 0 && n < m_objList.size())
	       {
		    T *obj = m_objList[n];
		    if (obj)
		    { 
			 obj->Leave();
		    }
	       }
	       Leave();
	  }

     signed int AddObj(T *obj)
	  {
	       signed int ret = -1;
	       Enter();
	       m_objList.push_back(obj);
	       ret = m_objList.size() - 1;
	       Leave();
	       return ret;
	  }

     signed int RemoveObj(signed int n)
	  {
	       signed int ret = -1;
	       Enter();
	       if (n >= 0 && m_objList.size())
	       {
		    typename vector<T *>::iterator p;
		    p = m_objList.begin();

		    signed int i = 0;
		    while (i < n && p != m_objList.end() ) 
		    {
			 i++;
			 p++; 
		    }
		    if (i == n && *p)
		    {
			 *p = (T *)0;
			 ret = 0;
		    }
	       }
	       Leave();
	       return ret;
	  }

     void RemoveAll(void)
	  {
	       Enter();
	       if (m_objList.size())
	       {
		    typename vector<T *>::iterator p;

		    p = m_objList.begin();
		    while (p != m_objList.end())
		    {
			 if (*p)
			 {
			      delete *p;
			      *p = (T *)0;
			 }
			 p++;
		    } 
		    m_objList.clear();
	       }
	       Leave();
	  }

 private:

     void Init(void) {;}

     vector<T *> m_objList;
};

#endif

