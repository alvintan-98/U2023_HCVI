#pragma once

#include <iostream>
#include <iterator>
#include <sstream>

#include <STDFv4.h>
#include <internal/STDFv4Traits.h>

#include <boost/utility/enable_if.hpp>
#include <boost/type_traits/is_fundamental.hpp>
#include <boost/variant/apply_visitor.hpp>

namespace LTXC
{
    namespace STDFv4
    {
    template<class T> struct V_N_TYPECODES {};

#define DEFINE_TYPE_CODE(name,codeval) \
    template<> struct V_N_TYPECODES<name> { enum { value = codeval }; }
        DEFINE_TYPE_CODE(_b0,0);
        DEFINE_TYPE_CODE(_u1,1);
        DEFINE_TYPE_CODE(_u2,2);
        DEFINE_TYPE_CODE(_u4,3);
        DEFINE_TYPE_CODE(_i1,4);
        DEFINE_TYPE_CODE(_i2,5);
        DEFINE_TYPE_CODE(_i4,6);
        DEFINE_TYPE_CODE(_r4,7);
        DEFINE_TYPE_CODE(_r8,8);
        DEFINE_TYPE_CODE(_cn,10);
        DEFINE_TYPE_CODE(_bn,11);
        DEFINE_TYPE_CODE(_dn,12);
        DEFINE_TYPE_CODE(_n1,13);
#undef DEFINE_TYPE_CODE

        // See the spec for more details
        struct DataTypes
        {
            enum TYPES
            {
                _b0,         //  Spacer byte
                _u1,         //  unsigned char
                _u2,         //  unsigned short
                _u4,         //  unsigned int
                _u8,         //  unsigned long long
                _i1,         //  signed char
                _i2,         //  signed short
                _i4,         //  signed int
                _i8,         //  signed long long
                _r4,         //  float
                _r8,         //  double
                _cn,         //  char[] (string)
                _bn,         //  unsigned char[] (individual bytes, not a string)
                _dn,         //  dynamic bitset
                _n1,         //  nibble (byte split into 2 parts)
                _b1,         //  single byte
                _c1,         //  single char
                _vn,         //  varient type - can be multiple types
                _vn_vector,  //  varient type vector
                _kxcn,       //  vector of cn
                _kxn1,       //  vector of n1
                _kxr4,       //  vector of r4
                _kxu1,       //  vector of u1
                _kxu2,       //  vector of u2
                _kxu4,       //  vector of u4
                _kxu8,       //  vector of u8
                _cbitset     //  bitset
            };

            template<TYPES TYPE, class T> static size_t SizeOf(const T & ot);
            template<TYPES TYPE, class T, class CNT, class NM, typename... Args> static size_t SizeOf(const std::vector<T> & ot, CNT count, NM name, Args&&... args);

            template<TYPES TYPE, class Archive, class T> static void Serialize(Archive & ar, const T & ot);
            template<TYPES TYPE, class Archive, class T, class CNT, typename... Args> static void Serialize(Archive & ar, const std::vector<T> & ot, CNT count, Args&&... args);
        };

        namespace Helpers
        {
            // SizeOf - returns a size in number of bytes for the data type
            template<DataTypes::TYPES TYPE>
            struct SizeOfHelper
            {
                // Most fundamental types are just the size of their type (T)
                template<class T> static
                typename boost::enable_if<boost::is_fundamental<T>,size_t >::type execute(const T &)
                {
                    return sizeof(T);
                }

                // Vector is the size of the type T times the size of the vector
                template<class T> static
                size_t execute(const std::vector<T> & ot)
                {
                    return ot.size() * sizeof(T);
                }

                // Some records have a count of entries to output, regardless of the size of the vector. ie RSLT_CNT
                template<class T, class CNT> static
                size_t execute(const std::vector<T> &, CNT count)
                {
                    return count * sizeof(T);
                }
            };

            // Size of C*n type. C*n is: prefix of a u1 followed by the string.
            template<>
            struct SizeOfHelper<DataTypes::_cn>
            {
                template<class T> static
                size_t execute(const T & ot)
                {
                    auto size = ot.size();
                    // _cn supports up to max unsigned char (255) characters
                    if (size > std::numeric_limits<_u1>::max())
                        size = std::numeric_limits<_u1>::max();
                    return sizeof(_u1) + size;
                }
            };

            // Size of kxcn for a vector of C*n
            // Length of kxcn is in another field, so no need to output the size in the front
            template<>
            struct SizeOfHelper<DataTypes::_kxcn>
            {
                // Determine the size of each C*n using the above helper
                template<class T> static
                size_t execute(const std::vector<T> & ot)
                {
                    size_t size = 0;
                    for(size_t it = 0; it < ot.size(); ++it)
                    {
                        size += DataTypes::SizeOf<DataTypes::_cn>(ot[it]);
                    }
                    return size;
                }
                // Limit number of entries to 'count'
                template<class T, class CNT> static
                size_t execute(const std::vector<T> & ot, CNT count)
                {
                    size_t size = 0;
                    for(size_t it = 0; it < count; ++it)
                    {
                        size += DataTypes::SizeOf<DataTypes::_cn>(ot[it]);
                    }
                    return size;
                }
            };

            // Like C*n
            template<>
            struct SizeOfHelper<DataTypes::_bn>
            {
                template<class T> static
                size_t execute(const T & ot)
                {
                    return sizeof(_u1) + ot.size();
                }
            };

            // Special type. Length of bitfield as unsigned short, followed by the char's in the bitfield.
            template<>
            struct SizeOfHelper<DataTypes::_dn>
            {
                template<class T> static
                size_t execute(const T & ot)
                {
                    return sizeof(_u2) + ot.num_blocks();
                }
            };

            // Single byte bitset
            template<>
            struct SizeOfHelper<DataTypes::_cbitset>
            {
                template<class T> static
                size_t execute(const T &)
                {
                    return sizeof(_b1);
                }
            };

            // Varient type
            template<>
            struct SizeOfHelper<DataTypes::_vn>
            {
                // Size of the variant type, not including the type byte
                class sizeof_variant : public boost::static_visitor<>
                {
                public:
                    sizeof_variant(size_t & len, size_t & count, bool & aligned)
                        : _length(len), count(count), aligned(aligned) {}
                    // Fundamental types
                    template<class T>
                    typename boost::enable_if<boost::is_fundamental<T> >::type operator()(const T &) const
                    {
                        // For U2, U4, I2, I4, R4, R8, alignment is required
                        if (sizeof(T) >= 2 && aligned)
                        {
                            ++_length;
                            ++count;
                        }
                        _length += sizeof(T);
                    }
                    // Null byte - no output, type byte is uses as spacing
                    void operator()(const _b0 &) const
                    {
                    }
                    // String
                    void operator()(const _cn & ot) const
                    {
                        _length += Helpers::SizeOfHelper<DataTypes::_cn>::execute(ot);
                    }
                    // Byte list
                    void operator()(const _bn & ot) const
                    {
                        _length += Helpers::SizeOfHelper<DataTypes::_bn>::execute(ot);
                    }
                    // Dynamic bitset
                    void operator()(const _dn & ot) const
                    {
                        _length += Helpers::SizeOfHelper<DataTypes::_dn>::execute(ot);
                    }
                    // Nibble
                    void operator()(const _n1 &) const
                    {
                        _length += 1;
                    }
                    size_t & _length;
                    size_t & count;
                    bool aligned;
                };
                // Applies one of the above depending on the type of the variant stored in ot
                // See boost::variant for en example of how the boost variant type works
                template<class T> static
                size_t execute(const T & ot, size_t & count, bool aligned)
                {
                    size_t len = 1; // 1 byte for the type byte
                    boost::apply_visitor(sizeof_variant(len, count, aligned),ot);
                    return len;
                }
            };

            // Variant vector - sums the above per each entry in the vector
            template<>
            struct SizeOfHelper<DataTypes::_vn_vector>
            {
                template<class T, class CNT> static
                size_t execute(const T & ot, CNT originalCount, bool aligned, size_t & count)
                {
                    count = originalCount;
                    size_t len = 0, alignedLen = aligned ? 0 : 1;
                    typename T::const_iterator it = ot.begin(), end = it + originalCount;
                    for(; it != end; ++it)
                    {
                        auto valLen = SizeOfHelper<DataTypes::_vn>::execute(*it, count, aligned);
                        len += valLen;
                        alignedLen += valLen;
                        aligned = alignedLen % 2 == 0;
                    }
                    return len;
                }
            };

            // Serialize

            // Base serializer for fundamental types
            // Cast type to a byte pointer and output it to the stream
            template<DataTypes::TYPES TYPE>
            struct SerializeHelper
            {
                template<class Archive, class T> static
                typename boost::enable_if<boost::is_fundamental<T> >::type execute(Archive & ar, const T & ot)
                {
                    ar.write(reinterpret_cast<const char *>(&ot),sizeof(T));
                }
            };

            // String type. Calls the above serializer for length byte
            // Then outputs the string to the stream directly
            template<>
            struct SerializeHelper<DataTypes::_cn>
            {
                template<class Archive, class T> static
                void execute(Archive & ar, const T & ot)
                {
                    auto size = ot.size();
                    // _cn supports up to max unsigned char (255) characters
                    if (size > std::numeric_limits<_u1>::max())
                        size = std::numeric_limits<_u1>::max();

                    SerializeHelper<DataTypes::_u1>::execute(ar,static_cast<_u1>(size));
                    ar.write(ot.data(),size);
                }
            };

            // Calls the base serializer per each _u1
            template<>
            struct SerializeHelper<DataTypes::_kxu1>
            {
                template<class Archive, class T, class CNT> static
                void execute(Archive & ar, const T & ot, CNT count)
                {
                    typename T::const_iterator it = ot.begin(), end = it + count;
                    for(; it != end; ++it)
                        SerializeHelper<DataTypes::_u1>::execute(ar,*it);
                }
            };

            // Calls the base serializer per each _u2
            template<>
            struct SerializeHelper<DataTypes::_kxu2>
            {
                template<class Archive, class T, class CNT> static
                void execute(Archive & ar, const T & ot, CNT count)
                {
                    typename T::const_iterator it = ot.begin(), end = it + count;
                    for(; it != end; ++it)
                        SerializeHelper<DataTypes::_u2>::execute(ar,*it);
                }
            };

            // Calls the base serializer per each _u4
            template<>
            struct SerializeHelper<DataTypes::_kxu4>
            {
                template<class Archive, class T, class CNT> static
                void execute(Archive & ar, const T & ot, CNT count)
                {
                    typename T::const_iterator it = ot.begin(), end = it + count;
                    for(; it != end; ++it)
                        SerializeHelper<DataTypes::_u4>::execute(ar,*it);
                }
            };

            // Calls the base serializer per each _u8
            template<>
            struct SerializeHelper<DataTypes::_kxu8>
            {
                template<class Archive, class T, class CNT> static
                void execute(Archive & ar, const T & ot, CNT count)
                {
                    typename T::const_iterator it = ot.begin(), end = it + count;
                    for(; it != end; ++it)
                        SerializeHelper<DataTypes::_u8>::execute(ar,*it);
                }
            };

            // Calls the base serializer per each _n1 - an _n1 is just a single byte
            // The n1 type defined in this library has an accessor called _byte to get to the byte
            template<>
            struct SerializeHelper<DataTypes::_kxn1>
            {
                template<class Archive, class T, class CNT> static
                void execute(Archive & ar, const T & ot, CNT count)
                {
                    typename T::const_iterator it = ot.begin(), end = it + count;
                    for(; it != end; ++it)
                        SerializeHelper<DataTypes::_b1>::execute(ar,(*it)._byte);
                }
            };

            // Calls base serializer for each r4 (float)
            template<>
            struct SerializeHelper<DataTypes::_kxr4>
            {
                template<class Archive, class T, class CNT> static
                void execute(Archive & ar, const T & ot, CNT count)
                {
                    typename T::const_iterator it = ot.begin(), end = it + count;
                    for(; it != end; ++it)
                        SerializeHelper<DataTypes::_r4>::execute(ar,*it);
                }
            };

            // Calls _cn serializer for each C*n
            template<>
            struct SerializeHelper<DataTypes::_kxcn>
            {
                template<class Archive, class T, class CNT> static
                void execute(Archive & ar, const T & ot, CNT count)
                {
                    typename T::const_iterator it = ot.begin(), end = it + count;
                    for(; it != end; ++it)
                        SerializeHelper<DataTypes::_cn>::execute(ar,*it);
                }
            };

            // Like C*n: Output length (_u1), then output the bytes
            template<>
            struct SerializeHelper<DataTypes::_bn>
            {
                template<class Archive, class T> static
                void execute(Archive & ar, const T & ot)
                {
                    size_t len = ot.size();
                    SerializeHelper<DataTypes::_u1>::execute(ar,static_cast<_u1>(len));
                    ar.write(ot.data(),len);
                }
            };

            // Special: Output the number of bytes, then the block range of chars in the dynamic bitset
            template<>
            struct SerializeHelper<DataTypes::_dn>
            {
                template<class Archive, class T> static
                void execute(Archive & ar, const T & ot)
                {
                    SerializeHelper<DataTypes::_u2>::execute(ar,static_cast<_u2>(ot.size()));
                    boost::to_block_range(ot,std::ostream_iterator<unsigned char>(ar));
                }
            };

            // Output the single byte from the bitset
            template<>
            struct SerializeHelper<DataTypes::_cbitset>
            {
                template<class Archive, class T> static
                void execute(Archive & ar, const T & ot)
                {
                    SerializeHelper<DataTypes::_b1>::execute(ar,static_cast<_b1>(ot.to_ulong()));
                }
            };

            // Serialize the variant types - see boost::variant for an explanation of the visitor approach
            template<>
            struct SerializeHelper<DataTypes::_vn>
            {
                class serialize_variant : public boost::static_visitor<>
                {
                public:
                    serialize_variant(std::ostream & strm, bool aligned) : _strm(strm), aligned(aligned) {}

                    // Enabled/visible to the visitor only if T is a fundamental C type (char, float, int, etc)
                    // This prevents any other types from having the possibility ot casting to a fundamental type
                    // The type map V_N_TYPECODES is a compile time map from C++ types to an unsigned value
                    template<class T>
                    typename boost::enable_if<boost::is_fundamental<T> >::type operator()(const T & ot) const
                    {
                        // For U2, U4, I2, I4, R4, and R8
                        // If the stream is aligned, insert a pad byte so the value will be aligned
                        if (sizeof(T) >= 2 && aligned)
                            operator()(_b0{});

                        Helpers::SerializeHelper<DataTypes::_u1>::execute(_strm,static_cast<_u1>(V_N_TYPECODES<T>::value));

                        _strm.write(reinterpret_cast<const char *>(&ot),sizeof(T));
                    }
                    // Null byte, just output the type code (Stored in the type map V_N_TYPECODES)
                    void operator()(const _b0 &) const
                    {
                        Helpers::SerializeHelper<DataTypes::_u1>::execute(_strm,static_cast<_u1>(V_N_TYPECODES<_b0>::value));
                    }
                    // String - output type followed by serializer for C*n
                    void operator()(const _cn & ot) const
                    {
                        Helpers::SerializeHelper<DataTypes::_u1>::execute(_strm,static_cast<_u1>(V_N_TYPECODES<_cn>::value));
                        Helpers::SerializeHelper<DataTypes::_cn>::execute(_strm,ot);
                    }
                    // Bytelist
                    void operator()(const _bn & ot) const
                    {
                        Helpers::SerializeHelper<DataTypes::_u1>::execute(_strm,static_cast<_u1>(V_N_TYPECODES<_bn>::value));
                        Helpers::SerializeHelper<DataTypes::_bn>::execute(_strm,ot);
                    }
                    // dynamic bitset
                    void operator()(const _dn & ot) const
                    {
                        Helpers::SerializeHelper<DataTypes::_u1>::execute(_strm,static_cast<_u1>(V_N_TYPECODES<_dn>::value));
                        Helpers::SerializeHelper<DataTypes::_dn>::execute(_strm,ot);
                    }
                    // Nibble
                    void operator()(const _n1 & ot) const
                    {
                        Helpers::SerializeHelper<DataTypes::_u1>::execute(_strm,static_cast<_u1>(V_N_TYPECODES<_n1>::value));
                        Helpers::SerializeHelper<DataTypes::_b1>::execute(_strm,ot._byte);
                    }
                    std::ostream & _strm; // Reference from construction
                    bool aligned;
                };
                template<class Archive, class T> static
                void execute(Archive & ar, const T & ot, bool aligned)
                {
                    // Provide the visitred class with the stream to output to
                    boost::apply_visitor(serialize_variant(ar, aligned),ot);
                }
            };

            // Variant vector, serialize each value.
            // GDR outputs the length of the vector in a separate field
            template<>
            struct SerializeHelper<DataTypes::_vn_vector>
            {
                template<class Archive, class T, class CNT> static
                void execute(Archive & ar, const T & ot, CNT count, bool aligned)
                {
                    size_t dummyCount = 0;
                    size_t alignedLen = aligned ? 0 : 1;
                    typename T::const_iterator it = ot.begin(), end = it + count;
                    for(; it != end; ++it)
                    {
                        SerializeHelper<DataTypes::_vn>::execute(ar,*it, aligned);
                        alignedLen += SizeOfHelper<DataTypes::_vn>::execute(*it, dummyCount, aligned);
                        aligned = alignedLen % 2 == 0;
                    }
                }
            };
        }

        // Function to call the above size of helper with a better interface
        template<DataTypes::TYPES TYPE, class T> inline
        size_t DataTypes::SizeOf(const T & ot)
        {
            return Helpers::SizeOfHelper<TYPE>::execute(ot);
        }

        // Verifies that any vectors coming in that have a count from another field
        // has at least that many entries in the vector, otherwise throw an exception
        template<DataTypes::TYPES TYPE, class T, class CNT, class NM, typename... Args> inline
        size_t DataTypes::SizeOf(const std::vector<T> & ot, CNT count, NM name, Args&&... args)
        {
            if (ot.size() < static_cast<size_t>(count))
            {
                std::stringstream strm;
                strm << name << " has too few elements. Expected at least " << count << " but got " << ot.size();
                throw std::out_of_range(strm.str());
            }

            return Helpers::SizeOfHelper<TYPE>::execute(ot, count, std::forward<Args>(args)...);
        }

        // External interface to the above SerializeHelper
        template<DataTypes::TYPES TYPE, class Archive, class T> inline
        void DataTypes::Serialize(Archive & ar, const T & ot)
        {
            Helpers::SerializeHelper<TYPE>::execute(ar, ot);
        }

        // External interface to the above SerializeHelper with count
        template<DataTypes::TYPES TYPE, class Archive, class T, class CNT, typename... Args> inline
        void DataTypes::Serialize(Archive & ar, const std::vector<T> & ot, CNT count, Args&&... args)
        {
            Helpers::SerializeHelper<TYPE>::execute(ar, ot, count, std::forward<Args>(args)...);
        }

        // Serializes the basic STDF record header - see the spec for details.
        // TRAITS::TYPE and TRAITS::SUBTYPE are filled out with the values for each record type
        // See the definition of STDFv4RecordTraits
        // Also makes sure that no record goes beyond the max length for a record
        template<Record::TYPES TYPE, class Archive>
        inline void SerializeHeader(Archive & ar, int length)
        {
            if (length > std::numeric_limits<_u2>::max())
                throw std::overflow_error("Record length greater than max.");
            _u2 len = length;
            typedef STDFv4RecordTraits<TYPE> TRAITS;
            DataTypes::Serialize<DataTypes::_u2>(ar,len);
            DataTypes::Serialize<DataTypes::_u1>(ar,static_cast<_u1>(TRAITS::TYPE));
            DataTypes::Serialize<DataTypes::_u1>(ar,static_cast<_u1>(TRAITS::SUBTYPE));
        }

    }
}

