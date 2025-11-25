#include <UTLProgramSection.h>
#include "vector"
#include "UnisonErrors.h"
#include <vector>
#include <map>
#include <stack>
#include <algorithm>

// enVision header file included for TR_DEBUG
#include <primitives.h>

using namespace std;


// This class stores Per Section Resource Usage details for Concurrent Test.
// The data stored in this class is accessed by lightweight wrapper class UTLProgramSection 
//     by using ID.  Ref to /vobs/objects/include/dev/UTLProgramSection for proper usage of this class.
class UTLInternalProgramSection 
{
    public:
        friend class UTLProgramSection;

        ///////// Usage Counters
        int IncrementUsage();
        int DecrementUsage();

        ///////// Identifier support
        unsigned int GetCacheId() const;
        unsigned int AllocCacheId();

        ///////// Data support (local for each UTLInternalProgramSection)
        void SetType(const UTLProgramSection::ProgramSectionType type);
        UTLProgramSection::ProgramSectionType GetType() const;
        void SetIParam(const std::string &sToken, const int iParam);
        const int GetIParam(const std::string &sToken) const;
        void SetSParam(const std::string &sToken, const std::string &sParam);
        const std::string GetSParam(const std::string &sToken) const;

        ///////// Hierarchical support
        bool AddSubSection(unsigned int sub);
        bool RemoveSubSection(unsigned int sub);
        bool RemoveAllSubSection();
        int GetNumSubSections() const;
        // returns id for object stored in which location. 
        unsigned int GetSubSectionId(const int which) const;    

        ///////// Bitfield support
        const boost::dynamic_bitset<> &GetBitSet(const std::string &SetName) const;
        void SetBitSet(const std::string &SetName, const boost::dynamic_bitset<> &bs);

        ///////// Dirty System support
        bool IsDirty() const;
        void UpdateFromSubSections();
        
        void debugDump(std::ostream &out) const;

    private:
        static unsigned int AllocId();
        static UTLInternalProgramSection *GetInternalObj(unsigned int id);

        void ChangeNotify();
        void SetUpToDate();     // Reset dirty flag

        UTLInternalProgramSection(unsigned int id);
        ~UTLInternalProgramSection();
        UTLInternalProgramSection & operator = (const UTLInternalProgramSection &ot);  
        UTLInternalProgramSection(const UTLInternalProgramSection &ot);

    private:
        static std::vector<UTLInternalProgramSection *> &Internals();
        static std::stack<unsigned int> FreeIds;
        static std::stack<unsigned int> FreeCacheIds;
        static unsigned int NextId;     
        static unsigned int NextCacheId;

        unsigned int ID;
        unsigned int CacheID;
        unsigned int UsageCount;
        bool ObjectDirty;
        std::vector<unsigned int> SubSections;
        std::vector<unsigned int> ParentSections;
        std::map<std::string, boost::dynamic_bitset<> > BitSetLookUp;
        UTLProgramSection::ProgramSectionType IdType;
        std::map<std::string, int> IParamLookUp;
        std::map<std::string, std::string> SParamLookUp;
}; // class UTLInternalProgramSection

typedef std::map<std::string, boost::dynamic_bitset<> >::const_iterator BitSetLookUp_citer;
typedef std::map<std::string, boost::dynamic_bitset<> >::iterator BitSetLookUp_iter;
typedef std::pair<std::string, boost::dynamic_bitset<> > BitSetLookUp_pair;
typedef std::vector<unsigned int>::const_iterator Sections_citer;
typedef std::vector<unsigned int>::iterator Sections_iter;
typedef std::map<std::string, int>::const_iterator IParamLookUp_citer;
typedef std::map<std::string, std::string>::const_iterator SParamLookUp_citer;

//-----------------------------------        
//   UTLInternalProgramSection
//-----------------------------------

// placing the static variable inside a function rather than making it a static class memmber makes valgrind happy.
std::vector<UTLInternalProgramSection *> &UTLInternalProgramSection::Internals()
{
    static vector<UTLInternalProgramSection *> *_Internals = new vector<UTLInternalProgramSection *>;
    return *_Internals;
};

std::stack<unsigned int> UTLInternalProgramSection::FreeIds;
std::stack<unsigned int> UTLInternalProgramSection::FreeCacheIds;
unsigned int UTLInternalProgramSection::NextId = 1;   // 0 reserved for Invalid Id
unsigned int UTLInternalProgramSection::NextCacheId = 1;   // 0 reserved for Invalid Id

static boost::dynamic_bitset<> empty_BitSet;

// ctor
UTLInternalProgramSection::
UTLInternalProgramSection(const unsigned int id)
    : ID(id), CacheID(0), UsageCount(0), ObjectDirty(true), SubSections(), ParentSections(), BitSetLookUp(),
      IdType (UTLProgramSection::PST_Invalid), IParamLookUp(), SParamLookUp()
{
    TR_DEBUG2 (EV_SID_SPARE2, BIT_0, FALSE, "UTLInternalProgramSection::UTLInternalProgramSection() - this = %X %d", this, ID);
}


// dtor
UTLInternalProgramSection::
~UTLInternalProgramSection()
{
    if ( ID > 0 )
    { 
        ObjectDirty = true;

        // de-link SubSections.
        RemoveAllSubSection();

        // de-link Parents
        while ( ParentSections.begin() !=ParentSections.end() )
        {
            UTLInternalProgramSection * parentObj =  UTLInternalProgramSection::GetInternalObj(*(--ParentSections.end()));
            if ( parentObj != NULL )
                parentObj->RemoveSubSection(ID);
        }

        BitSetLookUp.clear();  
        IParamLookUp.clear();  
        SParamLookUp.clear();  
        if ( CacheID > 0)       
            UTLInternalProgramSection::FreeCacheIds.push(CacheID);

        UTLInternalProgramSection::FreeIds.push(ID);
        UTLInternalProgramSection::Internals()[ID] = NULL;
        ID = 0;
        CacheID = 0;
        UsageCount = 0;
        IdType = UTLProgramSection::PST_Invalid;
    }
}
      
int UTLInternalProgramSection::
IncrementUsage()
{
    return ++UsageCount;
}

int UTLInternalProgramSection::
DecrementUsage()
{
    return --UsageCount;
}

unsigned int UTLInternalProgramSection::
GetCacheId() const
{
    return CacheID;
}

// static
unsigned int UTLInternalProgramSection::
AllocId()
{
    unsigned int tmp;
    if (UTLInternalProgramSection::FreeIds.empty())        // create new slot
    {
        tmp = UTLInternalProgramSection::NextId++;
        size_t sz = UTLInternalProgramSection::Internals().size();
        if ( sz <= tmp )
            UTLInternalProgramSection::Internals().resize(tmp+1, NULL);
    }
    else                        // assign obj to the existing slot
    {
        tmp = UTLInternalProgramSection::FreeIds.top();
        UTLInternalProgramSection::FreeIds.pop();
    }
    UTLInternalProgramSection *obj = new UTLInternalProgramSection(tmp);
    UTLInternalProgramSection::Internals()[tmp] = obj;       
    return tmp;
}
   
unsigned int UTLInternalProgramSection::
AllocCacheId()
{
    if (CacheID <=0)
    {
        if (UTLInternalProgramSection::FreeCacheIds.empty())
        {
            CacheID = UTLInternalProgramSection::NextCacheId++;
        }
        else
        {
            CacheID = UTLInternalProgramSection::FreeCacheIds.top();
            UTLInternalProgramSection::FreeCacheIds.pop();
        }    
    }
    return CacheID;
}

void UTLInternalProgramSection::
SetType(const UTLProgramSection::ProgramSectionType type)
{
    IdType = type;
}

UTLProgramSection::ProgramSectionType UTLInternalProgramSection::
GetType() const
{
    return (IdType);
}

void UTLInternalProgramSection::
SetIParam(const std::string &sToken, const int iParam)
{
    IParamLookUp[sToken] = iParam;
}

const int UTLInternalProgramSection::
GetIParam(const std::string &sToken) const
{
    IParamLookUp_citer iParamConstIter = IParamLookUp.find(sToken);
    if ( iParamConstIter != IParamLookUp.end() )
        return iParamConstIter->second;
    return (-1);    // sToken not found, return invalid (-1) IParam
}

void UTLInternalProgramSection::
SetSParam(const std::string &sToken, const std::string &sParam)
{
    SParamLookUp[sToken] = sParam;
}

const std::string UTLInternalProgramSection::
GetSParam(const std::string &sToken) const
{
    SParamLookUp_citer sParamConstIter = SParamLookUp.find(sToken);
    if ( sParamConstIter != SParamLookUp.end() )
        return sParamConstIter->second;
    return (std::string());    // sToken not found, return invalid (empty) SParam
}

bool UTLInternalProgramSection::
AddSubSection(unsigned int sub)
{
    bool ret = false;
    if ( (ID > 0) && (sub > 0) ) 
    {  
        Sections_citer c_iter = std::find (SubSections.begin(), SubSections.end(), sub);
        if (c_iter==SubSections.end())        // sub doesn't exist, add it to the list
        {
            UTLInternalProgramSection * subObj =  UTLInternalProgramSection::GetInternalObj(sub);
            if (subObj != NULL)
            {
                // add parent to child's list
                subObj->ParentSections.push_back(ID);
                // add child to parent's list
                SubSections.push_back(sub);
                ChangeNotify();
                ret = true;
            }
        }
    }
    return ret;
}

bool UTLInternalProgramSection::
RemoveSubSection(unsigned int sub)
{
    bool ret = false;
    if ( (ID > 0) && (sub > 0) ) 
    {     
        Sections_iter subIter = std::find (SubSections.begin(), SubSections.end(), sub);
        if (subIter!=SubSections.end())  // sub exists, remove from list
        {
            UTLInternalProgramSection * subObj =  GetInternalObj(sub);
            if (subObj != NULL)
            {
                // Remove parent from child's list
                Sections_iter iter = std::find (subObj->ParentSections.begin(), subObj->ParentSections.end(), ID);
                if (iter != subObj->ParentSections.end())
                    subObj->ParentSections.erase(iter);

                // For each SetName in child, clear the corresponding BitSet in Parent
                for (BitSetLookUp_iter iterChild = subObj->BitSetLookUp.begin(); iterChild != subObj->BitSetLookUp.end(); ++iterChild)
                {
                    BitSetLookUp_iter iterParent = BitSetLookUp.find(iterChild->first);
                    if ( iterParent != BitSetLookUp.end() ) 
                        iterParent->second.clear();                                            
                }
            }

            // Remove child from parent's list
            SubSections.erase(subIter);
        
            // Notify change to all parents upwards
            ChangeNotify();

            ret = true;
        }
    }
    return ret;
}

bool UTLInternalProgramSection::
RemoveAllSubSection()
{
    bool status = false;
    // de-link SubSections.
    while ( SubSections.begin() != SubSections.end() )
    {
        RemoveSubSection( *(--SubSections.end()) );
        status = true;
    }
    return (status);
}

// returns Number of SubSections
int UTLInternalProgramSection::
GetNumSubSections() const
{
    return SubSections.size();
}

// returns Id for the object stored in which location.  If Id is invalid return 0
unsigned int UTLInternalProgramSection::
GetSubSectionId(const int which) const
{
    unsigned int ret = 0;
    if ( which < SubSections.size() )
        ret = SubSections[which];
    return ret;         
}

// returns BitSet for given name
const boost::dynamic_bitset<> & UTLInternalProgramSection::
GetBitSet(const std::string &SetName) const
{
    BitSetLookUp_citer c_iter = BitSetLookUp.find(SetName);
    if ( c_iter != BitSetLookUp.end() )
        return c_iter->second;
    return empty_BitSet;    // SetName not found, return empty BitSet
}


void UTLInternalProgramSection::
SetBitSet(const std::string &SetName, const boost::dynamic_bitset<> &bs)
{
    if (SubSections.size() > 0)
    {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "SetBitSet() should be called on leaf nodes only", UTL::NO_SITES, UTL::UTL_VOID, __FILE__, __LINE__);  
    }
    else
    {
        bool change_notify = false;
        BitSetLookUp_iter iter;
        iter = BitSetLookUp.find(SetName);
        if (iter != BitSetLookUp.end())     // entry exists, update
        {  
            if (iter->second != bs)
            {
                iter->second = bs;
                change_notify = true;
            }
        }
        else                                // entry doesn't exist, add
        {
            BitSetLookUp.insert(BitSetLookUp_pair (SetName, bs));
            change_notify = true;
        }
        // Send notification only if there is any change
        if (change_notify == true)
        {
            ChangeNotify();
        }
    }
}

// static
UTLInternalProgramSection * UTLInternalProgramSection::
GetInternalObj(unsigned int id)
{
    UTLInternalProgramSection* pObj = NULL;
    if ( (id > 0) && (id < UTLInternalProgramSection::NextId) )
        pObj = UTLInternalProgramSection::Internals()[id];
    return pObj;
}

// checks if BitSet needs to be composed from its SubSections' BitSet
bool UTLInternalProgramSection::
IsDirty() const
{
    return ObjectDirty;
}

// Resets dirty flag
void UTLInternalProgramSection::
SetUpToDate()
{
    ObjectDirty = false;
}

// compose BitSet from SubSections' BitSet
void UTLInternalProgramSection::
UpdateFromSubSections()
{
    if (SubSections.size() == 0)
    {
        SetUpToDate();  
        return;
    }

    // update all children
    for (Sections_iter iter=SubSections.begin(); iter!=SubSections.end(); ++iter)
    {
        UTLInternalProgramSection * subObj = UTLInternalProgramSection::GetInternalObj(*iter);
        if (subObj!=NULL) 
            subObj->UpdateFromSubSections();                 
    }

    // clear BitSet if SetName exists in any of the SubSections (because we are going to recompose that BitSet from all SubSections)
    // There may be some BitSet that doesn't exist in any of the SubSections and we don't want to clear them.
    for (BitSetLookUp_iter iterParent = BitSetLookUp.begin(); iterParent != BitSetLookUp.end(); ++iterParent)
    {
        for (Sections_iter iter = SubSections.begin(); iter !=SubSections.end(); ++iter)
        {
            UTLInternalProgramSection * subObj =  UTLInternalProgramSection::GetInternalObj(*iter);
            if (subObj != NULL)
            {
                if ( subObj->BitSetLookUp.find(iterParent->first) != subObj->BitSetLookUp.end() )
                {
                    iterParent->second.clear();  // SetName appears in atleast one SubSection, zap it, move on to next BitSet
                    break;                   
                }
            }
        }       
    }
   
    // compose BitSet from SubSections' BitSet
    for (Sections_iter iter = SubSections.begin(); iter !=SubSections.end(); ++iter)
    {
        UTLInternalProgramSection * subObj =  UTLInternalProgramSection::GetInternalObj(*iter);
        if ( subObj != NULL)
        {
            for (BitSetLookUp_iter iterChild = subObj->BitSetLookUp.begin(); iterChild != subObj->BitSetLookUp.end(); ++iterChild)
            {
                BitSetLookUp_iter iterParent = BitSetLookUp.find(iterChild->first);
                if ( iterParent != BitSetLookUp.end() ) // entry already exists, update BitSet
                {
                    // boost requires both operands to be of same size
                    boost::dynamic_bitset<> tempBitSet = iterChild->second;
                    if (tempBitSet.size() > iterParent->second.size())    
                        iterParent->second.resize(tempBitSet.size(), false);
                    else
                        tempBitSet.resize(iterParent->second.size(), false);   

                    iterParent->second |= tempBitSet;                     
                }
                else    // entry doesn't exist, add 
                {
                    BitSetLookUp.insert(BitSetLookUp_pair(iterChild->first, iterChild->second));
                }
            }   // for iterChild         
        }
    }   // for iter
   
    SetUpToDate();       
}

// Propagate dirty flag to all parents recursively
void UTLInternalProgramSection::
ChangeNotify()
{
    if (ObjectDirty)
        return;

    ObjectDirty = true;  

    // update all parents
    for (Sections_iter iter=ParentSections.begin(); iter!=ParentSections.end(); ++iter)
    {
        UTLInternalProgramSection * parentObj = UTLInternalProgramSection::GetInternalObj(*iter);
        if (parentObj!=NULL) 
            parentObj->ChangeNotify();                 
    }   
}

// dump the content of the object
void UTLInternalProgramSection::
debugDump (std::ostream &out) const
{   
    out << "UTLInternalProgramSection::debugDump(), ID: " << ID << " Type: " << UTLProgramSection::GetTypeString(GetType()) 
        << " CacheID: " << CacheID << " UsageCount: " << UsageCount << " ObjectDirty: " << ( ObjectDirty ? "Yes" : "No" ) << std::endl;

    out << "IParamLookup: " << std::endl;
    for ( IParamLookUp_citer c_iter = IParamLookUp.begin(); c_iter != IParamLookUp.end(); ++c_iter )
        out  << "   " << (c_iter->first ) << ": " <<  (c_iter->second ) << std::endl;

    out << "SParamLookup: " << std::endl;
    for ( SParamLookUp_citer c_iter = SParamLookUp.begin(); c_iter != SParamLookUp.end(); ++c_iter )
        out  << "   " << (c_iter->first ) << ": " <<  (c_iter->second ) << std::endl;

    out << "SubSections: "; 
    for ( Sections_citer c_iter = SubSections.begin(); c_iter!=SubSections.end(); ++c_iter )
    {
        if (c_iter != SubSections.begin())
            out << ", ";
        out << (*c_iter );
    }
    out << std::endl;

    out << "ParentSections: "; 
    for ( Sections_citer c_iter = ParentSections.begin(); c_iter!=ParentSections.end(); ++c_iter )
    {
        if (c_iter != ParentSections.begin())
            out << ", ";
        out << (*c_iter );
    }
    out << std::endl;

    out << "BitSetLookUp: " << std::endl;
    for ( BitSetLookUp_citer c_iter = BitSetLookUp.begin(); c_iter != BitSetLookUp.end(); ++c_iter )
    {
        std::string str;
        to_string(c_iter->second, str);
        cout << "   " << (c_iter->first).c_str() << ": " << str.c_str() << std::endl;
    }

    out << "End of UTLInternalProgramSection::debugDump()" << std::endl;
}

//-----------------------------------        
//   UTLProgramSection
//-----------------------------------

// ctor
UTLProgramSection::
UTLProgramSection(unsigned int id /*= 0*/)
: ID(id)
{
    if ( ID > 0 )
    {
        // If user passed-in ID>0 and Internal data object doesn't exist, Reset ID 
        //                      User has to call AllocId() explicitely to create new Internal object.
        // If exists, bump Reference count
        UTLInternalProgramSection *pInternal = UTLInternalProgramSection::GetInternalObj(ID);
        if (pInternal == NULL)  
            ID = 0;
        else
            AddAdditionalUsage();
    }   
    TR_DEBUG2 (EV_SID_SPARE2, BIT_0, FALSE, "UTLProgramSection::UTLProgramSection() - this = %X %d", this, ID); 
}

// copy ctor
UTLProgramSection::
UTLProgramSection(const UTLProgramSection &ot)
: ID(ot.ID)
{
    if (ID > 0)        
        AddAdditionalUsage();   // bump Reference count

    TR_DEBUG2 (EV_SID_SPARE2, BIT_0, FALSE, "UTLProgramSection::UTLProgramSection() - this = %X %d", this, ID);
}

// dtor
UTLProgramSection::
~UTLProgramSection()
{
    if (ID > 0)
    {
        RemoveAdditionalUsage();
        ID = 0;
    }
}

// assignment op
UTLProgramSection & UTLProgramSection::
operator= (const UTLProgramSection &ot)
{
    return UTLProgramSection::operator=(ot.GetId());
}

// assignment op
UTLProgramSection & UTLProgramSection::
operator= (const unsigned int id) 
{
    // decrement usage on Old id
    if (ID > 0)
        RemoveAdditionalUsage();

    // increment usage on New id
    ID = id;
    if (ID > 0)
        AddAdditionalUsage();

    return (*this);
}

// casting operator to get ID back
UTLProgramSection::
operator unsigned int() const
{
    return ID;
}

void UTLProgramSection::
AddAdditionalUsage()
{
    UTLInternalProgramSection *pInternal = UTLInternalProgramSection::GetInternalObj(ID);
    if (pInternal != NULL)
        pInternal->IncrementUsage();
}

void UTLProgramSection::
RemoveAdditionalUsage()
{
    UTLInternalProgramSection *pInternal = UTLInternalProgramSection::GetInternalObj(ID);
    if (pInternal != NULL)
    {
        int usage = pInternal->DecrementUsage();
        // if last usage is removed, delete internal data object and make Id class Invalid
        if (usage <=0)
        {
            delete pInternal;
            ID = 0;
        }
    }    
}

// true if ID > 0 i.e the internal object already exists
bool UTLProgramSection::
Valid() const
{
    return (ID > 0);
}

// returs ID
unsigned int UTLProgramSection::
GetId() const
{
    return ID;
}

// returns CacheID
unsigned int UTLProgramSection::
GetCacheId() const
{
    unsigned int ret = 0;
    UTLInternalProgramSection *pInternal = UTLInternalProgramSection::GetInternalObj(ID);
    if (pInternal != NULL)
        ret = pInternal->GetCacheId();
    return ret;   
}

// if id is Invalid (ID==0), assign new id and create new internal data object
unsigned int UTLProgramSection::
AllocId()
{
    if (ID <= 0)
    {
        ID = UTLInternalProgramSection::AllocId();
        AddAdditionalUsage();       
    }
    return ID;
}

unsigned int UTLProgramSection::
AllocCacheId()
{
    unsigned int ret = 0;
    UTLInternalProgramSection *pInternal = UTLInternalProgramSection::GetInternalObj(ID);
    if (pInternal != NULL)
        ret = pInternal->AllocCacheId();
    return ret;   
}

// **********************************
//    Data support (local for each UTLProgramSection)
// **********************************
void UTLProgramSection::
SetType(const UTLProgramSection::ProgramSectionType type)
{
    UTLInternalProgramSection *pInternal = UTLInternalProgramSection::GetInternalObj(ID);
    if (pInternal != NULL) {
        pInternal->SetType(type);
    }
}

UTLProgramSection::ProgramSectionType UTLProgramSection::
GetType() const
{
    UTLProgramSection::ProgramSectionType ret = PST_Invalid;
    UTLInternalProgramSection *pInternal = UTLInternalProgramSection::GetInternalObj(ID);
    if (pInternal != NULL) {
        ret = pInternal->GetType();
    }
    return (ret);
}

std::string UTLProgramSection::
GetTypeString(UTLProgramSection::ProgramSectionType type) 
{
    switch (type) {
    case UTLProgramSection::PST_TestGroup: return "TestGroup";
    case UTLProgramSection::PST_CTestGroup: return "CTestGroup";
    case UTLProgramSection::PST_DigitalSetup: return "DigitalSetup";
    case UTLProgramSection::PST_CSection: return "CSection";
    default: return "Invalid"; }   
}

// Adds the general purpose integer parameter to the ID
// Valid index value is >= 0
void UTLProgramSection::
SetIParam(const std::string &sToken, const int iParam)
{
    UTLInternalProgramSection *pInternal = UTLInternalProgramSection::GetInternalObj(ID);
    if (pInternal != NULL) {
        pInternal->SetIParam(sToken, iParam);
    }
}

// Returns the general purpose integer parameter from the ID
// Returns -1, if index is invalid or index'th integer parameter is not set
const int UTLProgramSection::
GetIParam(const std::string &sToken) const
{
    int iParam = -1;
    UTLInternalProgramSection *pInternal = UTLInternalProgramSection::GetInternalObj(ID);
    if (pInternal != NULL) {
        iParam = pInternal->GetIParam(sToken);
    }
    return (iParam);
}

// Adds the general purpose string parameter to the ID
// Valid index value is >= 0
void UTLProgramSection::
SetSParam(const std::string &sToken, const std::string &sParam)
{
    UTLInternalProgramSection *pInternal = UTLInternalProgramSection::GetInternalObj(ID);
    if (pInternal != NULL) {
        pInternal->SetSParam(sToken, sParam);
    }
}

// Returns the general purpose string parameter from the ID
// Returns empty string, if index is invalid or index'th string parameter is not set
const std::string UTLProgramSection::
GetSParam(const std::string &sToken) const
{
    std::string sParam;
    UTLInternalProgramSection *pInternal = UTLInternalProgramSection::GetInternalObj(ID);
    if (pInternal != NULL) {
        sParam = pInternal->GetSParam(sToken);
    }
    return (sParam);
}

bool UTLProgramSection::
AddSubSection(const UTLProgramSection &sub)
{
    bool ret = false;  
    UTLInternalProgramSection *pInternal = UTLInternalProgramSection::GetInternalObj(ID);
    if (pInternal != NULL)
        ret = pInternal->AddSubSection(sub.GetId());
    return ret;       
}

bool UTLProgramSection::
RemoveSubSection(const UTLProgramSection &sub)
{
    bool ret = false;
    UTLInternalProgramSection *pInternal = UTLInternalProgramSection::GetInternalObj(ID);
    if (pInternal != NULL)
        ret = pInternal->RemoveSubSection(sub.GetId());
    return ret;       
}

bool UTLProgramSection::
RemoveAllSubSection()
{
    bool ret = false;
    UTLInternalProgramSection *pInternal = UTLInternalProgramSection::GetInternalObj(ID);
    if (pInternal != NULL)
        ret = pInternal->RemoveAllSubSection();
    return ret;       
}

int UTLProgramSection::
GetNumSubSections() const
{
    int ret = 0;
    UTLInternalProgramSection *pInternal = UTLInternalProgramSection::GetInternalObj(ID);
    if (pInternal != NULL)
        ret = pInternal->GetNumSubSections();
    return ret;
}

// returns id for object stored in which location
unsigned int UTLProgramSection::
GetSubSectionId(const int which) const
{
    unsigned int ret = 0;
    UTLInternalProgramSection *pInternal = UTLInternalProgramSection::GetInternalObj(ID);
    if (pInternal != NULL)
        ret = pInternal->GetSubSectionId(which);
    return ret;
}

const boost::dynamic_bitset<> & UTLProgramSection::
GetBitSet(const std::string &SetName) const
{
    UTLInternalProgramSection *pInternal = UTLInternalProgramSection::GetInternalObj(ID);
    if (pInternal != NULL)
        return pInternal->GetBitSet(SetName);
    return empty_BitSet;    // return empty BitSet
}

void UTLProgramSection::
SetBitSet(const std::string &SetName, const boost::dynamic_bitset<> &bs)
{
    UTLInternalProgramSection *pInternal = UTLInternalProgramSection::GetInternalObj(ID);
    if (pInternal != NULL)
        pInternal->SetBitSet(SetName, bs);
}

void UTLProgramSection::
Print() const
{
    UTLInternalProgramSection *pInternal = UTLInternalProgramSection::GetInternalObj(ID);
    if (pInternal != NULL)
        pInternal->debugDump(std::cout);
}

bool UTLProgramSection::
IsDirty() const
{
    bool ret = false;
    UTLInternalProgramSection *pInternal = UTLInternalProgramSection::GetInternalObj(ID);
    if (pInternal != NULL)
        ret = pInternal->IsDirty();
    return ret;
}

void UTLProgramSection::
UpdateFromSubSections()
{
    UTLInternalProgramSection *pInternal = UTLInternalProgramSection::GetInternalObj(ID);
    if (pInternal != NULL)
        pInternal->UpdateFromSubSections();
}

