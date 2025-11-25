////////////////////////////////////////////////////////////////////////
// This file provides serialization support to Structured Variables
// PAR TBD:
//
#ifndef VAR_SERIALIZE_SUPPORT_H
#define VAR_SERIALIZE_SUPPORT_H

// Boost 1.62 for GCC4.4 needs this
#define BOOST_NO_CXX11_HDR_UNORDERED_MAP
#include <VarInternals.h>
#include <utl_PinML.h>
#include <VarSerializeHandlerSupport.h>
#include <boost/archive/binary_oarchive.hpp>
#include <boost/archive/binary_iarchive.hpp>
#include <boost/archive/text_oarchive.hpp>
#include <boost/archive/text_iarchive.hpp>
#include <boost/serialization/map.hpp>
#include <boost/serialization/array.hpp>
#include <boost/serialization/list.hpp>
#include <boost/serialization/utility.hpp>
#include <boost/serialization/string.hpp>
#include <boost/serialization/version.hpp>
#include <boost/serialization/split_member.hpp>
#include <boost/serialization/vector.hpp>

BOOST_CLASS_VERSION(UTL::BasicVar, 0); // if we change the serialization or the basicvar class, this
                                       // version will allow us to read serialized data saved in old versions


namespace boost_unison {
namespace serialization {

// Predeclarations
template <class Archive, class int_type> std::vector<UTL::SITE> save_sites (Archive & ar, const int_type *ptr);
template <class Archive, class ext_type> std::vector<UTL::SITE> load_sites (Archive & ar, ext_type &var);

class VarSerializeExceptionNullPtr : public std::exception
{
public:
    const char* what() const throw() { return "null pointer encountered in serialization of SV"; };
};

class VarSerializeException : public std::exception
{
public:
    const char* what() const throw() { return "error encountered in serialization of SV"; };
};

class VarSerializeExceptionEnumNotFound : public std::exception
{
public:
    char enumName[32];
    VarSerializeExceptionEnumNotFound (const char *name) throw ()    { if (name) strncpy (enumName, name, 32); };
    const char* what() const throw()    { return "enum not found"; };
};

//
// Serialization support for ExtendedData
template<class Archive, UTL::SV_TYPE VT> 
void serialize(Archive & ar, LTXC::ExtendedData<VT> &ext, const unsigned int version) {
    // generic case has no extended data
};

//
// exception for enums
template<class Archive> 
void serialize(Archive & ar, LTXC::ExtendedData<UTL::SV_ENUM> &ext, const unsigned int version) 
{ 
    split_free(ar, ext, version); 
};


template<class Archive> 
void save(Archive & ar, const LTXC::ExtendedData<UTL::SV_ENUM> &ext, const unsigned int version) 
{
    std::string name = ext.GetName();       // just save the name of the enum type as a standard string
    ar << BOOST_SERIALIZATION_NVP(name);
}


template<class Archive>
void load(Archive & ar, LTXC::ExtendedData<UTL::SV_ENUM> &ext, const unsigned int version) 
{
    ext.SetType (NULL);
    std::string name;
    ar >> BOOST_SERIALIZATION_NVP(name); // read in enum name
    ext.SetTypeByName(name);
}

//
// exception for floats
template<class Archive> 
void serialize(Archive & ar, LTXC::ExtendedData<UTL::SV_FLOAT> &ext, const unsigned int version) 
{ 
    split_free(ar, ext, version); 
};

template<class Archive> 
void save(Archive & ar, const LTXC::ExtendedData<UTL::SV_FLOAT> &ext, const unsigned int version) 
{
     std::string units = ext.GetUnits();
     int range = (int)ext.GetRange();
     int  precision = ext.GetPrecision();
     ar << BOOST_SERIALIZATION_NVP(units);
     ar << BOOST_SERIALIZATION_NVP(range);
     ar << BOOST_SERIALIZATION_NVP(precision);
}

template<class Archive> 
void load(Archive & ar, LTXC::ExtendedData<UTL::SV_FLOAT> &ext, const unsigned int version) 
{
    std::string units;
    int range;
    int  precision;
    ar >> BOOST_SERIALIZATION_NVP(units);
    ar >> BOOST_SERIALIZATION_NVP(range);
    ar >> BOOST_SERIALIZATION_NVP(precision);
    ext.SetUnits(units);
    ext.SetRange((UTL::SV_UNIT_RANGE)range);
    ext.SetPrecision(precision);
}

//
// send a single value to the archive
template<class data_type, class Archive>
void saveValue(Archive &ar, const data_type &value)
{
     ar << BOOST_SERIALIZATION_NVP(value);
}

//
// send a single value to the archive (exception for strings)
template<class Archive>
void saveValue(Archive &ar, const UTL::StringS &value)
{
     std::string str = (const char *)value;
     ar << BOOST_SERIALIZATION_NVP(str);
}

//
// send a single value to the archive (exception for strings)
template<class Archive>
void saveValue(Archive &ar, const UTL::Object &value)
{
     std::string valueName = (const char *)(value.GetName());
     ar << BOOST_SERIALIZATION_NVP(valueName);
}

//
// retrieve a single data value from the archive
template<class data_type, class Archive>
void loadValue(Archive &ar, data_type &value)
{
    data_type val;
    ar >> BOOST_SERIALIZATION_NVP(val);
    value = val;
}

//
// retrieve a single data value from the archive (exception for strings)
template<class Archive>
void loadValue(Archive &ar, UTL::StringS &value)
{
    std::string str;
    ar >> BOOST_SERIALIZATION_NVP(str);
    value = str.c_str();
}

//
// retrieve a single data value from the archive (exception for strings)
template<class Archive>
void loadValue(Archive &ar, UTL::Object &value)
{
    std::string valueName;
    ar >> BOOST_SERIALIZATION_NVP(valueName);
    value = UTL::Object::Find(valueName.c_str());
}

//
// save a block of data to the archive
template<typename data_type, typename int_type, typename Archive>
struct saveArray
{
    void operator()(Archive &ar, const int_type *&ptr, int &size) const
    {
        const data_type *ps = NULL, *pe = NULL;
        if (ptr)
            ptr->GetInternalData (ps, pe);

        bool valid_data = (ps != NULL);
        ar << BOOST_SERIALIZATION_NVP(valid_data);
        if (valid_data)
        {
            auto value = make_array (ps, size);
            ar << BOOST_SERIALIZATION_NVP(value);
        }
    }
};

//
// save a block of data to the archive (StringS specialization)
template<class int_type, class Archive>
struct saveArray <UTL::StringS, int_type, Archive>
{
    void operator()(Archive &ar, const int_type *&ptr, int size)
    {
        const UTL::StringS *ps = NULL, *pe = NULL;
        if (ptr)
            ptr->GetInternalData (ps, pe);
        for (int i = 0; i < size; i++)
        {
            std::string str = (ps) ? (const char *)(ps[i]) : std::string();
            ar << BOOST_SERIALIZATION_NVP(str);
        }
    }
};

//
// save a block of data to the archive (StringS specialization)
template<class int_type, class Archive>
struct saveArray <UTL::Object, int_type, Archive>
{
    void operator()(Archive &ar, const int_type *&ptr, int size)
    {
        const UTL::Object *ps = NULL, *pe = NULL;
        if (ptr)
            ptr->GetInternalData (ps, pe);
        for (int i = 0; i < size; i++)
        {
            std::string value;
            if (ps)
                value = (const char *)(ps[i].GetName());
            ar << BOOST_SERIALIZATION_NVP(value);
        }
    }
};

//
// load a block of data from the archive
template<class data_type, class int_type, class Archive>
struct loadArray
{
    void operator() (Archive &ar, int_type *&ptr, int &size)
    {
        data_type *ps = NULL, *pe = NULL;
        if (ptr)
            ptr->GetInternalData (ps, pe);

        bool valid_data = false;
        ar >> BOOST_SERIALIZATION_NVP(valid_data);
        if (!valid_data)
            return;

        if (ps)
        {
            auto value = make_array (ps, size);
            ar >> BOOST_SERIALIZATION_NVP(value);
        }
        else // read the data off anyway to keep the stream in sync
        {
            ps = new data_type[size];
            auto value = make_array (ps, size);
            ar >> BOOST_SERIALIZATION_NVP(value);
            delete [] ps;
        }
    }
};

//
// load a block of data from the archive (StringS specialization)
template<class int_type, class Archive>
struct loadArray <UTL::StringS, int_type, Archive>
{
    void operator() (Archive &ar, int_type *&ptr, int &size)
    {
        UTL::StringS *ps = NULL, *pe = NULL;
        if (ptr)
            ptr->GetInternalData (ps, pe);
        for (int i = 0; i < size; i++)
        {
            std::string str;
            ar >> BOOST_SERIALIZATION_NVP(str);
            if (ps)
                ps[i] = str.c_str();
        }
    }
};

//
// load a block of data from the archive (StringS specialization)
template<class int_type, class Archive>
struct loadArray <UTL::Object, int_type, Archive>
{
    void operator() (Archive &ar, int_type *&ptr, int &size)
    {
        UTL::Object *ps = NULL, *pe = NULL;
        if (ptr)
            ptr->GetInternalData (ps, pe);
        for (int i = 0; i < size; i++)
        {
            std::string valueName;
            ar >> BOOST_SERIALIZATION_NVP(valueName);
            UTL::Object value = UTL::Object::Find(valueName.c_str());
            if (ps && value.Valid())
                ps[i] = value;
        }
    }
};

//
// save the internal data of the object, works for scalar, s1d, s2d
template<class data_type, class int_type, class Archive>
void saveInternalData(Archive & ar, const int_type *ptr, int size)
{
    bool singleValue = (size != 0) && ptr && ptr->IsSingleValue();
    ar << BOOST_SERIALIZATION_NVP(singleValue);
    if (singleValue)    // if this is configured as SingleValue, just store the single value.
    {
        data_type value = (ptr) ? ptr->GetSingleValue() : data_type();
        saveValue (ar, value);
    }
    else                // not a single value. Get pointers to the internal data and save as an array
    {
        saveArray<data_type, int_type, Archive> sa;
        sa(ar, ptr, size);
    }
}

//
// save the site std::list, and then iterate over the sites and save the internal
// data for each. Works for M, M1D, M2D
template<UTL::SV_TYPE type, UTL::SV_CONFIG configs, class int_type, class Archive>
void saveMultisiteData(Archive & ar, int_type *ptr, int size)
{
    typedef Common<type,configs> COMMON;
    typedef typename COMMON::DT data_type;
    typedef typename COMMON::INT ints_type;
    typedef typename COMMON::EXT SITE_EXT;

    std::vector<UTL::SITE> sites = save_sites (ar, ptr); // save the std::list of sites with data
    
    bool singleValue = (size != 0) && ptr && ptr->IsSingleValue();
    ar << BOOST_SERIALIZATION_NVP(singleValue); // save the singleValue flag
    if (singleValue)    // if this is configured as SingleValue, just store the single value.
    {
        data_type value;
        if (ptr)
            value = ptr->GetSingleValue();
        saveValue (ar, value); // save the single value
    }
    else                // not a single value. Iterate over each site and call saveInternalData to store each
    {
        for (std::vector<UTL::SITE>::iterator siter = sites.begin(); siter != sites.end(); siter++)
        {
            const SITE_EXT * bv = static_cast<const SITE_EXT*>(ptr->GetSlaveVar(*siter));
            if (bv)
                saveInternalData<data_type>(ar, COMMON::GetPtr(bv), size);
            else
                saveInternalData<data_type>(ar, (ints_type*)NULL, size);
        }
    }
}

//
// assign a single data value to the internal SV type, used to set the class
// in SingleValue instances
template<class data_type, class int_type>
void SetSingleValue (int_type *ptr, data_type value)
{
    if (ptr)
        *ptr = value;
}

//
// assign a single data value to the internal SV type, used to set the class
// in SingleValue instances (exception for string)
template<class int_type>
void SetSingleValue (int_type *ptr, std::string value)
{
    if (ptr)
        *ptr = value.c_str();
}

//
// assign a single data value to the internal SV type, used to set the class
// in SingleValue instances (exception for object)
template<class int_type>
void SetSingleValue (int_type *ptr, UTL::Object value)
{
    if (ptr && value.Valid())
        *ptr = value;
}

//
// load the internal data to the object, works for scalar, s1d, s2d
template<UTL::SV_TYPE type, class data_type, class int_type, class Archive>
void loadInternalData(Archive & ar, int_type *ptr, int size = 1)
{
    bool singleValue;
    ar >> BOOST_SERIALIZATION_NVP(singleValue);   // get the single value flag
    if (singleValue)
    { // single value, load the single value and assign it to the object
        data_type value;
        loadValue (ar, value);
        if (size)
            SetSingleValue (ptr, value);
    }
    else
    { // not a single value, get the block of data
        loadArray<data_type, int_type, Archive> la;
        la(ar, ptr, size);
    }
}

//
// load the site std::list, and then iterate over the sites and load the internal
// data for each. Works for M, M1D, M2D
template<UTL::SV_TYPE type, UTL::SV_CONFIG config, UTL::SV_CONFIG configs, class ext_type, class Archive>
void loadMultisiteData (Archive & ar, ext_type &mvar, int size=1)
{
    typedef Common<type,config> COMMON;
    typedef Common<type,configs> COMMONS;
    typedef typename COMMON::INT int_type;
    typedef typename COMMONS::INT ints_type;
    typedef typename COMMONS::DT data_type;
    std::vector<UTL::SITE> sites;
    sites = load_sites (ar, mvar);
    bool singleValue;  // load the site std::list
    ar >> BOOST_SERIALIZATION_NVP(singleValue); // get the single value flag
    int_type *ptr = COMMON::GetPtr(mvar);
    if (!ptr)
        throw VarSerializeExceptionNullPtr();
    if (singleValue)
    { // it's a single value, get the value and assign it to the object
        data_type value;
        loadValue (ar, value);
        if (size)
            SetSingleValue (ptr, value);
    }
    else
    { // not a single value, iterate over the site std::list and load internal data for each site
        for (std::vector<UTL::SITE>::iterator siter = sites.begin(); siter != sites.end(); siter++)
        {
            ints_type *ptr2 = NULL;
            // only set the pointer if the site is valid, if not the pointer will be NULL and
            // the data will properly be read off the stream, but not assigned
            if (utl_Sites::ValidLoadedSite(*siter))
                ptr2 = COMMON::GetPtr((*ptr)[*siter]);
            loadInternalData<type, data_type>(ar, ptr2, size);
        }
    }
}

//
// master serialize save function for Scalars
template<UTL::SV_TYPE type, class Archive>
void saveS(Archive & ar, UTL::BasicVar var)
{
    typedef Common<type,UTL::SV_SCALAR_S> COMMON;
    typedef typename COMMON::EXT ext_type;
    typedef typename COMMON::INT int_type;
    typedef typename COMMON::DT data_type;

    const int_type *ptr = COMMON::GetPtr(reinterpret_cast<ext_type&>(var));
    if (!ptr)
         throw VarSerializeExceptionNullPtr();
    saveInternalData<data_type>(ar, ptr, 1);
    ar << ptr->GetExt(); // save any extra data (e.g. units and precision for floats)
}

//
// master serialize load function for Scalars
template<UTL::SV_TYPE TYPE, class Archive>
UTL::BasicVar loadS(Archive & ar)
{
    typedef Common<TYPE,UTL::SV_SCALAR_S> COMMON;
    typedef typename COMMON::EXT EXT;
    typedef typename COMMON::DT data_type;
    EXT var;
    BOOST_AUTO(ptr,COMMON::GetPtr(var));
    if (!ptr)
         throw VarSerializeExceptionNullPtr();

    loadInternalData<TYPE, data_type>(ar, ptr);
    LTXC::ExtendedData<TYPE> ext;
    ar >> ext;
    ptr->SetExt(ext);
    return var;
}
//
// master serialize save function for S1D
template<UTL::SV_TYPE type, class Archive>
void saveS1D(Archive & ar, UTL::BasicVar var)
{
    typedef CommonUtils<type,UTL::SV_ARRAY_S1D> UTILS;
    typedef typename UTILS::ET::internal_type int_type;
    typedef typename UTILS::ET::data_type data_type;

    const int_type *ptr = dynamic_cast<const int_type*>(UTILS::GetPtr(var));
    if (!ptr)
          throw VarSerializeExceptionNullPtr();
    int size = ptr->GetDimension(1);    // save sizes for each dimension
    ar << BOOST_SERIALIZATION_NVP(size);
    saveInternalData<data_type>(ar, ptr, size);
    ar << ptr->GetExt(); // save any extra data (e.g. units and precision for floats)
}

//
// master serialize load function for S1D
template<UTL::SV_TYPE type, class Archive>
UTL::BasicVar loadS1D(Archive & ar)
{
    typedef CommonUtils<type,UTL::SV_ARRAY_S1D> UTILS;
    typedef typename UTILS::ET::external_type ext_type;
    typedef typename UTILS::ET::internal_type int_type;
    typedef typename UTILS::ET::data_type data_type;
    ext_type var;
    int_type *ptr = UTILS::GetPtr(var);
    if (!ptr)
          throw VarSerializeExceptionNullPtr();
    int size;
    ar >> BOOST_SERIALIZATION_NVP(size);            // load sizes for each dimension
    ptr->Resize(size, UTL::SV_CONTENT_LOSE);
    loadInternalData<type, data_type>(ar, ptr, size);
    LTXC::ExtendedData<type> ext;
    ar >> ext;
    ptr->SetExt(ext);
    return var;
}

//
// master serialize save function for multisite scalars
template<UTL::SV_TYPE type, class Archive>
void saveM(Archive & ar, UTL::BasicVar var)
{
    typedef Common<type,UTL::SV_SCALAR_M> COMMON;
    typedef typename COMMON::INT int_type;

    int_type *ptr = dynamic_cast<int_type*>(COMMON::GetPtr(var));
    if (!ptr)
          throw VarSerializeExceptionNullPtr();
    saveMultisiteData<type, UTL::SV_SCALAR_S>(ar, ptr, 1);
    ar << ptr->GetExt(); // save any extra data (e.g. units and precision for floats)
}

//
// master serialize load function for multisite scalars
template<UTL::SV_TYPE type, class Archive>
UTL::BasicVar loadM(Archive & ar)
{
    typedef CommonUtils<type,UTL::SV_SCALAR_M> UTILS;
    typedef typename UTILS::ET::external_type ext_type;
    typedef typename UTILS::ET::internal_type int_type;
    ext_type var;
    int_type *ptr = UTILS::GetPtr(var);
    if (!ptr)
          throw VarSerializeExceptionNullPtr();
    loadMultisiteData<type, UTL::SV_SCALAR_M, UTL::SV_SCALAR_S>(ar, var);
    LTXC::ExtendedData<type> ext;
    ar >> ext;
    ptr->SetExt(ext);
    return var;
}

//
// master serialize save function for multisite 1d arrays
template<UTL::SV_TYPE type, class Archive>
void saveM1D(Archive & ar, UTL::BasicVar var)
{
    typedef CommonUtils<type,UTL::SV_ARRAY_M1D> UTILS;
    typedef typename UTILS::ET::internal_type int_type;

    const int_type *ptr = dynamic_cast<const int_type*>(UTILS::GetPtr(var));
    if (!ptr)
          throw VarSerializeExceptionNullPtr();

    int size = ptr->GetSize();
    ar << BOOST_SERIALIZATION_NVP(size);

    saveMultisiteData<type, UTL::SV_ARRAY_S1D>(ar, ptr, size);
    ar << ptr->GetExt(); // save any extra data (e.g. units and precision for floats)
}

//
// master serialize load function for multisite 1d arrays
template<UTL::SV_TYPE type, class Archive>
UTL::BasicVar loadM1D(Archive & ar)
{
    typedef CommonUtils<type,UTL::SV_ARRAY_M1D> UTILS;
    typedef typename UTILS::ET::external_type ext_type;
    typedef typename UTILS::ET::internal_type int_type;
    ext_type var;
    int_type *ptr = UTILS::GetPtr(var);
    if (!ptr)
          throw VarSerializeExceptionNullPtr();
    int size;
    ar >> BOOST_SERIALIZATION_NVP(size);          // load sizes for each dimension
    ptr->Resize(size, UTL::SV_CONTENT_LOSE);

    loadMultisiteData<type, UTL::SV_ARRAY_M1D, UTL::SV_ARRAY_S1D>(ar, var, size);
    LTXC::ExtendedData<type> ext;
    ar >> ext;
    ptr->SetExt(ext);
    return var;
}

//
// master serialize save function for single site 2d arrays
template<UTL::SV_TYPE type, class Archive>
void saveS2D(Archive & ar,  UTL::BasicVar var)
{
    typedef CommonUtils<type,UTL::SV_ARRAY_S2D> UTILS;
    typedef typename UTILS::ET::internal_type int_type;
    typedef typename UTILS::ET::data_type data_type;
    const int_type *ptr = dynamic_cast<const int_type*>(UTILS::GetPtr(var));
    if (!ptr)
          throw VarSerializeExceptionNullPtr();
    int size1 = ptr->GetDimension(1);    // save sizes for each dimension
    ar << BOOST_SERIALIZATION_NVP(size1);
    int size2 = ptr->GetDimension(2);
    ar << BOOST_SERIALIZATION_NVP(size2);
    saveInternalData<data_type>(ar, ptr, size1*size2);
    ar << ptr->GetExt(); // save any extra data (e.g. units and precision for floats)
}

//
// master serialize load function for single site 2d arrays
template<UTL::SV_TYPE type, class Archive>
UTL::BasicVar loadS2D(Archive & ar)
{
    typedef CommonUtils<type,UTL::SV_ARRAY_S2D> UTILS;
    typedef typename UTILS::ET::external_type ext_type;
    typedef typename UTILS::ET::internal_type int_type;
    typedef typename UTILS::ET::data_type data_type;
    ext_type var;
    int_type *ptr = UTILS::GetPtr(var);
    if (!ptr)
          throw VarSerializeExceptionNullPtr();
    int size1, size2;
    ar >> BOOST_SERIALIZATION_NVP(size1);          // load sizes for each dimension
    ar >> BOOST_SERIALIZATION_NVP(size2);
    ptr->Resize(size2, size1, UTL::SV_CONTENT_LOSE);
    loadInternalData<type, data_type>(ar, ptr, size1*size2);
    LTXC::ExtendedData<type> ext;
    ar >> ext;
    ptr->SetExt(ext);
    return var;
}

//
// master serialize save function for multi site 2d arrays
template<UTL::SV_TYPE type, class Archive>
void saveM2D(Archive & ar, UTL::BasicVar var)
{
    typedef CommonUtils<type,UTL::SV_ARRAY_M2D> UTILS;
    typedef typename UTILS::ET::internal_type int_type;

    const int_type *ptr = dynamic_cast<const int_type*>(UTILS::GetPtr(var));
    if (!ptr)
          throw VarSerializeExceptionNullPtr();

    int size1 = ptr->GetSize(1);
    ar << BOOST_SERIALIZATION_NVP(size1);
    int size2 = ptr->GetSize(2);
    ar << BOOST_SERIALIZATION_NVP(size2);

    saveMultisiteData<type, UTL::SV_ARRAY_S2D>(ar, ptr, size1*size2);
    ar << ptr->GetExt(); // save any extra data (e.g. units and precision for floats)
}

//
// master serialize load function for multi site 2d arrays
template<UTL::SV_TYPE type, class Archive>
UTL::BasicVar loadM2D(Archive & ar)
{
    typedef CommonUtils<type,UTL::SV_ARRAY_M2D> UTILS;
    typedef typename UTILS::ET::external_type ext_type;
    typedef typename UTILS::ET::internal_type int_type;
    ext_type var;
    int_type *ptr = UTILS::GetPtr(var);
    if (!ptr)
          throw VarSerializeExceptionNullPtr();

    int size1, size2;
    ar >> BOOST_SERIALIZATION_NVP(size1);          // load sizes for each dimension
    ar >> BOOST_SERIALIZATION_NVP(size2);
    ptr->Resize(size2, size1, UTL::SV_CONTENT_LOSE);
    loadMultisiteData<type, UTL::SV_ARRAY_M2D, UTL::SV_ARRAY_S2D>(ar, var, size1*size2);
    LTXC::ExtendedData<type> ext;
    ar >> ext;
    ptr->SetExt(ext);
    return var;
}

//
// master serialize save function for std::lists
template<UTL::SV_TYPE type>
struct saveL
{
    template <class Archive>
    void operator()(Archive & ar, UTL::BasicVar var)
    {
        typedef CommonUtils<type,UTL::SV_LIST_S> UTILS;
        typedef typename UTILS::ET::internal_type int_type;
        const int_type *ptr = dynamic_cast<const int_type*>(UTILS::GetPtr(var));
        if (!ptr)
            throw VarSerializeExceptionNullPtr();
        int size = ptr->GetSize();  // save size of std::list
        ar << size;
        for (int ii = 0; ii < size; ii++) // save data
            saveValue (ar, (*ptr)[ii]);
        ar << ptr->GetExt();        // save any extra data (e.g. units and precision for floats)
    }
};

template<>
struct saveL <UTL::SV_BOOL>
{
    template <class Archive> void operator()(Archive & ar, UTL::BasicVar var) {}
};

//
// master serialize load function for std::lists
template<UTL::SV_TYPE type>
struct loadL
{
    template <class Archive>
    UTL::BasicVar operator()(Archive & ar)
    {
        typedef CommonUtils<type,UTL::SV_LIST_S> UTILS;
        typedef typename UTILS::ET::internal_type int_type;
        typedef typename UTILS::ET::external_type ext_type;
        typedef typename sv_traits::types<type,UTL::SV_SCALAR_S>::data_type data_type;
        ext_type var;
        int size;
        int_type *ptr = UTILS::GetPtr(var);
        if (!ptr)
            throw VarSerializeExceptionNullPtr();
        ar >> BOOST_SERIALIZATION_NVP(size);          // load size of std::list
        ptr->Resize (size);
        for (int ii = 0; ii < size; ii++) // load data
        {
            data_type value;
            loadValue (ar, value);
            SetSingleValue (&((*ptr)[ii]), value);
        }
        LTXC::ExtendedData<type> ext;
        ar >> ext;
        ptr->SetExt(ext);
        return var;
    }
};

template<>
struct loadL <UTL::SV_BOOL>
{
    template <class Archive> UTL::BasicVar operator()(Archive & ar) { return UTL::UTL_VOID; }
};
//
// master serialize save function for multi site std::lists
template<UTL::SV_TYPE type>
struct saveML
{
    template<class Archive>
    void operator()(Archive & ar, UTL::BasicVar var)
    {
        typedef CommonUtils<type,UTL::SV_LIST_M> UTILS;
        typedef typename sv_traits::types<type,UTL::SV_LIST_S>::internal_type ints_type;
        typedef typename UTILS::ET::internal_type int_type;
        const int_type *ptr = dynamic_cast<const int_type*>(UTILS::GetPtr(var));
        if (!ptr)
            throw VarSerializeExceptionNullPtr();
        std::vector<UTL::SITE> sites = save_sites (ar, ptr);

        for (std::vector<UTL::SITE>::iterator siter = sites.begin(); siter != sites.end(); siter++)
        {
            const ints_type *ptr2 = dynamic_cast<const ints_type*>(utl_BackDoor((*ptr)[(UTL::SITE)*siter]).GetRawPtr());
            if (!ptr2)
                 throw VarSerializeExceptionNullPtr();
            int size = ptr2->GetSize();       // save size of std::list for this site
            ar << size;
            for (int ii = 0; ii < size; ii++)
                saveValue (ar, (*ptr2)[ii]); // save data for this site
        }
        ar << ptr->GetExt(); // save any extra data (e.g. units and precision for floats)
    }
};

template<>
struct saveML<UTL::SV_BOOL>
{
    template<class Archive> void operator()(Archive & ar, UTL::BasicVar var) {}
};

//
// master serialize load function for multi site std::lists
template<UTL::SV_TYPE type>
struct loadML
{
    template <class Archive>
    UTL::BasicVar operator()(Archive & ar)
    {
        typedef CommonUtils<type,UTL::SV_LIST_M> UTILS;
        typedef CommonUtils<type,UTL::SV_LIST_S> SUTILS;
        typedef typename UTILS::ET::external_type ext_type;
        typedef typename UTILS::ET::internal_type int_type;
        typedef typename SUTILS::ET::internal_type ints_type;
        typedef typename sv_traits::types<type,UTL::SV_SCALAR_S>::data_type data_type;
        ext_type var;
        int_type *ptr = UTILS::GetPtr(var);
        if (!ptr)
            throw VarSerializeExceptionNullPtr();
        std::vector<UTL::SITE> sites;
        sites = load_sites (ar, var);

        for (std::vector<UTL::SITE>::iterator siter = sites.begin(); siter != sites.end(); siter++)
        {
            ints_type *ptr2 = NULL;
            // only set the pointer if the site is valid, if not the pointer will be NULL and
            // the data will properly be read off the stream, but not assigned
            if (utl_Sites::ValidLoadedSite(*siter))
                ptr2 = dynamic_cast<ints_type*>(utl_BackDoor((*ptr)[(UTL::SITE)*siter]).GetRawPtr());
            int size;
            ar >> BOOST_SERIALIZATION_NVP(size);                      // load size of std::list for this site
            if (ptr2)
                ptr2->Resize(size); 
            for (int ii = 0; ii < size; ii++)
            {
                data_type val;
                loadValue (ar, val); // load data for this site
                if (ptr2)
                    SetSingleValue (&((*ptr2)[ii]), val);
            }
        }
        LTXC::ExtendedData<type> ext;
        ar >> ext;
        ptr->SetExt(ext);
        return var;
    }
};

template<>
struct loadML <UTL::SV_BOOL>
{
    template <class Archive> UTL::BasicVar operator()(Archive & ar) { return UTL::UTL_VOID; }
};

//
// forward declarations
template<class Archive> void save(Archive & ar, const UTL::BasicVar &var, const unsigned int version);
template<class Archive> void load(Archive & ar, UTL::BasicVar &var, const unsigned int version);

template<class Archive>
void saveArrayOf (Archive & ar, const UTL::BasicVar &var, const unsigned int version)
{
    UTL::ArrayOfBasicVar arrayVar = var.GetArrayOfBasicVar();
    int type = var.GetArrayType(), config = var.GetArrayConfig();
    int size = arrayVar.GetSize();
    ar << BOOST_SERIALIZATION_NVP(type);
    ar << BOOST_SERIALIZATION_NVP(config);
    ar << BOOST_SERIALIZATION_NVP(size);
    for (UTL::RArrayOfBasicVarIter variter = arrayVar.Begin(); !variter.End(); ++variter)
        save (ar, *variter, version);
}

template<UTL::SV_TYPE TYPE, UTL::SV_CONFIG CONFIG>
struct loadArrayOfTemplate
{
    template <class Archive>
    UTL::BasicVar operator() (Archive & ar, int version)
    {
        typedef CommonUtils<TYPE,CONFIG> UTILS;
        typedef typename UTILS::ET::arrayof::internal_type array_type_int;
        UTL::BasicVar var;

        int size;
        ar >> BOOST_SERIALIZATION_NVP(size);

        utl_StdHdr & hd = UTILS::GetHdr(var);
        array_type_int* ptr = array_type_int::ObtainObj(size);
        if (!ptr)
            throw VarSerializeExceptionNullPtr();
        hd.HD = ptr -> GetHandle();
        for (int ii = 0; ii < size; ii++ )
            load (ar, (*ptr)[ii], version);

        return var;
    }
};

template<>
struct loadArrayOfTemplate <UTL::SV_BOOL,UTL::SV_LIST_S>
{
    template <class Archive> UTL::BasicVar operator() (Archive & ar, int version) { return UTL::UTL_VOID; };
};

template<>
struct loadArrayOfTemplate <UTL::SV_BOOL,UTL::SV_LIST_M>
{
    template <class Archive> UTL::BasicVar operator() (Archive & ar, int version) { return UTL::UTL_VOID; };
};

template<UTL::SV_TYPE TYPE>
struct loadArrayConfig
{
    template <class Archive>
    void operator() (int config, Archive & ar, int version, UTL::BasicVar &var)
    {
        switch (config)
        {
        case UTL::SV_SCALAR_S:  { loadArrayOfTemplate<TYPE,UTL::SV_SCALAR_S> lat; var = lat(ar, version); break;}
        case UTL::SV_SCALAR_M:  { loadArrayOfTemplate<TYPE,UTL::SV_SCALAR_M> lat; var = lat(ar, version); break;}
        case UTL::SV_ARRAY_S1D: {  loadArrayOfTemplate<TYPE,UTL::SV_ARRAY_S1D> lat; var = lat(ar, version); break;}
        case UTL::SV_ARRAY_M1D: {  loadArrayOfTemplate<TYPE,UTL::SV_ARRAY_M1D> lat; var = lat(ar, version); break;}
        case UTL::SV_ARRAY_S2D: { loadArrayOfTemplate<TYPE,UTL::SV_ARRAY_S2D> lat; var = lat(ar, version); break;}
        case UTL::SV_ARRAY_M2D: { loadArrayOfTemplate<TYPE,UTL::SV_ARRAY_M2D> lat; var = lat(ar, version); break;}
        case UTL::SV_LIST_S:    { loadArrayOfTemplate<TYPE,UTL::SV_LIST_S> lat; var = lat(ar, version); break;}
        case UTL::SV_LIST_M:    { loadArrayOfTemplate<TYPE,UTL::SV_LIST_M> lat; var = lat(ar, version); break;}
        }
    }
};

template<class Archive>
UTL::BasicVar loadArrayOf (Archive & ar, const unsigned int version)
{
    UTL::BasicVar var;
    UTL::SV_TYPE type;
    UTL::SV_CONFIG config;
    ar >> BOOST_SERIALIZATION_NVP(type);
    ar >> BOOST_SERIALIZATION_NVP(config);

    switch (type)
     {
    case UTL::SV_INT:  { loadArrayConfig<UTL::SV_INT> lac; lac(config, ar, version, var);} break;
    case UTL::SV_UINT: {  loadArrayConfig<UTL::SV_UINT> lac; lac(config, ar, version, var);} break;
    case UTL::SV_FLOAT: {  loadArrayConfig<UTL::SV_FLOAT> lac; lac(config, ar, version, var);} break;
    case UTL::SV_BOOL: {  loadArrayConfig<UTL::SV_BOOL> lac; lac(config, ar, version, var);} break;
    case UTL::SV_ENUM: {  loadArrayConfig<UTL::SV_ENUM> lac; lac(config, ar, version, var); } break;
    case UTL::SV_STRING: {  loadArrayConfig<UTL::SV_STRING> lac; lac(config, ar, version, var);} break;
    case UTL::SV_OBJECT: {  loadArrayConfig<UTL::SV_OBJECT> lac; lac(config, ar, version, var);} break;
    default:      {  loadArrayOfTemplate<UTL::SV_TYPE_NONE,UTL::SV_CONFIG_NONE> lat; var = lat(ar, version);} break;
    }
    return var;
}


template<class Archive>
void savePinML (Archive & ar, const UTL::BasicVar &var)
{
    typedef CommonUtils<UTL::SV_PIN,UTL::SV_LIST_M> UTILS;
    const utl_PinML *ptr = dynamic_cast<const utl_PinML*>(UTILS::GetHdr(var).RD.GetPtr());
    if ( !ptr )
          throw VarSerializeExceptionNullPtr();


    std::pair<int,std::string> pgid(ptr -> GetPgid(), (const char *)ptr->GetName());

    int npins = ptr->GetNumPins();
    std::vector<std::pair<int,std::string> > pins;
    for ( int ii = 0; ii < npins; ii++ )
    {
        utl_PinMCast pc = (*ptr)[ii];
        pins.push_back(std::make_pair(pc.GetPgid(),std::string(pc.GetName())));
    }
    ar << BOOST_SERIALIZATION_NVP(pgid);
    ar << BOOST_SERIALIZATION_NVP(pins);
}

template<class Archive>
UTL::BasicVar loadPinML (Archive & ar)
{
    std::pair<int,std::string> pgid;
    typedef std::vector<std::pair<int,std::string> > pins_type;
    typedef std::vector<std::pair<int,std::string> > pins_type;
    pins_type pins;
    ar >> BOOST_SERIALIZATION_NVP(pgid);
    ar >> BOOST_SERIALIZATION_NVP(pins);
    utl_PinML *ipinML = (pgid.first >= 0) ? utl_PinMLByPgid()[pgid.first] : NULL;
    if ( ipinML && ipinML->IsReadOnlyGroup() )
    {
        return UTL::PinML(pgid.second.c_str());                               // we can't write this, so just return it as is
    }
    else
    {
        // UTL_AddPinGroup is not thread-safe. As a temporary measure, when we send
        // a user-defined pin group, they will get an array of pin names instead.
#if 0
        UTL::PinML temp;
        int *pinArray = new int[pins.size()];
        int i = 0;
        for (std::vector<int>::iterator pinsIter = pins.begin(); pinsIter != pins.end(); pinsIter++)
            pinArray[i++] = *pinsIter;

        ipinML = UTL_AddPinGroup (pgid.second.c_str(), pgid.first, pinArray, i);
        delete pinArray;

        if ( ipinML != NULL )
        {
            temp.Clear();                                              // reclaim the utl_PinML
            utl_StdHdr *hdr = utl_BackDoor::GetHeader(temp);
            hdr -> RD.GetPtr() = ipinML;                                    // make temp equal to the original
            ipinML -> IncCopys();                                      // service smart copy
        }
        return temp;
        delete pinArray;
            temp.Clear();           // reclaim the utl_PinML
            utl_StdHdr *hdr = utl_BackDoor::GetHeader(temp);
            hdr -> RD.GetPtr() = ipinML;     // make temp equal to the original
            ipinML -> IncCopys();       // service smart copy
        }
        return temp;
#endif
        UTL::StringS1D pinNames(pins.size());
        int i = 0;
        for (std::vector<std::pair<int,std::string> >::iterator pinsIter = pins.begin(); pinsIter != pins.end(); pinsIter++)
            pinNames[i++] = (*pinsIter).second.c_str();
        return pinNames;
    }
}

//
// save the std::list of legit sites from a multi site variable
template <class Archive, class int_type>
std::vector<UTL::SITE> save_sites (Archive & ar, const int_type *ptr)
{
    std::vector<UTL::SITE> sites;
    int nsites;
    if (!ptr)
          throw VarSerializeExceptionNullPtr();
    //
    // assumption, save and load will both get the same "CurrentSites" std::list
    const UTL::SITE *currentSites = utl_Sites::GetLoadedSites( nsites );
    for (int i = 0; i < nsites; i++)
    {
        if (utl_Sites::ValidLoadedSite(currentSites[i]) && (*ptr)[currentSites[i]] != UTL::UTL_VOID)
            sites.push_back(currentSites[i]);
    }
    ar << BOOST_SERIALIZATION_NVP(sites);
    return sites;
}

//
// load the site std::list back in from the archive
template <class Archive, class ext_type>
std::vector<UTL::SITE> load_sites (Archive & ar, ext_type &var)
{
    std::vector<UTL::SITE> sites;
    int nsites;
    ar >> BOOST_SERIALIZATION_NVP(sites);
    //
    // check to see that all current sites are in the std::vector. If any are not, set them to void
    // assumption, save and load will both get the same "CurrentSites" std::list
    const UTL::SITE *lsites = utl_Sites::GetLoadedSites( nsites );
    std::vector<UTL::SITE> loadedSites (lsites, lsites + (sizeof(UTL::SITE) * nsites));

    //
    // find sites in loadedSites, but not in the sites array we just read in, set those sites void
    for (std::vector<UTL::SITE>::iterator loadedSitesIter = loadedSites.begin(); loadedSitesIter != loadedSites.end(); loadedSitesIter++)
        if (find (sites.begin(), sites.end(), *loadedSitesIter) == sites.end())
            if (utl_Sites::ValidLoadedSite(*loadedSitesIter))
                var[*loadedSitesIter] = UTL::UTL_VOID;

    return sites;
}

//
// master serialize function. This just calls the split save and load functions
template<class Archive>
void serialize(Archive & ar, UTL::BasicVar &var, const unsigned int version)
{
    split_free(ar, var, version);
}

//
// save switch based on config, templated by type. This allows us to 
// avoid a huge nested switch statement
template<UTL::SV_TYPE TYPE>
struct saveConfig
{
    template <class Archive>
    void operator() (UTL::SV_CONFIG config, Archive & ar, const UTL::BasicVar &var)
    {
        switch (config)
        {
        case UTL::SV_SCALAR_S:  saveS <TYPE>(ar, var);  break;
        case UTL::SV_SCALAR_M:  saveM<TYPE>(ar, var);  break;
        case UTL::SV_ARRAY_S1D: saveS1D<TYPE>(ar, var);  break;
        case UTL::SV_ARRAY_M1D: saveM1D<TYPE>(ar, var);  break;
        case UTL::SV_ARRAY_S2D: saveS2D<TYPE>(ar, var);  break;
        case UTL::SV_ARRAY_M2D: saveM2D<TYPE>(ar, var);  break;
        case UTL::SV_LIST_S:    { saveL<TYPE> sl; sl(ar, var);  break; }
        case UTL::SV_LIST_M:    { saveML<TYPE> sml; sml(ar, var);  break; }
        default: utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Serialization not supported for this type");
        }
    }
};

//
// save config specialized for the UTL::SV_PIN type, because pins are a special case
template <>
struct saveConfig <UTL::SV_PIN>
{
    template <class Archive>
    void operator() (UTL::SV_CONFIG config, Archive & ar, const UTL::BasicVar &var)
    {
        switch (config)
        {
        case UTL::SV_SCALAR_M: { 
            utl_PinMCast pin = var.GetPinM();
            std::pair<int,std::string> pgid(pin.GetPgid(),(const char *)pin.GetName());
            ar << BOOST_SERIALIZATION_NVP(pgid);
            break;
        }  
        case UTL::SV_LIST_M: savePinML (ar, var); break;
        default: utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Serialization not supported for this type");
        }
    }
};

//
// master save function. Takes a UTL::BasicVar and stores it into the archive
template<class Archive>
void save(Archive & ar, const UTL::BasicVar &var, const unsigned int version)
{
    try
    {
        bool valid = var.Valid(); // test var for validity / not UTL::UTL_VOID
        UTL::SV_TYPE type = (valid) ? var.GetType() : UTL::SV_TYPE_NONE;        // UTL::SV_TYPE of the var
        UTL::SV_CONFIG config = (valid) ? var.GetConfig() : UTL::SV_CONFIG_NONE;  // UTL::SV_CONFIG of the var
        ar << BOOST_SERIALIZATION_NVP(type);                      // store type to archive
        ar << BOOST_SERIALIZATION_NVP(config);                    // store config to archive
        switch (type) 
        {
        case UTL::SV_TYPE_NONE: break; // UTL::UTL_VOID
        case UTL::SV_ARRAY_OF: saveArrayOf (ar, var, version); break;
        case UTL::SV_INT:    { saveConfig<UTL::SV_INT> sc; sc(config, ar, var);  break;}
        case UTL::SV_UINT:   { saveConfig<UTL::SV_UINT> sc; sc(config, ar, var); break;}
        case UTL::SV_FLOAT:  { saveConfig<UTL::SV_FLOAT> sc; sc(config, ar, var); break;}
        case UTL::SV_BOOL:   { saveConfig<UTL::SV_BOOL> sc; sc(config, ar, var); break;}
        case UTL::SV_PIN:    { saveConfig<UTL::SV_PIN> sc; sc(config, ar, var); break;}
        case UTL::SV_ENUM:   { saveConfig<UTL::SV_ENUM> sc; sc(config, ar, var); break;}
        case UTL::SV_STRING: { saveConfig<UTL::SV_STRING> sc; sc(config, ar, var); break;}
        case UTL::SV_OBJECT: { saveConfig<UTL::SV_OBJECT> sc; sc(config, ar, var); break;}
        default: break;
        }
    }
    catch (VarSerializeExceptionNullPtr &e)
    {
        std::ostringstream errorMsg;
        errorMsg << "SV Stream I/O Error: null pointer.";
        utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, errorMsg.str().c_str());
    }
    catch (std::exception &e)
    {
        utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, e.what());
    }
}

//
// load switch based on config, templated by type. This allows us to 
// avoid a huge nested switch statement
template<UTL::SV_TYPE TYPE>
struct loadConfig
{
    template <class Archive>
    UTL::BasicVar operator() (UTL::SV_CONFIG config, Archive & ar)
    {
        switch (config)
        {
        case UTL::SV_SCALAR_S:  return loadS<TYPE>(ar);  break;
        case UTL::SV_SCALAR_M:  return loadM<TYPE>(ar);  break;
        case UTL::SV_ARRAY_S1D: return loadS1D<TYPE>(ar);  break;
        case UTL::SV_ARRAY_M1D: return loadM1D<TYPE>(ar);  break;
        case UTL::SV_ARRAY_S2D: return loadS2D<TYPE>(ar);  break;
        case UTL::SV_ARRAY_M2D: return loadM2D<TYPE>(ar);  break;
        // the std::list functions are specialized because they don't handle UTL::SV_BOOL
        case UTL::SV_LIST_S:    { loadL<TYPE> lc; return lc(ar);  break;}     
        case UTL::SV_LIST_M:    { loadML<TYPE> lc; return lc(ar);  break;}
        default: 
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Serialization not supported for this type");
            return UTL::UTL_VOID;
        }
    }
};

//
// load config specialized for the UTL::SV_PIN type, because pins are a special case
template<>
struct loadConfig<UTL::SV_PIN>
{
    template <class Archive>
    UTL::BasicVar operator() (UTL::SV_CONFIG config, Archive & ar)
    {
        switch (config)
        {
        case UTL::SV_SCALAR_M:
        {
            std::pair<int,std::string> pgid; 
            ar >> BOOST_SERIALIZATION_NVP(pgid);
            return utl_PinMCast(pgid.first);
            break;
        }
        case UTL::SV_LIST_M:  { return loadPinML (ar); break; }
        default: break;
        }
        return UTL::UTL_VOID;
    }
};   

//
// master load function. Recreate a basic var from the data stored in the archive
template<class Archive>
void load(Archive & ar, UTL::BasicVar &var, const unsigned int version)
{
    try
    {
        var.Clear();       // var will be UTL::UTL_VOID if it doesn't get loaded
        UTL::SV_TYPE type;
        UTL::SV_CONFIG config;
        ar >> BOOST_SERIALIZATION_NVP(type);        // get variable type
        ar >> BOOST_SERIALIZATION_NVP(config);      // get variable config

        if (VarSerializeHandlerBase<Archive>::Handle(ar,var,type,config,version))
            return;

        switch (type)
        {
        case UTL::SV_TYPE_NONE: var = UTL::UTL_VOID; break; // UTL::UTL_VOID
        case UTL::SV_ARRAY_OF: var = loadArrayOf (ar, version);  break;
        case UTL::SV_INT:  { loadConfig<UTL::SV_INT> lc; var = lc(config, ar); break;}
        case UTL::SV_UINT:  { loadConfig<UTL::SV_UINT> lc; var = lc(config, ar); break;}
        case UTL::SV_FLOAT:  { loadConfig<UTL::SV_FLOAT> lc; var = lc(config, ar); break;}
        case UTL::SV_BOOL:  { loadConfig<UTL::SV_BOOL> lc; var = lc(config, ar); break;}
        case UTL::SV_STRING:  { loadConfig<UTL::SV_STRING> lc; var = lc(config, ar); break;}
        case UTL::SV_OBJECT:  { loadConfig<UTL::SV_OBJECT> lc; var = lc(config, ar); break;}
        case UTL::SV_PIN:  { loadConfig<UTL::SV_PIN> lc; var = lc(config, ar); break;}
        case UTL::SV_ENUM:  { loadConfig<UTL::SV_ENUM> lc; var = lc(config, ar); break;}
        default: utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Serialization not supported for this type");
        }
    }
    catch (VarSerializeExceptionEnumNotFound &e)
    {
        std::ostringstream errorMsg;
        errorMsg << "SV Stream I/O Error: Enum " << e.enumName << " does not exist";
        utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, errorMsg.str().c_str());
        var = UTL::UTL_VOID;
        // stream is probably hosed, throw an exception
        throw VarSerializeException();
    }
    catch (VarSerializeExceptionNullPtr &e)
    {
        std::ostringstream errorMsg;
        errorMsg << "SV Stream I/O Error: null pointer.";
        utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, errorMsg.str().c_str());
        var = UTL::UTL_VOID;
        // stream is probably hosed, throw an exception
        throw VarSerializeException();
    }
    catch (std::exception &e)
    {
        utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, e.what());
        var = UTL::UTL_VOID;
        // stream is probably hosed, throw an exception
        throw VarSerializeException();
    }
}

}
}

#endif // VAR_SERIALIZE_SUPPORT_H
