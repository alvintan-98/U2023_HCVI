#ifndef GTKWAVE_DRAW_H
#define GTKWAVE_DRAW_H

/* fwd decl */
struct TraceDrawer;

#include "analyzer.h"
#include <gdk/gdk.h>

struct TraceDrawer {
    /*
     * The name of this trace drawer, for debugging.
     */
    const char *name;

    /*
     * This function should return whether this trace drawer can
     * correctly render the given trace.  It is the only field which
     * MUST NOT be NULL.  If the trace drawer can't handle the trace,
     * the drawing engine falls back to the built-in default...
     */
    gboolean (*compatible)(Trptr t);

    /*
     * These four functions are used to draw traces of single bits
     * (which are, of course, four-state values.)
     */
    void (*bit_trace_unloaded)(Trptr t, hptr h, int width,
			       int y0, int y1, int ytext);
    void (*bit_trace_start)(Trptr t, hptr h, int y0, int y1);
    void (*bit_trace)(Trptr t, hptr *h, hptr *h2, hptr *h3, int whichgc,
		      int x0, int y0, int x1, int y1, int x, int xtrans,
		      int ytext);
    void (*bit_spike)(Trptr t, int x0, int y0, int x1, int y1);

    /*
     * These three functions are used to draw traces of single values
     * which are more complex than a single bit (e.g. a string or a
     * floating-point number.)
     */
    void (*value_trace_unloaded)(Trptr t, int *trans, int v, int y0, int y1,
				 int yu, int ytext);
    void (*value_trace1)(Trptr t, int *trans, int type, int lasttype,
			 int x0, int y0, int y1, int yu);
    void (*value_trace2)(Trptr t, hptr h, int *trans, int type, int x,
			 int x0, int y0, int x1, int y1, int yu, int ytext);

    /*
     * These three functions are used to draw traces of vectors of
     * values.
     */
    void (*vector_trace_unloaded)(Trptr t, int u, int y0, int y1, int yu,
				  int ytext);
    void (*vector_trace1)(Trptr t, int *trans, int type, int lasttype,
			  int x0, int y0, int y1, int yu);
    void (*vector_trace2)(Trptr t, vptr h, int *trans, int type, int x,
			  int x0, int y0, int x1, int y1, int yu, int ytext);

    void (*save_context)(FILE *f, void *context);
};

extern void draw_init(GdkGC *backgroundGC);
extern void draw_set_target(GdkPixmap *wavepixmap);

extern void draw_bit_trace_unloaded(Trptr t, hptr h, int width,
				    int y0, int y1, int ytext);
extern void draw_bit_trace_start(Trptr t, hptr h, int y0, int y1);
extern void draw_bit_trace(Trptr t, hptr *h, hptr *h2, hptr *h3, int whichgc,
			   int x0, int y0, int x1, int y1,
			   int x, int xtrans, int ytext);
extern void draw_bit_spike(Trptr t, int x0, int y0, int x1, int y1);

extern void draw_value_trace_unloaded(Trptr t, int *trans, int v, int y0,
				      int y1, int yu, int ytext);
extern void draw_value_trace1(Trptr t, int *trans, int type, int lasttype,
			      int x0, int y0, int y1, int yu);
extern void draw_value_trace2(Trptr t, hptr h, int *trans, int type, int x,
			      int x0, int y0, int x1, int y1, int yu,
			      int ytext);

extern void draw_vector_trace_unloaded(Trptr t, int u, int y0, int y1, int yu,
				       int ytext);
extern void draw_vector_trace1(Trptr t, int *trans, int type, int lasttype,
			       int x0, int y0, int y1, int yu);
extern void draw_vector_trace2(Trptr t, vptr h, int *trans, int type,
			       int x, int x0, int y0, int x1, int y1,
			       int yu, int ytext);

extern void unset_trace_drawer(Trptr t);
extern gboolean set_oscilloscope_trace_drawer(Trptr t,
					      double from, double to);
extern gboolean get_oscilloscope_trace_config(Trptr t,
					      double *fromPtr, double *toPtr);
extern void save_drawing_context(FILE *f, Trptr t);

#endif /* GTKWAVE_DRAW_H */

/*######### New code ########*/	
#define NEW_SYMB_PADDING 0
/*######### End of new code ########*/	
