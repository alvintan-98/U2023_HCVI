#ifndef rt_search_DEFINED
#define rt_search_DEFINED

#include <math.h>
#include "Pgid.hxx"					// pin groups
// #include "ktypes.h"
// #include "kspec.h"
// #include "rt_global.h"
// #include "rt_tg.h"


#ifdef __cplusplus
extern "C" {
#endif
/******************************************
 ***           Search Routine           ***
 ******************************************/
class dcv_rt_search
{ 
    void b_search(void) ;
    void l_search(void) ;
    void p_search(void);
    void chk_limit(int low) ;
public:
    typedef unsigned32 UINT; // converts Kalos type to envision
    typedef enum
    {
        low_pass_linear,  high_pass_linear, 
        low_pass_binary,  high_pass_binary, 
        low_outside_pulse,   high_outside_pulse  
    } search_kind;
    dcv_rt_search 
        (search_kind kind, tr_float_t step, UINT hi_fail, 
         tr_float_t low_lim, tr_float_t hi_lim, EV_Pgid pg, tr_float_t *result = NULL);
    dcv_rt_search 
        (search_kind kind, tr_float_t step, UINT hi_fail, 
         tr_float_t low_lim, tr_float_t hi_lim, tr_float_t *result = NULL);
    void set_limits (tr_float_t low_lim, tr_float_t hi_lim);
    void set_limits (tr_float_t low_lim, tr_float_t hi_lim, tr_float_t fail);
    void Run (tr_float_t *result = NULL);
    void Run (EV_Pgid pg, tr_float_t *result = NULL);
protected:
    // These variables are available for the convience of the call backs
    int pins;               // Number of pins in the group.
    EV_Pgid m_pg;         /* pointer to vplist */
    tr_float_t *m_result;   /* pointer to array of search results values*/
    UINT m_max_fail;        // The call back must return this value at one end of the range
    // Overide at least one of these
    virtual UINT pin_call_back (EV_Pgid pin, tr_float_t result);
    /* this functions will load up the hardware, run it, 
    and collect the fail counter data 
    into fail-results array */
    virtual void call_back(UINT* fail_count);   
private:
    typedef struct {	    /* search markers per channel */
    	double low_mark;
    	double high_mark;
    	double test_point;
    	int doneflag;		/* true when search is done for the channel */
    } BAND;
    static BAND band[];
    static UINT fail_count[];    /* pointer to array of fails for every channel */
    void init (search_kind kind, tr_float_t step, UINT hi_fail, tr_float_t *result);
    // Fields from the original structure
    tr_float_t lo_limit;    /* low end of the search */
    tr_float_t hi_limit;    /* high end of the search */
    tr_float_t lsb;         /* system resolution */
    UINT rule;              /* number of fails which determines value has been found */
    tr_float_t fail_val;    /* value assigned to channel if it failed */
    bool low_pass;           /* flag, true if no fails are expected at lo_limit */
    enum /* binary or linear */
    {
        LINEAR,
        BINARY,
        PULSE_MIDDLE
    } search_type;
};

// extern STATUS rt_search(SEARCH* src_pack);
// extern STATUS rt_search_init_struct(SEARCH* src_pack);



#ifdef __cplusplus
}
#endif

#endif /* rt_search_DEFINED */
