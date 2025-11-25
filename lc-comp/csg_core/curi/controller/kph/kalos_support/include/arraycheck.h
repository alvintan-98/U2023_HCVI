/*
 * arraycheck.h -- Copyright (c) 2000, Credence Systems Corp.
 *
 *
 */

#ifndef _ARRAYCHECK_H
#define _ARRAYCHECK_H

/* these functions should only be called through macros, don't call them directly  */
int array_check_1d(const char *array, int array_size, int element_size, int x, const char *file, int line);
int array_check_2d(const char *array, int array_size, int element_size, int row_size, int x, int y, const char *file, int line);
void display_array_error(void);

/*
 * these two macros perform array bounds checking, before an array element is
 * referenced, to determine if the reference will be inside of the array.
 * for one-dimensional arrays:
 *
 *    ARRAY_ASSERT(array, index);
 *
 * for two dimensional arrays
 *
 *    ARRAY_ASSERT2(array, index1, index2)
 *
 *
 * example:
 *
 *   for (i=0; i<k; i++)
 *   {
 *      ARRAY_ASSERT(a, i);
 *      a[i] = i;
 *   }
 */

#ifdef DEBUG
#define ARRAY_ASSERT(a, b) if (array_check_1d(#a, sizeof(a), sizeof(a[0]), b, __FILE__, __LINE__)) display_array_error();
#define ARRAY_ASSERT2(a, b, c) if (array_check_2d(#a, sizeof(a), sizeof(a[0][0]), sizeof(a[0]), b, c, __FILE__, __LINE__)) display_array_error();
#else
#define ARRAY_ASSERT(a, b) /* optimized away */
#define ARRAY_ASSERT2(a, b, c) /* optimized away */
#endif

#endif
/* don't add anything below this line */
