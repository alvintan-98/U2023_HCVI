/*
 *           Copyright 1986 - 1988, LTX Corporation
 */
/*
 * dsp_lib.c   -  Utilities for dspif process.
 */
/*
 *  Revision History:
 *  05-11-94    dano    Removed un-needed functions from here.
 *  04-12-94    dano    Changed send_reply to sendReply in cleanup_c_list().
 *  01-25-94    dano    changed #include <strings.h> to string.h
 *  17-Apr-92   Sherryl pr_msg to log_file now uses stream_printf_trunc.
 *  11-19-91    REC     Ansified per ANSI TASK FORCE specs!
 *  06-28-89    FLB     Added include of file head_util.h since it is now required
 *                          by dsp_msg.h.
 *                      Changed routine pr_dnif to use ALL_LEGAL_HEADS in place of
 *                          ALL_HEADS.
 *  12-02-88    Dick    - updated to "include/ltx_std.h"
 */

#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>
#include <string.h>

#include "include/dspif.h"
#include "include/nic_subs.h"
#include "include/cmd_text.h"
#include "include/dsp_lib.ph"
#include "include/dsp_main.ph"

extern void logStatusUtlmon(logDest dest, const char *format, ...);

static C_LIST *free_c_list = NULL;

/*-h- C_LIST *c_list_alloc ()
 *
 *      C_list_alloc allocates a buffer for a c_list.  Looks on free list 
 *      first, then if none available, callocs a new one.
 */
     
C_LIST *c_list_alloc ( VOID )
    { 
    C_LIST *item;

    if (free_c_list)
        {
        item        = free_c_list;
        free_c_list = free_c_list->next;
                             
        item->next      = NULL;
        item->source    = 0;
        item->dest      = 0;
        item->cmd       = 0;
        item->head      = 0;

        return (item);
        }

    else
        {
        item = (C_LIST *) calloc (1, sizeof (C_LIST));

        return (item);
        }
    }

/*-h- VOID c_list_free (item)
 * 
 *      C_LIST *item    - item to free
 *
 *      C_list_free adds item to free_c_list so that c_list_alloc can
 *      re-use it.
 */

VOID c_list_free 
    (
    C_LIST *item
    )

    {
    item->next  = free_c_list;
    free_c_list = item;
    }


/*-h- VOID add_to_c_list (obj, cmd)
 *
 *      OBJECT  *obj        - object containing queue
 *      DSP_MSG *cmd        - command to add
 *
 *      Add_to_c_list adds cmd to the obj c_list.
 */

VOID add_to_c_list 
    (
    OBJECT  *obj,
    DSP_HDR *cmd
    )

    {                                     
    C_LIST  *new_item;
             
    new_item = c_list_alloc ();

    new_item->next  = obj->c_list;
    obj->c_list     = new_item; 

    new_item->source    = cmd->source;
    new_item->dest      = cmd->dest;
    new_item->cmd       = cmd->cmd;
    new_item->head      = cmd->head;

    logDSP_MSG(debugOnly, "Added to c_list:", cmd);
    }
    

/*-h- VOID cleanup_c_list (obj, reply_sts)
 *
 *      OBJECT  *obj        - object containing c_list
 *      LWORD   reply_sts   - status to send with reply
 * 
 *      Cleanup_c_list walks through the c_list for obj, deleting them as a 
 *      reply is sent to the sender.
 */

VOID cleanup_c_list 
    (
    OBJECT  *obj,
    LWORD   reply_sts
    )

    {                                             
    C_LIST  *l;
    C_LIST  *item;
    DSP_HDR rpl;   
    INT     n;
    SOCK_IPC * dest_sock;
                   
    logObject(debugOnly, "Cleanup c_list:", obj);

    memset(reinterpret_cast<void*>(&rpl), 0, sizeof(DSP_HDR));
    n = 0;
    for (l = obj->c_list; l; )
        {  
        format_dsp_hdr (&rpl, l->dest, l->source, (l->cmd + 1), l->head,
                        reply_sts);
        //        sendReply(&objects[id (l->source)], &rpl);
        dest_sock = objAttached(&objects[id (l->source)], &rpl);
        if ( (tagMatched (&objects[id (l->source)], &rpl)) && dest_sock )
            {
            sendMsg(&objects[id (l->source)], &rpl, msg_cmd);
            }
            
        item    = l;
        l       = l->next; 

        c_list_free (item);
        n++;
        } 
          
    if (n > 10)
        {
        logStatusUtlmon(fileAndDebug, 
                  "******** SYSTEM WARNING: c_list just cleaned up was large: %d replies\n", 
                  n);
        } 
    obj->c_list = NULL;
    }


/*-h- VOID del_from_c_list (obj, item)
 *
 *      OBJECT  *obj    - object containing queue
 *      C_LIST  *item   - item to delete
 *  
 *      Del_from_c_list deletes item from the c_list in obj.
 */

VOID del_from_c_list 
    (
    OBJECT  *obj,
    C_LIST  *item
    )

    {
    DSP_HDR hdr;
    C_LIST  *last_item;
    C_LIST  *l;

    memset(reinterpret_cast<void*>(&hdr), 0, sizeof(DSP_HDR));
           
    if (item == obj->c_list)            /* first item in list */
        {
        format_dsp_hdr(&hdr, obj->c_list->source, obj->c_list->dest,
                       obj->c_list->cmd, obj->c_list->head, STS_OK);
        logDSP_MSG(debugOnly, "Delete from c_list:", &hdr);

        obj->c_list = obj->c_list->next;

        c_list_free (item);

        return;
        }
    else
    {
        for (last_item = obj->c_list, l = obj->c_list->next; l; l = l->next)
            { 
            if (item == l)
                {
                format_dsp_hdr (&hdr, l->source, l->dest, l->cmd,
                                l->head, STS_OK);
                logDSP_MSG(debugOnly, "Delete from c_list:", &hdr);

                last_item->next = l->next;   
                
                c_list_free (item); 

                return;
                } 

            last_item = l;
            } 
        } 

/* item was not in list, internal error */

    logStatus(fileAndDebug, "Command not found in list: %s\n", dsp_cmd_text(item->cmd));
    cleanup_utlnic(1, FALSE, true);  //Exit with hopes of restart.
    } 

           
/*-h- VOID dump_c_list (obj)
 *
 *      OBJECT  *obj    - object containing c_list
 * 
 *      Dump_c_list prints out the c_list for obj.
 */

VOID dump_c_list 
    (
    OBJECT *obj
    )

    {
    DSP_HDR hdr;
    C_LIST *l;
    COUNT   n;

    memset(reinterpret_cast<void*>(&hdr), 0, sizeof(DSP_HDR));
    hdr.status  = STS_OK;
    hdr.len     = 0;
    hdr.eoc     = YES;

    logObject(debugOnly, "C_list dump for:", obj);

    for (n = 1, l = obj->c_list; l; l = l->next, n++)
        { 
        format_dsp_hdr (&hdr, l->source, l->dest, l->cmd, l->head, STS_OK);
        logDSP_MSG(debugOnly, "C_list:", &hdr);
        }  
    }


/*-h- C_LIST *search_c_list (obj, source, dest, cmd, head)
 *
 *      OBJECT  *obj    - object containing c_list
 *      WORD    source  - items to match
 *      WORD    dest
 *      WORD    cmd
 *      COUNT   head
 *
 *      Search_c_list walks the c_list for obj looking for a match of
 *      source, dest, cmd and head.  Returns the item or NULL if no
 *      match.
 */

C_LIST *search_c_list 
    (
    OBJECT  *obj,
    WORD    source,
    WORD    dest,
    WORD    cmd,
    WORD    head
    )

    {
    C_LIST *l;

    for (l = obj->c_list; l; l = l->next)
        {
        if ((source == l->source) && (id (dest) == id (l->dest)) &&
            (cmd == l->cmd) && (head == l->head))
            return (l);
        }

    return (NULL);
    }

/*-h- VOID gobble (cmd)
 *
 *      DSP_MSG     *cmd    - 1st buffer of cmd to gobble
 *
 *      Gobble returns when there are no more continuations with cmd.
 */

VOID gobble(DSP_HDR *cmd) {  // Is there a sock_ipc member that does this?
    OBJECT *obj;
    
    obj=&objects[id(cmd->source)];
                   
    logDSP_MSG(debugOnly, "Gobbling ...", cmd);

	while (!cmd->eoc)
        if (!readMsg(obj, cmd))
            return;
}

                     
/*-h- BYTE id (obj_num)
 *
 *      WORD obj_num
 *
 *      Id returns the id portion of an object number (dest or source).
 */

BYTE id(WORD obj_num) {
    OBJ_NUM *num;
                    
    num=(OBJ_NUM *) &obj_num;
    return(num->obj.id);
}
 
 
/*-h- BYTE tag (obj_num)
 *
 *      WORD obj_num
 *
 *      Tag returns the tag portion of an object number (dest or source).
 */

BYTE tag(WORD obj_num) {
    OBJ_NUM *num;
                    
    num=(OBJ_NUM *) &obj_num;
    return(num->obj.tag);
}
 
 
/*-h- OBJ_NUM new_object_num () 
 * 
 *      Returns an unused object number in the objects array. 
 */ 
 
OBJ_NUM new_object_num ( VOID )
    {
    static BYTE tag = 0;

    OBJECT  *obj;
    BYTE    id; 
    OBJ_NUM obj_num;
                          
    if (tag == 0)       /* save 0 for bad tag   */
        tag = 1;

    for (obj = objects, id = 0; obj->dst && (id < MAX_OBJECTS); obj++, id++) 
        ; 
           
    if (id == MAX_OBJECTS)
        {
        logStatus(fileAndDebug, "Exceeded max objects: %d\n", id);
        cleanup_utlnic(1, FALSE, true);  // Anticipate restart.
        }
    
    obj_num.obj.tag = tag++;
    obj_num.obj.id  = id;

    return (obj_num); 
    }
