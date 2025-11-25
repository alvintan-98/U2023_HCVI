
#include "l_list.hxx"

l_node :: l_node(void) {

  make_singular(); /* l_node is not in list, must call this now. */
}


l_node :: ~l_node(void) {

  if (!singular()) {
    remove();
  }
  /* Now its O.K. to kill off. The end of a l_node... */
}


int l_node :: singular(void) {
       
  return((get_next()==this)&&(get_prev()==this)); 
}

void  l_node :: make_singular(void) {

  /* this will make a l_node singular regardless if it is in a list or not!! I.E. IT CAN RIP A LIST APART!!! so watch it.. */
  set_next(this);
  set_prev(this);
}


void l_node :: insert_at(l_node* place) {

  /* Always adds before, if you want to add after move the pointer. */
  if (place) {
    l_node* the_prev = (*place).get_prev();
    set_next(place);
    set_prev(the_prev);
    (*the_prev).set_next(this);
    (*place).set_prev(this);
  }
}


void l_node :: insert_before(l_node* place) {

  insert_at(place);
}


void l_node :: insert_after(l_node* place) {

  place = place->get_next();
  insert_at(place);
}


void l_node :: remove(void) { 

  if (!singular()) {
    l_node* mr_prev = get_prev();
    l_node* mr_next = get_next();
    (*mr_prev).set_next(mr_next);
    (*mr_next).set_prev(mr_prev);
  }
  make_singular(); /* l_node is no longer in list must call this now. */
}


void l_node :: swap_with(l_node* other_l_node) {

  if (other_l_node&&(this!=other_l_node)) {
    l_node* temp = new l_node;
    temp->insert_at(other_l_node);
    other_l_node->remove();
    other_l_node->insert_at(this);
    this->remove();
    insert_at(temp);
    temp->remove();
    delete temp;
  }
}


l_node* l_node :: get_prev(void) {

  return(prev);
}


l_node* l_node :: get_next(void) {

  return(next);
}


void l_node :: set_prev(l_node* new_ptr) {

  prev = new_ptr;
}


void l_node :: set_next(l_node* new_ptr) {

  next = new_ptr;
}



    
