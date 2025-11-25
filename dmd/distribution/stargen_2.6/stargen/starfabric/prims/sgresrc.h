#ifndef __SGRSRC_H__
#define __SGRSRC_H__
/*
 * @STARGEN_COPYRIGHT@
 */
/*
 * @(#)$RCSfile.$ $Revision: 1.6 $ (StarGen) $Date: 2002/01/08 17:07:58 $
 */

#include "sgcommon.h"

#define SG_RSRC_SIZE_DEFAULT(x) 0

/*
 * resource map per-entry definition
 */
typedef struct sg_rmap_ent {
     U16  base;  /* although base should be pos., rtn neg. on failure */
     U16  num;
} sg_rmap_entry_t;

/*
 * bit map per-entry definition
 */
#define SG_SHARE_COUNT_SIZE    20 /* num users sharing this resource    */
#define SG_SHARE_INUSE_SIZE     1 /* 0 = free;  1 = in-use;             */
#define SG_SHARE_NOTSHARE_SIZE  1 /* 0 = shareable; 1 = not-share-able  */

#define SG_SHARE_UNUSED_SIZE \
      (32 - SG_SHARE_COUNT_SIZE - SG_SHARE_INUSE_SIZE - SG_SHARE_NOTSHARE_SIZE)

typedef struct sg_share_ent {
     struct {
          unsigned int count     : SG_SHARE_COUNT_SIZE;
          unsigned int inuse     : SG_SHARE_INUSE_SIZE;
          unsigned int notshared : SG_SHARE_NOTSHARE_SIZE;
          unsigned int unused    : SG_SHARE_UNUSED_SIZE;
     } state;
} sg_share_entry_t;

/*
 * resource map "header"
 *
 * Notes:
 *      num     -- number of maps this struct has
 *      type    -- rmap; bit-map; shareable; lrg., med., small; etc. 
 *      max_val -- pts. to bottom of free rmap_ents; useful to speed up 
 *                 block move of rmap_ents when entries are freed up and
 *                 an rmap_ent must be inserted between two contiguous ents.
 *      rsrc_size -- for bit-maps, num of U16/U32s per resource copy
 *      entrys  -- 1st entry to array of map entries;
 *                 NOTE: malloc of map header & map_entry's must
 *                       be virtually contiguous.
 */
typedef struct _sg_map_info_ {
     struct {
          unsigned int num              : 24; /* max size of 4 million  */
          unsigned int type             :  8; /* see defines below      */
     } tag;
     union {
          unsigned int max_val  : 24; /* same size as num       */
          S32   (*fcn)(int opcode, void* cmp_val, void* sg_dev, S32 num);
     } u0;
     void*      sg_dev; /* device-specific resource ptr, sg-dev typically */
} sg_map_info_t;

/*
 * map_info fcn opcodes
 */
#define SG_RSRC_SHARE_CPY_OPCODE        1
#define SG_RSRC_SHARE_CMP_OPCODE        2
#define SG_RSRC_SHARE_PRINT_OPCODE      4

/*
 * sg_rmap_t types
 */
#define SG_RMAP_TYPE_SHAREABLE  0x01    /* OR into previous 2 type values */
#define SG_RMAP_TYPE_MEDIUM     0x02
#define SG_RMAP_TYPE_LARGE      0X04
#define SG_RMAP_TYPE_RMAP       0x10
#define SG_RMAP_TYPE_SHARE      0x20

/* generic, bit-map-type independent, resource map control structure */
typedef struct _sg_rmap {
     sg_map_info_t      info;
     union {
          sg_rmap_entry_t       r[1];
          sg_share_entry_t      b[1];
     } entrys;
} sg_rmap_t;

/* general rtn type for alloc/get calls */
typedef S32 sg_rmap_tag_t;
typedef sg_rmap_t sg_rmap_share_t;


/* Function prototypes */
extern sg_rmap_t *    sg_rmap_create(S32 num_rsrcs, S32 num_ents);
extern int            sg_rmap_destroy(sg_rmap_t *rmap);
/* Note: although rmap number (base) rtn'd should be pos., rtn neg. on failure */
extern S32            sg_rmap_get(sg_rmap_t *rmap, S32 get_num, sg_rmap_tag_t get_base);
extern sg_rmap_tag_t  sg_rmap_alloc(sg_rmap_t *rmap, S32 num);
extern S32            sg_rmap_free(sg_rmap_t *rmap, S32 rsrc_num, sg_rmap_tag_t rsrc_tag);
extern sg_rmap_t *    sg_rmap_create_multi(S32 num_maps, S32 *num_rsrcs, S32 *num_ents);
extern int            sg_rmap_destroy_multi(S32 num_maps, sg_rmap_t *rmaps);
extern sg_rmap_t *    sg_rmap_get_next(sg_rmap_t *);

/* Shareable resource map support -- separate routines from first rmap support */
extern sg_rmap_t*       sg_rmap_create_share(S32 num_rsrcs, 
                                             S32 (*fcn)(int opcode,
                                                        void* cmp_val,
                                                        void* sg_dev,
                                                        sg_rmap_tag_t num),
                                             void* sg_dev);
#define                 sg_rmap_destroy_share(Rmap)  sg_rmap_destroy(Rmap)
extern S32              sg_rmap_get_share(sg_rmap_t* rmap, void* cmp_val, sg_rmap_tag_t get_base);
extern sg_rmap_tag_t    sg_rmap_alloc_share(sg_rmap_t* rmap, void* cmp_val);
extern S32              sg_rmap_free_share(sg_rmap_t *rmap, sg_rmap_tag_t rsrc_tag);

extern void             sg_rmap_dump(sg_rmap_t *rmap);

/*
 * HISTORY
 * $Log: sgresrc.h,v $
 * Revision 1.6  2002/01/08 17:07:58  mcmaster
 * indented according to k&r style, removed tabs, remove todo's, readying for release 1.0
 *
 * Revision 1.5  2001/09/10 20:07:44  dutile
 * Change common.h inclusion to sgcommon.h
 *
 * Revision 1.4  2001/09/05 19:28:06  dutile
 * Major overhaul of resource mgmt structures
 *  -- common sg_rmap_t struct that has type & number-of-resources info;
 *  -- shrunk BSD-style rmap structs from two dwords to 1 dword;
 *  -- added shareable resource mgmt structure(s).
 *  -- added defines for resource structure types, callback functions opcodes, etc.
 *
 * Revision 1.3  2001/04/27 20:54:02  evers
 * changed order of parameters in sg_rmap_get to match order of sg_rmap_free
 *
 * Revision 1.2  2000/10/20 23:09:27  mcmaster
 * minor changes
 *
 * Revision 1.1  2000/09/28 20:46:56  dutile
 * Moved from rsrc_map.h
 *
 *
 * $EndLog$
 */

#endif  /* __SGRESRC_H_ */






