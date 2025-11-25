/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1994. All rights reserved.

	Module: WhereStack.cxx

	Created: Don Organ  April 25, 1994

 ***************************************************************************/



#include <stdlib.h>
#include <WhereStack.hxx>
#include <EV_Buf.hxx>

inline void
ev_BaseWhereStack::Initialize ()
{
    if (Stack == NULL) {
	AllocDepth = 100;
	Stack = (ev_BaseWhereStack **) malloc ((AllocDepth + 2) * sizeof (ev_BaseWhereStack *));
    }
    if (StackPtr == AllocDepth) {
	AllocDepth *= 2;
	Stack = (ev_BaseWhereStack **) realloc ((char*)Stack, (AllocDepth + 2) * sizeof (ev_BaseWhereStack *));
    }
};


int
ev_BaseWhereStack::Depth ()
{
    return StackPtr;
};				       /* Depth() */


void
ev_BaseWhereStack::DumpUserTraceback (FILE * fout, boolean show_file_and_line)
{
    for (int stack_ptr = StackPtr - 1; stack_ptr >= 0; stack_ptr--) {
	if (Stack[stack_ptr]) {
	    const char *ptr = Stack[stack_ptr] -> UserStackTraceback ();
	    if (ptr)
		if (show_file_and_line)
		    fprintf (fout, "Stack[%3d]: %-12s %d:  %s\n", stack_ptr, EV_NS(Stack[stack_ptr] -> filename), Stack[stack_ptr] -> line_no, EV_NS(ptr));
		else
		    fprintf (fout, "%s\n", EV_NS(ptr));
	}			       /* if Stack[] */
    }				       /* for stack_ptr */
};				       /* DumpUserTraceback() */


ev_BaseWhereStack::ev_BaseWhereStack (const char *file, int line):
filename (file), line_no (line)
{
    Initialize ();
    Stack[StackPtr++] = this;
};

ev_BaseWhereStack:: ~ ev_BaseWhereStack ()
{
    Stack[--StackPtr] = NULL;
};

const char *
ev_BaseWhereStack::GetFileName () const
{
    return filename;
};

int
ev_BaseWhereStack::GetLineNo () const
{
    return line_no;
};

const char *
ev_BaseWhereStack::UserStackTraceback () const
{
    return "";
};

void
ev_BaseWhereStack::UserTraceEntry (FILE *) const
{
};

void
ev_BaseWhereStack::UserTraceExit (FILE *) const
{
};



const char *
ev_BaseWhereStack::InternalStackTraceback () const
{
    return "";
};

void
ev_BaseWhereStack::InternalTraceEntry (FILE *) const
{
};

void
ev_BaseWhereStack::InternalTraceExit (FILE *) const
{
};




ev_UserFrame::ev_UserFrame (const char *frame_name, const char *file, int line):ev_BaseWhereStack (file, line), frame (frame_name)
{
};

ev_UserFrame:: ~ ev_UserFrame ()
{
};

const char *
ev_UserFrame::UserStackTraceback () const
{
    return frame;
};
const char *
ev_UserFrame::InternalStackTraceback () const
{
    char buffer[200];
    sprintf (buffer, "[%s:%d] %s", EV_NS(GetFileName ()), GetLineNo (), EV_NS(frame));
    return EV_Buffer::Submit (buffer);
};


ev_InternalFrame::ev_InternalFrame (const char *frame_name, const char *file, int line):ev_BaseWhereStack (file, line), frame (frame_name)
{
};

ev_InternalFrame:: ~ ev_InternalFrame ()
{
};

const char *
ev_InternalFrame::InternalStackTraceback () const
{
    char buffer[200];
    sprintf (buffer, "[%s:%d] %s", EV_NS(GetFileName ()), GetLineNo (), EV_NS(frame));
    return EV_Buffer::Submit (buffer);
};

