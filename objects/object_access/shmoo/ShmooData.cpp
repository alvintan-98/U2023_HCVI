#include "Unison.h"
#include "SiteHolder.h"
#include "ExternalVarSupport.h"
#include "UnisonInclude.h"
#include "vector"
#include "UTLErrorHandlerSA.hxx"
#include "UnisonErrors.h"

#include <limits>
#include <vector>
#include <map>
#include <stdexcept>

#ifndef DEBUG
#define BOOST_DISABLE_ASSERTS
#endif

#include <boost/shared_ptr.hpp>
#include <boost/make_shared.hpp>
#include <boost/array.hpp>
#include <boost/container/flat_map.hpp>
#include <boost/multi_array.hpp>

#include "UTL_TracerExtensions.h"


// Ideally, because all SHMOO errors are critical, this SHOULD
// enforce a throw after UTL_ReportError so that unit tests
// act more closely to runtime... However, fixing UTL_ReportError
// is outside the scope of the CHAR project
#define REPORT_SHMOO_ERROR(msg, err_type, type) \
    UTL_ReportError(err_type, msg, NULL, __FILE__, __LINE__);

typedef std::shared_ptr<UTL::ShmooData::ShmooDataImpl> shmoodata_ptr;
shmoodata_ptr GetShmooDataImpl (UTL::ShmooData const & data);

// Traits to turn UTL::ShmooData::VALUE_TYPE into useful information about the type
namespace traits
{
    // IsFloat<TYPE>::value is true for FloatM and FloatM1D
    template<UTL::ShmooData::VALUE_TYPE> struct IsFloat { enum { value = false }; };
    template<> struct IsFloat<UTL::ShmooData::VALUE_FloatM> { enum { value = true }; };
    template<> struct IsFloat<UTL::ShmooData::VALUE_FloatM1D> { enum { value = true }; };

    // IsArray<TYPE>::value is true for M1D types
    template<UTL::ShmooData::VALUE_TYPE> struct IsArray { enum { value = false }; };
    template<> struct IsArray<UTL::ShmooData::VALUE_TMResultM1D> { enum { value = true }; };
    template<> struct IsArray<UTL::ShmooData::VALUE_IntM1D> { enum { value = true }; };
    template<> struct IsArray<UTL::ShmooData::VALUE_UnsignedM1D> { enum { value = true }; };
    template<> struct IsArray<UTL::ShmooData::VALUE_FloatM1D> { enum { value = true }; };

    // PrimitiveType<TYPE>::type is a typedef to the primitive type for the VALUE_TYPE
    template<UTL::ShmooData::VALUE_TYPE> struct PrimitiveType { };
    template<> struct PrimitiveType<UTL::ShmooData::VALUE_TMResultM> { typedef UTL::TM_RESULT type; };
    template<> struct PrimitiveType<UTL::ShmooData::VALUE_TMResultM1D> { typedef UTL::TM_RESULT type; };
    template<> struct PrimitiveType<UTL::ShmooData::VALUE_IntM> { typedef int type; };
    template<> struct PrimitiveType<UTL::ShmooData::VALUE_IntM1D> { typedef int type; };
    template<> struct PrimitiveType<UTL::ShmooData::VALUE_UnsignedM> { typedef unsigned type; };
    template<> struct PrimitiveType<UTL::ShmooData::VALUE_UnsignedM1D> { typedef unsigned type; };
    template<> struct PrimitiveType<UTL::ShmooData::VALUE_FloatM> { typedef double type; };
    template<> struct PrimitiveType<UTL::ShmooData::VALUE_FloatM1D> { typedef double type; };

    // SVType<TYPE>::type is a typedef to the SV type for the VALUE_TYPE
    template<UTL::ShmooData::VALUE_TYPE> struct SVType { typedef void type; };
    template<> struct SVType<UTL::ShmooData::VALUE_TMResultM> { typedef UTL::TMResultM type; typedef UTL::TMResultS site_type; };
    template<> struct SVType<UTL::ShmooData::VALUE_TMResultM1D> { typedef UTL::TMResultM1D type; typedef UTL::TMResultS1D site_type; };
    template<> struct SVType<UTL::ShmooData::VALUE_IntM> { typedef UTL::IntM type; typedef UTL::IntS site_type; };
    template<> struct SVType<UTL::ShmooData::VALUE_IntM1D> { typedef UTL::IntM1D type; typedef UTL::IntS1D site_type; };
    template<> struct SVType<UTL::ShmooData::VALUE_UnsignedM> { typedef UTL::UnsignedM type; typedef UTL::UnsignedS site_type; };
    template<> struct SVType<UTL::ShmooData::VALUE_UnsignedM1D> { typedef UTL::UnsignedM1D type; typedef UTL::UnsignedS1D site_type; };
    template<> struct SVType<UTL::ShmooData::VALUE_FloatM> { typedef UTL::FloatM type; typedef UTL::FloatS site_type; };
    template<> struct SVType<UTL::ShmooData::VALUE_FloatM1D> { typedef UTL::FloatM1D type; typedef UTL::FloatS1D site_type; };
}

namespace impl
{
    // For the Float vars which can have units
    template<UTL::ShmooData::VALUE_TYPE TYPE, bool Float = traits::IsFloat<TYPE>::value>
    class UnitsHolder
    {
    public:
        typedef typename traits::SVType<TYPE>::type sv_type;
        void setUnits(std::string const & str)
        {
            units = str;
        }
        void setUnits(sv_type const & var)
        {
            if (units.empty())
            {
                units = var.GetUnits();
            }
        }
        std::string const & getUnits() const
        {
            return units;
        }
        void fillUnits(sv_type & var) const
        {
            var.SetUnits(units.c_str());
        }
    private:
        std::string units;
    };
    template<UTL::ShmooData::VALUE_TYPE TYPE>
    class UnitsHolder<TYPE, false>
    {
    public:
        typedef typename traits::SVType<TYPE>::type sv_type;
        void setUnits(std::string const & units)
        {
            REPORT_SHMOO_ERROR("Result index is not a Float type", UTL_ERR_TYPE_MISMATCH, std::runtime_error);
        }
        void setUnits(sv_type const & units) {}
        std::string const & getUnits() const
        {
            static std::string emptyStr { "" };
            return emptyStr;
        }
        void fillUnits(sv_type &) const {}
    };

    // For the S data (For the M per-site)
    template<UTL::ShmooData::VALUE_TYPE TYPE, bool Array = traits::IsArray<TYPE>::value>
    class DataHolder
    {
    public:
        typedef typename traits::PrimitiveType<TYPE>::type type;
        typedef typename traits::SVType<TYPE>::site_type site_type;

        DataHolder() : data()
        {}

        template<class T>
        void setValue(T const & val)
        {
            data = val;
        }

        site_type getValue() const
        {
            return site_type(data);
        }

        type const & getData() const
        {
            return data;
        }
    private:
        type data;
    };

    template<typename T>
    struct GetPointers
    {
        template<typename Obj, typename PT>
        void operator()(Obj & obj, PT *& start, PT *& end) const
        {
            obj.GetPointers(start,end);
        }
    };
    // Enums are stored as int internally, and have no GetPointers external API
    template<>
    struct GetPointers<UTL::TMResultS1D>
    {
        template<typename Obj, typename PT>
        void operator()(Obj const & obj, PT const *& ostart, PT const *& oend) const
        {
            union
            {
                const int * iptr;
                const TM_RESULT * tptr;
            } start, end;
            UTL_SV_Helpers::GetPointers(obj, start.iptr, end.iptr);
            ostart = start.tptr;
            oend = end.tptr;
        }
        template<typename Obj, typename PT>
        void operator()(Obj & obj, PT *& ostart, PT *& oend) const
        {
            union
            {
                int * iptr;
                TM_RESULT * tptr;
            } start, end;
            UTL_SV_Helpers::GetPointers(obj, start.iptr, end.iptr);
            ostart = start.tptr;
            oend = end.tptr;
        }
    };
    // For the S1D data (For the M1D per-site)
    // S1D can be scalar valued, which can be used for reconstructing the SV
    template<UTL::ShmooData::VALUE_TYPE TYPE>
    class DataHolder<TYPE, true>
    {
    public:
        typedef typename traits::PrimitiveType<TYPE>::type type;
        typedef typename traits::SVType<TYPE>::site_type site_type;

        DataHolder() : data()
        {}

        void setValue(site_type const & val)
        {
            const type * start = NULL, * end = NULL;
            GetPointers<site_type>()(val, start, end);
            if (start)
            {
                data.reserve(end-start);
                data.assign(start, end);
            }
        }

        site_type getValue() const
        {
            site_type retVal(data.size());
            type * start = NULL, * end = NULL;
            GetPointers<site_type>()(retVal, start, end);
            if (start)
            {
                std::copy(data.begin(), data.end(), start);
            }

            return retVal;
        }
        void getData(const type *& start, const type *& stop) const
        {
            start = &data.front();
            stop = &data.back() + 1;
        }
    private:
        std::vector<type> data;
    };

    // For the S data (For the M per-site)
    template<UTL::ShmooData::VALUE_TYPE TYPE, bool Array = traits::IsArray<TYPE>::value>
    struct SizeCheck
    {
        typedef typename traits::SVType<TYPE>::type sv_type;

        template<class T>
        bool checkSize(T const &)
        { return true; }

        sv_type constructSV() const
        {
            return sv_type();
        }
    };
    // For the S1D data (For the M1D per-site)
    // S1D can be scalar valued, which can be used for reconstructing the SV
    template<UTL::ShmooData::VALUE_TYPE TYPE>
    struct SizeCheck<TYPE, true>
    {
        typedef typename traits::SVType<TYPE>::type sv_type;

        SizeCheck() : size(0),initialized(false) {}
        template<class T>
        bool checkSize(T const & var)
        {
            if (!initialized)
            {
                size = var.GetSize();
                initialized = true;
            }
            else if (size != var.GetSize())
            {
                REPORT_SHMOO_ERROR("M1D size does not match result size", UTL_ERR_INVALID_PARAMETER, std::runtime_error);
                return false;
            }
            return true;
        }
        sv_type constructSV() const
        {
            return sv_type(size);
        }
        size_t size;
        bool initialized;
    };
}



template<UTL::ShmooData::VALUE_TYPE TYPE>
struct PrimitiveDataHolder : public impl::DataHolder<TYPE>
{
    using typename impl::DataHolder<TYPE>::type;
};


// Verifies that the BasicVar is the right TYPE and CFG
// Not checking TMResultM enum type as it may require a string compare
// Will throw if there is an error
template<UTL::ShmooData::VALUE_TYPE TYPE>
bool CheckVar(UTL::BasicVar const & var)
{
    typedef typename traits::SVType<TYPE>::type sv_type;
    if (static_cast<UTL::SV_CONFIG>(sv_type::CFG) == var.GetConfig() && static_cast<UTL::SV_TYPE>(sv_type::TYPE) == var.GetType()) //SPR 158280, vkurkchi
    {
        return true;
    }
    else
    {
        REPORT_SHMOO_ERROR("Incorrect BasicVar type", UTL_ERR_INVALID_PARAMETER, std::runtime_error);
        return false;
    }
}


template<class LH, class RH>
inline bool CheckRange(LH const & lh, RH const & rh)
{
    return std::equal(lh.begin(), lh.end(), rh.begin(), std::less<boost::multi_array_types::index>());
}

namespace UTL
{
    typedef boost::multi_array_types::index index_type;
    typedef boost::array<index_type, 4> array_index_type;
    class ShmooData::ShmooDataImpl
    {
        // Typedefs
    private:
        class ResultDataBase
        {
        public:
            ResultDataBase(std::string const & name) : name(name)
            {}

            virtual ~ResultDataBase()
            {}

            void setPins(UTL::PinML const & pins)
            {
                this->pins = pins;
            }
            UTL::PinML const & getPins() const
            {
                return pins;
            }

            std::string const & getName() const
            {
                return name;
            }
            virtual UTL::ShmooData::VALUE_TYPE getType() const = 0;
            virtual UTL::BasicVar getValue(array_index_type const & index) const = 0;
            virtual bool setValue(UTL::SITE, array_index_type const & index, UTL::BasicVar const & var) = 0;

            virtual bool isValueValid(array_index_type const &) = 0;
            virtual bool isValueValid(UTL::SITE, array_index_type const &) = 0;

            // Units
            virtual std::string const & getUnits() const = 0;
            virtual void setUnits(std::string const &) = 0;
            virtual boost::shared_ptr<ResultDataBase> clone() const = 0;

        private:
            std::string name;
            UTL::PinML pins;
        };
        template<UTL::ShmooData::VALUE_TYPE TYPE>
        class ResultData : public ResultDataBase, impl::UnitsHolder<TYPE>, impl::SizeCheck<TYPE>
        {
            typedef typename traits::SVType<TYPE>::type sv_type;
            typedef typename traits::PrimitiveType<TYPE>::type type;
        public:
            ResultData(std::string const & name, array_index_type const & dims) : ResultDataBase(name), impl::UnitsHolder<TYPE>(), data(Allocator(dims)), is_valid(dims)
            {}

            ~ResultData()
            {}
            boost::shared_ptr<ResultDataBase> clone() const
            {
                return boost::make_shared<ResultData>(*this);
            }

            UTL::ShmooData::VALUE_TYPE getType() const
            {
                return TYPE;
            }
            bool isValueValid(array_index_type const & index)
            {
                return is_valid(index);
            }
            bool isValueValid(UTL::SITE site, array_index_type const & index)
            {
                if (!is_valid(index) || !data.SiteHasPointer(site))
                    return false;
                return data(site).array(index).is_valid;

            }
            UTL::BasicVar getValue(array_index_type const & index) const
            {
                sv_type retVal = UTL::UTL_VOID;

                if (is_valid(index))
                {
                    // Construct the SV - will size if it is an M1D
                    retVal = this->constructSV();
                    for (UTL::SiteIter si1 = UTL::ActiveSites.Begin(); !si1.End(); ++si1)
                    {
                        UTL::SITE site = *si1;
                        if (data.SiteHasPointer(site))
                        {
                            const typename Data::ArrayData & arrayData = data(site).array(index);
                            if (arrayData.is_valid)
                            {
                                retVal[site] = arrayData.data.getValue();
                            }
                            else
                            {
                                retVal[site] = UTL_VOID;
                            }
                        }
                        else
                        {
                            retVal[site] = UTL_VOID;
                        }
                    }
                    // Fill in the units for FloatM/FloatM1D
                    this->fillUnits(retVal);
                }
                return retVal;
            }

            bool setValue(UTL::SITE site, array_index_type const & index, UTL::BasicVar const & var)
            {
                // FIXME: in unit tests, this should throw like it does in runtime
                if (!CheckVar<TYPE>(var))
                    return false;
                sv_type const & sv = reinterpret_cast<sv_type const &>(var);
                if (sv.Valid())
                {
                    // FIXME: in unit tests, this should throw like it does in runtime
                    if (!impl::SizeCheck<TYPE>::checkSize(sv))
                        return false;
                    impl::UnitsHolder<TYPE>::setUnits(sv);
                    is_valid(index) = true;
                    data(site).array(index).setValue(sv[site]);
                }
                else
                {
                    data(site).array(index).setInvalid();
                }
                return true;
            }
            // Fundamental gets:

            type getFundamentalValue(UTL::SITE site, array_index_type const & index) const
            {
                if (data.SiteHasPointer(site))
                {
                    if (is_valid(index))
                    {
                        const typename Data::ArrayData & arrayData = data(site).array(index);
                        if (arrayData.is_valid)
                        {
                            return arrayData.data.getData();
                        }
                        else
                        {
                            REPORT_SHMOO_ERROR("Site value is void", UTL_ERR_INVALID_SITE, std::runtime_error);
                        }
                    }
                    else
                    {
                        REPORT_SHMOO_ERROR("Value is void", UTL_ERR_INVALID_OBJECT, std::runtime_error);
                    }
                }
                else
                {
                    REPORT_SHMOO_ERROR("Site value is void", UTL_ERR_INVALID_SITE, std::runtime_error);
                }
                return type();
            }

            void getFundamentalArray(UTL::SITE site, array_index_type const & index, const type * &start, const type * &stop) const
            {
                if (data.SiteHasPointer(site))
                {
                    if (is_valid(index))
                    {
                        const typename Data::ArrayData & arrayData = data(site).array(index);
                        if (arrayData.is_valid)
                        {
                            arrayData.data.getData(start, stop);
                        }
                        else
                        {
                            REPORT_SHMOO_ERROR("Site value is void", UTL_ERR_INVALID_SITE, std::runtime_error);
                        }
                    }
                    else
                    {
                        REPORT_SHMOO_ERROR("Value is void", UTL_ERR_INVALID_OBJECT, std::runtime_error);
                    }
                }
                else
                {
                    REPORT_SHMOO_ERROR("Site value is void", UTL_ERR_INVALID_SITE, std::runtime_error);
                }
            }

            // Units
            std::string const & getUnits() const
            {
                return impl::UnitsHolder<TYPE>::getUnits();
            }
            void setUnits(std::string const & units)
            {
                impl::UnitsHolder<TYPE>::setUnits(units);
            }

        private:
            struct Data
            {
                Data(array_index_type const & dims) : array(dims)
                {}

                typedef impl::DataHolder<TYPE> holder_type;
                typedef typename holder_type::type primitive_type;
                struct ArrayData
                {
                    ArrayData() : data(), is_valid(false)
                    {}

                    void setInvalid()
                    {
                        is_valid = false;
                    }
                    template<class T>
                    void setValue(T const & val)
                    {
                        is_valid = val.Valid();
                        if (is_valid)
                            data.setValue(val);
                    }

                    // Holds the data for the VALUE_TYPE
                    // uses the above impl namespaced classes
                    // For instance, VALUE_FloatM1D will get the DataHolder version for M1D,
                    // resulting in a class that has:
                    //  std::vector<double> data;
                    holder_type data;
                    bool is_valid;
                };
                boost::multi_array<ArrayData,4> array;
            };
            struct Allocator
            {
                Allocator(array_index_type const & dims) : dims(dims)
                {}

                boost::shared_ptr<Data> operator()() const
                {
                    return boost::make_shared<Data>(dims);
                }

                array_index_type dims;
            };
            UTL::SV::Sites::SiteHolder<Data> data;
            boost::multi_array<bool,4> is_valid;

            friend class Allocator;
        };

        // boost::container::flat_map is stored as a std::vector
        // This has many advantages over std::map, with some disadvantages:
        // Disadvantages for our use case:
        //      Insertion requires reallocation and is slower.
        // Advantages for our use case:
        //      Faster lookup speed, better cache performance
        // Lookup is more important than insertion time for this map.
        typedef boost::container::flat_map<std::string, unsigned> result_map_type;
        typedef std::vector<boost::shared_ptr<ResultDataBase> > result_vector_type;

        // Second pair is: <isAxisScalar, ScalarValue>
        typedef std::pair<UTL::UnsignedM,std::pair<bool,unsigned> > axis_type;
        typedef boost::array<axis_type, 3> axis_array_type;


        typedef boost::array<index_type, 3> transition_index_type;

    private:
        // Transitions + Error Data - one instance per site
        class TransitionsAndErrorData
        {
        private:
            typedef boost::container::flat_map<array_index_type, std::string> error_map_type;
        public:
            TransitionsAndErrorData(transition_index_type const & dims) : data(dims), error_data() {}

            void add(transition_index_type const & idx, unsigned x)
            {
                data(idx).add(x);
            }
            unsigned size(transition_index_type const & idx) const
            {
                return data(idx).size();
            }
            unsigned get(transition_index_type const & idx, unsigned transition) const
            {
                return data(idx).get(transition);
            }
            void setErrorMessage(array_index_type const & idx, const char * msg)
            {
                error_data[idx] = msg;
            }
            bool hasErrorMessage(array_index_type const & idx) const
            {
                error_map_type::const_iterator it = error_data.find(idx);
                if (it != error_data.end())
                {
                    return true;
                }
                return false;
            }
            const char * getErrorMessage(array_index_type const & idx) const
            {
                error_map_type::const_iterator it = error_data.find(idx);
                if (it != error_data.end())
                {
                    return it->second.c_str();
                }
                return "";
            }
        public:
            // Allocator for SiteHolder. Used to size the multi_array from the dimensions in ShmooDataImpl.
            struct Allocator
            {
                Allocator(transition_index_type const & dims) : dims(dims) {}

                typedef UTL::SV::Sites::SiteHolder<TransitionsAndErrorData>::ptr_type ptr_type;
                ptr_type operator()() const
                {
                    return boost::make_shared<TransitionsAndErrorData>(dims);
                }

                // Reference as it can change from resize()
                transition_index_type const & dims;
            };
        private:
            // Simple wrapper around vector to reserve & error on out of range
            struct Data
            {
                Data()
                {
                    vec.reserve(4);
                }

                size_t size() const
                {
                    return vec.size();
                }
                unsigned get(size_t pos) const
                {
                    if (pos < vec.size())
                    {
                        return vec[pos];
                    }
                    else
                    {
                        REPORT_SHMOO_ERROR("Transition index out of range", UTL_ERR_PARAMETER_OUT_OF_RANGE, std::out_of_range);
                    }
                    return 0;
                }
                void add(unsigned val)
                {
                    vec.push_back(val);
                }

            private:
                std::vector<unsigned> vec;
            };
            boost::multi_array<Data, 3> data;

            error_map_type error_data;
        };
    // Public API
    public:
        ShmooDataImpl () :
            transitions_array_dimensions(),
            transition_error_data(TransitionsAndErrorData::Allocator(transitions_array_dimensions)),
            result_map(), result_vec(), result_vec_dimensions(),
            sites_list(),
            pin_index(0),
            axis_count(0), axis_array(),
            pin_mode_enabled(false),
            is_setup(false),
            shmoo(UTL::UTL_VOID)
        {
            result_map.reserve(10);
            result_vec.reserve(10);
        }
        ~ShmooDataImpl()
        {
        }

        // Non-const mutators

        // Gets the next index from the size of the vector (which is the last index+1)
        // Then add the values to the vector and map
        unsigned add (std::string const & name, UTL::ShmooData::VALUE_TYPE type)
        {
            if (!is_setup)
            {
                REPORT_SHMOO_ERROR("Attempt to add result to ShmooData that has not been setup", UTL_ERR_INVALID_CONTEXT, std::runtime_error);
                return 0;
            }

            unsigned next = result_vec.size();
            boost::shared_ptr<ResultDataBase> ptr;
            switch (type)
            {
            case UTL::ShmooData::VALUE_TMResultM:
                ptr = boost::make_shared<ResultData<UTL::ShmooData::VALUE_TMResultM> >(name, result_vec_dimensions);
                break;
            case UTL::ShmooData::VALUE_TMResultM1D:
                ptr = boost::make_shared<ResultData<UTL::ShmooData::VALUE_TMResultM1D> >(name, result_vec_dimensions);
                break;
            case UTL::ShmooData::VALUE_IntM:
                ptr = boost::make_shared<ResultData<UTL::ShmooData::VALUE_IntM> >(name, result_vec_dimensions);
                break;
            case UTL::ShmooData::VALUE_IntM1D:
                ptr = boost::make_shared<ResultData<UTL::ShmooData::VALUE_IntM1D> >(name, result_vec_dimensions);
                break;
            case UTL::ShmooData::VALUE_UnsignedM:
                ptr = boost::make_shared<ResultData<UTL::ShmooData::VALUE_UnsignedM> >(name, result_vec_dimensions);
                break;
            case UTL::ShmooData::VALUE_UnsignedM1D:
                ptr = boost::make_shared<ResultData<UTL::ShmooData::VALUE_UnsignedM1D> >(name, result_vec_dimensions);
                break;
            case UTL::ShmooData::VALUE_FloatM:
                ptr = boost::make_shared<ResultData<UTL::ShmooData::VALUE_FloatM> >(name, result_vec_dimensions);
                break;
            case UTL::ShmooData::VALUE_FloatM1D:
                ptr = boost::make_shared<ResultData<UTL::ShmooData::VALUE_FloatM1D> >(name, result_vec_dimensions);
                break;
            default:
                REPORT_SHMOO_ERROR("Unexpected VALUE_TYPE", UTL_ERR_INVALID_PARAMETER, std::runtime_error);
            }
            result_vec.push_back(ptr);
            result_map[name] = next;
            return next;
        }

        void clear ()
        {
            result_map.clear();
            result_vec.clear();
            pin_index = 0;
            axis_count = 0;
            axis_array_type empty_axis_array;
            axis_array.swap(empty_axis_array);
        }

        void setPinIndex (int val)
        {
            if (val >= -1 && val < result_vec_dimensions[0]-1)
            {
                pin_index = val+1;
            }
            else
            {
                REPORT_SHMOO_ERROR("Pin index out of range", UTL_ERR_PARAMETER_OUT_OF_RANGE, std::runtime_error);
            }
        }

        void setAxis (unsigned index, UTL::UnsignedM const & coords)
        {
            if (!is_setup)
            {
                REPORT_SHMOO_ERROR("Attempt to set the axis index on a ShmooData that has not been setup", UTL_ERR_INVALID_CONTEXT, std::runtime_error);
                return;
            }
            if (index < axis_array_type::static_size && index < axis_count)
            {
                unsigned max_val = getMaxAxisCoordinate(index);
                if (coords <= max_val)
                {
                    axis_type & axis = axis_array[index];
                    axis.first = coords;
                    if (coords.GetDataConfig() == UTL::SV_SCALAR_S)
                    {
                        axis.second.first = true;
                        axis.second.second = coords.GetScalarValue();
                    }
                }
                else
                {
                    REPORT_SHMOO_ERROR("Axis coordinate out of range", UTL_ERR_PARAMETER_OUT_OF_RANGE, std::out_of_range);
                }
            }
            else
            {
                REPORT_SHMOO_ERROR("Axis index out of range", UTL_ERR_PARAMETER_OUT_OF_RANGE, std::out_of_range);
            }
        }

        void checkUnique(unsigned index)
        {
            if (result_vec[index].unique())
            {
                return;
            }
            else
            {
                result_vec[index] = result_vec[index]->clone();
            }
        }

        void setResultUnits(unsigned index, std::string const & units)
        {
            if (index < result_vec.size())
            {
                // Enforces the shared_ptr is unique (clones it if not)
                checkUnique(index);
                result_vec[index]->setUnits(units);
            }
            else
            {
                REPORT_SHMOO_ERROR("Result index out of range", UTL_ERR_PARAMETER_OUT_OF_RANGE, std::out_of_range);
            }
        }

        void setNumberOfAxes (unsigned count)
        {
            if (count <= 3)
            {
                axis_count = count;
            }
            else
            {
                REPORT_SHMOO_ERROR("Axis count must be <= 3", UTL_ERR_PARAMETER_OUT_OF_RANGE, std::out_of_range);
            }
        }

        bool setValue (unsigned index, UTL::BasicVar const & var)
        {
            if (!is_setup)
            {
                REPORT_SHMOO_ERROR("Attempt to set value on a ShmooData that has not been setup", UTL_ERR_INVALID_CONTEXT, std::runtime_error);
                return false;
            }

            if (index < result_vec.size())
            {
                // Enforces the shared_ptr is unique (clones it if not)
                checkUnique(index);
                array_index_type idx = { { pin_index, 0, 0, 0 } };
                for (UTL::SiteIter si1 = UTL::ActiveSites.Begin(); !si1.End(); ++si1)
                {
                    UTL::SITE site = *si1;
                    for (size_t it = 0; it < axis_count; ++it)
                    {
                        UTL::UnsignedM const & axis = axis_array[it].first;
                        idx[3-it] = axis[site];
                    }

                    if (!result_vec[index]->setValue(site, idx, var))
                        return false;
                }
                return true;
            }
            else
            {
                REPORT_SHMOO_ERROR("Result index out of range", UTL_ERR_PARAMETER_OUT_OF_RANGE, std::out_of_range);
                return false;
            }
        }

        void setPins(unsigned index, UTL::PinML const & pins)
        {
            if (index < result_vec.size())
            {
                // Enforces the shared_ptr is unique (clones it if not)
                checkUnique(index);
                return result_vec[index]->setPins(pins);
            }
            else
            {
                REPORT_SHMOO_ERROR("Result index out of range", UTL_ERR_PARAMETER_OUT_OF_RANGE, std::out_of_range);
            }
        }

        void resize (index_type numPins, index_type x, index_type y, index_type z)
        {
            // Resize should only be called once per ShmooDataImpl object,
            // and before any results are added
            if (result_vec.size())
            {
                REPORT_SHMOO_ERROR("Internal error: resize called after Setup", UTL_ERR_INVALID_CONTEXT, std::runtime_error);
            }
            // Dimensions stored as pins first, then reversed axis (from Z to X) so X is contiguous
            array_index_type dims = { { numPins, z, y, x } };
            result_vec_dimensions = dims;

            pin_mode_enabled = (numPins > 1);

            transition_index_type transition_size = { { numPins, z, y } };
            transitions_array_dimensions = transition_size;
            transition_error_data.Clear();
        }

        void setErrorMessage(const char * msg)
        {
            array_index_type idx = { { pin_index, 0, 0, 0 } };
            for (UTL::SiteIter si1 = UTL::ActiveSites.Begin(); !si1.End(); ++si1)
            {
                UTL::SITE site = *si1;
                for (size_t it = 0; it < axis_count; ++it)
                {
                    UTL::UnsignedM const & axis = axis_array[it].first;
                    idx[3-it] = axis[site];
                }
                transition_error_data(site).setErrorMessage(idx, msg);
            }
        }

        void addTransition(UTL::SITE site, index_type x, index_type y, index_type z, index_type pin_index)
        {
            transition_index_type idx = { { pin_index+1, z, y } };
            if (CheckRange(idx, transitions_array_dimensions))
            {
                transition_error_data(site).add(idx, x);
            }
            else
            {
                REPORT_SHMOO_ERROR("Index out of range", UTL_ERR_PARAMETER_OUT_OF_RANGE, std::out_of_range);
            }
        }

        // Const accessors

        unsigned getSize () const
        {
            return result_vec.size();
        }

        std::string const & getName (unsigned index) const
        {
            if (index < result_vec.size())
            {
                return result_vec[index]->getName();
            }
            else
            {
                REPORT_SHMOO_ERROR("Result index out of range", UTL_ERR_PARAMETER_OUT_OF_RANGE, std::out_of_range);
            }
            static std::string ret;
            return ret;
        }

        UTL::ShmooData::VALUE_TYPE getType (unsigned index) const
        {
            if (index < result_vec.size())
            {
                return result_vec[index]->getType();
            }
            else
            {
                REPORT_SHMOO_ERROR("Result index out of range", UTL_ERR_PARAMETER_OUT_OF_RANGE, std::out_of_range);
            }
            return UTL::ShmooData::VALUE_TYPE();
        }

        unsigned getIndex (std::string const & name) const
        {
            result_map_type::const_iterator it = result_map.find(name);
            if (it != result_map.end())
                return it -> second;

            return std::numeric_limits<unsigned>::max();
        }

        int getPinIndex () const
        {
            return pin_index-1;
        }

        const char * getResultUnits(unsigned index) const
        {
            if (index < result_vec.size())
            {
                return result_vec[index]->getUnits().c_str();
            }
            else
            {
                REPORT_SHMOO_ERROR("Result index out of range", UTL_ERR_PARAMETER_OUT_OF_RANGE, std::out_of_range);
            }
            return "";
        }

        UTL::UnsignedM const & getAxis (unsigned index) const
        {
            if (index < axis_array_type::static_size && index < axis_count)
            {
                return axis_array[index].first;
            }
            else
            {
                static UTL::UnsignedM retVal(0);
                return retVal;
            }
        }

        unsigned getMaxAxisCoordinate (unsigned index) const
        {
            if (index < axis_array_type::static_size && index < axis_count)
            {
                return result_vec_dimensions[3-index] - 1;
            }
            return 0;
        }

        int getMaxPinIndex() const
        {
            return pin_mode_enabled ? (result_vec_dimensions[0]-2) : -1;
        }

        void SetSitesList(UTL::Sites const & sites)
        {
            sites_list = sites;
        }

        UTL::Sites GetSitesList() const
        {
            return sites_list;
        }

        UTL::BasicVar getValue (unsigned index, index_type x, index_type y, index_type z, index_type pin_index) const
        {
            if (index < result_vec.size())
            {
                // Dimensions stored as pins first, then reversed axis (from Z to X) so X is contiguous
                array_index_type idx = { { pin_index+1, z, y, x } };
                if (CheckRange(idx, result_vec_dimensions))
                {
                    return result_vec[index]->getValue(idx);
                }
                else
                {
                    REPORT_SHMOO_ERROR("Index out of range", UTL_ERR_PARAMETER_OUT_OF_RANGE, std::out_of_range);
                }
            }
            else
            {
                REPORT_SHMOO_ERROR("Result index out of range", UTL_ERR_PARAMETER_OUT_OF_RANGE, std::out_of_range);
            }
            return UTL::UTL_VOID;
        }

        // Fundamental type getValues

        bool isValueValid(unsigned index, index_type x, index_type y, index_type z, index_type pin_index) const
        {
            if (index < result_vec.size())
            {
                // Dimensions stored as pins first, then reversed axis (from Z to X) so X is contiguous
                array_index_type idx = { { pin_index+1, z, y, x } };
                if (CheckRange(idx, result_vec_dimensions))
                {
                    return result_vec[index]->isValueValid(idx);
                }
                else
                {
                    REPORT_SHMOO_ERROR("Index out of range", UTL_ERR_PARAMETER_OUT_OF_RANGE, std::out_of_range);
                }
            }
            return false;
        }

        bool isValueValid(unsigned index, SITE site, index_type x, index_type y, index_type z, index_type pin_index) const
        {
            if (index < result_vec.size())
            {
                // Dimensions stored as pins first, then reversed axis (from Z to X) so X is contiguous
                array_index_type idx = { { pin_index+1, z, y, x } };
                if (CheckRange(idx, result_vec_dimensions))
                {
                    return result_vec[index]->isValueValid(site, idx);
                }
                else
                {
                    REPORT_SHMOO_ERROR("Index out of range", UTL_ERR_PARAMETER_OUT_OF_RANGE, std::out_of_range);
                }
            }
            return false;
        }

        template<UTL::ShmooData::VALUE_TYPE TYPE>
        typename traits::PrimitiveType<TYPE>::type getFundamentalValue(unsigned index,
                        SITE site,
                        index_type x,
                        index_type y,
                        index_type z,
                        index_type pin_index) const
        {
            typedef typename traits::PrimitiveType<TYPE>::type type;
            if (index < result_vec.size())
            {
                if (UTL::SV::Sites::IsLoadedSite(site))
                {
                    typedef ResultData<TYPE> result_type;
                    const result_type * ptr = dynamic_cast<const result_type *>(result_vec[index].get());
                    if (ptr)
                    {
                        array_index_type idx = { { pin_index+1, z, y, x } };
                        if (CheckRange(idx, result_vec_dimensions))
                        {
                            return ptr->getFundamentalValue(site, idx);
                        }
                        else
                        {
                            REPORT_SHMOO_ERROR("Index out of range", UTL_ERR_PARAMETER_OUT_OF_RANGE, std::out_of_range);
                        }
                    }
                    else
                    {
                        REPORT_SHMOO_ERROR("Result type does not match Get type", UTL_ERR_TYPE_MISMATCH, std::runtime_error);
                    }
                }
                else
                {
                    REPORT_SHMOO_ERROR("Site is not in the LoadedSites set", UTL_ERR_INVALID_SITE, std::runtime_error);
                }
            }
            else
            {
                REPORT_SHMOO_ERROR("Result index out of range", UTL_ERR_PARAMETER_OUT_OF_RANGE, std::out_of_range);
            }
            return type();
        }

        template<UTL::ShmooData::VALUE_TYPE TYPE>
        void getFundamentalArray(unsigned index,
                        SITE site,
                        index_type x,
                        index_type y,
                        index_type z,
                        index_type pin_index,
                        typename traits::PrimitiveType<TYPE>::type const * & start,
                        typename traits::PrimitiveType<TYPE>::type const * & stop) const
        {
            if (index < result_vec.size())
            {
                if (UTL::SV::Sites::IsLoadedSite(site))
                {
                    typedef ResultData<TYPE> result_type;
                    const result_type * ptr = dynamic_cast<const result_type *>(result_vec[index].get());
                    if (ptr)
                    {
                        array_index_type idx = { { pin_index+1, z, y, x } };
                        if (CheckRange(idx, result_vec_dimensions))
                        {
                            ptr->getFundamentalArray(site, idx, start, stop);
                        }
                        else
                        {
                            REPORT_SHMOO_ERROR("Index out of range", UTL_ERR_PARAMETER_OUT_OF_RANGE, std::out_of_range);
                        }
                    }
                    else
                    {
                        REPORT_SHMOO_ERROR("Result type does not match Get type", UTL_ERR_TYPE_MISMATCH, std::runtime_error);
                    }
                }
                else
                {
                    REPORT_SHMOO_ERROR("Site is not in the LoadedSites set", UTL_ERR_INVALID_SITE, std::runtime_error);
                }
            }
            else
            {
                REPORT_SHMOO_ERROR("Result index out of range", UTL_ERR_PARAMETER_OUT_OF_RANGE, std::out_of_range);
            }
        }


        UTL::PinML const & getPins(unsigned index) const
        {
            if (index < result_vec.size())
            {
                return result_vec[index]->getPins();
            }
            else
            {
                REPORT_SHMOO_ERROR("Result index out of range", UTL_ERR_PARAMETER_OUT_OF_RANGE, std::out_of_range);
            }
            return UTL::UTL_VOID;
        }

        unsigned getNumberOfAxes() const
        {
            return axis_count;
        }

        const char * getErrorMessage(UTL::SITE site, index_type x, index_type y, index_type z, index_type pin_index)
        {
            array_index_type idx = { { pin_index+1, z, y, x } };
            if (CheckRange(idx, result_vec_dimensions))
            {
                if (transition_error_data(site).hasErrorMessage(idx))
                {
                    return transition_error_data(site).getErrorMessage(idx);
                }
                else
                {
                    REPORT_SHMOO_ERROR("No error reported for this location", UTL_ERR_OBJECT_NOT_FOUND, std::runtime_error);
                }
            }
            else
            {
                REPORT_SHMOO_ERROR("Error index out of range", UTL_ERR_PARAMETER_OUT_OF_RANGE, std::out_of_range);
            }
            return "";
        }

        unsigned getNumberOfTransitions(UTL::SITE site, index_type y, index_type z, index_type pin_index) const
        {
            transition_index_type idx = { { pin_index+1, z, y } };
            if (CheckRange(idx, transitions_array_dimensions))
            {
                if (transition_error_data.SiteHasPointer(site))
                {
                    return transition_error_data(site).size(idx);
                }
                else
                {
                    return 0;
                }
            }
            else
            {
                REPORT_SHMOO_ERROR("Transition index out of range", UTL_ERR_PARAMETER_OUT_OF_RANGE, std::out_of_range);
            }
            return 0;
        }

        unsigned getTransitionCoordinate(unsigned transition, UTL::SITE site, index_type y, index_type z, index_type pin_index)
        {
            transition_index_type idx = { { pin_index+1, z, y } };
            if (CheckRange(idx, transitions_array_dimensions))
            {
                if (transition_error_data.SiteHasPointer(site))
                {
                    return transition_error_data(site).get(idx, transition);
                }
                else
                {
                    REPORT_SHMOO_ERROR("Site has no transitions - use GetNumberOfTransitions to determine count first", UTL_ERR_INVALID_CONTEXT, std::runtime_error);
                }
            }
            else
            {
                REPORT_SHMOO_ERROR("Transition index out of range", UTL_ERR_PARAMETER_OUT_OF_RANGE, std::out_of_range);
            }
            return 0;
        }

        void setIsSetup()
        {
            is_setup = true;
        }

        bool isSetup() const
        {
            return is_setup;
        }

        void SetShmoo(UTL::Shmoo const & shmoo)
        {
            this->shmoo = shmoo;
        }

        UTL::Shmoo GetShmoo() const
        {
            return shmoo;
        }

        // Static methods

        static shmoodata_ptr GetShmooDataImpl (UTL::ShmooData const & data)
        {
            return data.impl;
        }

        // Member data
    private:
        transition_index_type transitions_array_dimensions;
        UTL::SV::Sites::SiteHolder<TransitionsAndErrorData> transition_error_data;
        result_map_type result_map;
        result_vector_type result_vec;
        array_index_type result_vec_dimensions;

        UTL::Sites sites_list;

        int pin_index;

        unsigned axis_count;
        axis_array_type axis_array;

        bool pin_mode_enabled;
        bool is_setup;

        UTL::Shmoo shmoo;

        // Private methods
    };

    ShmooData::ShmooData () : impl(new ShmooDataImpl())
    {
        UTL_TRACE_OBJECTS_NONCONST();
    }

    ShmooData::ShmooData (const ShmooData & other) : impl(new ShmooDataImpl(*other.impl))
    {
        UTL_TRACE_OBJECTS_NONCONST();
    }

    ShmooData::~ShmooData ()
    {
        UTL_TRACE_OBJECTS_NONCONST();
    }

    ShmooData & ShmooData::operator = (const ShmooData & other)
    {
        UTL_TRACE_OBJECTS_NONCONST();
        if (&other == this)
            return *this;
        impl.reset(new ShmooDataImpl(*other.impl));
        return *this;
    }

    unsigned ShmooData::AddResult (const char * name, ShmooData::VALUE_TYPE type)
    {
        UTL_TRACE_OBJECTS_NONCONST();
        return impl -> add(name, type);
    }

    unsigned ShmooData::GetResultCount () const
    {
        UTL_TRACE_OBJECTS_CONST();
        return impl -> getSize();
    }

    const char* ShmooData::GetResultName (unsigned result_index) const
    {
        UTL_TRACE_OBJECTS_CONST();
        return impl -> getName(result_index).c_str();
    }

    ShmooData::VALUE_TYPE ShmooData::GetResultType (unsigned result_index) const
    {
        UTL_TRACE_OBJECTS_CONST();
        return impl -> getType(result_index);
    }

    unsigned ShmooData::GetResultIndex (const char * name) const
    {
        UTL_TRACE_OBJECTS_CONST();
        return impl -> getIndex(name);
    }

    void ShmooData::SetResultUnits (unsigned result_index, const char* units)
    {
        UTL_TRACE_OBJECTS_NONCONST();
        impl->setResultUnits(result_index, units);
    }

    const char* ShmooData::GetResultUnits (unsigned result_index) const
    {
        UTL_TRACE_OBJECTS_CONST();
        return impl->getResultUnits(result_index);
    }

    void ShmooData::Setup (const Shmoo & shmoo)
    {
        UTL_TRACE_OBJECTS_NONCONST();
        if (impl->isSetup())
            Cleanup();

        impl->SetShmoo(shmoo);
        impl->SetSitesList(UTL::ActiveSites);

        unsigned numAxes = shmoo.GetNumberOfAxes();
        impl -> setNumberOfAxes(numAxes);

        boost::array<int,3> dims;
        dims.assign(1);
        for(unsigned it = 0; it < numAxes; ++it)
        {
            // Number of steps + 1 to get number of values
            // ie: 0, 1, 2 takes 2 steps to get from 0 to 1, then 1 to 2
            // but has 3 values
            dims[it] = shmoo.GetAxis(it).GetNumberOfSteps()+1;
        }
        // Always have 1 pin value (allpins - index -1)
        unsigned pinSize = 1;
        if (shmoo.GetShmooByPin())
        {
            int num = shmoo.GetAxis(0).GetPinFilter().GetNumPins();
            if (num > 1) // single pin can be run as by pin for SetupContext
                pinSize += num;
        }
        impl -> resize(pinSize, dims[0], dims[1], dims[2]);
        impl -> setIsSetup();
        AddResult("Test Result", VALUE_TMResultM);
    }

    void ShmooData::Cleanup ()
    {
        UTL_TRACE_OBJECTS_NONCONST();
        impl.reset(new ShmooDataImpl());
    }

    void ShmooData::SetPinIndex (int index)
    {
        UTL_TRACE_OBJECTS_NONCONST();
        impl -> setPinIndex(index);
    }

    int ShmooData::GetPinIndex () const
    {
        UTL_TRACE_OBJECTS_CONST();
        return impl -> getPinIndex();
    }

    int ShmooData::GetMaxPinIndex () const
    {
        UTL_TRACE_OBJECTS_CONST();
        return impl -> getMaxPinIndex();
    }

    unsigned ShmooData::GetNumberOfAxes () const
    {
        UTL_TRACE_OBJECTS_CONST();
        return impl -> getNumberOfAxes();
    }

    void ShmooData::SetAxisCoordinate (unsigned axis_index, const UnsignedM & coordinate)
    {
        UTL_TRACE_OBJECTS_NONCONST();
        impl -> setAxis(axis_index, coordinate);
    }

    UnsignedM ShmooData::GetAxisCoordinate (unsigned axis_index) const
    {
        UTL_TRACE_OBJECTS_CONST();
        return impl -> getAxis(axis_index);
    }

    unsigned ShmooData::GetMaxAxisCoordinate (unsigned axis_index) const
    {
        UTL_TRACE_OBJECTS_CONST();
        return impl -> getMaxAxisCoordinate(axis_index);
    }

    void ShmooData::SetValue (unsigned result_index, const BasicVar & value)
    {
        UTL_TRACE_OBJECTS_NONCONST();
        impl -> setValue(result_index, value);
    }

    void ShmooData::SetPins (unsigned result_index, const PinML& pins)
    {
        UTL_TRACE_OBJECTS_NONCONST();
        impl -> setPins(result_index, pins);
    }

    bool ShmooData::IsValueValid (unsigned result_index,
                                  unsigned x,
                                  unsigned y,
                                  unsigned z,
                                  int pin_index) const
    {
        UTL_TRACE_OBJECTS_CONST();
        return impl -> isValueValid(result_index, x, y, z, pin_index);
    }

    bool ShmooData::IsValueValid (unsigned result_index, SITE s,
                                  unsigned x,
                                  unsigned y,
                                  unsigned z,
                                  int pin_index) const
    {
        UTL_TRACE_OBJECTS_CONST();
        return impl -> isValueValid(result_index, s, x, y, z, pin_index);
    }

    BasicVar ShmooData::GetValue (unsigned result_index,
                                  unsigned x,
                                  unsigned y,
                                  unsigned z,
                                  int pin_index) const
    {
        UTL_TRACE_OBJECTS_CONST();
        return impl -> getValue(result_index, x, y, z, pin_index);
    }

    TM_RESULT ShmooData::GetTestResultValue (unsigned result_index, SITE s,
                                  unsigned x,
                                  unsigned y,
                                  unsigned z,
                                  int pin_index) const
    {
        UTL_TRACE_OBJECTS_CONST();
        return impl -> getFundamentalValue<VALUE_TMResultM>(result_index, s, x, y, z, pin_index);
    }

    void ShmooData::GetTestResultArrayValue (const TM_RESULT*& start, const TM_RESULT*& stop,
                           unsigned result_index, SITE s,
                           unsigned x,
                           unsigned y,
                           unsigned z,
                           int pin_index) const
    {
        UTL_TRACE_OBJECTS_CONST();
        impl -> getFundamentalArray<VALUE_TMResultM1D>(result_index, s, x, y, z, pin_index, start, stop);
    }

    int ShmooData::GetIntValue (unsigned result_index, SITE s,
                     unsigned x,
                     unsigned y,
                     unsigned z,
                     int pin_index) const
    {
        UTL_TRACE_OBJECTS_CONST();
        return impl -> getFundamentalValue<VALUE_IntM>(result_index, s, x, y, z, pin_index);
    }

    void ShmooData::GetIntArrayValue (const int*& start, const int*& stop,
                           unsigned result_index, SITE s,
                           unsigned x,
                           unsigned y,
                           unsigned z,
                           int pin_index) const
    {
        UTL_TRACE_OBJECTS_CONST();
        impl -> getFundamentalArray<VALUE_IntM1D>(result_index, s, x, y, z, pin_index, start, stop);
    }

    unsigned ShmooData::GetUnsignedValue (unsigned result_index, SITE s,
                               unsigned x,
                               unsigned y,
                               unsigned z,
                               int pin_index) const
    {
        UTL_TRACE_OBJECTS_CONST();
        return impl -> getFundamentalValue<VALUE_UnsignedM>(result_index, s, x, y, z, pin_index);
    }

    void ShmooData::GetUnsignedArrayValue (const unsigned*& start,
                                const unsigned*& stop,
                                unsigned result_index,
                                SITE s,
                                unsigned x,
                                unsigned y,
                                unsigned z,
                                int pin_index) const
    {
        UTL_TRACE_OBJECTS_CONST();
        impl -> getFundamentalArray<VALUE_UnsignedM1D>(result_index, s, x, y, z, pin_index, start, stop);
    }

    double ShmooData::GetFloatValue (unsigned result_index, SITE s,
                          unsigned x,
                          unsigned y,
                          unsigned z,
                          int pin_index) const
    {
        UTL_TRACE_OBJECTS_CONST();
        return impl -> getFundamentalValue<VALUE_FloatM>(result_index, s, x, y, z, pin_index);
    }

    void ShmooData::GetFloatArrayValue (const double*& start, const double*& stop,
                             unsigned result_index,
                             SITE s,
                             unsigned x,
                             unsigned y,
                             unsigned z,
                             int pin_index) const
    {
        UTL_TRACE_OBJECTS_CONST();
        impl -> getFundamentalArray<VALUE_FloatM1D>(result_index, s, x, y, z, pin_index, start, stop);
    }


    PinML ShmooData::GetPins (unsigned result_index) const
    {
        UTL_TRACE_OBJECTS_CONST();
        return impl -> getPins(result_index);
    }

    void ShmooData::AddTransition (SITE s, unsigned x,
                                   unsigned y,
                                   unsigned z,
                                   int pin_index) const
    {
        UTL_TRACE_OBJECTS_NONCONST();
        impl -> addTransition(s, x, y, z, pin_index);
    }

    unsigned ShmooData::GetTransitionCoordinate (
            unsigned transition,
            UTL::SITE site,
            unsigned y,
            unsigned z,
            int pin_index) const
    {
        UTL_TRACE_OBJECTS_CONST();
        return impl -> getTransitionCoordinate(transition, site, y, z, pin_index);
    }

    unsigned ShmooData::GetNumberOfTransitions (
            UTL::SITE site,
            unsigned y,
            unsigned z,
            int pin_index) const
    {
        UTL_TRACE_OBJECTS_CONST();
        return impl -> getNumberOfTransitions(site, y, z, pin_index);
    }

    void ShmooData::SetErrorMessage (const char * message)
    {
        UTL_TRACE_OBJECTS_NONCONST();
        impl -> setErrorMessage(message);
    }

    const char* ShmooData::GetErrorMessage (UTL::SITE site,
                                            unsigned x,
                                            unsigned y,
                                            unsigned z,
                                            int pin_index) const
    {
        UTL_TRACE_OBJECTS_CONST();
        return impl -> getErrorMessage(site,x,y,z,pin_index);
    }


    UTL::Sites ShmooData::GetSitesList() const
    {
        UTL_TRACE_OBJECTS_CONST();
        return impl -> GetSitesList();
    }

} // namespace

shmoodata_ptr GetShmooDataImpl (UTL::ShmooData const & data)
{
    return UTL::ShmooData::ShmooDataImpl::GetShmooDataImpl(data);
}

void ShmooDataTestSetup(UTL::ShmooData & data, boost::array<unsigned,4> const & dims, unsigned axisCount, std::vector<std::pair<std::string,UTL::ShmooData::VALUE_TYPE> > const & results)
{
    auto impl = GetShmooDataImpl(data);

    impl -> SetSitesList(UTL::ActiveSites);
    impl -> setNumberOfAxes(axisCount);
    impl -> resize(dims[0], dims[1], dims[2], dims[3]);
    impl -> setIsSetup();
    data.AddResult("Test Result", UTL::ShmooData::VALUE_TMResultM);
    typedef std::pair<std::string,UTL::ShmooData::VALUE_TYPE> const &  pair_type;
    for(pair_type const & val : results)
    {
        data.AddResult(val.first.c_str(), val.second);
    }
}
