#include "RITdb.h"
#include "RITdbWriters.h"
#include "StringRef.h"
#include "ExternalVarSupport.h"

#include <atomic>
#include <sstream>

#include "mqtt/client.h"
#include "CborEncode.h"

#include "stgcore/licensing/client/Licensing.h"
#include "stgcore/licensing/server/InstanceContext.h"

#include <boost/optional.hpp>
#include <boost/uuid/uuid.hpp>
#include <boost/uuid/uuid_generators.hpp>
#include <boost/uuid/uuid_io.hpp>
#include <boost/lexical_cast.hpp>

using namespace UTL;
using namespace LTXC;
using namespace stgcore::Licensing;

namespace {
    struct LC
    {
        LC()
        {
            InstanceContext ctx { InstanceContext::Mode::PerSession };
            m_id = CheckoutSWLicInternal(details::obfuscate("RITStream").str(), 1);
            if (!m_id)
                throw std::runtime_error("Could not check out RITStream license");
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

struct RITStreamWriter::Impl
{
    Impl(std::string const & URI, std::string const & clientId)
        : m_client(URI, clientId)
        , m_license(LC::instance())
    {
        try
        {
            m_client.connect();
        }
        catch(...)
        {
            // Ignore first connect error
            // Instead, we'll report on first write after any disconnect
        }
        start();
    }

    void start()
    {
        m_cborTop.clear();
        m_cborTop.startMap();
        m_cborTop.write("rows");
        m_cborTop.startArray();
    }

    void finish()
    {
        m_cborTop.endArray();
        m_cborTop.endMap();
        m_cborChunks.emplace_back(std::move(m_cborTop));
        // Set the data back up for the next chunk
        start();
        m_hasRows = false;
    }

    void pushRow(CborEncode const & row)
    {
        // MQTT max size is 268,435,456. We'll be 'safe' and limit it to 268,435,000.
        // +2 for end of array + end of map
        if ((m_cborTop.size() + row.size() + 2) > 268435000)
            finish();
        m_hasRows = true;
        m_cborTop.write(row);
    }

    void flush(std::string const & topic)
    {
        // If there is data currently being written, finish it
        if (m_hasRows)
            finish();

        // Then write all the chunks out to the stream
        for(auto && chunk : m_cborChunks)
            m_client.publish(topic, chunk.data(), chunk.size());
        m_cborChunks.clear();
    }

    bool connect()
    {
        if (m_client.is_connected())
            return true;
        try
        {
            m_client.reconnect();
            m_connectionErrorReported = false;
            return m_client.is_connected();
        }
        catch(std::exception & ex)
        {
            if (!m_connectionErrorReported)
            {
                m_connectionErrorReported = true;
                std::stringstream strm;
                strm << "Failed to connect to MQTT broker. Please verify the broker is running on: " << m_client.get_server_uri();
                throw std::runtime_error(strm.str());
            }
        }
        return false;
    }

    // Vars needed for MQTT
    mqtt::client m_client;
    RITdb::SequenceNumberGenerator m_sequenceNumberGenerator;

    CborEncode m_cborTop;
    // Max MQTT size is 268,435,456, so we need to split the data into chunks
    std::vector<CborEncode> m_cborChunks;

    std::atomic<int64_t> m_entityId {1};
    std::shared_ptr<LC> m_license;
    bool m_connectionErrorReported = false;
    bool m_hasRows = false;
};

RITStreamWriter::RITStreamWriter()
    : m_data(nullptr)
{

}

RITStreamWriter::RITStreamWriter(const UTL::StringS & URI, const UTL::StringS & clientId)
    : m_data(nullptr)
{
    Subscribe(URI, clientId);
}

RITStreamWriter::~RITStreamWriter()
{
}

void RITStreamWriter::Subscribe(const UTL::StringS & URI, const UTL::StringS & clientId)
{
    Unsubscribe();
    // If no client id was specified, we use a UUID as the client id
    std::string tmpClientId;
    if (clientId.Valid())
        tmpClientId = UTL_SV_Helpers::GetStdString(clientId);
    else
    {
        boost::uuids::uuid uuid = boost::uuids::random_generator()();
        tmpClientId = boost::lexical_cast<std::string>(uuid);
    }
    m_data.reset(new Impl{UTL_SV_Helpers::GetStdString(URI), tmpClientId});
}

void RITStreamWriter::Unsubscribe()
{
    m_data.reset();
}

bool RITStreamWriter::Valid() const
{
    if (m_data)
        return m_data->m_client.is_connected();
    return false;
}

int64_t RITStreamWriter::GetNewEntityID()
{
    if (m_data)
        return m_data->m_entityId++;

    return -1;
}

namespace
{
    const char * UnitTestTopicPrefix = nullptr;
}

namespace LTXC { namespace RITdb { namespace UT {
    void SetTopicPrefix(const char * ptr)
    {
        UnitTestTopicPrefix = ptr;
    }
}}}

void RITStreamWriter::FlushStream(const std::string & topic)
{
    if (!m_data || topic.empty())
        return;

    auto & data = *m_data;
    data.finish();

    // Do the normal thing if not being unit tested
    if (!UnitTestTopicPrefix)
        // Set the message payload and publish it to the server
        data.flush(topic);
    else
    {
        // If we are being unit tested, prefix the topic with the specified prefix:
        std::string finalTopic = UnitTestTopicPrefix;
        finalTopic += topic;
        data.flush(finalTopic);
    }
}


namespace
{
    void writeCommon(
        RITStreamWriter::Impl & data,
        CborEncode & row,
        int64_t entityId,
        int64_t indexId,
        boost::string_view const & name)
    {
        // sequence
        row.write(data.m_sequenceNumberGenerator.next());
        // entityID
        row.write(entityId);
        // indexID
        row.write(indexId);
        // name
        row.write(name);
    }

    template<class T>
    void write(
        RITStreamWriter::Impl & data,
        int64_t entityId,
        int64_t indexId,
        boost::string_view const & name,
        T && value,
        boost::optional<boost::string_view> const & o_value2)
    {
        if (!data.connect())
            return;

        CborEncode row;
        row.startArray();
        writeCommon(data, row, entityId, indexId, name);

        // value
        row.write(value);

        // value2
        if (o_value2)
            row.write(*o_value2);
        else
            row.writeNull();

        row.endArray();
        data.pushRow(row);
    }

    void writeValue2(
        RITStreamWriter::Impl & data,
        int64_t entityId,
        int64_t indexId,
        boost::string_view const & name,
        boost::string_view const & value2)
    {
        if (!data.connect())
            return;

        CborEncode row;
        row.startArray();
        writeCommon(data, row, entityId, indexId, name);

        // value
        row.writeNull();

        // value2
        row.write(value2);

        row.endArray();
        data.pushRow(row);
    }

    template<class T>
    void writeArray(
        RITStreamWriter::Impl & data,
        int64_t entityId,
        boost::string_view const & name,
        std::pair<T const *, T const *> const & value,
        boost::optional<boost::string_view> const & o_value2)
    {
        if (!data.connect())
            return;

        CborEncode row;
        row.startArray();
        writeCommon(data, row, entityId, 0, name);

        size_t len = value.second - value.first;
        CborEncode arr;
        arr.startArray();

        T const * begin = value.first;
        for(; begin != value.second; ++begin)
            arr.write(*begin);
        arr.endArray();
        row.write(arr);

        if (o_value2)
            row.write(*o_value2);
        else
            row.writeNull();

        row.endArray();
        data.pushRow(row);
    }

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

void RITStreamWriter::WriteValue2Impl(int64_t entityId, int64_t indexId, RITWriterBase::StringRef const & name, RITWriterBase::StringRef const & value2)
{
    if (!m_data || !name.str || !value2.str)
        return;
    writeValue2(*m_data, entityId, indexId, strview(name), strview(value2));
}

void RITStreamWriter::WriteImpl(int64_t entityId, int64_t indexId, RITWriterBase::StringRef const & name, int value, RITWriterBase::StringRef const & value2)
{
    if (!m_data || !name.str)
        return;
    write(*m_data, entityId, indexId, strview(name), value, o_strview(value2));
}

void RITStreamWriter::WriteImpl(int64_t entityId, int64_t indexId, RITWriterBase::StringRef const & name, unsigned value, RITWriterBase::StringRef const & value2)
{
    if (!m_data || !name.str)
        return;
    write(*m_data, entityId, indexId, strview(name), value, o_strview(value2));
}

void RITStreamWriter::WriteImpl(int64_t entityId, int64_t indexId, RITWriterBase::StringRef const & name, int64_t value, RITWriterBase::StringRef const & value2)
{
    if (!m_data || !name.str)
        return;
    write(*m_data, entityId, indexId, strview(name), value, o_strview(value2));
}

void RITStreamWriter::WriteImpl(int64_t entityId, int64_t indexId, RITWriterBase::StringRef const & name, float value, RITWriterBase::StringRef const & value2)
{
    if (!m_data || !name.str)
        return;
    write(*m_data, entityId, indexId, strview(name), value, o_strview(value2));
}

void RITStreamWriter::WriteImpl(int64_t entityId, int64_t indexId, RITWriterBase::StringRef const & name, double value, RITWriterBase::StringRef const & value2)
{
    if (!m_data || !name.str)
        return;
    write(*m_data, entityId, indexId, strview(name), value, o_strview(value2));
}

void RITStreamWriter::WriteImpl(int64_t entityId, int64_t indexId, RITWriterBase::StringRef const & name, StringRef const & value, RITWriterBase::StringRef const & value2)
{
    if (!m_data || !name.str)
        return;
    write(*m_data, entityId, indexId, strview(name), strview(value), o_strview(value2));
}

void RITStreamWriter::WriteImpl(int64_t entityId, StringRef const & name, std::pair<int const *,int const *> const & value, StringRef const & value2)
{
    if (!m_data || !name.str || !value.first || !value.second)
        return;
    writeArray(*m_data, entityId, strview(name), value, o_strview(value2));
}

void RITStreamWriter::WriteImpl(int64_t entityId, StringRef const & name, std::pair<unsigned const *,unsigned const *> const & value, StringRef const & value2)
{
    if (!m_data || !name.str || !value.first || !value.second)
        return;
    writeArray(*m_data, entityId, strview(name), value, o_strview(value2));
}

void RITStreamWriter::WriteImpl(int64_t entityId, StringRef const & name, std::pair<int64_t const *,int64_t const *> const & value, StringRef const & value2)
{
    if (!m_data || !name.str || !value.first || !value.second)
        return;
    writeArray(*m_data, entityId, strview(name), value, o_strview(value2));
}

void RITStreamWriter::WriteImpl(int64_t entityId, StringRef const & name, std::pair<float const *,float const *> const & value, StringRef const & value2)
{
    if (!m_data || !name.str || !value.first || !value.second)
        return;
    writeArray(*m_data, entityId, strview(name), value, o_strview(value2));
}

void RITStreamWriter::WriteImpl(int64_t entityId, StringRef const & name, std::pair<double const *,double const *> const & value, StringRef const & value2)
{
    if (!m_data || !name.str || !value.first || !value.second)
        return;
    writeArray(*m_data, entityId, strview(name), value, o_strview(value2));
}
