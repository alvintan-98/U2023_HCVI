/////////////////////////////////////////////////////////////////////////////
// Name:        qt_plot_colors.h
// Purpose:     Returns trace colors to display multiple traces on the same plot
// Author:      Rick Mancuso
// Copyright:   (c) LTXC 2013
/////////////////////////////////////////////////////////////////////////////

#pragma once

#include <vector>

// Forward declarations
class QColor;
class QString;


enum BGND_COLOR
{
    LIGHT_BGND = 0,
    DARK_BGND
};

class QTraceColor
{
public:
    QTraceColor();
    virtual ~QTraceColor();

    // Returns a color for a given index and background color
    QColor  getColor     (const BGND_COLOR &bgnd, const unsigned &colorIdx);
    QString getColorName (const BGND_COLOR &bgnd, const unsigned &colorIdx);

    // Set the color transparency (applies to all color indexes)
    // 0   - transparent
    // 255 - opaque
    void setAlpha (const int &alpha);

protected:
    virtual void createColors();

private:
    int m_alpha;
    std::vector <QColor>  m_lBgColorList;        // Colors for light backgrounds
    std::vector <QColor>  m_dBgColorList;        // Colors for dark backgrounds
    std::vector <QString> m_lBgColorNameList;    // Color names for light backgrounds
    std::vector <QString> m_dBgColorNameList;    // Color names for dark backgrounds
};
