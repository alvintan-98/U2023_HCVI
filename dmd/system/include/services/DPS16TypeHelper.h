//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: DPS16TypeHelper.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
// 
// Date: April 19, 2005
//
// Description: 
//             
//
//-------------------------------------------------------------------

#ifndef __DPS16_TYPE_HELPER_H__
#define __DPS16_TYPE_HELPER_H__

#include<map>
#include <string>

#include "CInstrumentType.h"
#include "DPS16CardImp.h"
#include "CSCMessageDriverInterface.h"
#include "CSCRM_ServicesResMapInterface.h"
#include "CSCRM_ResMapInterface.h"
#include "Dps16OpRegDef.h"

class CSCDPS16Type;

namespace CSC {
    namespace Services {
	namespace Dps16 {

	    enum SeqCmdType {
		SeqCmdFunc,
		SeqCommmandModifier,
		SeqCommandArgument,
	    };


	    const std::string ThisSeqCmdArgument ( "CmdArgument" );

	    typedef const std::map<std::string, double> CmdArgMap;

	    typedef void (CSCDPS16Type::*VFuncSigId)( csc::SignalID sigID );

	    typedef void (CSCDPS16Type::*VFuncSigIdInt)( csc::SignalID sigID, 
							 int );

	    typedef void (CSCDPS16Type::*VFuncSigIdIntInt)( csc::SignalID sigID, 
							    int, int );

	    typedef void (CSCDPS16Type::*VFuncSigIdIntDouble)( csc::SignalID sigID, 
							       int, double );

	    typedef void (CSCDPS16Type::*VFuncSigIdDouble)( csc::SignalID sigID, 
							    double );

	    typedef void (CSCDPS16Type::*VFuncSigIdDDouble)( csc::SignalID sigID, 
							     double, double);

	    typedef void (CSCDPS16Type::*VFuncDouble)( double );


	    /*******************************************************************
	     *
	     *
	     */
	    class Dps16SeqCmd {
	    public:
		Dps16SeqCmd ( CSCDPS16Type* dps16Type, SeqCmdType cmdType = SeqCmdFunc ); 
		virtual ~Dps16SeqCmd ( ) { }

		virtual void operator()( csc::SignalID sigID, 
					 const CmdArgMap& cmdArgumentsMap ) = 0;

		bool isCmdSeqFunc ( ) {
		    return  SeqCmdFunc == m_cmdType; 
		}

		bool isCmdCommmandModifier ( ) {
		    return  SeqCommmandModifier == m_cmdType;
		}
	
		bool  isCmdCommandArgument ( ) {
		    return  SeqCommandArgument == m_cmdType;
		}
		
		template<typename T>
		    void getArgumentValue( T& argumentValue,
					   const std::string argName,
					   const CmdArgMap&  cmdArgumentsMap) {

		    argumentValue = T();

		    CmdArgMap::const_iterator itor = cmdArgumentsMap.find ( argName );
		    
		    if ( itor != cmdArgumentsMap.end ( ) ) {
			argumentValue = static_cast<T>( itor->second );
			// cout << "found the argument. " ;
		    } 

		    // cout << argName << " The value is " << argumentValue << endl;
		}

		unsigned int modifierValue ( ) { return  m_modValue; }

	    private:
		Dps16SeqCmd ( );

	    protected:
		CSCDPS16Type* m_myDps16Type;
		SeqCmdType    m_cmdType;
		unsigned int  m_modValue;
	    };

	    /*******************************************************************
	     *
	     *
	     */
	    class SeqCmdModifier : public Dps16SeqCmd {
	    public:

		SeqCmdModifier ( CSCDPS16Type* dps16Type, 
			      const std::string& argName, unsigned int modValue );

		void operator()( csc::SignalID sigID, 
				 const CmdArgMap& cmdArgumentsMap) { }

	    private:
		SeqCmdModifier ( );

	    private:
		const std::string  m_myName;
	    };

	    /*******************************************************************
	     *
	     *
	     */
	    class SeqCmdArgument : public Dps16SeqCmd {
	    public:

		SeqCmdArgument ( CSCDPS16Type* dps16Type, const std::string& argName );

		void operator()( csc::SignalID sigID, 
				 const CmdArgMap& cmdArgumentsMap) { }
	    private:
		SeqCmdArgument ( );

	    private:
		const std::string  m_myName;
	    };

	    /*******************************************************************
	     *
	     *
	     */
	    class SeqCmdWithSigIdOnly : public Dps16SeqCmd {
	    public:

		SeqCmdWithSigIdOnly ( CSCDPS16Type* dps16Type,
				      VFuncSigId callBackFunc );

		void operator()( csc::SignalID sigID, 
				 const CmdArgMap&  cmdArgumentsMap);

	    private:
		SeqCmdWithSigIdOnly ( );

	    private:
		VFuncSigId m_callBackFunc;
	    };

	    /*******************************************************************
	     *
	     *
	     */
	    template <typename T >
		class SeqCmdWithOneArg : public Dps16SeqCmd {
		public:
		typedef void (CSCDPS16Type::*VFuncOneArg)( T );

		SeqCmdWithOneArg ( CSCDPS16Type* dps16Type, 
			    VFuncOneArg callBackFunc,
			    const std::string& argname) 
		    : Dps16SeqCmd ( dps16Type ), m_callBackFunc ( callBackFunc ) ,
		    m_argName ( argname ) { }

		void operator()( csc::SignalID sigID, 
				 const CmdArgMap& cmdArgumentsMap) {
		    T  argument;

		    getArgumentValue( argument, m_argName, cmdArgumentsMap );
		    (m_myDps16Type->*m_callBackFunc)( argument );
		}


	    private:
		SeqCmdWithOneArg ( );
		SeqCmdWithOneArg ( SeqCmdWithOneArg& );
		SeqCmdWithOneArg& operator== (SeqCmdWithOneArg& );

	    private:
		VFuncOneArg m_callBackFunc;
		const std::string m_argName;
	    };

	    /*******************************************************************
	     *
	     *
	     */
	    template <typename T >
		class SeqCmdWithSigIdOneArg : public Dps16SeqCmd  {
		public:
		typedef void (CSCDPS16Type::*VFuncSigIdOneArg)( csc::SignalID sigID, T );

		SeqCmdWithSigIdOneArg ( CSCDPS16Type* dps16Type,
				 VFuncSigIdOneArg callBackFunc,
				 const std::string& argName )
		    : Dps16SeqCmd ( dps16Type ), 
		    m_callBackFunc ( callBackFunc ),
		    m_argName( argName ) { }


		void operator()( csc::SignalID sigID, 
				 const CmdArgMap&  cmdArgumentsMap) {
		    T  argument;

		    getArgumentValue( argument, m_argName, cmdArgumentsMap );

		    (m_myDps16Type->*m_callBackFunc) ( sigID, argument );
		}

		private:

		SeqCmdWithSigIdOneArg ( );
		SeqCmdWithSigIdOneArg ( SeqCmdWithSigIdOneArg& rhs );
		SeqCmdWithSigIdOneArg& operator= ( SeqCmdWithSigIdOneArg& rhs );

		private:
		VFuncSigIdOneArg  m_callBackFunc;
		const std::string m_argName;
	    };


	    /*******************************************************************
	     *
	     *
	     */
	    template <typename T1, typename T2 >
		class SeqCmdWithSigIdTwoArgs : public Dps16SeqCmd  {
		public:
		typedef void (CSCDPS16Type::*VFuncSigIdTwoArgs)( csc::SignalID sigID, 
								 T1, T2 );

		SeqCmdWithSigIdTwoArgs ( CSCDPS16Type* dps16Type,
				  VFuncSigIdTwoArgs callBackFunc,
				  const std::string& argName1,
				  const std::string& argName2 )
		    : Dps16SeqCmd ( dps16Type ), 
		    m_callBackFunc ( callBackFunc ),
		    m_argName1( argName1 ),
		    m_argName2( argName2 ) { }


		void operator() ( csc::SignalID sigID, 
				  const CmdArgMap&  cmdArgumentsMap) {
		    T1  argument1;
		    T2  argument2;

		    getArgumentValue( argument1, m_argName1, cmdArgumentsMap );
		    getArgumentValue( argument2, m_argName2, cmdArgumentsMap );

		    (m_myDps16Type->*m_callBackFunc) ( sigID, argument1, argument2 );
		}

		private:

		SeqCmdWithSigIdTwoArgs ( );
		SeqCmdWithSigIdTwoArgs ( SeqCmdWithSigIdTwoArgs& rhs );
		SeqCmdWithSigIdTwoArgs& operator= ( SeqCmdWithSigIdTwoArgs& rhs );

		private:

		VFuncSigIdTwoArgs m_callBackFunc;
		const std::string m_argName1;
		const std::string m_argName2;

	    };
		
	    typedef SeqCmdWithOneArg<int>         SeqCmdWithIntArg;
	    typedef SeqCmdWithOneArg<csc::UINT32> SeqCmdWithUIntArg;
	    typedef SeqCmdWithOneArg<double>      SeqCmdWithDoubleArg;
	    typedef SeqCmdWithSigIdOneArg<int>    SeqCmdWithSigIdIntArg;
	    typedef SeqCmdWithSigIdOneArg<double> SeqCmdWithSigIdDoubleArg;

	    typedef SeqCmdWithSigIdTwoArgs<int,int>       SeqCmdWithSigIdIntIntArg;
	    typedef SeqCmdWithSigIdTwoArgs<int,double>    SeqCmdWithSigIdIntDoubleArg;
	    typedef SeqCmdWithSigIdTwoArgs<double,int>    SeqCmdWithSigIdDoubleIntArg;
	    typedef SeqCmdWithSigIdTwoArgs<double,double> SeqCmdWithSigIdDoubleDoubleArg;

	} // namespace Dps16
    } // namespace Services
} // namespace CSC

#endif // __DPS16_TYPE_HELPER_H__
