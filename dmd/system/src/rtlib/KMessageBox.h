/* Copyright (c) 1996,1997  Credence Memory Systems -*- C -*-
 *
 * KMessageBox.h - pop-up message boxes from the i960 on NT
 *
 */

#ifndef _KMESSAGEBOX_H
#define _KMESSAGEBOX_H

#include <ktypes.h>
#include <assert.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 *    KMessageBox Declarations
 */

int KMessageBox(const char* msg, const char* caption, UINT flags);

/*
 * Message box flags (taken from winuser.h). i960 code needs
 * these declarations. NT applications should use the ones
 * in winuser.h.
 */
#ifdef Kalos_i960
#define MB_OK                       0x00000000L
#define MB_OKCANCEL                 0x00000001L
#define MB_ABORTRETRYIGNORE         0x00000002L
#define MB_YESNOCANCEL              0x00000003L
#define MB_YESNO                    0x00000004L
#define MB_RETRYCANCEL              0x00000005L

#define MB_ICONHAND                 0x00000010L
#define MB_ICONQUESTION             0x00000020L
#define MB_ICONEXCLAMATION          0x00000030L
#define MB_ICONASTERISK             0x00000040L
#define MB_ICONWARNING              MB_ICONEXCLAMATION
#define MB_ICONERROR                MB_ICONHAND
#define MB_ICONINFORMATION          MB_ICONASTERISK
#define MB_ICONSTOP                 MB_ICONHAND

#define IDOK                1
#define IDCANCEL            2
#define IDABORT             3
#define IDRETRY             4
#define IDIGNORE            5
#define IDYES               6
#define IDNO                7
#define IDERROR             0  /* not in windows */
#endif


#ifdef __cplusplus
}
#endif

#endif
