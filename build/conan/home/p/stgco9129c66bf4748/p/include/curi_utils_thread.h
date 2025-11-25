#ifndef _CURI_UTILS_THREAD_HEADER_INCLUDED_
#define _CURI_UTILS_THREAD_HEADER_INCLUDED_

#include <curi_utils_lock.h> // For semaphores.

    #if (defined(WIN32) || defined(_WINDOWS))
        #include <process.h>

        #define CURI_THREAD HANDLE
        #define CURI_THREAD_ID unsigned
        #define CURI_THREAD_RETURN unsigned __stdcall
        #define CURI_END_THREAD(v) _endthreadex(v)
        #define CURI_JOIN_THREAD(t, w) { WaitForSingleObject( t, w ); CloseHandle(t); t = (CURI_THREAD) NULL; }
        #define CURI_START_THREAD(t, func, tID, p, b) { t = (HANDLE) _beginthreadex(NULL, 0, &(func), (void *)p, 0, &tID); b = (t == (HANDLE) -1L ? false : true); }
        #define THIS_THREAD GetCurrentThreadId
        #define IS_SAME_THREAD(t1, t2) ((t1 != (CURI_THREAD) NULL) && (t1 == t2) )

    #else

        #define CURI_THREAD pthread_t
        #define CURI_THREAD_ID uint32_t 
        #define CURI_THREAD_RETURN void *
        #define CURI_END_THREAD(v) { pthread_detach(pthread_self()); pthread_exit(NULL); }
        #define CURI_JOIN_THREAD(t, w) {  pthread_join(t, NULL); t = (CURI_THREAD) NULL; }
        #define CURI_START_THREAD(t, func, iID, p, b) { b = (!pthread_create(&t, NULL, func, (void *)p) ? true : false); }
        #define THIS_THREAD pthread_self
        #define IS_SAME_THREAD(t1, t2) pthread_equal(t1, t2)

    #endif


namespace curi {
    namespace utilities {
        typedef curi::utilities::EntryLock<curi::utilities::CmutexCtrl> LockMutex;
        typedef curi::utilities::EntryLock<curi::utilities::CsemaphoreCtrl> LockSem;

        class CMOS_CURI_API CThreadCallback {
            curi::utilities::CmutexCtrl m_crit;
            bool m_stopThread;
            std::map<CURI_LONG, bool> m_threadStop;
        public:
            CThreadCallback() : m_stopThread(false) {}
            virtual ~CThreadCallback() {}

            virtual bool run(void) { return false;}
            virtual bool run(CURI_LONG userID, void *pUserData) { return run();}


            // This will be called after run() returns and all thread joining/sync'ing is completed.
            // This will call the main process that started the thread, not the thread process.
            virtual bool stopped(void) { return true;}
            virtual bool stopped(CURI_LONG userID, void *pUserData) { return stopped();}
            // The event can be used by the inheriting class to clear mutexs or handles
            // to assist in shutting down.
            virtual void stopRequestedEvent(void) {}
            virtual void stopRequestedEvent(CURI_LONG userID, void *pUserData) { stopRequestedEvent();}
            bool stopRequested(void) { 
                curi::utilities::EntryLock<curi::utilities::CmutexCtrl> l(m_crit, 0);
                return m_stopThread;
            }

            bool stopRequested(CURI_LONG userID) { 
                curi::utilities::EntryLock<curi::utilities::CmutexCtrl> l(m_crit, 0);
                std::map<CURI_LONG, bool>::iterator iter = m_threadStop.find(userID);
                
                bool userStop = false;
                if (m_threadStop.end() != iter) {
                    userStop = iter->second;
                }
                return (m_stopThread || userStop);
            }

        private:
            void markRunning(bool state) { 
                curi::utilities::EntryLock<curi::utilities::CmutexCtrl> l(m_crit, 0);
                m_stopThread = !state;
            }
            void markRunning(bool state, CURI_LONG userID, void *userDataPtr) { 
                curi::utilities::EntryLock<curi::utilities::CmutexCtrl> l(m_crit, 0);
                if (userID) { // stop a single thread
                    m_threadStop[userID] = !state;
                }
                else m_stopThread = !state;
            }

            friend class CThread;

        };

        class CThread {
        private:
            curi::utilities::CmutexCtrl m_crit;
            CURI_THREAD       m_thread;
            CURI_THREAD_ID    m_threadID;
            CThreadCallback  *m_threadCallback;
            curi::utilities::CsemaphoreCtrl     m_threadRunning;
            curi::utilities::CsemaphoreCtrl     m_runTriggered;
            int32_t           m_userID;
            void             *m_userDataPtr;
        public:
            CThread() : m_crit(true), m_threadCallback(NULL), m_threadRunning(false), m_runTriggered(false), m_userID(0), m_userDataPtr(NULL) { 
                int i=0;
                i++;
                m_crit.release();
            }

            CThread(CThreadCallback *threadCalls) : m_crit(true), m_threadRunning(false), m_runTriggered(true), m_userID(0), m_userDataPtr(NULL) {
                m_threadCallback = threadCalls;
                m_crit.release();
            }

            virtual ~CThread() {
                stop();
            }

            bool setCallback(CThreadCallback *threadCalls) {
                LockMutex l(m_crit, 0);
                if (m_threadRunning.lockStatus()) return false;

                m_threadCallback = threadCalls;

                return true;
            }

            inline void setUserData(CURI_LONG id, void *dataPtr = NULL) { 
                LockMutex l(m_crit, 0);
                if (m_threadRunning.lockStatus()) return;

                m_userID = id;
                m_userDataPtr = dataPtr;
            }

            inline bool isRunning(void) { LockMutex l(m_crit, 0); return m_threadRunning.lockStatus(); }

            bool start(void) {
                LockMutex l(m_crit, 0);
                if (m_threadCallback ==  NULL) return false;
                if (m_threadRunning.lockStatus()) return true;

                if (!m_runTriggered.access(1000)) return false;

                bool ok = true;
                CURI_START_THREAD(m_thread, CThread::onStartup, m_threadID, this, ok);
                if (!ok && m_runTriggered.locked()) m_runTriggered.release();
                else {
                    LockSem reAccess(m_runTriggered, 5000); // wait for the thread to start fully.
                }

                return m_threadRunning.lockStatus();
            }

            bool stop(void) {
                LockMutex l(m_crit, 0);
                if (NULL == m_threadCallback) return true; // No callback so just return.
                if (!m_threadRunning.lockStatus()) return true;

                bool ok = true;

                try {
                    m_threadCallback->markRunning(false, m_userID, m_userDataPtr);
                    m_threadCallback->stopRequestedEvent(m_userID, m_userDataPtr); // if it exists.
                } catch (...) {
                    ok = false;
                }

                if (ok) CURI_JOIN_THREAD(m_thread, 5000);

                try {
                    ok = m_threadCallback->stopped(m_userID, m_userDataPtr); // Let the class know that the thread is fully stopped, this
                    // can allow for final cleanups as needed.
                } catch (...) {
                    ok = false;
                }

                m_threadRunning.release();
                return (ok && !m_threadRunning.lockStatus());
            }

        private:

            static CURI_THREAD_RETURN onStartup(void *ptr) {

                if (ptr == NULL) {
                    CURI_END_THREAD(2);
                    return 0;
                }

                CThread *cPtr = (CThread *) ptr;
                LockSem lockRunning(cPtr->m_threadRunning, 1500);
                if (!lockRunning.locked()) {
                    CURI_END_THREAD(3);
                    return 0;
                }

                bool ok = true;

                try {
                    cPtr->m_threadCallback->markRunning(true, cPtr->m_userID, cPtr->m_userDataPtr);
                } catch (...) {
                    ok = false;
                }

                if (ok) cPtr->m_runTriggered.release();

                try {
                    if (ok) ok = cPtr->m_threadCallback->run(cPtr->m_userID, cPtr->m_userDataPtr);
                } catch (...) {
                    ok = false;
                }

                CURI_END_THREAD(ok ? 0 : 1);

                return 0;
            }
        };
    };
};

#endif // _CURI_UTILS_THREAD_HEADER_INCLUDED_

