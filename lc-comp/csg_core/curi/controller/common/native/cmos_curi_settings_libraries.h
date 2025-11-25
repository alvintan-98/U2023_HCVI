#ifndef _CURI_LIBRARY_CONTROLLER_HEADER_INCLUDED_

namespace curi {
	namespace plugins {
		class comms;
		class comms_controller;
		class equipment;
		class equipment_controller;
	};
	namespace settings {
		namespace libraries {

#ifndef _CMOS_LIBRARY_CHECKERS_ONLY_

			typedef std::vector<curi::plugins::comms* > CommsVector;
			typedef std::vector<curi::plugins::equipment* > EquipmentVector;

			typedef curi::plugins::equipment* (PLATFORM_CALLBACK *REGISTER_EQUIPMENT_FUNC)(curi::plugins::equipment_controller&);
			typedef curi::plugins::comms* (PLATFORM_CALLBACK *REGISTER_COMMUNICATIONS_FUNC)(curi::plugins::comms_controller&);

			typedef bool (PLATFORM_CALLBACK *CLEAR_EQUIPMENT_FUNC)(curi::plugins::equipment*);
			typedef bool (PLATFORM_CALLBACK *CLEAR_COMMUNICATIONS_FUNC)(curi::plugins::comms*);

			class commonLibrary {
			private:
				CURI_LIB_PTR        m_LibPtr;
			public:
				commonLibrary();
				virtual ~commonLibrary();

				bool attach(const std::string& libraryName);
				bool detach(void);
				inline CURI_LIB_PTR getLibrary(void) { return m_LibPtr; }
			};

			class equipmentLibrary : public commonLibrary {
			private:
				// EquipmentVector m_equipmentList;
				REGISTER_EQUIPMENT_FUNC m_equipmentPtr;
				CLEAR_EQUIPMENT_FUNC m_clearEquipmentPtr;
			public:
				equipmentLibrary();
				virtual ~equipmentLibrary();

				curi::plugins::equipment* attach(const std::string& libraryName, curi::plugins::equipment_controller& ctrl);
				bool detach(curi::plugins::equipment* whichEquipment);
			};

			class communicationLibrary : public commonLibrary {
			private:
				REGISTER_COMMUNICATIONS_FUNC m_commsPtr;
				CLEAR_COMMUNICATIONS_FUNC m_clearCommsPtr;
			public:
				communicationLibrary();
				virtual ~communicationLibrary();

				curi::plugins::comms* attach(const std::string& libraryName, curi::plugins::comms_controller& ctrl);
				bool detach(curi::plugins::comms* whichInterface);
			};

			class userLibrary : public commonLibrary {
			public:
				userLibrary() {}
				virtual ~userLibrary() {}
			};

#endif // _CMOS_LIBRARY_CHECKERS_ONLY_

			namespace checker {
				bool testFileExist(const std::string& fileName);
				bool validateFile(const std::string& testFile, const std::string& defaultPath, const std::string& fileExt, std::string& validatedFile);
			}; // end namespace checker


		}; // End namespace libraries
	}; // End namespace settings
};  // End namespace curi
#define _CURI_LIBRARY_CONTROLLER_HEADER_INCLUDED_
#endif // _CURI_LIBRARY_CONTROLLER_HEADER_INCLUDED_

