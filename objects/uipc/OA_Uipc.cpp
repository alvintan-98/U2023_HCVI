#include "Server.h"
#include "ObjectManager.h"
#include "ObjectSupportServant.h"

namespace LTXC
{
    namespace ObjectAccess
    {
        namespace Events
        {
            void RegisterEventServants();
        }
        void RegisterUipcServants()
        {
            static bool done = false;
            if (done) return;
            auto & server = Server::instance();
            auto manager = ObjectManagerServantImpl::instance();
            server.serve(manager, "top");
            auto support = ObjectSupportServantImpl::instance();
            server.serve(support, "top");
            Events::RegisterEventServants();
            done = true;
        }
    }
}