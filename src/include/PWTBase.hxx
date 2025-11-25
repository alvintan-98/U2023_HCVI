#ifndef PWT_BASE_HXX
#define PWT_BASE_HXX

/* ***************************************************************************** 
**                                                                               **
**  Confidential and Proprietary.  Copyright (C) 1993 by LTX, San Jose, CA.      **
**  Unpublished - All Rights Reserved Under Copyright Laws Of The United States. **
**                         All Rights Reserved.                                  **
**                                                                               **
**  LTX reserves all rights, title and interest with respect to copying,         **
**  modification or the distribution of such software programs and associated    **
**  documentation.                                                               **
**                                                                               **
   *****************************************************************************
**                                                                               **
**  Module: PWTBase.hxx                                                          ** 
**                                                                               **
**  Created:  Gary Tellgren - 3-30-94                                            **
**                                                                               **
**  Purpose:                                                                     ** 
**                                                                               **
**  History:  Rev   Date     Intls  Comments                                     **
**            ---   ------   -----  -------------------------------------------- **
**            1.0                                                                ** 
**                                                                               **
   ***************************************************************************** */
#if defined(STAND_ALONE)

// The StandAlonePrimitives.hxx file defines classes that are used
// to replace the classes in the else pared of STAND_ALONE if.
// This will  make the object work in virtual memory.
#ifndef STANDALONEPRIMITIVES_HXX
#include <SAPatCompile/StandAlonePrimitives.hxx>
#endif

#if !defined(SAC_BASESYMBOL_HXX)
#include <SAPatCompile/SAC_BaseSymbol.hxx>
#endif

#if !defined(SAC_TESTPROG_HXX)
#include <SAPatCompile/SAC_TestProg.hxx>
#endif

#if !defined(SAC_PGID_HXX)
#include <SAPatCompile/SAC_Pgid.hxx>
#endif

#else
// The object is to be build for use in shared memory

 
#ifndef SYMTAB_HXX
#include <symtab.hxx>
#endif

#endif // defined(STAND_ALONE)

#ifndef EV_ATTR_HXX
#include <EV_Attr.hxx>
#endif

#ifndef PATTERN_ERROR_HANDLER_HXX
#include <PatternErrorHandler.hxx>
#endif

#ifndef EV_FLEXFILE_HXX
#include <EV_FlexFile.h>
#endif

#ifndef EVP_IDLOOKUP_HXX
#include <EVP_IdLookup.hxx>
#endif

#ifndef MEMORY_DESCRIPTOR_HXX
#include <MemoryDescriptor.hxx>
#endif

class EV_MemoryDescriptor;

#define EV_PWT_NO_FILE_CHANGE  0
#define EV_PWT_PATH_CHANGED 1
#define EV_PWT_FILENAME_CHANGED  2

class EV_PWTBase : public BaseSymbol {
  public:
#if !defined(STAND_ALONE)
    EV_PWTBase (const char *name, ev_type type);
    EV_PWTBase (ev_type type);
    EV_PWTBase (const EV_PWTBase &other);
#else
    EV_PWTBase (const char *name, sac_type type);
#endif // !defined(STAND_ALONE)

    ~EV_PWTBase ();

#if !defined(STAND_ALONE)

    //-----------------------------------------------------------------------------
    //  Returns the number of vectors to be loaded into the tester memory. This
    //  Method should only be used by methods in the PatternLoad process. 
    //
    //  Note: PatternLV has a method GetPatternSize() which returns the number of
    //        vectors that are contained in the user pattern (for scan patterns
    //        this number can be different than the number of vectors to load.
    //        Any method intereseted in the number of user vectors (i.e., pattern
    //        tool display methods should use the GetPatternSize() method of
    //        PatternLV.
    //-----------------------------------------------------------------------------
    EV_PatternType GetPatternType () const;
    EV_WFTNameId GetWFTNameID(int loc) const;
    void UpdateLastPathEVC();

#endif // !defined(STAND_ALONE)



    //-------------------------------------------------------------------------------------------------
    // Returns the resolved path for the specified path name. The pathname can be 
    // an absolute or relative pathname. If it is relative, it is relative to the
    // directory where the PatternMap or ExternalRef is located for this object.
    // If there is an error NULL will be returned.
    //-------------------------------------------------------------------------------------------------
    const char* GetResolvedPath(const char* rpath);
    
    //-------------------------------------------------------------------------------------------------
    //Test for file error, and set the error message if there is an error
    //-------------------------------------------------------------------------------------------------
    int TestForFileError (PatternErrorObject* error_ptr,
                                 EVf_OpenMode open_mode,
                                 const char* path_name,
                                 const char* file_name,
                                 const char* file_ext);
    
    
#if !defined(STAND_ALONE)
    //-------------------------------------------------------------------------------------------------
    // Returns TRUE if the paths point to the same directory.
    //-------------------------------------------------------------------------------------------------
    static int PathsEquivalent(const char* dir1, const char* dir2);
    
    //-------------------------------------------------------------------------------------------------
    // This method processes changes in the cache_path epf files. If the
    // path has been modified, this method will copy the .epf
    // file to the new location (and create a backup if the file already exists).
    //-------------------------------------------------------------------------------------------------
    int ProcessPathChange(PatternErrorObject* error_ptr,
				 const char* old_pathname,
				 const char* new_pathname,
				 const char* filename,
				 const char* ext);
    
    //-------------------------------------------------------------------------------------------------
    // This method will move the file in orig_dir with the name orig_file (with the extenision ext) to
    // the new location specified by new_dir, new_file and new_ext. If check_file_status is TRUE, it
    // will check to see if the new file can be created. A return status of 0 indicates success.
    //-------------------------------------------------------------------------------------------------
    int MoveFile (PatternErrorObject* error_ptr,
		  const char* orig_dir,
		  const char* orig_file,
		  const char* org_ext,
		  const char* new_dir,
		  const char* new_file,
		  const char* new_ext,
		  int check_file_status = TRUE);
    
    //-------------------------------------------------------------------------------------------------
    // This method will copy the file in orig_dir with the name orig_file (with the extenision ext) to
    // the new location specified by new_dir, new_file and new_ext. If check_file_status is TRUE, it
    // will check to see if the new file can be created. A return status of 0 indicates success.
    //-------------------------------------------------------------------------------------------------
    int CopyFile (PatternErrorObject* error_ptr,
		  const char* orig_dir,
		  const char* orig_file,
		  const char* org_ext,
		  const char* new_dir,
		  const char* new_file,
		  const char* new_ext,
		  int check_file_status = TRUE);
  
#endif // !defined(STAND_ALONE)

    
  protected:

#if !defined(STAND_ALONE)
    virtual int NumRows__vtl () const;
    virtual int NumCycles__vtl () const;
    virtual int NumVectors__vtl () const;
    virtual int NumPins__vtl () const;
    virtual EV_PatternType GetPatternType__vtl () const;
    virtual EVP_GlobalID &GetGlobalID__vtl (int loc, int pin);
    virtual int GetGCellID__vtl (EV_Pgid pin, int loc, int *scan_cell, int scan_element_num) const;
    virtual EV_WFTNameId GetWFTNameID__vtl (int loc) const;
    virtual EV_HeaderId GetHeaderId__vtl (int loc);
    virtual int GetLevel__vtl (int loc, const EV_Pgid& pin) const;
    virtual int NumLabels__vtl(int loc);
    virtual const char* GetVectorLabel__vtl(int loc, int index);
#endif // !defined(STAND_ALONE)

  private:
	/* No data */
    
    friend class EVA_PatternGroup;
};

#if !defined (PHASE_BUILD_PREP)

class EV_BaseSymbolList {

    public :

        EV_BaseSymbolList ();
        EV_BaseSymbolList (const EV_BaseSymbolList &);
        EV_BaseSymbolList &operator=(const EV_BaseSymbolList &);
        ~EV_BaseSymbolList ();

        int GetNumObjects () const;             // returns the number of objects within the BaseSymbolArray array
        void SetTransactionCount (int);
        int GetTransactionCount () const;       // returns the number of transaction counts of the object when "this" was created
        const char *GetObjectName (int) const;  // returns the name of the object within the BaseSymbolArray 
        ev_type GetObjectType (int) const;      // returns the type of the object within the BaseSymbolArray 
        int GetObjectIndex (const BaseSymbol*) const;
        void Optimize ();                       // removes holes (NULLs) from the BaseSymbolArray

        const BaseSymbol *operator[](int) const;
        BaseSymbol *&operator[](int);
        EV_BaseSymbolList &operator+=(const BaseSymbol*);
        EV_BaseSymbolList &operator-=(const BaseSymbol*);

        void PreSize (int);                     // pre-sizes the BaseSymbolArray
        void Zap ();
        void DebugDump (FILE *file = stderr) const;

    private :

        int          TransactionCount;
        int          NumObjects;                 // size of array
        BaseSymbol **BaseSymbolArray;
        int          NumAlloc;                   // num allocations for the BaseSymbolArray
};

inline void EV_BaseSymbolList::SetTransactionCount (int c)  { TransactionCount = c; }
inline int  EV_BaseSymbolList::GetTransactionCount () const { return TransactionCount; }
inline int  EV_BaseSymbolList::GetNumObjects () const       { return NumObjects; }

#endif          // endif for !defined (PHASE_BUILD_PREP)
#endif		// endif for PWTBase.hxx







