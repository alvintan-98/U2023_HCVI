

 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : ReadEnums.hxx                
        VERSION NO.     : 1.7
        FILE CREATED    : 11/29/12 14:31:29
        PREVIOUS DELTA  : 03/13/12 07:37:53
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.ReadEnums.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  ReadEnums.hxx                    ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.0     04/27/00    First releae of ReadEnums            ***/
/***  dvo   1.1     01/23/01    Take out enVision dependencies       ***/
/***  dvo   1.2     10/12/01    Purify fix, return TRUE in add func  ***/
/***  dvo   1.3     03/31/04    Init _value in EnumeratedElement to 0***/
/***  dvo   1.4     07/25/04    Fix delete in EnumeratedVariable     ***/
/***  dvo   1.5     05/30/06    Update for Linux                     ***/
/***  phb   1.6     03/08/12    Coverity Fixes                       ***/
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : ReadEnums.hxx
//  Purpose: Header file for ReadEnums
//
//  See ReadEnums.cxx for revision info
//******************************************************************************

#if !defined(_READENUMS_HXX_)
#define _READENUMS_HXX_

// IMPORT LIBRARIES ************************************************************
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mtplib/ev_iostream.hxx>
#include <ctype.h>
#include <stropts.h>
#include <std_globs.hxx>



// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif



//CLASS DECLARATIONS ***********************************************************


////////////////////////////////////////////////////////////////////////////////
// helper class to hold info until parsing is done
////////////////////////////////////////////////////////////////////////////////
class EnumeratedElement
{
public:
	EnumeratedElement() { _name = 0; _value = 0; }
	~EnumeratedElement()
	{	if (_name) { delete[] _name; }
	}
	void		name(const char* s)
	{	if (_name) { delete _name; }
		_name = new char[strlen(s)+1]; // add space for NUL
		strcpy(_name, s);
	}
	const char*	name() 	const { return _name ? _name : ""; }
	void		value(const char* s)
	{	_value = static_cast<int>(strtol(s, 0, 0));	}
	void		value(int v)	{ _value = v; }
	int			value()	const 	{ return _value; }

private:
	char*			_name;
	int			_value;
};



////////////////////////////////////////////////////////////////////////////////
// helper class to hold enum definition
////////////////////////////////////////////////////////////////////////////////
class EnumeratedVariable
{
public:
	enum { MAX_ENUM_ELEMENTS = 500 };
	EnumeratedVariable()
	{	array = new EnumeratedElement[MAX_ENUM_ELEMENTS]; 
		_name = 0;	// very bad if this does not come before reset()
		reset();
	}
	~EnumeratedVariable()
	{	if (_name) { delete[] _name; }
		if (array) { delete (array); }
	}

	boolean		name(const char* s)
	{	reset();
		_name = new char[strlen(s)+2];	// MAGIC!! add space for ':' and NUL
		strcpy(_name, s);
		//strcat(_name, ":");
		for (int ii=0; ii<=elem_count;ii++) 
			if (strstr(_name,array[elem_count].name())) return FALSE;
		return TRUE;
		//return ev_EnumTypeLookup(_name) < 0 ? TRUE : FALSE;	// return FALSE if it already exists
	}
	const char*	name() const	{ return _name ? _name : ""; }

	void		value(const char* s)
	{	value(static_cast<int>(strtol(s, 0, 0)));
	}
	void		value(int v)
	{	current_value = v;
		array[elem_count-1].value(v);
	}
	int 		value()	const 	{ return current_value; }

	boolean		add(const char* s)
	{
		if (elem_count >= MAX_ENUM_ELEMENTS)
		{	cerr << "Too many elements creating enum \"" << name() << "\". Max is " << MAX_ENUM_ELEMENTS  << endl;
			return FALSE;
		}
		array[elem_count++].name(s);
		current_value = 0;
                return TRUE;
	}
	void		reset()
	{	elem_count = 0;
		current_value = 0;
		if (_name) { delete[] _name; _name = 0; }
	}

	int			getnumelements() { return elem_count; }
	const char* 			getelemname(int elem) { return array[elem].name();}
	int 			getelemvalue(int elem) { return array[elem].value();}

	// create the enumeration
	//boolean		accept(ev_ExprEnumType et)
	boolean		accept()
	{
		if (!_name) { return FALSE; }
		if (!elem_count) { return FALSE; }
		
		//int enum_index = ev_EnumCreateType(name(), elem_count, et);
		//if (enum_index < 0)
		//{	cerr << "ev_EnumCreateType failed creating enum \"" << name() << "\"\n";
	  	//	reset();
		//	return FALSE;
		//}
		//for (int i = 0; i < elem_count; i++)
		//{	ev_EnumAddElement(enum_index, array[i].name(), array[i].value());
		//}

		return TRUE;
	}

private:
	char*				_name;
	int				current_value;
	int				elem_count;
	EnumeratedElement		*array;
};


class ReadEnums 
{
   public: 

      int   LoadEnumsFile();
      int   LoadEnumsFile(const char* fname);
      ReadEnums() : enums(NULL), num_enums(0), LineNum(0) {
      FileName = NULL;
      LineBuffer = NULL;
      ParseBufferEnd = NULL;
      ParseBuffer = NULL;
      p = NULL;
      }
      /* FIXME
       * Deleting enums below causes a lot of problems.  The destructor chain needs
       * work.  The problem is not obvious and confuses purify and valgrind but ends
       * up deleting memory that shouldn't be deleted.  Since this class is static
       * and this destructor is only called on program exit, a small memory leak is
       * a better trade off than a re-write.
       */
      ~ReadEnums() { //if (enums != NULL) delete (enums); enums=NULL; 
		     if (FileName!=NULL) delete (FileName); FileName=NULL;}
      static const char* CompileDate( void );
      void SetFileName(const char* fname);
      void Config(int numenums);
      int GetNumberEnumVariables();
      EnumeratedVariable* GetEnumVariable(int element);
      EnumeratedVariable* GetEnumVariable(const char* fname);


	enum
	{
		STATE_ENUM,
		STATE_NAME,
		STATE_OPENBRACE,
		STATE_ELEM,
		STATE_ELEMEND,
		STATE_VALUE,
		STATE_COMMABRACE,
		STATE_NEXT,
		STATE_SKIP,
		STATE_ERROR
	};
	enum { BUF_SIZE = 2048 };
	static void		ClrError() 		{ _Error = FALSE; _Fatal = FALSE; }
	static void		Error()			{ _Error = TRUE; }
	static void		Fatal()			{ _Fatal = TRUE; }
	static boolean	IsError()		{ return _Error; }
	static boolean	IsFatal()		{ return _Fatal; }

   private: 
	EnumeratedVariable*	enums;
	int 			num_enums;
        char*                   FileName;
	//ifstream 		input;
	char*			get_next_token(ifstream& input);
	boolean			isname(const char *s);
	int			ishexnumber(const char *s);
	static boolean		_Error, _Fatal;
	int			LineNum;
	char			*LineBuffer, *ParseBuffer, *ParseBufferEnd, *p;
	EnumeratedVariable	WorkingData;
}; // class ReadEnums */

#endif // _READENUMS_HXX_
