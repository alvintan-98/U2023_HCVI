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
// rgprocess.h

#ifndef __RG_PROCESS_H__
#define __RG_PROCESS_H__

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
#include "rgstate.h"
#include "rglisten.h"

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

namespace stingray_ot_rg {


struct ProcessErrors
{
	enum eTypeRgProcessError
	{
		eNoOp,
		eInvalidState,
		eInvalidStartState,
		eNotSavedPos,
	};
};

typedef CRgDefProvideDetail<ProcessErrors::eTypeRgProcessError>	_CProcessProvideDetail;

class CProcessProvideDetail : public _CProcessProvideDetail
{
public:
	CProcessProvideDetail(){
		this->AddDetail(ProcessErrors::eNoOp, _T("No op"));
		this->AddDetail(ProcessErrors::eInvalidState, _T("State is invalid"));
		this->AddDetail(ProcessErrors::eInvalidStartState, _T("Start State is invalid"));
		this->AddDetail(ProcessErrors::eNotSavedPos, _T("This is not a saved position"));
	}
};

typedef CRgDefException<ProcessErrors::eTypeRgProcessError>	CRgProcessException;


// flags the control some behavior of CRgProcessor
enum eTypeRgProcessFlags
{
	eCleanStates = 1,
	eDestStates = eCleanStates << 1,
	eCleanListen = eDestStates << 1,
	eDestListen = eCleanListen << 1,
};


//@doc CRgProcessor 
//@class 
//Class that contains the scan states. This class
//also drives the compilation and the scanning
//of tokens.
//Operations on this class may cause a CRgProcessException
//exception to be thrown. This class derives from exception.
//@base public | CRgChange
class CRgProcessor :	private CRgChange, 
						public IValid, 
						public IClean, 
						public CRgAttribute_T<eTypeRgProcessFlags>
{
// debugging information
	rg_class();

public:
	struct PosHolder
	{
		PosHolder(){
			bValid = false;
		}

		void SetActivePos(CRgString::const_iterator _citpos){
			citpos = _citpos;
			bValid =  true;
		}

		bool CanUseActivePos() const{
			return bValid;
		}
		
		CRgString::const_iterator UseActivePos()
		{
			if(bValid == false)
				rg_throw(CRgProcessException, ProcessErrors::eNotSavedPos);

			bValid = false;
			return citpos;
		}

		bool bValid;
		CRgString::const_iterator citpos;
	};

/* USEFUL TYPEDEFS */

	typedef std::list<CRgDefListener*>	CRgListenList;
	typedef std::map<CRgString, CRgString::const_iterator>	CRgSavePosMap;

/* END USEFUL TYPEDEFS */

// constructor
	// constructor
	//@access Creation/Initialization

	//@cmember
	/*Constructs a CRgProcessor object*/
	CRgProcessor(CRgState* pState = NULL);

// destructor
	virtual ~CRgProcessor();

// accessors
	const CRgState* GetState(RGSTATEID id) const;

	CRgState* GetStateRef(RGSTATEID id);

// state
	bool IsValid()	const;

// modifiers
	void AddState(CRgState* pState);
	void SetStartState(CRgState* pState);

	// constructor
	//@access public

	//@cmember
	/*Call this function to add a <c CRgDefListener> derived listener class that will
	receive notifications about the scan process.*/
	bool AddListener(CRgDefListener* pListener);
	//@cmember
	/*Call this function to remove a previously added <c CRgDefListener> derived listener class*/
	bool RemoveListener(CRgDefListener* pListener);
	//@cmember
	/*Call this function to remove all previously added <c CRgDefListener> derived listener classes*/
	bool RemoveAllListeners();

//operations
	
	// compilation
	//@cmember
	/*Calling this function performs a simple compilation step that speeds up operations
	when scanning for tokens. This is a required call before <mf CRgProcessor::ProcessData>
	can be called.*/
	virtual bool Compile();

	
	//@cmember
	/*Call this function to process the supplied data (strData) and extract the tokens specified
	previously*/
	virtual bool ProcessData(const CRgString& strData);

	// operations to deal with saved positions
	//@cmember
	//Save any position that you can return to later
	void SavePos(LPCTSTR pszStateName, CRgString::const_iterator citpos);
	//@cmember
	//Remove a previously saved position
	void RemovePos(LPCTSTR pszStateName);
	//@cmember
	//Remove all previously saved positions
	void RemoveAllPos();
	//@cmember
	//Sets the active position to be the position
	//saved under strPosName
	//This will be where the next scan starts.
	void SetActivePosName(LPCTSTR pszPosName);
	//@cmember
	//Sets the active position to be the specified one.
	//This will be where the next scan starts.
	void SetActivePos(CRgString::const_iterator citpos);
	
	bool CanUseActivePos() const;
	CRgString::const_iterator UseActivePos();

// must override
	//@cmember	
	//You must override this function and add in all the states/substates that
	//this processor is responsible for. Use macros such as rg_start_processor
	//to add the states and the substate. Please refer to the deals sample for 
	//information on how this is usually done.
	virtual void Initialize() = 0;

// IClean implementation
		virtual void Cleanup();

		virtual void Destroy();

protected:
	virtual void OnMatch(RGTOKENID tokenid, CRgString::const_iterator citbegin, CRgString::const_iterator citend,
		DWORD dwOffset, const CRgMatch& actualMatch);

	virtual void OnMatchStart();
	virtual void OnMatchEnd();

	virtual void OnChangeState(const CRgState* pOldState, const CRgState* pNewState,
		CRgString::const_iterator citbegin, CRgString::const_iterator citend);
	
// protected access	
	const CRgStateMap& GetStateMap() const;
	CRgStateMap& GetStateMapRef();

	const CRgState* GetStartState() const;
	CRgState* GetStartStateRef();
	
	const CRgListenList& GetListenerList()	const;
	CRgListenList& GetListenerListRef();

	const CRgSavePosMap& GetSaveMap()	const;
	CRgSavePosMap& GetSaveMapRef();


// data
	// state map
	CRgStateMap	m_stateMap;

	// data
	CRgState* m_pStartState;

	// listeners
	CRgListenList	m_listenList;

	// saved positions
	CRgSavePosMap	m_saveMap;

	// the saved position that is to be used
	PosHolder	m_posToUse;
};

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

#endif //__RG_PROCESS_H__
