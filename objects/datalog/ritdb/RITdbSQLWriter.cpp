#include "RITdbWriters.h"
#include "RITdb.h"
#include "StringRef.h"
#include "ExternalVarSupport.h"

#include "stgcore/licensing/client/Licensing.h"
#include "stgcore/licensing/server/InstanceContext.h"


#include <atomic>
#include <mutex>

using namespace UTL;
using namespace LTXC;
using namespace stgcore::Licensing;

namespace {
    struct LC
    {
        LC()
        {
            InstanceContext ctx { InstanceContext::Mode::PerSession };
            m_id = CheckoutSWLicInternal(details::obfuscate("RITDatabase").str(), 1);
            if (!m_id)
                throw std::runtime_error("Could not check out RITDatabase license");
        }
        ~LC()
        {
            ReleaseCheckout(m_id, true);
        }
        checkout_id_type m_id;

        static std::shared_ptr<LC> instance()
        {
            static std::mutex mtx;
            static std::weak_ptr<LC> ptr;

            std::shared_ptr<LC> ret;
            std::lock_guard<std::mutex> lock(mtx);
            ret = ptr.lock();
            if (!ret)
                ptr = ret = std::make_shared<LC>();
            return ret;
        }
    };
}

struct RITDatabaseWriter::Impl
{
    Impl(const char * filename, bool dropIfExists)
        : m_writer{filename, dropIfExists}
        , m_license(LC::instance())
    {
        m_entityId = m_writer.getLastEntityId();
    }
    RITdb::Writer m_writer;
    std::atomic<int64_t> m_entityId {0};
    std::shared_ptr<LC> m_license;
};

RITDatabaseWriter::RITDatabaseWriter()
    : m_data(nullptr)
{

}

RITDatabaseWriter::RITDatabaseWriter(const UTL::StringS & filename, bool dropIfExists)
    : m_data(nullptr)
{
    Open(filename, dropIfExists);
}

RITDatabaseWriter::~RITDatabaseWriter()
{
}

void RITDatabaseWriter::Open(const UTL::StringS & filename, bool dropIfExists)
{
    Close();
    m_data.reset(new Impl{filename.operator const char *(), dropIfExists});
}

void RITDatabaseWriter::Close()
{
    m_data.reset();
}

void RITDatabaseWriter::FlushDatabase()
{
    if (m_data)
        m_data->m_writer.commit();
}

bool RITDatabaseWriter::Valid() const
{
    return m_data != nullptr;
}

int64_t RITDatabaseWriter::GetNewEntityID()
{
    if (m_data)
        return m_data->m_entityId++;

    return -1;
}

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
        if (val.len)
            return boost::string_view(val.str, val.len);
        return boost::optional<boost::string_view>{};
    }
}

void RITDatabaseWriter::WriteValue2Impl(int64_t entityId, int64_t indexId, RITWriterBase::StringRef const & name, RITWriterBase::StringRef const & value2)
{
    if (!m_data || !name.str || !value2.str)
        return;
    m_data->m_writer.writeValue2(entityId, indexId, strview(name), strview(value2));
}

void RITDatabaseWriter::WriteImpl(int64_t entityId, int64_t indexId, RITWriterBase::StringRef const & name, int value, RITWriterBase::StringRef const & value2)
{
    if (!m_data || !name.str)
        return;
    m_data->m_writer.write(entityId, indexId, strview(name), value, o_strview(value2));
}

void RITDatabaseWriter::WriteImpl(int64_t entityId, int64_t indexId, RITWriterBase::StringRef const & name, unsigned value, RITWriterBase::StringRef const & value2)
{
    if (!m_data || !name.str)
        return;
    m_data->m_writer.write(entityId, indexId, strview(name), value, o_strview(value2));
}

void RITDatabaseWriter::WriteImpl(int64_t entityId, int64_t indexId, RITWriterBase::StringRef const & name, int64_t value, RITWriterBase::StringRef const & value2)
{
    if (!m_data || !name.str)
        return;
    m_data->m_writer.write(entityId, indexId, strview(name), value, o_strview(value2));
}

void RITDatabaseWriter::WriteImpl(int64_t entityId, int64_t indexId, RITWriterBase::StringRef const & name, float value, RITWriterBase::StringRef const & value2)
{
    if (!m_data || !name.str)
        return;
    m_data->m_writer.write(entityId, indexId, strview(name), value, o_strview(value2));
}

void RITDatabaseWriter::WriteImpl(int64_t entityId, int64_t indexId, RITWriterBase::StringRef const & name, double value, RITWriterBase::StringRef const & value2)
{
    if (!m_data || !name.str)
        return;
    m_data->m_writer.write(entityId, indexId, strview(name), value, o_strview(value2));
}

void RITDatabaseWriter::WriteImpl(int64_t entityId, int64_t indexId, RITWriterBase::StringRef const & name, StringRef const & value, RITWriterBase::StringRef const & value2)
{
    if (!m_data || !name.str)
        return;
    m_data->m_writer.write(entityId, indexId, strview(name), strview(value), o_strview(value2));
}

void RITDatabaseWriter::WriteImpl(int64_t entityId, StringRef const & name, std::pair<int const *,int const *> const & value, StringRef const & value2)
{
    if (!m_data || !name.str || !value.first || !value.second)
        return;

    auto sv_name = strview(name);
    auto o_sv_value2 = o_strview(value2);

    auto * start = value.first;
    for(int64_t indexId = 1; start != value.second; ++start, ++indexId)
        m_data->m_writer.write(entityId, indexId, sv_name, *start, o_sv_value2);
}

void RITDatabaseWriter::WriteImpl(int64_t entityId, StringRef const & name, std::pair<unsigned const *,unsigned const *> const & value, StringRef const & value2)
{
    if (!m_data || !name.str || !value.first || !value.second)
        return;

    auto sv_name = strview(name);
    auto o_sv_value2 = o_strview(value2);

    auto * start = value.first;
    for(int64_t indexId = 1; start != value.second; ++start, ++indexId)
        m_data->m_writer.write(entityId, indexId, sv_name, *start, o_sv_value2);
}

void RITDatabaseWriter::WriteImpl(int64_t entityId, StringRef const & name, std::pair<int64_t const *,int64_t const *> const & value, StringRef const & value2)
{
    if (!m_data || !name.str || !value.first || !value.second)
        return;

    auto sv_name = strview(name);
    auto o_sv_value2 = o_strview(value2);

    auto * start = value.first;
    for(int64_t indexId = 1; start != value.second; ++start, ++indexId)
        m_data->m_writer.write(entityId, indexId, sv_name, *start, o_sv_value2);
}

void RITDatabaseWriter::WriteImpl(int64_t entityId, StringRef const & name, std::pair<float const *,float const *> const & value, StringRef const & value2)
{
    if (!m_data || !name.str || !value.first || !value.second)
        return;

    auto sv_name = strview(name);
    auto o_sv_value2 = o_strview(value2);

    auto * start = value.first;
    for(int64_t indexId = 1; start != value.second; ++start, ++indexId)
        m_data->m_writer.write(entityId, indexId, sv_name, *start, o_sv_value2);
}

void RITDatabaseWriter::WriteImpl(int64_t entityId, StringRef const & name, std::pair<double const *,double const *> const & value, StringRef const & value2)
{
    if (!m_data || !name.str || !value.first || !value.second)
        return;

    auto sv_name = strview(name);
    auto o_sv_value2 = o_strview(value2);

    auto * start = value.first;
    for(int64_t indexId = 1; start != value.second; ++start, ++indexId)
        m_data->m_writer.write(entityId, indexId, sv_name, *start, o_sv_value2);
}

