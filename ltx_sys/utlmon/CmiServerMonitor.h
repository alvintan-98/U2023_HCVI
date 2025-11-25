#include "cap/worker/server/CapServer.h"
#include "cap/worker/capconnect/BusyMonitor.h"
#include "cap/worker/capconnect/RootNavigator.h"
#include "mtplib/generate_notification.hxx"
#include <thread>


namespace LTXC
{
    class CmiServerMonitor //: Cosmos::BusyMonitor 
    {

        public:
                static std::atomic<bool> fpgaReady;
    		CmiServerMonitor();
    		~CmiServerMonitor();

    		void reportStatus(const std::string &summary, bool , Cosmos::CapArea::Pointer) /*override*/;
        private: // Disallow copies of any kind.
        	GenerateStateNotification *_snotify;
    		CmiServerMonitor(const CmiServerMonitor&);
    		CmiServerMonitor &operator=(const CmiServerMonitor&);
            bool ready();
            bool finshedFpgaLoad(Cosmos::CapArea::Pointer cap);
            std::thread checkingThread;
            std::atomic<bool> stop;
    };
}

