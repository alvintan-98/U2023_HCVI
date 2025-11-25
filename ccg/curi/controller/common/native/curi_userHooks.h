/*!
 * \file curi_userHooks.h
 *
 * \copyright 2009 LTX-Credence Corporation
 *
 */

#ifndef __CURI_USER_HOOK_INTERFACE_CLASS__

#if (defined(WIN32) || defined(_WINDOWS))
#define ISG_REGISTER_USER_HOOKS extern "C" isg::platform_interface::CUserHooks * CALLBACK
#define ISG_DEREGISTER_USER_HOOKS extern "C" bool CALLBACK
#else
#define ISG_REGISTER_USER_HOOKS extern "C" isg::platform_interface::CUserHooks *
#define ISG_DEREGISTER_USER_HOOKS extern "C" bool
#endif

namespace isg {
    namespace platform_interface {
		namespace plugins {
			class CMOS_CURI_API CPluginError {
			private:
				std::string m__errorStr;
				std::string& m_errorStr;
				long m__errorCode;
				long& m_errorCode;
			public:
				CPluginError() : m__errorStr(""), m_errorStr(m__errorStr), m__errorCode((long)0), m_errorCode(m__errorCode) {}
				CPluginError(std::string& erStr, long& erCode) : m__errorStr(""), m_errorStr(erStr), m__errorCode((long)0), m_errorCode(erCode) {}

				inline const std::string& errorStr(void) { return m_errorStr; }
				inline const std::string& errorStr(const std::string& es) { m_errorStr = es; return m_errorStr; }

				inline long errorCode(void) { return m_errorCode; }
				inline long errorCode(long ec) { m_errorCode = ec; return m_errorCode; }

				inline bool error(void) { return (m_errorCode < 0); }
				inline bool error(const std::string& eStr, long eL) { m_errorStr = eStr; m_errorCode = eL; return (m_errorCode < 0); }
				inline bool getError(std::string& eStr, long& eL) { eStr = m_errorStr; eL = m_errorCode; return (m_errorCode < 0); }

			protected:
				std::string& getErrorStringReference(void) { return m_errorStr; }
				long& getErrorCodeReference(void) { return m_errorCode; }
			};
		};

        class CMOS_CURI_API CUserInterface {
        public:
			virtual ~CUserInterface() {}

			// These are the origional CURI interface names.
			virtual bool invoke(const std::string& command) = 0;
			virtual bool invoke(const std::string& command, unsigned long site) = 0;
			virtual bool invoke(const std::string& command, const std::string& param) = 0;
			virtual bool invoke(const std::string& command, const std::string& param, unsigned long site) = 0;

			// This is the compatibility with the Diamond names.
			inline void invokeCommand(const std::string& command) {invoke(command); }
			inline void invokeCommand(const std::string& command, unsigned long site) {invoke(command, site); }
			inline void invokeCommand(const std::string& command, const std::string& param) {invoke(command, param); }
			inline void invokeCommand(const std::string& command, const std::string& param, unsigned long site) {invoke(command, param, site); }

			virtual bool set(const std::string& token, long value) = 0;
			virtual bool set(const std::string& token, long value, unsigned long site) = 0;
			virtual bool set(const std::string& token, const std::string& value) = 0;
			virtual bool set(const std::string& token, const std::string& value, unsigned long site) = 0;

			virtual const std::string& get(const std::string& token) = 0;
			virtual const std::string& get(const std::string& token, unsigned long site) = 0;
			virtual bool               get(const std::string& token, long& value) = 0;
			virtual bool               get(const std::string& token, unsigned long site, long& value) = 0;

			// This function is not declared in the Diamond list, however csc_production_share.h has a function
			// set_xy() that can use it, so we are adding it to the Robot list of available functions.
			virtual bool indexTo(long X, long Y, long site = 0) = 0;
			virtual bool indexToZ(long X, long Y, long Z, long site = 0) = 0;

			virtual bool setDeviceNumber(long value, long site) = 0;
			virtual bool getDeviceNumber(long& value, long site) = 0;

        };


		class CMOS_CURI_API CUserHooks : public plugins::CPluginError, public events {
        private:
            CUserInterface& m_ctrl;
			std::string m_name;
			std::string m_version;
			long m_versionNumber;
        public:
			CUserHooks(CUserInterface& eCtrl) : m_ctrl(eCtrl), m_name("UnknownHooks"), m_version("1"), m_versionNumber(1)
			{};

            CUserHooks(CUserInterface& eCtrl, std::string& erStr, long& erCode)
				 : plugins::CPluginError(erStr, erCode), m_ctrl(eCtrl), m_name("UnknownHooks"), m_version("1"), m_versionNumber((long)1)
			{};

			CUserHooks(CUserInterface& eCtrl, std::string& erStr, long& erCode, const std::string& hName, const std::string& hVersion, long hVerNum)
				 : plugins::CPluginError(erStr, erCode), m_ctrl(eCtrl),
				 m_name(hName), m_version(hVersion), m_versionNumber(hVerNum)
			{};

			virtual ~CUserHooks() {};

			CUserInterface& ctrl(void) { return m_ctrl; };
        };

    }; // End of namespace plugins
}; // End of namespace curi

#define __CURI_USER_HOOK_INTERFACE_CLASS__
#endif // __CURI_USER_HOOK_INTERFACE_CLASS__

