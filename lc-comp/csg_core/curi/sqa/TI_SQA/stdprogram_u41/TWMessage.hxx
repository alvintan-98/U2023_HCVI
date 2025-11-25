 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TWMessage.hxx                
        VERSION NO.     : 1.5
        FILE CREATED    : 11/29/12 14:31:36
        PREVIOUS DELTA  : 09/17/08 17:54:55
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TWMessage.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TWMessage.hxx                    ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  msh   1.0     04/21/05    Original                             ***/
/***  dvo   1.1     07/27/05    Release to SCCS at TI                ***/
/***  msh   1.2     08/09/06    Fix virtual fn call bug in destructor***/
/***  msh   1.3     08/20/07    Fix to send value in each partial    ***/
/***                            message                              ***/
/***  dvo   1.4     09/14/07    Change body_capacity to test for     ***/
/***                            input larger (not smaller) than MAX  ***/
/***  dvo   1.5     09/17/08    Change StrNullChk to EV_NS           ***/
/***                                                                 ***/
/***********************************************************************/


//******************************************************************************
//
//  Purpose: Message building utility classes for TestWare
//
//******************************************************************************

#include "zstr.hxx"
#include "ev_ns.hxx"
#include "debug_goodies.hxx"



////////////////////////////////////////////////////////////////////////////////
// TWMessageBase
//
// Abstract class implementing basic house-keeping functionality.
//
// Implements the TWMessageBase virtual functions.
//
// As an abstract class this class is uninstantiatable.
//
////////////////////////////////////////////////////////////////////////////////
class TWMessageBase
{
	public:
	enum
	{	MAX_PARM_DATA_SIZE = 240,
		MAX_PARM_NAME_SIZE = 25,
		MAX_MESSAGE_SIZE   = 4096
	};

	TWMessageBase(const char* err_intro = "ERROR: TWMessageBase: ", ostream& err_stream = cerr) :
		_error_intro(err_intro), _error(false), _log_stream(&err_stream)	{}
	virtual ~TWMessageBase()	{}
	
	// misc
	void		log_stream(ostream& strm)		{ _log_stream = &strm; } 	// set the log stream; default is cerr
	void		clear_error() 					{ _error = false; }
	void		error_intro(const char* intro)  { _error_intro = intro; }	// set the introducer for error messages
	// set and error state print introducer to log_stream and return ref to stream for message
	ostream&	error();

	// inspectors
	virtual const char* what()	const = 0;	// type name
	bool		is_error() 		const { return _error; }				// an error has occurred
	bool		is_ok() 		const { return !_error; }				// no error has occurred
	const char*	error_intro() 	const { return _error_intro.c_str(); }	// get the introducer for error messages
	ostream&	log_stream()	const { return *_log_stream; }			// get the log stream for status text messages (incl. errors)

	// print the object appropriately
	virtual ostream& print(ostream& ost) const = 0;

	// dump all internal variables to stream for debuging
	virtual void	dump(ostream& ost = cerr, int indent = 0) const;
	
	private:

	zstr		_error_intro;
	bool		_error;
	ostream*	_log_stream;
};


inline ostream& operator<<(ostream& ost, const TWMessageBase& tw)
{	return tw.print(ost);
}



////////////////////////////////////////////////////////////////////////////////
// TWParameter
//
// Base class for building/processing TestWare parameters
//
// Derivatives must ultimately override the following function(s):
//	    virtual void process_parameter();
//
// This class is uninstantiatable (see below)
//
// The process_parameter() function must be overridden. It is called when the
// parameter is finshed. This happens by explicitly calling parm_end(), but
// commonly it is implicitly done via parm(<parm name>) so that the user
// can simply create new parameters as needed, knowing that the previous one is
// automatically processed when a new one is created. When parm() is called the
// parameter name/value pair is made ready and accessable via parm_name() and
// parm_body(). The process_parameter() function is responsible for placing
// these in a complete message (with intervening equals sign) or placing them in
// a data structure for later processing or whatever is required in the derived
// class.
//
// The parm_data() function can be called to return a complete name/value pair
// string with the '='. It returns a reference to an internal string that is
// valid until the next append or << operation or the data is flushed.
//
// Normally, the class is used such that (multiple) parm(<parm name>) calls are
// made, followed by a call to parm_end() when the final parameter is complete.
// However, provision is made to do this implicitly when the object goes out of
// scope or is destroyed. This done by calling parm_flush() in the destructor in
// derived classes. However, there is a virtual call involved (read on).
//
// Derived classes should call parm_flush() in their destructors. If it is
// called with the op argument set to flush_normal or flush_no_error it may result
// in a call to the virtual function process_parameter() but with the virtual call
// disabled, thus calling the local implementation (if any).
//
// Normally, calling virtual functions in destructors is discouraged but it is
// allowed because it can be used with care. Difficulties arise because
// virtual functions called from destructors loose virtualization so that the
// 'local' implementation is called. If that happens to be pure virtual the
// program will abort with a message indicating a pure virtual function was
// called. In this class the process_parameter() virtual function is implemented
// with an assertion that will fire if the function is ever called. Since the
// destructor of this class calls parm_flush() & ultimately process_parameter()
// the assertion is a reminder that the derived class must call parm_flush() in
// its destructor or never go out of scope or be destroyed with unflushed data.
// That works for the first tier of inheritance; beyond that care must be taken
// lest the wrong process_parameter() (the one from the immediate base) is
// called. I wish I knew of a way that C++ provides to enforce a rule across
// inheritance hierarchies.
//
// Handles the parameter size restrictions and allows simple syntax using
// overloaded operator<<. Multi-part parmameters are automatically generated
// when the body (value) size exceeds the body_capacity. Multi-part parms are
// characterized by having "_<n>" appended to the parm_name where <n> is the
// multi-part count so that the first message has nothing appended, the next
// would have "_1" appended to the name, the next: "_2" and so on.
// If parm_names exceed the maxium allowed size an error is generated and the
// name is shrunk using zstr's shrinktext function.
//
// TestWare allows a number of parameters with their associated data to be
// grouped together. This is handled by derived classes by overloading the
// process_parameter() function. Otherwise this function can perform whatever
// operation is required.
////////////////////////////////////////////////////////////////////////////////
class TWParameter : public TWMessageBase
{
	public:

	enum
	{	FIXED_PARM_OVERHEAD = 1 + 3 // equals sign + multi-part id (_<nn>) up to 99
	};

	TWParameter(const char* err_intro = "ERROR: TWParameter: ", ostream& err_stream = cerr) :
		TWMessageBase(err_intro, err_stream)
	{ 	init();
	}
	virtual ~TWParameter()	{ parm_flush(); }
	
	// process any pending parameter/value; set a new parm name; start a new parm
	TWParameter& parm(const char* parm_name);

	// process any pending parameter/value; set a new parm name; start a new parm; specify a
	// value prefix and a following separator; typically for list-type messages such as:
	// patdef_stedef_lst=[<value prefix><sep><data1>,<data2>...]
	// ex: twp.parm("patdef_stedef_lst", "mytest", ':').frame('[', ']') << "pat1,pat2"; yields
	//     patdef_stedef_lst=[mytest:pat1,pat2;]
	// In multi-part messages the value_prefix and value_prefix_sep will appear at the beginning
	// of each message body (enclosed within framing characters, if specified). For example:
	//     patdef_stedef_lst_1=[mytest:pat99,pat100;]
	TWParameter& parm(const char* parm_name, const char* value_prefix, const char* value_prefix_sep);
	TWParameter& parm(const char* parm_name, const char* value_prefix, char value_prefix_sep = ':');

	// parm_flush() flags
	typedef int flush_type;
	static const flush_type flush_discard  = 0; // never call process_parameter(); discard any data
	static const flush_type flush_normal   = 1; // call process_parameter() if data ready
	static const flush_type flush_no_error = 2; // call process_parameter() if data ready & no error
	// parm_flush() will at least clear out the data buffer and parm name. Additionally,
	// depending on its op argument, it may first process any pending parm data.
	// The destructor calls parm_flush() using the default argument value of flush_discard.
	// log/process/flush previous parameter if it has body (value) data
	// Destructors of derived classes may call parm_flush() or parm_flush(flush_discard)
	// without concern. If a destructor calls parm_flush(flush_no_error) or parm_flush(flush_normal)
	// (or parm_end()) then it must be from the most derived destructor or the class that has
	// the intended variant of process_parameter(). Failure to follow these instructions could
	// result in an assertion or the wrong process_parameter() being called.
	TWParameter& parm_flush(flush_type op = flush_discard);
	// parm_end() causes any existing parm data to be processed. This is not
	// required when starting a new parm since parm(<parm name>) calls parm_end()
	// before creating a new parm. parm_end() and parm_flush(flush_normal) are synonymous.
	// It is normally called after the last parm is completed. If there was an error
	// parm_end() will still process the data. To avoid processing data when there has
	// been an error, call parm_flush(flush_no_error) instead.
	TWParameter& parm_end() { return parm_flush(flush_normal); }

	// prefix the parameter name; default is none
	TWParameter& parm_prefix(const char* prefix)	{ _parm_prefix = prefix; return *this; }
	// frame the opening and closing of the parameter body; default is none
	TWParameter& frame(const char* frame);
	TWParameter& frame(char frame);
	TWParameter& frame(const char* open, const char* close);
	TWParameter& frame(char open, char close);
	TWParameter& no_frame();
	// separator is inserted only if there is already body data so that on the first call
	// of a new parm it does nothing but record the body length. Subsequenct calls will
	// append the separator. This avoids adding redunant (and problematic) inital separators.
	// ex: tw.parm("try"); for (int i=1;i<=3;++i) { tw.separator(',') << s << i; } results in:
	// "try=s1,s2,s3" (note no comma before s1).
	TWParameter& separator(const char* sep, size_t n); // copy n chars of sep
	TWParameter& separator(const char* sep);
	TWParameter& separator(char sep);

	// add data to body of message
	TWParameter& append(const char* data, size_t length);

	// overloaded appends for building the message (normally use operator<<)
	TWParameter& append(const zstr& data)   { return append(data.c_str(), data.size()); }
	TWParameter& append(char data)	    	{ addstr = data; return append(); }
	TWParameter& append(const char* data)   { addstr = EV_NS(data); return append(); }
	TWParameter& append(int data) 		    { addstr = data; return append(); }
	TWParameter& append(long data)		    { addstr = data; return append(); }
	TWParameter& append(long long data)   	{ addstr = data; return append(); }
	TWParameter& append(unsigned int data)  { addstr = data; return append(); }
	TWParameter& append(unsigned long data) { addstr = data; return append(); }
	TWParameter& append(unsigned long long data) { addstr = data; return append(); }
	TWParameter& append(float data)	    	{ addstr = data; return append(); }
	TWParameter& append(double data)  	    { addstr = data; return append(); }

	TWParameter& operator <<(const zstr& s) { return append(s); }
	TWParameter& operator <<(char c)  	    { return append(c); }
	TWParameter& operator <<(const char* s) { return append(s); }
	TWParameter& operator <<(int v)		    { return append(v); }
	TWParameter& operator <<(long v)  	    { return append(v); }
	TWParameter& operator <<(long long v)   { return append(v); }
	TWParameter& operator <<(unsigned int v)  { return append(v); }
	TWParameter& operator <<(unsigned long v) { return append(v); }
	TWParameter& operator <<(unsigned long long v) { return append(v); }
	TWParameter& operator <<(float v) 	    { return append(v); }
	TWParameter& operator <<(double v)	    { return append(v); }

	// misc
	void		enable_parm_log(bool f)		{ _enable_parm_log = f; }	// enable logging each parm to log_stream
	// limit the size of the parm body (exceeding it results in multi-part messages)
	// cannot exceed MAX_PARM_DATA_SIZE
	void		body_capacity(size_t n)		{ _body_capacity = n > MAX_PARM_DATA_SIZE ? n : MAX_PARM_DATA_SIZE; }
	zstr& 		parm_data();	// return a complete name/value pair string
	zstr& 		body_data() 				{ return _parm_body; }
	// data value prefix (e.g. patdef_stedef_lst=[<value prefix><data1>,<data2>...])
	zstr&		value_prefix_data()	        { return _value_prefix; }
	void		multi_part_count(size_t n)	{ _multi_part_parm_count = n; } // if >0 parm_name has "_<n>" appended

	// inspectors
	virtual const char* what()	const { return "TWParameter"; }			// type name
	size_t  	body_size() 	const { return _parm_body.size(); } 	// size of parameter data (to right of =)
	size_t		body_capacity()	const { return _body_capacity; }		// max size of individual message parameter bodies
	bool		is_parm_data() 	const { return !_parm_body.empty(); } 	// true if there is some parm body (value) data
	const char* parm_prefix()	const { return _parm_prefix.c_str(); }		// parm_name prefix to build final value from user parm name
	const char* parm_name()		const { return _parm_name_full.c_str(); }	// parameter name including any prefix and multi-part count
	const char* parm_body()		const { return _parm_body.c_str(); }	// parameter body (value)
	const char* frame_opn() 	const { return _frame_opn.c_str(); }	// for framing a body opening
	const char* frame_cls() 	const { return _frame_cls.c_str(); } 	// for framing a body closing
	const char* value_prefix()	const { return _value_prefix.c_str(); } // value prefix to build final value string
	bool		enable_parm_log()	const { return _enable_parm_log; }	// parameters are logged to the log_stream
	size_t		multi_part_count()	const { return _multi_part_parm_count; } // used when overlong bodies are broken into several messages
	size_t		parm_overhead()	const;									// size of: prefix + parm_name + framing + equals sign + possible multi-part count
	size_t		parm_overhead_max()	const;								// size of: parm_name max TW length + framing + equals sign

	// print the object appropriately
	virtual ostream& print(ostream& ost) const;

	// dump all internal variables to stream for debuging
	virtual void	dump(ostream& ost = cerr, int indent = 0) const;
	
	// Override this function to make the class actually do something with the data.
	// It is called when the parameter is flushed; this version should never be called
	// and asserts if it is called, indicating that the derived class failed
	// to call its process_parameter (via parm_flush()) possibly by omiting a call to
	// parm_flush() in its destructor.
	virtual void process_parameter();

	private:

	// process any pending parameter/value; start a new parm; handle multi-part name
	TWParameter& parm();	// name should already be set
	TWParameter& append() 	{ return append(addstr.c_str(), addstr.size()); }
	void init();

	zstr	_parm_prefix;
	zstr	_parm_name;
	zstr	_parm_name_full;
	zstr	_parm_body;
	zstr	_frame_opn;
	zstr	_frame_cls;
	zstr	_value_prefix;
	zstr	_value_prefix_sep;
	zstr	addstr;
	bool	_enable_parm_log;
	size_t	_body_capacity;
	size_t	_multi_part_parm_count;
	size_t	sep_size;
};


// TWMessageParm inlines

// frame the opening and closing of the message body; default is none
inline TWParameter& TWParameter::frame(const char* frame)
{
	_frame_opn = frame;
	_frame_cls = frame;
	return *this;
}
inline TWParameter& TWParameter::frame(char frame)
{
	_frame_opn = frame;
	_frame_cls = frame;
	return *this;
}
inline TWParameter& TWParameter::frame(const char* open, const char* close)
{
	_frame_opn = open;
	_frame_cls = close;
	return *this;
}
inline TWParameter& TWParameter::frame(char open, char close)
{
	_frame_opn = open;
	_frame_cls = close;
	return *this;
}
inline TWParameter& TWParameter::no_frame()
{
	_frame_opn.erase();
	_frame_cls.erase();
	return *this;
}
inline TWParameter& TWParameter::separator(const char* sep, size_t n)
{
	if (sep_size == 0) { sep_size = _parm_body.size(); }
	else if (_parm_body.size() > sep_size) { _parm_body.append(sep, n); }
	return *this;
}
inline TWParameter& TWParameter::separator(const char* sep)
{
	if (sep_size == 0) { sep_size = _parm_body.size(); }
	else if (_parm_body.size() > sep_size) { _parm_body << sep; }
	return *this;
}
inline TWParameter& TWParameter::separator(char sep)
{
	if (sep_size == 0) { sep_size = _parm_body.size(); }
	else if (_parm_body.size() > sep_size) { _parm_body << sep; }
	return *this;
}

// size of: prefix + parm_name + framing + equals sign + possible multi-part count
inline size_t TWParameter::parm_overhead()	const
{
	return _parm_name_full.size() + _frame_opn.size() + _frame_cls.size() + FIXED_PARM_OVERHEAD;
}

// size of: parm_name max TW size + framing + equals sign
inline size_t TWParameter::parm_overhead_max()	const
{
	return MAX_PARM_NAME_SIZE + _frame_opn.size() + _frame_cls.size() + 1; // +1 for equals
}

