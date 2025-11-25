//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: DPS16TypeHelper.cpp $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2005 Credence Systems Corporation
//
// Description: This class is to represent DPS16 type instrument.
//             
//
//-------------------------------------------------------------------

#include<map>
#include<string>

#include "DPS16TypeHelper.h"

using namespace std;

using namespace CSC::Services::Dps16;


Dps16SeqCmd::Dps16SeqCmd ( CSCDPS16Type* dps16Type, SeqCmdType cmdType ) 
    : m_myDps16Type ( dps16Type ),  m_cmdType ( cmdType ), m_modValue ( 0 )
{ 
}

/*******************************************************************
 *
 *
 */
SeqCmdModifier::SeqCmdModifier ( CSCDPS16Type* dps16Type, const std::string& name,
			   unsigned int modValue )
    :  Dps16SeqCmd( dps16Type, SeqCommmandModifier ) ,
       m_myName ( name )
{
    m_modValue = modValue;
}

/*******************************************************************
 *
 *
 */
SeqCmdArgument::SeqCmdArgument ( CSCDPS16Type* dps16Type, const std::string& name ) 
    : Dps16SeqCmd( dps16Type, SeqCommandArgument ),
      m_myName ( name )
{
}

/*******************************************************************
 *
 *
 */
SeqCmdWithSigIdOnly::SeqCmdWithSigIdOnly ( CSCDPS16Type* dps16Type, VFuncSigId callBackFunc ) 
    : Dps16SeqCmd ( dps16Type ), 
      m_callBackFunc ( callBackFunc )
{
}

void SeqCmdWithSigIdOnly::operator( )( csc::SignalID sigID, 
				       const CmdArgMap& cmdArgumentsMap)
{
    (m_myDps16Type->*m_callBackFunc)( sigID );
}

