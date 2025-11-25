#pragma once
// ****************************** Unison ***************************************
// VarSLSupport.h
// Internal "SL" structured variable definitions
// ****************************** Unison ***************************************

#include <cstring>
#include <VarSupport.h>
#include "templates/VarCommonMultisite.h"
#include "VarInternals.h"

// ***************************************************************************** 
// utl_BasicSL class - Basic siteless std::list.

template<UTL::SV_TYPE VT> class utl_BasicLIter;   // forward reference

template<UTL::SV_TYPE VT> 
class utl_BasicSL : public utl_BasicVar {
    public:
        // Config
        static const UTL::SV_TYPE TYPE = VT;
        static const UTL::SV_CONFIG CFG = UTL::SV_LIST_S;
    private:
        // Typedefs
        typedef sv_traits::types<TYPE,CFG> traits;
        typedef typename traits::data_type ST;
        typedef typename traits::external_type CV;
        typedef typename sv_traits::types<TYPE,UTL::SV_SCALAR_S>::external_type SV;

        typedef LTXC::ExtendedData<VT> EXTTYPE;
        typedef utl_BasicSL INT;
    public:
        utl_BasicSL(int size) : utl_BasicVar(VT, UTL::SV_LIST_S), List(size), Refs(), Ext(), DataConfig(UTL::SV_LIST_S), SingleValueData(), SingleValue(false)
        {
        }
        utl_BasicSL(int size, const ST &val) : utl_BasicVar(VT, UTL::SV_LIST_S), List(size, val), Refs(), Ext(), DataConfig(UTL::SV_LIST_S), SingleValueData(), SingleValue(false)
        {
            SetSingleValueST(val);
        }
        utl_BasicSL(const utl_BasicSL &ot) : utl_BasicVar(VT, UTL::SV_LIST_S), List(ot.List), Refs(), Ext(ot.Ext), DataConfig(UTL::SV_LIST_S), SingleValueData(), SingleValue(false)
        {
            SetSingleValueOT(ot);
        }
        utl_BasicSL(const utl_BasicSL &ot, UTL::SV_CONTENT content) : utl_BasicVar(VT, UTL::SV_LIST_S), List(), Refs(), Ext(ot.Ext), DataConfig(UTL::SV_LIST_S), SingleValueData(), SingleValue(false)
        {
            if (content == UTL::SV_CONTENT_KEEP)
                List = ot.List;
            SetSingleValueOT(ot);
        }
        virtual ~utl_BasicSL()                                                          { }
        virtual bool AddRef(utl_BasicRef &ref) const
        {
            ((utl_BasicSL *) this) -> Refs.push_back(&ref);
            ((utl_BasicSL *) this) -> IncRefs();
            return true;
        }
        virtual bool DelRef(utl_BasicRef &ref) const
        {
            ((utl_BasicSL *) this) -> Refs.remove(&ref);
            ((utl_BasicSL *) this) -> DecRefs();
            return true;
        }
        virtual const UTL::StringS GetText() const
        { 
            std::stringstream strm;
            if (List.empty())
                strm << "[]";
            else if (List.size() <= 8) {
                typename std::vector<ST>::const_iterator it1 = List.begin();
                strm << "[" << *it1++;
                for (; it1 != List.end(); ++it1) 
                     strm << ", " << *it1;
                strm << "]";
            }
            else
                strm << "[" << List.front() << ".." << List.back() << "]";
            UTL::StringS temp = strm.str().c_str(); 
            return temp;
        }
        virtual void Print(std::ostream & st = std::cout) const
        { 
            st << (const char *)GetText(); 
        }
        virtual void CopyContent(const utl_BasicVar &ot)                        
        {
            if ((ot.GetType() == VT) && (ot.GetConfig() == UTL::SV_LIST_S))
                *this = *((utl_BasicSL *)&ot);
        }
        virtual bool Compare(const utl_BasicVar &ot) const
        { 
            if ((ot.GetType() == VT) && (ot.GetConfig() == UTL::SV_LIST_S))
                return (*this == *((utl_BasicSL *)&ot));
            return false;
        }
        virtual int GetDimension(int dim) const // dim 0 is number of dimensions, dim 1 - 3 are dimension sizes
        {
            return (dim == 0) ? 1 : (dim == 1) ? GetSize() : 0;
        } 
                                                // Special operators
        ST &operator [] (int loc)
        {
            UnsetSingleValue();
            if (loc < List.size())
                return List[loc];
            utl_SVReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Attempt to index beyond array");
            static ST retval;
            retval = ST();
            return retval;
        }
        const ST operator [] (int loc) const
        {
            if (loc < List.size())
                return List[loc];
            utl_SVReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Attempt to index beyond array");
            return ST();
        }
        bool operator == (const ST &val) const
        {
            for (typename std::vector<ST>::const_iterator it1 = List.begin(); it1 != List.end(); ++it1)
                if ((*it1 == val) == false)
                    return false;
            return true;
        }
        bool operator == (const utl_BasicSL &ot) const    { return List == ot.List; }
        bool operator != (const ST &val) const
        {
            for (typename std::vector<ST>::const_iterator it1 = List.begin(); it1 != List.end(); ++it1)
                if ((*it1 != val) == false)
                    return false;
            return true;
        }
        bool operator != (const utl_BasicSL &ot) const    { return List != ot.List; }
        bool operator < (const ST &val) const
        {
            for (typename std::vector<ST>::const_iterator it1 = List.begin(); it1 != List.end(); ++it1)
                if ((*it1 < val) == false)
                    return false;
            return true;
        }
        bool operator < (const utl_BasicSL &ot) const             { return List < ot.List; }
        bool operator <= (const ST &val) const
        {
            for (typename std::vector<ST>::const_iterator it1 = List.begin(); it1 != List.end(); ++it1)
                if ((*it1 <= val) == false)
                    return false;
            return true;
        }
        bool operator <= (const utl_BasicSL &ot) const    { return List <= ot.List; }
        bool operator > (const ST &val) const
        {
            for (typename std::vector<ST>::const_iterator it1 = List.begin(); it1 != List.end(); ++it1)
                if ((*it1 > val) == false)
                    return false;
            return true;
        }
        bool operator > (const utl_BasicSL &ot) const             { return List > ot.List; }
        bool operator >= (const ST &val) const
        {
            for (typename std::vector<ST>::const_iterator it1 = List.begin(); it1 != List.end(); ++it1)
                if ((*it1 >= val) == false)
                    return false;
            return true;
        }
        bool operator >= (const utl_BasicSL &ot) const    { return List >= ot.List; }
        utl_BasicSL &operator = (ST val)
        { 
            SetSingleValueST(val);
            SetVoid(false);
            List.clear(); 
            List.push_back(val); 
            return *this; 
        }
        utl_BasicSL &operator = (const utl_BasicSL &ot)
        { 
            SetSingleValueOT(ot);
            SetVoid(ot.IsVoid());
            List = ot.List;
            Ext = ot.Ext;
            return *this; 
        }
        utl_BasicSL &operator += (ST val)
        {
            if (SingleValue && SingleValueData != val)
                UnsetSingleValue();

            List.push_back(val);
            return *this;
        }
        template<UTL::SV_TYPE OTYPE>
        utl_BasicSL &operator += (const utl_BasicSL<OTYPE> &ot)
        {
            if (IsSingleValue() && (!ot.IsSingleValue() || SingleValueData != ot.GetSingleValue()))
                UnsetSingleValue();
            typedef typename utl_BasicSL<OTYPE>::ST O_ST;

            for (typename std::vector<O_ST>::const_iterator it1 = ot.List.begin(); it1 != ot.List.end(); ++it1)
                List.push_back((*it1));
            return *this;
        }
        utl_BasicSL &operator -= (ST val)
        { 
            for (typename std::vector<ST>::iterator it1 = List.begin(); (it1 != List.end()) && !List.empty();)
                if ((*it1) == val)
                    List.erase(it1); 
                else
                    ++it1;
            return *this; 
        }
        template<UTL::SV_TYPE OTYPE>
        utl_BasicSL &operator -= (const utl_BasicSL<OTYPE> &ot)
        {
            typedef typename utl_BasicSL<OTYPE>::ST O_ST;
            for (typename std::vector<ST>::iterator it1 = List.begin(); (it1 != List.end()) && !List.empty();) {
                bool found = false;
                for (typename std::vector<O_ST>::const_iterator it2 = ot.List.begin(); it2 != ot.List.end(); ++it2) {
                    if ((*it1) == (*it2)) {
                        List.erase(it1); 
                        found = true;
                        break;
                    }
                }
                if (found == false)
                    ++it1;
            }
            return *this;
        }
        bool Empty() const                                              { return List.empty(); }
        int GetSize() const                                             { return List.size(); }

        int GetSize(int dim) const
        {
            if (dim == 0 || dim == 1)
                return GetSize();
            return 0;
        }
        const UTL::IntS Find(const ST &val, int pos) const
        {
            UTL::IntS temp = -1;
            if ((pos >= 0) && (pos < List.size()) && (List.empty() == false)) {
                int cnt = 0;
                for (typename std::vector<ST>::const_iterator it1 = List.begin(); it1 != List.end(); ++it1) {
                    if ((cnt >= pos) && (*it1 == val)) {
                        temp = cnt;
                        return temp;
                    }
                    cnt++;
                }
            }
            return temp;
        }
        const UTL::IntS RFind(const ST &val, int pos) const
        {
            UTL::IntS temp = -1;
            if (pos == -1)
                pos = List.size() - 1;  
            if ((pos >= 0) && (pos < List.size()) && (List.empty() == false)) {
                int cnt = List.size() - 1;
                for (typename std::vector<ST>::const_reverse_iterator it1 = List.rbegin(); it1 != List.rend(); ++it1) {
                    if ((cnt <= pos) && (*it1 == val)) {
                        temp = cnt;
                        return temp;
                    }
                    cnt--;
                }
            }
            return temp;
        }
        const UTL::IntS Count(const ST &val) const
        {
            int cnt = 0;
            for (typename std::vector<ST>::const_iterator it1 = List.begin(); it1 != List.end(); ++it1)
                if (*it1 == val)
                    cnt++;
            UTL::IntS temp = cnt;
            return temp;
        }
        void PushFront(const ST &val)
        { 
            UnsetSingleValue();
            SetVoid(false);
            List.insert(List.begin(), val);
        }
        void PushFront(const CV &ot)
        { 
            UnsetSingleValue();
            SetVoid(false);
            utl_BasicSL<VT> *ptr = dynamic_cast<utl_BasicSL<VT> *>(utl_BackDoor(ot).GetRawPtr());
            if (ptr)
                List.insert(List.begin(), ptr->List.begin(), ptr->List.end());
        }
        void PushFront(const utl_BasicSL &ot)
        { 
            UnsetSingleValue();
            SetVoid(false);
            List.insert(List.begin(), ot.List.begin(), ot.List.end());
        }
        SV PopFront()
        { 
            if (List.empty() == false) {
                SV temp( ((const std::vector<ST>&)List).front()); 
                typename std::vector<ST>::iterator it1 = List.begin();
                List.erase(it1);
                return temp; 
            }
            utl_SVReportError(UTL_ERR_INSUFFICIENT_DATA, "Attempt to PopFront from an empty std::list.");
            return UTL::UTL_VOID;
        }
        SV Front() const                                          { SV temp(List.front()); return temp; }
        void PushBack(const ST &val)
        {
            UnsetSingleValue();
            SetVoid(false);
            List.push_back(val);
        }
        void PushBack(const CV &ot)
        { 
            UnsetSingleValue();
            SetVoid(false);
            utl_BasicSL<VT> *ptr = dynamic_cast<utl_BasicSL<VT> *>(utl_BackDoor(ot).GetRawPtr());
            if (ptr)
            {
                for (typename std::vector<ST>::const_iterator it1 = ptr->List.begin(); it1 != ptr->List.end(); ++it1)
                    List.push_back(*it1);
            }
        }
        void PushBack(const utl_BasicSL &ot)
        { 
            UnsetSingleValue();
            SetVoid(false);
            for (typename std::vector<ST>::const_iterator it1 = ot.List.begin(); it1 != ot.List.end(); ++it1)
                List.push_back(*it1);
        }
        SV PopBack()                                              
        { 
            if (List.empty() == false) {
                SV temp( ((const std::vector<ST>&)List).back()); 
                List.pop_back();
                return temp;
            }
            utl_SVReportError(UTL_ERR_INSUFFICIENT_DATA, "Attempt to PopBack from an empty std::list.");
            return UTL::UTL_VOID;
        }
        SV Back() const                                           { SV temp(List.back());  return temp; }
        void Erase()                                              { List.clear(); }
        void Resize(int size, UTL::SV_CONTENT content = UTL::SV_CONTENT_LOSE)
        {
            UnsetSingleValue();
            SetVoid(false);
            List.resize(size);
            NotifyRefsOfChange();
        }
        void Resize(int size, const ST &val, UTL::SV_CONTENT content = UTL::SV_CONTENT_LOSE)
        { 
            if (content == UTL::SV_CONTENT_KEEP && IsSingleValue())
            {
                if (GetSingleValue() != val)
                    UnsetSingleValue();
            }
            else if (content == UTL::SV_CONTENT_LOSE || List.size() <= 1)
                SetSingleValueST(val);
            else if (content == UTL::SV_CONTENT_LOSE_NO_INIT)
                UnsetSingleValue();

            SetVoid(false);
            if (content == UTL::SV_CONTENT_LOSE || List.size() == 0)
                List.assign(size, val);
            else if (content == UTL::SV_CONTENT_LOSE_NO_INIT)
                List.resize(size);
            else
                List.resize(size,val);

            NotifyRefsOfChange();
        }
        void Resize(int size, const UTL::BasicEnumS & ot, UTL::SV_CONTENT content = UTL::SV_CONTENT_LOSE)
        {
            Resize(size,ot.GetIntVal(),content);
        }
        inline bool AnyEqual(const ST &val) const
        {
            for (typename std::vector<ST>::const_iterator it1 = List.begin(); it1 != List.end(); ++it1)
                if (*it1 == val)
                    return true;
            return false;
        }
        inline bool AnyEqual(const utl_BasicSL &ot) const
        {
            if (GetSize() == ot.GetSize())
            {
                for (typename std::vector<ST>::const_iterator it1 = List.begin(); it1 != List.end(); ++it1)
                    for (typename std::vector<ST>::const_iterator it2 = ot.List.begin(); it2 != ot.List.end(); ++it2)
                        if (*it1 == *it2)
                            return true;
            }
            return false;
        }
        inline bool AllNotEqual(const ST &val) const
        {
            return !AnyEqual(val);
        }
        inline bool AllNotEqual(const utl_BasicSL &ot) const
        {
            return !AnyEqual(ot);
        }
        inline bool AnyLess(const ST &val) const
        {
            for (typename std::vector<ST>::const_iterator it1 = List.begin(); it1 != List.end(); ++it1)
                if (*it1 < val)
                    return true;
            return false;
        }
        inline bool AnyLess(const utl_BasicSL &ot) const
        {
            if (GetSize() == ot.GetSize())
            {
                for (typename std::vector<ST>::const_iterator it1 = List.begin(); it1 != List.end(); ++it1)
                    for (typename std::vector<ST>::const_iterator it2 = ot.List.begin(); it2 != ot.List.end(); ++it2)
                        if (*it1 < *it2)
                            return true;
            }
            return false;
        }
        inline bool AnyLessOrEqual(const ST &val) const
        {
            for (typename std::vector<ST>::const_iterator it1 = List.begin(); it1 != List.end(); ++it1)
                if (*it1 <= val)
                    return true;
            return false;
        }
        inline bool AnyLessOrEqual(const utl_BasicSL &ot) const
        {
            if (GetSize() == ot.GetSize())
            {
                for (typename std::vector<ST>::const_iterator it1 = List.begin(); it1 != List.end(); ++it1)
                    for (typename std::vector<ST>::const_iterator it2 = ot.List.begin(); it2 != ot.List.end(); ++it2)
                        if (*it1 <= *it2)
                            return true;
            }
            return false;
        }
        inline bool AnyGreater(const ST &val) const
        {
            for (typename std::vector<ST>::const_iterator it1 = List.begin(); it1 != List.end(); ++it1)
                if (*it1 > val)
                    return true;
            return false;
        }
        inline bool AnyGreater(const utl_BasicSL &ot) const
        {
            if (GetSize() == ot.GetSize())
            {
                for (typename std::vector<ST>::const_iterator it1 = List.begin(); it1 != List.end(); ++it1)
                    for (typename std::vector<ST>::const_iterator it2 = ot.List.begin(); it2 != ot.List.end(); ++it2)
                        if (*it1 > *it2)
                            return true;
            }
            return false;
        }
        inline bool AnyGreaterOrEqual(const ST &val) const
        {
            for (typename std::vector<ST>::const_iterator it1 = List.begin(); it1 != List.end(); ++it1)
                if (*it1 >= val)
                    return true;
            return false;
        }
        inline bool AnyGreaterOrEqual(const utl_BasicSL &ot) const
        {
            if (GetSize() == ot.GetSize())
            {
                for (typename std::vector<ST>::const_iterator it1 = List.begin(); it1 != List.end(); ++it1)
                    for (typename std::vector<ST>::const_iterator it2 = ot.List.begin(); it2 != ot.List.end(); ++it2)
                        if (*it1 >= *it2)
                            return true;
            }
            return false;
        }
        void Sort(bool asc, bool rem_red)
        {
            int size = List.size();
            if (size > 2) {
                int ii = 0;
                int *sort = (int *)alloca(size * sizeof(int));
                memset(sort, 0, size * sizeof(int));
                for (ii = 0; ii < (size - 1); ii++) {
                    for (int zz = ii + 1; zz < size; zz++) {
                        if (asc) {
                            if (List[zz] < List[ii])
                                sort[ii]++;
                            else
                                sort[zz]++;
                        }
                        else {
                            if (List[zz] > List[ii])
                                sort[ii]++;
                            else
                                sort[zz]++;
                        }
                    }
                }
                if (rem_red) {
                    int dec = 0;
                    int *decs = (int *)alloca(size * sizeof(int));
                    int *sort2 = (int *)alloca(size * sizeof(int));
                    for (ii = 0; ii < size; ii++)
                        sort2[sort[ii]] = ii;
                    for (ii = 1; ii < size; ii++) {
                        if (List[sort2[ii]] == List[sort2[ii - 1]])
                            decs[dec++] = ii;
                    }
                    for (ii = 0; ii < dec; ii++)
                        sort2[decs[ii]] = -1;
                    std::vector<ST> varr = List;
                    if (dec > 0)
                        List.resize(size - dec);
                    int cnt = 0; 
                    for (ii = 0; ii < size; ii++)
                        if (sort2[ii] >= 0)
                            List[cnt++] = varr[sort2[ii]];
                }
                else {
                    std::vector<ST> varr = List;
                    for (ii = 0; ii < size; ii++)
                        List[sort[ii]] = varr[ii];
                }
            }
            else if (size == 2) {
                if (List[0] == List[1]) {
                     if (rem_red)
                        List.pop_back();
                }
                else if (asc && (List[0] > List[1])) {
                    ST temp = List[0];
                    List[0] = List[1];
                    List[1] = temp;
                }
                else if (List[0] < List[1]) {
                    ST temp = List[0];
                    List[0] = List[1];
                    List[1] = temp;
                }
            }
        }
        void AscendingSort(bool rem_red)
        {
            Sort(true,rem_red);
        }
        void DescendingSort(bool rem_red)
        {
            Sort(false,rem_red);
        }
        static utl_BasicSL *ObtainObj()
        {
            return ObtainObj(0);
        }
        static utl_BasicSL *ObtainObj(int size)
        {
            INT * ret = new utl_BasicSL(size);
            return ret;
        }
        static utl_BasicSL *ObtainObj(int size, ST v1)
        {
            INT * ret = new utl_BasicSL(size, v1);
            return ret;
        }
        static utl_BasicSL *ObtainObj(int size, const UTL::BasicEnumS & ot)
        {
            return ObtainObj(size,ot.GetIntVal());
        }
        static utl_BasicSL *ObtainObj(const utl_BasicSL &ot)
        {
            INT * ret = new utl_BasicSL(ot);
            return ret;
        }
        static utl_BasicSL *ObtainObj(const utl_BasicSL &ot, UTL::SV_CONTENT content)
        {
            INT * ret = new utl_BasicSL(ot, content);
            return ret;
        }
        virtual void Cleanup()
        {
            UnsetSingleValue();
            Ext.Clear();
        }
        virtual void Reclaim()                                                  
        { 
            Cleanup();
            NotifyRefsOfDelete();
            delete this;
        }
        UTL::hdr_handle SmartCopy(utl_BasicSL *&ptr, const CV & ot) {
            InSmartCopyContext smartCopyContext;
            utl_SVHdr ohd = utl_BackDoor(ot).GetHdr();
            ptr = ObtainObj(*this);
            DecCopys();
            utl_SVHdr hd(ptr->GetType(), ptr->GetConfig(), ptr);
            hd.RD.IsSlave = ohd.RD.IsSlave;
            return hd.HD;
        }
        UTL::hdr_handle SmartCopy(utl_BasicSL *&ptr, const CV & ot, UTL::SV_CONTENT content) {
            InSmartCopyContext smartCopyContext;
            utl_SVHdr ohd = utl_BackDoor(ot).GetHdr();
            ptr = ObtainObj(*this, content);
            DecCopys();
            utl_SVHdr hd(ptr->GetType(), ptr->GetConfig(), ptr);
            hd.RD.IsSlave = ohd.RD.IsSlave;
            return hd.HD;
        }
        virtual UTL::BasicVar *GetSlaveVar(UTL::SITE site)
        {
            return NULL;
        }
        virtual const UTL::BasicVar *GetSlaveVar(UTL::SITE site) const
        {
            return NULL;
        }
        virtual UTL::hdr_handle ForceCopy(utl_BasicVar *&ptr) {
            return SmartCopy((utl_BasicSL *&)ptr, UTL::UTL_VOID);
        }
        void NotifyRefsOfChange()
        {
            if (GetNumRefs() > 0) {
                for (typename std::list<utl_BasicRef *>::iterator it1 = Refs.begin(); it1 != Refs.end(); ++it1) {
                    if (*it1 != NULL)
                        (*it1) -> ParentChange();
                }
            }
            NotifyOfStorageChange();
        }
        void NotifyRefsOfDelete()
        {
            if (GetNumRefs() > 0) {
                std::list<utl_BasicRef*> copyRefs(Refs);
                for (typename std::list<utl_BasicRef *>::iterator it1 = copyRefs.begin(); it1 != copyRefs.end(); ++it1) {
                    if (*it1 != NULL)
                        (*it1) -> ParentDelete();
                }
            }
            NotifyOfStorageChange();
        }

        bool SafeCopy(const utl_BasicSL & ot)
        {
            *this = ot;
            return true;
        }

        friend class utl_BasicLIter<VT>;

        // Enum Interface
        const std::type_info *GetEnumType() const;
        UTL::StringS GetEnumName() const;
        void SetEnumType(const std::type_info *);
        void SetEnumData(LTXC::SVEnumMap::data_ptr_type const &);

        // Float Interface
        void SetUnitsIfUndefined(const UTL::StringS &);
        void SetUnits(const UTL::StringS &);
        const UTL::StringS GetUnits() const;
        void SetUnitRange(double);
        double GetUnitRange() const;
        char GetRangeChar() const;
        void SetPrecision(int);
        int GetPrecision() const;
        void SetUnits(const std::string & str)
        {
            Ext.SetUnits(str);
        }

        // General interface (Should be used only in other utl_Basic templates, any functionality
        // used elsewhere should make a specific API above.)
        EXTTYPE &GetExt() { return Ext; }
        const EXTTYPE &GetExt() const { return Ext; }
        void SetExt(const EXTTYPE &ot)
        {
            if (!EXTTYPE::HasExt)
                return;

            Ext = ot;
        }

        // Single Value interface
        inline bool IsSingleValue() const { return SingleValue; }
        inline UTL::SV_CONFIG GetDataConfig() const { return DataConfig; }
        ST & GetSingleValue() { return SingleValueData; }
        inline ST GetSingleValue() const { return SingleValueData; }

        // GetPointers implementation
        bool iGetPointers(ST *&p1, ST *&p2)
        {
            //check List size before accessing memory
            if(List.size() == 0)
                return false;
            
            UnsetSingleValue(); p1 = &List[0];
             p2 = p1 + List.size(); 
             return true;
        }

        bool iGetPointers(const ST *&p1, const ST *&p2) const 
        {
            //check List size before accessing memory
            if(List.size() == 0)
                return false;

            p1 = &List[0]; 
            p2 = p1 + List.size(); 
            return true;
        }
        //ENDOF GetPointers implementation

        bool IsVoidValue() const
        {
            return false;
        }

        void ClearScalarValue()
        {
            UnsetSingleValue();
        }

        std::vector<ST> const & data() const { return List; }        

    private:
        std::vector<ST> List;                        // use C++ std::vector instead of std::list for iterator capabilities
        std::list<utl_BasicRef *> Refs;              // classes that are referencing me

        // Single Value variables
        UTL::SV_CONFIG DataConfig;
        // BasicM can only be M or S, no need to store any other type
        ST SingleValueData;
        bool SingleValue;


        inline void SetSingleValueST(const ST & Sval)
        {
            if (VT != UTL::SV_STRING && VT != UTL::SV_OBJECT)
            {
                SingleValueData = Sval;
                DataConfig = UTL::SV_SCALAR_S;
                SingleValue = true;
            }
        }
        inline void SetSingleValueOT(const utl_BasicSL &ot)
        {
            if (ot.SingleValue == true)
            {
                SingleValueData = ot.SingleValueData;
                DataConfig = ot.DataConfig;
                SingleValue = true;
            }
            else
                UnsetSingleValue();
        }
        inline void SetSingleValueSV(const SV & ot)
        {
            if (VT != UTL::SV_STRING && VT != UTL::SV_OBJECT)
            {
                typedef Common<VT,UTL::SV_SCALAR_S> COMMON_S;
                BOOST_AUTO(optr,COMMON_S::GetPtr(ot));
                if (optr != NULL)
                {
                    SingleValueData = optr->GetValue();
                    DataConfig = UTL::SV_SCALAR_S;
                    SingleValue = true;
                }
                else
                    UnsetSingleValue();
            }
        }
        inline void UnsetSingleValue()
        {
            if (!SingleValue)
                return;
            // Currently no need to expand single value across Vars
            SingleValue = false;
            DataConfig = UTL::SV_LIST_S;
        }

        void NotifyOfStorageChange()
        {
            InvalidateIterators(*this);
        }
        template<UTL::SV_TYPE> friend class utl_BasicSL;

    private:
        // Ext changes size and must be at the end of the class to prevent problems when
        // casting between other types (such as utl_ArrayOfBasicVar)
        EXTTYPE Ext;
};

typedef utl_BasicSL<UTL::SV_INT> utl_IntSL;
typedef utl_BasicSL<UTL::SV_UINT> utl_UnsignedSL;
typedef utl_BasicSL<UTL::SV_FLOAT> utl_FloatSL;
typedef utl_BasicSL<UTL::SV_STRING> utl_StringSL;
typedef utl_BasicSL<UTL::SV_OBJECT> utl_ObjectSL;
typedef utl_BasicSL<UTL::SV_ENUM> utl_EnumSL;

// Specializations for utl_EnumSL

template<> UTL::BasicEnumS utl_EnumSL::PopFront();
template<> UTL::BasicEnumS utl_EnumSL::Front() const;
template<> UTL::BasicEnumS utl_EnumSL::PopBack();
template<> UTL::BasicEnumS utl_EnumSL::Back() const;

// Enum specializations
template<> inline const std::type_info *utl_EnumSL::GetEnumType() const { return Ext.GetType(); }
template<> inline void utl_EnumSL::SetEnumType(const std::type_info *type) { Ext.SetType(type); }
template<> inline void utl_EnumSL::SetEnumData(LTXC::SVEnumMap::data_ptr_type const & data) { Ext.SetData(data); }
template<> inline UTL::StringS utl_EnumSL::GetEnumName() const { return Ext.GetName().c_str(); }

template<UTL::SV_TYPE VT> inline const std::type_info *utl_BasicSL<VT>::GetEnumType() const { return NULL; }
template<UTL::SV_TYPE VT> inline UTL::StringS utl_BasicSL<VT>::GetEnumName() const { return UTL::UTL_VOID; }

template<> inline bool utl_BasicSL<UTL::SV_INT>::IsVoidValue() const { return operator==((int)UTL::UTL_VOID_VALUE); }
template<> inline bool utl_BasicSL<UTL::SV_UINT>::IsVoidValue() const { return operator==((unsigned)UTL::UTL_VOID_VALUE); }
template<> inline bool utl_BasicSL<UTL::SV_FLOAT>::IsVoidValue() const { return operator==((double)UTL::UTL_VOID_VALUE); }

