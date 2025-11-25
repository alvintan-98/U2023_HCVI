// queue header file
// 3/20/90 VG

#ifndef __queue_
#define __queue_


#define MAX_QUEUE_EVENT 100

class generic_queue
{
    private :
      void *data_queue[MAX_QUEUE_EVENT];
      int spos;
      int rpos;

    public :
      generic_queue ()  // constructor
      {
         spos = 0;
         rpos = 0;  // queue is empty
      }

      ~generic_queue()  // decoonstructor
      {

      }

      void store ( void* data );
      void* retrieve ();

};

#endif
