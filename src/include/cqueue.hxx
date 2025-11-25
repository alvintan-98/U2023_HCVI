// queue header file
// 3/20/90 VG

#ifndef _c_queue_
#define _c_queue_


#define MAX_CQUEUE_EVENT 100

class circular_queue
{
    private :
      void *data_queue[MAX_CQUEUE_EVENT];
      int spos;
      int rpos;

    public :
      circular_queue ()  // constructor
      {
         spos = 0;
         rpos = 0;
      }

      ~circular_queue()  // decoonstructor
      {

      }

      void store ( void* data );
      void* retrieve ();

};

#endif
