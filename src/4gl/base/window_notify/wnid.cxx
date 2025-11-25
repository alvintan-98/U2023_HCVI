
/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

        Module: wnid.cxx

        Created: Ivy Chow  Feb. 3, 1993

        Purpose: This file contains code to implement the class EV_WNIDRecArray
             , EV_WNIDRec and related library routines. Please read
             wnid.hxx about the contents of these classes.

        Coding and Maintenance Information: 

 ***************************************************************************/

#include <errno.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <netdb.h>
#include <wnid.hxx>
#include <central_msg.hxx>
#include <TestProg.hxx>
#include <string.h>
#include <X11/Xlib.h>

extern int16  my_sender_id;
extern int16 sender_id;
extern int16 command_id;
extern Display* DisplayP;
extern const char *EV_Name_ev_action(int);

// wn_id should uniquely represent a process in one enVision environment. 
// This number will never be reused by another process after this process exits.
// Each process will build a local list of pairs of wn_id and its socket
// pointer. If a wn_id was reused by a different process, other processes
// would use a wrong socket pointer to try to communicate to this process.

EV_WNIDRec::EV_WNIDRec(char *name, unsigned int syc_port, EV_WN_TYPE ty, 
                       unsigned int as_port, signed int msg_key, int16 foreman_id) : 
     BaseSharedObject(), display(name, BASE_SHARED_SHMINFO),wn_port(syc_port), 
     wn_type(ty), async_port(as_port),msgkey(msg_key),wn_id(foreman_id)
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    if (async_port == -1) async_port = 0;
    if (msg_key == -1) msgkey = 0;
    if (foreman_id == -1)
        wn_id = tr_sp->maxid++; 
    else
        wn_id = foreman_id;
    TR_DEBUG1(WINDOW_NOTIFY, BIT_3,0,"Create wnid = %d",wn_id);
}

const char *
EV_WNIDRec::GetDisplayName()
{
   return (char *)display;
}

int16 
EV_WNIDRec::GetWNID()
{
    return wn_id;
}

unsigned int
EV_WNIDRec::GetWNPort()
{
    return wn_port;
}
signed int
EV_WNIDRec::GetMsgKey()
{
    return msgkey;
}

EV_WN_TYPE
EV_WNIDRec::GetWNType()
{
    return wn_type;
}

EV_WNIDRec::
~EV_WNIDRec()
{
    if (!display.IsNull()) display.free();
}

// When a process starts, it calls this routine to create a
// new entry in tr_sp->wnid_array. This routine returns the
// id for the process. The passing parameters are display
// name or hostname, window id or socket number and 
// the type of this process. 
int16
ev_create_new_wnid(char *display, unsigned int port_wid, EV_WN_TYPE ptype, 
                   unsigned int async_port, signed int msgkey, int foreman_id)
{
    TR_DEBUG2(WINDOW_NOTIFY,BIT_3,0,"Creating wnid:msgkey=%d,foreman_id=%d",
                  msgkey,foreman_id);
    SharedMemory::lock shmLock;
    EV_WNIDRec *rec = new(BASE_SHMINFO) EV_WNIDRec(display, port_wid, ptype,
						   async_port, msgkey, foreman_id);
    EV_ASSERT0(rec != NULL,"New operation failed on EV_WNIDRec");
    EV_WNIDRecArray *id_array = (EV_WNIDRecArray *)tr_sp->wnid_array.dref();
    int size = id_array->LargestDefined() + 1;
    (*id_array)[size] = *rec;
    return rec->GetWNID();
}

// following routine remove id from tr_sp.
void       
ev_remove_wnid_rec(int16 id)  // When a process exits, call this.
{
    EV_SharedMemory::MapAll();
    EV_WNIDRecArray *id_array = (EV_WNIDRecArray *)tr_sp->wnid_array.dref();
    int size = id_array->GetSize();
    for (int ii = 0; ii < size; ii++)  {
       EV_WNIDRec *rec = (*id_array)[ii].dref();
       if (rec != NULL && id == rec->GetWNID()) {
           delete rec;
           (*id_array)[ii].SetNull(); 
           id_array->Squeeze(ii);   
           ev_remove_local_wn_map(id);
           ev_remove_local_async_map(id);
           ev_remove_local_msg_map (rec->GetMsgKey());
           return;
       }
    }
}


EV_WNIDRec *
ev_get_wnid_rec(int16 id)   // return the record of id
{
    TR_DEBUG1(WINDOW_NOTIFY, BIT_3,0,"Getting wnid = %d",id);
    EV_SharedMemory::MapAll();
    EV_WNIDRecArray *id_array = (EV_WNIDRecArray *)tr_sp->wnid_array.dref();
    int size = id_array->GetSize();
    EV_WNIDRec *rec = NULL;
    for (int ii = 0; ii < size; ii++)  {
       rec = (*id_array)[ii].dref();
       if (rec == NULL) continue;
       if (rec->GetWNID() == id) {
           TR_DEBUG0(WINDOW_NOTIFY, BIT_3,0,"Got wnid record.");
           return rec;
       }
       else continue;
    }
    TR_DEBUG0(WINDOW_NOTIFY, BIT_3,0,"Can't find the wnid record");
    return NULL;
}

static LocalWnMap *local_wn_list = NULL;
static LocalWnMap *local_wn_tail = NULL;

// This is called when a port is first used to send a message.
// A process may have more than one socket
// to receive the window_notify. Hence it is necessary
// to register with 2 parameters: id and port. 
// This call creates window_id or sockets
LocalWnMap *
create_local_wn_map(int16 id, unsigned int port)
{
    EV_WNIDRec *rec = ev_get_wnid_rec(id);
    if (rec == NULL) return NULL;
    LocalWnMap map;  
    map.wn_id = id;
    map.port = port;
    map.socket_fd = 0;
    map.display = NULL;
    map.next = NULL;
    EV_WN_TYPE type = rec->GetWNType();
    map.type = type;
    switch(type)  {
        case EV_EXTIF:
        case EV_CNTRAL:
        case EV_FOREMAN:
          { 
            int fd=0;
            char buf_host[1024];
            int rc, err;
            struct hostent hbuf;
            struct hostent *hp;

            rc = gethostbyname_r(rec->GetDisplayName(), &hbuf, buf_host, 1024, &hp, &err);

            if (0 != rc || NULL == hp)
            {
//                perror("create_local_wn_map : gethostbyname_r");
                return NULL;
            }

            struct sockaddr_in server_addr;
            server_addr.sin_family = AF_INET;     // ip internet address
            memset(server_addr.sin_zero, (char)0, sizeof(server_addr.sin_zero)); // Clears purify UMR error.
            memmove((char *)&server_addr.sin_addr, (char *)hp->h_addr,
                    hp->h_length);
            server_addr.sin_port = htons((unsigned short) port);
            if ((fd = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP)) < 0)  {
              perror("socket");
              return NULL;
            }
            else {
               if (connect(fd, (struct sockaddr *)&server_addr,
                  sizeof(server_addr)) < 0)  {
                    perror("connect");
                    return NULL;
               } 
               map.socket_fd = fd;
            }
          }
            break;
         case EV_X_OT:
         case EV_X_TOOL:
            {
            const char *name = rec->GetDisplayName();
            if (name != NULL && name[0] != '\0')  {
                map.display = (void*)XOpenDisplay(name); 
                if (DisplayP == NULL) {
                      DisplayP = (Display*)map.display;
                }
                if (map.display == NULL) { 
                   fprintf(stderr,"No X Server for a remote connection.\n");
                   return NULL;
                }
            }
            else {
               fprintf(stderr,"Empty DISPLAY for a remote connection.\n");
               return NULL;
            }
            }
            break;
        default:
            return NULL;
    }  // end of switch
    LocalWnMap *maprec = (LocalWnMap *)malloc(sizeof(LocalWnMap));
    EV_ASSERT0(maprec != NULL,"Local wn map malloc failed.");
    maprec->wn_id = map.wn_id;
    maprec->port = map.port;
    maprec->socket_fd = map.socket_fd;
    maprec->display = map.display;
    maprec->next = NULL;
    maprec->type = map.type;
    if (local_wn_list == NULL || local_wn_tail == NULL)  {
                local_wn_list = maprec;
                local_wn_tail = local_wn_list;
    }
    else {
            local_wn_tail->next = maprec;
            local_wn_tail = maprec;
    } 
    return local_wn_tail;

}

LocalWnMap * 
ev_get_create_local_wn_map(int16 id, unsigned int port)
{
    if (local_wn_list == NULL) 
        return create_local_wn_map(id, port);
    else {
        LocalWnMap *map = local_wn_list;
        while (map != NULL)  {
           if (map->wn_id != id || map->port != port) map = map->next;
           else break;
        }
        if (map != NULL) return map;
        else return create_local_wn_map(id,port);
    }
}

static void 
close_fd(LocalWnMap *map)
{
    if (map != NULL)  {
        switch (map->type) {
        case EV_EXTIF:
        case EV_CNTRAL:
        case EV_FOREMAN:
             if (map->socket_fd > 0) close(map->socket_fd);            
             break;
        case EV_X_OT:
        case EV_X_TOOL:
             if (map->display != NULL && map->display != DisplayP)
                 XCloseDisplay((Display*)map->display);
             break;
        default:
             break;
        }
    }
}

void
ev_remove_local_wn_map(int16 id)
{
    LocalWnMap *m1 = NULL,*m2 = NULL;
    if (local_wn_list == NULL) return;
    m1 = local_wn_list;
    m2 = m1;
    while (m1 != NULL) {
        if (m1->wn_id == id) {
           if (local_wn_list == m1) {
               if (local_wn_list == local_wn_tail)  {
                   close_fd(local_wn_list);
                   free((char*)local_wn_list);
                   local_wn_list = NULL;
                   local_wn_tail = NULL;
                   return;
               }
               else {
                   m1 = local_wn_list->next;
                   m2 = m1;
                   close_fd(local_wn_list);
                   free((char*)local_wn_list);
                   local_wn_list = m1;
                   if (local_wn_list == NULL)  {
                      local_wn_tail = NULL;
                      return;
                   }
                   continue;
               }
           }
           else if (local_wn_tail == m1) {
               m2->next = NULL;
               local_wn_tail = m2;
               close_fd(m1);
               free((char*)m1);
               return; 
           }
           else {
               m2->next = m1->next;
               close_fd(m1);
               free((char*)m1);
               m1 = m2->next;
           }
        }
        else {
           m2 = m1;
           m1 = m1->next;
        }
    }  // end of while
}

// This is called when a asyncchronous port is first used to send a message.

static LocalAsyncMap *local_async_list = NULL;
static LocalAsyncMap *local_async_tail = NULL;
static void
close_async_fd(LocalAsyncMap * map)
{
    if (map != NULL)  {
        switch (map->socket_fd)  {
        case EV_FOREMAN:
        case EV_EXTIF:
             if (map->socket_fd > 0) close (map->socket_fd);
             break;
        default:
             break;
        }
    }
}

void
ev_remove_local_async_map(int16 id)
{
    LocalAsyncMap *m1=NULL, *m2=NULL;
    if (local_async_list == NULL) return;
    m1 = local_async_list;
    m2 = m1;
    while (m1 != NULL) {
        if (m1->wn_id == id) {
           if (local_async_list == m1) {
               if (local_async_list == local_async_tail)  {
                   close_async_fd(local_async_list);
                   free((char*)local_async_list);
                   local_async_list = NULL;
                   local_async_tail = NULL;
                   return;
               }
               else {
                   m1 = local_async_list->next;
                   m2 = m1;
                   close_async_fd(local_async_list);
                   free((char*)local_async_list);
                   local_async_list = m1;
                   if (local_async_list == NULL)  {
                      local_async_tail = NULL;
                      return;
                   }
                   continue;
               }
           }
           else if (local_async_tail == m1) {
               m2->next = NULL;
               local_async_tail = m2;
               close_async_fd(m1);
               free((char*)m1);
               return; 
           }
           else {
               m2->next = m1->next;
               close_async_fd(m1);
               free((char*)m1);
               m1 = m2->next;
           }
        }
        else {
           m2 = m1;
           m1 = m1->next;
        }
    }  // end of while
}

// The following are related to message queue list

static LocalMsgMap *local_msg_list = NULL;
static LocalMsgMap *local_msg_tail = NULL;
void
ev_remove_local_msg_map(signed int msgkey)
{
    LocalMsgMap *m1,*m2;
    if (local_msg_list == NULL) return;
    m1 = local_msg_list;
    m2 = m1;
    while (m1 != NULL) {
        if (m1->msgkey == msgkey) {
           if (local_msg_list == m1) {
               if (local_msg_list == local_msg_tail)  {
                   free((char*)local_msg_list);
                   local_msg_list = NULL;
                   local_msg_tail = NULL;
                   return;
               }
               else {
                   m1 = local_msg_list->next;
                   m2 = m1;
                   free((char*)local_msg_list);
                   local_msg_list = m1;
                   if (local_msg_list == NULL)  {
                      local_msg_tail = NULL;
                      return;
                   }
                   continue;
               }
           }
           else if (local_msg_tail == m1) {
               m2->next = NULL;
               local_msg_tail = m2;
               free((char*)m1);
               return; 
           }
           else {
               m2->next = m1->next;
               free((char*)m1);
               m1 = m2->next;
           }
        }
        else {
           m2 = m1;
           m1 = m1->next;
        }
    }  // end of while
}
           
// Control process sends a broadcasting  message to
// all other control processes except for itself.
// This notify is different from window notify, window notify works with
// an object, this notify has nothing to do with any object. It sends
// message to any process with a wnid on tr_sp->wnid_array. A process
// calls my_sender_id = ev_create_new_wnid() is a control process.
void
ControlNotify(int16 p1,int16 p2,int16 p3, int16 p4)
{
				  // All control process ids are saved in tr_sp
    EV_SharedMemory::MapAll();
    EV_WNIDRecArray *id_array = (EV_WNIDRecArray *)tr_sp->wnid_array.dref();
    int size = id_array->GetSize();
    for (int ii = 0; ii < size; ii++)  {
       EV_WNIDRec *rec = (*id_array)[ii].dref();
       // Don't send to myself
       if (rec == NULL) continue;
       int id = rec->GetWNID();
       if ( id != my_sender_id && id >= 0) {
           EV_WN_TYPE type = rec->GetWNType();
           switch (type)
           {
             case EV_CNTRAL:
               {
                   struct window_notify_data_field data_ptr;
                   data_ptr.param1 = p1;
                   data_ptr.param2 = p2;
                   data_ptr.param3 = p3;
                   data_ptr.param4 = p4;
                   data_ptr.param5 = 0;
                   data_ptr.progno = EV_CURTP->GetProgNumber();
                   data_ptr.sender_id = sender_id;
                   data_ptr.command_id = command_id;
                   data_ptr.object_ptr.SetNull();

                   EV_CentralCommand ((ev_action)p1, (char *)&data_ptr,
                     sizeof (data_ptr), EV_CURTP->GetProgNumber(),command_id);
               }

               break;
             case EV_FOREMAN:
               {
                   EV_CURTP->NotifyForeman((ev_action)p1,0,0,0,p1,p2,p3,p4);
               }
               break;
             default:
               {
                 unsigned int port = rec->GetWNPort();
                 LocalWnMap *map;
                 map = ev_get_create_local_wn_map(id,port);
                 if (map == NULL) continue;

                 if (map->display != NULL)   
                 {
                   if (port != 0) {
                       XClientMessageEvent CME;

                       CME.type = ClientMessage;
                       CME.window = port;
                       CME.display = (Display*)map->display;
                       CME.format = 16;		//(SPR 163792) changed the last param (CME.format) from 32 to 16
                       struct window_notify_data_field *data_ptr =
                           (struct window_notify_data_field *) & CME.data.l[0];

                       data_ptr -> param1 = p1;
                       data_ptr -> param2 = p2;
                       data_ptr -> param3 = p3;
                       data_ptr -> param4 = p4;
                       data_ptr -> param5 = 0;
                       data_ptr -> progno = EV_CURTP->GetProgNumber();
                       data_ptr -> sender_id = sender_id;
                       data_ptr -> command_id = command_id;
                       data_ptr -> object_ptr.SetNull();

                       signed int status = XSendEvent ((Display*)map->display, port, 1, 0,
                                             (XEvent *)& CME);
                       XFlush((Display*)map->display);
                   }
                 }
               }
               break;
           }
       }
    }
}

// This control notify only has command, no data
void
ControlNotify(ev_action action)
{
				  // All control process ids are saved in tr_sp
    SharedMemory::lock shmLock;
    EV_SharedMemory::MapAll();
    EV_WNIDRecArray *id_array = (EV_WNIDRecArray *)tr_sp->wnid_array.dref();
    int size = id_array->GetSize();
    for (int ii = 0; ii < size; ii++)  {
       EV_WNIDRec *rec = (*id_array)[ii].dref();
       // Don't send to myself
       if (rec == NULL) continue;
       int id = rec->GetWNID();
       if ( id != my_sender_id && id >= 0) {
           EV_WN_TYPE type = rec->GetWNType();
           switch (type)
           {
             case EV_CNTRAL:
               if (action == EV_QUIT || action == EV_DISCONNECT)
                   continue;
               EV_CentralCommand (action,NULL,0,EV_CURTP->GetProgNumber(),
                                  command_id);
               break;
             case EV_FOREMAN:
               {
                   EV_CURTP->NotifyForeman(action,0,0,0,0,0,0,0);
               }
               break;
             default:
               {
                   if (action == EV_QUIT || action == EV_DISCONNECT) continue;
                   unsigned int port = rec->GetWNPort();
                   LocalWnMap *map;
                   map = ev_get_create_local_wn_map(id,port);
                   if (map == NULL) continue;
                   if (map->display != NULL)   
                   {
                       if (port != 0) {
                           XClientMessageEvent CME;

                           CME.type = ClientMessage;
                           CME.window = port;
                           CME.display = (Display*)map->display;
                           CME.format = 16;		//(SPR 163792) changed the last param (CME.format) from 32 to 16
                           struct window_notify_data_field *data_ptr =
                                                                      (struct window_notify_data_field *) & CME.data.l[0];

                           data_ptr -> param1 = action;
                           data_ptr -> param2 = 0;
                           data_ptr -> param3 = 0;
                           data_ptr -> param4 = 0;
                           data_ptr -> param5 = 0;
                           data_ptr -> progno = EV_CURTP->GetProgNumber();
                           data_ptr -> sender_id = sender_id;
                           data_ptr -> command_id = command_id;
                           data_ptr -> object_ptr.SetNull();

                           signed int status = XSendEvent ((Display*)map->display, port, 1, 0,
                                                     (XEvent *)& CME);
                           XFlush((Display*)map->display);
                       }
                   }
               }
               break;
           }
       }
   }
}



