#ifndef _CURI_CMMUNICATIONS_CONTROLLER_HEADER_INCLUDED_

#if (defined(WIN32) || defined(_WINDOWS))
#define CMOS_CURI_REGISTER_COMMS extern "C" curi::plugins::comms* CALLBACK
#define CMOS_CURI_CLEAR_COMMS extern "C" bool CALLBACK
#else
#define CMOS_CURI_REGISTER_COMMS extern "C" curi::plugins::comms*
#define CMOS_CURI_CLEAR_COMMS extern "C" bool
#endif



namespace curi {
	namespace plugins {

		typedef bool EQUIP_CMDS_FILTER(const char*);

		/*!
		 * \class comms_controller
		 * 
		 * \brief comms_controller
		 * 
		 * Add description comments
		 * Use Extra Lines as needed
		 * 
		 * \remarks
		 * Write remarks for comms_controller here.
		 * 
		 * \see
		 * Enter list of references seperated by '|'
		 * 
		 * \todo Complete the comments for comms_controller or delete this reference.
		 * 
		 */
		
		class comms_controller {
		private:

		public:
			comms_controller();
			virtual ~comms_controller();

			virtual bool setS(const std::string& token, const std::string& value) = 0;
			virtual bool getS(const std::string& token, std::string& value) = 0;

			/// These functions lookup the settings list and add the setting if it does not exist.
			virtual CURI_LONG getValue(const std::string& token, CURI_LONG value) = 0;
			/// This function will change the contents of value of string is found.
			virtual std::string& getValue(const std::string& token, std::string& value) = 0;
			virtual bool getSettingsList(std::vector<std::string>& settingList) = 0;
			virtual bool setError(CURI_LONG ec, const std::string& es) = 0;
			virtual CURI_LONG errorCode(void) = 0;
			virtual const std::string& errorString(void) = 0;
                        virtual bool getList(const std::string& token, const std::string& whichList, std::vector<std::string>& listElements) = 0;
                        virtual bool sendCuriMessage(const std::string &messageType, const std::string &message) = 0;
                        virtual int sendCuriQuestion(const std::string &message) = 0;


		};

		class CMOS_CURI_API comms {
		public:
			comms();
			virtual ~comms();
			// The comms library must have some parts of the class implemented,
			// others can be skipped. Those marked as pure virtual are those required.

			virtual bool initComms(void) = 0;
			virtual bool clearComms(bool fullClear = false) = 0;


			virtual bool settingUpdated(const std::string& token);

			virtual bool commsStatus(const std::string& token, std::string& reply);

			virtual bool commsRead(std::string& reply) = 0;
			virtual int  commsRead(BYTE buffer[], unsigned bufferLength);
			virtual bool commsWrite(const std::string& command) = 0;
			virtual int  commsWrite(const BYTE buffer[], unsigned bufferLength);

			// Internally this will call write then read if not overloaded.
			virtual bool commsQuery(const std::string& command, std::string& reply);
			virtual bool commsQuery(const BYTE inBuffer[], unsigned inBufferSize,
                                        BYTE outBuffer[], unsigned outBufferSize,
                                        unsigned & actualRead);


			virtual bool directCommand(const std::string& command, CURI_LONG& reply);
			virtual bool directCommand(const std::string& command, unsigned char& reply);
			virtual bool directCommand(const std::string& command, std::string& reply);

			virtual bool setEquipCallback(const std::string& what, void* funcPtr);
                        virtual bool setCommunicationSettings(const std::string& which, const std::string& val);
		};


	};  // End Namespace settings
};  // End Namespace curi
#define _CURI_CMMUNICATIONS_CONTROLLER_HEADER_INCLUDED_
#endif // _CURI_CMMUNICATIONS_CONTROLLER_HEADER_INCLUDED_

