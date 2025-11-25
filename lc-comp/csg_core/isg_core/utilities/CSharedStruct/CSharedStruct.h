//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CSharedStruct_H__86467BA6_5AFA_11D3_863D_00A0244A9CA7__INCLUDED_)
#define AFX_CSharedStruct_H__86467BA6_5AFA_11D3_863D_00A0244A9CA7__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Aclapi.h"
#include <tchar.h>

template <class StructType>
class CSharedStruct
{
private:
   HANDLE m_hFileMapping;
   TCHAR  m_hSharedName[MAX_PATH];
   DWORD  m_dwMaxDataSize;
   StructType *m_pvData;

   BOOL m_bCreated;      

public:
   CSharedStruct();
   CSharedStruct(LPTSTR Name);
   ~CSharedStruct();

   VOID Release();
   BOOL Acquire(LPTSTR Name);

   StructType *operator->();
};


template <class StructType>
StructType *CSharedStruct<StructType>::operator->()
{
   return m_pvData;
}

template <class StructType>
CSharedStruct<StructType>::CSharedStruct()
{
   m_hFileMapping = NULL;
   m_pvData = NULL;
}

template <class StructType>
CSharedStruct<StructType>::~CSharedStruct()
{
   Release();
}


template <class StructType>
CSharedStruct<StructType>::CSharedStruct(LPTSTR Name)
{
   CSharedStruct();
   Acquire(Name);
}

template <class StructType>
VOID CSharedStruct<StructType>::Release()
{
   if (m_pvData)
   {
      UnmapViewOfFile(m_pvData);
      m_pvData = NULL;
   }

   if (m_hFileMapping)
   {
      CloseHandle(m_hFileMapping);
   }
}

template <class StructType>
BOOL CSharedStruct<StructType>::Acquire(LPTSTR Name)
{
   m_dwMaxDataSize = 0;
   m_hFileMapping = CreateFileMapping (INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, sizeof(StructType), Name);

   if (m_hFileMapping == NULL)
   {
      int err = GetLastError();
      return FALSE;
   }

   // OK, if we're the first person to create this
   // file mapping object
   // we want to clear the ACL, so
   // anyone else can access this object
   //
   // If we don't do this, and a service creates the file mapping
   // User processes won't be able to access it.

   // So, we set the DACL to NULL, which effectively
   // grants Everyone All Access

   // More complicated ACLs are left as an exercise for the reader
   // (because I sure as hell can't figure them out!)

   SetNamedSecurityInfo(Name, SE_KERNEL_OBJECT, DACL_SECURITY_INFORMATION, 0, 0, (PACL) NULL, NULL);

   m_dwMaxDataSize = sizeof(StructType);
   _tcsncpy(m_hSharedName, Name, MAX_PATH - 1);

   m_pvData = (StructType *) MapViewOfFile( m_hFileMapping, FILE_MAP_READ | FILE_MAP_WRITE, 0, 0, 0);

   if (m_pvData == NULL)
   {
      CloseHandle(m_hFileMapping);
      return FALSE;
   }

   return TRUE;
}


#endif
