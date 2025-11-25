/*
 */

#define MBIF_VME_BASE_ADDRESS  0x00E00000
#define MBIF_MAX_MMAPSIZE      0x00100000              /* currenty 1 Meg */
#define MBIF_NUMBER_GPIBS      3                       /* Number of GPIB controllers on MBIF */

struct mbif_intr_image
  { /* mbif_intr_image */
    unsigned char mb_status;                           /* Full value of multibus status register */
    unsigned char vme_status;                          /* Full value of VME status register */
    unsigned char gpib_isr2[MBIF_NUMBER_GPIBS];        /* Full value of GPIB ISR2 register (one for each controller) */
  };/* mbif_intr_image */

#ifdef __STDC__
#define MBIFIOC_ESIG      _IO  ('P', 1)                  /* enable signal on intr */
#define MBIFIOC_DSIG      _IO  ('P', 2)                  /* disable signal on intr */
#define MBIFIOC_INTR_ON   _IO  ('P', 3)                  /* turn on interrupts */
#define MBIFIOC_INTR_OFF  _IO  ('P', 4)                  /* turn off interrupts */
#define MBIFIOC_GET_INTR  _IOR ('P', 5, struct mbif_intr_image) /* get interrupt image */
#else
#define MBIFIOC_ESIG      _IO  (P, 1)                  /* enable signal on intr */
#define MBIFIOC_DSIG      _IO  (P, 2)                  /* disable signal on intr */
#define MBIFIOC_INTR_ON   _IO  (P, 3)                  /* turn on interrupts */
#define MBIFIOC_INTR_OFF  _IO  (P, 4)                  /* turn off interrupts */ 
#define MBIFIOC_GET_INTR  _IOR (P, 5, struct mbif_intr_image) /* get interrupt image */
#endif /* __STDC__ */
