#include "linked_list.hxx"

LIST_ENTRY null_entry;

/*-h-*/
BOOL LIST_ENTRY::is_null (void) 
{ 
//    TRACE trace = "LIST_ENTRY::is_null ()";
    return next_entry == 0 && data == 0; 
};

/*-h-*/
LIST_ENTRY *LIST_ENTRY::next (void) 
{ 
//    TRACE trace = "LIST_ENTRY::next ()";
    return next_entry == NULL ? &null_entry : next_entry; 
};

/*-h-*/
LIST_ENTRY::LIST_ENTRY (void)
{
//    TRACE trace = "LIST_ENTRY::LIST_ENTRY ()";
    next_entry = NULL; 
    data = NULL;
};

/*-h-*/
LINKED_LIST::LINKED_LIST (void)
{
//    TRACE trace = "LINKED_LIST::LINKED_LIST ()";
    head = NULL;
    tail = NULL;
    size = 0;
};

/*-h-*/
LINKED_LIST::~LINKED_LIST (void)
{
//    TRACE trace = "LINKED_LIST::~LINKED_LIST ()";
};

/*-h-*/
void *LINKED_LIST::find(MATCH_RTN match, const void *data)
{
//    TRACE trace = "LINKED_LIST::find (MATCH_RTN match, VOID *)";

    for (LIST_ENTRY * le = this->first(); !le->is_null(); le = le->next())
        if (match (le->data, data))
            return le->data;

    return NULL;
};

/*-h-*/
void LINKED_LIST::append (VOID * entry)
{
//    TRACE trace = "LINKED_LIST::append (*entry)";
    LIST_ENTRY *le = new LIST_ENTRY;
    le->next_entry = NULL;
    le->data      = entry;

    if (head == NULL)
        head = le;
    else
        tail->next_entry = le;

    tail = le;
    size++;
};

/*-h-*/
LIST_ENTRY *LINKED_LIST::first (void)
{
//    TRACE trace = "LINKED_LIST::first ()";
    return head == NULL ? &null_entry : head;
};

