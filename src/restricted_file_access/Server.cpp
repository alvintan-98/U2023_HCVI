#include "Server.h"
#include <set>
#include <mutex>

using namespace std;

using stgcore::RestrictedFileAccess::Notifications;
using stgcore::RestrictedFileAccess::PublisherServant;

namespace {
    class PublisherImpl : public PublisherServant
    {
    public:
        PublisherImpl();
        virtual ~PublisherImpl();

        template <typename M, typename... Args>
        void Publish(M method, Args&&... args);

        void Subscribe(Notifications const& cb) override;
    private:
        std::mutex              mtx;
        std::set<Notifications> subscribers;
    };

    struct Globals
    {
        std::mutex                     mutex;
        std::set<std::string>          files;
        LTXC::Uipc::LocalServer        stgcoreFileAccessServer;
        std::shared_ptr<PublisherImpl> publisher;

        Globals()
            : mutex {}
            , publisher {std::make_shared<PublisherImpl>()}
        {
        }
    };

    Globals& globals()
    {
        static Globals* instance = new Globals();
        return *instance;
    }

    PublisherImpl::PublisherImpl()
    {
    }

    PublisherImpl::~PublisherImpl()
    {
    }

    template <typename M, typename... Args>
    void PublisherImpl::Publish(M method, Args&&... args)
    {
        std::lock_guard<std::mutex> lock {mtx};

        for (auto sub = subscribers.begin(); sub != subscribers.end();)
        {
            try
            {
                Notifications cb = *sub;
                (cb.*method)(args...);
                ++sub;
            }
            catch (LTXC::Uipc::CommsException&) // bad subscriber
            {
                sub = subscribers.erase(sub);
            }
            catch (std::exception&)
            {
                // Ignore any other exceptions that we may get from a client
                ++sub;
            }
        }
    }

    void PublisherImpl::Subscribe(Notifications const& cb)
    {
        {
            std::lock_guard<std::mutex> lock {mtx};
            subscribers.insert(cb);
        }

        // Let the new subscriber know the current state
        auto&                       data = globals();
        std::lock_guard<std::mutex> lock {data.mutex};

        try
        {
            Notifications ncCb = cb;

            for (auto const& file : data.files)
                ncCb.AddFile(file);
        }
        catch (std::exception&)
        {
        }
    }
}

namespace stgcore { namespace RestrictedFileAccessServer {

    void StartServer()
    {
        auto& data = globals();
        data.stgcoreFileAccessServer.serve(data.publisher, "top");
        data.stgcoreFileAccessServer.publishService("stgcore_fileaccess");
    }

    void AddFile(const std::string& filename)
    {
        auto&                       data = globals();
        std::lock_guard<std::mutex> lock {data.mutex};
        data.files.insert(filename);
        data.publisher->Publish(&Notifications::AddFile, filename);
    }

    void Remove(const std::string& filename)
    {
        auto&                       data = globals();
        std::lock_guard<std::mutex> lock {data.mutex};
        data.files.erase(filename);
        data.publisher->Publish(&Notifications::RemoveFile, filename);
    }
}}