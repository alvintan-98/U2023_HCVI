/*
 */

#define EPIF_VME_BASE_ADDRESS  0x00A00000
#define EPIF_MAX_MMAPSIZE      0x00200000              /* currenty 2 Meg */

#ifdef __STDC__
#define EPIFIOC_ESIG      _IO  ('E', 1)                /* enable signal on intr */
#define EPIFIOC_DSIG      _IO  ('E', 2)                /* disable signal on intr */
#else
#define EPIFIOC_ESIG      _IO  (E, 1)                  /* enable signal on intr */
#define EPIFIOC_DSIG      _IO  (E, 2)                  /* disable signal on intr */
#endif /* __STDC__ */
