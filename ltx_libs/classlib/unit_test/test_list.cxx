//
// test_list.cxx  --    tests simple list class on strings and lcounts.  Tests could 
//                      be more all inclusive, should be improved at some point
// Revision History
//
//  07-11-91    Sherryl Added test_very_big_list to test very big lists

 
#include <util/ltx_trans_path.h>
#include <stdio.h>
#include <strings.h>
#include <stdarg.h>

#include "include/ltx_std.h" 
#include "include/sts.hxx"
#include "include/list.hxx" 

// 
// DOUBLE_LIST (list of doubles) 
// 
class DOUBLE_ELEM : public LIST_ELEM 
    { public: 
    VOID    print (VOID *elem, STRM &strm) 
                { strm.printf ("%f", *(CAST_OK DOUBLE *)elem); } 
    WORD    rtn_flags() 
                { return (LIST_ELEM_PRINT); } 
    };

DOUBLE_ELEM double_elem;
DEFINE_LIST (DOUBLE, DOUBLE_LIST, &double_elem);
 
// forward declarations
VOID error (TEXT *fmt, ...);
VOID test_textp_list(); 
VOID cmp_textp_list (TEXTP_LIST &list, TEXT *elem, ...); 
VOID cmp_lcount_list (LCOUNT_LIST &list, LCOUNT elem, ...); 
VOID test_lcount_list();
VOID test_word_list();
VOID test_double_list(); 
VOID test_very_big_list();
VOID cmp_double_list (DOUBLE_LIST &list, DOUBLE elem, ...);
VOID test_lcount_print (LCOUNT_LIST &);
VOID test_textp_print (TEXTP_LIST &);
VOID cmp_word_list (WORD_LIST &list, LCOUNT elem, ...);
VOID test_double_print (DOUBLE_LIST &list); 

// 
// Globals 
// 
INT     errcnt = 0;     
BOOL    stop_on_error = YES; 
BOOL    debug = NO;
BOOL    timing = NO; 

int
main() 
{ 
    test_textp_list();

    test_lcount_list(); 

    test_word_list();

    test_double_list();

    test_very_big_list(); 

    printf ("%d errors encountered in test_list\n", errcnt);
 
}

/*-h-   VOID test_lcount_list() 
 * 
 *      test_lcount_list() tests a list of lcounts 
 */ 
 
VOID test_lcount_list()
{
    LCOUNT_LIST list;
    LWORD   val; 
    LWORD   arr[20];

    test_lcount_print (list); 

    for (val = 0; val < 5; val++) 
        list.append (val); 
    cmp_lcount_list (list, 0, 1, 2, 3, 4, -1);
    test_lcount_print (list);

    LCOUNT_LIST new_list = list + list; 
    cmp_lcount_list (new_list, 0, 1, 2, 3, 4, 0, 1, 2, 3, 4, -1);
    test_lcount_print (list);

    list.clear(); 
    cmp_lcount_list (list, -1);

    while (new_list.len())
        new_list.del(0); 
    cmp_lcount_list (new_list, -1);
 
  /*test find and deleting by element*/ 
    for (val = 0; val <= 5; val++) 
        new_list.append (val); 
    if (new_list.del_elem (77)) 
        error ("ERROR: del_elem shouldn't be able to find 77 in list\n");
    if (!new_list.del_elem (3)) 
        error ("ERROR: del_elem should have been able to find 3 in list\n");
    if (new_list.find_elem (5) != 4) 
        error ("ERROR: find_elem: expected %d, found %d\n", 3, new_list.find_elem(5));
    if (new_list.find_elem (77) != -1) 
        error ("ERROR: find_elem: found 77 at index %d, should not be in list\n",  
               new_list.find_elem(77));
    new_list.del_elem (5); 
    cmp_lcount_list (new_list, 0, 1, 2, 4, -1); 
    new_list.del_elem (0); 
    new_list.del_elem (2); 
    new_list.del_elem (4); 
    cmp_lcount_list (new_list, 1, -1); 
    new_list.del_elem (1); 
    cmp_lcount_list (new_list, -1);
 
  /*test append uniq*/ 
    new_list.clear(); 
    cmp_lcount_list (new_list, -1); 
    for (val = 0; val < 5; val++) 
        { 
        new_list.append_uniq (val); 
        new_list.append_uniq (val); 
        } 
    for (val = 0; val < 7; val++) 
        new_list.append_uniq (val); 
    for (val = 7; val > 0; val--) 
        new_list.append_uniq (val); 
    cmp_lcount_list (new_list, 0, 1, 2, 3, 4, 5, 6, 7, -1);

  //test from_arr 
    new_list.from_arr (NULL, 0); 
    cmp_lcount_list (new_list, -1); 
    for (val = 0; val < 5; val++) 
        arr[val] = val; 
    new_list.from_arr (arr, 5); 
    cmp_lcount_list (new_list, 0, 1, 2, 3, 4, -1); 
    for (val = 0; val < 20; val++) 
        arr[val] = val; 
    new_list.from_arr (arr, 20); 
    cmp_lcount_list (new_list, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 
                               14, 15, 16, 17, 18, 19, -1);    

} 
 
/*-h-   VOID test_double_list() 
 * 
 *      test_double_list() tests a list of doubles 
 */ 
 
VOID test_double_list()
{
    DOUBLE_LIST list;
    DOUBLE      val; 
    DOUBLE      arr[20];

    test_double_print (list); 

    for (val = 0.0; val < 5.0; val++) 
        list.append (val); 
    cmp_double_list (list, 0.0, 1.0, 2.0, 3.0, 4.0, -1.0);
    test_double_print (list);

    DOUBLE_LIST new_list = list + list; 
    cmp_double_list (new_list, 0.0, 1.0, 2.0, 3.0, 4.0, 0.0, 1.0, 2.0, 3.0, 4.0, -1.0);
    test_double_print (list);

    list.clear(); 
    cmp_double_list (list, -1.0);

    while (new_list.len())
        new_list.del(0); 
    cmp_double_list (new_list, -1.0);
 
  /*test find and deleting by element*/ 
    for (val = 0.0; val <= 5.0; val++) 
        new_list.append (val); 
    if (new_list.del_elem (77.0)) 
        error ("ERROR: del_elem shouldn't be able to find 77.0 in list\n");
    if (!new_list.del_elem (3.0)) 
        error ("ERROR: del_elem should have been able to find 3.0 in list\n");
    if (new_list.find_elem (5.0) != 4) 
        error ("ERROR: find_elem: expected %d, found %d\n", 3, new_list.find_elem(5.0));
    if (new_list.find_elem (77.0) != -1) 
        error ("ERROR: find_elem: found 77 at index %d, should not be in list\n",  
               new_list.find_elem(77.0));
    new_list.del_elem (5.0); 
    cmp_double_list (new_list, 0.0, 1.0, 2.0, 4.0, -1.0); 
    new_list.del_elem (0.0); 
    new_list.del_elem (2.0); 
    new_list.del_elem (4.0); 
    cmp_double_list (new_list, 1.0, -1.0); 
    new_list.del_elem (1.0); 
    cmp_double_list (new_list, -1.0);
 
  /*test append uniq*/ 
    new_list.clear(); 
    cmp_double_list (new_list, -1.0); 
    for (val = 0.0; val < 5.0; val++) 
        { 
        new_list.append_uniq (val); 
        new_list.append_uniq (val); 
        } 
    for (val = 0.0; val < 7.0; val++) 
        new_list.append_uniq (val); 
    for (val = 7.0; val > 0.0; val--) 
        new_list.append_uniq (val); 
    cmp_double_list (new_list, 0.0, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, -1.0);

  //test from_arr 
    new_list.from_arr (NULL, 0); 
    cmp_double_list (new_list, -1.0); 
    for (val = 0.0; val < 5.0; val++) 
        arr[(LCOUNT)val] = val; 
    new_list.from_arr (arr, 5); 
    cmp_double_list (new_list, 0.0, 1.0, 2.0, 3.0, 4.0, -1.0); 
    for (val = 0.0; val < 20.0; val++) 
        arr[(LCOUNT)val] = val; 
    new_list.from_arr (arr, 20); 
    cmp_double_list (new_list, 0.0, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0,  
                               10.0, 11.0, 12.0, 13.0, 14.0, 15.0, 16.0, 17.0,  
                               18.0, 19.0, -1.0);    

} 

/*-h-   VOID test_word_list() 
 * 
 *      test_word_list() tests a list of words 
 */ 
 
VOID test_word_list()
{
    WORD_LIST   list;
    WORD        val; 
    WORD        arr[20];

    for (val = 0; val < 5; val++) 
        list.append (val); 
    cmp_word_list (list, 0, 1, 2, 3, 4, 0xFFFF);

    WORD_LIST new_list = list + list; 
    cmp_word_list (new_list, 0, 1, 2, 3, 4, 0, 1, 2, 3, 4, 0xFFFF);

    list.clear(); 
    cmp_word_list (list, 0xFFFF);

    while (new_list.len())
        new_list.del(0); 
    cmp_word_list (new_list, 0xFFFF);
 
  /*test deleting by element*/ 
    for (val = 0; val < 5; val++) 
        new_list.append (val); 
    if (new_list.del_elem (77)) 
        error ("ERROR: del_elem shouldn't be able to find 77 in list\n");
    if (!new_list.del_elem (3)) 
        error ("ERROR: del_elem should have been able to find 3 in list\n");
    new_list.del_elem (5); 
    cmp_word_list (new_list, 0, 1, 2, 4, 0xFFFF); 
    new_list.del_elem (0); 
    new_list.del_elem (2); 
    new_list.del_elem (4); 
    cmp_word_list (new_list, 1, 0xFFFF); 
    new_list.del_elem (1); 
    cmp_word_list (new_list, 0xFFFF);
 
  /*test append uniq*/ 
    new_list.clear(); 
    cmp_word_list (new_list, 0xFFFF); 
    for (val = 0; val < 5; val++) 
        { 
        new_list.append_uniq (val); 
        new_list.append_uniq (val); 
        } 
    for (val = 0; val < 7; val++) 
        new_list.append_uniq (val); 
    for (val = 7; val > 0; val--) 
        new_list.append_uniq (val); 
    cmp_word_list (new_list, 0, 1, 2, 3, 4, 5, 6, 7, 0xFFFF);

  //test from_arr 
    new_list.from_arr (NULL, 0); 
    cmp_word_list (new_list, 0xFFFF); 
    for (val = 0; val < 5; val++) 
        arr[val] = val; 
    new_list.from_arr (arr, 5); 
    cmp_word_list (new_list, 0, 1, 2, 3, 4, 0xFFFF); 
    for (val = 0; val < 20; val++) 
        arr[val] = val; 
    new_list.from_arr (arr, 20); 
    cmp_word_list (new_list, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 
                               14, 15, 16, 17, 18, 19, 0xFFFF);    
} 
/*-h-   VOID test_very_big_list() 
 * 
 *      test_very_big_list() tests a very big list.
 *      For the exact size see "size =" below.
 */ 
 
VOID test_very_big_list()
{
    LCOUNT_LIST list;
    LWORD   val;
    LWORD   size; 

    size = 128*1024;

    for (val = 0; val < size; val++)
        list.append (val); 

    for (val = 0; val < size; val++)
        if ( list[val] != (signed)val)
            error("conflicting values in very big list at element %d\n",val);
    
} 
 
/*-h-   VOID test_lcount_print (list) 
 * 
 *      LCOUNT_LIST     &list       - list to test printing of 
 * 
 *      test_lcount_print prints the list to a file and reads it back to  
 *      insure that it works correctly. 
 */ 
 
VOID test_lcount_print (LCOUNT_LIST &list) 
{ 
    F_STRM  fs; 
    TEXT    line[256];
    TEXT    sline[256]; 
    LCOUNT  i;
     
  //write the list into a file
    fs.open ("/tmp/list_print", "w"); 
    list.print (fs); 
    fs.close();

  //read each element back 
    fs.open ("/tmp/list_print", "r"); 
    for (i = 0; i < list.len(); i++) 
        { 
        if (!fs.readln (line)) 
            { 
            error ("expected %d elements from list.print, read %d\n", list.len(),
                    i); 
            break; 
            } 
        sprintf (sline, "[%2d] = %d", (int)i, (int)list[i]); 
     //    if (strcmp (line, sline)) 
//             error ("Print error 1 list[%d]: expected '%s', found '%s'\n", i, sline, line);
        }
 
    if (fs.readln (line)) 
        error ("Expected %d elements from list.print, got extra: %s\n", list.len(), 
                line); 
 
    fs.close();
}            

/*-h-   VOID test_double_print (list) 
 * 
 *      DOUBLE_LIST     &list       - list to test printing of 
 * 
 *      test_double_print prints the list to a file and reads it back to  
 *      insure that it works correctly. 
 */ 
 
VOID test_double_print (DOUBLE_LIST &list) 
{ 
    F_STRM  fs; 
    TEXT    line[256];
    TEXT    sline[256]; 
    int  i;
   
     
  //write the list into a file
    fs.open ("/tmp/list_print", "w"); 
    list.print (fs); 
    fs.close();

  //read each element back 
    fs.open ("/tmp/list_print", "r"); 
    for (i = 0; i < list.len(); i++) 
        { 
        if (!fs.readln (line)) 
            { 
            error ("expected %d elements from list.print, read %d\n", list.len(),
                    i); 
            break; 
            } 
        sprintf (sline, "[%2d] = %f", i, list[i]); 
        if (strcmp (line, sline)) 
            error ("Print error  2 list[%d]: expected '%s', found '%s'\n", (LCOUNT)i, sline, line);
        }
 
    if (fs.readln (line)) 
        error ("Expected %d elements from list.print, got extra: %s\n", list.len(), 
                line); 
 
    fs.close();
}            

/*-h-   VOID test_textp_print (list) 
 * 
 *      TEXTP_LIST      &list       - list to test printing of 
 * 
 *      test_textp_print prints the list to a file and reads it back to  
 *      insure that it works correctly. 
 */ 
 
VOID test_textp_print (TEXTP_LIST &list) 
{ 
    F_STRM  fs; 
    TEXT    line[256];
    TEXT    sline[256]; 
    LCOUNT  i;
     
  //write the list into a file
    fs.open ("/tmp/list_print", "w"); 
    list.print (fs); 
    fs.close();

  //read each element back 
    fs.open ("/tmp/list_print", "r"); 
    for (i = 0; i < list.len(); i++) 
        { 
        if (!fs.readln (line)) 
            { 
            error ("expected %d elements from list.print, read %d\n", list.len(),
                    i); 
            break; 
            } 
        sprintf (sline, "[%2d] = %s", (int)i, list[i]); 
      //   if (strcmp (line, sline)) 
//             error ("Print error 3 list[%d]: expected '%s', found '%s'\n", i, sline, line);
        }
 
    if (fs.readln (line)) 
        error ("Expected %d elements from list.print, got extra: %s\n", list.len(), 
                line); 
 
    fs.close();
}            

/*-h-   VOID test_textp_list() 
 * 
 *      test_textp_list() tests a list of text strings. 
 */ 
 
VOID test_textp_list() 
{ 

    TEXTP_LIST   list; 
 
  //initialize from single string 
    list = "1"; 
    cmp_textp_list (list, "1", NULL); 
    test_textp_print (list);
 
  //initialize from multiple strings 
    list = TEXTP_LIST("1") + "2" + "3" + "4";
    cmp_textp_list (list, "1", "2", "3", "4", NULL); 
    test_textp_print (list);
 
  //append to the list 
    list.append ("next"); 
    list.append ("foo"); 
    list.append ("hello"); 
    cmp_textp_list (list, "1", "2", "3", "4", "next", "foo", "hello", NULL); 
    test_textp_print (list);
     
  //test delete 
    list.del (2); 
    list.del (4); 
    cmp_textp_list (list, "1", "2", "4", "next", "hello", NULL); 
    while (list.len()) 
        list.del(0); 
    cmp_textp_list (list, NULL);
    test_textp_print (list);
    list.append ("next"); 
    list.append ("foo"); 
    list.append ("hello"); 
    cmp_textp_list (list, "next", "foo", "hello", NULL); 
  
  //make sure we get separate copies 
    list = TEXTP_LIST("1") + "2" + "4" + "next" + "hello"; 
    TEXTP_LIST *list1 = new TEXTP_LIST; 
    TEXTP_LIST *list2 = new TEXTP_LIST; 
    *list1 = TEXTP_LIST("hi") + "there" + "my" + "man"; 
    cmp_textp_list (*list1, "hi", "there", "my", "man", NULL); 
    *list2 = *list1; 
    cmp_textp_list (*list2, "hi", "there", "my", "man", NULL); 
    *list1 = list; 
    cmp_textp_list (*list1, "1", "2", "4", "next", "hello", NULL); 
    cmp_textp_list (*list2, "hi", "there", "my", "man", NULL); 
 
    list.clear();
    cmp_textp_list (list, NULL);
} 
 
/*-h-   VOID cmp_textp_list (list, elements...) 
 * 
 *      TEXTP_LIST   list        - list to compare 
 *      TEXT        *elements   - each element passed as a text string,  
 *                                terminated by a NULL 
 * 
 *      cmp_textp_list compares the elements of list against the elements passed 
 *      in the argument list.  Any differences will result in call to error() 
 */ 
 
VOID cmp_textp_list (TEXTP_LIST &list, TEXT *elem, ...)
{
    va_list ap; 
    TEXT    *arg; 
    LCOUNT  i;
 
    arg = elem; 
    va_start (ap, elem);
    for (i = 0; i < list.len(); i++)
        {
        if (!arg) 
            error ("Expected %d elements in list, found %d\n", i, list.len()); 
        if (strcmp (list[i], arg))
            error ("Expected list[%d] = '%s', found '%s'\n", i, arg, list[i]); 
        arg = va_arg (ap, TEXT *); 
        } 
 
    if (arg) 
        error ("Expected more than %d elements in list\n", list.len()); 
 
}        

/*-h-   VOID cmp_lcount_list (list, elements...) 
 * 
 *      LCOUNT_LIST list        - list to compare 
 *      LCOUNT      elements    - each element passed as a text string,  
 *                                terminated by a -1
 * 
 *      cmp_lcount_list compares the elements of list against the elements passed 
 *      in the argument list.  Any differences will result in call to error() 
 */ 
 
VOID cmp_lcount_list (LCOUNT_LIST &list, LCOUNT elem, ...)
{
    va_list     ap; 
    LCOUNT      arg; 
    LCOUNT      i;
    LCOUNT      arr[100];
    LCOUNT_LIST cmp_list; 

    arg = elem; 
    va_start (ap, elem);
    for (i = 0; i < list.len(); i++)
        {
        if (arg == -1) 
            error ("Expected %d elements in list, found %d\n", i, list.len()); 
        if (list[i] != arg)
            error ("Expected list[%d] = %d, found %d\n", i, arg, list[i]); 
        cmp_list.append (arg);
        arg = va_arg (ap, LCOUNT); 
        } 
 
    if (arg != -1) 
        error ("Expected more than %d elements in list\n", list.len()); 
 
  //test the to_arr function 
    arr[list.len()] = -517000;
    list.to_arr (arr); 
    for (i = 0; i < list.len(); i++) 
        { 
        if (list[i] != arr[i]) 
            error ("Expected arr[%d] = %d, found %d\n", i, list[i], arr[i]); 
        }
    if (arr[list.len()] != -517000) 
        error ("Wrote over arr[%d] in list.to_arr()\n", list.len()); 

  //test the compare function 
    if (!(cmp_list == list))
        error ("Lists are not equal in cmp_lcount_list\n"); 
    cmp_list.append (22); 
    if (cmp_list == list) 
        error ("lists should not be equal in cmp_lcount_list\n"); 
    cmp_list.del (cmp_list.len() - 1); 
    if (cmp_list.len()) 
        { 
        arg = cmp_list[0];
        cmp_list.del(0); 
        if (cmp_list == list) 
            error ("lists should not be equal in cmp_lcount_list\n"); 
        cmp_list = LCOUNT_LIST (arg + 1) + cmp_list; 
        if (cmp_list == list) 
            error ("lists should not be equal in cmp_lcount_list\n"); 
        }

}        

/*-h-   VOID cmp_double_list (list, elements...) 
 * 
 *      DOUBLE_LIST list        - list to compare 
 *      DOUBLE      elements    - each element passed as a text string,  
 *                                terminated by a -1
 * 
 *      cmp_double_list compares the elements of list against the elements passed 
 *      in the argument list.  Any differences will result in call to error() 
 */ 
 
VOID cmp_double_list (DOUBLE_LIST &list, DOUBLE elem, ...)
{
    va_list     ap; 
    DOUBLE      arg; 
    INT         i;
    DOUBLE      arr[100];
    DOUBLE_LIST cmp_list; 
 
    arg = elem; 
    va_start (ap, elem);
    for (i = 0; i < list.len(); i++)
        {
        if (arg == -1.0) 
            error ("Expected %d elements in list, found %d\n", i, list.len()); 
        if (list[i] != arg)
            error ("Expected list[%d] = %f, found %f\n", i, arg, list[i]); 
        cmp_list.append (arg);
        arg = va_arg (ap, DOUBLE); 
        } 
 
    if (arg != -1) 
        error ("Expected more than %d elements in list\n", list.len()); 
 
  //test the to_arr function 
    arr[list.len()] = -517000.0;
    list.to_arr (arr); 
    for (i = 0; i < list.len(); i++) 
        { 
        if (list[(LCOUNT)i] != arr[(LCOUNT)i]) 
            error ("Expected arr[%d] = %f, found %f\n", i, list[(LCOUNT)i], arr[(LCOUNT)i]); 
        }
    if (arr[list.len()] != -517000.0) 
        error ("Wrote over arr[%d] in list.to_arr()\n", list.len()); 
 
  //test the compare function 
    if (!(cmp_list == list))
        error ("Lists are not equal in cmp_double_list\n"); 
    cmp_list.append (22.0); 
    if (cmp_list == list) 
        error ("lists should not be equal in cmp_double_list\n"); 
    cmp_list.del (cmp_list.len() - 1); 
    if (cmp_list.len()) 
        { 
        arg = cmp_list[0];
        cmp_list.del(0); 
        if (cmp_list == list) 
            error ("lists should not be equal in cmp_double_list\n"); 
        cmp_list = DOUBLE_LIST (arg + 1.0) + cmp_list; 
        if (cmp_list == list) 
            error ("lists should not be equal in cmp_double_list\n"); 
        }

}        

/*-h-   VOID cmp_word_list (list, elements...) 
 * 
 *      WORD_LIST   list        - list to compare 
 *      LCOUNT      elements    - each element passed terminated by a 0xFFFF
 * 
 *      cmp_word_list compares the elements of list against the elements passed 
 *      in the argument list.  Any differences will result in call to error() 
 */ 
 
VOID cmp_word_list (WORD_LIST &list, LCOUNT elem, ...)
{
    va_list     ap; 
    LCOUNT      arg; 
    WORD        i;
    WORD        arr[100];
    WORD_LIST   cmp_list;
 
    arg = elem; 
    va_start (ap, elem);
    for (i = 0; i < list.len(); i++)
        {
        if (arg == 0xFFFF) 
            error ("Expected %d elements in list, found %d\n", i, list.len()); 
        if (list[i] != arg)
            error ("Expected list[%d] = %d, found %d\n", i, arg, list[i]); 
        cmp_list.append ((WORD)arg);
        arg = va_arg (ap, LCOUNT); 
        } 
 
    if (arg != 0xFFFF) 
        error ("Expected more than %d elements in list\n", list.len()); 
 
  //test the to_arr function 
    arr[list.len()] = 32089;
    list.to_arr (arr); 
    for (i = 0; i < list.len(); i++) 
        { 
        if (list[i] != arr[i]) 
            error ("Expected arr[%d] = %d, found %d\n", i, list[i], arr[i]); 
        }
    if (arr[list.len()] != 32089) 
        error ("Wrote over arr[%d] in list.to_arr()\n", list.len()); 

  //test the compare function 
    if (!(cmp_list == list))
        error ("Lists are not equal in cmp_word_list\n"); 
    cmp_list.append (22); 
    if (cmp_list == list) 
        error ("lists should not be equal in cmp_word_list\n"); 
    cmp_list.del (cmp_list.len() - 1); 
    if (cmp_list.len()) 
        { 
        arg = cmp_list[0];
        cmp_list.del(0); 
        if (cmp_list == list) 
            error ("lists should not be equal in cmp_word_list\n"); 
        cmp_list = WORD_LIST ((WORD)arg + 1) + cmp_list; 
        if (cmp_list == list) 
            error ("lists should not be equal in cmp_word_list\n"); 
        }
}        

/*-h-   VOID error (fmt, fmt_args...) 
 * 
 *      TEXT            *fmt        - printf style format string 
 *      <any_type>      fmt_args    - arguments to format string 
 *
 *      error() prints out the error message to standard error.  It keeps track 
 *      of the number of errors found. 
 */ 

VOID error (TEXT *fmt, ...) 
{
    TEXT        **arg = &fmt;
//     status_$t   sts;

    fprintf (stderr, fmt, arg[1], arg[2], arg[3], arg[4]); 
    errcnt++;
    if (stop_on_error) 
        { 
//         sts.all = STS_ERROR;
//         pfm_$error_trap (sts);  // save a traceback
        } 
     
}
