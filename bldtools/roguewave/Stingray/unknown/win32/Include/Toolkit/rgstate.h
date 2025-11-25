// This is a part of the Objective Toolkit C++ Library.
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
// All rights reserved.
//
// This source code is only intended as a supplement to
// the Objective Toolkit Classes Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding
// the Objective Toolkit product.
//
// Author: Daniel Jebaraj
//
// rgstate.h

#ifndef __RG_STATE_H__
#define __RG_STATE_H__

#if _MSC_VER >= 1200

//
// Header include diagnostics
//
#if defined(WIN32) && defined(SEC_DBG_HEADER_DIAGNOSTICS)
	#pragma message ( __TIME__ ":  include " __FILE__ )
#endif

#include "rgbase.h"
#include "rgchange.h"
#include "rgattr.h"
#include "rgsubstate.h"

//
// SEC Extension DLL
// Initialize declaration context
//

#ifdef _SECDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA    SEC_DATAEXT
#endif //_SECDLL

namespace stingray_ot_rg
{

// Exception declaration

struct StateErrors
{
	enum eTypeRgStateError
	{
		eInvalidState,
		eInvalidSubState,
		eCompileFailed,
		eDirty,
	};
};


typedef CRgDefProvideDetail<StateErrors::eTypeRgStateError>	_CStateProvideDetail;

class CStateProvideDetail : public _CStateProvideDetail
{
public:
	CStateProvideDetail(){
		this->AddDetail(StateErrors::eInvalidState, _T("State is invalid"));
		this->AddDetail(StateErrors::eInvalidSubState, _T("Sub State is invalid."));
		this->AddDetail(StateErrors::eCompileFailed, _T("Compilation of expressions failed"));
		this->AddDetail(StateErrors::eDirty, _T("State is dirty. Compile first..."));
	}
};

typedef CRgDefException<StateErrors::eTypeRgStateError>	CRgStateException;

// This class holds all the state information that is required by the parser
// This class holds a list of compiled subexpressions.

enum eTypeRgStateFlags
{
	eCleanSubStates = 1,
	eDestSubStates = eCleanSubStates << 1,
};


//@doc CRgState 
//@class 
//Each state holds one or more substates (these are
//basically regular expressions). Each state also holds
//information on the identifier that it is associated with.
//
//Inherits from CRgChange for dirty state management
//
//Operations on this class may cause a CRgStateException
//exception to be thrown. This class derives from exception.
//@base public | CRgChange
class CRgState :	public CRgChange,
					public IValid, 
					public IClean,
					public CRgAttribute_T<eTypeRgStateFlags>

{
	rg_class()

public:
	// Nested struct: State of compilation
	struct CompileState
	{
		friend class CRgState;

		// constructors	
		CompileState(){
			m_pSubState = NULL;
			m_dwValue = 0;
		}

		CompileState(const CRgSubState* pSubState, DWORD dwValue){
			m_pSubState = pSubState;
			m_dwValue = dwValue;
		}

		CompileState(const CompileState& cs){
			m_pSubState = cs.m_pSubState;
			m_dwValue = cs.m_dwValue;
		}
		
		// destructor
		~CompileState() {
			// no implementation
		}

		// operations / operators
		
		bool operator == (const CompileState& cs){
			return (m_pSubState == cs.m_pSubState) && (m_dwValue == cs.m_dwValue);
		}
		
		// data
	protected:
		const CRgSubState* m_pSubState;
		DWORD m_dwValue;	
	};

/* 
	TYPEDEFS
*/	
	// map that holds the compiled slots
	typedef std::map<DWORD, CompileState*>	CRgCompileMap; 


// constructor/destructor
	// constructor
	//@access Creation/Initialization

	//@cmember
	/*Constructs a CRgState object.*/
	CRgState(RGSTATEID stateID, match_flags f = match_default);

	virtual ~CRgState();

// accessors
	RGSTATEID GetStateID() const;
	
	const CRgSubStateList& GetSubStateList() const;
	
	CRgSubStateList& GetSubStateListRef();
	
	match_flags GetMatchFlags() const;
		
// modifiers
	void AddSubState(CRgSubState* pSubState);
	void SetMatchFlags(match_flags m);

// operations
	virtual bool Compile();
	
	const CRgSubState* Match(CRgString::const_iterator it, CRgString::const_iterator ite, CRgString::const_iterator& citbegin,
			CRgString::const_iterator& citend, DWORD& dwOffset, CRgMatch& match) const;

	virtual const CRgSubState* GetMatchedSubExpression(const CRgMatch* pMatch, DWORD& dwIndex, DWORD& dwOffset) const;

// overrides	
	// IClean
		virtual void Cleanup();
		virtual void Destroy();

	// IValid
		virtual bool IsValid() const;

protected:
	
	CRgCompileMap& GetCompileMapRef();
	
	const CRgCompileMap& GetCompileMap() const;
	
	CRgString& GetCompiledExpressionRef();

	const CRgString& GetCompiledExpression() const;

	void CleanCompileState();

	// compile map
	CRgCompileMap	m_compileMap;
	
	// state expression
	CRgString		m_strExpression;

	// list of sub states
	CRgSubStateList	m_substateList;

	// the ID of this state
	RGSTATEID m_stateID;

	// match flags to be used
	match_flags m_matchFlags;
};

// useful typedefs

// map that holds all possible states
typedef std::map<RGSTATEID, CRgState*>	CRgStateMap; 

}; //stingray::namespace ot_rg

//
// SEC Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif //#if _MSC_VER >= 1200

#endif //__RG_STATE_H__
