#ifndef _LASER_PRODUCTION_INTERFACE_HEADER_INCLUDED_

/* File: laser_production_interface.h

Created: March 12, 2009

Version: 

Description:

*/

namespace isg {
	namespace platform_interface {

		namespace plugins {
			// We only template the tester interface part of the Laser class, this
			// keeps the main class simple without needing all the tempate declarations
			// The user hooks header ties the two together depending on the tester being
			// used.
			class ISG_PLATFORM_API_CLASS CPluginError {
			private:
				std::string m__errorStr;
				std::string& m_errorStr;
				long m__errorCode;
				long& m_errorCode;
			public:
				CPluginError() : m__errorStr(""), m_errorStr(m__errorStr), m_errorCode(m__errorCode), m__errorCode(0) {}
				CPluginError(std::string& erStr, long& erCode) : m__errorStr(""), m_errorStr(erStr), m_errorCode(erCode), m__errorCode(0) {}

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

		namespace production {
			class CMapArgs;
			class CTrimParameters;


			class ISG_PLATFORM_API_CLASS CLaser {
			private:
				std::string m_equipmentID;
				std::string m_driverID;
				std::string m_interfaceReference;
			public:
				CLaser();
				virtual ~CLaser();
				bool performCallback(void);

				void setInfo(const std::string& eqID, const std::string& drID, const std::string& ifRef) {
					m_equipmentID = eqID;
					m_driverID = drID;
					m_interfaceReference = ifRef;
				}


			public:

				inline const std::string& equipmentID(void)        { return m_equipmentID; }
				inline const std::string& driverID(void)           { return m_driverID; }
				inline const std::string& interfaceReference(void) { return m_interfaceReference; }


				// The origional implentation if laser function had a number of functions with no parameters,
				// extra parameters have been added (id, <>Switch & <>Val) to allow greater user control in
				// future implementations.
				// The wrapper functions will keep compatibility between the old and new parameter lists.

				virtual bool diePrep(const std::string& id = "", bool prepSwitch = false, double prepVal = 0.0);
				virtual bool align(const std::string& id = "", bool alignSwitch = false, double alignVal = 0.0);
				virtual bool checkComplete(const std::string& id = "", bool checkSwitch = false, double checkVal = 0.0);

				virtual bool focus(const std::string& id = "", bool focusSwitch = false, double focusVal = 0.0);

				virtual bool stop(const std::string& id = "", bool fast = false, double stopVal = 0.0);
				virtual bool power(const std::string& id = "", bool onOff = false, double powerVal = 0.0);

				virtual bool cut(CTrimParameters& params);
				virtual bool link_trim(CTrimParameters& params);
				virtual bool analog_trim(CTrimParameters& params);

				// Some extra functions that are not declared in current programs, but allow
				// extra features to be added as needed.

				virtual bool setup(CTrimParameters& params);
				virtual bool user1(CTrimParameters& params);
				virtual bool user2(CTrimParameters& params);
				virtual bool user3(CTrimParameters& params);
				virtual bool user4(CTrimParameters& params);


			};

			class ISG_PLATFORM_API_CLASS CTrimParameters {

			public:

				enum PARAMETER_REFERENCE {
					CUT_ID = 1,
					SITE,
					ENERGY,
					Q_RATE,
					BITE_SIZE,
					REDO,
					TRIM_LENGTH,
					TRIM_ANGLE,
					PULSE_COUNT,
					PULSE_DURATION,
					USER_PARAMETER = 1000
				};

				typedef int (PLATFORM_CALLBACK *COMPAT_PASS_FUNCTION_FOR_LASER)(char *);
				typedef bool (PLATFORM_CALLBACK *PASS_FUNCTION_FOR_LASER)(CTrimParameters &);


			private:
				std::string m_id;
				char *m_callbackArgs;
				const std::string m_emptyStr;
				isg::platform_interface::production::CMapArgs *m_argList;

				COMPAT_PASS_FUNCTION_FOR_LASER m_callbackCompat;
				PASS_FUNCTION_FOR_LASER m_callback;


			public:
				CTrimParameters();
				CTrimParameters(const std::string& id);
				CTrimParameters(const std::string& id, long Site, double Energy, long QRate, double BiteSize, bool Redo);

				CTrimParameters(const std::string& id, PASS_FUNCTION_FOR_LASER cbFunc);
				CTrimParameters(const std::string& id, COMPAT_PASS_FUNCTION_FOR_LASER cbFunc);

				CTrimParameters(const std::string& id, PASS_FUNCTION_FOR_LASER cbFunc, long Site, double Energy, long QRate, double BiteSize, bool Redo);
				CTrimParameters(const std::string& id, COMPAT_PASS_FUNCTION_FOR_LASER cbFunc, long Site, double Energy, long QRate, double BiteSize, bool Redo);
				virtual ~CTrimParameters();

				const              std::string& id(void) { return m_id; }
				long               cut_id(void) { return lArg(CUT_ID); }
				long               site(void) { return lArg(SITE); }
				double             energy(void) { return dArg(ENERGY); }
				long               qRate(void) { return lArg(Q_RATE); }
				double             biteSize(void) { return dArg(BITE_SIZE); }
				bool               redo(void) { return (lArg(REDO) ? true : false); }
				char              *callbackArgs(void) {return m_callbackArgs; }
				double             trimLength(void) { return dArg(TRIM_LENGTH); }
				double             trimAngle(void) { return dArg(TRIM_ANGLE); }
				unsigned long      pulseCount(void) { return (unsigned long) lArg(PULSE_COUNT); }
				unsigned long      pulseDuration(void) { return (unsigned long) lArg(PULSE_DURATION); }

				long               cut_id(long l) { return lArg(CUT_ID, l); }
				long               site(long l) { return lArg(SITE, l); }
				double             energy(double d) { return dArg(ENERGY, d); }
				long               qRate(long l) { return lArg(Q_RATE, l); }
				double             biteSize(double d) { return dArg(BITE_SIZE, d); }
				bool               redo(bool b) { return (lArg(REDO, (long) (b ? 1 : 0)) ? true : false); }
				char              *callbackArgs(char *cp) {m_callbackArgs = cp; return m_callbackArgs; }
				double             trimLength(double d) { return dArg(TRIM_LENGTH, d); }
				double             trimAngle(double d) { return dArg(TRIM_ANGLE, d); }
				unsigned long      pulseCount(unsigned long ul) { return (unsigned long) lArg(PULSE_COUNT, ul); }
				unsigned long      pulseDuration(unsigned long ul) { return (unsigned long) lArg(PULSE_DURATION, ul); }

				// The user functions can get any arg, but only set user args.
				long               user_lArg(long arg) { return lArg(arg); }
				double             user_dArg(long arg) { return dArg(arg); }
				const std::string& user_sArg(long arg) { return sArg(arg); }

				long               user_lArg(long arg, long value) { if (arg < USER_PARAMETER) return 0; return lArg(arg, value); }
				double             user_dArg(long arg, double value) { if (arg < USER_PARAMETER) return 0.0; return dArg(arg, value); }
				const std::string& user_sArg(long arg, const std::string& value) { if (arg < USER_PARAMETER) return m_emptyStr; return sArg(arg, value); }

				// The following functions will check if the arg is valid/set, 
				// the functions above just return a default value (0, 0.0 & "")
				// if the argument was not set.
				bool               test_lArg(long arg);
				bool               test_dArg(long arg);
				bool               test_sArg(long arg);


			private:

				void common_init(const std::string& id, PASS_FUNCTION_FOR_LASER cbFunc, COMPAT_PASS_FUNCTION_FOR_LASER cbCfunc);
				long lArg(long arg);
				double dArg(long arg);
				const std::string& sArg(long arg);

				long lArg(long arg, long value);
				double dArg(long arg, double value);
				const std::string& sArg(long arg, const std::string& value);


				// These allow the CLaser class to run the callback, but not the function that is called
				// when bool m_callback() is used. We do this to prevent regression/reEntry calls.
				bool runCallback(void);
			public:
				friend bool CLaser::performCallback(void);

			};



		}; // End namespace production
	}; // End namespace platform_interface
}; // End namespace isg

#define _LASER_PRODUCTION_INTERFACE_HEADER_INCLUDED_
#endif // _LASER_PRODUCTION_INTERFACE_HEADER_INCLUDED_
