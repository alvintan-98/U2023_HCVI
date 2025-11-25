//
//  Jim Lees linked list "stuff"
//

#ifndef _GNODE_HXX_
#define _GNODE_HXX_

#include <stdio.h>

#ifndef L_LIST_HXX
#include <l_list.hxx>
#endif

#ifndef _base_graphics_object_hxx_
#include <bgo_base.hxx>
#endif

class gnode : public l_node  // the derived class for a linked list
{  
   public :
      Bgo* bgo;

      gnode(){ bgo = NULL; };

      ~gnode() {};

      gnode* get_next()
      {
        return ( (gnode*)l_node::get_next());
      }                      

      gnode* get_prev() 
      {
        return ( (gnode*)l_node::get_prev());
      }    
};


#endif /* GNODE_HXX */
