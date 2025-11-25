 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TWMessage.cxx                
        VERSION NO.     : 1.3
        FILE CREATED    : 11/29/12 14:31:36
        PREVIOUS DELTA  : 08/20/07 22:44:09
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TWMessage.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TWMessage.cxx                    ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  msh   1.0     04/21/05    Original                             ***/
/***  dvo   1.1     07/27/05    Release to SCCS at TI                ***/
/***  msh   1.2     08/09/06    Fix virtual function call bug        ***/
/***  msh   1.3     08/20/07    Fix to send value in each partial    ***/
/***                            message                              ***/
/***                                                                 ***/
/***********************************************************************/


//******************************************************************************
//
//  Purpose: Message building utility classes for TestWare
//
//******************************************************************************

#include "TWMessage.hxx"
#include "debug_goodies.hxx"



////////////////////////////////////////////////////////////////////////////////
// TWMessageBase
//
// Abstract class providing basic house-keeping functionality to TWMessage
// classes.
//
// Implements some of the TWMessage virtual functions.
//
// As an abstract class this class is uninstantiatable.
//
////////////////////////////////////////////////////////////////////////////////

// set and error state print introducer to log_stream and return ref to stream for message
ostream& TWMessageBase::error()
{	_error = true;
	return log_stream() << _error_intro;
}

// dump all internal variables to stream for debuging
void TWMessageBase::dump(ostream& ost, int indent) const
{
	DUMP_BEGIN(ost, indent, "TWMessageBase");
	DUMP_STR(this->what());
	DUMP_STR(_error_intro.c_str());
	DUMP_BOOL(_error);
	DUMP_HEX(_log_stream);
	DUMP_END();
}



////////////////////////////////////////////////////////////////////////////////
// TWParameter
//
// Base class for building/processing TestWare parameters
//
////////////////////////////////////////////////////////////////////////////////

// add data to body of parameter (value portion)
TWParameter& TWParameter::append(const char* data, size_t length)
{	
	DBG_FUNC2("TWParameter::append", data, length);
	if (body_size() + length > body_capacity())
	{	// break up into multiple parameters
		if (length > body_capacity())
		{	// the piece of data that we are appending alone exceeds the body limit
			// this could be handled with a loop or recursive call but for now its truncated!!
			error() << "Data length " << length << " exceeds max body capacity " << body_capacity() << "\n";
			length = body_capacity(); // truncate
		}
		++_multi_part_parm_count;	// multi-part count will be appended to next parm_name
		parm();	// flush/process previous and start a new parameter
	}
	// if first append to new parm then add the appropriate framing/value-intro data
	if (_parm_body.empty())
	{	if (!_frame_opn.empty())        { _parm_body << _frame_opn; }
		if (!_value_prefix.empty())     { _parm_body << _value_prefix; }
		if (!_value_prefix_sep.empty()) { _parm_body << _value_prefix_sep; }
	}
	_parm_body.append(data, length);
	return *this;
}

// flush/process previous and start a new parameter
TWParameter& TWParameter::parm()
{
	parm_end();
	_parm_name_full.erase() << _parm_prefix << _parm_name;
	if (_multi_part_parm_count > 0) { _parm_name_full << "_" << _multi_part_parm_count; }
	_parm_body.erase();
	if (_parm_name_full.size() > MAX_PARM_NAME_SIZE)
	{	// the piece of data that we are appending alone exceeds the max length
		size_t len = _parm_name_full.size();
		_parm_name_full.shrinktext(MAX_PARM_NAME_SIZE);
		error() << "Parm name length " << len << " exceeds max length " << MAX_PARM_NAME_SIZE <<
			"\n\tShrinking parm name to " << _parm_name_full.shrinktext(MAX_PARM_NAME_SIZE) << '\n';
	}
	return *this;
}

// flush/process previous and start a new parameter with given name
TWParameter& TWParameter::parm(const char* parm_name)
{
	DBG_FUNC1("TWParameter::parm", parm_name);
	_parm_name = parm_name;
	_multi_part_parm_count = 0;
	sep_size = 0;
	return parm();
}

// flush/process previous and start a new parameter with given name, value_prefix and value_prefix_separator
TWParameter& TWParameter::parm(const char* parm_name, const char* value_prefix, const char* value_prefix_sep)
{
	DBG_FUNC3("TWParameter::parm", parm_name, value_prefix, value_prefix_sep);
	_parm_name = parm_name;
	_value_prefix = value_prefix;
	_value_prefix_sep = value_prefix_sep;
	_multi_part_parm_count = 0;
	sep_size = 0;
	return parm();
}


TWParameter& TWParameter::parm(const char* parm_name, const char* value_prefix, char value_prefix_sep)
{
	DBG_FUNC3("TWParameter::parm", parm_name, value_prefix, value_prefix_sep);
	_parm_name = parm_name;
	_value_prefix = value_prefix;
	_value_prefix_sep = value_prefix_sep;
	_multi_part_parm_count = 0;
	sep_size = 0;
	return parm();
}


// flush/process/log previous parameter if it has body data
TWParameter& TWParameter::parm_flush(flush_type op)
{
	DBG_FUNC("TWParameter::parm_flush");
	if (op != flush_discard && !_parm_body.empty() && (op == flush_normal || !is_error()))
	{
		if (!_frame_cls.empty()) { _parm_body << _frame_cls; }
		if (enable_parm_log())
		{	print(log_stream());
		}
		DBG_MSG("parm_flush() calling process_parameter()");
		process_parameter();
	}
	_parm_body.erase();
	return *this;
}

// build a complete name/value pair string
zstr& TWParameter::parm_data()
{
	return addstr.erase() << parm_name() << "=" << parm_body();
}

// basic initialization
void TWParameter::init()
{
	_enable_parm_log = DBG(true) NDBG(false);
	_body_capacity = MAX_PARM_DATA_SIZE;
	_multi_part_parm_count = 0;
	sep_size = 0;
}

ostream& TWParameter::print(ostream& ost) const
{
	return log_stream() << _parm_name_full << "=" << _parm_body << "\n";
}

// this function should never be called. it may be called if a derived class
// fails to call parm_flush() in its destructor.
void TWParameter::process_parameter()
{
	const char* msg = "TWParameter::process_parameter() called - The derived class process_parameter() should be called instead.\n";
	log_stream() << msg;
	print(log_stream());
	assert(0 /* TWParameter::process_parameter() called */);
}

// debugging
void TWParameter::dump(ostream& ost, int indent) const
{
	DUMP_BEGIN(ost, indent, "TWParameter");
	DUMP_STR(_parm_prefix.c_str());
	DUMP_STR(_parm_name.c_str());
	DUMP_STR(_parm_name_full.c_str());
	DUMP_STR(_parm_body.c_str());
	DUMP_STR(_frame_opn.c_str());
	DUMP_STR(_frame_cls.c_str());
	DUMP_STR(addstr.c_str());
	DUMP_BOOL(_enable_parm_log);
	DUMP(_body_capacity);
	DUMP(_multi_part_parm_count);
	DUMP(sep_size);
	TWMessageBase::dump(ost, indent+1);
	DUMP_END();
}



