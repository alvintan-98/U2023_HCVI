//
//**************************************************************
//
//  $Workfile:   CSCDpsDiagUtility.h $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2003
//
//  Version:    1.0
//
//  Author:
//
//  Description:
//
//--------------------------------------------------------------
#ifndef __CSCDIAG_TEST_PARAMS_H__
#define __CSCDIAG_TEST_PARAMS_H__

#include <map>

#include "dcTaskBase.h"

namespace CSC {
    namespace Diag {


	    struct TestParmNameDisc {
	    public:
		const char* name;
		const char *description;
	    };

	    class DiagParameterGetter {
	    public:
		static DiagParameterGetter* getNewDiagParameterGetter ( CTaskBase* dcInterface );
		virtual bool  getParameter(const std::string& parameterName, std::string& paramValue) = 0;
                virtual ~DiagParameterGetter() {}
	    };

	    class EnvDiagParameterGetter : public DiagParameterGetter {
	    public:
		bool  getParameter(const std::string& parameterName, std::string& paramValue);

	    };

	    class DcSpeDiagParameterGetter : public DiagParameterGetter{
	    public:

		DcSpeDiagParameterGetter ( CTaskBase* dcInterface );

		bool  getParameter(const std::string& parameterName, std::string& paramValue);

	    private:
		    CTaskBase* m_dcInterface;
	    };

	    class CSCDiagTestParams {
	    public:
		typedef std::map<std::string, std::string> ParamMap;

		CSCDiagTestParams ( CTaskBase* dcInterface );

		CSCDiagTestParams ( CTaskBase* dcInterface,
				    const std::string& paramsPrefix,
				    const TestParmNameDisc* paramsWithValue,
				    const TestParmNameDisc* paramsWithNoValue,
				    const TestParmNameDisc* internalParamsWithNoValue);

		virtual ~CSCDiagTestParams ( ) { };


		const std::vector<int>* getCurrentRangesToTest ( )
		    const { return &m_currentRangeToTest; }

		void setTestParmNameDisc ( const TestParmNameDisc* paramsWithValue,
					   const TestParmNameDisc* paramsWithNoValue,
					   const TestParmNameDisc* internalParamsWithNoValue);

		void checkCurrntRangeToTest ( );

		bool getTestParam ( const std::string& paramName,
				    bool&              paramValue,
				    bool               defaultValue = false ) const;

		bool getTestParam ( const std::string& paramName,
				    double&            paramValue,
				    double             defaultValue = 0) const;

		bool getTestParam ( const std::string& paramName,
				    int&               paramValue,
				    int                defaultValue = 0 ) const;

		bool getTestParam ( const std::string& paramName,
				    unsigned int&      paramValue,
				    unsigned int       defaultValue = 0 ) const;

		bool getTestParam ( const std::string& paramName,
				    std::string&       paramValue,
				    std::string        defaultValue = "" ) const;

		bool isParamSet ( const std::string& paramName ) const;

	    protected:

		void getTestParameters ( const std::string& parmFromFilePrefix );

		void getCurrntRangeToTestFromUser ( );

		void getItemsToTestFromUser ( const std::string& prompt,
					      const std::string& msg,
					      int upperLimit,
					      std::vector<int>& userResult );

		void getCurrentRangeToTestFromEnv ( );

		bool enumerateUserChoiceToTest ( const std::string& userChoice,
						 std::vector<int>& intUserChoice,
						 int upperLimit );

	    private:
		void init ( CTaskBase*              dcInterface,
			    const std::string&      paramsPrefix,
			    const TestParmNameDisc* paramsWithValue,
			    const TestParmNameDisc* paramsWithNoValue,
			    const TestParmNameDisc* internalParamsWithNoValue);


	    protected:

		ParamMap         m_testParams;

		CTaskBase*       m_dcInterface;

		std::vector<int> m_currentRangeToTest;

		const TestParmNameDisc *m_paramsWithValue;

		const TestParmNameDisc *m_paramsWithNoValue;

		const TestParmNameDisc *m_internalParamsWithNoValue;

	    private:

		DiagParameterGetter*      m_parameterGetter;
		CSCDiagTestParams* m_cscDiagtestParams;

		static bool m_inCmdLineMode;

	    };

	    class CSCDps16DiagTestParams : public CSCDiagTestParams {
	    public:
		CSCDps16DiagTestParams (  CTaskBase* dcInterface );

		void checkDpsToTest ( );

		const std::vector<int>* getDpsToTest ( ) const { return &m_dpsToTest; }

	    protected:
		std::vector<int> m_dpsToTest;

	    private:
		void getDpsToTestFormUser ( );

		void getDpsToTestFromEnv ( );

		void getDpsToTestFromDc ( );


	    };

	    class CSCDpin96DiagTestParams : public CSCDiagTestParams {
	    public:
		CSCDpin96DiagTestParams (  CTaskBase* dcInterface,
					   const std::string& paramsPrefix,
					   const TestParmNameDisc* paramsWithValue,
					   const TestParmNameDisc* paramsWithNoValue,
					   const TestParmNameDisc* internalParamsWithNoValue);
	    };

    } // name space Diag
} // namespace CSC


#endif // __CSCDIAG_TEST_PARAMS_H__
