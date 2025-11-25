//
// Copyright (C) LTX Corporation 2000
//               ALL RIGHTS RESERVED
//
// Author: Mark Edel
// Module: PatternMap.cxx
// 
// Description: EVO_PatternMap objects dynamically map pattern names to
// pattern files and pattern groups, replacing the ExternalRefs as the
// mechanism for specifying patterns in enVision programs.
//
// See /vobs/src/4gl/class/PatternMap/EVO_PatternMap.cxx, for function
// descriptions.
//
#ifndef EVO_PATTERN_MAP_HXX
#define EVO_PATTERN_MAP_HXX
#ifndef SYMTAB_HXX
#include <symtab.hxx>
#endif
#ifndef BSO_HXX
#include <BaseSharedObject.hxx>
#endif
#ifndef EXPR_HXX
#include <expr.hxx>
#endif
#ifndef SM_CHRPTR_HXX
#include <sm_chrptr.hxx>
#endif
#include <array_typedefs.hxx>

class EVO_PatternMap;

enum pmFields {
    PM_NAME,
    PM_FILE_NAME,
    PM_SOURCE_PATH,
    PM_CACHE_PATH,
    PM_PAT_GRP,
    PM_REMOVE,
    PM_MEM_TYPE,
    PM_ADDR,
    PM_SIZE
};

class PatternMapEntry : public BaseSharedObject
{
public:
    enum  cache_file_status{
      EVO_EPF_CONSISTENT = 1,
      EVO_EPF_NOT_CONSISTENT = 2
    };
    enum  entry_expr_usages {
      FileName,
      SourcePath,
      CachePath,
      PatGroup,
      Remove,
      NumUsage
    };
    
    PatternMapEntry(const EVO_PatternMap *parent, const char *name=NULL);
    ~PatternMapEntry();
    PatternMapEntry *Copy(const EVO_PatternMap *parent) const;
    const char *GetName() const;
    const SharedString *GetNameSharedString() const;
    // Modifying the returned expressions is allowed, but it's then the
    // caller's responsibility to call EVO_PatternMap::DeclareMapsDirty().
    Expr *GetFileName() {return m_fileName.dref();}
    Expr *GetSourcePath() {return m_sourcePath.dref();}
    Expr *GetCachePath() {return m_cachePath.dref();}
    Expr *GetPatternGroup() {return m_patternGroup.dref();}
    Expr *GetRemove() {return m_remove.dref();}
    int GetPhysical () const {return m_physical;}
    void SetName(const char *string);
    boolean SetFileName(const char *string);
    boolean SetSourcePath(const char *string);
    boolean SetCachePath(const char *string);
    boolean SetPatternGroup(const char *string);
    boolean SetRemove(const char *string);
    void SetPhysical (int physical);
    int Evaluate(const EVO_PatternMap *fromMap, const char **fileName,
	    const char **sourcePath, const char **cachePath,
	    const char **groupName, boolean *remove, boolean checkFileExists,
	    boolean allowBadExprs=FALSE, boolean *abortLoad=NULL) const;
    void CreateTIPattern(const EVO_PatternMap *fromMap,
	    boolean allowBadExprs=FALSE, boolean *abortLoad=NULL) const;
    void  SetExternalRefFormat(boolean m_externalRefFormat = FALSE);

    boolean EntryDirty () const;
    boolean CheckDirty ();
    void SetDirty (entry_expr_usages usage);
private:
    BaseSymbolPtr Parent;	// pointer to the parent PatternMap object
    SharedString m_name_SharedString;
    ExprPtr m_fileName;
    ExprPtr m_sourcePath;
    ExprPtr m_cachePath;
    ExprPtr m_patternGroup;
    ExprPtr m_remove;
    int m_physical;
    boolean m_externalRefFormat;
    boolean FullyResolved;		/* will be set true when Evaluate returns a true */

    PatternMapEntry (const PatternMapEntry &other);		// Copy constructor (not implemented)
    PatternMapEntry &operator=(const PatternMapEntry &other);	// Assignment operator (not implemented)
};

class EVO_PatternMap : public BaseSymbol
{
public:
    EVO_PatternMap(const char* name = NULL);
    ~EVO_PatternMap();
    void SetInheritFrom(const char *inheritString);
    const char *GetInheritFrom() const
	    {return m_inheritFrom.GetString();}
    void SetDefaultSourcePath(const char *path);
    const char *GetDefaultSourcePath() const
	    {return m_defaultSourcePath.GetString();}
    void SetDefaultCachePath(const char *path);
    const char *GetDefaultCachePath() const
	    {return m_defaultCachePath.GetString();}
    void SetDefaultPatternGroup(const char *pgName);
    const char *GetDefaultPatternGroup() const
	    {return m_defaultPatternGroup.GetString();}
    int GetNumPatterns() const {return m_patterns.LargestDefined() + 1;}
    int GetNumInheritedPatterns() const;
    boolean BindPatterns(boolean allowBadExprs=FALSE);
    PatternMapEntry *AddPattern(int insertPos, const char *name=NULL);
    PatternMapEntry *AddCopiedEntry(int insertPos,
    	    const PatternMapEntry *pattern);
    PatternMapEntry *GetPattern(int pos) const;
    PatternMapEntry *GetInheritedPattern(int pos, EVO_PatternMap **fromMap=NULL)
	    const;
    int CheckInheritString(const char *string) const;
    PatternMapEntry *FindPattern(const char *name,
    	    boolean searchInherited=TRUE, EVO_PatternMap **fromMap=NULL) const;
    void RemovePattern(int pos);
    int  RemovePattern(const char *name);
    void MovePattern(int fromPos, int toPos, boolean before);
    EVO_PatternMap *Clone(const char *newName) const;
    int AllocateInstanceNumber ();
    void DeclareMapsDirty(PatternMapEntry::entry_expr_usages usage);
    void DeclareMapsDirty();
    static int ActiveMapDirty();

private:
    sm_chrptr m_inheritFrom;
    sm_chrptr m_defaultSourcePath;
    sm_chrptr m_defaultCachePath;
    sm_chrptr m_defaultPatternGroup;
    PatternMapEntryArray m_patterns;
    int m_mapsDirty;
    int InstanceCounter;		// Used to insure that generated PatternMapEntry names are unique names

    PatternMapEntry *scanInheritedEntries(int stopPos,
    	    EVO_PatternMap **fromMap=NULL, int *nTraversed=NULL) const;
    PatternMapEntry *scanEntriesRecursively(int stopPos, const char ***nameList,
    	    int *nNames, int *maxNames, EVO_PatternMap **fromMap, int depth) const;
    void genSumExpr();
    void DebugDump__vtl (FILE* file = stderr, unsigned int indent = 0,
    	    const char* select = NULL) const;
    virtual void SetChange__vtl(const EVO_Status &);
    virtual void SetAncChange__vtl (BaseStatusObj *, const EVO_Status &, EVO_StatusData *);
};

 

int PMPatternMapsDisabled(int enableIfPMExists=0);
int PMPatternIsRemoved(const char *patternName);
boolean PMBindPatterns(boolean allowBadExprs=FALSE);
void PMMapExtRefPatterns();
EVO_PatternMap *PMCreateActiveMap();
boolean PMDisplayAsExpr(Expr *expr);
boolean PMEnterAsExpr(const char *string);
const char *PMMakeExprString(const char *string);
int PMCheckForPatternMapEntry(EVO_TIPattern *pattern);
#endif
