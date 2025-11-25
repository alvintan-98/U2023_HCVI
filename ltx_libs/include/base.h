/* base.h    - header file for base wrappers
 */
/* 
 *          Copyright 1987 - 1988, LTX Corporation
 */
/*
 *  Revision History:
 *              
    95-07-25    rjn     Added #ifdef APOLLO_TARGET for sparc_nic project
 *  11/08/91    pk      remove include of /sys/ins/base.ins.c
 *  10-07-91    FLB     Added protection against re-including /sys/ins/base.ins.c
 *  05-15-91    Eugene  - changed __cplusplus to _LTX_PROTOTYPES
 *  09-06-88    Dick    - added BASE_H constant
 *  04-27-88    Dick    - added IOS_ID from ios.h
 *  10-26-87    Dick    - original
 */

#ifndef BASE_H 
#define BASE_H 1
                   
/*#ifdef __cplusplus*/
#ifdef _LTX_PROTOTYPES

#else

/*#ifndef stream_$stdin     */ 
/*#include "/sys/ins/base.ins.c"*/
/*#endif*/

#endif /* _LTX_PROTOTYPES */

#ifndef ASTAT
#define ASTAT status_$t
#endif

#ifndef TIMESTAMP
#define TIMESTAMP   time_$clock_t
#endif

#define UID     uid_$t
#define CLOCK   time_$clockh_t

#define IOS_ID      ios_$id_t
#define IOS_STDIN   ios_$stdin
#define IOS_STDOUT  ios_$stdout
#define IOS_ERRIN   ios_$errin
#define IOS_ERROUT  ios_$errout

#define EC2_EC      ec2_$eventcount_t
#define EC2_PTR     ec2_$ptr_t
#define EC2_VAL     LCOUNT

#endif /* BASE_H */
