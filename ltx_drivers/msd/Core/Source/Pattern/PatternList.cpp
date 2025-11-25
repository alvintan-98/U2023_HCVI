//*****************************************************************************
//            Copyright(C) 2000 StepTech Inc.                                 *
//            All Rights Reserved                                             *
//*****************************************************************************

#include "PatternList.h"
#include <new>

// define member functions for PatternFile class 

PatternFile::PatternFile ()
{
     Init();
}

PatternFile::PatternFile (const char *name, Pattern *pattern, bool noDelete)
{
     Init();

     m_pattern  = pattern;
     m_name     = name;
     m_fullName = "";
     m_noDelete = noDelete;
}


PatternFile::PatternFile (const char *name, const char *fullName, Pattern *pattern, bool noDelete)
{
     Init();

     m_pattern  = pattern;
     m_name     = name;
     m_fullName = fullName;
     m_noDelete = noDelete;
}

void PatternFile::InitFromSharedMemory(const PatternFileData& pfd)
{
	SetName(pfd.patternFileName);
	SetFullName(pfd.fullPatternFileName);
	SetID(pfd.patternFileID);
	SetLVMBase(pfd.patternLVMBase);
	SetSVMBase(pfd.patternSVMBase);
	SetLVMNumVectors(pfd.lvmNumVectors);
	SetSVMNumVectors(pfd.svmNumVectors);
	SetParallelMode(pfd.patternParallelMode);
	SetLoadMode(pfd.loadMode);
	SetRevision(pfd.revisionNumber);
}

void PatternFile::WriteToSharedMemory(PatternFileData& pfd)
{
     pfd.patternSVMBase = GetSVMBase();
     pfd.patternLVMBase = GetLVMBase();
	 pfd.svmNumVectors = GetSVMNumVectors();
	 pfd.lvmNumVectors = GetLVMNumVectors();

     pfd.patternParallelMode = GetParallelMode();

	 strncpy(pfd.patternFileName, GetName(), MAX_NAME_SIZE);
	 pfd.patternFileName[MAX_NAME_SIZE-1] = '\0';
	
     strncpy(pfd.fullPatternFileName, GetFullName(), MAX_NAME_SIZE);
	 pfd.fullPatternFileName[MAX_NAME_SIZE-1] = '\0';
}

PatternFile::PatternFile (const PatternFile &ppf) : Dlink()
{
     Init();

     if (ppf.m_pattern)
     {
	  m_pattern = new Pattern(*ppf.m_pattern);
	  m_noDelete = 0;
     }
     m_name    = ppf.m_name;
     m_fullName= ppf.m_fullName;
     m_SVMBase = ppf.m_SVMBase;
     m_LVMBase = ppf.m_LVMBase;
     m_parallel_mode = ppf.m_parallel_mode;
}

PatternFile::~PatternFile()
{
     if (m_pattern && !m_noDelete)
	  delete m_pattern;
     m_pattern = (Pattern *)0;
     m_noDelete = 0;
}

Pattern *
PatternFile::GetPattern(void) const
{
     return m_pattern;
}


const char      *
PatternFile::GetName(void) const
{
     return m_name.c_str();
}

const char      *
PatternFile::GetFullName(void) const
{
     return m_fullName.c_str();
}

void
PatternFile::SetName(const char *name) 
{
     // copy the name
     m_name = name;
}

void
PatternFile::SetFullName(const char *name) 
{
     // copy the name
     m_fullName = name;
}


PatternFileID  PatternFile::GetID(void) const
{
     return m_patternID;
}

void PatternFile::SetID(PatternFileID id)
{
     m_patternID = id;
}


void PatternFile::SetRevision(RevisionNumber rev)
{
     m_revisionNumber = rev;
}

void 
PatternFile::SetLVMBase (unsigned int addr)
{
     m_LVMBase = addr;
}

unsigned int  
PatternFile::GetLVMBase (void) const
{
     return m_LVMBase;
}

void 
PatternFile::SetSVMBase (unsigned int addr)
{
     m_SVMBase = addr;

}

unsigned int  
PatternFile::GetSVMBase (void) const
{
     return m_SVMBase;
}

// define member functions for PatternList class 
PatternList::PatternList(BOOL useSharedMem, int cage) : m_cage(cage)
{
     Init();

     if (useSharedMem)
	  InitFromSharedMemory(m_cage);
}

PatternList::PatternList(const PatternList &ptl)
{
     Init();

     *this = ptl;
}

void PatternList::Init(void) 
{
     m_curPatternFile   = (PatternFile *)0;
     m_PatternList      = (PatternFile *)0;
     m_sharedData = (SharedPatternList *)0;
}

void PatternList::CreateSharedPatternListData()
{
	try {
		m_sharedData = new SharedPatternList(m_cage);
	}
	catch (std::bad_alloc const&) {
		// TO DO: provide some error message
		m_sharedData = NULL;
	}
}

PatternFile* PatternList::CreatePatternFile(const PatternFileData* pfd)
{
	PatternFile* pf = new PatternFile();
	if (pfd)
		pf->InitFromSharedMemory(*pfd);
	return pf;
}

void PatternList::InitFromSharedMemory(int cage) 
{
     if (m_sharedData) {
	  delete m_sharedData;
	  m_sharedData = NULL;
     }

     m_cage = cage;

     PatternFile *patternFile = m_PatternList;
     while(patternFile)
     {
	  PatternFile *n=(PatternFile *)patternFile->Next();
	  delete patternFile;
	  patternFile = n;
     }
     m_PatternList = NULL;

     if (!m_sharedData)
		 CreateSharedPatternListData();

     if (!m_sharedData) 
	  return;

     PatternFile *pf;
     const PatternFileData *pfd;
     for (int i = 0; i < m_sharedData->PatternFileCount(); i++) {
	  pfd = m_sharedData->GetPatternData(i);
	  pf = CreatePatternFile(pfd);
//	  pf = new PatternFile(pfd);

	  AddPatternFile(pf, FALSE);
     }

     pfd = m_sharedData->CurPatternData();
     if (pfd)
	  m_curPatternFile = IntFindPatternFile(pfd->patternFileName);
     else
	  m_curPatternFile = NULL;
}

PatternList::~PatternList()
{ 
     PatternFile *patternFile = m_PatternList;
     while(patternFile)
     {
	  PatternFile *n=(PatternFile *)patternFile->Next();
	  delete patternFile;
	  patternFile = n;
     }

     m_PatternList = (PatternFile *)0;

     if (m_sharedData)
	  delete m_sharedData;
}


const PatternFile*
PatternList::GetAtPatternFile(const unsigned int index) const
{
     if (m_PatternList) 
	  return (const PatternFile *) m_PatternList->GetAt(index);
     return (const PatternFile *)0;
}

const unsigned int      
PatternList::NumPatternFiles(void) const
{ 
     if (m_PatternList) 
     {
	  return m_PatternList->Num();
     }
     return 0;
}

const PatternFile  *
PatternList::FirstPatternFile(void) const
{
     return m_PatternList;
}

const PatternFile  *
PatternList::CurPatternFile(void) const
{
     return m_curPatternFile;
}

const PatternFile *
PatternList::FindPatternFile(const char *name) const
{ 
     return IntFindPatternFile(name);
}

PatternFile *
PatternList::IntFindPatternFile(const char *name) const
{ 
     if (!name || !(*name))
         return (PatternFile *)0;
     
	  PatternFile *patternFile = m_PatternList;
	 while(patternFile) {
	       if (_stricmp(patternFile->GetName(), name) == 0)
		    return patternFile;
	       patternFile = (PatternFile *)patternFile->Next();
	  }
     
     patternFile = m_PatternList;
     while(patternFile) {
         if (_stricmp(patternFile->GetFullName(), name) == 0)
             return patternFile;
         patternFile = (PatternFile *)patternFile->Next();
     }

     string s(name);
     if (string::npos == s.find(DEFAULT_PATTERN_OBJ_EXT)) {
         s += DEFAULT_PATTERN_OBJ_EXT;
         patternFile = m_PatternList;
         while(patternFile) {
             if (_stricmp(patternFile->GetFullName(), s.c_str()) == 0)
                 return patternFile;
             patternFile = (PatternFile *)patternFile->Next();
         }
     }

     return (PatternFile *)0;
}

const bool
PatternList::CurPatternFile(const char *patternName)             
{   
    if (!patternName) {
        m_curPatternFile = (PatternFile *)0;
        if (m_sharedData) 
             m_sharedData->SetCurrentPattern((PatternFileID)0);

        return true;
    }
    else {
        PatternFile *ptFile = (PatternFile*)FindPatternFile (patternName);

        if (ptFile) {
            m_curPatternFile = ptFile;
            if (m_sharedData) 
                m_sharedData->SetCurrentPattern(ptFile->GetID());

            return true;
        }
        else 
            return false;
    }
}


void
PatternList::AddPatternFile(PatternFile *patternFile, BOOL addToShared)
{ 
	if (m_PatternList)
		m_PatternList->Add((Dlink *)patternFile);
	else
		m_curPatternFile = m_PatternList = patternFile;

	if (addToShared && m_sharedData && patternFile->GetID() == 0) {
		const PatternFileData* p = m_sharedData->GetPatternData(patternFile->GetName());
		if (!p)
			p = m_sharedData->AddPatternFile(patternFile);

		if (p) {
			patternFile->SetID(p->patternFileID);
			patternFile->SetRevision(p->revisionNumber);
		}

		if (m_curPatternFile == patternFile)
			m_sharedData->SetCurrentPattern(patternFile->GetID());
	}

	AfterAddPatternFile(patternFile, addToShared);
}

void
PatternList::DeletePatternFile(const char *name, BOOL deleteFromShared)
{ 
     PatternFile *patternFile = (PatternFile *)FindPatternFile(name);
     if (patternFile) {
      BeforeRemovePatternFile(patternFile, deleteFromShared);

	  if ( m_PatternList == patternFile )
	       m_PatternList = (PatternFile *)(patternFile->Next ());
	  if ( m_curPatternFile == patternFile) {
	       m_curPatternFile = m_PatternList;
	       if (m_sharedData) {
		    if (m_curPatternFile)
			 m_sharedData->SetCurrentPattern(m_curPatternFile->GetID());
		    else
			 m_sharedData->SetCurrentPattern((PatternFileID) 0);
	       }
	  }
		
	  if (m_sharedData && deleteFromShared)
	       m_sharedData->DeletePatternFile(patternFile->GetID());

      delete patternFile;  
     }
}
void PatternList::AfterAddPatternFile(PatternFile *, BOOL )
{

}

void PatternList::BeforeRemovePatternFile(PatternFile *, BOOL )
{

}

const PatternList &
PatternList::operator=(const PatternList &ptl)
{
	if (this==&ptl) return *this;
     if (m_sharedData) {
	  delete m_sharedData;
	  m_sharedData = NULL;
     }

     PatternFile *patternFile = m_PatternList;
     while(patternFile)
     {
	  PatternFile *n=(PatternFile *)patternFile->Next();
	  delete patternFile;
	  patternFile = n;
     }
     m_PatternList = (PatternFile *)0;
     patternFile = ptl.m_PatternList;
     while(patternFile)
     {
	  AddPatternFile(new PatternFile(*patternFile));
	  patternFile = (PatternFile *)patternFile->Next();
     }

     if (ptl.m_sharedData)
		 CreateSharedPatternListData();

     return *this;
}

#ifdef TEST_PatternList

int
main(int argc, char **argv)
{
     char *lines1[] = 
     {
	  { ".chmap Data    = {1..8}"                 },
	  { ".chmap Address = {9..16}"                },
	  { ".chmap IO      = {17}"                   },
	  { ".extern begin"                           },
	  { ".pattern VectorDataTest1 Data Address IO" },
	  { "begin:"                                  },
	  { "       lcnt 10          Cx5  Dx5     T A1=shift"  }, //0;
	  { "                        Cx5  Dx5     S"  }, //1;
	  { "       jmp end          Cx5  Dx5     S"  }, //2;
	  { "end:"                                    }, 
	  { "endl:  endl begin       CxA  DxA     1"  }, //3;
	  { ".scan scan1"},
	  { " 1 2 3 4" },
	  { "10HL" },
	  {" - - - -" },
	  { "MVT0" },
	  { ".scan scan2" },
	  { " 1 2 3 4" },
	  { "10HL" },
	  { " - - - -" },
	  { "MVT0" },
	  { (char *)0 },
     };

     SourceFile    sf1;
     unsigned int line;
     string eva = "none";

     for (line = 0; lines1[line]; line++)
     {
	  sf1.AddSourceLine(lines1[line], line+1);
     }

     MsgList ml;
     Pattern *p1      = new Pattern(&sf1, eva.c_str(), true, &ml);

     PatternList *pl = new PatternList();
     const char *pname = "A Pattern";

     pl->AddPatternFile(new PatternFile(pname, p1));

     const PatternFile *pf;

     pf = pl->FindPatternFile(pname);
     if (!pf) return 1;
     if (pf->GetPattern() != p1) return 1;

     // all pattern memory stuff should now be cleaned up
     delete pl;
     return 0;
}


#endif
