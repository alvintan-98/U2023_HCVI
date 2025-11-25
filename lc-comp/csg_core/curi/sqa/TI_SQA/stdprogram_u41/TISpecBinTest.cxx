 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TISpecBinTest.cxx                
        VERSION NO.     : 1.4
        FILE CREATED    : 11/29/12 14:31:36
        PREVIOUS DELTA  : 09/17/08 18:06:03
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TISpecBinTest.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TISpecBinTest.cxx                ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     05/08/05    First release of TISpecBinTest       ***/
/***  dvo   1.2     05/19/06    Update for Linux                     ***/
/***  dvo   1.3     01/12/08    Change IncCount to IncPerSiteCount   ***/
/***  dvo   1.4     09/17/08    Include std_globs.hxx for R15.2.0    ***/
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : TISpecBinTest.cxx
//  Purpose: Source file for TISpecBinTest
//
//  History:
//           2003-02-06 - Michael Holman
//               - Original (Beta) - some features not fully implemented.
//           2004-08-17 - Michael Holman
//               - Update for SC6.2; change a couple of functions to non-inline.
//******************************************************************************


#include "std_globs.hxx"
#include "debug_goodies.hxx"

#include "TISpecBinTest.hxx"
#include "TISpecBinTest.mid"

#include "EVO_Spec.hxx"
#include "EVO_Parameter.hxx"


const char STR_BINPARM_INTRO[] = "FailBin:";
const double NO_MIN_VAL = DBL_MIN;
const double NO_MAX_VAL = DBL_MAX;
const int	DEFAULT_FAIL_PORT_NUM = 1;

// error messages
const char NO_ACTIVE_FLOW[] 	= "No Active Flow";
const char NO_ACTIVE_BINMAP[] 	= "No Active BinMap";


char* new_str_buf(const char* s, size_t len = 0);
EVO_Bin* LookupBin(const char *name, const EVO_BinMap *bin_map = 0);



//------------------------------------------------------------------------------
char* new_str_buf(const char* s, size_t len)
{
	if (!s)
	{	DBG_MSG("NULL string");
		s = ""; len = 0;
	}
	else if (len == 0) { len = strlen(s); }
	char *buf = new char[len+1];
	strcpy(buf, s); // safe due to right-sized alloc
	return buf;
}



//------------------------------------------------------------------------------
// lookup a Bin by name in the specified BinMap or if 0 the active BinMap.
// Returns 0 if not found.
EVO_Bin* LookupBin(const char *name, const EVO_BinMap *bin_map)
{
	if (!name)
	{	DBG_MSG("name = NULL");
		return 0;
	}
	if (!bin_map)
	{	bin_map = static_cast<const EVO_BinMap*>(EV_CURTP->GetActiveBinMap());
		DBG_MSG("No active BinMap");
		return 0;
	}
	for (int index = 0; ; ++index)
	{	EVO_Bin *bin = bin_map->GetBin(index);
		if (!bin) { break; }
		const char *lookup_name = bin->GetName();
		if (lookup_name && (strcmp(name, lookup_name) == 0))
		{	return bin;
		}
	}
	DBG_MSG("Bin not found");
	return 0;
}



////////////////////////////////////////////////////////////////////////////////
// class BinParmTableEntry
// Stores bin parameter data for use in a BinParmTable.
////////////////////////////////////////////////////////////////////////////////
class BinParmTableEntry
{
public:
	BinParmTableEntry()
	{
		_parm_name = 0;
		_bin_name = 0;
		pex_meas = 0;
		_next = 0;
	}
	~BinParmTableEntry()
	{
		if (_parm_name) { delete [] _parm_name; _parm_name = 0; }
		if (_bin_name)  { delete [] _bin_name; _bin_name = 0; }
	}

	enum { CMP_PASS = 0, CMP_FAIL_MIN = -1, CMP_FAIL_MAX = 1, CMP_ERROR = 100 };

	boolean 	define(const EVO_Parameter *pparm, const char* bin_name, size_t bin_name_len);
	boolean 	is_fail(ev_SiteNumber sn) const;
	int 		compare(double value) const;
	const char* bin_name()  const { return _bin_name  ? _bin_name  : ""; }
	const char* parm_name() const { return _parm_name ? _parm_name : ""; }
	double		min() const { return _min; }
	double		max() const { return _max; }
	double		meas(ev_SiteNumber sn) const;
	BinParmTableEntry*	next() const { return _next; }
	void				next(BinParmTableEntry* p) { ASSERT(p != NULL); _next = p; }
	boolean 	is_valid() const { return _parm_name && _bin_name && pex_meas ? TRUE : FALSE; }

private:
	char				*_parm_name;
	const Expr			*pex_meas;
	double				_min;
	double				_max;
	char				*_bin_name;
	int 				sw_bin;
	BinParmTableEntry	*_next;
};


//------------------------------------------------------------------------------
boolean BinParmTableEntry::define(const EVO_Parameter *pparm, const char* bin_name, size_t bin_name_len)
{
	ASSERT(bin_name != NULL);
	_parm_name = new_str_buf(pparm->GetName());
	_bin_name = new_str_buf(bin_name, bin_name_len);
	Expr* pex;
	// get Min value
	pex = pparm->GetExpr(EVO_Parameter::MINIMUM);
	_min = pex ? pex->GetValue() : NO_MIN_VAL;
	// get Max value
	pex = pparm->GetExpr(EVO_Parameter::MAXIMUM);
	_max = pex ? pex->GetValue() : NO_MAX_VAL;
	// get/store Meas expression
	pex_meas = pparm->GetExpr(EVO_Parameter::MEASURED);

	DBG_MSG8("Defined Parm ", _parm_name, ", bin=", _bin_name, ", min=", min(), ", max=", max());
	return TRUE;
}


//------------------------------------------------------------------------------
double BinParmTableEntry::meas(ev_SiteNumber sn) const
{
	if (!is_valid() || !VERIFY(ValidSite(sn))) { return TR_NO_FLOAT; }
	return pex_meas->GetValue(sn);
}



//------------------------------------------------------------------------------
// returns true for fail and false for pass
boolean BinParmTableEntry::is_fail(ev_SiteNumber sn) const
{
	double value = meas(sn);
	if ((value >= min() && value <= max()) || value == TR_NO_FLOAT) return false;
	return true;
}



//------------------------------------------------------------------------------
int BinParmTableEntry::compare(double value) const
{
	if (value == TR_NO_FLOAT) return CMP_ERROR;
	if (value > max()) return CMP_FAIL_MAX;
	if (value < min()) return CMP_FAIL_MIN;
	return CMP_PASS;
}



////////////////////////////////////////////////////////////////////////////////
// class BinParmTable
// Table of binning parameters. Maintains a table of binning parameters.
// Each element in the list is a BinParmTableEntry object.
////////////////////////////////////////////////////////////////////////////////
class BinParmTable
{
public:
	BinParmTable();
	~BinParmTable()
	{	del_table();
	}

	boolean 			load_bin_spec(const EVO_Spec* pspec);
	boolean 			compare();
	ev_multi_int32		find_ports();
	boolean 			is_fail(ev_SiteNumber site = 1) { return current_parm()->is_fail(site); }
	void				add_parm(const EVO_Parameter* pparm, const char* bin_name, size_t bin_name_len);
	boolean 			next_parm();
	boolean 			first_parm();
	boolean 			last_parm() const;
	boolean 			valid_parm() const;
	int 	 			parm_count() const { return _parm_count; }
	BinParmTableEntry*	current_parm() { return _current_parm ? _current_parm : &dummy_parm; }
	const BinParmTableEntry*	current_parm() const { return _current_parm ? _current_parm : &dummy_parm; }
	double  			meas_val(ev_SiteNumber site = 1) const;
	double				min_val() const;
	double				max_val() const;
	const char* 		parm_name() const { return current_parm()->parm_name(); } // name of the current parameter
	const char* 		bin_name()  const { return current_parm()->bin_name(); }; // name of the bin associated with the current parameter
	void				del_table();
	const EVO_Bin*		bin(ev_SiteNumber site = 1) 	{ ASSERT(ValidSite(site)); return site_bin[site]; }
	int					port(ev_SiteNumber site = 1)	{ ASSERT(ValidSite(site)); return port_num[site]; }
	void	 			set_bin_directly(boolean f) 	{ _set_bin_directly = f; }
	boolean 			set_bin_directly()	const		{ return _set_bin_directly; }
	void 				default_fail_port(int port)		{ _default_fail_port = port; }
	int 				default_fail_port() const		{ return _default_fail_port; }
private:
	BinParmTableEntry*	new_parm();
	boolean				del_head();
	void				error(const char* err_msg);

	BinParmTableEntry	*head_parm;
	BinParmTableEntry	*tail_parm;
	BinParmTableEntry	*_current_parm;
	int 				_parm_count;
	BinParmTableEntry	dummy_parm;
	const EVO_Bin 		*site_bin[ev_MaxSite+1];
	int 		 		port_num[ev_MaxSite+1];
	size_t				bin_parm_intro_length;
	boolean 			_set_bin_directly;
	int 				_default_fail_port;
};



//------------------------------------------------------------------------------
BinParmTable::BinParmTable()
{	head_parm = 0;
	_parm_count = 0;
	_current_parm = &dummy_parm;
	tail_parm = _current_parm;
	bin_parm_intro_length = strlen(STR_BINPARM_INTRO);
	set_bin_directly(false);
	default_fail_port(DEFAULT_FAIL_PORT_NUM);
}



//------------------------------------------------------------------------------
// parameter table iterators
boolean BinParmTable::next_parm()
{
	if (_current_parm && _current_parm->next())
	{	_current_parm = _current_parm->next();
		return TRUE;
	}
	_current_parm = &dummy_parm;
	return FALSE;
}

boolean BinParmTable::first_parm()
{
	if (!head_parm)
	{	_current_parm = &dummy_parm;
		return FALSE;
	}
	_current_parm = head_parm;
	return TRUE;
}

inline boolean BinParmTable::last_parm() const
{
	return current_parm()->next() ? FALSE : TRUE;
}

inline boolean BinParmTable::valid_parm() const
{
	return current_parm()->is_valid();
}

// end iterators


//------------------------------------------------------------------------------
void BinParmTable::error(const char* err_msg)
{
	cerr << "ERROR: " << err_msg << endl;
}



//------------------------------------------------------------------------------
inline void BinParmTable::add_parm(const EVO_Parameter* pparm, const char* bin_name, size_t bin_name_len)
{
	new_parm()->define(pparm, bin_name, bin_name_len);
}



//------------------------------------------------------------------------------
BinParmTableEntry* BinParmTable::new_parm()
{
	_current_parm = new BinParmTableEntry;
	tail_parm->next(_current_parm);
	tail_parm = _current_parm;
	if (!head_parm) { head_parm = _current_parm; }
	++_parm_count;
	return _current_parm;
}



//------------------------------------------------------------------------------
void BinParmTable::del_table()
{
	DBG_FUNC("BinParmTable::del_table");
	while (del_head()) {}
	head_parm = 0;
	_current_parm = &dummy_parm;
	ASSERT(_parm_count == 0);
}



//------------------------------------------------------------------------------
boolean BinParmTable::del_head()
{
	if (head_parm)
	{	_current_parm = head_parm->next();
		delete head_parm;
		head_parm = _current_parm;
		--_parm_count;
		return true;
	}
	return false;
}



//------------------------------------------------------------------------------
// parameter data routines
inline double BinParmTable::meas_val(ev_SiteNumber site) const
{
	return current_parm()->meas(site);
}

inline double BinParmTable::min_val() const
{
	return current_parm()->min();
}

inline double BinParmTable::max_val() const
{
	return current_parm()->max();
}



//------------------------------------------------------------------------------
boolean BinParmTable::load_bin_spec(const EVO_Spec* pspec)
{
	DBG_FUNC1("BinParmTable::load_bin_spec", pspec ? pspec->GetName() : "NULL");
	ASSERT(pspec != NULL);

	const char *bin_name;

	// loop through the parameters loding info from those that are configured for binning
	int spec_parm_count = pspec->NumberOfParameters();
	DBG_VAL(spec_parm_count);
	for (int spec_parm_index = 0; spec_parm_index < spec_parm_count; ++spec_parm_index)
	{	// get parameter
		EVO_Parameter* pparm = pspec->GetParameter(spec_parm_index); // may return NULL
		DBGV_MSG4("spec_parm_index=", spec_parm_index, "; parm=", (pparm ? pparm->GetName() : "NULL"));
		if (pparm)
		{
			// check for comment of the right form indicating its a binning paramter
			const char* comment = pparm->GetComment(); // function inherited from public BaseSymbol
			if (!comment || *comment == '\0') { continue; }
			comment = strstr(comment, STR_BINPARM_INTRO);
			if (!comment) { continue; }
			// get the bin name from the comment field
			bin_name = comment + bin_parm_intro_length; // skip past the intro string
			while (isspace(*bin_name)) { ++bin_name; } // skip white space
			// trim any trailing garbage from the bin name
			const char *s = bin_name;
			while (isalnum(*s) || *s == '_') { ++s; }
			size_t bin_name_len = s - bin_name;
			// store the data
			add_parm(pparm, bin_name, bin_name_len);
		}
	} // for
	DBG_VAL(parm_count());
	DBG_VAL(head_parm->is_valid());
	DBG_VAL(tail_parm->is_valid());

	return true;
}



//------------------------------------------------------------------------------
boolean BinParmTable::compare()
{
	DBG_FUNC("BinParmTable::compare");
    EVO_Flow *flow = static_cast<EVO_Flow*>(EV_CURTP->GetActiveNewFlow());
    if (!flow)
    {	error(NO_ACTIVE_FLOW);
		return false;
	}
	const EVO_BinMap *bin_map = static_cast<const EVO_BinMap*>(EV_CURTP->GetActiveBinMap());
	if (!bin_map)
    {	error(NO_ACTIVE_BINMAP);
		return false;
	}


	// init the bin pointer array
	int site;
	for (site = 1; site <= ev_MaxSite; ++site)
	{	site_bin[site] = 0;
	}
	ev_SiteInfo site_info = EV_CURTP->GetSelectedSites();
	// loop through the parameters and compare Meas to Min and Max
	for (first_parm(); valid_parm(); next_parm())
	{
		int site_index = 0;
		if (site_info.NumberOfSites() <= 0) { break; }

		for (site = site_info.NextSite(site_index); ValidSite(site); site = site_info.NextSite(site_index))
		{
			DBG_MSG9(parm_name(), ", bin=", bin_name(), ", meas=", meas_val(site), ", min=", min_val(), ", max=", max_val());
			if (site_bin[site]) { continue; } // skip if already binned
			if (is_fail(site))
			{
				DBG_MSG6("Site ", site, " fails ", parm_name(), " bin ", bin_name());
				EVO_Bin *bin = LookupBin(bin_name(), bin_map);
				if (bin)
				{	site_bin[site] = bin;
					if (set_bin_directly())
					{	DBG_FUNC2("flow->PutBin", bin_name(), site);
						flow->PutBin(bin, site);
						bin->IncPerSiteCount(site);
					}
					site_info.RemoveSite(site); // site done; remove from our local site info rec!!! does not work like it should
				}
			}
		}
	}
	return true;
}



//------------------------------------------------------------------------------
ev_multi_int32 BinParmTable::find_ports()
{
	DBG_FUNC("BinParmTable::find_ports");
	ev_multi_int32 site_ports(0);
    ev_SiteIterator Sites(&EV_CURTP->GetSelectedSites());
	for (Sites.Start(); !Sites.Done(); Sites.Next())
	{
		if (!bin(Sites.Site())) { continue; }
		const char* site_bin_name = bin(Sites.Site())->GetName();
		if (site_bin_name)
		{
			int bin_port = default_fail_port();
			// search though ports to see if we are connected in the flow to the failing bin
			DBG_MSG4("searching ports; site=", Sites.Site(), "; bin=", site_bin_name);
			EVO_FlowNode *pnode2, *pnode = EV_CURTP->GetActiveEVOFlowNode();
			if (pnode)
			{
				DBG_STR(pnode->GetExecuteObjName());
			    int connected_ports = pnode->NumOfChildren();
				for (int port = 0; connected_ports > 0; ++port)
				{
					pnode2 = pnode->GetChild(port); // Object + n
					if (!pnode2) { break; }
#ifdef NEVER // alternate method for finding port connections; also works
    				int state = pnode->GetNextStateByPort(port);
					if (state < 0) { break; }
		    		pnode2 = pnode->GetFlowNode(state);
					if (!pnode2) { break; }
#endif // NEVER
					const char *obj_name = pnode2->GetExecuteObjName();
					DBG_MSG4("port=", port, "; name=", obj_name);
					if (obj_name && (strcmp(obj_name, site_bin_name) == 0))
					{	// set the port to take the flow to the appropriate bin
						DBG_MSG("matched bin");
						bin_port = port;
						break;
					}
				}
			} // if pnode
			site_ports[Sites.Site()] = bin_port;
		} // if site_bin_name
	} // for sites
	return site_ports;
} // SpecBin::Execute



////////////////////////////////////////////////////////////////////////////////
// Test Method routines
////////////////////////////////////////////////////////////////////////////////


//------------------------------------------------------------------------------
ev_multi_int32 TISpecBinTest::Execute()
{
	DBG_FUNC("TISpecBinTest::Execute");



	// set the port expressions
	EVO_Test* test = static_cast<EVO_Test*>(EV_CURTP->GetActiveTest());
	if (!test)
	{	cerr << "ERROR: No Active Test!!!" << endl;
		return ev_multi_int32(0);
	}
	DBG_STR(test->GetName());

EVO_FlowNode *pnode = EV_CURTP->GetActiveEVOFlowNode();
DBG_STR(pnode->GetName());
const Expr* pex_port_sel = pnode->GetPortSelectExpr();
DBG_STR(pex_port_sel->GetString());
char port_select[200];
sprintf(port_select, "%s.Port_number", test->GetName());
pnode->SetPortSelect(port_select);




    int num_port_expr = test->GetNumOfPortExprs();
	DBG_VAL(num_port_expr);
    int max_port_expr = test->PortLargestDefined();
	DBG_VAL(max_port_expr);
	for (int port_num = 0; port_num < 30; ++port_num)
	{
    	Expr *pex = test->GetPortPtr(port_num);
		if (!pex)
		{	pex = test->AllocPort(port_num);
			if (!pex)
			{	cerr << "ERROR: Cannot allocate expression!!!" << endl;
				return ev_multi_int32(0);
			}
		}
		const char STR_PORT_EXPR__d[] = ".Port_number = %d";
		const size_t DEC_INT_SIZE = 20;	// allow for 64 bit int in decimal
		char expr_str[sizeof(STR_PORT_EXPR__d)+DEC_INT_SIZE+1]; // allocate a safe-sized buffer
		int written = sprintf(expr_str, STR_PORT_EXPR__d, port_num);
		ASSERT(written < sizeof(expr_str));
		pex->Change(expr_str);
	}
    num_port_expr = test->GetNumOfPortExprs();
	DBG_VAL(num_port_expr);





	if (!Specification)
	{	cerr << "ERROR: No spec!!!\n";
		return ev_multi_int32(0);
	}
	EVO_Spec *pspec = static_cast<EVO_Spec*>(Specification);
	DBG_STR(pspec->GetName());

	BinParmTable bintab;
	bintab.set_bin_directly(Set_bin_directly);
	if (!bintab.load_bin_spec(pspec))
	{	cerr << "ERROR: load_bin_spec failed!!!\n";
		return ev_multi_int32(0);
	}

	// compare Meas to Min and Max for binning parameters
	bintab.compare();

	// set the port number
	Port_number = bintab.find_ports();
	return Port_number;
} // TISpecBinTest::Execute 



//------------------------------------------------------------------------------
void TISpecBinTest::MakeReady( EVt_MethodStages /*stage*/ )
{
	DBG_FUNC("TISpecBinTest::MakeReady");
	EVO_Test* test = static_cast<EVO_Test*>(EV_CURTP->GetActiveTest());
	if (!test)
	{	cerr << "ERROR: No Active Test!!!" << endl;
		return;
	}
	DBG_STR(test->GetName());
    int num_port_expr = test->GetNumOfPortExprs();
	DBG_VAL(num_port_expr);
	for (int port_num = 0; port_num < 30; ++port_num)
	{
    	Expr *pex = test->GetPortPtr(port_num);
		if (!pex)
		{	pex = test->AllocPort(port_num);
			if (!pex)
			{	cerr << "ERROR: Cannot allocate expression!!!" << endl;
				return;
			}
		}
		const char STR_PORT_EXPR__d[] = ".Port_number = %d";
		const size_t DEC_INT_SIZE = 20;	// allow for 64 bit int in decimal
		char expr_str[sizeof(STR_PORT_EXPR__d)+DEC_INT_SIZE+1]; // allocate a safe-sized buffer
		int written = sprintf(expr_str, STR_PORT_EXPR__d, port_num);
		ASSERT(written < sizeof(expr_str));
		pex->Change(expr_str);
	}
    num_port_expr = test->GetNumOfPortExprs();
	DBG_VAL(num_port_expr);
} // TISpecBinTest::MakeReady 

//------------------------------------------------------------------------------
void TISpecBinTest::StartUp()
{
	DBG_FUNC("TISpecBinTest::StartUp");
} // TISpecBinTest::StartUp 

//------------------------------------------------------------------------------
boolean TISpecBinTest::ParamCheck()
{
	DBG_FUNC("TISpecBinTest::ParamCheck");
	return TRUE;
} // TISpecBinTest::ParamCheck 

//------------------------------------------------------------------------------
void TISpecBinTest::Reset()
{
	DBG_FUNC("TISpecBinTest::Reset");
} // TISpecBinTest::Reset 

//------------------------------------------------------------------------------
void TISpecBinTest::Release()
{
	DBG_FUNC("TISpecBinTest::Release");
} // TISpecBinTest::Release 

//------------------------------------------------------------------------------
void TISpecBinTest::Help()
{
	DBG_FUNC("TISpecBinTest::Help");
} // TISpecBinTest::Help 

//------------------------------------------------------------------------------
void TISpecBinTest::ProgramLoad()
{
	DBG_FUNC("TISpecBinTest::ProgramLoad");
} // TISpecBinTest::ProgramLoad 

//------------------------------------------------------------------------------
void TISpecBinTest::ProgramUnLoad()
{
	DBG_FUNC("TISpecBinTest::ProgramUnLoad");
} // TISpecBinTest::ProgramUnLoad 

//------------------------------------------------------------------------------
void TISpecBinTest::ProcessStart()
{
	DBG_FUNC("TISpecBinTest::ProcessStart");
} // TISpecBinTest::ProcessStart 

//------------------------------------------------------------------------------
void TISpecBinTest::ProcessEnd()
{
	DBG_FUNC("TISpecBinTest::ProcessEnd");
} // TISpecBinTest::ProcessEnd 

//------------------------------------------------------------------------------
void TISpecBinTest::ResetRecover()
{
	DBG_FUNC("TISpecBinTest::ResetRecover");
} // TISpecBinTest::ResetRecover 

//------------------------------------------------------------------------------
const char* TISpecBinTest::CompileDate()
{
   return( __DATE__ " " __TIME__ );
} // TISpecBinTest::CompileDate 

