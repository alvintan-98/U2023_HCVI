/* 
 * Dseg.c  --  Routines for allocating and initializing variables in the 
 *             the data segment 
 *
 *          Copyright 1988 - 1991, LTX Corporation
 *
 *  REVISION HISTORY : most recent first     
 *
 *  02-06-11    ming    Changed the length of DINIT terminator from WORD to
 *                         LWORD. -- ALIGNMENT project
 *  02-06-10    phu     Modified internal_syms to be SYMBOL_LL data type.
 *  02-03-11    phud    Used dynamic_cast to downcast class-based pointer.
 *                      (in empty_struct_dinit() ).
 *  97-01-31    bobg    SPR 9760: In dalloc(): In while-loop, added check 
 *                        for find_dsize() returning NULL.
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  03/03/95    jhp added debug_dseg switch that will print out each dinit
 *                  record as it is created along with the current source
 *                  line.  This allows one to connect dinit records with
 *                  their source (necessary when trying to compare .vti files)
 *  01/01/95    Ken Changed bool to bool_val for gnu 94q4 compiler quirk
 *  27-July-94  alb changed make_gen_dinit to use varargs so it will work on
 *                  the SUN
 *  11-May-94	bsa	There was an assignment to an integer type of
 *			the value NULL.  Since NULL on the Sun is a
 *			(void *) pointer, the compiler got pretty upset.
 *			I changed this to zero (which IS an integer).
 *  03-10-94	alski	Changed send_dilist to use a STRM class object
 *			rather than a function.
 */
 
#include <util/ltx_trans_path.h>
#include <stdarg.h>
#include <stdlib.h>

#include "include/dseg.h"
#include "include/lex.h" 
#include "include/util.h"
#include "include/ll.h"
#include "include/heap.h"
#include "include/cedsubs.h"
#include "include/util.h"
#include "include/subs.h"
#include "include/panic.h"
#include "include/globals.h"
#include "include/debugger.h"
#include "include/ltx2_debug.h"
#include "include/ltx2_error.h"
#include "include/gdmp_lib.h"
#include "include/gsym.hxx"
#include "include/statement.h"

//for debug purpose
EXPORT BOOL         debug_dseg   = NO;

 
/* The table and associated pointers used to search for items to 
 * allocate 
 */
#define DTAB_SIZE   256
PRIVATE DSIZE_LL   *dtab[DTAB_SIZE] = {NULL}; 
PRIVATE LWORD   date = 21; 
PRIVATE DITEM   *old_item = NULL; 
PRIVATE DITEM   *new_item = NULL; 
PRIVATE DITEM   *big_pos = NULL;
PRIVATE LWORD   dseg = 0;
PRIVATE LWORD   free_space = 0;
/*PRIVATE BOOL    static_dumped = NO ;*/

/* Lists of Data Initialization Records -- The static list consists 
 * of all the constant and static initializations.  This list 
 * is sent down only when an on_load sequence is requested (or the 
 * VTI file is generated.  The global list has to be sent down every 
 * time it changes (since the TC keeps a copy).  The new list  
 * consists of all the static and constant initializations that 
 * have changed since the last time.  This list is sent down every  
 * time but thrown away after each time. 
 */
EXPORT DI_LIST *static_di = NULL;
EXPORT LWORD    static_size = 0; 
EXPORT BOOL     static_change = NO;
EXPORT DI_LIST *global_di = NULL;
EXPORT LWORD    global_size = 0; 
EXPORT BOOL     global_change = NO;
EXPORT DI_LIST *new_di    = NULL;
EXPORT LWORD    new_size;

/* Various constants 
 */ 
#define OLD         20      /* age an item must be before it can be removed 
                               from the free list */ 
#define MAX_SEARCH  5       /* maximum number of items to search for a data 
                               initialization match */
#define BIG         256     /* items greater than this size get old faster */ 
#define BIG_PENALTY 15      /* initial age of a big item */

#define MIN_DSEG_GROW   1020      /* minimum amount of data to get  
                                     each time the data segment is  
                                     emptied. Make sure it's a multiple of 4 */ 

PRIVATE VOID  add_item(DITEM *di);
PRIVATE VOID  clear_dtab();
PRIVATE DINIT *empty_string_dinit(SYMBOL *sym);
PRIVATE DINIT *empty_struct_dinit(SYMBOL *sym);
PRIVATE VOID  remove_item(LWORD size, DSIZE *di_list, DITEM *di);
PRIVATE WORD  sym_class_to_dinit_typ(SYMCLASS sym_class);
PRIVATE DINIT *val_to_dinit(TDEF typ, VAL val, INT size);


/*-h-   WORD hash (size) 
 * 
 *      LWORD       size            - size of item 
 * 
 *      Hash returns the hashed value of the size.   
 */ 
 
#define hash(sze) (((sze) & 0x01fe) >> 1) 


/*-h-   LCOUNT dalloc (size, dinit) 
 * 
 *      LWORD       size        - size of item desired (in bytes) Any  
 *                                necessary alignment will be handled by dalloc
 *      DINIT       *dinit      - initialization record for item, NULL pointer 
 *                                indicates no intialization
 * 
 *      Dalloc returns the address in the data segment of the requested 
 *      item.  If new initializations are required they are added into the 
 *      initialization list. 
 * 
 *      Because items and their initialization will be often returned and then 
 *      asked for again, a hash table (hash on size) is used to look for a 
 *      perfect match.  If a perfect match is not found, then the following 
 *      three techniques are used (in order) to allocate space: 
 * 
 *              1) Hash table lookup for an item twice the size 
 *              2) First fit in a list of items ordered by length of time 
 *                 since freed.
 *              3) Increasing the size of the data segment
 */
 
LCOUNT dalloc (LWORD size, DINIT *dinit)
    { 
    DSIZE   *h;
    DITEM   *di;
    DITEM   *item;
    DITEM   *last;
    DITEM   *temp;
    DITEM   *no_init;
    LCOUNT  address = 0;

    /*insure that all sizes are a multiple of 4 bytes*/
    /* the smallest unit of allocation is 4 bytes */
    size = lwalign(size);

    date++;
    free_space -= size;

  /*look for a perfect match*/ 
    h = find_dsize (size); 
    if (h)
        { 
        item = search_dinit (&h->item_list, dinit, &no_init);
        if (!item) 
            {
            item = no_init ? no_init : h->item_list.head(); 
            change_dinit (item->address, item->dinit, dinit);
            }                               

        remove_item (size, h, item);
        item->size = 0;   /* we don't free this because it is still on the threaded 
                            free list */

/*      just set the address of dinit record to be the same 
 *      as the item->address since dinit will be used by the caller 
 *      of this routine           
 */
         if ( dinit )
               dinit->address = item->address ;           

       return (item->address);
        }

  /*look for a fit on the free list*/ 
    last = (DITEM *)NULL; 
    di = old_item;
    while (di && ((date - di->bday) > OLD))
        {
        if (!di->size) 
            { 
            if (last) 
                last->thread = di->thread; 
            else 
                old_item = di->thread;
            if (big_pos == di) 
                big_pos = last ? last : old_item; 
            if (new_item == di) 
                new_item = last;
            temp = di; 
            di = di->thread;
            lfree ((char *)(temp->dinit));
            delete temp;
            }
        else if (di->size > size) 
            {
            h = find_dsize (di->size);            
            if (!h)
                break;
            remove_item (di->size, h, di); 
            address = di->address; 
            di->address += size;  
            di->size -= size;
            change_dinit (address, di->dinit, dinit);  
            di->dinit = NULL; 
 
            add_item (di);            
            return (address); 
            }
        else /* keep searching */ 
            {
            last = di; 
            di = di->thread;
            } 
        }

  /*allocate some new space*/ 
    address = ds_alloc (size);   
    add_dinit (address, dinit, YES );
    return (address);
    }


/*-h-   VOID dfree (address, size, dinit)
 * 
 *      LWORD       address         - address of space to release
 *      LWORD       size            - number of bytes to release 
 *      DINIT       *dinit          - data initialization record for space 
 *                                    NULL indicates no initialization 
 * 
 *      Dfree releases the specified space so that it can be reused   
 * 
 *      NOTE       
 *         12-sep-89   NDG   :  dfree only if address > 0 
 *                              sometimes if statement was in error     
 *                              because of comunications problems 
 *                              and the dinit left with either zero address or 
 *                              negative!!?. In the process of remove this 
 *                              statement we try to dfree the symbol....
 *
 *         27-dec-88   NDG   :  allow 03-oct-88. it will make
 *                              editing of lines work faster since
 *                              constant di records can be reused 
 *                              and therefore not need to be removed
 *                              from static_di lists
 *
 *         03-oct-88   NDG   :  temporarily dissallow the keeping of const 
 *                              dinit records in order to check remove_dinit
 *                              and dtab; I think it is an optimization that
 *                              we can afford not to do.
 *
 *         29-sep-88   NDG   :  if the dinit type is di_const  then keep the
 *                              dinit record as part of the item in dtab.
 *                              chances are that we are going to need it 
 *                              as it is during dalloc time 
 *                              i.e if we recompile a line without change it
 *                                  and it has a constant literal defined in it
 *                              
 */ 
 
VOID dfree (LWORD address, LWORD size, DINIT *dinit)
    { 
    DITEM   *di;

       /* the smallest unit of allocation is 4 bytes */ 
       size = lwalign (size);

       /*create a descriptor of the free space*/ 
       di = new DITEM; 
       di->address = address; 
       di->size = size; 
       if (dinit) 
          {    

           /* make sure that dinit->address is != 0 */
           if ( (LCOUNT)(dinit->address) == 0 )  /* illformed dinit */
               { 
               delete di;
               remove_dinit (dinit); 
               return;
               }

 
           if (dinit->typ & DI_CONST) 
               {
               di->dinit = (CAST_OK DINIT *) calloc (1, (WORD) dinit_size(dinit)); 
               memcpy ( (BYTE *) di->dinit, (BYTE *)dinit, dinit_size(dinit));    
               di->dinit->address = address; 
               } 
           else 
            /* static or global -- should just throw away */
               {                                                       
               remove_dinit (dinit); 
               }
          } 
        
      /*put the item into the hash table*/ 
      add_item (di); 
 
     /*add the item into the threaded list*/ 
     di->bday = date;
     if (size > BIG) 
        {
        di->bday -= BIG_PENALTY; 
        if (!old_item) 
            old_item = new_item = big_pos = di; 
        else /* there is a list */
            if (di->bday < old_item->bday) 
                {
                di->thread = old_item;
                old_item = big_pos = di;
                }
            else /* shouldn't go at beginning of list */ 
                {
                while (big_pos->thread && (big_pos->thread->bday < di->bday)) 
                    big_pos = big_pos->thread; 
                di->thread = big_pos->thread; 
                big_pos->thread = di; 
                if (new_item == big_pos) 
                    new_item = di;
                big_pos = di;
                } 
        }
     else /* small item */ 
        { 
        if (new_item) 
            {
            new_item->thread = di; 
            new_item = di; 
            }
        else 
            old_item = new_item = big_pos = di;
        }  
 
 
    }

/*-h-   VOID add_item (di) 
 * 
 *      DITEM       *di         - item to add to dtab hash table 
 * 
 *      Add_item adds the specified item to the dtab hash table in 
 *      the appropriate position.  No new storage is allocated for di.
 */ 
 
VOID add_item (DITEM *di)

{ 
    
    DSIZE   *h;
    DSIZE_LL *l = dtab[hash(di->size)];
    
    h = find_dsize (di->size);
    
    if (h) 
    { 
        h->item_list.insert(di);
    } 
    else /* currently no items of this size */ 
    {
        h = new DSIZE;
        h->item_list.insert(di);
        
        if (l == NULL)
            dtab[hash(di->size)] = l = new DSIZE_LL;
        l->insert(h);
    }
    
}

/*-h-   VOID remove_item (size, di_list, di) 
 * 
 *      LWORD       size        - size of item 
 *      DSIZE       *di_list    - list of items of 'size' 
 *      DITEM       *di         - item to be removed 
 * 
 *      Remove_item removes di from di_list.  If di_list
 *      is then empty, it is removed from the dtab hash table list 
 */ 
 
VOID remove_item (LWORD size, DSIZE *di_list, DITEM *di)   
{ 
    if ( di_list->item_list.del(di) )
    {
        if (di_list->item_list.empty())
        {
            if (dtab[hash(size)]->del(di_list))
                delete di_list;  
            else 
                debug_pf ("Warning : Tried to remove nonexistent di_list from dtab ( in remove_item )\n");
        }
    }
    else
       debug_pf ("Warning : Tried to remove nonexistent item from di_list ( in remove_item )\n");
    }


 /*-h-   VOID clear_dtab () 
 * 
 *      Clear the dtab hash table which manages the data segment area.
 */ 
 
VOID clear_dtab () 
    { 
 
    for (INT i = 0; i < DTAB_SIZE; i++) 
        {
        if (dtab[i]) 
            dtab[i] = NULL; 
        } 
    }


/*-h-   DSIZE *find_dsize (size) 
 * 
 *      LWORD       size        - size of list to find 
 * 
 *      Find_dsize returns a pointer to the hashtable element of 'size' 
 *      If there is no such element, NULL is returned. 
 */ 
 
DSIZE *find_dsize (LWORD size)

{ 
    DSIZE_LL   *h = dtab[hash(size)];
    DSIZE *t; 
   
    if (!h) 
	return (NULL);

    for (t = h->iterate(); t; t = h->next()) 
        if ( t->item_list.head() && ((t->item_list.head())->size == size) ) 
            return (t); 
 
    return (NULL);
}

/*-h-   DITEM *search_dinit (list, dinit, no_init) 
 * 
 *      DITEM       *list       - lists of items to examine for data init match
 *      DINIT       *dinit      - initialization to look for 
 *      DITEM       **no_init   - item in list with no initialization record
 * 
 *      Search_dinit looks for an initialization match in a list of 
 *      free items of the correct size.  It returns the matching item or 
 *      NULL, if no match is found.  If no match is found, but an 
 *      item with no data initialization record is found, that item 
 *      is returned in no_init as a best second choice.  This attempts
 *      save initialized records till their exact match is found.  Only  
 *      a certain number of items will be examined to find a match.
 */ 
 
DITEM *search_dinit (DITEM_LL *list, DINIT *dinit, DITEM **no_init)
    { 

    COUNT   items; 
    DITEM   *di;
    LWORD   cmp_size;    /* Size of data to compare to determine equality */
 
    *no_init = (DITEM *)NULL;
    for (items = MAX_SEARCH, di = list->iterate(); di && items; items--, di = list->next())
        {
        if (!di->dinit && !dinit) 
            return (di); 
        else if (di->dinit && dinit) 
            {
            cmp_size =  dinit->len + sizeof (dinit->typ) + sizeof (dinit->len) +
                sizeof (dinit->elem_type) + sizeof (dinit->option); 
            if (memcmp ( (BYTE *)&di->dinit->typ, (BYTE *)&dinit->typ, cmp_size) == 0 )
            return (di); 
            }
        else if (!di->dinit) 
            *no_init = di;
        } 
 
    return (NULL);
 
    }

/*-h-   VOID change_dinit (address, old_dinit, new_dinit)) 
 * 
 *      LWORD   address         - address to start initialization
 *      DINIT   *old_dinit      - old data initialization record  
 *      DINIT   *new_dinit      - new data initialization record 
 * 
 *      Change_dinit changes the data initialization record.   
 *      A null pointer for either old_dinit or new_dinit indicates that there 
 *      is no initialization record.
 */ 
 
VOID change_dinit (LWORD address, DINIT *old_dinit, DINIT *new_dinit)
    { 
    remove_dinit (old_dinit);        
    add_dinit (address, new_dinit, YES ) ;
    }

/*-h-   VOID remove_dinit (dinit)
 * 
 *      DINIT       *dinit          - data initialization record to remove
 * 
 *      Remove_dinit removes the specified data initialization record. 
 *      Currently only global initializations are removed because the 
 *      TC assummes that static records are only used once and thus does 
 *      not keep track of them. 
 */ 
 
VOID remove_dinit (DINIT *dinit)
    { 

    DI_LIST *dil; 

    if (dinit) 
        {
        if (dinit->typ & DI_GLOBAL) 
            {
            global_di = unlink_di (global_di, dinit->address, &dil);
            if (dil) 
                {
                global_change = YES; 
                global_size -= dinit_size (dinit);
                lfree ( (char *)(dil->dinit)); 
                lfree ( (char *)dil); 
                }
            else 
                debug_pf ("Warning : Tried to remove nonexistent global di at %x\n", dinit->address);
            } 
        else if (dinit->typ & DI_CLASS)  /* Do nothing */
            ;
        else  /* must be in static or const list (const has DI_CONST set or is typ 0) */

            { 
            new_di = unlink_di (new_di, dinit->address, &dil);
            if (dil) 
                {
                new_size -= dinit_size (dinit); 
                lfree ( (char *)dil); 
                }

            static_di = unlink_di (static_di, dinit->address, &dil);
            if (dil) 
                {
                static_change = YES; 
                static_size -= dinit_size(dinit);
                lfree ( (char *)(dil->dinit));
                lfree ( (char *)dil); 
                } 
            else 
                debug_pf ("Warning : Tried to remove nonexistent static di at %x\n", dinit->address);

            }            
        }
    } 
 
/*-h-   DI_LIST *unlink_di (list, address, item) 
 * 
 *      DI_LIST     *list       - list to remove di from 
 *      LCOUNT      address     - address of di to remove 
 *      DI_LIST     **item      - item in list that was removed 
 *                                (returned) 
 * 
 *      Unlink_di removes the di record that initializes an item 
 *      at 'address' from the list.  It returns a pointer to the 
 *      new list and to the item removed.  The item is NOT freed. 
 */ 
 
DI_LIST *unlink_di (DI_LIST *list, LCOUNT address, DI_LIST **item)
    { 
    DI_LIST     *dil;
    DI_LIST     *last;

    for (last = (DI_LIST *)NULL, dil = list; dil; last = dil, dil = dil->next) 
        if ((int)dil->dinit->address == address) 
            break; 

    if (dil) 
        {
            if(last == NULL)
                list = dil->next;
            else
                last->next = dil->next; 
            *item = dil; 
        } 
    else 
        *item = (DI_LIST *)NULL;

    return (list);
    }


/*-h-   VOID add_dinit (address, dinit, flag_new) 
 * 
 *      LWORD       address         - address to initialize 
 *      DINIT       *dinit          - data initialization record 
 *      BOOL        flag_new        - YES -> allocate dinit in the new_di list
 * 
 *      Add_dinit adds a data initialization record to the proper
 *      list of such records.  It will allocate new space for this purpose. 
 *      All of the statics/constants and globals are kept in separate lists.  
 *      The new statics and constants are kept in another list.  
 */ 
 
VOID add_dinit (LWORD  address, DINIT *dinit, BOOL flag_new)
    { 
    DINIT   *di;
    DI_LIST *dil; 
    LWORD   size;

    if (dinit) 
        {
        dil = (DI_LIST *) calloc (1, sizeof (DI_LIST)); 
        size = dinit_size (dinit);
        dil->dinit = di = dinit;
        di->address = dinit->address = address; 

        if (debug_dseg)
            {
            TEXT *txt;
            if (!cur_s)
                txt = cur_line_txt();
            else
                txt = cur_s->txt ? cur_s->txt : cur_line_txt();
            debug_pf ("dinit from statement '%s'\n", txt);
            dump_dinit (dinit);
            }

        if (di->typ & DI_GLOBAL) 
            {    
             dil->next = global_di; 
             global_di = dil; 
             global_change = YES; 
             global_size += size;
            } 
        else if (di->typ & DI_CLASS)   /* Do nothing */
            ;    
        else /* must be static or const (const has DI_CONST set or is typ 0) */
            {
             dil->next = static_di; 
             static_di = dil;
             static_change = YES; 
             static_size += size; 
             if ( flag_new ) 
                {
                 dil = (DI_LIST *) calloc (1, sizeof (DI_LIST)); 
                 dil->dinit = di; 
                 dil->next = new_di; 
                 new_di = dil; 
                 new_size += size; 
                }
            }
        }



    }

/*-h-   SYMBOL *init_internal_const (size, dinit) 
 * 
 *      LWORD       size        - size of constant (bytes) 
 *      DINIT       *dinit      - initialization record 
 * 
 *      Init_internal_const gets an internal symbol and  
 *      allocates initialized space in the data segment for it.
 */ 
 
SYMBOL *init_internal_const (LWORD size, DINIT *dinit)
    { 
    SYMBOL  *sym;  
 
    sym = get_internal_sym();
    sym->sym_class = SC_CONST;
    sym->flags = ST_INTERNAL; 
    sym->offset = dalloc (size, dinit); 
    sym->dinit = dinit;
    sym->size = (WORD)size;
    sym->nsize = 0; 
 
    return (sym); 
    }


/*-h-   VOID dump_dtab () 
 * 
 *      Dump_dtab dumps the hash table used to manage the data segment 
 *      area. 
 */ 
 
VOID dump_dtab () 
    { 
 
    DITEM    *har[20];
    DSIZE    *h;
    DSIZE_LL *h_list;
    COUNT   har_size;
    BOOL    empty;    
    COUNT   i;
    COUNT   j;

    printf( " dump_dtab ");
    for (i = 0; i < DTAB_SIZE; i++) 
        if ( (h_list = dtab[i]) ) 
            { 
            printf ("%-6d", i); 
            for (har_size = 0, h = h_list->iterate(); h; h = h_list->next(), har_size++) 
                {
                    if ( !h->item_list.empty() )
                        {
                            printf ("%10d        ", (int)(h->item_list.head())->size);
                            har[har_size] = h->item_list.head();
                        }
                    else
                        {
                            printf ("%10d        ", 0);
                            har[har_size] = NULL;
                        }
                } 
            printf ("\n"); 
            do 
                { 
                empty = YES; 
                for (j = 0; j < har_size; j++) 
                    { 
                    if (har[j]) 
                        { 
                        if (empty)
                            printf ("%16d   %6X    ", (int)har[j]->address, (unsigned int)har[j]->dinit); 
                        else
                            printf ("%5d   %6X    ", (int)har[j]->address, (unsigned int)har[j]->dinit); 
                        har[j] = static_cast<DITEM *>(har[j]->nxt);
                        empty = NO;
                        }
                    else
                        printf ("                  "); 
                    } 
                printf ("\n");
                } while (!empty);
            } 
 
    }

/*-h-   VOID dump_thread () 
 * 
 *      Dump_thread dumps the threaded list of data segment 
 *      items 
 */ 
 
VOID dump_thread () 
    { 
    DITEM   *di; 
 
    printf ("Date = %d\n", (int)date);
    for (di = old_item; di; di = di->thread) 
        { 
        printf ("%5d  %5d  %5d", (int)di->address, (int)di->size, (int)di->bday);
        if (di == big_pos)  
            printf ("  Big pos\n"); 
        else 
            printf ("\n"); 
        } 
    }

 
/*-h-   DINIT *make_dinit (sym, init, val) 
 * 
 *      SYMBOL      *sym        - symbol to make data initialization
 *                                record for 
 *      BOOL        init        - YES if there is an initialization 
 *                                value for this symbol 
 *      VAL         val         - initial value
 * 
 *      Make_dinit returns a data initialization record for the 
 *      specified symbol.  It does its own calloc, so none is 
 *      necessary in the caller. 
 */ 
 
DINIT *make_dinit (SYMBOL *sym, BOOL init, VAL val)
{ 
    DINIT       *di = NULL;
    DINIT_ZERO  *dz;
    LCOUNT      len;

    // Handle explicit initialization (if any)
    if (init) 
        {
        di = val_to_dinit(sym->typ, val, sym->size);
        di->typ |= sym_class_to_dinit_typ(sym->sym_class);
        di->elem_type = sym->typ.base_typ;
        return di; 
        }

    // Handle default initialization
    switch (sym->sym_class)
        { 
        case SC_STATIC:
            if (sym->typ.base_typ & ST_STRING)            
                di = empty_string_dinit(sym);
            else if (sym->typ.base_typ & ST_STRUCT) 
                di = empty_struct_dinit(sym);
            if (!di) 
                { 
                len = sizeof(DINIT_ZERO); 
                di = (DINIT *) calloc(1, (WORD)(sizeof(DINIT_H) + len)); 
                dz = (DINIT_ZERO *) di->data; 
                dz->size = b_size_sym(sym); 
                di->address = sym->offset; 
                di->len = len;
                di->typ = DI_ZERO;
                }
            break;
 
        case SC_CLASS:
        case SC_GLOBAL:
        case SC_LOCAL:
            if (sym->typ.base_typ & ST_STRING) 
                di = empty_string_dinit(sym);
            else if (sym->typ.base_typ & ST_STRUCT) 
                di = empty_struct_dinit(sym);
            else
                di = NULL;
            break;
 
        default:
            di = NULL;
            break;
        }
 
    if (di)
        {
        di->typ |= sym_class_to_dinit_typ(sym->sym_class);
        di->elem_type = sym->typ.base_typ;
        }

    return di; 
}


/*-h-   WORD sym_class_to_dinit_typ(SYMCLASS sym_class)
 * 
 *      SYMCLASS    *sym_class    - symbol class
 * 
 *      Converts symbol class to appropriate DINIT typ. 
 */ 
 
WORD sym_class_to_dinit_typ(SYMCLASS sym_class)
{
    switch (sym_class)
        {
        case SC_CLASS:
            return DI_CLASS;

        case SC_GLOBAL:
        case SC_LOCAL:
            return DI_GLOBAL;

        case SC_STATIC:
            return DI_STATIC;

        default:
            return 0;
        }
}


/*-h-   DINIT *empty_string_dinit (sym) 
 * 
 *      SYMBOL      *sym        - string symbol 
 * 
 *      Empty_string_dinit returns a pointer to a data initialization 
 *      record for a string type.  The type field will not be 
 *      filled in. 
 */ 
 
DINIT *empty_string_dinit (SYMBOL *sym)
    {

    DINIT       *di;
    R_DREC      *rd; 
    DOFFSET     *doff; 
    DREC        *drec;
    DR_OFFSET   *dr;
    LWORD       len;
    INT         slen;

  /*calculate individual string maxlens */
    slen = sym->size - 2; 
    if (slen > 255) 
        slen = 255;

    if (sym->typ.dim) 
        {
        len = sizeof (DOFFSET_H) + sizeof (R_DREC_H) + sizeof (DREC_H) 
            + sizeof(LWORD) // one WORD data; one WORD padding.
            + sizeof (R_DREC_H) + sizeof (DREC_H)
            + sizeof(LWORD) // one WORD data; onw WORD padding.
            // 3 terminator LWORDs: 2 for two R_DRECs and 1 for whole record.
            + 3 * sizeof(LWORD);
        di = (CAST_OK DINIT *) calloc (1, (WORD)(sizeof(DINIT_H) + len)); 
        doff = (CAST_OK DOFFSET *) di->data;
        doff->offset = 0 | DI_LONG | DI_OFFSET; 
        rd = (CAST_OK R_DREC *) doff->data; 
        rd->rc = num_elements (sym->typ.dim) | DI_LONG | DI_RC; 
        drec = (CAST_OK DREC *) rd->data; 
        drec->len = 2;
        *(BYTE *)&drec->data[0] = (BYTE)slen; // first byte is maxlen. Note: slen cannot be greatere 255!
        *((BYTE *)&drec->data[0] + 1) = 0; // second byte is len
        //drec->data[1] is pad, we don't care about it's value(init 0)
        rd = (CAST_OK R_DREC *) &drec->data[2];
        rd->rc = btow (sym->size-2) | DI_LONG | DI_RC; 
        drec = (CAST_OK DREC *) rd->data; 
        drec->len = 2;
        drec->data[0] = 0; //second word, need to pad one word
        //drec->data[1] is a pad
        //the following three, first one is the terminator for the second R_DREC, second
        //one is the terminator for the first R_DREC, last one is the terminator for the
        //whole DINIT
        drec->data[2] = drec->data[3] = 0; // R_DREC terminator.
        drec->data[4] = drec->data[5] = 0; // R_DREC terminator.
        drec->data[6] = drec->data[7] = 0; // record terminator.
        } 
    else /* not an array */ 
        { 
        len = sizeof(DR_OFFSET_H)
            + sizeof(WORD) // data
            + sizeof(WORD) // padding
            + sizeof(LWORD); // record terminator
        //pad one WORD, calculated in len
        di = (CAST_OK DINIT *) calloc (1, (WORD)(sizeof(DINIT_H) + len)); 
        dr = (CAST_OK DR_OFFSET *) di->data; 
        dr->offset = 0 | DI_LONG | DI_OFFSET; 
        dr->len = 2;
        *(BYTE *)&dr->data[0] = (BYTE)slen; // first byte is maxlen. Note: slen cannot be greatere 255!
        *((BYTE *)&dr->data[0] + 1) = 0; // second byte is len
        //dr->data[1] is pad
        dr->data[2] = dr->data[3] = 0; //init record terminator
        }

    di->address = sym->offset; 
    di->len = len;
    di->elem_type = sym->typ.base_typ;

    return (di); 
    } 
 
/*-h-   DINIT *empty_struct_dinit (sym) 
 * 
 *      SYMBOL      *sym        - struct symbol 
 * 
 *      Empty_struct_dinit returns a pointer to a data initialization 
 *      record for a struct type.  The type field will not be 
 *      filled in. 
 *      If there are no strings in the struct, will return NULL.
 *
 *      IMPORTANT (BOBG): This code is not general-purpose yet.  
 *          It is currently used for testing Cadence test method work 
 *          (DLB data structures).  Only the initialization of local structs
 *          containing strings is done currently.  The initialization of static
 *          and global structs containing strings is not done properly in these
 *          cases since the non-string fields of such structs need to be zeroed
 *          out.
 *   
 */ 


//note: this function may have a bug now, I'll talk about it with Bob later. - yux
DINIT *empty_struct_dinit (SYMBOL *sym)
    {
    DR_OFFSET     *dr;
    WORD          *dinit_ptr;
    LWORD         len;
    WORD          *offset, *slen;
    GSYM          *gsym;
    STMT_SYM_LIST *ssl;
    DINIT         *di = NULL;

    gsym = sym->gsym;
    if (!gsym)
        return NULL;
    
    int nstrings = 0;
    for (ssl = gsym->get_entries(); ssl; ssl = ssl->next)
        {
        if (ssl->sym->typ.base_typ & ST_STRING)
            nstrings++;
        }

    if (nstrings == 0)
        return NULL;
        
    offset = (WORD *) calloc(1, nstrings * sizeof(WORD)); 
    slen   = (WORD *) calloc(1, nstrings * sizeof(WORD)); 

    // Compute offset and slen (string length) arrays to use in dinit loop
    int i = 0;
    for (ssl = gsym->get_entries(); ssl; ssl = ssl->next)
        {
        SYMBOL *sym1 = ssl->sym;; 
        if (sym1->typ.base_typ & ST_STRING)
            {
            offset[i] = sym1->offset;
            len = sym1->size - 2; 
            if (len > 255) 
                len = 255;
            slen[i] = len;
            i++;
            }
        }

    // nstructs = number of structures in array (if no array, then == 1)
    int nstructs = 1;
    for (DIM_LIST *dim = sym->typ.dim; dim; dim = dim->next) 
        nstructs *= dim->hi;

    if (nstructs * sym->size > 65537)
        p_error(STRUCT_INIT_TOO_LARGE, sym->name);

    //this size is good, it's aligned on LWORD size
    len = nstructs * nstrings * (sizeof(DR_OFFSET_H) + sizeof(LWORD)/*data+padding*/)
        + sizeof(LWORD); // record terminator.
    di = (CAST_OK DINIT *) calloc(1, sizeof(DINIT_H) + len); 
    di->address = sym->offset; 
    di->len = len;
    di->elem_type = ST_STRUCT;
    dinit_ptr = di->data;

    // The dinit loop, which creates most of the DINIT record
    // NOTE: Since we are only using this for testing the Cadence Test Methods
    //       project code, we will only need to handle structures with strings
    //       from enVision.  If we want to complete our implementation,
    //       we'd have to initialize the values between the strings to
    //       zero, which means we would have to modify our "len" calculation
    //       above.  Could we send two DINIT records to do this more efficiently?
    int entry_offset = 0;
    for (i = 0; i < nstructs; i++)
        {
        for (int j = 0; j < nstrings; j++)
            {
            dr = (CAST_OK DR_OFFSET *) dinit_ptr;
            dr->offset = (entry_offset + offset[j]) | DI_LONG | DI_OFFSET; 
            dr->len = 2; 
            dr->data[0] = slen[j] << 8;
            //            dr->data[1] = 0; // padding
            //            dr++;
            
            // advance to next Offset/Data pair.
            dinit_ptr += btow(sizeof (DR_OFFSET_H) + sizeof (LWORD));
            }
        entry_offset += sym->size;
        }

    // record terminator
    *((CAST_OK LWORD *) dinit_ptr) = 0;
    
    return (di); 
    }


/*-h-   DINIT *val_to_dinit (typ, val, maxslen) 
 * 
 *      TDEF        typ         - type of value
 *      VAL         val         - value to create dinit for 
 *      INT         size        - size of the variable to be 
 *                                initialized.  From size field 
 *                                of symbol
 * 
 *      Val_to_dinit creates a data initialization record that 
 *      corresponds to the value specified.  The typ field of the 
 *      dinit record is not filled in.  Only non-array types are 
 *      handled.         
 *      revision history :
 *      09-jan-88  NDG   : maxlen of a string cannot be greater than 255
 */ 
 
DINIT *val_to_dinit (TDEF typ, VAL val, INT size)
    {

    WORD    bool_val ;
    WORD    wlen;
    FLOAT   f;
    BYTE    maxlen, curlen; 
    BYTE    len;

    switch (simple_type(typ.base_typ)) 
        { 
        case ST_WORD: 
        case ST_BOOLEAN:   
        case ST_SHORT:
        case ST_PIN:
        case ST_PIN_GROUP:
            bool_val = (COUNT)val.vals.val;
            return (make_gen_dinit ( (BYTE *) &bool_val, 2, NULL));

        case ST_FLOAT:
            f = val.vals.dn; 
            return (make_gen_dinit ( (BYTE *) &f, 4, NULL));            

        case ST_DOUBLE: 
            return (make_gen_dinit ( (BYTE *) &(val.vals.dn), 8, NULL)); 

        case ST_INTEGER: 
        case ST_LWORD: 
            return (make_gen_dinit ( (BYTE *) &(val.vals.val), 4, NULL));
                                              
        case ST_SET: 
            return (make_gen_dinit ( (BYTE *) val.vals.set.setptr,  
                    (bit_to_word (val.vals.set.setlen) * 2), NULL));

        case ST_STRING: 
            maxlen =  (size > 257 ? 255 : size - 2 );    
            curlen = val.vals.str.slen;
            len    = walign (curlen);
            return (make_gen_dinit (&maxlen, 1, &curlen, 1,  
                    val.vals.str.sptr, len, NULL));

        case ST_LIST: 
        case ST_PIN_LIST: 
            wlen = val.vals.list.list_len; 
            return (make_gen_dinit ( (BYTE *) &wlen, 2, val.vals.list.listptr,
                    wlen * 2, NULL)); 
 
        default: 
            panic ("Unknown type in val_to_dinit: %d", typ.base_typ); 
            return (NULL); 
        } 
     
    }


/*-h-   DINIT *make_gen_dinit (ptr, len, ..., NULL) 
 * 
 *      BYTE        *ptr        - bytes to initialize 
 *      INT         len         - number of bytes 
 * 
 *      Make_gen_dinit makes a simple dinit record for the 
 *      specified bytes.  It assumes an offset of zero.
 *      Any number of ptr - len pairs can be passed.  The 
 *      pairs must be terminated with a null.  The items will 
 *      be placed into the data initialization record in the 
 *      order passed.
 */ 
 
DINIT *make_gen_dinit (BYTE *ptr, /* INT len, */ ...)
    {

    INT         di_len;
    INT         total_len;
    DINIT       *di;
    DR_OFFSET   *dr;
    BYTE        *dst;
    va_list     ap; 
    BYTE       *arg;
    INT         size;
    INT         dr_len = 0;
  /*determine the total length of data*/ 
    total_len = 0; 
    va_start (ap, ptr);
    arg = ptr;

    while (arg)
        {
        total_len += va_arg (ap, INT);
        arg = va_arg (ap, BYTE *);
        }
    va_end (ap);

    /* dr_len will be multiple of sizeof(LWORD), it is the data record length */
    if (total_len & (sizeof(LWORD) - 1))
        dr_len = total_len + (sizeof(LWORD) - (total_len & (sizeof(LWORD) - 1)));
    else
        dr_len = total_len;

  /*total size is data record header + data + two terminating words*/
    di_len = sizeof (DR_OFFSET_H) + dr_len
        + sizeof (LWORD); // record terminator

  /*allocate dinit with enough room for all the data*/
    di = (CAST_OK DINIT *) calloc (1, sizeof (DINIT_H) + di_len);

  /*fill in the dinit*/
    di->len = di_len; 

  /*fill in the data record*/
    dr = (CAST_OK DR_OFFSET *) di->data;
    dr->offset  = DI_OFFSET | DI_LONG | 0;
    dr->len     = total_len;    

  /*copy in all of the data bytes*/
    dst = (BYTE *)dr->data;
    
    va_start (ap, ptr);
    arg = ptr;

    while (arg)
        { 
        size = va_arg (ap, INT);
        memcpy (dst, arg, size); 
        dst += size;
        arg = va_arg (ap, BYTE *);
        } 
    va_end (ap);
    
  /*terminate data record and list of offsets with zeros*/
    di->data[btow (di->len - 2 * sizeof(WORD))] = 0;                 
    di->data[btow (di->len - sizeof (WORD))] = 0;  

    return (di);

    }

/*-h-   LWORD get_dseg_size () 
 * 
 *      Get_dseg_size returns the size of the data segment in 
 *      bytes.  Simple now, more complex when we allow non-contiguous 
 *      data space in the debugger 
 */ 
 
LWORD get_dseg_size () 
    { 
    return (dseg); 
    } 

 
/*-h-   VOID write_dilist (fp, list) 
 * 
 *      FILE        *fp         - Pointer to file to write to 
 *      DI_LIST     *list       - Lists of DI records
 * 
 *      Write_dilist writes the specified list to the specified 
 *      file.  The last element is written with the DI_LAST flag 
 *      turned on.
 */ 
 
VOID write_dilist (FILE *fp, DI_LIST *list)

    { 
    if (list) 
        { 
        for (; list->next; list = list->next)
        fwrite (list->dinit, (int) dinit_size (list->dinit), 1, fp);
        list->dinit->typ |= DI_LAST; 
        fwrite (list->dinit, (int)dinit_size (list->dinit), 1, fp); 
        list->dinit->typ &= ~DI_LAST; 
        } 
 
    }

/*-h-   VOID send_dilist (sfun, list) 
 * 
 *      VOID        (*sfun)()   - function that can send information
 *                                to the desired place.  The calling
 *                                sequence should be sfun (ptr, size) 
 *                                where ptr points to the data and 
 *                                size is the size in bytes 
 *      DI_LIST     *list       - List of DI records 
 * 
 *      Send_dilist uses the specified function to send the  
 *      specified list.  The last element in the list is sent 
 *      with the DI_LAST flag turned on. 
 */ 
 
VOID send_dilist (STRM &strm, DI_LIST *list, STS &sts)

    { 
    if (list) 
        { 
        for (; list->next; list = list->next)
            {
            strm.write_data (list->dinit, (int)dinit_size (list->dinit), sts);
            if (!sts.ok())
                return;
            }
        list->dinit->typ |= DI_LAST; 
        strm.write_data (list->dinit, (int)dinit_size (list->dinit), sts); 
        if (!sts.ok())
            return;
        list->dinit->typ &= ~DI_LAST; 
        } 
 
    }
    
/*-h-   LWORD dseg_size () 
 * 
 *      Dseg_size returns the size of the data segment in bytes. 
 *      This size includes any currently unused space that has 
 *      been allocated. 
 */ 
 
LWORD dseg_size () 
    { 
 
    return (dseg); 
    }

/*-h- LCOUNT ds_alloc (size)
 *        LCOUNT size   -   size in bytes of space to be allocated
 *
 *    Ds_alloc simply "allocates" a space of size "size" in the
 *    data segment.  No data initialization records are generated.
 */
EXPORT LCOUNT ds_alloc ( LCOUNT size)
    {
    DITEM   *di;
    LCOUNT  address;
    LWORD   grow_size;
             
/* make sure all allocated blocks are lword aligned
 */
    size = lwalign(size);     

 again:
    if (!prog_loaded)
        {
        address = dseg; 
        dseg += size; 
        } 
    else /* in debug mode and program has been loaded */ 
        { 

        grow_size = MIN_DSEG_GROW; 

        if (size > MIN_DSEG_GROW) 
            grow_size = ((size + 0x3fe) & ~0x1ff) - 4; 
        address = grow_dseg (grow_size);                  

        if (!address) 
        /* if grow_dseg couldn't allocate address space 
         *    then we will assume that we can use dseg again
         *    providing that we ahave or will compress_statics 
         */
           goto again;    

        if ((int)grow_size > size) 
            { 
            di = new DITEM; 
            di->address = address + size; 
            di->size = grow_size - size;
            di->bday = 0;
            add_item (di); 
            if (!old_item) 
                old_item = new_item = big_pos = di; 
            else /* there is a list -- add at old end */ 
                { 
                di->thread = old_item; 
                old_item = di; 
                }
            }
        /* grow_size is always a multiple of 4 */
        dseg += grow_size;
        }

    return (address);
    }


/*-h-   VOID compress_statics_pass_1 () 
 * 
 *      Compress_statics compresses the data segment into one 
 *      contiguous space. 
 *
 */ 
 
VOID compress_statics_pass_1 () 
    { 
    SYMBOL  **htab; 
    SYMBOL  *sym = NULL;
    COUNT   i;

    SYMFLAGS    ignore;  

        dseg = get_dseg_size ();

        ignore = (ST_HIDDEN | ST_BLTINTAB | ST_EXTERNAL | ST_IMPORTED);
          
  /*    allocate each internal symbol*/ 
        
        for (sym = internal_syms ? internal_syms->iterate() : NULL; sym; sym = internal_syms->next()) 
            {

             if (sym->flags & ignore ) 
                 continue;   


              switch (sym->sym_class)
                    {
                     case SC_GLOBAL:
                     case SC_STATIC:
                     case SC_CONST:    

                         sym->offset = dseg; 
                         if (sym->dinit) 
                            {
                             sym->dinit->address = dseg;
                             add_dinit (dseg, sym->dinit, NO);  // add dinit to appropriate list
                            }
                         dseg += lwalign (b_size_sym (sym)) ;          
  
                         break;   

                     case SC_QS_FUNC:
                     case SC_FUNC:
                     case SC_TMETHOD_FUNC:
                     default:
                         break;
                     }

            }      

  /*    allocate each named symbol*/
        for (htab = *global_hash, i = HSIZE; i; i--, htab++) 
            { 
            for (sym = *htab; sym; sym = sym->next()) 
                 { 
                 if (sym->flags & ignore)
                     continue;

                 switch (sym->sym_class)
                    {
                     case SC_GLOBAL:
                     case SC_STATIC:
                     case SC_CONST:    

                         sym->offset = dseg; 
                         if (sym->dinit) 
                            {
                             sym->dinit->address = dseg;
                             add_dinit (dseg, sym->dinit, NO);  // add dinit to appropriate list
                            }
                         dseg += lwalign (b_size_sym (sym)) ;          
  
                         break;   

                     case SC_FUNC:
                     case SC_TMETHOD_FUNC:
                     default:
                         break;
                     }
                 } 
            }
     }       


/*-h-   VOID compress_statics_pass_2 () 
 * 
 *      Compress_statics_pass_2 updates the symbol offsets for all the 
 *      ignored symbols of compress_statics_pass_1 ;  
 *      ignore was  ( ST_BLTINTAB | ST_EXTERNAL | ST_IMPORTED) 
 *
 *       09-sep-88   NDG : fix compress_statics_pass_2 so that it ignores
 *                         symbols that have not been resolved
 *
 */ 
 
VOID compress_statics_pass_2 () 
    { 
    SYMBOL  **htab; 
    SYMBOL  *sym;
    COUNT   i;

    SYMFLAGS    not_ignore;
/*  09-sep-88 NDG 
 *        not_ignore = ( ST_BLTINTAB | ST_EXTERNAL | ST_IMPORTED);
 */     
    not_ignore = ( ST_RESOLVED | ST_BLTINTAB  );
/*    SYMFLAGS    on_dispute;   */  /* to be used for debugging purposes */
           
    
  /*    allocate each named symbol*/
        for (htab = *global_hash, i = HSIZE; i; i--, htab++) 
            { 
            for (sym = *htab; sym; sym = sym->next()) 
                 { 

                 if (sym->flags & not_ignore )
                     {
/* if sym->flags on_dispute then print symbol
 */
                      if ( debug_dseg )
                           d_print_symbol ( sym ) ;
 
                      switch (sym->sym_class)
                         {
                           case SC_GLOBAL:
                           case SC_STATIC:
                           case SC_CONST:    
                               /* 
                                *  All pattern symbols that are constants are also ignored.
                                *  Since we do not allocate space for constants when they
                                *  are defined, but only when they are used (in the backend),
                                *  there is no need to compress them.  Since patterns don't  
                                *  provide active_id_decl, we check that.  For safety we also
                                *  check to insure that current offset is zero so that if this
                                *  check is wrong we get a helpful message
                                */

                                if (!sym->active_id_decl)
                                    {
                                    if (sym->offset)
                                        panic ("%s: symbol %s has no active_id_decl but offset = %d",
                                               "compress_statics_pass_2", sym->name, sym->offset);
                                    break;
                                    }

                                sym->offset = sym->active_id_decl->sym->offset; 
                                if (sym->dinit) 
                                    sym->dinit->address = sym->offset;
                                break;   

                           case SC_FUNC:
                           case SC_TMETHOD_FUNC:
                           default:
                                break;
                         }
                     }                        
                 } 
            }
     }


/*-h-   VOID compress_statics_internal_module () 
 * 
 *      Compress_statics compresses the data segment into one 
 *      contiguous space for the internal_module only.  
 *     
 *      NOTE ndg 24-aug-88 : this routine should become 
 *                           absolete after the processing for
 *                           the internal module's symbol tables
 *                           includes predeclared statics i.e. test_name
 */ 
 
VOID compress_statics_internal_module () 
    { 
    SYMBOL  **htab; 
    SYMBOL  *sym;
    COUNT   i;

    SYMFLAGS    ignore;

    clear_dtab() ;  

    global_di = static_di = new_di = (DI_LIST *)NULL ;
    global_size = static_size = new_size = 0;   
    global_change = static_change = YES ;  
    old_item = new_item = big_pos = (DITEM *)NULL ;        

    dseg = 0 ;                     

/*  do not forget to reload the buildin symbols in the beggining of
 *  the data segment again 
 */
    realloc_bltin_data();
    dseg = bltin_dseg_size ;


    ignore = (ST_HIDDEN | ST_EXTERNAL | ST_IMPORTED);
          

  /*    allocate each named symbol*/
    for (htab = *global_hash, i = HSIZE; i; i--, htab++) 
        { 
        for (sym = *htab; sym; sym = sym->next()) 
             { 
             if (sym->flags & ignore)
                 continue;

             switch (sym->sym_class)
                 {
                 case SC_GLOBAL:
                 case SC_STATIC:
                 case SC_CONST:    
                     sym->offset = dseg; 
                     if (sym->dinit) 
                         {
                         sym->dinit->address = dseg;
                         add_dinit (dseg, sym->dinit, NO);  // add dinit to appropriate list
                         }
                     dseg += lwalign (b_size_sym (sym)) ;          
                     break;   

                 case SC_FUNC:
                 case SC_TMETHOD_FUNC:
                 default:
                     break;
                 }
           
             } 
        }
 
  /*allocate each internal symbol*/ 
    for (sym = (internal_syms ? internal_syms->iterate() : NULL); 
         sym; 
         sym = internal_syms->next()) 
        {
        if (sym->flags & ignore)
            continue;   

        switch (sym->sym_class)
            {
            case SC_GLOBAL:
            case SC_STATIC:
            case SC_CONST:    
                sym->offset = dseg; 
                if (sym->dinit) 
                   {
                    sym->dinit->address = dseg;
                    add_dinit (dseg, sym->dinit, YES);  // add dinit to appropriate list
                   }
                dseg += lwalign (b_size_sym (sym)) ;          
                break;   

            case SC_FUNC:
            case SC_TMETHOD_FUNC:
            default:
                break;
            }
        }      
    }
