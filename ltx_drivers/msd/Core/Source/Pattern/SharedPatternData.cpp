//*****************************************************************************
//            Copyright(C) 2000 StepTech Inc.                                 *
//            All Rights Reserved                                             *
//*****************************************************************************

#include "PatternList.h"
#include <new>

char* SharedPatternListBase::m_start = NULL;
// define member functions for SharedPatternList class 

SharedPatternListBase::SharedPatternListBase () : m_curPatternRec(NULL)
{

}

SharedPatternListBase::~SharedPatternListBase ()
{

}

const PatternFileData* SharedPatternListBase::CurPatternData () const
{
    if (m_curPatternRec && m_curPatternRec->patternFileID) 
        return GetPatternData(m_curPatternRec->patternFileID);
    else
        return NULL;
}

RevisionNumber SharedPatternListBase::CurPatternRevision(void) const
{
	if (!m_start) 
		return 0;
	else
		return m_curPatternRec->revisionNumber;
}

PatternFileID SharedPatternListBase::CurPatternFileID(void) const
{
	if (!m_start) 
		return 0;
	else
		return m_curPatternRec->patternFileID;
}

const PatternFileData* SharedPatternListBase::SetCurrentPattern (const char *name)
{
	if (!m_start) 
		return NULL;

	PatternFileData* p = GetPatternData(name);
	if (p) {
		m_curPatternRec->patternFileID = p->patternFileID;
		m_curPatternRec->revisionNumber = p->revisionNumber;
	}
	else {
		m_curPatternRec->patternFileID = 0;
		m_curPatternRec->revisionNumber = 0;
	}

	return p;
}

const PatternFileData* SharedPatternListBase::SetCurrentPattern (const PatternFileID patternFileID)
{
	if (!m_start) 
		return NULL;

	PatternFileData* p = GetPatternData(patternFileID);

	if (p) {
		m_curPatternRec->patternFileID = p->patternFileID;
		m_curPatternRec->revisionNumber = p->revisionNumber;
	}
	else {
		m_curPatternRec->patternFileID = 0;
		m_curPatternRec->revisionNumber = 0;
	}

	return p;
}

const PatternFileData* SharedPatternListBase::SetPatternChanged (const char *name, unsigned int oldRevision)
{
	if (!m_start) 
		return NULL;

	PatternFileData* p = GetPatternData(name);
	if (p && p->revisionNumber == oldRevision) {
		p->revisionNumber++;
		if (p->patternFileID == m_curPatternRec->patternFileID)
			m_curPatternRec->revisionNumber = p->revisionNumber;
	}
	else 
		p = NULL;

	return p;
}

const PatternFileData* SharedPatternListBase::SetPatternChanged (const PatternFileID patternFileID, 
							     RevisionNumber oldRevision)
{
	if (!m_start) 
		return NULL;

	PatternFileData* p = GetPatternData(patternFileID);
	if (p && p->revisionNumber == oldRevision) {
		p->revisionNumber++;
		if (p->patternFileID == m_curPatternRec->patternFileID)
			m_curPatternRec->revisionNumber = p->revisionNumber;
	}
	else 
		p = NULL;

	return p;
}

PatternFileData* SharedPatternListBase::AddPatternFile (PatternFile* pf)
{
     if (!m_start || !pf) 
	  return NULL;

	 if (strlen(pf->GetName()) >= MAX_NAME_SIZE)
	  return NULL;

     if (strlen(pf->GetFullName()) >= MAX_NAME_SIZE)
	  return NULL;

     PatternFileData* pfd = GetNextFileData();
     if (!pfd)
	  return NULL;

     pfd->patternFileID = GetNextID();

	 pf->WriteToSharedMemory(*pfd);
	
	 return pfd;
}

void  SharedPatternListBase::DoDeletePatternFile  (PatternFileData* p)
{
	if (!p)
		return;

	if (!m_start) 
		return;

    unsigned int pfdSize = GetPatternFileDataSize();
    char* availableSpaceStart = (char*) GetNextFileData();  
	PatternFileData* lastData = (PatternFileData*)(availableSpaceStart - pfdSize);

	if (p->patternFileID == m_curPatternRec->patternFileID) {
		m_curPatternRec->patternFileID = 0;
		m_curPatternRec->revisionNumber = 0;
	}

	if (p < lastData) 
		memcpy(p, lastData, pfdSize);

	memset(lastData, 0, pfdSize);
}

void  SharedPatternListBase::DeletePatternFile  (const char *name)
{
	if (!m_start) 
		return ;

	PatternFileData* p = GetPatternData(name);
	if (p)
		DoDeletePatternFile(p);
}

void  SharedPatternListBase::DeletePatternFile  (const unsigned int patternFileID)
{
	if (!m_start) 
		return ;

	PatternFileData* p = GetPatternData(patternFileID);
	if (p) 
		DoDeletePatternFile(p);
}

BOOL  SharedPatternListBase::PatternChanged (const char *name, RevisionNumber oldRevision)
{
     PatternFileData* p = GetPatternData(name);
     return (p && p->revisionNumber != oldRevision);
}

BOOL  SharedPatternListBase::PatternChanged (const PatternFileID patternFileID, 
					 RevisionNumber oldRevision)
{
     PatternFileData* p = GetPatternData(patternFileID);
     return (p && p->revisionNumber != oldRevision);
}


//////////////////////////////////////////////////////////////////////////////////////
/////////  SharedPatternList
//////////////////////////////////////////////////////////////////////////////////////

int SharedPatternList::m_cageCount = 1;

void SharedPatternList::SetSharedMemoryPtr(void *ptr)
{
     m_start = (char *)ptr;
}

void SharedPatternList::SetNumberOfCages(int num)
{
     m_cageCount = num;
}

int SharedPatternList::GetSharedMemorySize(void)
{
     return sizeof(RevisionNumber) + sizeof(PatternFileID) + 
	  sizeof(CurPatternRec) * m_cageCount +
	  sizeof(PatternFileData) * (MAX_PATTERN_COUNT+1) * m_cageCount; // one element is reserved for terminating 0
}

SharedPatternList::SharedPatternList (int cage) : SharedPatternListBase(), m_cage(cage)
{
     if (!m_start) 
	  return;

     m_revisionNumber = (RevisionNumber*) m_start;
     m_nextID = (PatternFileID*) (m_start + sizeof(RevisionNumber));
     m_curPatternRec = (CurPatternRec*)(m_start + sizeof(RevisionNumber) + sizeof(PatternFileID)) + m_cage;
     m_patternFileData = (PatternFileData*) (m_start + sizeof(RevisionNumber) + sizeof(PatternFileID) + 
					     sizeof(CurPatternRec)*m_cageCount) + (MAX_PATTERN_COUNT + 1)*m_cage; // one element is reserved for terminating 0
}

SharedPatternList::~SharedPatternList ()
{

}

PatternFileData* SharedPatternList::GetNextFileData()
{
     PatternFileData *pfd = m_patternFileData;
     while (pfd->patternFileID && pfd - m_patternFileData < MAX_PATTERN_COUNT - 1)
	  pfd++;

     if (pfd->patternFileID)
	  return NULL; // no more space available
     else
	  return pfd;
}

PatternFileData* SharedPatternList::GetPatternData (const char *name)
{
	if (!m_start || name == NULL || '\0' == *name) 
		return NULL;

	PatternFileData* p;
	for (p = m_patternFileData; p ->patternFileID; p++) {
		if (!strcmp(name, p->patternFileName))
			return p;
	}

	return NULL;
}

PatternFileData* SharedPatternList::GetPatternData (const PatternFileID patternFileID)
{
	if (!m_start || !patternFileID) 
		return NULL;

	PatternFileData* p;
	for (p = m_patternFileData; p ->patternFileID; p++) {
		if (p->patternFileID == patternFileID)
			return p;
	}

	return NULL;
}

PatternFileData* SharedPatternList::GetPatternData (int index)
{
	if (m_start && index >= 0 && index < MAX_PATTERN_COUNT && 
		(m_patternFileData + index)->patternFileID)
		return &m_patternFileData[index];
	else
		return NULL;
}

const PatternFileData* SharedPatternList::GetPatternData (const char *name) const 
{
	if (!m_start || name == NULL || '\0' == *name) 
		return NULL;

	const PatternFileData* p;
	for (p = m_patternFileData; p->patternFileID; p++) {
		if (!strcmp(name, p->patternFileName))
			return p;
	}

	return NULL;
}

const PatternFileData* SharedPatternList::GetPatternData (const PatternFileID patternFileID) const
{
	if (!m_start || !patternFileID) 
		return NULL;

	const PatternFileData* p;
	for (p = m_patternFileData; p->patternFileID; p++) {
		if (p->patternFileID == patternFileID)
			return p;
	}

	return NULL;
}

const PatternFileData* SharedPatternList::GetPatternData (int index) const
{
	if (m_start && index >= 0 && index < MAX_PATTERN_COUNT && 
		(m_patternFileData + index)->patternFileID)
		return &m_patternFileData[index];
	else
		return NULL;
}


int SharedPatternList::PatternFileCount(void) const
{
     if (!m_start) 
	  return 0;

     PatternFileData* p;
     for (p = m_patternFileData; p ->patternFileID; p++);

     return (p - m_patternFileData);
}

PatternFileID SharedPatternList::GetNextID()
{
     if (!m_start) 
	  return 0;

     //TO DO: lock memory
     (*m_nextID)++;
     PatternFileID result = *m_nextID;
     // TO DO: unlock memory
	
     return result;
}

unsigned int SharedPatternList::GetPatternFileDataSize() const
{
    return sizeof(PatternFileData);
}

