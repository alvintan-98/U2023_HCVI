/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// Win32 Registry helper class.  This class is just a wrapper around the 
// Win32 registry API calls.  Makes it a bit more convient.
//---------------------------------------------------------------------------

#include "stdafx.h"
#include "DirSystem.h"

//---------------------------------------------------------------------------
// Registry helper functions.
//---------------------------------------------------------------------------

void DirTreeSystem::LoadDrives ()
{
	int i;
	DirTreeDriveType parse[26];

	for (i=0; i<26; i++)
		parse[i].Name.Empty ();

	HKEY m_hKeyReg;

	if ( ::RegOpenKeyEx( HKEY_CURRENT_USER, "Network", 0, KEY_READ, &m_hKeyReg ) == ERROR_SUCCESS )
	{
		DWORD numberOfValues;
		DWORD numberOfKeys;
		DWORD maxSubKeyLength;
		DWORD maxValueNameLength;
		DWORD maxValueLength;
		FILETIME lastWritten;

		if ( ::RegQueryInfoKey(m_hKeyReg, NULL, NULL, NULL,
			&numberOfKeys, &maxSubKeyLength, NULL, 
			&numberOfValues, &maxValueNameLength, &maxValueLength, 
			NULL, NULL) == ERROR_SUCCESS ) 
		{
			char *keyNameBuffer = new char[maxSubKeyLength + 1];

			for (i = 0; i < (int) numberOfKeys; i++)
			{
				DWORD keyNameSize = maxSubKeyLength + 1;
				if (::RegEnumKeyEx(m_hKeyReg, i, keyNameBuffer, &keyNameSize, NULL, NULL, NULL, &lastWritten ) != ERROR_SUCCESS)
					continue;

				int index = toupper(keyNameBuffer[0])-'A';

				parse[index].Name.Format ("%c:\\", index+'A');
			}

			delete keyNameBuffer;
			::RegCloseKey( m_hKeyReg );

			for ( i = 0; i < 26; i++ )
			{
				if ( parse[i].Name.IsEmpty () )
					continue;

				CString path;
				path.Format ("Network\\%c", i+'A');

				if ( ::RegOpenKeyEx( HKEY_CURRENT_USER, path, 0, KEY_READ, &m_hKeyReg ) == ERROR_SUCCESS )
				{
					DWORD dwType;
					unsigned char pszValue[4096];
					DWORD plVal = 4096;

					if ( ::RegQueryValueEx( m_hKeyReg, "RemotePath", NULL, &dwType, pszValue, &plVal ) == ERROR_SUCCESS )
					{
						pszValue[plVal] = '\0';
						parse[i].Label = pszValue;
					}
					else
						parse[i].Label.Empty ();

					::RegCloseKey( m_hKeyReg );
				}

				parse[i].Type = DRT_NODRIVE;
			}
		}
	}

	TCHAR * driveBuffer; 
	DWORD driveBufSize = GetLogicalDriveStrings(0, NULL);

	driveBuffer = new TCHAR[driveBufSize];
	LPTSTR lpszDrives = driveBuffer;

	DWORD dbs = GetLogicalDriveStrings(driveBufSize, lpszDrives);
	if ( dbs <= driveBufSize && lpszDrives[0] != '\0' )
	{
		TCHAR tchBuffer2[1024]; 
		LPTSTR lpszNewDir = tchBuffer2; 

		UINT errMode = SetErrorMode (SEM_FAILCRITICALERRORS);

		while (lpszDrives[0] != '\0')
		{
			UINT drType = ::GetDriveType (lpszDrives);
			int index = toupper(lpszDrives[0])-'A';

			parse[index].Name.Format ("%c:\\", index+'A');
			switch (drType)
			{
			case DRIVE_REMOVABLE:
				parse[index].Type = DRT_FLOPPY;
				parse[index].Label = "Removable Media";
				break;

			case DRIVE_CDROM:
				parse[index].Type = DRT_CDDRIVE;
				if ( !GetVolumeInformation (lpszDrives, lpszNewDir, 1024, NULL, NULL, NULL, NULL, 0 ) )
					parse[index].Label = "Removable Media";
				else
					parse[index].Label = lpszNewDir;
				break;

			case DRIVE_FIXED:
				parse[index].Type = DRT_DRIVE;
				if ( !GetVolumeInformation (lpszDrives, lpszNewDir, 1024, NULL, NULL, NULL, NULL, 0 ) )
					parse[index].Label = "Local Drive";
				else if ( lpszNewDir[0] == '\0' )
					parse[index].Label = "Local Drive";
				else
					parse[index].Label = lpszNewDir;
				break;

			case DRIVE_REMOTE:
				parse[index].Type = DRT_NETDRIVE;
			}

			while (lpszDrives[0] != '\0') lpszDrives++;
			lpszDrives++;
		}

		SetErrorMode (errMode);
	}

	DriveCount = 0;
	for (i=0; i<26; i++)
	{
		if ( !parse[i].Name.IsEmpty () )
		{
			Drives[DriveCount].Name  = parse[i].Name;
			Drives[DriveCount].Type  = parse[i].Type;
			Drives[DriveCount].Label = parse[i].Label;
			DriveCount++;
		}
	}	
}

DirTreeSystem::DirTreeSystem()
{
	DriveCount=0;
}

DirTreeSystem::~DirTreeSystem() 
{
}

const int DirTreeSystem::GetDriveType (const char drive) const
{
	int i;
	for (i=0; i < DriveCount; i++ )
		if ( toupper(Drives[i].Name [0]) == toupper (drive) )
			return Drives[i].Type;

	return DRT_NODRIVE;
}

void DirTreeSystem::LoadNetResources ()
{
	DWORD dwResult, dwResultEnum;
	HANDLE hEnum;
	DWORD cbBuffer = 16384;      // 16K is a good size
	DWORD cEntries = -1;         // enumerate all possible entries
	LPNETRESOURCE lpnrLocal;     // pointer to enumerated structures
	DWORD i;

	NetCount = 0;

	if ( WNetOpenEnum(RESOURCE_CONTEXT, RESOURCETYPE_DISK, 0, NULL, &hEnum) != NO_ERROR )
		return;

	lpnrLocal = (LPNETRESOURCE) GlobalAlloc(GPTR, cbBuffer);
	if (lpnrLocal == NULL) 
		return;
  
	do
	{  
		ZeroMemory(lpnrLocal, cbBuffer);

		dwResultEnum = WNetEnumResource(hEnum,      // resource handle
										&cEntries,  // defined locally as -1
										lpnrLocal,  // LPNETRESOURCE
										&cbBuffer); // buffer size

		if (dwResultEnum == NO_ERROR)
		{
			for(i = 0; i < cEntries; i++)
			{
				CString nName = lpnrLocal[i].lpRemoteName;

				if (nName.IsEmpty())
					continue;

				NetNodes[NetCount] = lpnrLocal[i];
				NetNodes[NetCount].lpLocalName = _strdup (lpnrLocal[i].lpLocalName);
				NetNodes[NetCount].lpRemoteName = _strdup (lpnrLocal[i].lpRemoteName);
				NetNodes[NetCount].lpComment = _strdup (lpnrLocal[i].lpComment);
				NetNodes[NetCount].lpProvider = _strdup (lpnrLocal[i].lpProvider);

				NetCount++;
			}
		}
		else if (dwResultEnum != ERROR_NO_MORE_ITEMS)
			return;
	}
	while(dwResultEnum != ERROR_NO_MORE_ITEMS);

	GlobalFree((HGLOBAL)lpnrLocal);
	dwResult = WNetCloseEnum(hEnum);
	return;
}

const NETRESOURCE * DirTreeSystem::GetNodeResource (const CString & entry) const
{
	CString nName = "\\\\"+entry;

	int space = nName.Find (' ');

	if ( space > 0 )
		nName = nName.Left (space);

	for (int i = 0; i < NetCount; i++)
		if (!nName.CompareNoCase (NetNodes[i].lpRemoteName))
			return &(NetNodes[i]);

	return NULL;
}
