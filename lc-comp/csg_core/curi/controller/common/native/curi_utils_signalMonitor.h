#ifndef _CURI_UTIL_SIGMON_HEADER_INCLUDED_

	#include <cmos_curi_platform.h>
	#include <signal.h>
	#include <sys/types.h>
	#include <sys/time.h>
	#include <sys/resource.h>
	#include <sys/wait.h>
#include <atomic>

namespace curi {
	namespace utilities {
		class CSignalMonitorInterface {
		public:
			CSignalMonitorInterface() {}
			virtual ~CSignalMonitorInterface() {}

			CSignalMonitorInterface *getMonitorReference(void) { return this;}

			virtual void onExitSignal(const siginfo_t& sigInfo) {}


		};

		class CSignalMonitor : public curi::utilities::CThreadCallback {
		private:
			curi::utilities::CmutexCtrl m_crit;
			std::atomic<bool> m_performOrderlyExit;
			sigset_t m_sigMask;

			curi::utilities::CThread m_signalMonitorThread;

			// We map signal interfaces to names, that makes add and remove a little easier.

			std::map<std::string, CSignalMonitorInterface *, std::less<std::string> > m_onSignals; // decide if we use this later.
		public:
			CSignalMonitor() : m_crit(true) {
				m_performOrderlyExit = false;
				sigfillset(&m_sigMask);	// All allowable signals.

				pthread_sigmask(SIG_BLOCK, &m_sigMask, NULL);
				m_crit.release();
			}
			virtual ~CSignalMonitor() { 
         		curi::utilities::MutexEntryLock l(m_crit);
				m_performOrderlyExit = true;
			}

			bool addCallback(const std::string& cbRef, CSignalMonitorInterface *cbIF) {
         		curi::utilities::MutexEntryLock l(m_crit);
				if (cbRef.length() < 1)	return false;
				if (NULL == cbIF) return removeCallback(cbRef);

				bool ok = false;

				std::map<std::string, CSignalMonitorInterface *, std::less<std::string> >::iterator iter;
				try {
					if (m_onSignals.end() != (iter = m_onSignals.find(cbRef))) {
						iter->second = cbIF;
					} else m_onSignals[cbRef] = cbIF;
					ok = true;
				} catch (...) {}

				return ok;
			}

			bool removeCallback(const std::string& cbRef) {
         		curi::utilities::MutexEntryLock l(m_crit);
				if (cbRef.length() < 1)	return false;

				bool ok = false;

				std::map<std::string, CSignalMonitorInterface *, std::less<std::string> >::iterator iter;
				try {
					if (m_onSignals.end() != (iter = m_onSignals.find(cbRef))) {
						m_onSignals.erase(iter);
						ok = true;
					}
				} catch (...) {}
				return ok;
			}


			bool doMonitor(void) {
         		curi::utilities::MutexEntryLock l(m_crit);
				m_signalMonitorThread.setCallback(this);
				return m_signalMonitorThread.start();
			}

			bool performOrderlyExit(void) { 
         		curi::utilities::MutexEntryLock l(m_crit);
				return m_performOrderlyExit;
			}

		private:

			void stepOrderlyExit(const siginfo_t &info) {
				if (m_onSignals.size() < 1)	return;

				std::map<std::string, CSignalMonitorInterface *, std::less<std::string> >::iterator iter;
				try {
					for (iter = m_onSignals.begin(); iter != m_onSignals.end(); iter++ ) {
						if (NULL != iter->second) iter->second->onExitSignal(info);
					}
				} catch (...) {}
			}

			bool run(void) {
				siginfo_t l_info;
				memset(&l_info, 0, sizeof(siginfo_t));
				struct timespec l_tmo;
				while (!stopRequested() && !m_performOrderlyExit) {
					l_tmo.tv_sec = 0;
					l_tmo.tv_nsec = 250000000; // 1/4 second resolution.
					if (sigtimedwait(&m_sigMask, &l_info, &l_tmo) > -1) {
						switch (l_info.si_signo) {
							case SIGCLD:
								wait3(NULL, WNOHANG, NULL);	// Prevent zombies.
								break;
							case SIGHUP:
							case SIGBUS:
							case SIGSEGV:
							case SIGPOLL:
							case SIGINT:
							case SIGTERM:
							case SIGFPE:
							case SIGQUIT:
							case SIGILL:
         						{
         						    {
								    	curi::utilities::MutexEntryLock l(m_crit);
									    m_performOrderlyExit = true;
									}
									stepOrderlyExit(l_info);
         						}
								break;

							case SIGPIPE:
							default: // Take no action.
								break;
						}
					}
				}
				return true;
			}
		};

	};
};

	#define _CURI_UTIL_SIGMON_HEADER_INCLUDED_
#endif // _CURI_UTIL_SIGMON_HEADER_INCLUDED_

