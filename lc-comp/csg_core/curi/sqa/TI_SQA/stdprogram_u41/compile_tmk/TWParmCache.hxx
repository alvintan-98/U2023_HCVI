 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TWParmCache.hxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:37
        PREVIOUS DELTA  : 08/09/06 23:01:17
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TWParmCache.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TWParmCache.hxx                  ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  msh   1.1     08/09/06    Move from TWPDLDatalogPatternFail &  ***/
/***                            fix virtual call from destructor bug.***/
/***                                                                 ***/
/***********************************************************************/


//******************************************************************************
//
//  Module : TWParmCache.hxx
//  Purpose: Log object implementations of TWParameter
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "TWMessage.hxx"
#include <evc_Objects.hxx>
#include "TWPDLGlobals.hxx"



////////////////////////////////////////////////////////////////////////////////
// TW_ParmCache - Implements TWParameter for Log object
////////////////////////////////////////////////////////////////////////////////
class TW_ParmCache : public TWParameter
{
	public:
	enum
	{	DATA_OK_REC_OFFSET = lastTWDataType // offset to enable ("OK") flag area in control log object
	};
	
	TW_ParmCache(const char* data_rec_name, const char* err_intro = "ERROR: TW_ParmCache: ", ostream& err_stream = cerr);
	virtual ~TW_ParmCache()
	{
		parm_flush();
		delete TWPDLCntl;
		delete TWPDLData;
	}

	bool		is_enabled(int type)	const;
	bool		is_ready()	const;
	void		site(int n) 				{ _site = n; }
	int 		site()  	const			{ return _site; }
	void		data_type(int type)			{ _data_type = type; }
	int 	 	data_type() const			{ return _data_type; }
	evc_Log*	log_obj()					{ return TWPDLData; }

	virtual const char* what()	const 		{ return "TW_ParmCache"; }	// type name
	virtual void    process_parameter();	// the overriden pure virtual function
	virtual void    dump(ostream& ost = cerr, int indent = 0) const;

	private:
	evc_Log 	*TWPDLCntl;
	evc_Log 	*TWPDLData;
	int 	 	_site;
	int 	 	_data_type;
};



////////////////////////////////////////////////////////////////////////////////
// TW_P_ParmCache - Implements TWParameter for Log object
////////////////////////////////////////////////////////////////////////////////
class TW_P_ParmCache : public TW_ParmCache
{
	public:
	
	TW_P_ParmCache(const char* data_rec_name, const char* err_intro = "ERROR: TW_P_ParmCache: ", ostream& err_stream = cerr) :
		TW_ParmCache(data_rec_name, err_intro, err_stream)
	{}
	virtual ~TW_P_ParmCache() { parm_flush(); }

	virtual const char* what()	const 		{ return "TW_P_ParmCache"; }	// type name
	virtual void    process_parameter();	// the overriden virtual function
	virtual void    dump(ostream& ost = cerr, int indent = 0) const;
};







