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

#ifndef MENU_CONTENT_ITEM_H
#define MENU_CONTENT_ITEM_H

#include <QtGui>
#include <QtXml>
#include "demoitem.h"

class HeadingItem;
class DemoTextItem;

class MenuContentItem : public DemoItem
{
    
public:
    MenuContentItem(const QDomElement &el, QGraphicsScene *scene = 0, QGraphicsItem *parent = 0);
    
    virtual QRectF boundingRect() const; // overridden
    virtual void paint(QPainter *, const QStyleOptionGraphicsItem *, QWidget * = 0){}; // overridden
    void animationStopped(int id);
    void prepare();
    
private:
    QString name;
    QString readmePath;
    HeadingItem *heading;
    DemoTextItem *description1;
    DemoTextItem *description2;
    
    QString loadDescription(int startPara, int nrPara);
    QString extractTextFromParagraph(const QDomNode &parentNode);
    
    void createContent();
};

#endif // MENU_CONTENT_ITEM_H

