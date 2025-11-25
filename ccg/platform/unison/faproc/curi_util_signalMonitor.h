#ifndef _CURI_UTIL_SIGMON_HEADER_INCLUDED_

	#include <cmos_curi_platform.h>
	#include <signal.h>
	#include <sys/types.h>
	#include <sys/time.h>
	#include <sys/resource.h>
	#include <sys/wait.h>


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
			bool m_performOrderlyExit;
			sigset_t m_sigMask;

			curi::utilities::CThread m_signalMonitorThread;
			semaphoreCtrl m_monitorLock;

			// We map signal interfaces to names, that makes add and remove a little easier.

			std::map<std::string, CSignalMonitorInterface *, std::less<std::string> > m_onSignals; // decide if we use this later.
		public:
			CSignalMonitor() : m_monitorLock(false) {
				m_performOrderlyExit = false;
				sigfillset(&m_sigMask);	// All allowable signals.

				pthread_sigmask(SIG_BLOCK, &m_sigMask, NULL);
			}
			virtual ~CSignalMonitor() { m_performOrderlyExit = true;}

			bool addCallback(const std::string& cbRef, CSignalMonitorInterface *cbIF) {
				if (cbRef.length() < 1)	return false;
				if (NULL == cbIF) return removeCallback(cbRef);

				bool ok = true;

				std::map<std::string, CSignalMonitorInterface *, std::less<std::string> >::iterator iter;
				if (m_monitorLock.access(1000)) { // Max 1s then get out of here.
					try {
						if (m_onSignals.end() != (iter = m_onSignals.find(cbRef))) {
							iter->second = cbIF;
						} else m_onSignals[cbRef] = cbIF;
					} catch (...) {
						ok = false;
					}
					m_monitorLock.release();
				}
				return ok;
			}

			bool removeCallback(const std::string& cbRef) {
				if (cbRef.length() < 1)	return false;

				bool ok = true;

				std::map<std::string, CSignalMonitorInterface *, std::less<std::string> >::iterator iter;
				if (m_monitorLock.access(1000)) { // Max 1s then get out of here.
					try {
						if (m_onSignals.end() != (iter = m_onSignals.find(cbRef))) {
							m_onSignals.erase(iter);
						}
					} catch (...) {
						ok = false;
					}
					m_monitorLock.release();
				}
				return ok;
			}


			bool doMonitor(void) {  m_signalMonitorThread.setCallback(this); return m_signalMonitorThread.start();}
			bool performOrderlyExit(void) { return m_performOrderlyExit;}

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
				struct timespec l_tmo;
				while (!stopRequested() && !m_performOrderlyExit) {
					l_tmo.tv_sec = 0;
					l_tmo.tv_nsec = 250000000; // 1/4 second resolution.
					if (sigtimedwait(&m_sigMask, &l_info, &l_tmo) > -1) {
						if (m_monitorLock.access(1000)) {
							; // Max 1s then get out of here.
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
								m_performOrderlyExit = true;
								stepOrderlyExit(l_info);
								break;

							case SIGPIPE:
							default: // Take no action.
								break;
							}
						}
						m_monitorLock.release();
					}
				}
				return true;
			}
		};

	};
};

	#define _CURI_UTIL_SIGMON_HEADER_INCLUDED_
#endif // _CURI_UTIL_SIGMON_HEADER_INCLUDED_

