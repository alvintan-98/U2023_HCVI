#include "client_lib/EventsInterface.h"
#include <atomic>

class BaseSymbol;

namespace LTXC
{
    namespace ObjectAccess
    {
        namespace Events
        {
            class LegacyPublisherServantImpl : virtual public LegacyPublisherServant
            {
            public:
                LegacyPublisherServantImpl();
                virtual ~LegacyPublisherServantImpl();

                virtual void created(uint32_t shmid);
                virtual void deleted(uint32_t shmid);
                virtual void renamed(uint32_t shmid);
                virtual void changed(uint32_t shmid, ChangeType);
                virtual void changedExpr(uint32_t shmid);

                static LegacyPublisherServantImpl * instance();
            };

            class PublisherServantImpl : virtual public PublisherServant
            {
            public:
                PublisherServantImpl();
                virtual ~PublisherServantImpl();

                virtual void subscribe(const LTXC::Uipc::Object &cb, LTXC::ObjectAccess::ObjectType type);
                virtual void unsubscribe(const LTXC::Uipc::Object &cb, LTXC::ObjectAccess::ObjectType type);
                virtual void unsubscribe(const LTXC::Uipc::Object &cb);

                uint64_t GetLatestTransaction();

                static PublisherServantImpl * instance();
            private:
            };
        }
    }
}
