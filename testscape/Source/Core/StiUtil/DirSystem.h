/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// Win32 Registry helper class.  This class is just a wrapper around the 
// Win32 registry API calls.  Makes it a bit more convient.
//---------------------------------------------------------------------------

#ifndef DirTreeSystem_H
#define DirTreeSystem_H

enum
{
	DRT_DIRCLOSED = 0,
	DRT_DIROPEN,
	DRT_DRIVE,
	DRT_FLOPPY,
	DRT_CDDRIVE,
	DRT_NETDRIVE,
	DRT_NODRIVE,
	DRT_MYCOMP,
	DRT_NETWORK

};

typedef struct
{
	CString Name;
	int     Type;
	CString Label;
} DirTreeDriveType;

class DirTreeSystem
{
public:
	DirTreeSystem(); 
	~DirTreeSystem();

	void LoadDrives ();
	int GetNumberOfDrives () const {return DriveCount;}
	const CString & GetDriveName  (const int drive) const { ASSERT(drive<DriveCount); return Drives[drive].Name; }
	const int       GetDriveType  (const int drive) const { ASSERT(drive<DriveCount); return Drives[drive].Type; }
	const int       GetDriveType  (const char drive) const;
	const CString & GetDriveLabel (const int drive) const { ASSERT(drive<DriveCount); return Drives[drive].Label;}

	void LoadNetResources ();
	int GetNumberOfNodes () const {return NetCount;}
	const NETRESOURCE * GetNodeResource (const CString & entry) const;
	const NETRESOURCE * GetNodeResource (const int index) const { ASSERT(index<NetCount); return &NetNodes[index];}

private:
	int DriveCount;
	DirTreeDriveType Drives[32];
	NETRESOURCE NetNodes[1024]; // OverKill
	int NetCount;
};

#endif
