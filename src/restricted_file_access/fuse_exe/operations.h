#pragma once

struct fuse_operations;

namespace stgcore::RestrictedFileAccessFuse::details {

    fuse_operations FuseOperations();

}
