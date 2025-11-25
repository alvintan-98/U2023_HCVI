#include <util/ltx_trans_path.h>
#include <stdlib.h>
#include <iostream.h>
#include "hstring.hxx"

void check(int test, int line)
    {
    if (test == 0)
        {
        cout << "\n*************************************\n"
                  "*            TEST FAILED            *\n"
                  "*************************************\n\n"
             << __FILE__ << ':' << line << "\n\n";
        exit(1);
        }
    }


main(int argc, char **argv, char **environ)
    {
    const char *alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const char *str1 = "This is a string which should have used the copy constructor";
    const char *str2 = "Did we allocate 32 or 64 bytes??";
    const char *str3 = "This was a char * assignment into an uninitialized HString";

    STS sts;

    // Test initialization:
    HString init1 (str2);
    HString init2 (init1);
    HString init3 = str1;
    HString init4 = init3;
    HString init5 = "";
    HString init6 (NULL, sts);

    // Check that strings were initialized properly and that the
    // internal buffers were set up correctly.
    check(sts.ok(), __LINE__);

    check(init1 == str2 && init1.debugBufferSize() == 64, __LINE__);

    check(init2 == init1, __LINE__);

    check(str1 == init3, __LINE__);

    check(init4 == init3 && init4.length() == 60, __LINE__);

    check(init5 == "" && init5.debugBufferSize() == 16 && init5.length() == 0,
          __LINE__);

    check(init6 == "" && init6.debugBufferSize() == 16 && init6.length() == 0,
          __LINE__);

     // Test assignment:
    HString assign1, assign2, assign3;

    assign1 = assign2 = str3;
    check(assign1 == assign2, __LINE__);
    check(assign1 == str3, __LINE__);
    check(assign1 != "fubar", __LINE__);
    check(assign2 == str3, __LINE__);

    // Check that strings were assigned into properly and that the
    // internal buffers were set correctly.
    assign2 = (const char *)NULL;
    check(assign2 == "" && assign2.debugBufferSize() == 16 && assign2.length() == 0,
          __LINE__);
    
    assign2 = assign3 = assign1;
    check(!(assign2 != assign3 || assign1 != assign2 || assign1 != assign3),
          __LINE__);

    assign1 = assign2 = assign3 = "";
    check(!(assign1 != ""), __LINE__);

    assign1 = alphabet;
    check(assign1 == alphabet && assign1.length() == 26, __LINE__);

    // Check tricky uses of assigning string to itself.
    sts.clear();
    assign1.set(assign1.data() + 4, sts);   // This is not legal...
    check(!sts.ok(), __LINE__);
    
    // Check Casting
    assign1 = "101";
    check(atoi(assign1) == 101, __LINE__);

    // Test concatenation:
    HString cat1, cat2;

    cat1 += "AB";
    check(cat1 == "AB", __LINE__);

    cat1 += "BA";
    check(cat1 == "ABBA", __LINE__);

    cat1 += "";
    check(cat1 == "ABBA" && cat1.length() == 4, __LINE__);

    cat1 += cat1;
    check(cat1 == "ABBAABBA", __LINE__);

    cat1 += cat2;
    check(cat1 == "ABBAABBA", __LINE__);

    cat2 += cat1;
    check(cat2 == "ABBAABBA", __LINE__);

    cat1 += cat2;
    check(cat1 == "ABBAABBAABBAABBA", __LINE__);

    // This is legal for cat...
    cat1 += (cat1.data() + 12);
    check(cat1 == "ABBAABBAABBAABBAABBA", __LINE__);
    
    // Test odd-sized minimum buffers.

    // This one has a minimum buffer size of 31.
    sts.clear();
    HString funny_buf(sts, 31);
    check(sts.ok(), __LINE__);
    check(funny_buf.debugBufferSize() == 31, __LINE__);

    // This assignment should force it to double its buffer size.
    funny_buf = init1;
    check(funny_buf.debugBufferSize() == 62, __LINE__);

    // Should go back to its minimum with this assignment.
    init1 = "";
    funny_buf = init1;
    check(funny_buf.debugBufferSize() == 31, __LINE__);

    // Put a ton of Z's in it.
    for (int j = 0; j < 2826; j++)
        funny_buf += "Z";

    // The minimum buffer, obtained by doubling 31, that will hold
    // 2826 characters is 3968.
    check(funny_buf.debugBufferSize() == 3968 && funny_buf.length() == 2826,
          __LINE__);

    // Similar tests for other minimum buffer sizes.
    HString big_buf(sts, 2500);
    check(sts.ok(), __LINE__);
    check(big_buf.debugBufferSize() == 2500, __LINE__);

    big_buf = funny_buf;
    check(big_buf.debugBufferSize() == 5000 && funny_buf.length() == 2826, __LINE__);

    // One is too small for a minimum buffer size.  Make sure it uses 2 instead.
    HString tiny_buf(sts, 1);
    check(sts.ok(), __LINE__);
    check(tiny_buf.debugBufferSize() == 2, __LINE__);

    // The minimum buffer, obtained by doubling 2, that will hold
    // 2826 characters is 4096.
    tiny_buf = funny_buf;
    check(tiny_buf.debugBufferSize() == 4096 && funny_buf.length() == 2826, __LINE__);
    
    // Should all go back to their minimums with this assignment.
    tiny_buf = big_buf = funny_buf = "";
    check(funny_buf.debugBufferSize() == 31 && tiny_buf.debugBufferSize() == 2 &&
          big_buf.debugBufferSize() == 2500, __LINE__);

    // Test clear()
    tiny_buf.clear();
    big_buf.clear();
    funny_buf.clear();
    check(funny_buf.debugBufferSize() == 31 && tiny_buf.debugBufferSize() == 2 &&
          big_buf.debugBufferSize() == 2500, __LINE__);

    // Test const string.
    const HString const_str(alphabet);
    check(const_str == alphabet && const_str.length() == 26, __LINE__);

    // Use a string itself on the heap just for yucks.
    HString *heap_str = new HString(alphabet);
    check(*heap_str == alphabet && heap_str->length() == 26, __LINE__);

    for (int j = 0; j < 26; j++)
        check(alphabet[j] == (*heap_str)[j], __LINE__);

    check(heap_str->index(26, sts) == '\0', __LINE__);

    sts.clear();
    check(heap_str->index(27, sts) == '\0', __LINE__);
    check(!sts.ok(), __LINE__);

//     TEXT **env_var = environ;
//     *heap_str = "Environment variables that start with 'p':\n";

//     while (*env_var)
//         {
//         if (**env_var == 'p' || **env_var == 'P')
//             {
//             *heap_str += *env_var;
//             *heap_str += "\n";
//             }

//         env_var++;
//         }

//     heap_str->dump();

    heap_str->clear();
    check(heap_str->debugBufferSize() == 16 && heap_str->length() == 0
          && *heap_str == "", __LINE__);
    
    delete heap_str;


    // Test "line" operations:
    HString multiLine =
        "COPYRIGHT NOTICE\n"
        "~~~~~~~~~~~~~~~~\n"
        "Nearly all of the files contained in this directory are copyrighted\n"
        "by their respective maintainers.  (Even files without explicit\n"
        "copyright notices are copyrighted under the international Berne\n"
        "Convention, in effect in most countries.)  Some of the files,\n"
        "although certainly not all, prohibit redistribution for any\n"
        "commercial purposes without prior approval; other kinds of\n"
        "restrictions may also be imposed by the maintainers.\n"
        "\n"
        "Approval for use when there are restrictions imposed must be\n"
        "obtained from the maintainers of each file, *NOT* from the\n"
        "maintainers of this archive.  If you have any doubts about whether\n"
        "you may redistribute a particular file for some particular purpose,\n"
        "contact its author.\n"
        "\n"
        "Making a copy for your own personal reading is implicitly allowed.\n"
        "\n";

    check(multiLine.numLines() == 19, __LINE__);

    // Get and check various lines.
    HString line;
    multiLine.line(1, line);
    check(line == "COPYRIGHT NOTICE", __LINE__);
    multiLine.line(10, line);
    check(line == "", __LINE__);
    multiLine.line(11, line);
    check(line == "Approval for use when there are restrictions imposed must be",
          __LINE__);
    multiLine.line(16, line);
    check(line == "", __LINE__);
    multiLine.line(17, line);
    check(line == "Making a copy for your own personal reading is implicitly allowed.", __LINE__);
    multiLine.line(18, line);
    check(line == "", __LINE__);

    //////////

    // Test for a one-liner...
    multiLine = "Hello";
    
    check(multiLine.numLines() == 1, __LINE__);
    multiLine.line(1, line);
    check(line == "Hello", __LINE__);

    //////////

    // This one may cause problems...
    multiLine = "\n\n\n\n";
    
    check(multiLine.numLines() == 5, __LINE__);

    for (int j = 1; j <= multiLine.numLines(); j++)
        {
        multiLine.line(j, line);
        check(line == "", __LINE__);
        }

    check(multiLine.getCountOf('\n') == 4, __LINE__);
    multiLine = "( freedom = slavery ), [ peace = war ], ( ignorance = strength )";
    check(multiLine.getCountOf('\n') == 0, __LINE__);
    check(multiLine.getCountOf('=') == 3, __LINE__);

    HString token;

    multiLine.token(1, "(),= []", token);
    check(token == "freedom", __LINE__);
    multiLine.token(2, "(),= []", token);
    check(token == "slavery", __LINE__);
    multiLine.token(4, "(),= []", token);
    check(token == "war", __LINE__);
    multiLine.token(6, "(),= []", token);
    check(token == "strength", __LINE__);

    // Yow, all done!
    
    printf("************************************\n"
           "*      COMPLETED SUCCESSFULLY      *\n"
           "************************************\n");
    exit(0);
    }
