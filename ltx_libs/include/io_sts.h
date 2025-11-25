/* io_sts.h - contains status codes and messages for the io system
 */
/*
 *             Copyright 1986, LTX Corporation, Westwood, MA
 */
/* Assumes:
 *
 *  "include/status.h"
 *  04-26-91    dano    Added UNIX-style file I/O error designations.
 *  12-05-91    FLB     Added IO_INVALID_CALL and IO_UNIMPLEMENTED_TYPE
 *  03-13-91    JHP     Added IO_NOT_MAILBOX which is used when trying to open 
 *                      a mailbox from cadence
 *  02-22-89    FLB     Added definitions for
 *                          IO_OBJECT_IN_USE,   IO_OBJECT_IN_USE_M,
 *                          IO_BAD_SEEK_POS,    IO_BAD_SEEK_POS_M,
 *                          IO_OBJECT_DELETED,  IO_OBJECT_DELETED_M,
 *                          IO_NOT_THRU_LINK,   IO_NOT_THRU_LINK_M
 *                      so that more of the faults from Apollo can be
 *                      mapped into LTX codes.
 *  
 */

#define IO_ERROR                (IO_STS + 0x0001)
#define IO_ERROR_M              "system error (ltx/io)" 
#define IO_ALREADY_EXISTS       (IO_STS + 0x0002)
#define IO_ALREADY_EXISTS_M     "file already exists (ltx/io)"
#define IO_BOF_ERROR            (IO_STS + 0x0003)
#define IO_BOF_ERROR_M          "illegal seek offset of 0 (ltx/io)"
#define IO_DIR_NOT_FOUND        (IO_STS + 0x0004)
#define IO_DIR_NOT_FOUND_M      "directory in pathname not found (ltx/io)"
#define IO_END_OF_FILE          (IO_STS + 0x0005)
#define IO_END_OF_FILE_M        "end of file (ltx/io)"
#define IO_INVALID_PATHNAME     (IO_STS + 0x0006)
#define IO_INVALID_PATHNAME_M   "invalid pathname (ltx/io)"
#define IO_NAME_NOT_FOUND       (IO_STS + 0x0007)
#define IO_NAME_NOT_FOUND_M     "name not found (ltx/io)"
#define IO_NEVER_CLOSED         (IO_STS + 0x0008)
#define IO_NEVER_CLOSED_M       "system crash prevented close (ltx/io)"
#define IO_NO_MORE_STREAMS      (IO_STS + 0x0009)
#define IO_NO_MORE_STREAMS_M    "no more streams (ltx/io)"
#define IO_NO_RIGHTS            (IO_STS + 0x000a)
#define IO_NO_RIGHTS_M          "no rights to access object (ltx/io)"
#define IO_NOT_OPEN             (IO_STS + 0x000b)
#define IO_NOT_OPEN_M           "file not open (ltx/io)"
#define IO_UNIMPL_FOR_PADS      (IO_STS + 0x000c)
#define IO_UNIMPL_FOR_PADS_M    "not implemented for pads (intnl/io)"
#define IO_UNIMPL_FOR_OCS       (IO_STS + 0x000d)
#define IO_UNIMPL_FOR_OCS_M     "not implemented for ocs (intnl/io)"
#define IO_OCS_NOT_READY        (IO_STS + 0x000e)
#define IO_OCS_NOT_READY_M      "OCS not responding (intnl/io)"                                           
#define IO_INVALID_ACCESS       (IO_STS + 0x000f)
#define IO_INVALID_ACCESS_M     "invalid access type (ltx/io)"
#define IO_INVALID_IOVAR        (IO_STS + 0x0010)
#define IO_INVALID_IOVAR_M      "invalid io var (ltx/io)"
#define IO_STR_TOO_LONG         (IO_STS + 0x0011)
#define IO_STR_TOO_LONG_M       "string truncated (ltx/io)"
#define IO_INVALID_CHAR         (IO_STS + 0x0012)
#define IO_INVALID_CHAR_M       "invalid character found (ltx/io)"
#define IO_NO_MORE_IOVARS       (IO_STS + 0x0013)
#define IO_NO_MORE_IOVARS_M     "no more iovars (ltx/io)"
#define IO_ILLEGAL_OP           (IO_STS + 0x0014)
#define IO_ILLEGAL_OP_M         "illegal i/o operation (ltx/io)" 
#define IO_DLOG_IN_USE          (IO_STS + 0x0015)
#define IO_DLOG_IN_USE_M        "dlog already initialized (intnl/io)"
#define IO_THSIO1_NOT_OPEN      (IO_STS + 0x0016)
#define IO_THSIO1_NOT_OPEN_M    "cannot open th_sio1 (ltx/io)"
#define IO_THSIO1_NOT_READY     (IO_STS + 0x0017)
#define IO_THSIO1_NOT_READY_M   "PH Control not responding (ltx/io)"
#define IO_BUF_TRUNC            (IO_STS + 0x0018)
#define IO_BUF_TRUNC_M          "overflow - data truncated (ltx/io)"
#define IO_INV_CLOSE_MDE        (IO_STS + 0x0019)
#define IO_INV_CLOSE_MDE_M      "invalid close mode option (ltx/io)"
#define IO_BUF_TOO_SMALL        (IO_STS + 0x001a)
#define IO_BUF_TOO_SMALL_M      "no more data (ltx/io)"
#define IO_OBJECT_IN_USE        (IO_STS + 0x001b)
#define IO_OBJECT_IN_USE_M      "object already in use (intnl/io)"
#define IO_BAD_SEEK_POS         (IO_STS + 0x001c)
#define IO_BAD_SEEK_POS_M       "bad seek position"
#define IO_OBJECT_DELETED       (IO_STS + 0x001d)
#define IO_OBJECT_DELETED_M     "object has been deleted"
#define IO_NOT_THRU_LINK        (IO_STS + 0x001e)
#define IO_NOT_THRU_LINK_M      "invalid operation thru link"
#define IO_NOT_MAILBOX          (IO_STS + 0x001f) 
#define IO_NOT_MAILBOX_M        "file is not a mailbox"
#define IO_INVALID_CALL          (IO_STS + 0x0020) 
#define IO_INVALID_CALL_M        "invalid io routine called (intl/io)"
#define IO_UNIMPLEMENTED_TYPE    (IO_STS + 0x0021) 
#define IO_UNIMPLEMENTED_TYPE_M  "called io routine cannot handle indicated data type (intl/io)"
#define IO_UNIX_EPERM            (IO_STS + 0x0022)
#define IO_UNIX_EPERM_M          "[EPERM] Not owner (ltx/io)"
#define IO_UNIX_ENOENT           (IO_STS + 0x0023)
#define IO_UNIX_ENOENT_M         "[ENOENT] No such file or directory (ltx/io)"
#define IO_UNIX_ESRCH            (IO_STS + 0x0024)
#define IO_UNIX_ESRCH_M          "[ESRCH] No such process (ltx/io)"
#define IO_UNIX_EINTR            (IO_STS + 0x0025)
#define IO_UNIX_EINTR_M          "[EINTR] Interrupted system call (ltx/io)"
#define IO_UNIX_EIO              (IO_STS + 0x0026)
#define IO_UNIX_EIO_M            "[EIO] I/O error (ltx/io)"
#define IO_UNIX_ENXIO            (IO_STS + 0x0027)
#define IO_UNIX_ENXIO_M          "[ENXIO] No such device or address (ltx/io)"
#define IO_UNIX_E2BIG            (IO_STS + 0x0028)
#define IO_UNIX_E2BIG_M          "[E2BIG] Arg list too long (ltx/io)"
#define IO_UNIX_ENOEXEC          (IO_STS + 0x0029)
#define IO_UNIX_ENOEXEC_M        "[ENOEXEC] Exec format error (ltx/io)"
#define IO_UNIX_EBADF            (IO_STS + 0x002a)
#define IO_UNIX_EBADF_M          "[EBADF] Bad file number (ltx/io)"
#define IO_UNIX_ECHILD           (IO_STS + 0x002b)
#define IO_UNIX_ECHILD_M         "[ECHILD] No children (ltx/io)"
#define IO_UNIX_EAGAIN           (IO_STS + 0x002c)
#define IO_UNIX_EAGAIN_M         "[EAGAIN] No more processes (ltx/io)"
#define IO_UNIX_ENOMEM           (IO_STS + 0x002d)
#define IO_UNIX_ENOMEM_M         "[ENOMEM] Not enough core (ltx/io)"
#define IO_UNIX_EACCES           (IO_STS + 0x002e)
#define IO_UNIX_EACCES_M         "[EACCES] Permission denied *(ltx/io)"
#define IO_UNIX_EFAULT           (IO_STS + 0x002f)
#define IO_UNIX_EFAULT_M         "[EFAULT] Bad address (ltx/io)"
#define IO_UNIX_ENOTBLK          (IO_STS + 0x0030)
#define IO_UNIX_ENOTBLK_M        "[ENOTBLK] Block device required (ltx/io)"
#define IO_UNIX_EBUSY            (IO_STS + 0x0031)
#define IO_UNIX_EBUSY_M          "[EBUSY] Mount device busy (ltx/io)"
#define IO_UNIX_EEXIST           (IO_STS + 0x0032)
#define IO_UNIX_EEXIST_M         "[EEXIST] File exists (ltx/io)"
#define IO_UNIX_EXDEV            (IO_STS + 0x0033)
#define IO_UNIX_EXDEV_M          "[EXDEV] Cross-device link (ltx/io)"
#define IO_UNIX_ENODEV           (IO_STS + 0x0034)
#define IO_UNIX_ENODEV_M         "[ENODEV] No such device (ltx/io)"
#define IO_UNIX_ENOTDIR          (IO_STS + 0x0035)
#define IO_UNIX_ENOTDIR_M        "[ENOTDIR] Not a directory (ltx/io)"
#define IO_UNIX_EISDIR           (IO_STS + 0x0036)
#define IO_UNIX_EISDIR_M         "[EISDIR] Is a directory (ltx/io)"
#define IO_UNIX_EINVAL           (IO_STS + 0x0037)
#define IO_UNIX_EINVAL_M         "[EINVAL] Invalid argument (ltx/io)"
#define IO_UNIX_ENFILE           (IO_STS + 0x0038)
#define IO_UNIX_ENFILE_M         "[ENFILE] File table overflow (ltx/io)"
#define IO_UNIX_EMFILE           (IO_STS + 0x0039)
#define IO_UNIX_EMFILE_M         "[EMFILE] Too many open files (ltx/io)"
#define IO_UNIX_ENOTTY           (IO_STS + 0x003a)
#define IO_UNIX_ENOTTY_M         "[ENOTTY] Not a typewriter (ltx/io)"
#define IO_UNIX_ETXTBSY          (IO_STS + 0x003b)
#define IO_UNIX_ETXTBSY_M        "[ETXTBSY] Text file busy (ltx/io)"
#define IO_UNIX_EFBIG            (IO_STS + 0x003c)
#define IO_UNIX_EFBIG_M          "[EFBIG] File too large (ltx/io)"
#define IO_UNIX_ENOSPC           (IO_STS + 0x003d)
#define IO_UNIX_ENOSPC_M         "[ENOSPC] No space left on device (ltx/io)"
#define IO_UNIX_ESPIPE           (IO_STS + 0x003e)
#define IO_UNIX_ESPIPE_M         "[ESPIPE] Illegal seek (ltx/io)"
#define IO_UNIX_EROFS            (IO_STS + 0x003f)
#define IO_UNIX_EROFS_M          "[EROFS] Read-only file system (ltx/io)"
#define IO_UNIX_EMLINK           (IO_STS + 0x0040)
#define IO_UNIX_EMLINK_M         "[EMLINK] Too many links (ltx/io)"
#define IO_UNIX_EPIPE            (IO_STS + 0x0041)
#define IO_UNIX_EPIPE_M          "[EPIPE] Broken pipe (ltx/io)"
#define IO_UNIX_UNSPECIFIED      (IO_STS + 0x0042)
#define IO_UNIX_UNSPECIFIED_M    "[???] Unspecified I/O Error (ltx/io)"

#define IO_CHMOD_INVALID_PERMISSIONS    (IO_STS + 0x0043)
#define IO_CHMOD_INVALID_PERMISSIONS_M  "invalid permissions (ltx/io)"
#define IO_UNIX_ENAMETOOLONG      (IO_STS + 0x0044)
#define IO_UNIX_ENAMETOOLONG_M    "component of a pathname exceeded 255 characters, or entire path name exceeded 1023 characters (ltx/io)"
#define IO_UNIX_ELOOP             (IO_STS + 0x0045)
#define IO_UNIX_ELOOP_M           "too many symbolic links were encountered in translating the pathname (ltx/io)"
#define IO_UNIX_EOVERFLOW         (IO_STS + 0x0046)
#define IO_UNIX_EOVERFLOW_M       "Value too large for defined data type. (ltx/io)"
