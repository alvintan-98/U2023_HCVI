/* ---------------------------------------------------------------------

    File:  textlines.c

    Purpose: This set of routines provides a simple text line management 
             mechinisum. It contains 8 functions plus a main() for checkout.

    Use:
       int *pnt;            * the text control block pointer.
       int n;               * number of text lines saved.
       char *p              * a pointer to a line of text.

       line_size(n);        * Specify the size of each line to be n characters. 
                            * Use before init_text.
       init_text(&pnt);     * initialize the control block pointer.
       save_text(pnt,"A line of text not exceeding n characters");
       n = size_text(pnt);  * sets n to the number of lines saved and points to 
                            * first line.
       n = size_left(pnt);  * sets n to the number of lines left to process and
                            * points to the line held by hold_text.
       p = next_text(pnt);  * set p to point to next line of text.
       hold_text(pnt);      * holds present line of text for restart.
       list_text(pnt);      * prints the entire set of text lines held. A \n is
                            * added to each printf.   
       free_text(pnt);      * release the text blocks.

    Created: Ed McLaughlin, November 1988.

    History:
	1-19-90 .MED. Fixed lint errors.

---------------------------------------------------------------------*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <reg_dat.h>

#define TX_TEXT_SIZE 512
short tx_size = { sizeof(struct tx) + TX_TEXT_SIZE };
short tc_size = { sizeof(struct tc) };


 /* --------------------------------------------------------------------- */

void init_text(struct tc **txc)
{
  *txc = (struct tc *)malloc(tc_size);           
  (**txc).first = (**txc).now = (**txc).last = (**txc).stop = (struct tx *)malloc(tx_size);
  (**txc).n_avals = (**txc).n_items = (**txc).n_done = (**txc).n_count = 0; 
}

/* --------------------------------------------------------------------- */

void save_text(struct tc * txc, char * data)
{
    int  size;

    size = strlen(data);
    if (size == 0) return;
    if( size >= TX_TEXT_SIZE )  // lets not overrun the struct
    {
	    	fprintf(stderr,"ERROR: String too long:\n %s\n",data);
		exit(1);
    }
    if (data[size-1] == '\n') 
    {
        data[size-1] = '\0';
        size -= 1;
    }
    size +=1;
    txc->last->size = size;
    strncpy( txc->last->text, data, size);
 	if (txc->n_items == txc->n_avals)
	{
		txc->temp = txc->last;
		txc->last = txc->last->next = (struct tx *)malloc(tx_size);
 	   	txc->n_avals += 1;
    		txc->last->next = 0;
    	 	txc->last->back = txc->temp; 
	}
	else if (txc->n_items > txc->n_avals)
		{
			printf ("Error on n_items > n_avals");
			exit(0);
		}	
		else
			txc->last = txc->last->next;
	txc->n_items += 1;
}

/* ------------------------------------------------------------------- */

int size_text(struct tc * txc)
{
    txc->now = txc->first;    
    return((int)txc->n_items);
}

/* ------------------------------------------------------------------- */

int size_left(struct tc * txc)
{
    txc->now = txc->stop;
    txc->n_count = 0;
    return((int)(txc->n_items-txc->n_done));
}

/* ------------------------------------------------------------------- */

char *next_text(struct tc * txc)
{
    char *save=NULL;

    save = txc->now->text;
    txc->now = txc->now->next;
    txc->n_count++;			/* increment amount done counter */
    return(save);
}


char* tc::next_text() {char* save = now->text; now = now->next; n_count++; return save;}


/* ------------------------------------------------------------------ */

void hold_text(struct tc * txc)
{
  txc->stop = txc->now;		/* log present place */
  txc->n_done += txc->n_count;	/* log present completion count */
}

/* ------------------------------------------------------------------ */

void free_text(struct tc * txc)
{
    txc->last = txc->first;
	txc->now = txc->first;
        txc->stop = txc->first;		/* log present place */
	txc->n_items = 0;
	txc->n_done = 0;
	txc->n_count = 0;
}

/* ---------------------------------------------------------------- */
