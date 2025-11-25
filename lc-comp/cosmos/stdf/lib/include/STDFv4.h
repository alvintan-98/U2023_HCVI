#pragma once

#include <exception>
#include <string>
#include <vector>
#include <bitset>
#include <boost/variant.hpp>
#include <boost/dynamic_bitset.hpp>

namespace LTXC
{
    namespace STDFv4
    {
        struct _b0 {};
    
        union _n1
        {
            _n1() : _byte() {}
            _n1(char byte) : _byte(byte) {}
            _n1(const _n1 & ot) : _byte(ot._byte) {}

            char _byte;
            struct
            {
                unsigned char first  : 4;
                unsigned char second : 4;
            };
            bool operator==(_n1 ot) const
            {
                return ot._byte == _byte;
            }
        };
    
        typedef unsigned char  _u1;
        typedef unsigned short _u2;
        typedef unsigned int  _u4;
        typedef unsigned long long _u8;
    
        typedef char  _i1;
        typedef short _i2;
        typedef signed int  _i4;
        typedef long long _i8;
    
        typedef float  _r4;
        typedef double _r8;
    
        typedef std::string _cn;
    
        typedef char _b1;
        typedef std::vector<char> _bn;
        typedef char _c1;
        typedef std::string _cn;
        typedef boost::dynamic_bitset<unsigned char> _dn;

        typedef std::vector<_cn> _kxcn;
        typedef std::vector<_n1> _kxn1;
        typedef std::vector<_r4> _kxr4;
        typedef std::vector<_u1> _kxu1;
        typedef std::vector<_u2> _kxu2;
        typedef std::vector<_u4> _kxu4;
        typedef std::vector<_u8> _kxu8;
    
        typedef boost::variant<_u1,_u2,_u4,_i1,_i2,_i4,_r4,_r8,_cn,_bn,_dn,_n1> _vn;
        typedef std::vector<_vn> _vn_vector;
    
        typedef std::bitset<8> _cbitset;
    
        // Compile-time record type/subtype short
        template<char T, char S>
        struct RecordType
        {
            enum
            {
                value = T | (S << 8)
            };
        };
    
    
    
        class record_bad_cast : public std::bad_cast
        {
        public:
            record_bad_cast(const std::type_info * requested, const std::type_info * was)
                : _requested(requested),_was(was)
            {}
            record_bad_cast(const std::type_info & requested, const std::type_info & was)
                : _requested(&requested),_was(&was)
            {}
            virtual ~record_bad_cast() throw()
            {}
            const std::type_info * requested() const
            {
                return _requested;
            }
            const std::type_info * was() const
            {
                return _was;
            }
        private:
            const std::type_info * _requested, * _was;
    
        };
    }
}

#include "STDFv4Records.h"
#include "STDFv4Writer.h"

