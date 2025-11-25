// test_filename.cxx -- test for FILENAME class 

/* Revision History
 *  02-14-00        bji     -Added some printf's and PASS/FAIL to clarify the output  
 *  10-28-92        alb     -Created
 */


// test_filename is designed to be used in a local classlib subsystem

#include <util/ltx_trans_path.h>
#include "include/filename.hxx"

static VOID error (STS &sts)
    {
    if (!sts.ok())
        {
        fprintf (stderr, "%s\n", sts.msg());
        sts.clear ();
        }
    }

int 
main ()
    {
    TEXT buf[MAXPATHLEN];
    TEXT d[MAXPATHLEN];
    TEXT n[MAXPATHLEN];
    TEXT l[MAXPATHLEN];
    STS sts; 
    FILENAME tmp;
    FILENAME f1d;
    FILENAME f1n;
    FILENAME f10;
    FILENAME f12;
    FILENAME f13;
    FILENAME f14;
    FILENAME f15;
    
    f1d = (TEXT *)"/vobs/ltx_libs/classlib";
    f1n = (TEXT *)"/vobs/ltx_libs/classlib/filename.cxx";
    FILENAME f2 ((TEXT *)"/vobs/ltx_libs/classlib/filename.cxx");
    FILENAME f3 (f2);
    FILENAME f4 ((TEXT *)"tbl.cxx");
    FILENAME f5 ((TEXT *)"/vobs/ltx_libs/classlib");
    FILENAME f6 ((TEXT *)"no_known_file"); 
    FILENAME f7 ((TEXT *)"alias_tbl"); 
    FILENAME f8 ((TEXT *)"./poo");
    FILENAME f9 ((TEXT *)"../poo");
    f10 = (TEXT *)"foo";
    FILENAME f11;
    f11 = f10; 
    f12 = f1d.leaf(buf);
    f13 = (TEXT *)"file";
    f14 = (TEXT *)"testdir"; 
    f15 = (TEXT *)"/vobs/ltx_libs/classlib/tbl.cxx";

    // test constructors, operators, leaf(), name()

    printf ("\n********Testing constructors, operators*********\n\n");
    printf ("f1d: ");
    f1d.print_n();
    printf ("Expecting %s", "/vobs/ltx_libs/classlib");
    if (f1d.name() == "/vobs/ltx_libs/classlib") printf(".....PASSED\n\n");
    else printf(".....FAILED\n\n");
    printf ("f1n: ");
    f1n.print_n();    
    printf ("Expecting %s", "/vobs/ltx_libs/classlib/filename.cxx");
    if (f1n.name() == "/vobs/ltx_libs/classlib/filename.cxx") printf(".....PASSED\n\n");
    else printf(".....FAILED\n\n");
    printf ("f2: ");
    f2.print_n();
    printf ("Expecting %s", "/vobs/ltx_libs/classlib/filename.cxx");
    if (f2.name() == "/vobs/ltx_libs/classlib/filename.cxx") printf(".....PASSED\n\n");
    else printf(".....FAILED\n\n");
    printf ("f3: ");
    f3.print_n();   
    printf ("Expecting %s", "/vobs/ltx_libs/classlib/filename.cxx");
    if (f3.name() == "/vobs/ltx_libs/classlib/filename.cxx") printf(".....PASSED\n\n");
    else printf(".....FAILED\n\n");
    printf ("f11: ");
    f11.print_n(); 
    printf ("Expecting %s", "foo");
    if (f11.name() == "foo") printf(".....PASSED\n\n");
    else printf(".....FAILED\n\n");
    printf ("f12: ");
    f12.print_n();
    printf ("Expecting %s", "classlib");
    if (f12.name() == "classlib") printf(".....PASSED\n\n");
    else printf(".....FAILED\n\n");
    if (f2.name() == "/vobs/ltx_libs/classlib/filename.cxx")
        printf ("f2 == \"/vobs/ltx_libs/classlib/filename.cxx\"....PASSED\n");
    else
        printf ("f2 == \"/vobs/ltx_libs/classlib/filename.cxx\" ....FAILED\n");
    if (f2 == f2.name())
        printf ("f2 == f2.name() ......PASSED\n");
    else
        printf ("f2 == f2.name() .....FAILED\n");
    if (eq (f1n, f3))
        printf ("eq (f1n, f2) ......PASSED\n\n");
    else
        printf ("eq (f1n, f2) ......FAILED\n\n");

// test methods for file name components and types, expand_name(), make_link(),

    printf ("\n********Testing for components and types*********\n\n");
    
    if (f5.is_dir())
        printf ("%s is a directory.....PASSED\n", f5.name());
    else
        printf ("f5.is_dir() ....FAILED\n");
    if (!f5.is_reg())
        printf ("%s is not a regular file.....PASSED\n", f5.name());
    else
        printf ("!f5.is_reg() ....FAILED\n");
    if (f4.is_link())
        printf ("%s is a link.....PASSED\n", f4.name());
    if (! f2.is_link())
        printf ("%s is not a link.....PASSED\n", f2.name());
    else
        printf ("!f2.is_link() .....FAILED\n");

    if (!f15.is_link())
        printf ("%s is not a link.....PASSED\n", f15.name());
    else
        printf ("!f15.is_link() ....FAILED\n");

    if (f12.is_leaf())
        printf ("%s has a leaf......PASSED\n", f12.name());
    else
        printf ("f12.is_leaf().....FAILED\n");  

    if (!f1d.is_leaf())
        printf ("%s is not a leaf....PASSED\n", f1d.name());
    else
        printf ("! f1d.is_leaf failed....FAILED\n"); 

    tmp = (TEXT *)"xxx/";
    tmp.leaf(buf);
    if (!*buf)
        printf ("%s has no leaf....PASSED\n", tmp.name());
    else
        printf ("tmp.leaf(%s) ....FAILED\n", tmp.name()); 

    tmp = (TEXT *)"/xxx";
    tmp.leaf(buf);
    if (buf)
        printf ("%s has no leaf....PASSED\n", tmp.name());
    else
        printf ("tmp.leaf(%s) .....FAILED\n", tmp.name()); 

    tmp = (TEXT *)"xxx:/yyy";
    tmp.leaf(buf);
    if (buf)
        printf ("%s has a leaf....PASSED\n", tmp.name());
    else
        printf ("tmp.leaf(%s) .....FAILED\n", tmp.name()); 

    tmp = (TEXT *)"//xxx";
    tmp.leaf(buf);
    if (!*buf)
        printf ("%s has no leaf.....PASSED\n", tmp.name());
    else
        printf ("tmp.leaf(%s) .....FAILED\n", tmp.name()); 

    tmp = (TEXT *)"//xxx/yyy";
    tmp.leaf(buf);
    if (buf)
        printf ("%s has a leaf....PASSED\n\n", tmp.name());
    else
        printf ("tmp.leaf(%s) .....FAILED\n\n", tmp.name()); 

    tmp = (TEXT *)"//xxx/yyy/zzz";
    tmp.leaf(buf);
    printf ("leaf of %s is %s", tmp.name(), buf);
    if (buf) printf("....PASSED\n");
    else printf("....FAILED\n");

    tmp = (TEXT *)"yyy";
    tmp.leaf(buf);
    printf ("leaf of %s is %s", tmp.name(), buf); 
    if (buf) printf("....PASSED\n");
    else printf("....FAILED\n");
    
    tmp = (TEXT *)"xxx/yyy";
    tmp.leaf(buf);
    printf ("leaf of %s is %s", tmp.name(), buf);
    if (buf) printf("....PASSED\n");
    else printf("....FAILED\n");

    tmp = (TEXT *)"xxx//yyy";
    tmp.leaf(buf);
    printf ("leaf of %s is %s", tmp.name(), buf);
    if (buf) printf("....PASSED\n\n");
    else printf("....FAILED\n\n");

    printf ("f1d.dir(buf): %s\n", f1d.dir(buf));
    printf ("expecting:  /vobs/ltx_libs\n\n");

    printf ("f1d.dir(buf,YES): %s\n", f1d.dir (buf, YES));
    printf ("expecting: %s\n\n", "/vobs/ltx_libs/");

    printf ("f1n.dir(buf): %s\n", f1n.dir(buf));
    printf ("expecting:  /vobs/ltx_libs/classlib\n\n");

    printf ("f1n.dir(buf,YES): %s\n", f1n.dir (buf, YES));
    printf ("expecting: %s\n\n", "/vobs/ltx_libs/classlib/");

    f1d.components (n, d, l);
    printf ("f1d components, node: %s, directory: %s, leaf: %s\n",
             n, d, l);
    printf ("expecting: , /vobs/ltx_libs, classlib\n\n");

    f1n.components (n, d, l);
    printf ("f1n components, node: %s, directory %s, leaf %s\n",
             n, d, l);
    printf ("expecting: , /vobs/ltx_libs/classlib, filename.cxx\n\n");

    f1d.components (n, d, l, YES);
    printf ("f1d components, node: %s, directory: %s, leaf: %s\n",
             n, d, l);
    printf ("expecting: , /vobs/ltx_libs/, classlib\n\n");

    f1n.components (n, d, l, YES);
    printf ("f1n components, node: %s, directory %s, leaf %s\n",
             n, d, l);
    printf ("expecting: , /vobs/ltx_libs/classlib/, filename.cxx\n\n"); 

    f4.components (n, d, l);
    printf ("f4 components, node: %s, directory: %s, leaf: %s\n",
             n, d, l);
    printf ("expecting , ., tbl.cxx\n\n"); 

    f4.components (n, d, l, YES);
    printf ("f4 components, node: %s, directory: %s, leaf: %s\n",
             n, d, l);
    printf ("expecting , ./, tbl.cxx\n\n"); 

    f8.components (n, d, l);
    printf ("f8 components, node: %s, directory: %s, leaf: %s\n",
             n, d, l);
    printf ("expecting , ., poo\n\n");

    f9.components (n, d, l, YES);
    printf ("f8 components, node: %s, directory: %s, leaf: %s\n",
             n, d, l);
    printf ("expecting , ../, poo\n\n"); 

   printf ("\n********Testing paths*********\n");
    
    f1d.path (buf);
    printf ("f1d.path %s\n", buf);
    printf ("expecting /vobs/ltx_libs\n");

    f1d.path (buf, YES);
    printf ("f1d.path %s\n", buf);
    printf ("expecting /vobs/ltx_libs/\n");

    f1n.path (buf);
    printf ("f1n.path %s\n", buf);
    printf ("expecting /vobs/ltx_libs/classlib\n");

    f1n.path (buf, YES);
    printf ("f1d.path %s\n", buf);
    printf ("expecting /vobs/ltx_libs/classlib/\n");

    f2.path (buf);
    printf ("f2.path %s\n", buf);
    printf ("expecting /vobs/ltx_libs/classlib\n");

    f2.path (buf, YES);
    printf ("f2.path %s\n", buf);
    printf ("expecting /vobs/ltx_libs/classlib/\n");

    f4.path (buf);
    printf ("f4.path %s\n", buf);
    printf ("expecting .\n");

    f4.path (buf, YES);
    printf ("f4.path %s\n", buf);
    printf ("expecting ./\n");

    f1n.extend (buf, ".o");
    printf ("f1n.extend: %s\n", buf);
    printf ("expecting: /vobs/ltx_libs/classlib/filename.o\n\n");

    f1n.extend (buf, "o");  // omitting leading '.' in extension
    printf ("f1n.extend: %s\n", buf);
    printf ("expecting: /vobs/ltx_libs/classlib/filename.o\n\n");

    // is_pathname extension

    printf ("\n********Testing for extensions*********\n");
    
    tmp = (TEXT *)".cshrc";
    tmp.extension (buf);
    if (!*buf)
        printf ("%s has no extension.....PASSED\n", tmp.name());
    else
        printf ("tmp.extension(%s) .....FAILED\n", tmp.name());

    tmp = (TEXT *)"/tmp/.cshrc";
    tmp.extension (buf);
    if (!*buf)
        printf ("%s has no extension.....PASSED\n", tmp.name());
    else
        printf ("tmp.extension(%s) .....FAILED\n", tmp.name());

    tmp = (TEXT *)"cshrc.";
    tmp.extension (buf);
    if (!*buf)
        printf ("%s has no extension.....PASSED\n", tmp.name());
    else
        printf ("tmp.extension(%s) .....FAILED\n", tmp.name()); 

    tmp = (TEXT *)"csh.rc";
    tmp.extension(buf);
    printf ("tmp.extension (%s) is %s\n", tmp.name(), buf);

    tmp = (TEXT *)"../../tmp/.csh.rc"; 
    tmp.extension(buf);
    printf ("tmp.extension (%s) is %s\n", tmp.name(), buf);
    tmp.extension(buf,YES);
    printf ("tmp.extension (%s,YES) is %s\n", tmp.name(), buf);

    tmp = (TEXT *)"foo";
    if (!tmp.is_pathname())
        printf ("%s is not a path name.....PASSED\n", tmp.name());
    else
        printf ("tmp.is_pathname(%s) .....FAILED\n", tmp.name()); 

    tmp = (TEXT *)"./foo"; 
    if (tmp.is_pathname())
        printf ("%s is a path name....PASSED\n", tmp.name());
    else
        printf ("tmp.is_pathname(%s) .....FAILED\n", tmp.name());


    tmp = (TEXT *)"//poo/foo";
    if (!tmp.is_pathname())
        printf ("%s is not a path name.....PASSED\n", tmp.name());
    else
        printf ("tmp.is_pathname(%s) .....FAILED\n", tmp.name());

    tmp = (TEXT *)"poo/foo.o";
    if (tmp.is_pathname())
        printf ("%s is a path name.....PASSED\n", tmp.name());
    else
        printf ("tmp.is_pathname(%s) .....FAILED\n", tmp.name()); 

    tmp = (TEXT *)"noo:/poo/foo.o";
    if (tmp.is_pathname())
        printf ("%s is a path name.....PASSED\n", tmp.name());
    else
        printf ("tmp.is_pathname(%s) .....FAILED\n", tmp.name()); 

    // extension_exists exists path

    printf ("\n********Testing extension_exists exists path*********\n\n");

    if (f1n.extension_exists (".o"))
       printf ("f1n.extension_exists (\".o\")....PASSED\n");
    else
       printf ("f1n.extension_exists (\".o\") .....NO .O FILE SEEN HERE\n");

    if (! f1n.extension_exists (".po"))
        printf ("! f1n.extension_exists (\".po\").....PASSED\n\n");
    else
        printf (" ! fln.extension_exists (\".po\") .....FAILED\n\n"); 

    tmp = f4.new_path (buf, f5.name());
    printf ("tmp: %s\n", tmp.name());
    printf ("expecting: /vobs/ltx_libs/classlib/tbl.cxx\n\n");

    if (tmp.exists())
        printf ("tmp exists....PASSED\n");
    else
        printf ("tmp.exists() .....FAILED\n");

   if (f4.is_link_exists())
        printf ("f4 has a link target\n");
   else
        printf ("f4.is not a link\n");

    f1d.full_path (buf, sts);
    printf ("f1d.full_path: %s\n", buf);
    printf ("expecting: /vobs/ltx_libs/classlib\n\n");

    f4.full_path (buf, sts);
    printf ("f4.full_path: %s\n", buf);
    printf ("expecting: /vobs/ltx_libs/classlib/tbl.cxx\n");
    printf ("expecting (current absolute pathname of integ_dir)/tbl.cxx\n");
    printf ("which may be different from line 2\n\n");

    f5.full_path (buf, sts);
    printf ("f5.full_path %s\n", buf);
    printf ("expecting: /vobs/ltx_libs/classlib\n\n");

    tmp = f4;
    tmp.full_path (NULL, sts);
    printf ("tmp.full_path %s\n", tmp.name());
    printf ("expecting: /vobs/ltx_libs/classlib/tbl.cxx\n");
    printf ("expecting (current absolute pathname of integ_dir)/tbl.cxx\n");
    printf ("which may be different from line 2\n\n");

    sys_call ("/bin/touch test_file", sts); 
    error (sts);

    if (f10.exists())
      f10.del();
    f10.make_link ("test_file");
    if (f10.is_link_exists())
        printf ("f10.is_link_exists....PASSED\n");
    else
        printf ("f10.make_link .....FAILED\n");

    tmp = (TEXT *)"test_file";
    tmp.del();

    if (! tmp.exists())
        printf ("! tmp.exists() ....PASSED\n");
    else
        printf ("tmp.del() .....FAILED\n");

    if (f10.is_link())
        printf ("f10.is_link()... PASSED\n");
    else
        printf ("f10.is_link() .....FAILED\n");

    if (! f10.is_link_exists())
        printf ("! f10.is_link_exists() ....PASSED\n");
    else
        printf ("f10.is_link_exists() .....FAILED\n");

    if (! f10.exists())
        printf ("! f10.exists()....PASSED\n");
    else
        printf ("f10.exists() .....FAILED\n");

    f10.del();

    if (!f10.is_link())
        printf ("! f10.is_link()......PASSED\n");
    else
        printf ("f10.is_link() .....FAILED\n");

// test copy, move, rename, backup

    printf ("\n********Testing copy, move, rename, backup*********\n\n");

    sys_call ("/bin/mkdir test_dir", sts);
    error (sts);

    f2.copy ("copy_of_f2");
    tmp = (TEXT *)"copy_of_f2";
    if (tmp.exists())
        printf ("%s exists....PASSED\n", tmp.name());
    else
        printf ("f2.copy .....FAILED\n");
    
    tmp.rename ("dup_of_f2");
    if (tmp.exists())
        printf ("%s exists....PASSED\n", tmp.name());
    else
        printf ("tmp.rename .....FAILED\n");

    FILENAME tmp1;
    tmp1 = (TEXT *)"dup_of_f2.bak";
    tmp.backup (sts);
    error (sts);

    if (tmp1.exists())
        {
        printf ("tmp.copy succeeded.....PASSED\n");
        tmp1.del (sts);
        error (sts);
        }
    else
        printf ("tmp.copy .....FAILED\n");

    tmp.move ("test_dir");
    if (! tmp.exists())
        printf ("%s no longer exists.....PASSED\n", tmp.name());
    else
        printf ("tmp.move ....FAILED\n");

    tmp = tmp.new_path (buf, "test_dir");
    if (tmp.exists())
        printf ("%s exists ....PASSED\n", tmp.name());
    else
        printf ("tmp.move .....FAILED\n");

    tmp.del(sts); 
    printf ("\n");

    

// test del(), delf()

    printf ("\n********Testing del() and delf()*********\n\n");
    
    // del() should not delete a directory
    tmp = (TEXT *)"test_dir";
    printf ("error message should follow\n");
    printf ("expect 'is a directory'\n");
    tmp.del (sts);
    error (sts); 
    printf ("\n");

    // delf() should not delete a directory
    printf ("error message should follow\n");
    printf ("expect 'is a directory'\n");
    tmp.delf(sts);
    error (sts);
    printf ("\n");
    
    if (! tmp.exists())
        printf ("ERROR: tmp.delf succeeded in deleting a directory\n");
    else 
        {
        sys_call ("/bin/rm -rf test_dir", sts);
        error (sts);
        }

    sys_call ("/bin/touch test_file", sts);
    error (sts);
    sys_call ("/bin/chmod 444 test_file", sts);
    error (sts);

    // del() should not delete write-protected file
    tmp = (TEXT *)"test_file";
    printf ("error message should follow: 'no write access'\n");
    tmp.del(sts);
    error (sts); 
    printf ("\n");

    // delf() is able to delete write protected file
    tmp.delf (sts);
    error (sts);
    if (! tmp.exists())
        printf ("tmp.delf %s ...PASSED\n", tmp.name());
    else
        printf ("tmp.delf .....FAILED\n"); 


// test readable and writeable 

    printf ("\n********Testing readable and writeable*********\n\n");
    
    sys_call ("/bin/touch testfile", sts);
    error (sts);

    tmp = (TEXT *)"testfile";

    printf ("tmp.readable: %s\n", tmp.readable()?"YES":"NO");
    printf ("expecting YES\n");
    printf ("tmp.writeable: %s\n", tmp.writeable()?"YES":"NO");
    printf ("expecting YES\n");

    sys_call ("/bin/chmod 444 testfile", sts);
    error (sts);

    printf ("tmp.readable: %s\n", tmp.readable()?"YES":"NO");
    printf ("expecting YES\n");
    printf ("tmp.writeable: %s\n", tmp.writeable()?"YES":"NO");
    printf ("expecting NO\n");

    sys_call ("/bin/chmod 222 testfile", sts);
    error (sts);

    printf ("tmp.readable: %s\n", tmp.readable()?"YES":"NO");
    printf ("expecting NO\n");
    printf ("tmp.writeable: %s\n", tmp.writeable()?"YES":"NO");
    printf ("expecting YES\n");

    sys_call ("/bin/chmod 444 testfile", sts);
    error (sts);

    tmp.del(sts);
    if (sts.ok())
        printf ("tmp.del() works on 444 file at least if owner\n");
    else
        {
        printf ("tmp.del() .....FAILED on 444 file\n");
        sts.clear();
        sys_call ("/bin/rm -f testfile", sts);
        }

   // test search

   printf ("\n********Testing search*********\n\n");

   const char *path = ltx_embed_transform_path("/bin  /usr/bin::/ltx/com");

   tmp = (TEXT *)"rm";
   if (tmp.search (buf))
        printf ("found rm as %s....PASSED\n", buf);
   else
        printf ("tmp.search .....FAILED\n");

   if (tmp.search (buf, path))
        printf ("found rm as %s....PASSED\n", buf);
   else
        printf ("tmp.search .....FAILED\n");

   tmp = (TEXT *)"touch";

   if (tmp.search (buf))
        printf ("found touch as %s....PASSED\n", buf);
   else
        printf ("tmp.search .....FAILED\n");

   if (tmp.search (buf, path))
        printf ("found touch as %s....PASSED\n", buf);
   else
        printf ("tmp.search .....FAILED\n");


   tmp = (TEXT *)"./led";
   if (tmp.search (buf))
        {
        printf ("found led as %s....PASSED\n", buf);
        printf ("expecting /opt/ltx/ltx_os/com/led\n\n");
        }
    else
        printf ("tmp.search led.bin .....FAILED\n");

   if (tmp.search (buf, path))
        {
        printf ("found led as %s....PASSED\n", buf);
        printf ("expecting /opt/ltx/ltx_os/com/led\n\n");
        }
    else
        printf ("tmp.search led.bin .....FAILED\n");

   chdir ("../editor");
   if (tmp.search (buf))
        {
        printf ("found led as %s....PASSED\n", buf);
        printf ("expecting /opt/ltx/ltx_os/com/led\n\n");
        }
    else
        printf ("tmp.search ./led .....FAILED\n"); 

    tmp = (TEXT *)"non_existent_file";
    if (! tmp.search (buf))
        printf ("%s exists nowhere in PATH....PASSED\n", tmp.name());
    else
        printf ("tmp.search %s .....FAILED\n", tmp.name()); 

    // test size, osize, mod_time, newer_than

    printf ("\n********Testing size, osize, mod_time, newer_than*********\n\n");

    tmp = (TEXT *)"/vobs/ltx_libs/classlib/sun/classlib.a";

    printf ("tmp.size() is %0ld\n", tmp.size());
    printf ("expecting about 1,600,000\n");

    FILE *file = fopen ("/vobs/ltx_libs/classlib/filename.cxx", "r");
    printf ("size of filename.cxx is %0ld\n", osize (file));
    fclose (file);
    printf ("expecting about 40,000\n");


    tmp = (TEXT *)"new_file";
    if (tmp.exists())
        tmp.del();
    sys_call ("/bin/touch new_file", sts);
    if (!sts.ok())
        error (sts);
    else
        {
        printf ("tmp.mod_time is %0ld\n", tmp.mod_time());
        if (tmp.newer_than ("filename.cxx"))
            printf ("new_file is newer than filename.cxx....PASSED\n");
        else
            printf ("tmp.newer_than .....FAILED\n");
        tmp.del();
        }

    // test bad calls, calls with uninitialized file name

    printf ("\n********Testing bad calls, calls with uninitialized file name*********\n\n");
    
    FILENAME tmp2;
    if (tmp2.null())
      printf ("tmp2 is uninitialized....PASSED\n");
    else
      printf ("tmp2.null() .....FAILED\n");

    tmp2.dir(buf);
    tmp2.dir (NULL);
    tmp2.node(buf); 
    tmp2.node (NULL);
    tmp2.leaf(buf);  
    tmp2.leaf (NULL);
    tmp2.components (n,d,l);
    tmp2.components (NULL, NULL, NULL);
    tmp2.extend (buf, buf);
    tmp2.extend (NULL, NULL);
    tmp2.new_path (buf, buf);
    tmp2.new_path (NULL, NULL);
    tmp2.exists();
    tmp2.extension_exists (buf);
    tmp2.extension_exists (NULL);
    tmp2.new_path_exists (buf);
    tmp2.new_path_exists (NULL);
    tmp2.is_link();
    tmp2.is_link_exists ();
    tmp2.is_leaf();
    tmp2.is_dir();
    tmp2.is_reg();
    tmp2.is_type (S_IFREG);
    tmp2.mod_time();
    FILENAME tmp3;
    tmp2.newer_than (tmp3);
    tmp2.full_path (NULL);
    tmp2.make_link (buf);
    tmp2.make_link (NULL); 
    tmp2.del();
    tmp2.delf();
    tmp2.copy (NULL);
    tmp2.move (NULL);
    tmp2.rename (NULL);
    tmp2.search (buf);
    tmp2.search (NULL);

    
    


    }  // main


    
