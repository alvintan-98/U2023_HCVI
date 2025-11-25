/*
 *      This source file is the property of LTX Corporation.
 *          Copyright 1986, LTX Corporation, Westwood, MA.
 */
/*
 *  sts.h   --   Header file which defines macros for an
 *               error reporting mechanism.
 *
 *  REVISION HISTORY:
 *
 *  96-05-29    gjr        Modified it by adding comments and
 *                         bringing it into LTX style. 
 *  96-05-23    zdenek     Created file 
 */

#ifndef STS_H
#define STS_H

#define MAXSTSMSG       256
#define STS_ST_OK		0
#define STS_ST_ERROR	1

typedef struct
    {
    int status;
    char msg[MAXSTSMSG];
    }
STS_T;

typedef STS_T *STS;

#define DECLARE_STS(name) STS_T __##name; STS name = &__##name
#define IS_OK(stsp) ((stsp)->status == STS_ST_OK)
#define STS_OK(stsp) (stsp)->status = STS_ST_OK; 1
#define STS_FAIL(stsp, errmsg) (stsp)->status = STS_ST_ERROR; \
		strncpy((stsp)->msg, errmsg, MAXSTSMSG)
#define STS_ERRMSG(stsp) (stsp->msg)

#endif /* STS_H */
