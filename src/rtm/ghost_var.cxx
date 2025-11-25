/* Created: Don Organ March 15, 1991 */
int ev_i_am_ghost = 0;	/* See comments in sur_main.cxx */

int ev_i_am_evtc = 0; //this is set to be true only inside evtc process (evtc_main.cxx)
int ev_i_am_evrt = 0;
int ev_i_am_utlrt = 0;


// stub for processes other than evtc.
void thread_log_event(const char *format, ...)
{

}
