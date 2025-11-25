// This class is a building block of all the ui linked list objects

#ifndef L_LIST_HXX
#define L_LIST_HXX

class l_node {
  private:
    l_node* prev;
    l_node* next;
    void  make_singular(void); 
    void  insert_at(l_node* place);
    void  set_prev(l_node* new_ptr);
    void  set_next(l_node* new_ptr);


  public:
    l_node(void);
    virtual ~l_node(void);
    int   singular(void);
    void  insert_before(l_node* place);
    void  insert_after(l_node* place);
    void  remove(void);
    void  swap_with(l_node* other_l_node);
    l_node* get_prev(void);
    l_node* get_next(void);
};

#endif



