#ifndef LINKED_LIST_HXX
#define LINKED_LIST_HXX

#include "include/ltx_std.h"

class LIST_ENTRY {
public:
    friend class LINKED_LIST;
    LIST_ENTRY (void);
    LIST_ENTRY *next (void);
    BOOL is_null (void);
    void *data; 
private:
    LIST_ENTRY *next_entry;
};

extern LIST_ENTRY null_entry;

typedef BOOL (*MATCH_RTN) (const void *, const void *);

class LINKED_LIST {
public:
    LINKED_LIST (void);
   ~LINKED_LIST (void);
    void append (VOID *);
    LIST_ENTRY *first (void);
    void *find(MATCH_RTN compare, const void *);
private:
    LIST_ENTRY *head;
    LIST_ENTRY *tail;
    int         size;
};

#define FOR_EACH(type, var, list) for (LIST_ENTRY *le = (list).first(); !le->is_null(); le = le->next()) { type var = (type) le->data;
#define END_FOR_EACH };

#endif /* LINKED_LIST_HXX */

