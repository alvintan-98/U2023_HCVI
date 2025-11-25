#include <stdio.h>
#include <stdlib.h>
#include <d_list.h>

d_list::
~d_list() 
{
	TR_DEBUG0(EV_CAL_DEBUG, BIT_0, 0, 
		"d_list::Destructor");
	if (next != DNULL) {
		next->prev = DNULL;	/* delete from both sides */
		delete next;
		next = DNULL;
	}
	if (prev != DNULL) {
		prev->next = DNULL;
		delete prev;
		prev = DNULL;
	}

}

void d_list::
Dump() 
{
	if (prev != DNULL) {
		fprintf(stderr,"Moving Upstream...");
		prev->Dump();
	}
	if (next != DNULL) {
		fprintf(stderr,"Moving Downstream...");
		next->Dump();
	}
}
