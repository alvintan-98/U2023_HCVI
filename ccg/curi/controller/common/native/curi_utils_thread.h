#ifndef _CURI_UTILS_THREAD_HEADER_INCLUDED_

#include <cmos_curi_mutex.h> // For semaphores.

#if (defined(WIN32) || defined(_WINDOWS))
#include <process.h>

#define CURI_THREAD HANDLE
#define CURI_THREAD_ID unsigned
#define CURI_THREAD_RETURN unsigned __stdcall
#define CURI_END_THREAD(v) _endthreadex(v)
#define CURI_JOIN_THREAD(t, w) { WaitForSingleObject( t, w ); CloseHandle(t); t = (CURI_THREAD) NULL; }
#define CURI_START_THREAD(t, func, tID, p, b) { t = (HANDLE) _beginthreadex(NULL, 0, &(func), (void *)p, 0, &tID); b = (t == (HANDLE) -1L ? false : true); }

#else

#define CURI_THREAD pthread_t
#define CURI_THREAD_ID unsigned long
#define CURI_THREAD_RETURN void *
#define CURI_END_THREAD(v) pthread_exit(NULL)
#define CURI_JOIN_THREAD(t, w) {  pthread_join(t, NULL); t = (CURI_THREAD) NULL; }
#define CURI_START_THREAD(t, func, iID, p, b) { b = (!pthread_create(&t, NULL, func, (void *)p) ? true : false); }

#endif


namespace curi {
	namespace utilities {

        class CThreadCallback {
			bool m_stopThread;
        public:
			CThreadCallback() : m_stopThread(false) {}
			virtual ~CThreadCallback() {}

            virtual bool run(void) { return false; }
            virtual bool run(long userID, void *pUserData) { return run(); }


            // This will be called after run() returns and all thread joining/sync'ing is completed.
            // This will call the main process that started the thread, not the thread process.
			virtual bool stopped(void) { return true; }
			virtual bool stopped(long userID, void *pUserData) { return stopped(); }
			// The event can be used by the inheriting class to clear mutexs or handles
			// to assist in shutting down.
		    virtual void stopRequestedEvent(void) {}
		    virtual void stopRequestedEvent(long userID, void *pUserData) { stopRequestedEvent(); }
		    bool stopRequested(void) { return m_stopThread; }

		private:
			void markRunning(bool state) { m_stopThread = !state; }
			friend class CThread;
                         
        };

        class CThread {
        private:
            CURI_THREAD       m_thread;
            CURI_THREAD_ID    m_threadID;
            CThreadCallback  *m_threadCallback;
            semaphoreCtrl     m_threadRunning;
            semaphoreCtrl     m_startingThread;
            semaphoreCtrl     m_stoppingThread;
            long              m_userID;
            void             *m_userDataPtr;
        public:
            CThread() : m_threadRunning(false), m_startingThread(false), m_stoppingThread(false) {
                m_threadCallback = NULL;
                m_userID = 0;
                m_userDataPtr = NULL;
            }

            CThread(CThreadCallback *threadCalls) : m_threadRunning(false), m_startingThread(true), m_stoppingThread(false)  {
                m_threadCallback = threadCalls;
                m_userID = 0;
                m_userDataPtr = NULL;
            }

            virtual ~CThread() { stop(); }

            bool setCallback(CThreadCallback *threadCalls) {
                if (threadCalls == NULL) return false;
                if (m_threadRunning.lockStatus()) return false;

                m_threadCallback = threadCalls;
                return true;
            }

            inline void setUserData(long id, void *dataPtr = NULL) { m_userID = id; m_userDataPtr = dataPtr; }

            bool start(void) {
                if (m_threadRunning.lockStatus()) return false;
                if (m_threadCallback ==  NULL) return false;
                if (m_stoppingThread.lockStatus()) return false;
				bool ok = false;
                CURI_START_THREAD(m_thread, CThread::onStartup, m_threadID, this, ok);
                if (!ok) return false;
                m_startingThread.access();
                return true;
            }

            bool stop(void) {
                bool ok = false;
				if (NULL == m_threadCallback) return true; // No callback so just return.
                if (!m_stoppingThread.access(1000)) return false; // already in stop call.
		if (!m_threadRunning.lockStatus()) {
			m_stoppingThread.release();
			return true; // Already stopped.
		}
                try {
					m_threadCallback->markRunning(false);
					m_threadCallback->stopRequestedEvent(m_userID, m_userDataPtr); // if it exists.
                } catch (...) {}
                CURI_JOIN_THREAD(m_thread, 5000);
                try {
                    ok = m_threadCallback->stopped(m_userID, m_userDataPtr); // Let the class know that the thread is fully stopped, this
                                                        // can allow for final cleanups as needed.
                } catch (...) {}
                if (m_threadRunning.lockStatus()) m_threadRunning.release(); // Unclean stop, so release semaphore
                if (!m_startingThread.lockStatus()) m_startingThread.access(); // Unclean stop, so reset semaphore
		m_stoppingThread.release();
                return ok;
            }

            static CURI_THREAD_RETURN onStartup(void *ptr) {
                if (ptr == NULL) CURI_END_THREAD(2);

                CThread *cPtr = (CThread *) ptr;
                //sync stuff here
                cPtr->m_threadRunning.access();
                bool ok = false;

                cPtr->m_startingThread.release();
                try {
		    cPtr->m_threadCallback->markRunning(true);
                    ok = cPtr->m_threadCallback->run(cPtr->m_userID, cPtr->m_userDataPtr);
                } catch (...) {}

                cPtr->m_threadRunning.release();
                CURI_END_THREAD(ok ? 0 : 1);

                return 0;
            }
        };
    };
};

#define _CURI_UTILS_THREAD_HEADER_INCLUDED_
#endif // _CURI_UTILS_THREAD_HEADER_INCLUDED_

