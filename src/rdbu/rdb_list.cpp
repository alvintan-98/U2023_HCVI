
#include <stdlib.h>
#include <string.h>
#include <reg_dat.h>

/* -------------------------------------------------------------------------- */

static int offset,size;

/* -------------------------------------------------------------------------- */

void * ll_init()
{
    void * NewPtr;

    NewPtr = (void *)malloc(sizeof(llcbde));
    ((llcbde *)NewPtr)->first = NULL;
    ((llcbde *)NewPtr)->last = NULL;
    ((llcbde *)NewPtr)->current = NULL;
    ((llcbde *)NewPtr)->used = 0;
    return(NewPtr);
}

/* -------------------------------------------------------------------------- */

dir_entry * ll_getcp(llcbde * p)
{
  return(p->current);
}

/* -------------------------------------------------------------------------- */

void ll_setcp(llcbde * p, dir_entry * ncp)
{
  p->current = ncp;
}

/* -------------------------------------------------------------------------- */

void ll_data(llcbde * p, dir_entry * t)
{
    dir_entry * pnt;

    if (p->current == NULL)
      {
	  pnt = (dir_entry *)malloc(sizeof(dir_entry));
	  t->next = NULL;
	  t->back = NULL;
	  memcpy(pnt,t,sizeof(dir_entry));
	  p->current = p->first = p->last = pnt;
	  p->used = 1;
      }
    else
      {
	  p->last = (dir_entry *)malloc(sizeof(dir_entry));
	  t->back = p->current;
	  t->next = NULL;
	  memcpy(p->last,t,sizeof(dir_entry));
	  p->used += 1;
	  p->current->next = p->last;
	  p->current = p->last;
      }
}

void ll_data(llcbbd * p, board_data * t)
{
    board_data * pnt;

    if (p->current == NULL)
      {
	  pnt = (board_data *)malloc(sizeof(board_data));
	  t->next = NULL;
	  t->back = NULL;
	  memcpy(pnt,t,sizeof(board_data));
	  p->current = p->first = p->last = pnt;
	  p->used = 1;
      }
    else
      {
	  p->last = (board_data *)malloc(sizeof(board_data));
	  t->back = p->current;
	  t->next = NULL;
	  memcpy(p->last,t,sizeof(board_data));
	  p->used += 1;
	  p->current->next = p->last;
	  p->current = p->last;
      }
}


/* -------------------------------------------------------------------------- */

dir_entry * ll_top(llcbde * p)
{
    p->current = p->first;
    return(p->current);
}

board_data * ll_top(llcbbd * p)
{
    p->current = p->first;
    return(p->current);
}

/* -------------------------------------------------------------------------- */

dir_entry * ll_bot(llcbde * p)
{
    p->current = p->last;
    return(p->current);
}

/* -------------------------------------------------------------------------- */

int ll_size(llcbde * p)
{
    return(p->used);
}

int ll_size(llcbbd * p)
{
    return(p->used);
}

/* -------------------------------------------------------------------------- */

dir_entry * ll_next(llcbde * p)
{
  p->current = p->current->next;
  return(p->current);
}

board_data * ll_next(llcbbd * p)
{
  p->current = p->current->next;
  return(p->current);
}


/* -------------------------------------------------------------------------- */
// Remove item q from the list specified by pnt and place it immediately above item p.

void ll_above(llcbde * pnt, dir_entry * p, dir_entry * q)
{
    q->back->next = q->next;
    if (q->next != 0) q->next->back = q->back;  
    q->back = p->back;
    q->next = p;
    if (p->back != 0)
      p->back->next = q; 
    else
      pnt->first = q;
    p->back = q;
}

void ll_above(llcbbd * pnt, board_data * p, board_data * q)
{
    q->back->next = q->next;
    if (q->next != 0) q->next->back = q->back;  
    q->back = p->back;
    q->next = p;
    if (p->back != 0)
      p->back->next = q; 
    else
      pnt->first = q;
    p->back = q;
}

/* -------------------------------------------------------------------------- */

void ll_sort_data(llcbde * p, int sort_type)
{
  int n_ref,n_cmp,i,j;
  dir_entry *ref, *cmp, *save_cmp;
  int x;

  if (p->used < 2) return;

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
		    x = strcmp(ref->board,cmp->board);
		    break;
		  case 1:
		    x = strcmp(&ref->symbol[offset],&cmp->symbol[offset]);
		    break;
		  case 2:
		    x = strcmp(&ref->eng_init[offset],&cmp->eng_init[offset]);
		    break;
		  case 3:
		    x = strcmp(ref->crate,cmp->crate);
		    break;
		  case 4:
		    x = strcmp(ref->format,cmp->format);
		    break;
		  case 5:
		    x = memcmp(&ref->board[offset],&cmp->board[offset],::size);
		    break;
		  case 6:
		    x = (ref->base_add < cmp->base_add);
		    break;
		  case 7: 
		    x = strcmp(ref->board,cmp->board);
                    if (!x) x = strcmp(ref->symbol, cmp->symbol);
		    break;

		  case 8: 
		    x = ref->fmtSortKey > cmp->fmtSortKey ? 1 : 
                                                 ref->fmtSortKey < cmp->fmtSortKey ? -1 : 0;
                    if (!x) x = getBaseAddr(ref) > getBaseAddr(cmp) ? 1 : 
                                               getBaseAddr(ref) < getBaseAddr(cmp) ? -1 : 0;
                    break;

		  case 9: 
                    x = getBaseAddr(ref) > getBaseAddr(cmp) ? 1 : 
                                               getBaseAddr(ref) < getBaseAddr(cmp) ? -1 : 0;
		    break;
		  default:
		    x = 0;

		}
	      if (x > 0) 
		{
		    save_cmp = cmp->back;
		    ll_above(p,ref,cmp);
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
  for (j=1;j<i;j++)
    p->last = p->last->next;
}


unsigned int getBaseAddr(dir_entry* p) {
  if (((p->base_add & PSEUDO_ADDR) == PSEUDO_ADDR) || 
      ((p->base_add & 0xFF000000) == DS_PSEUDO_ADDR) ||
      ((p->base_add & 0xFF000000) == HF_PSEUDO_ADDR)) return 0xffffffff;
  
  else if (p->pin_type == FMTA32)                   return p->bd_base_add + p->offset;
                                                    
  else if (p->pin_type == SWFA32)                   return 0xfffffffe;
                                                    
  else                                              return p->base_add;
  }


void ll_sort_data(llcbbd * p, int sort_type)
{
  int n_ref,n_cmp,i,j;
  board_data *ref, *cmp, *save_cmp;
  int x;

  if (p->used < 2) return;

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
		    x = strcmp(ref->name,cmp->name);
		    break;
		  case 1:
		    x = strcmp(&ref->name[offset],&cmp->name[offset]);
		    break;
		  case 2:
		    x = memcmp(&ref->name[offset],&cmp->name[offset],::size);
		    break;
		  case 3:
		    x = strcmp(ref->crate,cmp->crate);
		    break;
		  default:
		    x = 0;
		}
	      if (x > 0) 
		{
		    save_cmp = cmp->back;
		    ll_above(p,ref,cmp);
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
  for (j=1;j<i;j++)
    p->last = p->last->next;
}

/* -------------------------------------------------------------------------- */
/*
	Use to sort the field, n bytes long, in the users data struct at byte os.
*/
void ll_sort(llcbde * p, int os, int n, int st)
{
	offset = os;
        ::size = n;
	ll_sort_data(p,st);
}

void ll_sort(llcbbd * p, int os, int n, int st)
{
	offset = os;
        ::size = n;
	ll_sort_data(p,st);
}

/* -------------------------------------------------------------------------- */
