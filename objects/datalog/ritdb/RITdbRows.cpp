#include "RITdbInterface.h"
#include "RITdbRows.h"
#include "StringRef.h"

using namespace UTL;

namespace LTXC { namespace RITdb {

    int64_t GetNameKeyHash(const char * name);
}}


RITRows::Entity::Entity(const char * name, int64_t testNumber)
    : m_hash(LTXC::RITdb::GetNameKeyHash(name))
    , m_testNumber(testNumber)
{
}

RITRows::Entity::Entity(const StringS & name, int64_t testNumber)
    : m_hash(LTXC::RITdb::GetNameKeyHash(name))
    , m_testNumber(testNumber)
{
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

RITRows::Entity::Entity(const char * name, int32_t testNumber, int32_t index)
    : m_hash(LTXC::RITdb::GetNameKeyHash(name))
    , m_testNumber(two32to64(testNumber, index).get64())
{
}

RITRows::Entity::Entity(const StringS & name, int32_t testNumber, int32_t index)
    : m_hash(LTXC::RITdb::GetNameKeyHash(name))
    , m_testNumber(two32to64(testNumber, index).get64())
{
}

RITRows::EntityOrIndex::EntityOrIndex(const EntityOrIndex & ot)
    : Entity{ot}, m_index{ot.m_index}
{
}

RITRows::EntityOrIndex::EntityOrIndex(const Entity & ot)
    : Entity{ot}, m_index{-1}
{
}

RITRows::RITRows() : m_data(std::make_shared<Impl>())
{
}

RITRows::RITRows(RITRows const & ot)
{
    std::lock_guard<decltype(ot.m_mtx)> lock(ot.m_mtx);
    m_data = ot.m_data;
}

RITRows::~RITRows() {}


// Internal API implementation

namespace
{
    template<class T>
    boost::string_view strview(T const & val)
    {
        return boost::string_view(val.str, val.len);
    }

    template<class T>
    boost::optional<boost::string_view> o_strview(T const & val)
    {
        if (val.str)
            return boost::string_view(val.str, val.len);
        return boost::optional<boost::string_view>{};
    }
}

void RITRows::Impl::WriteValue2Impl(const Entity & entity, const EntityOrIndex & index, RITWriterBase::StringRef const & name, RITWriterBase::StringRef const & value2)
{
    if (!name.str || !value2.str)
        return;
    writeValue2(entity, index, strview(name), strview(value2));
}

void RITRows::Impl::WriteImpl(const Entity & entity, const EntityOrIndex & index, RITWriterBase::StringRef const & name, int value, RITWriterBase::StringRef const & value2)
{
    if (!name.str)
        return;
    write(entity, index, strview(name), value, o_strview(value2));
}

void RITRows::Impl::WriteImpl(const Entity & entity, const EntityOrIndex & index, RITWriterBase::StringRef const & name, unsigned value, RITWriterBase::StringRef const & value2)
{
    if (!name.str)
        return;
    write(entity, index, strview(name), value, o_strview(value2));
}

void RITRows::Impl::WriteImpl(const Entity & entity, const EntityOrIndex & index, RITWriterBase::StringRef const & name, int64_t value, RITWriterBase::StringRef const & value2)
{
    if (!name.str)
        return;
    write(entity, index, strview(name), value, o_strview(value2));
}

void RITRows::Impl::WriteImpl(const Entity & entity, const EntityOrIndex & index, RITWriterBase::StringRef const & name, float value, RITWriterBase::StringRef const & value2)
{
    if (!name.str)
        return;
    write(entity, index, strview(name), value, o_strview(value2));
}

void RITRows::Impl::WriteImpl(const Entity & entity, const EntityOrIndex & index, RITWriterBase::StringRef const & name, double value, RITWriterBase::StringRef const & value2)
{
    if (!name.str)
        return;
    write(entity, index, strview(name), value, o_strview(value2));
}

void RITRows::Impl::WriteImpl(const Entity & entity, const EntityOrIndex & index, RITWriterBase::StringRef const & name, Entity const & value, RITWriterBase::StringRef const & value2)
{
    if (!name.str)
        return;
    write(entity, index, strview(name), value, o_strview(value2));
}

void RITRows::Impl::WriteImpl(const Entity & entity, const EntityOrIndex & index, RITWriterBase::StringRef const & name, StringRef const & value, RITWriterBase::StringRef const & value2)
{
    if (!name.str)
        return;
    write(entity, index, strview(name), strview(value), o_strview(value2));
}

void RITRows::Impl::WriteImpl(const Entity & entity, StringRef const & name, std::pair<int const *,int const *> const & value, StringRef const & value2)
{
    if (!name.str || !value.first || !value.second)
        return;
    write(entity, strview(name), value, o_strview(value2));
}

void RITRows::Impl::WriteImpl(const Entity & entity, StringRef const & name, std::pair<unsigned const *,unsigned const *> const & value, StringRef const & value2)
{
    if (!name.str || !value.first || !value.second)
        return;
    write(entity, strview(name), value, o_strview(value2));
}

void RITRows::Impl::WriteImpl(const Entity & entity, StringRef const & name, std::pair<int64_t const *,int64_t const *> const & value, StringRef const & value2)
{
    if (!name.str || !value.first || !value.second)
        return;
    write(entity, strview(name), value, o_strview(value2));
}

void RITRows::Impl::WriteImpl(const Entity & entity, StringRef const & name, std::pair<float const *,float const *> const & value, StringRef const & value2)
{
    if (!name.str || !value.first || !value.second)
        return;
    write(entity, strview(name), value, o_strview(value2));
}

void RITRows::Impl::WriteImpl(const Entity & entity, StringRef const & name, std::pair<double const *,double const *> const & value, StringRef const & value2)
{
    if (!name.str || !value.first || !value.second)
        return;
    write(entity, strview(name), value, o_strview(value2));
}

void RITRows::Impl::WriteImpl(const Entity & entity, StringRef const & name, std::pair<Entity const *,Entity const *> const & value, StringRef const & value2)
{
    if (!name.str || !value.first || !value.second)
        return;
    write(entity, strview(name), value, o_strview(value2));
}

// Precondition: m_data->mtx must be held
// This is so nothing can modify the data in case we need to make a copy
// Then we lock the external object so it won't be modified, for example,
// during a copy constructor, etc.
void RITRows::Impl::CopyOnWrite(RITRows & rows)
{
    std::lock_guard<decltype(rows.m_mtx)> lock(rows.m_mtx);

    if (rows.m_data.use_count() == 1)
        return;
    rows.m_data = std::make_shared<Impl>(*rows.m_data);
}

// Public API implementation

void RITRows::WriteValue2(const Entity & entity, const EntityOrIndex & index, const char * name, const char * value2)
{
    std::lock_guard<decltype(m_data->mtx)> lock(m_data->mtx);
    Impl::CopyOnWrite(*this);

    m_data->WriteValue2Impl(entity, index, StringRef{name}, StringRef{value2});
}

void RITRows::WriteUUID(const Entity & entity, const EntityOrIndex & index, const char * name, const char * value2)
{
    std::lock_guard<decltype(m_data->mtx)> lock(m_data->mtx);
    Impl::CopyOnWrite(*this);

    m_data->WriteImpl(entity, index, StringRef{name}, StringRef{RITWriterBase::GetUuid()}, StringRef{value2});
}

void RITRows::WriteLocalTime(const Entity & entity, const EntityOrIndex & index, const char * name, time_t time, const char * value2)
{
    std::lock_guard<decltype(m_data->mtx)> lock(m_data->mtx);
    Impl::CopyOnWrite(*this);

    struct tm storage;
    struct tm *lt = NULL;
    lt = localtime_r(&time, &storage);
    char buff[1024] {};
    size_t len = strftime(buff, 1024, "%FT%T", lt);
    if (len)
        m_data->WriteImpl(entity, index, StringRef{name}, StringRef{buff, len}, StringRef{value2});
}

void RITRows::WriteUTCTime(const Entity & entity, const EntityOrIndex & index, const char * name, time_t time, const char * value2)
{
    std::lock_guard<decltype(m_data->mtx)> lock(m_data->mtx);
    Impl::CopyOnWrite(*this);

    struct tm storage;
    struct tm *lt = NULL;
    lt = gmtime_r(&time, &storage);
    char buff[1024] {};
    size_t len = strftime(buff, 1024, "%FT%T", lt);
    if (len)
        m_data->WriteImpl(entity, index, StringRef{name}, StringRef{buff, len}, StringRef{value2});
}

void RITRows::Write(const Entity & entity, const EntityOrIndex & index, const char * name, int value, const char * value2)
{
    std::lock_guard<decltype(m_data->mtx)> lock(m_data->mtx);
    Impl::CopyOnWrite(*this);

    m_data->WriteImpl(entity, index, StringRef{name}, value, StringRef{value2});
}

void RITRows::Write(const Entity & entity, const EntityOrIndex & index, const char * name, unsigned value, const char * value2)
{
    std::lock_guard<decltype(m_data->mtx)> lock(m_data->mtx);
    Impl::CopyOnWrite(*this);

    m_data->WriteImpl(entity, index, StringRef{name}, value, StringRef{value2});
}

void RITRows::Write(const Entity & entity, const EntityOrIndex & index, const char * name, int64_t value, const char * value2)
{
    std::lock_guard<decltype(m_data->mtx)> lock(m_data->mtx);
    Impl::CopyOnWrite(*this);

    m_data->WriteImpl(entity, index, StringRef{name}, value, StringRef{value2});
}

void RITRows::Write(const Entity & entity, const EntityOrIndex & index, const char * name, float value, const char * value2)
{
    std::lock_guard<decltype(m_data->mtx)> lock(m_data->mtx);
    Impl::CopyOnWrite(*this);

    m_data->WriteImpl(entity, index, StringRef{name}, value, StringRef{value2});
}

void RITRows::Write(const Entity & entity, const EntityOrIndex & index, const char * name, double value, const char * value2)
{
    std::lock_guard<decltype(m_data->mtx)> lock(m_data->mtx);
    Impl::CopyOnWrite(*this);

    m_data->WriteImpl(entity, index, StringRef{name}, value, StringRef{value2});
}

void RITRows::Write(const Entity & entity, const EntityOrIndex & index, const char * name, const char * value, const char * value2)
{
    std::lock_guard<decltype(m_data->mtx)> lock(m_data->mtx);
    Impl::CopyOnWrite(*this);

    StringRef valueSref {value};
    StringRef value2Sref {value2};
    if (valueSref.len)
        m_data->WriteImpl(entity, index, StringRef{name}, valueSref, value2Sref);
    else if (value2Sref.len)
        m_data->WriteValue2Impl(entity, index, StringRef{name}, value2Sref);
}

void RITRows::Write(const Entity & entity, const EntityOrIndex & index, const char * name, const std::string & value, const char * value2)
{
    std::lock_guard<decltype(m_data->mtx)> lock(m_data->mtx);
    Impl::CopyOnWrite(*this);

    StringRef valueSref {value};
    StringRef value2Sref {value2};
    if (valueSref.len)
        m_data->WriteImpl(entity, index, StringRef{name}, valueSref, value2Sref);
    else if (value2Sref.len)
        m_data->WriteValue2Impl(entity, index, StringRef{name}, value2Sref);
}

void RITRows::Write(const Entity & entity, const EntityOrIndex & index, const char * name, const Entity & value, const char * value2)
{
    std::lock_guard<decltype(m_data->mtx)> lock(m_data->mtx);
    Impl::CopyOnWrite(*this);

    m_data->WriteImpl(entity, index, StringRef{name}, value, StringRef{value2});
}

void RITRows::Write(const Entity & entity, const char * name, std::pair<int const *,int const *> const & value, const char * value2)
{
    std::lock_guard<decltype(m_data->mtx)> lock(m_data->mtx);
    Impl::CopyOnWrite(*this);

    m_data->WriteImpl(entity, StringRef{name}, value, StringRef{value2});
}

void RITRows::Write(const Entity & entity, const char * name, std::pair<unsigned const *,unsigned const *> const & value, const char * value2)
{
    std::lock_guard<decltype(m_data->mtx)> lock(m_data->mtx);
    Impl::CopyOnWrite(*this);

    m_data->WriteImpl(entity, StringRef{name}, value, StringRef{value2});
}

void RITRows::Write(const Entity & entity, const char * name, std::pair<int64_t const *,int64_t const *> const & value, const char * value2)
{
    std::lock_guard<decltype(m_data->mtx)> lock(m_data->mtx);
    Impl::CopyOnWrite(*this);

    m_data->WriteImpl(entity, StringRef{name}, value, StringRef{value2});
}

void RITRows::Write(const Entity & entity, const char * name, std::pair<float const *,float const *> const & value, const char * value2)
{
    std::lock_guard<decltype(m_data->mtx)> lock(m_data->mtx);
    Impl::CopyOnWrite(*this);

    m_data->WriteImpl(entity, StringRef{name}, value, StringRef{value2});
}

void RITRows::Write(const Entity & entity, const char * name, std::pair<double const *,double const *> const & value, const char * value2)
{
    std::lock_guard<decltype(m_data->mtx)> lock(m_data->mtx);
    Impl::CopyOnWrite(*this);

    m_data->WriteImpl(entity, StringRef{name}, value, StringRef{value2});
}

void RITRows::Write(const Entity & entity, const char * name, std::pair<Entity const *, Entity const *> const & value, const char * value2)
{
    std::lock_guard<decltype(m_data->mtx)> lock(m_data->mtx);
    Impl::CopyOnWrite(*this);

    m_data->WriteImpl(entity, StringRef{name}, value, StringRef{value2});
}

void RITRows::WriteSV(const Entity & entity, const EntityOrIndex & index, const char * name, const UTL::IntS& value, const UTL::StringS& value2)
{
    std::lock_guard<decltype(m_data->mtx)> lock(m_data->mtx);
    Impl::CopyOnWrite(*this);

    if (value.Valid())
        m_data->WriteImpl(entity, index, StringRef{name}, static_cast<int>(value), StringRef{value2});
    else if (value2.Valid())
        m_data->WriteValue2Impl(entity, index, StringRef{name}, StringRef{value2});
}

void RITRows::WriteSV(const Entity & entity, const EntityOrIndex & index, const char * name, const UTL::UnsignedS& value, const UTL::StringS& value2)
{
    std::lock_guard<decltype(m_data->mtx)> lock(m_data->mtx);
    Impl::CopyOnWrite(*this);

    if (value.Valid())
        m_data->WriteImpl(entity, index, StringRef{name}, static_cast<unsigned>(value), StringRef{value2});
    else if (value2.Valid())
        m_data->WriteValue2Impl(entity, index, StringRef{name}, StringRef{value2});
}

void RITRows::WriteSV(const Entity & entity, const EntityOrIndex & index, const char * name, const UTL::FloatS& value, const UTL::StringS& value2)
{
    std::lock_guard<decltype(m_data->mtx)> lock(m_data->mtx);
    Impl::CopyOnWrite(*this);

    if (value.Valid())
        m_data->WriteImpl(entity, index, StringRef{name}, static_cast<double>(value), StringRef{value2});
    else if (value2.Valid())
        m_data->WriteValue2Impl(entity, index, StringRef{name}, StringRef{value2});
}

void RITRows::WriteSV(const Entity & entity, const EntityOrIndex & index, const char * name, const UTL::StringS& value, const UTL::StringS& value2)
{
    std::lock_guard<decltype(m_data->mtx)> lock(m_data->mtx);
    Impl::CopyOnWrite(*this);

    if (value.Valid() && value.Length())
        m_data->WriteImpl(entity, index, StringRef{name}, StringRef{value}, StringRef{value2});
    else if (value2.Valid() && value2.Length())
        m_data->WriteValue2Impl(entity, index, StringRef{name}, StringRef{value2});
}

void RITRows::WriteSV(const Entity & entity, const char * name, const UTL::IntS1D& value, const UTL::StringS& value2)
{
    std::lock_guard<decltype(m_data->mtx)> lock(m_data->mtx);
    Impl::CopyOnWrite(*this);

    const int * begin = nullptr, * end = nullptr;
    if (value.Valid())
    {
        value.GetPointers(begin, end);
        if (begin && end && begin != end)
        {
            m_data->WriteImpl(entity, StringRef{name}, std::make_pair(begin, end), StringRef{value2});
            return;
        }
    }
    if (value2.Valid())
        m_data->WriteValue2Impl(entity, 0, StringRef{name}, StringRef{value2});
}

void RITRows::WriteSV(const Entity & entity, const char * name, const UTL::UnsignedS1D& value, const UTL::StringS& value2)
{
    std::lock_guard<decltype(m_data->mtx)> lock(m_data->mtx);
    Impl::CopyOnWrite(*this);

    const unsigned * begin = nullptr, * end = nullptr;
    if (value.Valid())
    {
        value.GetPointers(begin, end);
        if (begin && end && begin != end)
        {
            m_data->WriteImpl(entity, StringRef{name}, std::make_pair(begin, end), StringRef{value2});
            return;
        }
    }
    if (value2.Valid())
        m_data->WriteValue2Impl(entity, 0, StringRef{name}, StringRef{value2});
}

void RITRows::WriteSV(const Entity & entity, const char * name, const UTL::FloatS1D& value, const UTL::StringS& value2)
{
    std::lock_guard<decltype(m_data->mtx)> lock(m_data->mtx);
    Impl::CopyOnWrite(*this);

    const double * begin = nullptr, * end = nullptr;
    if (value.Valid())
    {
        value.GetPointers(begin, end);
        if (begin && end && begin != end)
        {
            m_data->WriteImpl(entity, StringRef{name}, std::make_pair(begin, end), StringRef{value2});
            return;
        }
    }
    if (value2.Valid())
        m_data->WriteValue2Impl(entity, 0, StringRef{name}, StringRef{value2});
}
