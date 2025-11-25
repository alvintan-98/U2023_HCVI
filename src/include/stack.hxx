// generic stack object
// 3/20/90 VG

#ifndef __stack_
#define __stack_


#define MAX_STACK_EVENT 100

class generic_stack
{
    private :
      void *data_stack[MAX_STACK_EVENT];
      int tos;

    public :
      generic_stack ()  // constructor
      {
         tos = 0;
      }

      ~generic_stack()  // decoonstructor
      {

      }

      void* pop ();
      int depth ();  // returns depth of stack ...
      void* read_stack ( int at_index );  // access to complete stack data
      void clear_stack();                 // empty out stack
};

#endif
