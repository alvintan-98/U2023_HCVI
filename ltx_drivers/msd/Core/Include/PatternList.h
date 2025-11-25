//*****************************************************************************
//            Copyright(C) 2000 StepTech Inc.                                 *
//            All Rights Reserved                                             *
//*****************************************************************************

#ifndef __PatternList_h__
#define __PatternList_h__

#include "Pattern.h"
#include "SharedPatternData.h"

#ifdef WS6
	using std::string;
#else
	using namespace std;
#endif

class PatternExport PatternFile : public Dlink
{
public:
	PatternFile();

	// assign the pattern memory to this pattern file
	// we will cleanup (delete) the pattern memory
	// to assign with a static memory block (one that we don't delete set noDelete = 1)
	PatternFile (const char *name, Pattern *pattern, bool noDelete = 0);

	PatternFile (const char *name, const char *fullName, Pattern *pattern, bool noDelete = 0);

	// copy
	// always creates a new copy of the pattern block
	PatternFile (const PatternFile &ppf);

	virtual ~PatternFile();

	Pattern       *GetPattern (void) const;


	const char    *GetName    (void) const;
	void           SetName    (const char *name);

	const char    *GetFullName (void) const;
	void           SetFullName (const char *name);

	void           SetSVMBase (unsigned int addr);
	unsigned int  GetSVMBase (void) const;  
	void           SetLVMBase (unsigned int Base);
	unsigned int  GetLVMBase (void) const;

	void           SetSVMNumVectors(unsigned int numVectors) {m_SVMNumVectors = numVectors;}
	void           SetLVMNumVectors(unsigned int numVectors) {m_LVMNumVectors = numVectors;}
	unsigned int  GetSVMNumVectors() const {return m_SVMNumVectors;}
	unsigned int  GetLVMNumVectors() const {return m_LVMNumVectors;}

	PatternFileID  GetID(void) const;
	void		   SetID(PatternFileID id);

	void           SetRevision(RevisionNumber rev);

	void           ClearParallelMode (void) {m_parallel_mode = false; return;}
	BOOL           GetParallelMode (void)  const {return m_parallel_mode;}
	void           SetParallelMode (BOOL mode) {m_parallel_mode = mode;}

	unsigned short	GetLoadMode (void)  const {return m_loadMode;}
	void			SetLoadMode (unsigned short mode) {m_loadMode = mode;}
	virtual void InitFromSharedMemory(const PatternFileData& pfd);
	virtual void WriteToSharedMemory(PatternFileData& pfd);
private:

	string   m_name;
	string   m_fullName;
	Pattern *m_pattern;
	unsigned int m_SVMBase;
	unsigned int m_LVMBase;
	unsigned int m_SVMNumVectors;
	unsigned int m_LVMNumVectors;
	bool     m_noDelete;

	PatternFileID m_patternID;
	RevisionNumber m_revisionNumber;

	BOOL	 m_parallel_mode;
	unsigned short m_loadMode;


	void Init(void) 
	{ 
		m_pattern  = (Pattern *)0; 
		m_SVMBase  = 0;
		m_LVMBase  = 0;
		m_SVMNumVectors = 0;
		m_LVMNumVectors = 0;
		m_noDelete = 0;
		m_parallel_mode = true;
		m_patternID = 0;
		m_revisionNumber = 0;
	}
};

class PatternExport PatternList 
{
public:

	// create from scratch;
	PatternList(BOOL useSharedMem = FALSE, int cage = 0);

	// copy;
	PatternList(const PatternList &ptl);

	virtual ~PatternList();

	void InitFromSharedMemory(int cage = 0);

	// check revision of the pattern file using shared memory data
	const PatternFile        *GetAtPatternFile (const unsigned int index) const;

	const unsigned int       NumPatternFiles (void) const;
	const PatternFile        *FirstPatternFile(void)  const;
	const PatternFile        *CurPatternFile  (void)  const;
	const PatternFile        *FindPatternFile (const char *name) const;

	const bool                CurPatternFile  (const char  *patternName);

	// Add a pattern file to the list
	// the pointer for the patternFile will become owned by the patternList
	// do not delete it. For memory efficiency the patterFile is not copied but
	// is assigned, we will remove the PatternFile memory when we are deleted.

	void                   AddPatternFile     (PatternFile *patternFile, BOOL addToShared = FALSE);
	void                   DeletePatternFile  (const char *name, BOOL deleteFromShared = FALSE);

	const PatternList &operator=   (const PatternList &ptl);
protected:
	SharedPatternListBase *m_sharedData;

	PatternFile   *m_curPatternFile;
	PatternFile   *m_PatternList;
	int m_cage;

	void Init();
	PatternFile        *IntFindPatternFile (const char *name) const;
	virtual void AfterAddPatternFile(PatternFile *patternFile, BOOL addToShared);
	virtual void BeforeRemovePatternFile(PatternFile *patternFile, BOOL deleteFromShared);

	virtual void CreateSharedPatternListData();
	virtual PatternFile* CreatePatternFile(const PatternFileData* pfd);
};


#endif
