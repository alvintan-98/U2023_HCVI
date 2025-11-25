
/*

  This file is named: link_list.c

  It is a package of functions that allow doubly linked lists to be created
  and minipulated easly.  It contains the following functions:

  void  ll_init(&pnt);           Initialize your pointer to a LLCB.

  char *ll_text(pnt,data)        Move the string data entry to free memory.
  char *ll_data(pnt,data,n)      Move data entry of n characters to free memory.
        ll_move was ll_move
  char *ll_pntr(pnt,data)        Save the data pointer on the end of the list.
        ll_pntr was ll_save

  void  ll_alloc(pnt,n)          Reserves n pointers of free memory.
  int   ll_size(pnt)             Return the number of entries on the list.

  char *ll_item(pnt)             Return pointer to the current entry in the list.
  char *ll_nth(pnt,n)            Sets (returns) current pointer to nth entry.
  char *ll_top(pnt)              Sets (returns) current pointer to top of list.
  char *ll_bot(pnt)              Sets (returns) current pointer to bottom entry.
  char *ll_next(pnt)             Sets (returns) current pointer to next entry.
  char *ll_back(pnt)             Sets (returns) current pointer to previous entry.
  char *ll_find(pnt,string);     Sets (returns) current pointer to entry with string

  int *ll_getcp(pnt);           Returns current pointer.
  void  ll_setcp(pnt,p);         Sets current pointer to p (obtained from ll_getcp).

  void  ll_cut(pnt)              Removes the end of list starting at current pointer.
  void  ll_paste(pnt)            Replaces the end of list previous cut.
  void  ll_omit(pnt)             Perminently remove the entry at the current pointer.
  void  ll_above(pnt,p,q)        Remove item q from the list and place it above item p.
  void  ll_cut_above(pnt,p,q)    Remove item q from the cut list and place it above item p.
  void  ll_cut_below(pnt,p,q)    Remove item q from the cut list and place it below item p.

  void  ll_sort(pnt)             Sort string at first byte of data. Sort low to high.
  void  ll_sorts(pnt,offset)     Sort strings starting at offset.
  void  ll_sortf(pnt,offset,n)   Sort field starting at offset, n bytes long.

  void  ll_clear(pnt)            Remove all entries from the list.

  char *ll_entry(pnt,symbol,entry,n);  Does ll_data name (a string) followed by
                                            entry of size n.
  void  ll_show_entry(p)         Show current entry. Must be made by ll_entry()
  void  ll_list_entries(p)       List all entries. List must be made by ll_entry()

        ll_to_btree(pnt)
        ll_lookup(pnt,string)
        ll_to_list(pnt)

  void  ll_dump(pnt)             Dump the list. This is for debugging.
  void  ll_list(pnt)             List the text strings for all entries in list.
  void  ll_show(pnt,offset)      List the current text entry[offset] string.

  The header file link_list.h is available to the user.

  For check out, there is also a main() program that provides a test case for all the
  functions.
-----------------------------------------------------------------------------------
History:
  xx/xx/xx  ??      ??
  06/25/92 -BED- Added ll_below().
                 Fixed problem with ll_omit() placing omitted line within the list.
  06/26/92 -BED- Fixed ll_paste() problem: 'last' pointer was left at 'last - 1'.
  07/02/92 -BED- Added ll_cut_above() and ll_cut_below() to always update the llcb values.
  09/16/93 -Neela- Modified for C++. Added all the struct definitions in the
                   include file link_list.hxx.
----------------------------------------------------------------------------------- */

#include <stdio.h>
#include <string.h>
#include <malloc.h>
#include <link_list.hxx>
#include <tr_typedefs.h>


/* -------------------------------------------------------------------------- */

static int   flag;
static int offset, size;
enum
{
    t_flag = 4, p_flag = 1, e_flag = 8, d_flag = 2
};

/* -------------------------------------------------------------------------- */

void      ll_init (struct llcb **p)
{
    *p = (struct llcb *) malloc (sizeof (struct llcb));
    (**p).first = (**p).last = (**p).current =
	 (struct lle *) malloc (sizeof (struct lle));
    (**p).cut = 0;
    (**p).n_cut = 0;
    (**p).available = 1;
    (**p).used = 0;
    (**p).flags = 0;
    (**p).current->next = 0;
    (**p).current->back = 0;
    (**p).current->data = 0;
    (**p).current = (struct lle *) (*p);
    flag = 1;
}

/* -------------------------------------------------------------------------- */

void      ll_dump (struct llcb *);

/* -------------------------------------------------------------------------- */

struct lle *ll_getcp (struct llcb* p)
{
    return (p->current);
}

/* -------------------------------------------------------------------------- */

void
ll_setcp (struct llcb* p, struct lle* ncp)
{
    p->current = ncp;
}

/* -------------------------------------------------------------------------- */

void      ll_block (struct llcb* p, char* name, int value)
{
    printf ("-------------\n");
    printf ("%s returned hex %X\n", EV_NS(name), value);
    printf ("Pointer at: %X\n", p);
    printf ("\n");
    printf ("    first: %X\n", p->first);
    printf ("     last: %X\n", p->last);
    printf ("  current: %X\n", p->current);
    printf ("available: %X\n", p->available);
    printf ("     used: %X\n", p->used);
    printf ("\n");
    if (p->current != 0)
    {
	printf ("     next: %X\n", p->current->next);
	printf ("     back: %X\n", p->current->back);
	printf ("     data: %X\n", p->current->data);
	printf ("\n");
	if (p->current->data != 0)
	    printf ("text:%s\n", EV_NS(p->current->data));
    }
}

/* -------------------------------------------------------------------------- */

void      ll_dump (struct llcb *p)
{
    int       i;
    struct lle *pnt;

    printf ("---- Start of Dump ---------\n");
    printf ("    first: %X\n", p->first);
    printf ("     last: %X\n", p->last);
    printf ("  current: %X\n", p->current);
    printf ("      cut: %X. n_cut: %d\n", p->cut, p->n_cut);
    printf ("    flags: %X\n", p->flags);
    printf ("     used: %d out of %d.\n", p->used, p->available);
    pnt = p->first;
    for (i = 1; i <= p->available; i++)
    {
	if (i == (p->used + 1))
	    printf ("    ^^^^ End of List ^^^^\n");
	if (pnt->data == 0)
	    printf ("%4d.%8x:%8X+%8X-  (null)\n"
		    ,i, pnt, pnt->next, pnt->back);
	else
	    printf ("%4d.%8x:%8X+%8X-%8x= >>%s<<\n", i, pnt, pnt->next, pnt->back, pnt->data, EV_NS(pnt->data));
	pnt = pnt->next;
    }
    if (p->n_cut > 0)
    {
	printf ("---- Lines  cut from list ----\n");
	pnt = p->cut;
	for (i = 1; i <= p->n_cut; i++)
	{
	    printf ("%4d.%8x:%8X+%8X-%8x= >>%s<<\n", i, pnt, pnt->next, pnt->back, pnt->data, EV_NS(pnt->data));
	    pnt = pnt->next;
	}
    }
    printf ("---- End of Dump ---------\n");
}

/* -------------------------------------------------------------------------- */

void      ll_show (struct llcb *p, int offset_ll_show)
{
    if (p->current == 0)
	printf ("\nShow: current pointer is nil\n");
    else
	printf ("\nShow: %s\n", EV_NS(p->current->data + offset_ll_show));
}

/* -------------------------------------------------------------------------- */


void      ll_list (struct llcb* p)
{
    int       i;
    struct lle *pnt;

    printf ("\n");
    pnt = p->first;
    for (i = 1; i <= p->used; i++)
    {
	printf ("%s\n", EV_NS(pnt->data));
	pnt = pnt->next;
    }
}

/* -------------------------------------------------------------------------- */

char     *ll_pntr (struct llcb* p, char* t)
{
    p->used += 1;
    if (p->used > p->available)
    {
	p->current = (struct lle *) malloc (sizeof (struct lle));
	p->current->next = 0;
	p->current->back = p->last;
	p->available += 1;
	p->last->next = p->current;
    }
    else
	p->current = p->current->next;

    p->current->data = t;
    p->last = p->current;
    p->flags |= flag;
    flag = 1;
    return (p->current->data);
}

/* -------------------------------------------------------------------------- */

char     *ll_data (struct llcb* p, char* t, int s)
{
    char     *pnt;

    pnt = (char *) malloc (s);
    memcpy (pnt, t, s);
    flag <<= 1;
    return (ll_pntr (p, pnt));
}


/* -------------------------------------------------------------------------- */
char     *ll_top (struct llcb* p)
{
    char     *pnt;

    if (p->used != 0)
    {
	p->current = p->first;
	pnt = p->current->data;
    }
    else
    {
	p->current = 0;
	pnt = 0;
    }
    return (pnt);
}

/* -------------------------------------------------------------------------- */

char     *ll_bot (struct llcb* p)
{
    char     *pnt;

    if (p->used != 0)
    {
	p->current = p->last;
	pnt = p->current->data;
    }
    else
    {
	p->current = 0;
	pnt = 0;
    }
    return (pnt);
}

/* -------------------------------------------------------------------------- */

int       ll_size (struct llcb* p)
{
    p->current = p->first;
    return (p->used);
}

/* -------------------------------------------------------------------------- */

char     *ll_next (struct llcb* p)
{
    char     *pnt;

    if (p->current == 0)
	return (0);
    pnt = p->current->data;
    p->current = p->current->next;
    return (pnt);
}

/* -------------------------------------------------------------------------- */

char     *ll_back (struct llcb* p)
{
    char     *pnt;

    if (p->current != 0)
    {
	pnt = p->current->data;
	p->current = p->current->back;
    }
    return (pnt);
}

/* -------------------------------------------------------------------------- */

struct llep
{
    struct llep *next;
    struct llep *back;
    char    **data;
};
struct llcbp
{
    struct lle *first;
    struct lle *last;
    struct llep *current;
};

void      ll_show_entry (struct llcbp* p)
{
    if (p->current == 0)
	printf ("current pointer is nil\n");
    else
	printf ("%s\n", EV_NS(*p->current->data));
}


/* -------------------------------------------------------------------------- */

void
ll_cut (struct llcb* p)
{
    p->cut = p->current;     /* save pointer of first entry to cut from list */
    p->n_cut = 1;	     /* count the number of enteries to cut from list */
    while (p->current->next != 0)
    {
	p->n_cut++;
	ll_next (p);
    }
    p->used -= p->n_cut;
    p->available -= p->n_cut;
    p->current = p->cut->back;
    p->cut->back = p->last;
    p->last = p->current;
    p->last->next = 0;
}

/* -------------------------------------------------------------------------- */

void
ll_paste (struct llcb* p)
{
    if (p->n_cut == 0)
	return;
    p->last->next = p->cut;
    p->current = p->cut;
    p->current->back = p->last;
    p->last = p->current;
    p->used += p->n_cut;
    p->available += p->n_cut;
    p->n_cut = 0;
    p->cut = 0;
}

/* -------------------------------------------------------------------------- */
/*
   Remove item q from the list specified by pnt and place it immediately above
   item p.
*/
void      ll_above (struct llcb* pnt, struct lle* p, struct lle* q)
{
    q->back->next = q->next;
    if (q->next != 0)
	q->next->back = q->back;
    q->back = p->back;
    q->next = p;
    if (p->back != 0)
	p->back->next = q;
    else
	pnt->first = q;
    p->back = q;
}


/* -------------------------------------------------------------------------- */
/*
   Remove item q from the cut list specified by pnt and place it immediately below
   item p.
*/
void    ll_cut_below (struct llcb* pnt, struct lle* p, struct lle* q)
{
/*    q = q->next;  p = p->next; */
    q->back->next = q->next;
    if (q->next != 0)
        q->next->back = q->back;
    q->back = p;
    q->next = p->next;
    if (p->next != 0)
        p->next->back = q;
    else pnt->last = q;
    p->next = q;
    pnt->current = pnt->last;  /* move cp to last node added */
    pnt->n_cut--;
    pnt->used++;
    pnt->available++;
}

/* -------------------------------------------------------------------------- */

void
ll_omit (struct llcb* p)
{
    if (p->current != 0)
    {
	ll_cut_below (p, p->last, p->current);
/*	ll_above (p, p->last, p->last->back);*/
        p->available--;
	p->used--;
    }
}

/* -------------------------------------------------------------------------- */

void      ll_sort_data (struct llcb* p, int sort_type)
{
    int       n_ref, n_cmp, i, j;
    struct lle *ref, *cmp, *save_cmp;
    int       x;

    if (p->used < 2)
	return;
    ref = p->first;
    n_ref = p->used - 1;
    while (n_ref != 0)
    {
	cmp = ref->next;
	n_cmp = n_ref;
	while (n_cmp != 0)
	{
	    switch (sort_type)
	    {
	    case 0:
		x = strcmp (ref->data, cmp->data);
		break;
	    case 1:
		x = strcmp (&ref->data[offset], &cmp->data[offset]);
		break;
	    case 2:
		x = memcmp (&ref->data[offset], &cmp->data[offset], size);
		break;
	    case 3:
		x = strcmp (ref->data, cmp->data);
		break;
	    }
	    if (x >= 0)
	    {
		save_cmp = cmp->back;
		ll_above (p, ref, cmp);
		ref = cmp;
		cmp = save_cmp;
	    }
	    cmp = cmp->next;
	    n_cmp--;
	}
	ref = ref->next;
	n_ref--;
    }
    p->last = p->first;
    p->current = p->first;
    i = p->used;
    for (j = 1; j < i; j++)
	p->last = p->last->next;
}

/* -------------------------------------------------------------------------- */
/*
	Use to sort the first string in the users data struct.
*/
void      ll_sort (struct llcb* p)
{
    ll_sort_data (p, 0);
}

/* -------------------------------------------------------------------------- */

/* -------------------------------------------------------------------------- */
/*
ll_to_tree(struct llcb* pnt)
{
	int i,j,k;

	for (i=1;i<=p->used;i++)
	{
		j = 0;
		while( xxxx
	}
}
--------
ll_lookup(struct llcb* pnt,char* symbol);
{
}
--------------
ll_to_list(struct llcb pnt)
{
}
*/
