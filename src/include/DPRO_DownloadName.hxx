//////////////////////////////////////////////////////////////////////
//             Copyright 2001, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// DPRO_Download.hxx  --  
//
// This file was originally called DPRO_CaptureName.hxx, it was designed to
// record a DPRO capture(or called download, or measure) name. Because the whole
// DPRO 3GL+ project is a moving target(using Mark Deome's words), the original
// functionality of this file(and classes in it) is changed a lot. Now this file
// becomes very simple, it's only purpose is to give each unique "end capture"
// name an id, the name it self is stored in a symbol table in EV_TestProg stage
// 2, the name gets unique handle from the symbol table and should be used by
// the outer world. 
//////////////////////////////////////////////////////////////////////
#ifndef DPRO_DOWNLOAD_NAME_HXX
#define DPRO_DOWNLOAD_NAME_HXX

#ifndef BSO_HXX
#include <BaseStatusObj.hxx>
#endif

#include <PrimitiveArrays.hxx>

#include <DPRO_Common.hxx>

//forward reference
class EVD_DproDownloadName;

//this is the handle class for EVD_DproDownloadName
class EVD_DproDownloadNameId
{
private:
    int myId;  //my handle
public:
    //default ctor
    EVD_DproDownloadNameId(int id = BAD_DPRO_DOWNLOAD_NAME_ID) :
        myId(id) {}

    //copy and assignment
    EVD_DproDownloadNameId(const EVD_DproDownloadNameId &other) :
        myId(other.myId) {}
    EVD_DproDownloadNameId& operator= (const EVD_DproDownloadNameId &);

    //this is the real constructor that will check or create a download name
    EVD_DproDownloadNameId(const char *name, boolean inc = TRUE);

    //operators
    operator int() const { return myId; }
    boolean operator== (const EVD_DproDownloadNameId &) const;
    boolean operator!= (const EVD_DproDownloadNameId &) const;

    void Zap();  //null it
    
    //test for validity
    boolean Valid() const;

    //data
    EVD_DproDownloadName *GetData() const;
    //change the download name(for UI service in WFCellTool), this should change
    //it's id too. Because the same download name can be used by more than one
    //wfcell, we need a usage count to keep track of it's usage, so in case it
    //is no longer used we can clean up memory. but this adds extra complicity,
    //in real application, since the user may change the name back and force, it
    //may be a good idea to keep the unused name still in memory in case it will
    //be used again.
    int IncUsageCount();
    int DecUsageCount();
    void SetDownloadName(const char *newname);
    const char *GetDownloadName() const;
};

//inline functions
inline EVD_DproDownloadNameId& EVD_DproDownloadNameId::
operator= (const EVD_DproDownloadNameId &other)
    {
    myId = other.myId;
    return *this;
    }

inline boolean EVD_DproDownloadNameId::
operator== (const EVD_DproDownloadNameId &other) const
    {
    return (myId == other.myId);
    }

inline boolean EVD_DproDownloadNameId::
operator!= (const EVD_DproDownloadNameId &other) const
    {
    return (myId != other.myId);
    }

inline void EVD_DproDownloadNameId::
Zap()
    {
    myId = BAD_DPRO_DOWNLOAD_NAME_ID;
    }

inline boolean EVD_DproDownloadNameId::
Valid() const
    {
    return (myId > BAD_DPRO_DOWNLOAD_NAME_ID);
    }


//defins the class to hold an array of dpro download name id handles
class EVD_DproDownloadNameIdArray : public IntArray
{
private:
    //disable the standard constructor, force to use ev_ShmDebugInfo version
    EVD_DproDownloadNameIdArray();
    EVD_DproDownloadNameIdArray(const EVD_DproDownloadNameIdArray&);
public:
    EVD_DproDownloadNameIdArray(const ev_ShmDebugInfo &debugInfo,
                               int step_size = 1,
                               int start_size = 0) 
        : IntArray(debugInfo, BAD_DPRO_DOWNLOAD_NAME_ID, step_size, start_size) {}
    //this is the copy constructor to be used
    EVD_DproDownloadNameIdArray(const EVD_DproDownloadNameIdArray &other,
                               const ev_ShmDebugInfo &debugInfo)
        : IntArray(other, debugInfo) {}
    EVD_DproDownloadNameIdArray& operator= (const EVD_DproDownloadNameIdArray&);
    EVD_DproDownloadNameId& operator[](int) const;
    
    //Add this function to avoid hiding-base-function warning for workshop 6.0
    EVD_DproDownloadNameId& operator[](int);

    EVD_DproDownloadNameId* GetArray() const; 
    int FindDproDownloadNameId(const EVD_DproDownloadNameId&);
};

//define the inlines for this class
inline EVD_DproDownloadNameId& EVD_DproDownloadNameIdArray::operator[] (int i) const
    {
    return *(EVD_DproDownloadNameId *)&IntArray::operator[](i);
    }

inline EVD_DproDownloadNameId& EVD_DproDownloadNameIdArray::operator[](int index) 
    {
    return (EVD_DproDownloadNameId &) IntArray::operator[](index); 
    }



//this class record the actual DPRO download name, a 1D shmptr list of this
//object is stored in TestProg_Stage2, right now, I have no idea how many
//download name may be used by customer, so for speed reason, I'll use a state
//machine (EVD_SymbolLookup) in TestProg_Stage2 to store the download names, it
//fast for symbol lookup but at the cost of more memory usage. If memory is a
//concern, I'll use a slower version of name lookup(through strcmp).
class EVD_DproDownloadName : public BaseSharedObject
{
private:
    sm_chrptr   downloadName;   //the download name
    EVD_DproDownloadNameId myNameId; //handle
    int         usageCount;

    //a good name should be at least 32 chars long and has no space or special
    //charactes, check for validity here
    enum NameType
    {
        NameValid,
        NameNull,
        NameTooLong,
        NameIllegal
    };

    //disable default/copy ctor and assignment
    EVD_DproDownloadName();
    EVD_DproDownloadName(const EVD_DproDownloadName &);
    EVD_DproDownloadName& operator= (const EVD_DproDownloadName&);
public:
    //the ctor to be used, but will only be called from the ctor of
    //EVD_DproDownloadNameId
    EVD_DproDownloadName(const char *name);
    ~EVD_DproDownloadName();

    //the following functions are defined in $ms/4gl/class/pat_support/DPRO_DownloadName.cxx
    //this is to tell if the name is ok: at most 32 characters long and only
    //alphanumeric(plus underscore).
    static boolean ValidName(const char *name);

    int GetUsageCount() const;
    int IncUsageCount();
    int DecUsageCount();
    
    const char* GetDownloadName() const;

    void SetMyNameId(EVD_DproDownloadNameId&);
    const EVD_DproDownloadNameId& GetMyNameId() const;
};


//inline functions
inline int EVD_DproDownloadName::
GetUsageCount() const
    {
    return usageCount;
    }

inline int EVD_DproDownloadName::
IncUsageCount()
    {
    return ++usageCount;
    }

inline int EVD_DproDownloadName::
DecUsageCount()
    {
    return --usageCount;
    }

inline const EVD_DproDownloadNameId & EVD_DproDownloadName::
GetMyNameId() const
    {
    return myNameId;
    }

inline void EVD_DproDownloadName::
SetMyNameId(EVD_DproDownloadNameId &id)
    {
    myNameId = id;
    }


//
// Local Variables:
// c-file-style: "ltx"
// End:
//
#endif

