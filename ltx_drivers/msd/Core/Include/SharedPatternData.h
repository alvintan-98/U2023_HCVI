//*****************************************************************************
//            Copyright(C) 2000 StepTech Inc.                                 *
//            All Rights Reserved                                             *
//*****************************************************************************

#ifndef __SharedPatternData_h__
#define __SharedPatternData_h__

#include "PatternDll.h"

#include "MSVSDefs.h"

#ifdef WS6
using std::string;
#else
using namespace std;
#endif


// first define a class ho hold the pattern and its file name
#define MAX_NAME_SIZE     255
#define MAX_PATTERN_COUNT 255

typedef unsigned int PatternFileID;
typedef unsigned int RevisionNumber;

typedef struct {
     RevisionNumber	       revisionNumber;
     PatternFileID 	       patternFileID;
} CurPatternRec;

typedef struct {
     RevisionNumber	       revisionNumber;
     PatternFileID 	       patternFileID;
     char				   patternFileName[MAX_NAME_SIZE];
     char				   fullPatternFileName[MAX_NAME_SIZE];
     unsigned int		   patternSVMBase;
     unsigned int         patternLVMBase;
     unsigned int		   svmNumVectors;
     unsigned int         lvmNumVectors;
     BOOL	               patternParallelMode;
	unsigned short			loadMode;
} PatternFileData;

class PatternFile;
class PatternExport SharedPatternListBase
{
 public:
     SharedPatternListBase();

     virtual ~SharedPatternListBase();

     virtual const PatternFileData* CurPatternData (void) const;
     virtual RevisionNumber	       CurPatternRevision(void) const;
     virtual PatternFileID 	       CurPatternFileID(void) const;

     virtual const PatternFileData* SetCurrentPattern (const char *name);
     virtual const PatternFileData* SetCurrentPattern (const PatternFileID patternFileID);

     virtual const PatternFileData* GetPatternData (const char *name) const = 0;
     virtual const PatternFileData* GetPatternData (const PatternFileID patternFileID) const = 0;
     virtual const PatternFileData* GetPatternData (int index) const = 0;

     virtual PatternFileData* GetPatternData (const char *name) = 0;
     virtual PatternFileData* GetPatternData (const PatternFileID patternFileID) = 0;
     virtual PatternFileData* GetPatternData (int index) = 0;

     virtual int PatternFileCount(void) const = 0;

     virtual const PatternFileData* SetPatternChanged (const char *name, RevisionNumber oldRevision);
     virtual const PatternFileData* SetPatternChanged (const PatternFileID patternFileID, 
					       RevisionNumber oldRevision);

     virtual BOOL  PatternChanged (const char *name, RevisionNumber oldRevision);
     virtual BOOL  PatternChanged (const PatternFileID patternFileID, 
			   RevisionNumber oldRevision);

     virtual PatternFileData* AddPatternFile (PatternFile* patternFile);
     virtual void  DeletePatternFile  (const char *name);
     virtual void  DeletePatternFile  (const PatternFileID patternFileID);

 protected:
     static char* m_start;
     CurPatternRec   *m_curPatternRec;

     virtual void  DoDeletePatternFile  (PatternFileData* p);
     virtual PatternFileID GetNextID() = 0;
     virtual PatternFileData *GetNextFileData() = 0;


     virtual unsigned int GetPatternFileDataSize() const = 0;
};

class PatternExport SharedPatternList: public SharedPatternListBase
{
 public:
  
     // create or connect to shared memory segment
     // for multi cage system will need cage parameter, so 
     // each independent cage can manage it's patterns on it's own
     SharedPatternList(int cage = 0);

     virtual ~SharedPatternList();

     virtual const PatternFileData* GetPatternData (const char *name) const ;
     virtual const PatternFileData* GetPatternData (const PatternFileID patternFileID) const;
     virtual const PatternFileData* GetPatternData (int index) const;

	virtual PatternFileData* GetPatternData (const char *name);
     virtual PatternFileData* GetPatternData (const PatternFileID patternFileID);
     virtual PatternFileData* GetPatternData (int index);

     virtual int PatternFileCount(void) const;

     static void SetSharedMemoryPtr(void *ptr);
     static void SetNumberOfCages(int num);
     static int GetSharedMemorySize(void);
 protected:
     int m_cage; // to be used to calculate offset within shared memory segment to access data for our cage

     static int m_cageCount;

     RevisionNumber  *m_revisionNumber;
     PatternFileID   *m_nextID;
     PatternFileData *m_patternFileData;

     virtual PatternFileID GetNextID();
     virtual PatternFileData *GetNextFileData();
     virtual unsigned int GetPatternFileDataSize() const;

     // The shared memory segment is used as follows:
     // m_start=m_revisionNumber -> unsigned int // 
     //         m_nextID         -> unsigned int        // last used ID
     // m_curPatternRec          -> CurPatternRec[0]     // current pattern ID and rev for cage 1
     //                             CurPatternRec[1]     // current pattern ID and rev for cage 2
     //                             CurPatternRec[2]     // current pattern ID and rev for cage 3
     //                             CurPatternRec[3]     // current pattern ID and rev for cage 4

     // m_patternFileData -> PatternFileData[ 0]  // patterns loaded on cage 1
     //                      PatternFileData[ 1]  
     //                             ...    
     //                      PatternFileData[MAX_PATTERN_COUNT - 1]  
     //
     //                      PatternFileData[ 0]  // patterns loaded on cage 2
     //                      PatternFileData[ 1]  
     //                             ...    
     //                      PatternFileData[MAX_PATTERN_COUNT - 1]  
     //                      PatternFileData[ 0]  // patterns loaded on cage 3
     //                      PatternFileData[ 1]  
     //                             ...    
     //                      PatternFileData[MAX_PATTERN_COUNT - 1]  
     //                             ...    
};

#endif
