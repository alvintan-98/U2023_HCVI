// cmos_curi_external_API.h : main header file for the cmos_curi_external_API DLL
//
#ifndef __CMOS_CURI_EXTERNAL_API_HEADER_INCLUDED__

#ifndef __CCE_API_DLL_MASTER__
#define _ccea_dll_method_ __declspec(dllimport)
#else
#define _ccea_dll_method_ __declspec(dllexport) 
#endif

#include <string>
#include <vector>
#include <map>

namespace cmos {
	namespace curi {
		class communicationsHelper;

		class _ccea_dll_method_ communicationConnection {
		private:
			communicationsHelper *m_helper;

		public:
			communicationConnection(const std::string& whichComm, const std::string& accessID);

			bool               write(const std::string& token);

			bool               read(std::string& value);
			const std::string& read(void);

			bool               query(const std::string& token, std::string& value);
			const std::string& query(const std::string& token);

			bool               set(const std::string& token, const std::string& value);

			bool               get(std::string& value);
			const std::string& get(void);

			bool               listCommands(std::vector<std::string>& commandList);
			bool               listSettings(std::vector<std::string>& settingsList);

			bool               directCommand(const std::string& command, std::string& value);
		    bool               directCommand(const std::string& command, const std::string& param, std::string& value);

			bool               poll(void); // Run the equipment poll/alive function 
			bool               poll(std::string& value); // If there is a return, will be placed in value, eg, for GPIB, Serial poll value.

			bool               purge(bool fullPurge);
			bool               waitForCompletion(const double& timeout);

			bool               status(std::string& value);
			const std::string& status(void);
		};
	};
};

#define __CMOS_CURI_EXTERNAL_API_HEADER_INCLUDED__
#endif // __CMOS_CURI_EXTERNAL_API_HEADER_INCLUDED__
