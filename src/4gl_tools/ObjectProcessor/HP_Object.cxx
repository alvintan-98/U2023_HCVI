////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Lance Serrao
// Module:      HP_Object.cxx
// Created:     Jun 01, 2000
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              06/01/00  ls   Initial implementation by serrao
//              06/01/00  rst  I copy from /vobs/src/4gl_tools/ObjectProcessor,
//                             HandParser.cxx -- need to be in library
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************


// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <HP_Object.hxx>

using namespace std;


// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************

// ***************************************************************
// ***************************************************************
// ***************** Methods for  Object Class *******************
// ***************************************************************
// ***************************************************************

HP_ObjectList::~HP_ObjectList()
{
}

// ------------------------------------------
// --- Add a node to the tail of the list ---
// ------------------------------------------
void HP_ObjectList::AddToTail(HP_ObjectNode* pTemp)
{
    if (LstHead == NULL)
    {
        pTemp->SetPrevious(NULL);
        pTemp->SetNext(NULL);
        LstHead = pTemp;
        LstTail = LstHead;
    }
    else
    {
        pTemp->SetPrevious(LstTail);
        LstTail->SetNext(pTemp);
        pTemp->SetNext(NULL);
        LstTail = pTemp;
    }
}


//------------------------------------------------------------------------------
HP_ObjectList* HP_ObjectList::prepend(HP_ObjectList* the_list)
{
    if ((the_list == NULL) || (the_list->is_empty()))
        return this;

    the_list->LstTail->SetNext(LstHead);
    if (LstHead)
        LstHead->SetPrevious(the_list->LstTail);
    else
        LstTail = the_list->LstTail;
    LstHead = the_list->LstHead;

    return this;
} // HP_ObjectList::prepend */

//------------------------------------------------------------------------------
HP_ObjectList* HP_ObjectList::append(HP_ObjectList* the_list)
{
    if ((the_list == NULL) || (the_list->is_empty()))
        return this;

    the_list->LstHead->SetPrevious(LstTail);
    if (LstTail)
        LstTail->SetNext(the_list->LstHead);
    else
        LstHead = the_list->LstHead;
    LstTail = the_list->LstTail;

    return this;
} // HP_ObjectList::append */

//------------------------------------------------------------------------------
// PURPOSE: To insert the list above the_where in this.
// RECEIVE: the_where - Point to the node in this list.  If it is NULL, assume
//                      append the list.
//          the_list  - the list to be inserted above the where
HP_ObjectList* HP_ObjectList::insert(HP_ObjectNode* the_where,
                                     HP_ObjectList* the_list)
{
    if ((the_list == NULL) || (the_list->is_empty()))
        return this;
    if (the_where == NULL)
        return append(the_list);

    HP_ObjectNode* prev = the_where->GetPrevious();
    if (prev == NULL)
        return prepend(the_list);

    prev->SetNext(the_list->LstHead);
    the_list->LstHead->SetPrevious(prev);

    the_where->SetPrevious(the_list->LstTail);
    the_list->LstTail->SetNext(the_where);
    return this;
} // HP_ObjectList::insert */

//------------------------------------------------------------------------------
HP_ObjectNode* HP_ObjectList::pop(void)
{
    if (LstHead == NULL)
        return NULL;

    HP_ObjectNode* node = LstHead;
    LstHead             = node->GetNext();
    if (LstHead)
        LstHead->SetPrevious(NULL);
    else
        LstTail = NULL;
    node->SetPtr(NULL, NULL);
    return node;
} // HP_ObjectList::pop */

//------------------------------------------------------------------------------
HP_ObjectNode* HP_ObjectList::pop_tail(void)
{
    if (LstTail == NULL)
        return NULL;

    HP_ObjectNode* node = LstTail;
    LstTail             = node->GetPrevious();
    if (LstTail)
        LstTail->SetNext(NULL);
    else
        LstHead = NULL;
    node->SetPtr(NULL, NULL);
    return node;
} // HP_ObjectList::pop_tail */

//------------------------------------------------------------------------------
// RETURNS: the node next to the where. If the where is NULL, return the head
// PURPOSE: To take out the where pointer from the list.
// RECEIVE: the_where - Point to the node in this list.  If it is NULL, assume
//                      take out nothing
HP_ObjectNode* HP_ObjectList::take_out(HP_ObjectNode* the_where)
{
    if (the_where == NULL)
        return GetHead();

    HP_ObjectNode* next = the_where->GetNext();
    HP_ObjectNode* prev = the_where->GetPrevious();

    if (prev && next)
    {
        prev->SetNext(next);
        next->SetPrevious(prev);
    }
    else if (prev) // the_where is the tail of the list
        pop_tail();
    else // the_where is the head of the list or only node
        pop();

    the_where->SetPtr(NULL, NULL);
    return next;
} // HP_ObjectList::take_out */

//------------------------------------------------------------------------------
void HP_ObjectList::destroy(void)
{
    HP_ObjectNode* node = GetHead();
    while (node)
    {
        HP_ObjectNode* killed = node;
        node                  = node->GetNext();
        if (killed)
            delete killed;
    }

    LstHead = LstTail = NULL;
} // HP_ObjectList::destroy */

//------------------------------------------------------------------------------
int HP_ObjectList::total_objects(void) const
{
    int total = 0;
    for (const HP_ObjectNode* node = GetHead(); node; node = node->GetNext())
        total++;
    return total;
} // HP_ObjectList::total_objects */


// -------------------------------------------------------------------------------
// ---  HP_ObjectNode class
// -------------------------------------------------------------------------------

HP_ObjectNode::HP_ObjectNode(void)
    : Prev(NULL)
    , Next(NULL)
, type()
, keywordIndex(-1)
, my_ev_type(EV_NOTHING)
, names()
, numNames(0)
, comment()
, body()
, lineNumber(0)
, hasInternalComments(false)
{
}

HP_ObjectNode::~HP_ObjectNode()
{
}

// -----------------------------------------------
// --- Gets the Object string without comment  ---
// -----------------------------------------------
static string removeComments(string prgm)
{
    int    n = prgm.length();
    string res;

    // Flags to indicate that single line and multpile line comments
    // have started or not.
    bool s_cmt = false;
    bool m_cmt = false;


    // Traverse the given program
    for (int i = 0; i < n; i++)
    {
        // If single line comment flag is on, then check for end of it
        if (s_cmt == true && prgm[i] == '\n')
            s_cmt = false;

        // If multiple line comment is on, then check for end of it
        else if (m_cmt == true && prgm[i] == '*' && prgm[i + 1] == '/')
            m_cmt = false, i++;

        // If this character is in a comment, ignore it
        else if (s_cmt || m_cmt)
            continue;

        // Check for beginning of comments and set the approproate flags
        else if (prgm[i] == '/' && prgm[i + 1] == '/')
            s_cmt = true, i++;
        else if (prgm[i] == '/' && prgm[i + 1] == '*')
            m_cmt = true, i++;

        // If current character is a non-comment character, append it to res
        else
            res += prgm[i];
    }
    return res;
}

std::string HP_ObjectNode::GetFullObjectStringWithoutComments(void) const
{
    return removeComments(fullSyntaxString);
}
//------------------------------------------------------------------------------
void HP_ObjectList::DisplayCurrentStage(ofstream&   os,
                                        const char* the_path,
                                        const char* the_name,
                                        int         the_close,
                                        const char* the_ext) const
{
    int   len     = strlen(the_name) + strlen(the_path) + strlen(the_ext) + 5;
    char* outfile = new char[len];
    memset(outfile, 0, sizeof(char) * len);
    sprintf(outfile, "%s/%s.%s", the_path, the_name, the_ext);
    os.open(outfile);
    os << this << endl;
    if (the_close)
        os.close();
    delete[] outfile;
} // HP_ObjectList::DisplayCurrentStage */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
#include "ev_resource_kw.hxx"
ostream& operator<<(ostream& os, const HP_ObjectNode& the_node)
{
    os << "Name: " << the_node.GetNames() << " type: " << EVAsciiTypeNames[the_node.GetEvType()].Label;
    return os;
} // overloaded operator<< for class HP_ObjectNode */

//------------------------------------------------------------------------------
ostream& operator<<(ostream& os, const HP_ObjectNode* the_node)
{
    if (the_node == NULL)
        return os;
    return (operator<<(os, *the_node));
} // overloaded operator<< for class HP_ObjectNode */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
ostream& operator<<(ostream& os, const HP_ObjectList& the_list)
{
    int ii = 0;
    for (const HP_ObjectNode* next = the_list.GetHead(); next;
         next                      = next->GetNext(), ii++)
        os << setw(4) << ii << " " << next << endl;

    os.unsetf(ios::left);
    return os;
} // overloaded operator<< for class HP_ObjectList */

//------------------------------------------------------------------------------
ostream& operator<<(ostream& os, const HP_ObjectList* the_list)
{
    if (the_list == NULL)
        return os;
    return (operator<<(os, *the_list));
} // overloaded operator<< for class HP_ObjectList */
