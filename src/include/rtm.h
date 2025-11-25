// A include file for rtm.cxx
// Ivy Chow Nov. 15, 1989
#ifndef RTM_H
#define RTM_H

extern void rtm_init();
extern void rtm_exit(
#ifdef __STDC__
int err
#endif
);
#endif
