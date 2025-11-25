#include <string>
using namespace std ;


class foo {
public:
  /**
   * methoda
   *
   * @param x  the x-factor
   */
  void methoda(int x) ;
} ;


/*
* #ifdef block done so that VisualSlick 10 can properly parse the doc comments.
* The __attribute__ applied here will enable gcc/g++ to check the validity
* of printf style args when -Wall is applied.  The macro is defined as empty
* so that it will not appear when used with non-gcc compilers(e.g. Solaris CC)
*/
#ifdef __GCC__
  #define GCC_PRINTF_ARG_ATTRS __attribute__ ((format (printf, 1, 2)))
#else
  #define GCC_PRINTF_ARG_ATTRS 
#endif

/*
* using these around prototypes enables them to be called from
* plain ANSI-C as well as C++.   Note:  if the function is to be 'overloaded'
* in some fashion(i.e. another version of this function with different arguments
* then the extern "C" feature cannot be used overloaded functions can't be called
* from ANSI-C.   The core functions make use of the STL 'string' class, but
* these can still be called from C if the final linkage is done with 
* a C++ compiler.
*/
#ifdef __cplusplus
extern "C" { 
#endif


/**
 *  \brief printf like function
 *  Convenience routine that constructs a STL std::string from 
 * a var args list.  Used to support other functions that can
 * benefit from string formatting. 
 * 
 * @param fmt  printf style formating string
 * @param va_args   va_list of arguments
 * 
 * @see man printf(3)
 * 
 * @return  std string of formatted chars
 */
std::string ltx_vsstringf(const char *fmt, va_list va_args) ;

/**
 *    A convenience wrapper around the 'std::string' ctor that accepts
 * printf style arguments.  For applications compiled under gcc/g++
 * the formatting arguments will be checked for consistency <b>IF
 * the -Wall(all warnings) is enabled</b>.   Formatting will be applied to 
 * the 'cmd_fmt' string with the remainder of the arguments
 * and then passed to the system function and the result returned.<p>
 *    The function can accept arbitrarily(but not infinately) large formatting
 * strings and arguments, up to any built-in limits that vsnprintf and system
 * may have.   The length of the formatting result is checked and sufficient
 * space allocated.
 * 
 * <strong>NOTE:</strong>   Unless the shell command is 
 * doing something very simple and non-critical, the return result
 * should always be checked.
 * 
 * @param cmd_fmt   command with printf style formats (e.g.  %s %d %X etc)
 * @return  result from the system function.  
 * @see  man printf(3)
 * @see  man system(3)
 */

  std::string ltx_stringf(const char *fmt, ...) GCC_PRINTF_ARG_ATTRS ;

/**
 *    A convenience wrapper around the 'system' function that accepts
 * printf style arguments.  For applications compiled under gcc/g++
 * the formatting arguments will be checked for consistency <b>IF
 * the -Wall(all warnings) is enabled</b>.   Formatting will be applied to 
 * the 'cmd_fmt' string with the remainder of the arguments
 * and then passed to the system function and the result returned.<p>
 *    The function can accept arbitrarily(but not infinately) large formatting
 * strings and arguments, up to any built-in limits that vsnprintf and system
 * may have.   The length of the formatting result is checked and sufficient
 * space allocated.
 * 
 * <strong>NOTE:</strong>   Unless the shell command is 
 * doing something very simple and non-critical, the return result
 * should always be checked.
 * 
 * @param cmd_fmt   command with printf style formats (e.g.  %s %d %X etc)
 * @return  result from the system function.  
 * @see  man printf(3)
 * @see  man system(3)
 */
  int ltx_systemf(const char *cmd_fmt, ...) GCC_PRINTF_ARG_ATTRS ;


/**
 *   A convenience wrapper around the 'dlopen' function that accepts 
 * printf style arguments.  For applications compiled under gcc/g++
 * the formatting arguments will be checked for consistency <b>IF
 * the -Wall(all warnings) is enabled</b>.   Formatting will be applied to 
 * the 'cmd_fmt' string with the remainder of the arguments
 * and then passed to the 'dlopen' function and the result returned.<p>
 * 
 * @see  man dlopen
 * @see  man printf(3)
 * 
 * @param flag  passed as the 'flag' arugment in dlopen
 * @param name_fmt  printf style format argument
 * @return  dynamic library handle that is returned by 'dlopen'
 * 
 */
  void *ltx_dlopenf(int flag, const char *name_fmt, ...) GCC_PRINTF_ARG_ATTRS ;

/**
 *    A convenience wrapper around the 'putenv' function that accepts
 * printf style arguments.  For applications compiled under gcc/g++
 * the formatting arguments will be checked for consistency <b>IF
 * the -Wall(all warnings) is enabled</b>.   Formatting will be applied to 
 * the 'env_fmt' string with the remainder of the arguments
 * and then passed to the 'dlopen' function and the result returned.<p>
 * <strong>Note:</strong>  the result of the formatting must be compatible
 * with input for the putenv call<p>
 * <strong>Example:</strong><p>
 * const char *old_path = getenv("PATH") ;
 * const char *extra_path = "/usr/something/bin" ;
 * ltx_putenvf("PATH=%s:%s", extra_path) ;
 * 
 * 
 * @see  man putenv
 * @see  man printf(3)
 * 
 * @param flag  passed as the 'flag' arugment in dlopen
 * @param name_fmt  printf style format argument
 * @return  dynamic library handle that is returned by 'dlopen'
 * 
 */
  int ltx_putenvf(const char *env_fmt, ...) GCC_PRINTF_ARG_ATTRS ;

#ifdef __cplusplus
}
#endif
