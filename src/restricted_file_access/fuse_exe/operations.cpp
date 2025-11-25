#include <dirent.h>
#ifndef _FILE_OFFSET_BITS
#define _FILE_OFFSET_BITS 64
#endif

#define FUSE_USE_VERSION 35
#include "fuse3/fuse.h"

#include "operations.h"
#include "debug.h"
#include "context.h"

#include <memory>

#include <cstring>
#include <sys/xattr.h>

namespace stgcore::RestrictedFileAccessFuse::details {
    namespace ops {

        inline Context& getContext()
        {
            auto* fuse_ctx = fuse_get_context();
            if (!fuse_ctx->private_data)
            {
                fuse_exit(fuse_ctx->fuse);
                fuse_unmount(fuse_ctx->fuse);
                exit(1);
            }
            return *reinterpret_cast<Context*>(fuse_ctx->private_data);
        }

        inline pid_t getPid()
        {
            fuse_context* context = fuse_get_context();
            return context->pid;
        }

        inline bool isRoot(const std::string& path)
        {
            return path[0] == '/' && path[1] == '\0';
        }

        /** Get file attributes.
         *
         * Similar to stat().  The 'st_dev' and 'st_blksize' fields are
         * ignored. The 'st_ino' field is ignored except if the 'use_ino'
         * mount option is given. In that case it is passed to userspace,
         * but libfuse and the kernel will still assign a different
         * inode for internal use (called the "nodeid").
         *
         * `fi` will always be NULL if the file is not currently open, but
         * may also be NULL if the file is open.
         */
        int fs_getattr(const char* path, struct stat* stbuf, struct fuse_file_info* /*fi*/)
        {
            auto& ctx = getContext();
            debug(path ?: "null path");
            if (ctx.shouldExit)
                return -ENOENT;

            try
            {
                auto fullPathOpt = ctx.getFilePath(path);
                if (!fullPathOpt)
                    return -ENOENT;
                std::string fullPath = *fullPathOpt;

                memset(stbuf, 0, sizeof(struct stat));
                if (isRoot(fullPath))
                {
                    stbuf->st_mode  = S_IFDIR | 0555;
                    stbuf->st_nlink = 2;
                }
                else if (ctx.ready && fullPath == ".ready")
                {
                    stbuf->st_mode  = S_IFREG | 0555;
                    stbuf->st_nlink = 1;
                    stbuf->st_size  = 0;
                }
                else
                {
                    if (!ctx.isPidAllowed(getPid()))
                        return -ENOENT;

                    int res = lstat(fullPath.c_str(), stbuf);

                    if (res == -1)
                    {
                        debug(strerror(errno));
                        return -errno;
                    }

                    // Update size: we want to report size of encrypted files without the header
                    if (ctx.actualFileSize)
                    {
                        auto adjustedSize = ctx.actualFileSize(fullPath);
                        stbuf->st_size    = adjustedSize;
                    }
                }
            }
            catch (std::exception& e)
            {
                error(e.what());
                return -ENOENT;
            }
            return 0;
        }


        /** Read the target of a symbolic link
         *
         * The buffer should be filled with a null terminated string.  The
         * buffer size argument includes the space for the terminating
         * null character.  If the linkname is too long to fit in the
         * buffer, it should be truncated.  The return value should be 0
         * for success.
         */
        int fs_readlink(const char* path, char* link, size_t size)
        {
            auto& ctx = getContext();
            debug(path ?: "null path");
            if (ctx.shouldExit)
                return -ENOENT;

            if (!ctx.isPidAllowed(getPid()))
                return -ENOENT;

            auto fullPathOpt = ctx.mapAndValidatePath(path);
            if (!fullPathOpt)
                return -ENOENT;
            std::string fullPath = *fullPathOpt;

            int res = readlink(fullPath.c_str(), link, size - 1);
            if (res == -1)
                return -errno;

            link[res] = '\0';
            return 0;
        }


        /** Create a file node
         *
         * This is called for creation of all non-directory, non-symlink
         * nodes.  If the filesystem defines a create() method, then for
         * regular files that will be called instead.
         */
        int fs_mknod(const char* path, mode_t mode, dev_t dev)
        {
            auto& ctx = getContext();
            debug(path ?: "null path");
            if (ctx.shouldExit)
                return -ENOENT;

            if (!ctx.isPidAllowed(getPid()))
                return -ENOENT;

            auto fullPathOpt = ctx.getFilePath(path);
            if (!fullPathOpt)
                return -ENOENT;
            std::string fullPath = *fullPathOpt;

            debug(fullPath);

            int res;

            const char* mapPath = fullPath.c_str();
            if (S_ISREG(mode))
            {
                res = openat(AT_FDCWD, mapPath, O_CREAT | O_EXCL | O_WRONLY, mode);
                if (res >= 0)
                    res = close(res);
            }
            else if (S_ISDIR(mode))
            {
                res = mkdirat(AT_FDCWD, mapPath, mode);
            }
            else if (S_ISFIFO(mode))
            {
                res = mkfifoat(AT_FDCWD, mapPath, mode);
            }
            else
            {
                res = mknodat(AT_FDCWD, mapPath, mode, dev);
            }
            return res;
        }


        /** Create a directory
         *
         * Note that the mode argument may not have the type specification
         * bits set, i.e. S_ISDIR(mode) can be false.  To obtain the
         * correct directory type bits use  mode|S_IFDIR
         * */
        int fs_mkdir(const char* path, mode_t mode)
        {
            auto& ctx = getContext();
            debug(path ?: "null path");
            if (ctx.shouldExit)
                return -ENOENT;

            if (!ctx.isPidAllowed(getPid()))
                return -ENOENT;

            auto fullPathOpt = ctx.getFilePath(path);
            if (!fullPathOpt)
                return -ENOENT;
            std::string fullPath = *fullPathOpt;

            debug(fullPath);
            int res = mkdir(fullPath.c_str(), mode);
            if (res == -1)
                return -errno;

            return 0;
        }


        /** Remove a file */
        int fs_unlink(const char* path)
        {
            auto& ctx = getContext();
            debug(path ?: "null path");
            if (ctx.shouldExit)
                return -ENOENT;

            if (!ctx.isPidAllowed(getPid()))
                return -ENOENT;

            auto fullPathOpt = ctx.mapAndValidatePath(path);
            if (!fullPathOpt)
                return -ENOENT;
            std::string fullPath = *fullPathOpt;

            debug(fullPath);
            int res = unlink(fullPath.c_str());
            if (res == -1)
                return -errno;

            return 0;
        }


        /** Remove a directory */
        int fs_rmdir(const char* path)
        {
            auto& ctx = getContext();
            debug(path ?: "null path");
            if (ctx.shouldExit)
                return -ENOENT;

            if (!ctx.isPidAllowed(getPid()))
                return -ENOENT;

            auto fullPathOpt = ctx.mapAndValidatePath(path);
            if (!fullPathOpt)
                return -ENOENT;
            std::string fullPath = *fullPathOpt;

            debug(fullPath);
            int res = rmdir(fullPath.c_str());
            if (res == -1)
                return -errno;

            return 0;
        }


        /** Create a symbolic link */
        int fs_symlink(const char* path, const char* link)
        {
            auto& ctx = getContext();
            debug(path ?: "null path");
            if (ctx.shouldExit)
                return -ENOENT;

            if (!ctx.isPidAllowed(getPid()))
                return -ENOENT;

            auto fullPathOpt = ctx.mapAndValidatePath(path);
            auto fullLinkOpt = ctx.getFilePath(link);
            if (!fullPathOpt || !fullLinkOpt)
                return -ENOENT;
            std::string fullPath = *fullPathOpt;
            std::string fullLink = *fullLinkOpt;

            debug(fullPath);
            debug(fullLink);
            int res = symlink(fullPath.c_str(), fullLink.c_str());
            if (res == -1)
                return -errno;

            return 0;
        }


        /** Rename a file
         *
         * *flags* may be `RENAME_EXCHANGE` or `RENAME_NOREPLACE`. If
         * RENAME_NOREPLACE is specified, the filesystem must not
         * overwrite *newname* if it exists and return an error
         * instead. If `RENAME_EXCHANGE` is specified, the filesystem
         * must atomically exchange the two files, i.e. both must
         * exist and neither may be deleted.
         */
        int fs_rename(const char* path, const char* newpath, unsigned int flags)
        {
            auto& ctx = getContext();
            debug(path ?: "null path");
            if (flags) // flags is used with renameat2
                return -EINVAL;

            if (ctx.shouldExit)
                return -ENOENT;

            if (!ctx.isPidAllowed(getPid()))
                return -ENOENT;

            auto fullPathOpt    = ctx.mapAndValidatePath(path);
            auto fullNewPathOpt = ctx.getFilePath(newpath);
            if (!fullPathOpt || !fullNewPathOpt)
                return -ENOENT;
            std::string fullPath    = *fullPathOpt;
            std::string fullNewPath = *fullNewPathOpt;

            debug(fullPath);
            debug(fullNewPath);
            int res = rename(fullPath.c_str(), fullNewPath.c_str());
            if (res == -1)
                return -errno;

            return 0;
        }


        /** Create a hard link to a file */
        int fs_link(const char* path, const char* newpath)
        {
            auto& ctx = getContext();
            debug(path ?: "null path");
            if (ctx.shouldExit)
                return -ENOENT;

            if (!ctx.isPidAllowed(getPid()))
                return -ENOENT;

            auto fullPathOpt    = ctx.mapAndValidatePath(path);
            auto fullNewPathOpt = ctx.getFilePath(newpath);
            if (!fullPathOpt || !fullNewPathOpt)
                return -ENOENT;
            std::string fullPath    = *fullPathOpt;
            std::string fullNewPath = *fullNewPathOpt;

            debug(fullPath);
            debug(fullNewPath);
            int res = link(fullPath.c_str(), fullNewPath.c_str());
            if (res == -1)
                return -errno;

            return 0;
        }


        /** Change the permission bits of a file
         *
         * `fi` will always be NULL if the file is not currenlty open, but
         * may also be NULL if the file is open.
         */
        int fs_chmod(const char* path, mode_t mode, struct fuse_file_info* /*fi*/)
        {
            auto& ctx = getContext();
            debug(path ?: "null path");
            if (ctx.shouldExit)
                return -ENOENT;

            if (!ctx.isPidAllowed(getPid()))
                return -ENOENT;

            auto fullPathOpt = ctx.mapAndValidatePath(path);
            if (!fullPathOpt)
                return -ENOENT;
            std::string fullPath = *fullPathOpt;

            debug(fullPath);
            int res = chmod(fullPath.c_str(), mode);
            if (res == -1)
                return -errno;

            return 0;
        }


        /** Change the owner and group of a file
         *
         * `fi` will always be NULL if the file is not currenlty open, but
         * may also be NULL if the file is open.
         *
         * Unless FUSE_CAP_HANDLE_KILLPRIV is disabled, this method is
         * expected to reset the setuid and setgid bits.
         */
        int fs_chown(const char* path, uid_t uid, gid_t gid, struct fuse_file_info* /*fi*/)
        {
            auto& ctx = getContext();
            debug(path ?: "null path");
            if (ctx.shouldExit)
                return -ENOENT;

            if (!ctx.isPidAllowed(getPid()))
                return -ENOENT;

            auto fullPathOpt = ctx.mapAndValidatePath(path);
            if (!fullPathOpt)
                return -ENOENT;
            std::string fullPath = *fullPathOpt;

            debug(fullPath);
            int res = lchown(fullPath.c_str(), uid, gid);
            if (res == -1)
                return -errno;

            return 0;
        }


        /** Change the size of a file
         *
         * `fi` will always be NULL if the file is not currenlty open, but
         * may also be NULL if the file is open.
         *
         * Unless FUSE_CAP_HANDLE_KILLPRIV is disabled, this method is
         * expected to reset the setuid and setgid bits.
         */
        int fs_truncate(const char* path, off_t newsize, struct fuse_file_info* /*fi*/)
        {
            auto& ctx = getContext();
            debug(path ?: "null path");
            if (ctx.shouldExit)
                return -ENOENT;

            if (!ctx.isPidAllowed(getPid()))
                return -ENOENT;

            auto fullPathOpt = ctx.mapAndValidatePath(path);
            if (!fullPathOpt)
                return -ENOENT;
            std::string fullPath = *fullPathOpt;

            debug(fullPath);
            int res = truncate(fullPath.c_str(), newsize);
            if (res == -1)
                return -errno;

            return 0;
        }


        /** Open a file
         *
         * Open flags are available in fi->flags. The following rules
         * apply.
         *
         *  - Creation (O_CREAT, O_EXCL, O_NOCTTY) flags will be
         *    filtered out / handled by the kernel.
         *
         *  - Access modes (O_RDONLY, O_WRONLY, O_RDWR, O_EXEC, O_SEARCH)
         *    should be used by the filesystem to check if the operation is
         *    permitted.  If the ``-o default_permissions`` mount option is
         *    given, this check is already done by the kernel before calling
         *    open() and may thus be omitted by the filesystem.
         *
         *  - When writeback caching is enabled, the kernel may send
         *    read requests even for files opened with O_WRONLY. The
         *    filesystem should be prepared to handle this.
         *
         *  - When writeback caching is disabled, the filesystem is
         *    expected to properly handle the O_APPEND flag and ensure
         *    that each write is appending to the end of the file.
         *
         *  - When writeback caching is enabled, the kernel will
         *    handle O_APPEND. However, unless all changes to the file
         *    come through the kernel this will not work reliably. The
         *    filesystem should thus either ignore the O_APPEND flag
         *    (and let the kernel handle it), or return an error
         *    (indicating that reliably O_APPEND is not available).
         *
         * Filesystem may store an arbitrary file handle (pointer,
         * index, etc) in fi->fh, and use this in other all other file
         * operations (read, write, flush, release, fsync).
         *
         * Filesystem may also implement stateless file I/O and not store
         * anything in fi->fh.
         *
         * There are also some flags (direct_io, keep_cache) which the
         * filesystem may set in fi, to change the way the file is opened.
         * See fuse_file_info structure in <fuse_common.h> for more details.
         *
         * If this request is answered with an error code of ENOSYS
         * and FUSE_CAP_NO_OPEN_SUPPORT is set in
         * `fuse_conn_info.capable`, this is treated as success and
         * future calls to open will also succeed without being send
         * to the filesystem process.
         *
         */
        int fs_open(const char* path, struct fuse_file_info* fi)
        {
            auto& ctx = getContext();
            debug(path ?: "null path");
            debug("flags=" + std::to_string(fi->flags));
            if (ctx.shouldExit)
                return -ENOENT;
            try
            {
                if (!ctx.isPidAllowed(getPid()))
                    return -ENOENT;

                auto fullPathOpt = ctx.mapAndValidatePath(path);
                if (!fullPathOpt)
                    return -ENOENT;
                std::string fullPath = *fullPathOpt;

                std::ios_base::openmode mode;
                if ((fi->flags & 3) == O_RDONLY)
                {
                    mode = std::ios::in;
                }
                else if ((fi->flags & 3) == O_WRONLY)
                {
                    mode = std::ios::out;
                }
                else if ((fi->flags & 3) == O_RDWR)
                {
                    mode = std::ios::out | std::ios::in;
                }
                else
                {
                    return -ENOENT;
                }
                fi->fh = ctx.addOpenFile(ctx.createIOStream(fullPath, mode));
                debug(fullPath);
                debug("handle=" + std::to_string(fi->fh));
            }
            catch (std::exception& e)
            {
                error(e.what());
                return -ENOENT;
            }
            return 0;
        }


        /** Read data from an open file
         *
         * Read should return exactly the number of bytes requested except
         * on EOF or error, otherwise the rest of the data will be
         * substituted with zeroes.  An exception to this is when the
         * 'direct_io' mount option is specified, in which case the return
         * value of the read system call will reflect the return value of
         * this operation.
         */
        int fs_read(const char* path, char* buf, size_t size, off_t offset, struct fuse_file_info* fi)
        {
            auto& ctx = getContext();
            debug(path ?: "null path");
            if (ctx.shouldExit)
                return -ENOENT;
            try
            {
                pid_t pid = getPid();
                if (!ctx.isPidAllowed(pid))
                    return -ENOENT;

                if (fi)
                {
                    auto& strm = ctx.getOpenFile(fi->fh);
                    strm->seekg(offset);
                    strm->read(buf, size);
                    int count = strm->gcount();
                    strm->clear(); // reset fail and eof bits in case we read past end of file
                    debug("offset=" + std::to_string(offset) + " bytes_read=" + std::to_string(count) + " handle=" + std::to_string(fi->fh));
                    return count;
                }
            }
            catch (std::exception& e)
            {
                error(e.what());
            }
            return -ENOENT;
        }


        /** Write data to an open file
         *
         * Write should return exactly the number of bytes requested
         * except on error.  An exception to this is when the 'direct_io'
         * mount option is specified (see read operation).
         *
         * Unless FUSE_CAP_HANDLE_KILLPRIV is disabled, this method is
         * expected to reset the setuid and setgid bits.
         */
        int fs_write(const char* path, const char* buf, size_t size, off_t offset, struct fuse_file_info* fi)
        {
            auto& ctx = getContext();
            debug(path ?: "null path");
            if (ctx.shouldExit)
                return -ENOENT;
            try
            {
                pid_t pid = getPid();
                if (!ctx.isPidAllowed(pid))
                    return -ENOENT;

                if (fi)
                {
                    auto& strm = ctx.getOpenFile(fi->fh);
                    strm->seekp(offset);
                    strm->write(buf, size);
                    int written = strm->tellp() - offset;
                    strm->clear(); // reset fail and eof bits
                    return written;
                }
            }
            catch (std::exception& e)
            {
                error(e.what());
            }
            return -ENOENT;
        }


        /** Get file system statistics
         *
         * The 'f_favail', 'f_fsid' and 'f_flag' fields are ignored
         */
        int fs_statfs(const char* path, struct statvfs* statv)
        {
            auto& ctx = getContext();
            debug(path ?: "null path");
            if (ctx.shouldExit)
                return -ENOENT;
            if (!ctx.isPidAllowed(getPid()))
                return -ENOENT;

            auto fullPathOpt = ctx.mapAndValidatePath(path);
            if (!fullPathOpt)
                return -ENOENT;
            std::string fullPath = *fullPathOpt;

            debug(fullPath);
            int res = statvfs(fullPath.c_str(), statv);
            if (res == -1)
                return -errno;

            return 0;
        }


        /** Possibly flush cached data
         *
         * BIG NOTE: This is not equivalent to fsync().  It's not a
         * request to sync dirty data.
         *
         * Flush is called on each close() of a file descriptor, as opposed to
         * release which is called on the close of the last file descriptor for
         * a file.  Under Linux, errors returned by flush() will be passed to
         * userspace as errors from close(), so flush() is a good place to write
         * back any cached dirty data. However, many applications ignore errors
         * on close(), and on non-Linux systems, close() may succeed even if flush()
         * returns an error. For these reasons, filesystems should not assume
         * that errors returned by flush will ever be noticed or even
         * delivered.
         *
         * NOTE: The flush() method may be called more than once for each
         * open().  This happens if more than one file descriptor refers to an
         * open file handle, e.g. due to dup(), dup2() or fork() calls.  It is
         * not possible to determine if a flush is final, so each flush should
         * be treated equally.  Multiple write-flush sequences are relatively
         * rare, so this shouldn't be a problem.
         *
         * Filesystems shouldn't assume that flush will be called at any
         * particular point.  It may be called more times than expected, or not
         * at all.
         *
         * [close]: http://pubs.opengroup.org/onlinepubs/9699919799/functions/close.html
         */
        int fs_flush(const char* path, struct fuse_file_info* fi)
        {
            auto& ctx = getContext();
            debug(path ?: "null path");
            try
            {
                auto& file = ctx.getOpenFile(fi->fh);
                if (file)
                    file->flush();
                return 0;
            }
            catch (std::exception& e)
            {
                error(e.what());
            }
            return -ENOENT;
        }


        /** Release an open file
         *
         * Release is called when there are no more references to an open
         * file: all file descriptors are closed and all memory mappings
         * are unmapped.
         *
         * For every open() call there will be exactly one release() call
         * with the same flags and file handle.  It is possible to
         * have a file opened more than once, in which case only the last
         * release will mean, that no more reads/writes will happen on the
         * file.  The return value of release is ignored.
         */
        int fs_release(const char* path, struct fuse_file_info* fi)
        {
            auto& ctx = getContext();
            debug(path ?: "null path");
            debug("handle=" + std::to_string(fi->fh));
            if (ctx.shouldExit)
                return -ENOENT;
            try
            {
                if (fi)
                {
                    ctx.removeOpenFile(fi->fh);
                }
            }
            catch (std::exception& e)
            {
                debug(e.what());
            }
            return 0;
        }


        /** Synchronize file contents
         *
         * If the datasync parameter is non-zero, then only the user data
         * should be flushed, not the meta data.
         */
        int fs_fsync(const char* path, int /*datasync*/, struct fuse_file_info* fi) // TODO
        {
            auto& ctx = getContext();
            debug(path ?: "null path");
            try
            {
                auto& file = ctx.getOpenFile(fi->fh);
                if (file)
                    file->sync();
                return 0;
            }
            catch (std::exception& e)
            {
                error(e.what());
            }
            return -ENOENT;
        }


        /** Set extended attributes */
        int fs_setxattr(const char* path, const char* name, const char* value, size_t size, int flags)
        {
            auto& ctx = getContext();
            debug(path ?: "null path");
            if (ctx.shouldExit)
                return -ENOENT;

            if (!ctx.isPidAllowed(getPid()))
                return -ENOENT;

            auto fullPathOpt = ctx.mapAndValidatePath(path);
            if (!fullPathOpt)
                return -ENOENT;
            std::string fullPath = *fullPathOpt;

            int res = lsetxattr(fullPath.c_str(), name, value, size, flags);
            if (res == -1)
                return -errno;

            return 0;
        }


        /** Get extended attributes */
        int fs_getxattr(const char* path, const char* name, char* value, size_t size)
        {
            auto& ctx = getContext();
            debug(path ?: "null path");
            if (ctx.shouldExit)
                return -ENOENT;

            if (!ctx.isPidAllowed(getPid()))
                return -ENOENT;

            auto fullPathOpt = ctx.mapAndValidatePath(path);
            if (!fullPathOpt)
                return -ENOENT;
            std::string fullPath = *fullPathOpt;

            int res = lgetxattr(fullPath.c_str(), name, value, size);
            if (res == -1)
                return -errno;

            return 0;
        }


        /** List extended attributes */
        int fs_listxattr(const char* path, char* list, size_t size)
        {
            auto& ctx = getContext();
            debug(path ?: "null path");
            if (ctx.shouldExit)
                return -ENOENT;

            if (!ctx.isPidAllowed(getPid()))
                return -ENOENT;

            auto fullPathOpt = ctx.mapAndValidatePath(path);
            if (!fullPathOpt)
                return -ENOENT;
            std::string fullPath = *fullPathOpt;

            int res = llistxattr(fullPath.c_str(), list, size);
            if (res == -1)
                return -errno;

            return 0;
        }


        /** Remove extended attributes */
        int fs_removexattr(const char* path, const char* name)
        {
            auto& ctx = getContext();
            debug(path ?: "null path");
            if (ctx.shouldExit)
                return -ENOENT;

            if (!ctx.isPidAllowed(getPid()))
                return -ENOENT;

            auto fullPathOpt = ctx.mapAndValidatePath(path);
            if (!fullPathOpt)
                return -ENOENT;
            std::string fullPath = *fullPathOpt;

            int res = lremovexattr(fullPath.c_str(), name);
            if (res == -1)
                return -errno;

            return 0;
        }


        /** Open directory
         *
         * Unless the 'default_permissions' mount option is given,
         * this method should check if opendir is permitted for this
         * directory. Optionally opendir may also return an arbitrary
         * filehandle in the fuse_file_info structure, which will be
         * passed to readdir, releasedir and fsyncdir.
         */
        int fs_opendir(const char* path, struct fuse_file_info* fi)
        {
            auto& ctx = getContext();
            debug(path ?: "null path");
            if (ctx.shouldExit)
                return -ENOENT;

            auto fullPathOpt = ctx.mapAndValidatePath(path);
            if (!fullPathOpt)
                return -ENOENT;
            std::string fullPath = *fullPathOpt;

            int retstat = 0;

            DIR* dp = opendir(fullPath.c_str());
            fi->fh  = (intptr_t)dp;

            if (dp == NULL)
                retstat = -errno;

            return retstat;
        }


        /** Read directory
         *
         * The filesystem may choose between two modes of operation:
         *
         * 1) The readdir implementation ignores the offset parameter, and
         * passes zero to the filler function's offset.  The filler
         * function will not return '1' (unless an error happens), so the
         * whole directory is read in a single readdir operation.
         *
         * 2) The readdir implementation keeps track of the offsets of the
         * directory entries.  It uses the offset parameter and always
         * passes non-zero offset to the filler function.  When the buffer
         * is full (or an error happens) the filler function will return
         * '1'.
         */
        int fs_readdir(const char* path, void* buf, fuse_fill_dir_t filler, off_t /*offset*/,
                       struct fuse_file_info* fi, enum fuse_readdir_flags)
        {
            auto& ctx = getContext();
            debug(path ?: "null path");
            if (ctx.shouldExit)
                return -ENOENT;
            int            retstat = 0;
            DIR*           dp;
            struct dirent* de;

            // once again, no need for fullpath -- but note that I need to cast fi->fh
            dp = (DIR*)(uintptr_t)fi->fh;

            // Every directory contains at least two entries: . and ..  If my
            // first call to the system readdir() returns NULL I've got an
            // error; near as I can tell, that's the only condition under
            // which I can get an error from readdir()
            de = readdir(dp);
            if (de == 0)
            {
                retstat = -errno;
                return retstat;
            }

            // This will copy the entire directory into the buffer.  The loop exits
            // when either the system readdir() returns NULL, or filler()
            // returns something non-zero.  The first case just means I've
            // read the whole directory; the second means the buffer is full.
            do
            {
                if (filler(buf, de->d_name, NULL, 0, FUSE_FILL_DIR_PLUS) != 0)
                {
                    return -ENOMEM;
                }
            } while ((de = readdir(dp)) != NULL);

            return retstat;
        }


        /** Release directory
         */
        int fs_releasedir(const char* /*path*/, struct fuse_file_info* fi)
        {
            closedir((DIR*)(uintptr_t)fi->fh);
            return 0;
        }


        /** Synchronize directory contents
         *
         * If the datasync parameter is non-zero, then only the user data
         * should be flushed, not the meta data
         */
        int fs_fsyncdir(const char* /*path*/, int datasync, struct fuse_file_info* fi)
        {
            int fd  = dirfd((DIR*)(uintptr_t)fi->fh);
            int res = 0;
            if (datasync)
                res = fdatasync(fd);
            else
                res = fsync(fd);

            if (res == -1)
                return -errno;

            return -ENOENT;
        }


        /**
         * Initialize filesystem
         *
         * The return value will passed in the `private_data` field of
         * `struct fuse_context` to all file operations, and as a
         * parameter to the destroy() method. It overrides the initial
         * value provided to fuse_main() / fuse_new().
         */
        void* fs_init(struct fuse_conn_info* /*conn*/, struct fuse_config* cfg)
        {
            debug("fuse init called");
            cfg->use_ino       = 1; // allow readdir, getattr etc to use the system inode values for st_ino
            cfg->direct_io     = 1;
            auto* fuse_ctx     = fuse_get_context();
            auto* fuse_session = fuse_get_session(fuse_ctx->fuse);
            if (fuse_set_signal_handlers(fuse_session) != 0)
                error("failed to set up session signal handler");
            return fuse_ctx->private_data;
        }


        /**
         * Clean up filesystem
         *
         * Called on filesystem exit.
         */
        void fs_destroy(void* /*private_data*/)
        {
            debug("fuse destroy called");
        }


        /**
         * Check file access permissions
         *
         * This will be called for the access() system call.  If the
         * 'default_permissions' mount option is given, this method is not
         * called.
         *
         * This method is not called under Linux kernel versions 2.4.x
         */
        int fs_access(const char* path, int mask)
        {
            auto& ctx = getContext();
            debug(path ?: "null path");
            if (ctx.shouldExit)
                return -ENOENT;

            if (!ctx.isPidAllowed(getPid()))
                return -ENOENT;

            auto fullPathOpt = ctx.mapAndValidatePath(path);
            if (!fullPathOpt)
                return -ENOENT;
            std::string fullPath = *fullPathOpt;

            debug(fullPath);
            int res = access(fullPath.c_str(), mask);
            if (res == -1)
                return -errno;

            return 0;
        }


        /**
         * Create and open a file
         *
         * If the file does not exist, first create it with the specified
         * mode, and then open it.
         *
         * If this method is not implemented or under Linux kernel
         * versions earlier than 2.6.15, the mknod() and open() methods
         * will be called instead.
         */
        // int fs_create(const char* path, mode_t mode, struct fuse_file_info* fi) // TODO
        // {
        //     auto& ctx = getContext();
        //     return -ENOENT;
        // }


        /**
         * Perform POSIX file locking operation
         *
         * The cmd argument will be either F_GETLK, F_SETLK or F_SETLKW.
         *
         * For the meaning of fields in 'struct flock' see the man page
         * for fcntl(2).  The l_whence field will always be set to
         * SEEK_SET.
         *
         * For checking lock ownership, the 'fuse_file_info->owner'
         * argument must be used.
         *
         * For F_GETLK operation, the library will first check currently
         * held locks, and if a conflicting lock is found it will return
         * information without calling this method.  This ensures, that
         * for local locks the l_pid field is correctly filled in.  The
         * results may not be accurate in case of race conditions and in
         * the presence of hard links, but it's unlikely that an
         * application would rely on accurate GETLK results in these
         * cases.  If a conflicting lock is not found, this method will be
         * called, and the filesystem may fill out l_pid by a meaningful
         * value, or it may leave this field zero.
         *
         * For F_SETLK and F_SETLKW the l_pid field will be set to the pid
         * of the process performing the locking operation.
         *
         * Note: if this method is not implemented, the kernel will still
         * allow file locking to work locally.  Hence it is only
         * interesting for network filesystems and similar.
         */
        // int fs_lock(const char* path, struct fuse_file_info*, int cmd, struct flock* lock) // TODO
        // {
        //     auto& ctx = getContext();
        //     return -ENOENT;
        // }


        /**
         * Change the access and modification times of a file with
         * nanosecond resolution
         *
         * This supersedes the old utime() interface.  New applications
         * should use this.
         *
         * `fi` will always be NULL if the file is not currenlty open, but
         * may also be NULL if the file is open.
         *
         * See the utimensat(2) man page for details.
         */
        int fs_utimens(const char* path, const struct timespec tv[2], struct fuse_file_info* /*fi*/)
        {
            auto& ctx = getContext();
            debug(path ?: "null path");
            if (ctx.shouldExit)
                return -ENOENT;

            if (!ctx.isPidAllowed(getPid()))
                return -ENOENT;

            auto fullPathOpt = ctx.mapAndValidatePath(path);
            if (!fullPathOpt)
                return -ENOENT;
            std::string fullPath = *fullPathOpt;

            int res = utimensat(0, fullPath.c_str(), tv, AT_SYMLINK_NOFOLLOW);
            if (res == -1)
                return -errno;

            return 0;
        }


        /**
         * Map block index within file to block index within device
         *
         * Note: This makes sense only for block device backed filesystems
         * mounted with the 'blkdev' option
         */
        // int fs_bmap(const char* path, size_t blocksize, uint64_t* idx) // TODO - should be null
        // {
        //     auto& ctx = getContext();
        //     return -ENOENT;
        // }


        /**
         * Ioctl
         *
         * flags will have FUSE_IOCTL_COMPAT set for 32bit ioctls in
         * 64bit environment.  The size and direction of data is
         * determined by _IOC_*() decoding of cmd.  For _IOC_NONE,
         * data will be NULL, for _IOC_WRITE data is out area, for
         * _IOC_READ in area and if both are set in/out area.  In all
         * non-NULL cases, the area is of _IOC_SIZE(cmd) bytes.
         *
         * If flags has FUSE_IOCTL_DIR then the fuse_file_info refers to a
         * directory file handle.
         *
         * Note : the unsigned long request submitted by the application
         * is truncated to 32 bits.
         */
        // int fs_ioctl(const char* path, unsigned int cmd, void* arg,
        //           struct fuse_file_info*, unsigned int flags, void* data) // TODO
        // {
        //     auto& ctx = getContext();
        //     return -ENOENT;
        // }

        /**
         * Poll for IO readiness events
         *
         * Note: If ph is non-NULL, the client should notify
         * when IO readiness events occur by calling
         * fuse_notify_poll() with the specified ph.
         *
         * Regardless of the number of times poll with a non-NULL ph
         * is received, single notification is enough to clear all.
         * Notifying more times incurs overhead but doesn't harm
         * correctness.
         *
         * The callee is responsible for destroying ph with
         * fuse_pollhandle_destroy() when no longer in use.
         */
        // int fs_poll(const char*  path, struct fuse_file_info* fi,
        //          struct fuse_pollhandle* ph, unsigned* reventsp) // TODO
        // {
        //     auto& ctx = getContext();
        //     return -ENOENT;
        // }


        /** Write contents of buffer to an open file
         *
         * Similar to the write() method, but data is supplied in a
         * generic buffer.  Use fuse_buf_copy() to transfer data to
         * the destination.
         *
         * Unless FUSE_CAP_HANDLE_KILLPRIV is disabled, this method is
         * expected to reset the setuid and setgid bits.
         */
        // int fs_write_buf(const char* path, struct fuse_bufvec* buf, off_t off,
        //               struct fuse_file_info* fi) // TODO
        // {
        //     auto& ctx = getContext();
        //     return -ENOENT;
        // }


        /** Store data from an open file in a buffer
         *
         * Similar to the read() method, but data is stored and
         * returned in a generic buffer.
         *
         * No actual copying of data has to take place, the source
         * file descriptor may simply be stored in the buffer for
         * later data transfer.
         *
         * The buffer must be allocated dynamically and stored at the
         * location pointed to by bufp.  If the buffer contains memory
         * regions, they too must be allocated using malloc().  The
         * allocated memory will be freed by the caller.
         */
        // int fs_read_buf(const char* path, struct fuse_bufvec** bufp,
        //              size_t size, off_t off, struct fuse_file_info* fi) // TODO
        // {
        //     auto& ctx = getContext();
        //     return -ENOENT;
        // }

        /**
         * Perform BSD file locking operation
         *
         * The op argument will be either LOCK_SH, LOCK_EX or LOCK_UN
         *
         * Nonblocking requests will be indicated by ORing LOCK_NB to
         * the above operations
         *
         * For more information see the flock(2) manual page.
         *
         * Additionally fi->owner will be set to a value unique to
         * this open file.  This same value will be supplied to
         * ->release() when the file is released.
         *
         * Note: if this method is not implemented, the kernel will still
         * allow file locking to work locally.  Hence it is only
         * interesting for network filesystems and similar.
         */
        // int fs_flock(const char* path, struct fuse_file_info* fi, int op) // TODO
        // {
        //     auto& ctx = getContext();
        //     return -ENOENT;
        // }


        /**
         * Allocates space for an open file
         *
         * This function ensures that required space is allocated for specified
         * file.  If this function returns success then any subsequent write
         * request to specified range is guaranteed not to fail because of lack
         * of space on the file system media.
         */
        // int fs_fallocate(const char* path, int mode, off_t offset, off_t length,
        //               struct fuse_file_info* fi) // TODO
        // {
        //     auto& ctx = getContext();
        //     return -ENOENT;
        // }


        /**
         * Copy a range of data from one file to another
         *
         * Performs an optimized copy between two file descriptors without the
         * additional cost of transferring data through the FUSE kernel module
         * to user space (glibc) and then back into the FUSE filesystem again.
         *
         * In case this method is not implemented, applications are expected to
         * fall back to a regular file copy.   (Some glibc versions did this
         * emulation automatically, but the emulation has been removed from all
         * glibc release branches.)
         */
        // ssize_t fs_copy_file_range(const char*            path_in,
        //                         struct fuse_file_info* fi_in,
        //                         off_t offset_in, const char* path_out,
        //                         struct fuse_file_info* fi_out,
        //                         off_t offset_out, size_t size, int flags) // TODO
        // {
        //     auto& ctx = getContext();
        //     return 0;
        // }


        /**
         * Find next data or hole after the specified offset
         */
        // off_t fs_lseek(const char* path, off_t off, int whence, struct fuse_file_info* fi) // TODO
        // {
        //     auto& ctx = getContext();
        //     return 0;
        // }
    }

    fuse_operations FuseOperations()
    {
        fuse_operations ret {};

        ret.getattr     = ops::fs_getattr;
        ret.readlink    = ops::fs_readlink;
        ret.mknod       = ops::fs_mknod;
        ret.mkdir       = ops::fs_mkdir;
        ret.unlink      = ops::fs_unlink;
        ret.rmdir       = ops::fs_rmdir;
        ret.symlink     = ops::fs_symlink;
        ret.rename      = ops::fs_rename;
        ret.link        = ops::fs_link;
        ret.chmod       = ops::fs_chmod;
        ret.chown       = ops::fs_chown;
        ret.truncate    = ops::fs_truncate;
        ret.open        = ops::fs_open;
        ret.read        = ops::fs_read;
        ret.write       = ops::fs_write;
        ret.statfs      = ops::fs_statfs;
        ret.flush       = ops::fs_flush;
        ret.release     = ops::fs_release;
        ret.fsync       = ops::fs_fsync;
        ret.setxattr    = ops::fs_setxattr;
        ret.getxattr    = ops::fs_getxattr;
        ret.listxattr   = ops::fs_listxattr;
        ret.removexattr = ops::fs_removexattr;
        ret.opendir     = ops::fs_opendir;
        ret.readdir     = ops::fs_readdir;
        ret.releasedir  = ops::fs_releasedir;
        ret.fsyncdir    = ops::fs_fsyncdir;
        ret.init        = ops::fs_init;
        ret.destroy     = ops::fs_destroy;
        ret.access      = ops::fs_access;
        // ret.create          = ops::fs_create;
        // ret.lock            = ops::fs_lock;
        ret.utimens = ops::fs_utimens;
        // ret.bmap            = ops::fs_bmap;
        // ret.ioctl           = ops::fs_ioctl;
        // ret.poll            = ops::fs_poll;
        // ret.write_buf       = ops::fs_write_buf;
        // ret.read_buf        = ops::fs_read_buf;
        // ret.flock           = ops::fs_flock;
        // ret.fallocate       = ops::fs_fallocate;
        // ret.copy_file_range = ops::fs_copy_file_range;
        // ret.lseek           = ops::fs_lseek;

        return ret;
    }
}