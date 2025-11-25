/* Copyright 2000, 2001 Sun Microsystems, Inc. All Rights Reserved
 * wrap.h  - header file  for wrap.c
 */
#ifndef W_WRAP__H
#define W_WRAP__H

#include <stddef.h>     /* For size_t     */

#define BUFFERSIZE 4096
#define DEFAULTLINELIMIT 40
#define DEFAULTFILE "./input.txt"
#define FILENAMEMAX 1024

/* structures */
struct argcntl {
  int line_len;
  char file_name[4096];
};
typedef struct argcntl argcntl;

/* function prototypes */
char *do_wrap(char *string, size_t line_len, size_t source_len);
size_t get_line(char *string, size_t limit);  
int parse_args(argcntl *acP, int argc, char **argv);

#endif /* W_WRAP__H */
