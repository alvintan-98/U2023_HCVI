/*
 */

#ifdef __STDC__
#define FMB_BROADCAST           _IOW('a',1,int)   /* broadcast to all TPA */
#define FMB_TPA0                _IOW('a',2,int)   /* broadcast to TPA 0 */
#define FMB_TPA1                _IOW('a',3,int)   /* broadcast to TPA 1 */
#else
#define	FMB_BROADCAST		_IOW(a,1,int)	/* broadcast to all TPA */
#define	FMB_TPA0		_IOW(a,2,int)	/* broadcast to TPA 0 */
#define	FMB_TPA1		_IOW(a,3,int)	/* broadcast to TPA 1 */
#endif
