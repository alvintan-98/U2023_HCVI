#if !defined(SERVER_VECTOR_H)

/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

        Module: server_vector -
		contains the vector table interface between the server and
		the boot prom. Please don't change this file without
		considering the effects to the BOOTPROM. 

 ***************************************************************************/

#define SERVER_VECTOR_H



#define EV_VSB_VECTOR_SIZE      ((sizeof (TPA_VSB_vector) / 4) - 1)
#define EV_SERVER_TBL_SIZE	(sizeof(TPA_server_vector)-sizeof(signed int))/4
#define EV_MAX_SERVER_VECTOR	20
#define EV_ARGUMENT_NUMBER	2

typedef struct TPA_server_vector {
#if defined(__cplusplus)
	void (*vector_tbl[EV_MAX_SERVER_VECTOR])(signed int *args);
#else
	void (*vector_tbl[EV_MAX_SERVER_VECTOR])();
#endif
	signed int tbl_checksum;	/* checksum of the vector table calculated by the server */
	signed int current_vector_number;
	signed int argument[EV_ARGUMENT_NUMBER];	/* room for some arguments */
	signed int simulate_mode;
	signed int checksum;		/* checksum recalculated each time of everything above */
} TPA_server_vector;

typedef struct TPA_VSB_vector {
	void (*VSB_vector_routine)();
	signed int id;
	signed int date;
	signed int checksum;
} TPA_VSB_vector;

#if !defined(PHASE_BUILD_PREP) && !defined(PHASE_EV_LIB) && !defined(PHASE_EV_TOOLS)
#if defined(TPA) || defined(TPA_BOOT_PROM) /* only valid for the tpa */

#define TPA_SERVER_VECTOR_TBL 	((TPA_server_vector *) &(BOOT_IO_AREA->vector))
#define TPA_VSB_VECTOR 		((TPA_VSB_vector *) &(BOOT_IO_AREA->VSB))


#define DO_TPA_SERVER_VECTOR(num) \
{ \
}

#if defined(__cplusplus)
#define EV_DEL_TCID_MAX 0x10

#endif /* __cplusplus */

#endif /* TPA || TPA_BOOT_PROM */

signed int ev_cksum_blk ( unsigned int *ptr, int size);
/**** service routines ****/
void ev_tpa_resume (int tpa_num);
void ev_tpa_exit (int tpa_num);
void ev_tpa_delete_cxt (int tpa_num, int cxt_number);

#endif /* !PHASE_BUILD_PREP && !PHASE_EV_LIB && !PHASE_EV_TOOLS */

#endif	/* if defined SERVER_VECTOR_H */

