#ifndef _INSTROPTCAP_H_
#define _INSTROPTCAP_H_
/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
*
*  CAP drivers for:
*    SMC
*
*/

#include "cap/worker/driver/CapFactory.h"
#include "InstrOptDB.h"

namespace LTXC {
	namespace Phoenix {
		class SMCGuiOptionsDriver;
        // The SMC factory handles CAP commands for the SMC data base facility
		class SMCGuiOptionsFactory : public Cosmos::CapFactory {
			Cosmos::CapImpl::DriverDesc _myDescription;
            InstrSpecOptions _instSprecOptions;
			bool _verbose;	 // If Verbose, print message for each command executed.
			void setVerbose (const Cosmos::Token&, bool val, Cosmos::CapContext&, bool);
			
		public:
			SMCGuiOptionsFactory();
			~SMCGuiOptionsFactory() {};

			const Cosmos::CapImpl::DriverDesc &getDescription() const {
				return _myDescription; };
				
				SMCGuiOptionsFactory *factoryTokenHandler(Cosmos::CapContext&, Cosmos::CapImpl::CallBack*) { return this; }
				SMCGuiOptionsDriver  *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);
				
				void doInit (Cosmos::CapContext&);
				void doReset(Cosmos::CapContext&);
				
				bool getVerbose() { return _verbose; }

		private: // Disallow any copies.
			SMCGuiOptionsFactory(const SMCGuiOptionsFactory&);
			SMCGuiOptionsFactory &operator=(const SMCGuiOptionsFactory&);

		};
		
		class SMCGuiOptionsDriver : public Cosmos::CapDriver {
        public:
			SMCGuiOptionsDriver(SMCGuiOptionsFactory& parent, InstrSpecOptions& instSpecOpt);
			~SMCGuiOptionsDriver();
			
			SMCGuiOptionsFactory &getMyFactory() const { 
				return static_cast<SMCGuiOptionsFactory&>(getParent()); }

            // Set/Get instrument name
            void setInstName(const Cosmos::Token &token, const std::string &sVal, Cosmos::CapContext &ccxt, bool);
            void getInstName(const Cosmos::Token&, std::string& sVal, Cosmos::CapContext&);
            void SetIntValue(const Cosmos::Token& token, int val, Cosmos::CapContext& cxt, bool);
            void GetIntValue(const Cosmos::Token& token, int& val, Cosmos::CapContext& cxt);
            void SetDoubleValue(const Cosmos::Token&, double val, Cosmos::CapContext&, bool);
            void GetDoubleValue(const Cosmos::Token&, double &val, Cosmos::CapContext&);
            void SetBoolValue(const Cosmos::Token&, bool val, Cosmos::CapContext&, bool);
            void GetBoolValue(const Cosmos::Token&, bool &val, Cosmos::CapContext&);
            void SetStringValue(const Cosmos::Token &token, const std::string &sVal, Cosmos::CapContext &ccxt, bool);
            void GetStringValue(const Cosmos::Token &token, std::string &sVal, Cosmos::CapContext &ccxt);
            // Set/Get parameter name
            void setParameterName(const Cosmos::Token &token, const std::string &sVal, Cosmos::CapContext &ccxt, bool);
            void getParameterName(const Cosmos::Token&, std::string& sVal, Cosmos::CapContext&);
            void GetMinIntValue(const Cosmos::Token& token, int& val, Cosmos::CapContext& cxt);
            void GetMaxIntValue(const Cosmos::Token& token, int& val, Cosmos::CapContext& cxt);
            void GetMinDoubleValue(const Cosmos::Token& token, double& val, Cosmos::CapContext& cxt);
            void GetMaxDoubleValue(const Cosmos::Token& token, double& val, Cosmos::CapContext& cxt);

            void SetNdx(const Cosmos::Token& token, int val, Cosmos::CapContext& cxt, bool);

            void GetNumInst(const Cosmos::Token& token, int& val, Cosmos::CapContext& cxt);
            void GetInstrNdxName(const Cosmos::Token &token, std::string &sVal, Cosmos::CapContext &ccxt);

            void GetNumParam(const Cosmos::Token& token, int& val, Cosmos::CapContext& cxt);
            void GetParamNdxName(const Cosmos::Token &token, std::string &sVal, Cosmos::CapContext &ccxt);
            void GetParamLabel(const Cosmos::Token &token, std::string &sVal, Cosmos::CapContext &ccxt);
            void GetParamCtrlTp(const Cosmos::Token &token, std::string &sVal, Cosmos::CapContext &ccxt);
            void GetNumChoices(const Cosmos::Token& token, int& val, Cosmos::CapContext& cxt);
            void GetChoiceNdxName(const Cosmos::Token &token, std::string &sVal, Cosmos::CapContext &ccxt);
            void IsMinValueSet(const Cosmos::Token&, bool &val, Cosmos::CapContext&);
            void IsMaxValueSet(const Cosmos::Token&, bool &val, Cosmos::CapContext&);

            void SetDLogUseTargetInSim(const Cosmos::Token &token, bool val, Cosmos::CapContext &ccxt, bool whatsthis);
            void GetDLogUseTargetInSim(const Cosmos::Token &token, bool &val, Cosmos::CapContext &ccxt);


		private: // Disallow copies of any kind.
			SMCGuiOptionsDriver(const SMCGuiOptionsDriver&);
			SMCGuiOptionsDriver &operator=(const SMCGuiOptionsDriver&);
        protected:
            InstrSpecOptions& m_instSpecOpt;
            std::string m_strInstName;
            std::string m_strParameterName;
            int m_iNdx;
		};
	} // namespace Phoenix
} // namespace LTXC

#endif // _INSTROPTCAP_H_

