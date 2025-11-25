
#ifndef CSDataTree_H
#define CSDataTree_H

/*======================================================*
 |                                                      |
 | Copyright (C) 2002, Credence Systems Corp.           |
 | 7899 Lexington Drive, Suite 201                      |
 | Colorado Springs, CO 80920                           |
 |                                                      |
 | All rights reserved.                                 |
 | The source code contained in this file is a          |
 | proprietary trade secret of Credence Systems Corp.   |
 | No part of this program may be copied,               |
 | transmitted, or duplicated by any means without      |
 | prior written approval of Credence Systems Corp.     |
 |                                                      |
 *======================================================*/

 /*=======================================================*
  | Purpose:
  |     General Database node for a treed structure
  |
  *=======================================================*/

#include "RFToolsLibrary.h"     // Place before all other Credence header files!
#include "CSList.h"
#include "CSString.h"
#include "CSTypes.h"

#include <stdio.h>

INTERNAL_USE_FILE

typedef enum {
    DBN_VERBOSE = 1,
    DBN_SAME_FILE_ONLY = 2,     // save only elements loaded from the same file
    DBN_WRITE_ROOT_NAME = 4     // write out the name of the root node when saving
} CSDataTreeFlags;


typedef enum
{
    DTPF_D, // printf %d and %ld
    DTPF_X, // printf %x and %lx
    DTPF_U, // printf %u and %lu
    DTPF_C, // printf %c and %lc
    DTPF_F, // printf %f and %lf
    DTPF_E, // printf %e and %le
    DTPF_G  // printf %g and %lg
} CSDataTreePrintFormats;


#define DONT_THROW_IF_NOT_FOUND false

class CSDataTree;
class CSTokenizer;

#ifdef MSVC
#pragma warning( disable : 4275)
#endif

class RFTOOLS_LINKSPEC CSDataTree : public CSLinkT<CSDataTree>
{

public:

/*============================================================*
    Constructor
 *============================================================*/
    CSDataTree
    (
        const CSChar* name,
        const CSChar* value = ""
    );

/*============================================================*
    Constructor
 *============================================================*/
    CSDataTree
    (
        const CSChar*  name,
              CSUInt32 value
    );

/*============================================================*
    Constructor
 *============================================================*/
    CSDataTree
    (
        const CSChar*   name,
              CSFloat32 value
    );

/*============================================================*
    Constructor
 *============================================================*/
    CSDataTree
    (
        const CSChar*   name,
              CSBoolean value
    );

/*============================================================*
    Constructor
 *============================================================*/
    CSDataTree
    (
        const CSChar*   name,
              CSFloat64 value
    );

/*============================================================*
    copy Constructor
    makes a copy of the RHS (wasAccessed is cleared)
 *============================================================*/
    CSDataTree
    (
        const CSDataTree& rhs
    );

/*============================================================*
    Destructor
 *============================================================*/
   ~CSDataTree();

/*============================================================*
    Assignment (makes a shallow copy)
 *============================================================*/
    CSDataTree& operator=
    (
        const CSDataTree& rhs
    );

/*============================================================*
    Add the child to the list
    Adds to the end of the list
 *============================================================*/
    void AddChild
    (
        CSDataTree* pChild          // [in] new child to add
    );

/*============================================================*
    Returns: pointer top the first child
 *============================================================*/
    CSDataTree* GetFirstChild();

/*============================================================*
    Returns: number of children
 *============================================================*/
    CSUInt32 GetChildCount();

/*============================================================*
    Get the full dotted name
 *============================================================*/
    void GetDottedName
    (
        CSString& dottedName        // [out] dotted name
    ) const;

/*============================================================*
    Get the filename as a CSChar*
 *============================================================*/
    const CSChar* GetFilename() const {return m_filename.GetString();}

/*============================================================*
    Get the line number of the file it was loaded from
 *============================================================*/
    CSUInt32 GetLineNumber() const {return m_lineNumber;}

/*============================================================*
    Get the name as a CSChar*
 *============================================================*/
    const CSChar* GetName() const {return m_name.GetString();}

/*============================================================*
    Get the original value as a CSChar*
 *============================================================*/
    const CSChar* GetOriginalValue() const {return m_originalValue.GetString();}

/*============================================================*
    Get the parent object
 *============================================================*/
    CSDataTree* GetParent() const {return m_pParent;}

/*============================================================*
    Get the value as a CSChar*
 *============================================================*/
    const CSChar* GetValue() const {m_wasAccessed = true; return m_value.GetString();}

/*============================================================*
    Get the value as a bool
    Throws CSStatus* on invalid format
 *============================================================*/
    bool GetBoolean() const;

/*============================================================*
    Get the value as a CSInt32
    Throws CSStatus* on invalid format
 *============================================================*/
    CSInt32 GetCSInt32
    (
        CSInt32 lowestValid = 0x80000000,    // [in] lowest valid value
        CSInt32 highestValid= 0x7fffffff     // [in] highest valid value
    ) const;

/*============================================================*
    Get the value as a CSUInt32
    Throws CSStatus* on invalid format
 *============================================================*/
    CSUInt32 GetCSUInt32
    (
        CSUInt32 lowestValid =0,            // [in] lowest valid value
        CSUInt32 highestValid=0xffffffff    // [in] highest valid value
    ) const;

/*============================================================*
    Get the value as a float32
    Throws CSStatus* on invalid format
 *============================================================*/
    CSFloat32 GetCSFloat32
    (
        CSFloat32 lowestValid=-1e30,    // [in] lowest valid value
        CSFloat32 highestValid=1e30     // [in] highest valid value
    ) const;

/*============================================================*
    Get the value as a float64
    Throws CSStatus* on invalid format
 *============================================================*/
    CSFloat64 GetCSFloat64
    (
        CSFloat64 lowestValid=-1e30,   // [in] lowest valid value
        CSFloat64 highestValid=1e30    // [in] highest valid value
    ) const;

/*============================================================*
    Find a node by using a dotted name
    Throws CSStatus* based on throwIfNotFound
    Returns: 0 if not found, and throwIfNotFound == false
 *============================================================*/
    CSDataTree* Find
    (
        const CSChar* dottedName,   // [in] dotted name to find
        bool throwIfNotFound = true // [in] throw an exception if not found
    ) const;

/*============================================================*
    Find the next matching node in this list by using a dotted name
    Returns: 0 if not found (does not throw)
 *============================================================*/
    CSDataTree* FindNext() const;

/*============================================================*
    Return the value of the specified item
    If not found in the children, the ancestors are searched.
    This is used for things like debug flags:
        debugString = pMyObject->FindInherited("debug");
    Name should NOT be dotted
 *============================================================*/
    CSDataTree* FindInherited
    (
        const CSChar* name,         // [in] item name
        bool throwIfNotFound = true // [in] throw an exception if not found
    ) const;

/*============================================================*
    Find the item by dotted name
    If not found, create it (and the necessary parents)
 *============================================================*/
    CSDataTree* FindOrCreate
    (
        const CSChar* dottedName,       // [in] item name
        const CSChar* initialValue=""   // [in] set the value to this if we have to create it
    );

    CSDataTree* FindOrCreateCSBoolean
    (
        const CSChar* dottedName,       // [in] item name
        CSBoolean value
    );

    CSDataTree* FindOrCreate
    (
        const CSChar* dottedName,       // [in] item name
        CSUInt32 value,
        const CSChar* format
    );

    CSDataTree* FindOrCreate
    (
        const CSChar* dottedName,       // [in] item name
        CSInt32 value,
        const CSChar* format
    );

    CSDataTree* FindOrCreate
    (
        const CSChar* dottedName,       // [in] item name
        CSFloat32 value,
        const CSChar* format
    );

    CSDataTree* FindOrCreate
    (
        const CSChar* dottedName,       // [in] item name
        CSFloat64 value,
        const CSChar* format
    );

    CSDataTree* FindOrCreate
    (
        const CSChar* dottedName,       // [in] item name
        CSUInt32 value,
        CSDataTreePrintFormats format = DTPF_U
    );

    CSDataTree* FindOrCreate
    (
        const CSChar* dottedName,       // [in] item name
        CSInt32 value,
        CSDataTreePrintFormats format = DTPF_D
    );

    CSDataTree* FindOrCreate
    (
        const CSChar* dottedName,       // [in] item name
        CSFloat32 value,
        CSDataTreePrintFormats format = DTPF_F
    );

    CSDataTree* FindOrCreate
    (
        const CSChar* dottedName,       // [in] item name
        CSFloat64 value,
        CSDataTreePrintFormats format = DTPF_F
    );

/*============================================================*
    Find the root of this object
    (this is will search the parent until a DT is found with no parent
 *============================================================*/
    CSDataTree* FindRoot();

/*============================================================*
    deep (recursive) copy of the object
 *============================================================*/
    void DeepCopy
    (
        const CSDataTree& rhs
    );

/*============================================================*
    Load from a string
    This will load referenced files as well
    String can optionally contain the header "CREDENCE DATATREE 1.0"

    Throws CSStatus*
 *============================================================*/
    void LoadFromString
    (
        CSChar* treeString    // [in] string containing a tree
    );

/*============================================================*
    Load a file
    This will load referenced files as well
    Throws CSStatus*
 *============================================================*/
    void Load
    (
        const CSChar* filename      // [in] name of file to load
    );

/*============================================================*
    Load a file
    This will load referenced files as well
    Throws CSStatus*
 *============================================================*/
    void Load
    (
        CSTokenizer& tkz            // [in] tokenizer
    );

/*============================================================*
    Unlink the children from the given tree and add them
    to our tree
    Throws CSStatus*
 *============================================================*/
    void MoveChildrenFrom
    (
        CSDataTree* pFromDT         // [in, out] the tree we are getting the children from
    );

/*============================================================*
    Override the value from the RHS into the left
    This is recursive
 *============================================================*/
    void Override
    (
        CSDataTree* pFromDT         // [in] the tree we are getting the new data from
    );

/*============================================================*
    Save a file
    Throws CSStatus*
 *============================================================*/
    void Save
    (
        const CSChar* filename,     // [in] name of file to write
        CSUInt32 flags=0            // [in] flags (see enum)
    ) const;

/*============================================================*
    Save a file
    Throws CSStatus*
 *============================================================*/
    void Save
    (
        FILE* fp,                   // [in] file to write to
        const CSString indent,      // [in] indent string
        CSUInt32 flags              // [in] flags (see enum)
    ) const;

/*============================================================*
    Convert to string for OTW transmission (minimal whitespace)
 *============================================================*/
    void ToPackedString
    (
        CSString& string            // [in] string to store in
    ) const;

/*============================================================*
    remove from the parents list
 *============================================================*/
    virtual void Unlink();

/*============================================================*
    set the name
 *============================================================*/
    void SetName
    (
        const CSChar* name
    );

/*============================================================*
    set the value
 *============================================================*/
    void SetValue
    (
        const CSChar* value
    );

/*============================================================*
    set the value as a CSBoolean
 *============================================================*/
    void SetCSBoolean
    (
        CSBoolean value
    );

/*============================================================*
    set the value as a CSUInt32
 *============================================================*/
    void SetCSUInt32
    (
        CSUInt32 value,
        const CSChar* format
    );
    void SetCSUInt32
    (
        CSUInt32 value,
        CSDataTreePrintFormats format = DTPF_U
    );

/*============================================================*
    set the value as a CSInt32
 *============================================================*/
    void SetCSInt32
    (
        CSInt32 value,
        const CSChar* format
    );
    void SetCSInt32
    (
        CSInt32 value,
        CSDataTreePrintFormats format = DTPF_D
    );

/*============================================================*
    set the value as a CSFloat32
 *============================================================*/
    void SetCSFloat32
    (
        CSFloat32 value,
        const CSChar* format
    );
    void SetCSFloat32
    (
        CSFloat32 value,
        CSDataTreePrintFormats format = DTPF_F
    );

/*============================================================*
    set the value as a CSFloat64
 *============================================================*/
    void SetCSFloat64
    (
        CSFloat64 value,
        const CSChar* format
    );
    void SetCSFloat64
    (
        CSFloat64 value,
        CSDataTreePrintFormats format = DTPF_F
    );

/*============================================================*
    delete all the children
 *============================================================*/
    void DestroyAll(){m_children.DestroyAll();}

private:

    CSString            m_name;
    CSString            m_value;
    CSString            m_originalValue;
    CSString            m_filename;     // file that this was loaded from
    CSUInt32            m_lineNumber;   // line number where it was loaded
    mutable CSBoolean   m_wasAccessed;  // true if object was accessed
    CSDataTree*         m_pParent;
    CSListT<CSDataTree> m_children;

};

#if defined (RFTOOLS_SHARED)
#   if defined (RFTOOLS_PROJECT)
        extern CS_EXPORT CSDataTree dataTreeRoot;
#   else
        extern CS_IMPORT CSDataTree dataTreeRoot;
#   endif
#else
    extern CSDataTree dataTreeRoot;
#endif

#endif   // ifndef CSDataTree_H

