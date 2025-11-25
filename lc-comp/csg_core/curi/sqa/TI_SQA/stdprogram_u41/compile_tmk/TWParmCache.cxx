 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TWParmCache.cxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:37
        PREVIOUS DELTA  : 08/09/06 23:01:17
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TWParmCache.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TWParmCache.cxx                  ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  msh   1.1     08/09/06    Move from TWPDLDatalogPatternFail &  ***/
/***                            fix virtual call from destructor bug.***/
/***                                                                 ***/
/***********************************************************************/


//******************************************************************************
//
//  Module : TWParmCache.cxx
//  Purpose: Log object implementations of TWParameter
//
//******************************************************************************


#include "TWParmCache.hxx"
#include "TWPDLexterns.hxx"



////////////////////////////////////////////////////////////////////////////////
// TW_ParmCache - Implements TWParameter for Log object
////////////////////////////////////////////////////////////////////////////////


TW_ParmCache::TW_ParmCache(const char* data_rec_name, const char* err_intro, ostream& err_stream) :
	TWParameter(err_intro, err_stream), _site(1), _data_type(TWNominalData)
{
	error_intro("ERROR: TW_ParmCache: ");
	TWPDLCntl = new evc_Log(const_cast<char*>(TWPDLControlName), TRUE); // control record (poor design forces const_cast)
	if (!TWPDLCntl) { error() << "Failed to get control Log pointer\n"; }
	TWPDLData = new evc_Log(const_cast<char*>(data_rec_name),    TRUE); // data record (poor design forces const_cast)
	if (!TWPDLCntl) { error() << "Failed to get data Log pointer\n"; }
}


void TW_ParmCache::process_parameter()
{
	// current implementation places data in Log object
	if (!LogData(TWPDLData, parm_name(), parm_body(), static_cast<int>(_data_type), NULL, _site))
	{	error() << "LogData failed for parm " << parm_name() << "\n";
	}
}


bool TW_ParmCache::is_ready() const
{
	if (!TWPDLData) { return false; }
    // If columns are built, record is ready for use
	return (TWPDLData->GetMaxColumnIndex() >= evLogDataValue);
}


bool TW_ParmCache::is_enabled(int data_type) const
{
	if (!is_ready() || !TWPDLCntl) { return false; }
	int flag = atoi(EV_NS(TWPDLCntl->GetValue(evLogDataValue, (data_type + DATA_OK_REC_OFFSET))));
	DBG_VAL(flag);
	return (flag == 1);
}


void TW_ParmCache::dump(ostream& ost, int indent) const
{
	DUMP_BEGIN(ost, indent, "TW_ParmCache");
	DUMP_HEX(TWPDLCntl);
	DUMP_HEX(TWPDLData);
	DUMP(_site);
	DUMP(_data_type);
	TWParameter::dump(ost, indent+1);
	DUMP_END();
}



////////////////////////////////////////////////////////////////////////////////
// TW_P_ParmCache - Implements TWParameter for Log object for P messages
////////////////////////////////////////////////////////////////////////////////


void TW_P_ParmCache::process_parameter()
{
	// current implementation places data in Log object
	if (!AddData(log_obj(), parm_name(), parm_body(), static_cast<int>(data_type()), NULL))
	{	error() << "AddData failed for parm " << parm_name() << "\n";
	}
}

void TW_P_ParmCache::dump(ostream& ost, int indent) const
{
	DUMP_BEGIN(ost, indent, what());
	TW_ParmCache::dump(ost, indent+1);
	DUMP_END();
}





