/*****************************************************************************************

  Module : UserEnums.cxx
  Purpose: UserFunction file UserEnums
	Adds enVision enumerations from text files with the following format (white space,
	including tabs and newlines, is ignored as are comments):
		enum Name { ValA = 1, ValB, ValC = ValB + 5, ValD }
	NOTE: This userfunction does not pop the error tool all over the place. It just
	writes errors to stderr (dataviewer) and lets you know one time via error tool.
	Returns the number of enumerations added. The count will be negative if there was
	an error (i.e. at least one of the enumerations did not load). The function will
	not modify existing enums including those created by a previous call with the same
	file name argument.

  History:
	2000.06.29 - Michael Holman
		-Original
	2001.08.17 - Michael Holman
		-Added enum load at ProgramLoad and ProcessStart entry points. This is
		 controlled by environment variables with enum file path. Due to declaration
		 of these entry points as static, the entire guts of the function were moved
		 so a separate class (enum_loader).
		-Added support for simple math in value definition. Handles +,-,*,/ in strict
		 left to right order. Parentheses are not supported nor are normal precedence
		 rules.
		-Added support for referenceing a previous enum element by name in a value
		 definition (i.e. enum xyz { a,b=a }).
		-Improved error handling and syntax tolerance (was choking on un-matched end of
		 block comment).
		-Added run-time debug mode controlled by EV_DEBUG_MODE environment variable.
		-Various changes were made throughout the code to support the above changes.
	2008.08.07 - Michael Holman
		-Renamed from AddEnums to UserEnums to avoid name conflict with earlier version in
		 customer codebase.
		-Update for latest compilers/Linux.
	2009.02.24 - Michael Holman
		-Place into build.
		-Added search for default file "UserEnums.evo" if no file specified during execute.
		-Reports all errors in the error tool now, but ccumulates them so that there is
		 only one error message per file load even if there are multiple errors.
		 program-load and process-start. The GetAioDefaultPath is used which evaluates
		 differently at those entry points.
		 Note: at ProgramLoad  GetAioDefaultPath() is dir where program is located
		       at ProcessStart GetAioDefaultPath() is dir where launcher started

 *****************************************************************************************/

#include <std_globs.hxx>
#include "UserEnums.hxx"
#include "UserEnums.mid"
#include <sstream>
using std::string;
using std::ostringstream;
using std::endl;


#if defined	(DEBUG) && !defined (DBG)
//	DBG executes statement within () when DEBUG is defined
#	define DBG(tokens)			tokens
#else
#	define DBG(tokens)
#endif
#define DBGMSG cerr << "------DEBUG----- " 


#define ASSERT(exp)		_Assert_((exp), "(" #exp ")", __FILE__, __LINE__)
inline void _Assert_(bool exp, const char* expstr, const char* file, int line)
{	EV_ASSERT3(exp, "Assertion: \"%s\" failed in %s at %d", expstr, file, line);
}

static const char *MSG_HELP =
"\n\nUserEnums enumeration syntax (white space ignored & may include newlines or tabs):\n"
"\tenum <name> { <identifier> [= <identifier> [+-*/] <idendifier>,... <identifier>[,] }[;]\n"
"Example:\n"
"\tenum MyEnum\n"
"\t{   first = 1,\n"
"\t    second,\n"
"\t    fourth = first + 3\n"
"\t};\n"
"Brackets indicate optional (or tolerated) syntax. Block comments (/* */)\n"
"and end line comments (//) are supported. Identifiers can contain only letters\n"
"and numbers and the underscore and must begin with a letter or underscore.\n\n";

static const char STR_ENUM_FILE_ENVVAR_NAME[]           = "EV_USER_ENUMS_FILE";
static const char STR_ENUM_FILE_PROCSTART_ENVVAR_NAME[] = "EV_USER_ENUMS_FILE_PROCSTART";
static const char STR_DEBUG_MODE_ENVVAR_NAME[]          = "EV_DEBUG_MODE";
static const char STR_USERFUNC_NAME[]                   = "UserEnums";
static const char STR_DEFAULT_ENUMS_FILE[]              = "UserEnums.evo";
static const int  ERROR_RTN_NONE_LOADED = -32768;


// static members
bool UserEnums::DebugMode = false;

static bool user_has_seen_help = false;


////////////////////////////////////////////////////////////////////////////////
// helper class to hold info until parsing is done
////////////////////////////////////////////////////////////////////////////////

// error macro so that we get the line number painlessly
#ifdef ERROR
#undef ERROR
#endif
#ifdef ERRORINTRO
#undef ERRORINTRO
#endif
#define ERRORINTRO	"\n***** ERROR: enum_elem_def: " << __FILE__ << " line: " << __LINE__ << " *****\n\t"
#define ERROR()	error() << ERRORINTRO

class enum_elem_def
{
public:
	enum_elem_def() { _name = 0; }
	~enum_elem_def()
	{	if (_name) { delete[] _name; }
	}
	void		name(const char* s)
	{	if (_name) { delete[] _name; }
		_name = new char[strlen(s)+1]; // add space for NUL
		strcpy(_name, s);
	}
	const char*	name() const	{ return _name ? _name : ""; }
	void		value(const char* s)
	{	_value = static_cast<int>(strtol(s, 0, 0));
	}
	void		value(int v)	{ _value = v; }
	int			value()	const 	{ return _value; }

private:
	char*		_name;
	int			_value;
};



////////////////////////////////////////////////////////////////////////////////
// helper class to hold enum definition
////////////////////////////////////////////////////////////////////////////////
class enum_elem_def_array
{
public:
	enum { MAX_ENUM_ELEMENTS = 500 };
	enum_elem_def_array()
	{	array = new enum_elem_def[MAX_ENUM_ELEMENTS]; 
		_name = 0;	// very bad if this does not come before reset()
		reset();
	}
	~enum_elem_def_array()
	{	if (_name) { delete[] _name; }
		if (array) { delete[] array; }
	}

	bool		name(const char* enum_name);
	const char*	name() const	{ return _name ? _name : ""; }

	// value for the next element added
	void		next_value(int v)	{ _value = v; }
	int 		next_value() const 	{ return _value; }

	// set value of the last element added (also sets the next_value to value + 1)
	void		value(int v)
	{	_value = v;
		if (elem_count > 0)
		{	array[elem_count-1].value(_value++);
		}
	}
	// get value of the last element added
	int 		value()	const
	{	return (elem_count > 0) ? array[elem_count-1].value() : 0;
	}

	// add element
	bool		add(const char* elem_name);
	bool		add(const char* elem_name, int v)
	{	value(v);
		return add(elem_name);
	}
	// array index of previously stored value within current enum
	int			lookup_index(const char* elem_name); // negative if not found
	// value via index of previously stored value within current enum
	int			lookup_value(int index);
	void		reset()
	{	elem_count = 0;
		_value = 0;
		clr_error();
		if (_name) { delete[] _name; _name = 0; }
	}
	bool 		is_error()	{ return _error; }
	void	 	clr_error()	{ _error = false; }
	string		error_text()	{ return errstrm.str(); }
	ostream&	print(ostream& os = cerr);

	// create the enumeration
	bool		accept(ev_ExprEnumType et);

private:
	ostringstream&		error() { _error = true; return errstrm; }
	char*			_name;
	int				_value;
	bool 			_error;
	int				elem_count;
	enum_elem_def	*array;
	ostringstream 	errstrm;
};


bool enum_elem_def_array::name(const char* enum_name)
{
	reset();
	_name = new char[strlen(enum_name)+2];	// MAGIC!! add space for ':' and NUL
	strcpy(_name, enum_name); // ':' is appended by accept
	return ev_EnumTypeLookup(_name) < 0 ? true : false;	// return false if it already exists
}

bool enum_elem_def_array::add(const char* elem_name)
{
	if (elem_count >= MAX_ENUM_ELEMENTS)
	{	ERROR() << "Too many elements creating enum \"" << name() << "\". Max is " << MAX_ENUM_ELEMENTS << endl;
		return false;
	}
	array[elem_count].name(elem_name);
	array[elem_count++].value(_value++);
}

int	enum_elem_def_array::lookup_index(const char* elem_name)
{
	for (int i = 0; i < elem_count; ++i)
	{	if (strcmp(array[i].name(), elem_name) == 0) { return i; }
	}
	return -1;
}

int	enum_elem_def_array::lookup_value(int index)
{
	ASSERT(index < MAX_ENUM_ELEMENTS);
	return array[index].value();
}

ostream& enum_elem_def_array::print(ostream& os)
{
	if (!_name) { return os; }
	os << "enum " << name() << "\n{\n";
	for (int i = 0; i < elem_count; ++i)
	{	os << '\t' << array[i].name() << " = " << array[i].value()
		   << ((i < elem_count-1) ? ",\n" : "\n");
	}
	return os << "}\n";
}

bool enum_elem_def_array::accept(ev_ExprEnumType et)
{
	if (!_name) { return false; }
	strcat(_name, ":");
	int enum_index = ev_EnumCreateType(name(), elem_count, et);
	if (enum_index < 0)
	{	ERROR() << "ev_EnumCreateType failed creating enum \"" << name() << "\"\n";
		reset();
		return false;
	}
	for (int i = 0; i < elem_count; i++)
	{	ev_EnumAddElement(enum_index, array[i].name(), array[i].value());
	}
	reset();
	return true;
}

// helper function
inline int string_to_integer(const char* value_str)
{	return static_cast<int>(strtol(value_str, 0, 0));
}



////////////////////////////////////////////////////////////////////////////////
// UserFunction routine executed when the function's expression is evaluated.
// Tolerates a comma on last element or semi-colon after closing brace.
////////////////////////////////////////////////////////////////////////////////

#ifdef ERROR
#undef ERROR
#endif
#ifdef FATAL
#undef FATAL
#endif
#ifdef ERRORINTRO
#undef ERRORINTRO
#endif
#define ERRORINTRO	"\n***** ERROR: enum_loader: " << __FILE__ << " line: " << __LINE__ << " *****\n\t"
#define ERROR() error() << ERRORINTRO
#define FATAL() fatal() << ERRORINTRO << "Fatal - Cannot continue processing this file!\n\t"

class enum_loader
{
public: 
	enum_loader();
	~enum_loader();
	
	enum
	{
		STATE_ENUM,
		STATE_NAME,
		STATE_OPENBRACE,
		STATE_ELEM,
		STATE_ELEMEND,
		STATE_VALUE,
		STATE_VALUEEND,
		STATE_NEXT,
		STATE_SKIP,
		STATE_ERROR
	};
	enum
	{
		BUF_SIZE = 2048
	};

	int 		load(const char* file_name);
	void	 	clr_error() { _error = false; _fatal = false; }
	bool 		is_error()  { return _error; }
	bool 		is_fatal()  { return _fatal; }
	void		debug(bool yn)		{ debug_mode = yn; }
	bool		debug()	const		{ return debug_mode; }
	string		error_text()		{ return errstrm.str(); }

private: 
	const char*	get_next_token(ifstream& input);
	bool		isname(const char *s);
	int			ishexnumber(const char *s);
	ostringstream&	error()		{ _error = true; return errstrm; }
	ostringstream&	fatal()		{ _error = true; _fatal = true; return errstrm; }

	const char* FileName;
	int			LineNum;
	char		*LineBuffer, *ParseBuffer, *ParseBufferEnd, *p;
	bool 		_error, _fatal;
	bool 		debug_mode;
	ostringstream errstrm;
}; // class enum_loader



////////////////////////////////////////////////////////////////////////////////
// enum_loader constructor/destructor
////////////////////////////////////////////////////////////////////////////////
enum_loader::enum_loader() 
{
	LineBuffer  = new char[BUF_SIZE];
	ParseBuffer = new char[BUF_SIZE];
	ParseBufferEnd = ParseBuffer + BUF_SIZE - 1;	// for bounds checks on parse buffer
	debug_mode = false;
}

enum_loader::~enum_loader() 
{
	delete[] LineBuffer;
	delete[] ParseBuffer;
}



////////////////////////////////////////////////////////////////////////////////
// The main enum_loader workhorse.
////////////////////////////////////////////////////////////////////////////////
int enum_loader::load(const char* file_name) 
{
	bool using_default_file = false;
	bool be_silent = false;
	if (!file_name || *file_name == '\0')
	{	file_name = STR_DEFAULT_ENUMS_FILE;
		using_default_file = true;
	}
	if (debug()) { cerr << "enum_loader::load(\"" << EV_NS(file_name) << "\")\n"; }
	clr_error();

	string file_name_buf;
	ifstream input;
	ASSERT(LineBuffer && ParseBuffer);
	*LineBuffer = '\0'; // init for get_next_token
	p = LineBuffer;
	
	while (isspace(*file_name)) { ++file_name; }
	FileName = file_name; // save a copy of name, as given, for error messages
	if ('/' != *file_name)
	{	// Relative Pathname
		// Note: at ProgramLoad  GetAioDefaultPath() is dir where program is located
		//       at ProcessStart GetAioDefaultPath() is dir where launcher started
		const char* path = EV_CURTP->GetAioDefaultPath();
		if (!path) { path = ""; }
		file_name_buf = path;
		file_name_buf += '/';
		while (*file_name == '.' || *file_name == '/') { ++file_name; }	// skip leading "./" (not strictly necessary)
		file_name_buf += file_name;  		// append filename
		file_name = file_name_buf.c_str();
	}
	input.open(file_name);
	if (!input)
	{	FATAL() << "Could not open file \"" << file_name << "\"\n";
		if (using_default_file) { be_silent = true; }
	}

	enum_elem_def_array	enums;
	int			enums_added = 0;
	int			last_processed_line = 0;
	int			state = STATE_ENUM;
	int			rval, index, sign;
	char		math_oper;
	const char*	errtxt = "???";
	LineNum = 0;
	while (!is_fatal())
	{
		const char *token = get_next_token(input);
		DBG( DBGMSG << "state=" << state << ", token=" << token << ".\n" );
		if (!input)
		{	if (state != STATE_ENUM)
			{	FATAL() << "Unexpected end of file processing enum object \"" << enums.name() << "\" in file \"" << FileName << "\" at line " << LineNum << endl;
			}
			break;
		}
		switch (state)
		{
			case STATE_ENUM:
				// start state - check for enum
				if (strcmp("enum", token) == 0) { state = STATE_NAME; }
				break;
			case STATE_NAME:
				// found enum - check for name else error
				if (isname(token))
				{	if (enums.name(token))
					{	state = STATE_OPENBRACE;
					}
					else
					{	state = STATE_SKIP; // enum already exists so skip it
					}
				}
				else { state = STATE_ERROR; errtxt = "Expecting enum name"; }
				break;
			case STATE_OPENBRACE:
				// found enum and name - check for '{' else error
				if ('{' == *token)		{ state = STATE_ELEM; }
				else					{ state = STATE_ERROR; errtxt = "Expecting '{'"; }
				break;
			case STATE_ELEM:
				// in enum list - check for next name or '}'
				if (isname(token))
				{	enums.add(token);
					state = STATE_ELEMEND;
				}
				else if ('}' == *token)	{ state = STATE_NEXT; }
				else					{ state = STATE_ERROR; errtxt = "Expecting name or '}'"; }
				break;
			case STATE_ELEMEND:
				// in enum list, found name - check for comma, equals, or close brace '}'
				if      (',' == *token)	{ state = STATE_ELEM; }
				else if ('=' == *token)	{ state = STATE_VALUE; sign = 1; }
				else if ('}' == *token)	{ state = STATE_NEXT; }
				else					{ state = STATE_ERROR; errtxt = "Expecting comma, equals or '}'"; }
				break;
			case STATE_VALUE:
				// in enum list, found name and equals, see if we have value
				math_oper = 0; // reset math operations for STATE_VALUEEND
				// handle sign operator
				if ('-' == *token) { sign = -1; }
				// handle a specified value
				else if (ishexnumber(token))
				{	enums.value(sign * string_to_integer(token));
					state = STATE_VALUEEND;
				}
				// handle case where one value is assigned the value of a previous one by name
				else if (isname(token))
				{
					if (strchr(token, ':'))
					{	// existing enum name in form of type:element
						int enum_index;
						int value = ev_EnumLookup(token, enum_index); // modifies enum_index
						enums.value(sign * value);
						state = STATE_VALUEEND;
					}
					else if ((index = enums.lookup_index(token)) >= 0)
					{	// previously defined element name within this enum
						enums.value(sign * enums.lookup_value(index));
						state = STATE_VALUEEND;
					}
					else { state = STATE_ERROR; errtxt = "Unrecognzed identifier"; }
				}
				else if ('+' == *token) {} // allow but ignore redundant leading '+' on numeric value
				else     { state = STATE_ERROR; errtxt = "Expecting numeric value"; }
				break;
			case STATE_VALUEEND:
				// in enum list, found name = value - look for math operator, comma or '}'
				// handle math if an operator has been previously found - simple (left to right) math
				if (math_oper)
				{
					int operand_r, value = enums.value();
					if (ishexnumber(token))
					{	operand_r = string_to_integer(token);
					}
					// handle case where one value is assigned the value of a previous one by name
					else if (isname(token))
					{	if ((index = enums.lookup_index(token)) >= 0)
						{	operand_r = enums.lookup_value(index);
						}
						else { state = STATE_ERROR; errtxt = "Unrecognzed identifier"; break; }
					}
					else { state = STATE_ERROR; errtxt = "Expecting numeric value"; break; }
					switch (math_oper)
					{	case '+': value += operand_r; break;
						case '-': value -= operand_r; break;
						case '*': value *= operand_r; break;
						case '/': value /= operand_r; break;
						default: break;
					}
					enums.value(value); // update the enum element value
					math_oper = 0; // reset math operations
				}
				// handle math operator
				else if ('+' == *token || '-' == *token || '*' == *token || '/' == *token)
				{	math_oper = *token;
				}
				else if (',' == *token)	{ state = STATE_ELEM; }
				else if ('}' == *token)	{ state = STATE_NEXT; }
				else                    { state = STATE_ERROR; errtxt = "Expecting math operator, comma or '}'"; }
				break;
			case STATE_SKIP:
				// bail out of this enum and move on
				if      ('}' == *token)	{ state = STATE_ENUM; }
				break;
			default:
				FATAL() << "State machine failure\n";
				tr_assert(0);
				break;
		}	// end switch
		if (STATE_NEXT == state)
		{	// found terminating '}' of enum list
			if (debug()) { enums.print(); }
			if (enums.accept(UserDefined))
			{	enums_added++;
			}
			state = STATE_ENUM;
		}
		else if (STATE_ERROR == state)
		{	ERROR() <<	"Error processing enum object \"" << enums.name() << "\" in file \"" << FileName << "\"\n"
				    << "\t" << errtxt << ": found \"" << token << "\"\n"
				    << "\tLast line processed was " << last_processed_line << ", error detected on line " << LineNum << endl;
			state = STATE_ENUM;
		}
		last_processed_line = LineNum;
		if (enums.is_error()) { error() << enums.error_text(); }
	} // end while token

	rval = enums_added;
	if (is_error() && !be_silent)
	{
		ostringstream msg;
		msg << STR_USERFUNC_NAME << " UserFunction had error(s)!\n"
		    << error_text()
		    << (user_has_seen_help ? "" : "\nDisplay help text in dataviewer? (Yes/No)\n");
		Severity err_sev = user_has_seen_help ? ERR_CONTINUE : ERR_YES_NO;
		int yn = tr_error_handler(
					err_sev,            // severity
					EV_SID_SPARE1,      // module
					ERR_TR,             // error_type
					"!ERROR_1_STR",     // err_str (lookup in err txt file)
					0,                  // errno (if Unix err)
					FileName,           // file name (0 for none)
					-1,                 // line number (-1 for none)
					msg.str().c_str());
		if (yn)
		{	cerr << MSG_HELP;
			user_has_seen_help = true;
		}
		rval = enums_added > 0 ? -enums_added : ERROR_RTN_NONE_LOADED;
	}
	if (!be_silent)
	{	cerr << STR_USERFUNC_NAME << " loaded " << enums_added << " enumeration(s) from: " << file_name << "\n";
	}
	return rval;
}



////////////////////////////////////////////////////////////////////////////////
// Parses tokens from the text file. Handles comments.
////////////////////////////////////////////////////////////////////////////////
const char* enum_loader::get_next_token(ifstream& input)
{
	ASSERT(input != 0);
	bool 	block_comment = false;
	char	*ptoken = ParseBuffer;

	for (;;)
	{
		if (!p || '\0' == *p)
		{	if (!input.getline(LineBuffer, BUF_SIZE))
			{	if (!input.eof())
				{	FATAL() << "Line too long (or other bad input) in file \"" << FileName << "\" at line " << LineNum+1 << endl;
				}
				return "";
			}
			LineNum++;
			p = LineBuffer;
		}

		if (block_comment)						// consume block comment
		{	p = strstr(p, "*/");
			if (!p) { continue; }				// p=0 forces a new line fetch
			p += 2;	// MAGIC!! length of "*/"
			block_comment = false;
		}
		while (isspace(*p)) { p++; }			// eat whitespace
		if (*p == '\0') { continue; }	

		if (*p == '/')							// possible comment
		{	if (*(p+1) == '/') { p = 0; continue; }	// single line comment (p=0 forces a new line fetch)
			if (*(p+1) == '*')						// block comment
			{	block_comment = true;
				continue;
			}
			*ptoken++ = *p++;					// return the single char
		}
		else if (isalpha(*p) || *p == '_')		// indentifier
		{
			for (*ptoken++ = *p++; isalpha(*p) || *p == '_' || *p == ':' || isdigit(*p); ptoken++, p++)
			{	if (ptoken < ParseBufferEnd) { *ptoken = *p; continue; }
				else
				{	FATAL() << "Identifier name too long in file \"" << FileName << "\" in line " << LineNum << endl;
					return "";
				}
			}
		}
		else if (isdigit(*p) || *p == '.')		// numeric
		{
			for (*ptoken++ = *p++; isxdigit(*p) || *p == '.' || *p == 'x' || *p == 'X'; ptoken++, p++)
			{	if (ptoken < ParseBufferEnd) { *ptoken = *p; continue; }
				else
				{	FATAL() << "Numeric value too long in file \"" << FileName << "\" in line " << LineNum << endl;
					return "";
				}
			}
		}
		else if (iscntrl(*p) || !isascii(*p))	// embedded control char
		{
			FATAL() << "Embedded control char in file \"" << FileName << "\" in line " << LineNum << endl;
			return "";
		}
		else									// single character
		{	*ptoken++ = *p++;
		}
		*ptoken = '\0';
		return ParseBuffer;
	}
}



////////////////////////////////////////////////////////////////////////////////
// Returns true if the string is an identifier (i.e. starts with a letter or
// underscore, and contains letters, underscores or digits).
////////////////////////////////////////////////////////////////////////////////
bool enum_loader::isname(const char *s)
{
	if (!s || *s == '\0' || isdigit(*s)) { return false; }
	for (; *s != '\0'; s++)
	{	if (isalnum(*s) || *s == '_' || *s == ':') { continue; } // maybe 1 less branch this way
		return false;
	}
	return true;
}


////////////////////////////////////////////////////////////////////////////////
// Returns true if the string is a valid decimal or hex numerical string
////////////////////////////////////////////////////////////////////////////////
int enum_loader::ishexnumber(const char *s)
{
	if (!s || *s == '\0') { return false; }
	for (; *s != '\0'; s++)
	{	if (isxdigit(*s) || *s == '-' || *s == 'x' || *s == 'X') { continue; }
		return false;
	}
	return true;
}



////////////////////////////////////////////////////////////////////////////////
// EVENT FUNCTIONS
////////////////////////////////////////////////////////////////////////////////


void UserEnums::init_local_member_data()
{
	if (DebugMode) { cerr << STR_USERFUNC_NAME << "::init_local_member_data()\n"; }
}

//------------------------------------------------------------------------------
void UserEnums::free_local_member_data()
{
	if (DebugMode) { cerr << STR_USERFUNC_NAME << "::free_local_member_data()\n"; }
}



////////////////////////////////////////////////////////////////////////////////
// UserFunction routine executed when the functions' expression is evaluated.
// Tolerates a comma on last element or semi-colon after closing brace.
////////////////////////////////////////////////////////////////////////////////
int UserEnums::Execute() 
{
	if (DebugMode) { cerr << STR_USERFUNC_NAME << "::Execute()\n"; }
	enum_loader loader;
	loader.debug(DebugMode);
	return loader.load(FileName);
}

void UserEnums::ProgramLoad() 
{
	if (DebugMode) { cerr << STR_USERFUNC_NAME << "::ProgramLoad()\n"; }
	enum_loader loader;
	loader.debug(DebugMode);
	loader.load(getenv(STR_ENUM_FILE_ENVVAR_NAME));
}

void UserEnums::ProgramUnLoad() 
{
}

void UserEnums::ProcessStart() 
{
	const char* debug_str = getenv(STR_DEBUG_MODE_ENVVAR_NAME);
	DebugMode = (debug_str && strstr(debug_str, STR_USERFUNC_NAME)) ? true : false;
	if (DebugMode) { cerr << STR_USERFUNC_NAME << "::ProcessStart()\n"; }
	enum_loader loader;
	loader.debug(DebugMode);
	loader.load(getenv(STR_ENUM_FILE_PROCSTART_ENVVAR_NAME));
}

void UserEnums::ProcessEnd() 
{
}

void UserEnums::ResetRecover() 
{
}


const char* UserEnums::CompileDate()
{
	return __DATE__ " " __TIME__;
}


/*                                     ////
                                      |. .|
                                     <| ^ |>
                                     (  -  )
                               ooo   -------   ooo
********************************************************************************/
