#ifndef WHERE_STACK_HXX
#define WHERE_STACK_HXX
/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1994. All rights reserved.

        Module: WhereStack.hxx

        Created: Don Organ  April 25, 1994

	A class framework to allow more information location information
	to be available when errors occur. Primarily intended t provide
	the customer with better (and more customer-oriented) description
	of what enVision was doing when an error occurs, but there is also
	support in this class to provide better capabilities for internal
	usage as well.

 ***************************************************************************/

#include <stdio.h>
#include <tr_typedefs.h>


#if 0 
	/* A comment block - use #if so I can use comments in the coding examples in these comments. */
 Class ev_BaseWhereStack implements a stack of objects of this class - and those classes
	derived from this. The stack indicates where, in enVision, the current execution
	stream is. When an error is encountered, this stack can be walked to provide better
	information (modelled roughly on the stack dbx provides with its "where" command).

	Each object on the stack should be able to produce a meaningful location description
	to a customer when requested (via the UserStackTraceback() call. The ev_BaseWhereStack
	class provides only a minimum amount of information in its default implementation. It
	is expected that various portions of enVision system software will derive their own
	classes (from these) which will have knowledge of their software and be able to produce
	meaningful information by rooting around in the data structures known to it.

	The normal execution sequence involves only the constructor and the destructor (the
	constructor puts the object on the class, the destructor removes it). The classes
	should be implemented so that these are fast operations since they are intended to
	occur often at run-time. (I.e. they probably shouldnt copy objects or strings, they
	should just set a pointer to the existing data of interest.).

	The StackTrackback, if/when it occurs, can be considered a lower speed (not time critical)
	operation. Use sprintf()s, etc. to generate an information error message. Since
	this routine is only called when an error is encountered, it can be considered a user-
	interface operation (i.e. 100s of milliseconds is Ok).

	The TraceEntry/Exit routines are not yet fully implemented (DVO 4/25/94). These are intended
	to be called from the constructors/destructors when specifically requested by the customer.
	In that case, the customer will accept signicant performance penalty when enabled.

	Usage:
	Heres an example of how this call might be used in assocation the hypothetical
		"Excellent" class you are implementing:

	class ev_ExcellentStack : public ev_BaseWhereStack
	{
		private:
			Excellent* excellent_ptr;
		public:
			ev_ExcellentStack(Excellent* ptr) :
				ev_BaseWhereStack(__FILE__,__LINE__),
				excellent_ptr(ptr){};
			const char* UserStackTraceback() const;
	}; /* class ev_ExcellentStack */
	...
	const char* ev_ExcellentStack::UserStackTrackBack() const
	{
		char buffer[200];
		sprintf(buffer,"Executing Excellent %s %s", 
			EV_NS(excellent_ptr -> GoodInformation()), EV_NS(excellent_ptr -> MoreInformation() ));
		return EV_Buffer::Submit(buffer);
	};	/* UserStackTrackBack() */
	...

	Excellent::SomethingImportant()
	{
		ev_ExcellentStack blah(this);
		...				// Lots of important - customer oriented stuff
	};

	In the above example, you have derived your own class from ev_BaseWhereStack which
	has detailed knownledge (perhaps entirely public) of class Excellent. When Excellent
	does SomethingImportant(), one of these ev_ExcellentStack objects is instantiated. In
	doing so, it is put "on" a stack. Now if any error occurs in the following code in
	SomethingImportant(), the stack can be walked and ev_ExcellentStack::UserStackTrackBack()
	called - which can provide detailed information of this context.
	
#endif /* COMMENT */






class ev_BaseWhereStack
{
	public:
					ev_BaseWhereStack(const char*file, int line);
		virtual			~ev_BaseWhereStack();
		virtual	const char*	UserStackTraceback() const;
		virtual void 		UserTraceEntry(FILE *) const;
		virtual void 		UserTraceExit(FILE *) const;
		virtual const char*	InternalStackTraceback() const;
		virtual void 		InternalTraceEntry(FILE *) const;
		virtual void 		InternalTraceExit(FILE *) const;


			const char*	GetFileName() const;
			int		GetLineNo() const;

		static	int		Depth();
		static	int		DoUserTrackback(const char**, int array_length);
		static	void		DumpUserTraceback(FILE*fout, boolean show_file_and_line=(boolean)FALSE);

		static	int		DoInternalTrackback(const char**, int array_length);

		static	int		DoCombinedTrackback(const char**, int array_length);

	private:
		const char*	filename;
		int		line_no;

		static ev_BaseWhereStack**	Stack;
		static int			StackPtr;
		static int			AllocDepth;


		static	void Initialize();

		ev_BaseWhereStack();			/* Do not use! (Not implemented) */
		ev_BaseWhereStack(ev_BaseWhereStack&);	/* Do not use! (Not implemented) */
		ev_BaseWhereStack& operator=(ev_BaseWhereStack&);		/* Do not use! (Not implemented) */

};			/* class ev_BaseWhereStack */
void ev_DumpUserTraceback();	/* Similar to ev_BaseWhereStack::DumpUserTraceback(stdout,TRUE) - but easier to call from dbx. */
void ev_DumpInternalTraceback();	/* Similar to ev_BaseWhereStack::DumpInternalTraceback(stdout,TRUE) - but easier to call from dbx. */
void ev_DumpCombinedTraceback();	/* Similar to ev_BaseWhereStack::DumpCombinedTraceback(stdout,TRUE) - but easier to call from dbx. */


class ev_UserFrame : public ev_BaseWhereStack
{
	public:
				ev_UserFrame(const char* frame, const char* file, int line);
				~ev_UserFrame();
		const char*	UserStackTraceback() const;
		const char*	InternalStackTraceback() const;

	private:
		const char*	frame;

};			/* class ev_UserFrame */


class ev_InternalFrame : public ev_BaseWhereStack
{
	public:
				ev_InternalFrame(const char* frame, const char* file, int line);
				~ev_InternalFrame();
		const char*	InternalStackTraceback() const;

	private:
		const char*	frame;
};			/* class ev_InternalFrame */


#endif
