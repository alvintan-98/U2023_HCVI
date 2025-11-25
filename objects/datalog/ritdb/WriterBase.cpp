#include "RITdbWriters.h"
#include "StringRef.h"
#include "RITdbRows.h"
#include "cosmlib/token/Token.h"
#include "cosmlib/time/CpuTickTime.h"
#include "cosmlib/thread_support/Mutex.h"
#include <boost/uuid/random_generator.hpp>
#include <boost/uuid/uuid_io.hpp>
#include <boost/container/flat_map.hpp>

using namespace UTL;
using namespace LTXC;

namespace {
    class NameNumIdx { 
        class HKeyGen : Cosmos::TokenParser {
            HKeyGen(): TokenParser("","") {} // Instantiate with no separators for full string parse.
            ~HKeyGen() {}
        public:
            static HKeyGen &get() {
                static HKeyGen *self(new HKeyGen());
                return *self;
            }

            // Local version of Cosmos::TokenParser::_parse method using stack variables for multi-entrant thread safety.
            //  Since whole string is parsed, 
            Token::KeyType genKey(const char *b) const {
                KeyType ky = 0;
                if (b == 0) return ky;
                const char *s = b;
                int codeR = 0;
                int bitOffs = 0; 
                while (1) {
                    unsigned int i = *s++;
                    codeR = _parseTbl[i];
                    if (codeR < 0) {
                        if (codeR & 1) break;	// Negative&Odd = Done, Null or seperator.
                        if (bitOffs == 0) b = s; // For leading WS move beginning pointer.
                        continue;			// Skip embedded WS.
                    }
                    int codeL = codeR;
                    int shift = bitOffs & 0x1f;
                    if (!shift) codeR = 0;
                    else {
                        codeL <<= shift;
                        codeR >>= (32 - shift);
                    }
                    union {
                        unsigned long long whole;
                        unsigned int       i32[2];
                        unsigned char      byte[8];
                    } code;
                    if (bitOffs & 0x20) code.i32[0] = codeR, code.i32[1] = codeL;
                    else                code.i32[0] = codeL, code.i32[1] = codeR;
                    ky += code.whole;
                    bitOffs += 5;
                }
                return ky;
            }
            HKeyGen(const HKeyGen&) = delete;
            HKeyGen &operator=(const HKeyGen&) = delete;
        };
        int64_t _hkey;
        int64_t _tnum;
    public:
        bool operator<(const NameNumIdx &rhs) const {
            if (_hkey < rhs._hkey) return true;
            if (_hkey > rhs._hkey) return false;
            return _tnum < rhs._tnum;
        }
        ~NameNumIdx() { }
        NameNumIdx(const char *k, int64_t n): _hkey(HKeyGen::get().genKey(k)), _tnum(n) { }
        NameNumIdx(int64_t h, int64_t n): _hkey(h), _tnum(n) { }
        NameNumIdx(const NameNumIdx &rhs): _hkey(rhs._hkey), _tnum(rhs._tnum) { }
        NameNumIdx &operator=(const NameNumIdx &rhs) {
            _hkey = rhs._hkey; _tnum = rhs._tnum; 
            return *this;
        }

        static int64_t GetHash(const char * name)
        {
            return HKeyGen::get().genKey(name);
        }
    };
    typedef boost::container::flat_map<NameNumIdx, int64_t> EuidMap;

    class UuidGen {
        Cosmos::Mutex _cMutex;
        boost::mt19937 _ran;
        boost::uuids::basic_random_generator<boost::mt19937> _gen;
        UuidGen(): _ran(Cosmos::CpuTickTime::readCpuClockCount()), _gen(&_ran) {}
        ~UuidGen() {}
    public:
        static UuidGen &get() {
            static UuidGen *self(new UuidGen());
            return *self;
        }

        boost::uuids::uuid getUuid() {
            Cosmos::Mutex::Lock lock(_cMutex);
            return _gen();
        }

        UuidGen(const UuidGen&) = delete;
        UuidGen &operator=(const UuidGen&) = delete;
    };
}

namespace LTXC { namespace RITdb {
    int64_t GetNameKeyHash(const char * name)
    {
        return NameNumIdx::GetHash(name);
    }
}}

struct RITWriterBase::Impl
{
    Cosmos::Mutex cMutex;
    EuidMap       euidMap;
};

RITWriterBase::RITWriterBase(): m_data(new Impl{}) {}

RITWriterBase::~RITWriterBase() {}

namespace
{
    RITWriterBase::EntityID GetEntityIDImpl(RITWriterBase & base, EuidMap & map, NameNumIdx const & key, bool replace = false)
    {
        RITWriterBase::EntityID id;

        EuidMap::iterator it = map.lower_bound(key);

        if (it == map.end() || map.key_comp()(key, it->first))
        {
            id.m_isNew = true;
            id.m_val = base.GetNewEntityID();
            map.insert(it, std::make_pair(key, id.m_val));
        }
        else
        {
            // If requested, replaces the old EID with a new one for this key
            if (replace)
            {
                it->second = base.GetNewEntityID();
                id.m_isNew = true;
            }
            id.m_val = it->second;
        }

        return id;
    }
}

RITWriterBase::EntityID RITWriterBase::GetEntityIDHash(int64_t hash, int64_t testNumber)
{
    EuidMap & map = m_data->euidMap;
    return GetEntityIDImpl(*this, map, NameNumIdx{hash, testNumber});
}

RITWriterBase::EntityID RITWriterBase::GetEntityID(const char * name, int64_t tnum, bool replace)
{
    EntityID id;
    if (name != nullptr) {
        EuidMap & map = m_data->euidMap;
        NameNumIdx key { name, tnum };
        id = GetEntityIDImpl(*this, map, key, replace);
    }
    return id;
}

struct dual32 {
        int32_t field1;
        int32_t field2;
        dual32(int32_t f1, int32_t f2) : field1(f1), field2(f2) { }
};

union two32to64 {
    dual32 two32s;
    int64_t one64;

    two32to64(int32_t f1, int32_t f2) : two32s(f1, f2) { }
    int64_t get64() const { return one64; }
};

RITWriterBase::EntityID RITWriterBase::GetEntityID(const char * name, int32_t tnum, int32_t index, bool replace)
{
    EntityID id;
    if (name != nullptr) {
        EuidMap & map = m_data->euidMap;
        NameNumIdx key { name, two32to64(tnum, index).get64() };
        id = GetEntityIDImpl(*this, map, key, replace);
    }
    return id;
}

void RITWriterBase::ClearEntityIDMemory()
{
    auto & data = *m_data;
    Cosmos::Mutex::Lock lock(data.cMutex);
    data.euidMap.clear();
}

std::string RITWriterBase::GetUuid()
{
    boost::uuids::uuid u(UuidGen::get().getUuid());
    return to_string(u);
}

// Converts a boost::variant back to the actual type stored in it
struct RITWriterBase::RITRowImpl : public boost::static_visitor<>
{
    typedef RITWriterBase::StringRef StringRef;

    RITRowImpl(
        RITRows::Impl::Row & row,
        RITWriterBase & writer
    )
        : row(row)
        , writer(writer)
        , name(getStringRef(row.name))
        , value2(getStringRef(row.value2))
    {
        entityId = getEntityId(row.entity);
        // index might be an entity
        indexId = row.index.GetIndex();
        // index may not be an index or entity if value is a vector
        if (indexId == -1 &&
            row.index.GetHash() != -1 &&
            row.index.GetTestNumber() != -1)
            indexId = getEntityId(row.index);
    }

    template<class T>
    void operator()(T val)
    {
        writer.WriteImpl(
            entityId,
            indexId,
            name,
            val,
            value2);
    }

    template<class T>
    void operator()(std::vector<T> const & vec)
    {
        int64_t arrIndexId = 1;
        for(auto && val : vec)
        {
            writer.WriteImpl(
                entityId,
                arrIndexId,
                name,
                val,
                value2);
            ++arrIndexId;
        }
    }
    
    void operator()(std::string const & val)
    {
        writer.WriteImpl(
            entityId,
            indexId,
            name,
            getStringRef(val),
            value2);
    }

    void operator()(RITRows::Entity const & val)
    {
        int64_t valueEID = getEntityId(val);
        writer.WriteImpl(
            entityId,
            indexId,
            name,
            valueEID,
            value2);
    }

    void operator()(std::vector<RITRows::Entity> const & vec)
    {
        int64_t arrIndexId = 1;
        for(auto && val : vec)
        {
            int64_t valueEID = getEntityId(val);
            writer.WriteImpl(
                entityId,
                arrIndexId,
                name,
                valueEID,
                value2);
            ++arrIndexId;
        }
    }

    void operator()()
    {
        if (row.value)
            boost::apply_visitor(*this, *row.value);
        else if (row.value2)
        {
            // value null, value2 not null
            writer.WriteValue2Impl(
                entityId,
                indexId,
                name,
                value2);
        }
    }

    StringRef getStringRef(std::string const & str)
    {
        return StringRef{str};
    }

    StringRef getStringRef(boost::optional<std::string> const & str)
    {
        StringRef ret;
        if (str)
            ret = StringRef{*str};
        return ret;
    }

    int64_t getEntityId(RITRows::Entity const & ent)
    {
        return writer.GetEntityIDHash(ent.GetHash(), ent.GetTestNumber());
    }

    RITRows::Impl::Row & row;
    RITWriterBase & writer;
    int64_t entityId;
    int64_t indexId;
    StringRef name;
    StringRef value2;
};

void RITWriterBase::Write(RITRows const & rows)
{
    std::lock_guard<decltype(rows.m_data->mtx)> lock(rows.m_data->mtx);
    
    auto & impl = *rows.m_data;

    for(auto && row : impl.rows)
    {
        RITRowImpl{row, *this}();
    }
}

std::string RITWriterBase::GetUTCTime(time_t time)
{
    std::string ret;
    struct tm storage;
    struct tm *lt = NULL;
    lt = ::gmtime_r(&time, &storage);
    char buff[1024] {};
    size_t len = strftime(buff, 1024, "%FT%T", lt);
    if (len)
        ret = buff;
    return ret;
}

std::string RITWriterBase::GetLocalTime(time_t time)
{
    std::string ret;
    struct tm storage;
    struct tm *lt = NULL;
    lt = ::localtime_r(&time, &storage);
    char buff[1024] {};
    size_t len = strftime(buff, 1024, "%FT%T", lt);
    if (len)
        ret = buff;
    return ret;
}

void RITWriterBase::WriteLocalTime(int64_t entityId, int64_t indexId, const char * name, time_t time, const char * value2)
{
    struct tm storage;
    struct tm *lt = NULL;
    lt = localtime_r(&time, &storage);
    char buff[1024] {};
    size_t len = strftime(buff, 1024, "%FT%T", lt);
    if (len)
        WriteImpl(entityId, indexId, StringRef{name}, StringRef{buff, len}, StringRef{value2});
}

void RITWriterBase::WriteUTCTime(int64_t entityId, int64_t indexId, const char * name, time_t time, const char * value2)
{
    struct tm storage;
    struct tm *lt = NULL;
    lt = gmtime_r(&time, &storage);
    char buff[1024] {};
    size_t len = strftime(buff, 1024, "%FT%T", lt);
    if (len)
        WriteImpl(entityId, indexId, StringRef{name}, StringRef{buff, len}, StringRef{value2});
}

void RITWriterBase::WriteSV(int64_t entityId, int64_t indexId, const char * name, const UTL::IntS& value, const UTL::StringS& value2)
{
    if (value.Valid())
        WriteImpl(entityId, indexId, StringRef{name}, static_cast<int>(value), StringRef{value2});
    else if (value2.Valid())
        WriteValue2Impl(entityId, indexId, StringRef{name}, StringRef{value2});
}

void RITWriterBase::WriteSV(int64_t entityId, int64_t indexId, const char * name, const UTL::UnsignedS& value, const UTL::StringS& value2)
{
    if (value.Valid())
        WriteImpl(entityId, indexId, StringRef{name}, static_cast<unsigned>(value), StringRef{value2});
    else if (value2.Valid())
        WriteValue2Impl(entityId, indexId, StringRef{name}, StringRef{value2});
}

void RITWriterBase::WriteSV(int64_t entityId, int64_t indexId, const char * name, const UTL::FloatS& value, const UTL::StringS& value2)
{
    if (value.Valid())
        WriteImpl(entityId, indexId, StringRef{name}, static_cast<double>(value), StringRef{value2});
    else if (value2.Valid())
        WriteValue2Impl(entityId, indexId, StringRef{name}, StringRef{value2});
}

void RITWriterBase::WriteSV(int64_t entityId, int64_t indexId, const char * name, const UTL::StringS& value, const UTL::StringS& value2)
{
    if (value.Valid() && value.Length())
        WriteImpl(entityId, indexId, StringRef{name}, StringRef{value}, StringRef{value2});
    else if (value2.Valid() && value2.Length())
        WriteValue2Impl(entityId, indexId, StringRef{name}, StringRef{value2});
}

void RITWriterBase::WriteSV(int64_t entityId, const char * name, const UTL::IntS1D& value, const UTL::StringS& value2)
{
    const int * begin = nullptr, * end = nullptr;
    if (value.Valid())
    {
        value.GetPointers(begin, end);
        if (begin && end && begin != end)
        {
            WriteImpl(entityId, StringRef{name}, std::make_pair(begin, end), StringRef{value2});
            return;
        }
    }
    if (value2.Valid())
        WriteValue2Impl(entityId, 0, StringRef{name}, StringRef{value2});

}

void RITWriterBase::WriteSV(int64_t entityId, const char * name, const UTL::UnsignedS1D& value, const UTL::StringS& value2)
{
    const unsigned * begin = nullptr, * end = nullptr;
    if (value.Valid())
    {
        value.GetPointers(begin, end);
        if (begin && end && begin != end)
        {
            WriteImpl(entityId, StringRef{name}, std::make_pair(begin, end), StringRef{value2});
            return;
        }
    }
    if (value2.Valid())
        WriteValue2Impl(entityId, 0, StringRef{name}, StringRef{value2});
}

void RITWriterBase::WriteSV(int64_t entityId, const char * name, const UTL::FloatS1D& value, const UTL::StringS& value2)
{
    const double * begin = nullptr, * end = nullptr;
    if (value.Valid())
    {
        value.GetPointers(begin, end);
        if (begin && end && begin != end)
        {
            WriteImpl(entityId, StringRef{name}, std::make_pair(begin, end), StringRef{value2});
            return;
        }
    }
    if (value2.Valid())
        WriteValue2Impl(entityId, 0, StringRef{name}, StringRef{value2});
}


// Implementation details:
void RITWriterBase::WriteValue2(int64_t entityId, int64_t indexId, const char * name, const char * value2)
{
    WriteValue2Impl(entityId, indexId, StringRef{name}, StringRef{value2});
}

void RITWriterBase::WriteUUID(int64_t entityId, int64_t indexId, const char * name, const char * value2)
{
    WriteImpl(entityId, indexId, StringRef{name}, StringRef{GetUuid()}, StringRef{value2});
}

void RITWriterBase::Write(int64_t entityId, int64_t indexId, const char * name, int value, const char * value2)
{
    WriteImpl(entityId, indexId, StringRef{name}, value, StringRef{value2});
}

void RITWriterBase::Write(int64_t entityId, int64_t indexId, const char * name, unsigned value, const char * value2)
{
    WriteImpl(entityId, indexId, StringRef{name}, value, StringRef{value2});
}

void RITWriterBase::Write(int64_t entityId, int64_t indexId, const char * name, int64_t value, const char * value2)
{
    WriteImpl(entityId, indexId, StringRef{name}, value, StringRef{value2});
}

void RITWriterBase::Write(int64_t entityId, int64_t indexId, const char * name, float value, const char * value2)
{
    WriteImpl(entityId, indexId, StringRef{name}, value, StringRef{value2});
}

void RITWriterBase::Write(int64_t entityId, int64_t indexId, const char * name, double value, const char * value2)
{
    WriteImpl(entityId, indexId, StringRef{name}, value, StringRef{value2});
}

void RITWriterBase::Write(int64_t entityId, int64_t indexId, const char * name, const char * value, const char * value2)
{
    StringRef valueSref {value};
    StringRef value2Sref {value2};
    if (valueSref.len)
        WriteImpl(entityId, indexId, StringRef{name}, valueSref, value2Sref);
    else if (value2Sref.len)
        WriteValue2Impl(entityId, indexId, StringRef{name}, value2Sref);
}

void RITWriterBase::Write(int64_t entityId, int64_t indexId, const char * name, const std::string & value, const char * value2)
{
    StringRef valueSref {value};
    StringRef value2Sref {value2};
    if (valueSref.len)
        WriteImpl(entityId, indexId, StringRef{name}, valueSref, value2Sref);
    else if (value2Sref.len)
        WriteValue2Impl(entityId, indexId, StringRef{name}, value2Sref);
}

void RITWriterBase::Write(int64_t entityId, const char * name, std::pair<int const *,int const *> const & value, const char * value2)
{
    WriteImpl(entityId, StringRef{name}, value, StringRef{value2});
}

void RITWriterBase::Write(int64_t entityId, const char * name, std::pair<unsigned const *,unsigned const *> const & value, const char * value2)
{
    WriteImpl(entityId, StringRef{name}, value, StringRef{value2});
}

void RITWriterBase::Write(int64_t entityId, const char * name, std::pair<int64_t const *,int64_t const *> const & value, const char * value2)
{
    WriteImpl(entityId, StringRef{name}, value, StringRef{value2});
}

void RITWriterBase::Write(int64_t entityId, const char * name, std::pair<float const *,float const *> const & value, const char * value2)
{
    WriteImpl(entityId, StringRef{name}, value, StringRef{value2});
}

void RITWriterBase::Write(int64_t entityId, const char * name, std::pair<double const *,double const *> const & value, const char * value2)
{
    WriteImpl(entityId, StringRef{name}, value, StringRef{value2});
}
