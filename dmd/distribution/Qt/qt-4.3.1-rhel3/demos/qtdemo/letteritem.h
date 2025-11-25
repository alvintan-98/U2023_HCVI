/****************************************************************************
**
** Copyright (C) 2005-2007 Trolltech ASA. All rights reserved.
**
** This file is part of the demonstration applications of the Qt Toolkit.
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

#ifndef LETTER_ITEM_H
#define LETTER_ITEM_H

#include <QtGui>
#include "demoitem.h"

class LetterItem : public DemoItem
{
public:
    LetterItem(char letter, QGraphicsScene *scene = 0, QGraphicsItem *parent = 0);
    virtual ~LetterItem();

protected:
    QImage *createImage(const QMatrix &matrix) const;
    
private:
    char letter;
};

#endif // LETTER_ITEM_H

