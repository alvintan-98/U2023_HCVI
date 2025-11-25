/****************************************************************************
**
** Copyright (C) 1992-2007 Trolltech ASA. All rights reserved.
**
** This file is part of the QtScript module of the Qt Toolkit.
**
** Licensees holding a valid Qt License Agreement may use this file in
** accordance with the rights, responsibilities and obligations
** contained therein.  Please consult your licensing agreement or
** contact sales@trolltech.com if any conditions of this licensing
** agreement are not clear to you.
**
** Further information about Qt licensing is available at:
** http://www.trolltech.com/products/qt/licensing.html or by
** contacting info@trolltech.com.
**
** This file is provided AS IS with NO WARRANTY OF ANY KIND, INCLUDING THE
** WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.
**
****************************************************************************/

#ifndef QSCRIPTREPOSITORY_P_H
#define QSCRIPTREPOSITORY_P_H

//
//  W A R N I N G
//  -------------
//
// This file is not part of the Qt API.  It exists purely as an
// implementation detail.  This header file may change from version to
// version without notice, or even be removed.
//
// We mean it.
//

#include "qscriptbuffer_p.h"

namespace QScript {

template <typename Tp, typename Factory>
class Repository
{
public:
    inline Repository() { cache.reserve(32); }
    inline ~Repository() { qDeleteAll(cache); }

    inline Tp *get()
    {
        if (cache.isEmpty())
            return Factory::create();

        return cache.takeLast();
    }

    inline void release(Tp *item)
    { cache.append(item); }

private:
    Buffer<Tp*> cache;

private:
    Q_DISABLE_COPY(Repository)
};

} // namespace QScript

#endif

