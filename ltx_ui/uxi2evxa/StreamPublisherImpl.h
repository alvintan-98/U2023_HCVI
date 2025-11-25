#include "uxi/idl/UxiIf.h"
#include "evxa/EvxioStreamsClient.hxx"
#include <list>

//-----------------------------------------------------------------------------
//
// This class implements the StreamPublisher servant.
//
//-----------------------------------------------------------------------------

class StreamPublisherImpl : public LTXC::Uxi::StreamPublisherServant, public EvxioStreamsClient
{
public:
    StreamPublisherImpl(const std::string&  testerName,
                        TestheadConnection* testheadConnection);
    virtual ~StreamPublisherImpl();

    virtual void Subscribe(const LTXC::Uxi::StreamCallback& Subscriber, std::string&& ClientName) CLASS_MEMBER_OVERRIDE;
    virtual void Unsubscribe(const LTXC::Uxi::StreamCallback& Subscriber) CLASS_MEMBER_OVERRIDE;

    virtual void        Response(std::string&& ResponseMsg, int32_t MessageSerialNumber, int32_t Module) CLASS_MEMBER_OVERRIDE;
    virtual std::string ReadInput(std::string&& Prompt) CLASS_MEMBER_OVERRIDE;
    virtual void        WriteOutput(std::vector<LTXC::Uxi::StreamType>&& Streams, std::string&& Message) CLASS_MEMBER_OVERRIDE;

    fd_set getSockets();
    void   handleSockets(const fd_set& fds);

    // EvxioStreamsClient callbacks
#if UNISON_RELEASE > 184
    virtual void EvxioMessageWithTypeAndModule(int responseNeeded,
                                               int responseAquired, const char* evxio_msg, MsgDeviceType devType, int moduleNum) CLASS_MEMBER_OVERRIDE;
#else
    virtual void EvxioMessage(int responseNeeded, int responseAquired, char* evxio_msg) CLASS_MEMBER_OVERRIDE;
#endif

    std::vector<LTXC::Uxi::ConsoleDetails> GetHistory() CLASS_MEMBER_OVERRIDE;

private:
    void                     Connect();
    static long unsigned int UxiStreamListEvxa(std::vector<LTXC::Uxi::StreamType> streams);
    std::string              testerName;
    TestheadConnection*      testheadConnection;

    std::mutex                                   mtx;
    mutable std::list<LTXC::Uxi::StreamCallback> subscribers;
};
