// undo_redo.hxx
// Provides an undo-redo facility for text widgets

// Revision History:
//
// 97-05-13  bobg     Added UndoRedoType.
// 97-03-19  bobg     Initial coding.


#ifndef _UNDO_REDO_HXX
#define _UNDO_REDO_HXX

/*
#ifdef CLASSDOC

NAME
    UndoRedoMgr

BASE CLASSES
    None

SYNOPSIS
    See class definition

PUBLIC DATA TYPES
    UndoRedoMgr
    UndoRedoType
    PrintFn


DESCRIPTION

    The UndoRedoMgr makes it possible to add an undo-redo facility quickly to
a text widget.  Here is what needs to be done:

1) Create an UndoRedoMgr object.
   EXAMPLE (textlwdgt.cxx):  undoRedoMgr = new UndoRedoMgr(wTextWidget, printm);
   NOTE: The final argument is a printf-style function that is only used
         for debugging.  It can be set to NULL.

2) Start every sequence of editing operations with the function startEdit().
   EXAMPLE (ifobj.cxx):  ifObj->patlw.undoRedoMgr->startEdit();
   NOTE: For the editor, we call this function for every key press and 
         whenever the user types in a command.  Extra calls do no harm.

3) Capture deletes and inserts by placing calls to addItem() in the text 
   widget's modifyVerify callback.
   EXAMPLE (textlwdgt.cxx):

    if (startPos != endPos)
        {
        ... (compute delete_str and call CompilerMgr's insertText() function)

        if (!cpp_this->undoRedoMgr->doingUndoRedo()) 
            {
            cpp_this->undoRedoMgr->addItem(DELETE_ITEM, startPos, endPos, 
                                           delete_str);
            }

        ... (free any malloc'ed resources)
        }


    if (cbs->text->length > 0)
        {
        ... (call CompilerMgr's insertText() function)

        if (!cpp_this->undoRedoMgr->doingUndoRedo()) 
            {
            cpp_this->undoRedoMgr->addItem(INSERT_ITEM, startPos, 
                                           startPos + cbs->text->length, 
                                           cbs->text->ptr);
            }
        }

   NOTES: 
     1) The delete string "delete_str" is constructed in the textlwdgt's 
        modifyVerify because it is passed to both the CompilerMgr and the
        UndoRedoMgr.  This is an optimization.  If the delete string is only 
        needed for the UndoRedoMgr, then set the last argument of addItem()
        to NULL and addItem() will compute the delete string.

     2) The call to the function doingUndoRedo() is an optimization to 
        avoid unnecessary function calls (it is an inline function).  
        The code will work fine without this call.

4) If you move the text widget's insertion position after the end of a
   complex editing sequence, you must call setFinalInsertionPosition()
   for the redo() function to properly handle the cursor.
   EXAMPLE (from TextLineWidget::duplicateLine() in "textlwdgt.cxx"):

    // Set text insertion position to new line and same horizontal position
    XmTextSetInsertionPosition (wTextWidget, end + 1 + curpos - start);
    undoRedoMgr->setFinalInsertionPosition();

5) Add calls to redo() and undo().  Both of these functions return True if
   it was possible to perform the operation and False otherwise.
   EXAMPLE (led_cmds.cxx):

        case REDO:
            if (ifObj->patlw.checkReadOnly())
                printm("Attempt to modify a read-only window\n");
            else if (!ifObj->patlw.undoRedoMgr->redo())
                printm("Nothing to redo\n");
            break;

        case UNDO:
            if (ifObj->patlw.checkReadOnly())
                printm("Attempt to modify a read-only window\n");
            else if (!ifObj->patlw.undoRedoMgr->undo())
                printm("Nothing to undo\n");
            break;

6) Call reset() whenever your editing sequences become invalid.  For example,
   this happens if you call XmTextSetString() to change the text widget's 
   string.  
   EXAMPLE (from IfObj::procChanged() in "ifobj.cxx"):

        ifObj->patlw.undoRedoMgr->reset();

7) If you need to dump the undo-redo manager's saved editing sequences, use
   the dump() function.  To use this function, you must pass in a printf-style
   function to the constructor.

8) If you need to delete the UndoRedoMgr object, just use the standard C++
   delete function.



IMPLEMENTATION

    The idea behind the undo-redo manager is that all edits, no matter how
complex, are made up of deletes and inserts.  Objects of the class UndoRedoItem 
represent these deletes and inserts.  To tie together deletes and inserts 
that belong to the same editing operation, the "edit_num" field is used.
Objects with the same edit_num belong to the same editing operation.  A set 
of objects with equal edit_num fields form an "editing sequence".  

    For example, here is an editing sequence consisting of two items:

                -------------         -------------
               | DELETE_ITEM |       | INSERT_ITEM |
         ----> | edit_num: 8 | ----> | edit_num: 8 | ---->
               | start:    2 |       | start:    2 |
               | end:      5 |       | end:      5 |
               | str:  "249" |       | str:  "123" |
         <---- | undo_pos: 2 | <---- | undo_pos: 2 | <----
               | redo_pos: 2 |       | redo_pos: 5 |
                -------------         -------------

This example comes from using the Edit menu item "Paste from File" with Paste 
Option "Rectangular Overlay".  The paste was from a one-line file.

    The top field (labeled "DELETE_ITEM" in the first item) is the "type" 
field.  Then comes the "edit_num" field described above.  The "start" and 
"end" fields give the starting and editing positions of the editing.  The
"str" field points to a copy of the string that was deleted or inserted.  

    In an editing sequence, only its first item's "undo_pos" and its last
item's "redo_pos" are used to set the insertion position (see example below).  
The arrows between the items indicate that they form a doubly-linked list.
(Note: Most user edits will generate editing sequences containing a single item.
In this case, the first item and the last item of the sequence are the same.)

    To manage the linked list of editing items, the UndoRedoMgr uses three 
pointers: first_item, redo_item, and undo_item.  The "first_item" pointer 
always points to the first item in the editing list.  The use of the other 
two pointers is best understood with an example:

    1) Say that we have just done three editing operations, which yield editing 
       sequences #1, #2, and #3.  At the end of these operations, undo_item 
       will point to the last item in sequence #3, and redo_item will be NULL.  

    2) If the user hits the "undo" key, the undo() function will walk the 
       list backwards and undo each delete and insert in editing sequence #3.
       Then undo() will use the undo_pos of the first item in this sequence
       to set the text widget's insertion position.  Finally, undo_item is
       set to point at the last item of editing sequence #2, and redo_item 
       is set to point at the first item of sequence #3.

    3) If the user hits the "undo" key again, undo() will undo editing
       sequence #2.  After this undo, undo_item points to the last item of 
       sequence #1, and redo_item points to the first item of sequence #2.

    4) If the user hits the "redo" key (the "again" key on a SUN), the 
       redo() function will walk the list forwards and redo each delete 
       and insert in editing sequence #2.  Then redo() will use the redo_pos 
       of the last item in this sequence to set the text widget's insertion 
       position.  After this redo, undo_item points to the last item of 
       sequence #2, and redo_item points to the first item of sequence #3.  

Note that after 4) is completed, our data structures are in the same state
as they were after the completion of 2).

    Single-character inserts undergo special handling.  Namely, they are
buffered in UndoRedoMgr's pend_buf until either a different editing operation
occurs (that is, not a single-character insert), or an undo occurs, or 
an '\n' is inserted.  An undo of single-character inserts will undo all the 
contiguous characters that have just been typed on the current line.
 
#endif // CLASSDOC
*/


#include <util/ltx_trans_path.h>
#include <assert.h>

#include <Xm/Text.h>
#include "include/ltx_std.hxx"
#include "include/cmanag.h"
#include "include/editor.h"
#include "../classlib/hstring.hxx"

#define PEND_BUF_SIZE 1024

enum UndoRedoType { DELETE_ITEM, INSERT_ITEM };

typedef int (*URPrintFn)(const char *format ...);


class UndoRedoItem;

class UndoRedoMgr 
{
public:
    UndoRedoMgr(Widget w, URPrintFn fn);
    ~UndoRedoMgr();

    void reset();
    void startEdit(const char *szEditName = NULL);
    void setFinalInsertionPosition();
    void addTextItem(UndoRedoType type, XmTextPosition start,
                     XmTextPosition end, TEXT *str);
    void addItem(UndoRedoItem &item);

    Boolean doingUndoRedo()
        { return undo_redo_flag; }

    const char *undoItemName(void);
    const char *redoItemName(void);

    void redo(STS &sts);
    void undo(STS &sts);

    void dump(TEXT *location);

private:
    Widget          widget;
    URPrintFn       print_fn;

    COUNT           cur_edit_num;
    HString         cur_edit_name;
    XmTextPosition  cur_undo_pos;

    Boolean         undo_redo_flag;

    UndoRedoItem    *first_item;
    UndoRedoItem    *redo_item;
    UndoRedoItem    *undo_item;

    TEXT            pend_buf[PEND_BUF_SIZE];
    COUNT           pend_cnt;
    COUNT           pend_edit_num;
    HString         pend_edit_name;
    XmTextPosition  pend_end;
    XmTextPosition  pend_start;
    XmTextPosition  pend_undo_pos;

    void addPendBufItem();
    void addToList(UndoRedoItem *p);
    void deleteList(UndoRedoItem *p);
};


// This is an abstract class that all undo/redo items must derive from.

class UndoRedoItem 
{
  protected:
    friend class UndoRedoMgr;

    UndoRedoItem(XmTextPosition undoPos = -1, XmTextPosition redoPos = -1,
                             COUNT editNum = 0);
    virtual ~UndoRedoItem()  { }

    virtual void undo(Widget w, STS &sts) = 0;
    virtual void redo(Widget w, STS &sts) = 0;

    //danor these names are misleading.
    virtual void moveToUndoPos(Widget w)
        { if (m_undoPos >= 0)
            XmTextSetInsertionPosition(w, m_undoPos); }
    virtual void moveToRedoPos(Widget w)
        { if (m_redoPos >= 0)
            XmTextSetInsertionPosition(w, m_redoPos); }

    virtual const char *name(void) const = 0;
    
    virtual void dump(URPrintFn fn) const;

    COUNT getEditNum(void) const     { return m_editNum; }
    void  setEditNum(COUNT editNum)  { m_editNum = editNum; }

    XmTextPosition getUndoPos(void) const         { return m_undoPos; }
    void           setUndoPos(XmTextPosition xtp) { m_undoPos = xtp; }

    XmTextPosition getRedoPos(void) const         { return m_redoPos; }
    void           setRedoPos(XmTextPosition xtp) { m_redoPos = xtp; }

    COUNT           m_editNum;

  private:

    void init(void);

    XmTextPosition   m_redoPos, m_undoPos;

    UndoRedoItem    *next;
    UndoRedoItem    *prev;

    // Disable copy constructor
    UndoRedoItem(const UndoRedoItem &source);
};


// This is an abstract class that both text-oriented operations will derive from.

class URIText : public UndoRedoItem
{
  protected:
    friend class UndoRedoMgr;

    URIText(COUNT edit_num, const HString &szEditName,
                        XmTextPosition start, XmTextPosition end, 
                        const TEXT *str);
    virtual ~URIText() { }
    
    virtual void undo(Widget w, STS &sts) = 0;
    virtual void redo(Widget w, STS &sts) = 0;

    virtual const char *name(void) const = 0;
    
    virtual void dump(URPrintFn fn) const;

    HString          m_editName;  // Used on led Edit menu's undo and redo entries
    XmTextPosition   m_start;
    XmTextPosition   m_end;
    HString          m_szText;

    // Disable copy constructor
    URIText(const URIText &source);
};


class URITextInsert : private URIText
{
  private:
    friend class UndoRedoMgr;

    URITextInsert(COUNT edit_num, const HString &szEditName,
                              XmTextPosition start, XmTextPosition end,
                              const TEXT *str);
    
    virtual ~URITextInsert() { }
    
    virtual void undo(Widget w, STS &sts)
        {
        XmTextSetInsertionPosition(w, m_end);
        XmTextReplace(w, m_start, m_end, const_cast<char *>(""));
        sts.clear(); // No other option - the above Motif calls return no status.
        }

    virtual void redo(Widget w, STS &sts)
        {
        XmTextSetInsertionPosition(w, m_start);
        XmTextReplace(w, m_start, m_start, const_cast<char *>(m_szText.data()));
        sts.clear(); // No other option - the above Motif calls return no status.
        }

    virtual const char *name(void) const
        { return (m_editName == "" ? "Insert" : m_editName); }

    virtual void dump(URPrintFn fn) const;

    // Disable copy constructor
    URITextInsert(const URITextInsert &source);
};


class URITextDelete : private URIText
{
  private:
    friend class UndoRedoMgr;

    URITextDelete(COUNT edit_num, const HString &szEditName,
                              XmTextPosition start, XmTextPosition end,
                              const TEXT *str);
    URITextDelete(const URITextDelete &source);

    virtual ~URITextDelete() { }

    virtual void undo(Widget w, STS &sts)
        {
        XmTextSetInsertionPosition(w, m_start);
        XmTextReplace(w, m_start, m_start, const_cast<char *>(m_szText.data()));
        sts.clear(); // No other option - the above Motif calls return no status.
        }

    virtual void redo(Widget w, STS &sts)
        {
        XmTextSetInsertionPosition(w, m_end);
        XmTextReplace(w, m_start, m_end, const_cast<char *>(""));
        sts.clear(); // No other option - the above Motif calls return no status.
        }

    virtual const char *name(void) const
        { return (m_editName == "" ? "Delete" : m_editName); }

    virtual void dump(URPrintFn fn) const;
};


class URIModifyBuff : public UndoRedoItem
{
  public:
    URIModifyBuff(EDBUFF *buff, STMT *s, 
                              TEXT *old_text, TEXT *new_text);

  private:
    friend class UndoRedoMgr;

    virtual ~URIModifyBuff() { }

    virtual void dump(URPrintFn fn) const;
    virtual void redo(Widget, STS &sts);
    virtual void undo(Widget, STS &sts);

    // Currently, URIModifyBuff just used for global replace
    virtual const char *name(void) const
        { return "replace"; }

    // Disable copy constructor
    URIModifyBuff(const URITextDelete &source);

    EDBUFF *ebuff;
    STMT   *stmt;
    TEXT   new_txt[MAX_LINE_SIZE];
    TEXT   old_txt[MAX_LINE_SIZE];
};

#endif // _UNDO_REDO_HXX
