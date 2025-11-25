/*
 *      This source file is the property of LTX Corporation.
 *          Copyright 1998, LTX Corporation, Westwood, MA.
 */
/*
 *  TESTER ARCHIVE - status codes and messages for Tester Archive
 *
 *  REVISION HISTORY    ( Most recent first )   :
 *
 *  1998-08-04  ll      created
 *
 */
#ifndef TA_STS_H
#define TA_STS_H


#define ARCHIVE_FILE_NOT_FOUND          (ARCHIVE_STS + 0x0001)
#define ARCHIVE_FILE_NOT_FOUND_M        "File not found (ltx/archive)"
#define ARCHIVE_CANT_CREATE_SPOOL       (ARCHIVE_STS + 0x0002)
#define ARCHIVE_CANT_CREATE_SPOOL_M     "Cannot create Tester Archive spool directory (ltx/archive)"
#define ARCHIVE_CANT_ACCESS_SPOOL       (ARCHIVE_STS + 0x0003)
#define ARCHIVE_CANT_ACCESS_SPOOL_M     "Cannot access Tester Archive spool directory (ltx/archive)"
#define ARCHIVE_CANT_COPY               (ARCHIVE_STS + 0x0004)
#define ARCHIVE_CANT_COPY_M             "Cannot copy dlog file to the TA spool directory (ltx/archive)"
#define ARCHIVE_DISABLED                (ARCHIVE_STS + 0x0005)
#define ARCHIVE_DISABLED_M              "Tester Archive disabled (ltx/archive)"
#define ARCHIVE_PFX_DOESNT_MATCH        (ARCHIVE_STS + 0x0006)
#define ARCHIVE_PFX_DOESNT_MATCH_M      "The file is not allowed to be archived (ltx/archive)"
#define ARCHIVE_CANT_ADD_LOG_LINE       (ARCHIVE_STS + 0x0007)
#define ARCHIVE_CANT_ADD_LOG_LINE_M     "Cannot write line to the tester log file (ltx/archive)"

#endif /* ifndef TA_STS_H */
