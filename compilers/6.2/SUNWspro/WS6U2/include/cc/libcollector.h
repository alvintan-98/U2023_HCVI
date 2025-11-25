/*
 * Copyright 10/20/00 Sun Microsystems, Inc. All Rights Reserved
 *
 */

#ifndef _LIBCOLLECTOR_H
#define	_LIBCOLLECTOR_H

#pragma ident "@(#)libcollector.h 1.5 00/10/20"

/*
 * This file contains function prototypes for the user-callable API
 * routines in libcollector.
 */

#ifdef	__cplusplus
extern "C" {
#endif

/* routine to record a sample in the experiment */
void	collector_sample(char *name);
#pragma weak collector_sample
#define collector_sample(x) \
	( collector_sample ? collector_sample(x),0 : 0 )

/* routine to suspend data collection during an experiment */
void	collector_pause(void);
#pragma weak collector_pause
#define collector_pause() \
	( collector_pause ? collector_pause(),0 : 0 )

/* routine to resume data collection during an experiment */
void	collector_resume(void);
#pragma weak collector_resume
#define collector_resume() \
	( collector_resume ? collector_resume(),0 : 0 )

/* routine to close the experiment, and stop all data collection */
void	collector_terminate_expt(void);
#pragma weak collector_terminate_expt
#define collector_terminate_expt() \
	( collector_terminate_expt ? collector_terminate_expt(),0 : 0 )

#ifdef	__cplusplus
}
#endif

#endif	/* _LIBCOLLECTOR_H */
