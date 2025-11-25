#ifndef __ISG_HELPER_ERR_DBG_PLUGINS__

#if __x86_64__
typedef int32_t FA_LONG;
typedef uint32_t FA_ULONG;
#define _FAPROC_LONG_FS_ d
#define _FAPROC_ULONG_FS_ u
#else
typedef long FA_LONG;
typedef unsigned long FA_ULONG;
#define _FAPROC_LONG_FS_ ld
#define _FAPROC_ULONG_FS_ lu
#endif

namespace isg {
        namespace platform_interface {

                namespace plugins {
                        class CMOS_CURI_API CPluginError {
                        private:
                                std::string m__errorStr;
                                std::string& m_errorStr;
                                CURI_LONG m__errorCode;
                                CURI_LONG& m_errorCode;
                        public:
                                CPluginError() : m__errorStr(""), m_errorStr(m__errorStr), m__errorCode(0), m_errorCode(m__errorCode) {}
                                CPluginError(std::string& erStr, CURI_LONG& erCode) : m__errorStr(""), m_errorStr(erStr), m__errorCode(0), m_errorCode(erCode) {}

                                inline const std::string& errorStr(void) { return m_errorStr; }
                                inline const std::string& errorStr(const std::string& es) { m_errorStr = es; return m_errorStr; }

                                inline CURI_LONG errorCode(void) { return m_errorCode; }
                                inline CURI_LONG errorCode(CURI_LONG ec) { m_errorCode = ec; return m_errorCode; }

                                inline bool error(void) { return (m_errorCode < 0); }
                                inline bool error(const std::string& eStr, CURI_LONG eL) { m_errorStr = eStr; m_errorCode = eL; return (m_errorCode < 0); }
                                inline bool getError(std::string& eStr, CURI_LONG& eL) { eStr = m_errorStr; eL = m_errorCode; return (m_errorCode < 0); }

                        protected:
                                std::string& getErrorStringReference(void) { return m_errorStr; }
                                CURI_LONG& getErrorCodeReference(void) { return m_errorCode; }
                        };


                };
		};
};

#define __ISG_HELPER_ERR_DBG_PLUGINS__
#endif // __ISG_HELPER_ERR_DBG_PLUGINS__

