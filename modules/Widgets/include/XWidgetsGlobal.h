#pragma once

#include <QString>
#include <QStringList>

#include "XCoreGlobal.h"

class QWidget;

// Export macro of xqt::Widgets, see XCoreGlobal.h.
#if defined(XQT_STATIC)
#  define XQT_WIDGETS_EXPORT
#elif defined(XQT_WIDGETS_LIBRARY)
#  define XQT_WIDGETS_EXPORT Q_DECL_EXPORT
#else
#  define XQT_WIDGETS_EXPORT Q_DECL_IMPORT
#endif

namespace xqt
{
    // Re-apply the style sheet to a widget after a dynamic property changed.
    XQT_WIDGETS_EXPORT void repolish(QWidget* widget);

    // "Style classes": a space separated list stored in the dynamic property
    // "class", so a style sheet can select widgets with
    //     XPushButton[class~="primary"] { ... }
    // apply = true re-applies the style sheet right away (repolish). Pass false
    // when changing several classes in a row, then call repolish() once.
    XQT_WIDGETS_EXPORT QStringList styleClasses(const QWidget* widget);
    XQT_WIDGETS_EXPORT void setStyleClasses(QWidget* widget, const QStringList& classes, bool apply = true);
    XQT_WIDGETS_EXPORT void addStyleClass(QWidget* widget, const QString& styleClass, bool apply = true);
    XQT_WIDGETS_EXPORT void removeStyleClass(QWidget* widget, const QString& styleClass, bool apply = true);
    XQT_WIDGETS_EXPORT bool hasStyleClass(const QWidget* widget, const QString& styleClass);
}

// Common API added to every X* widget (all QWidget subclasses, in any module).
// Kept as a macro because each wrapper needs its own Q_OBJECT and therefore
// cannot share a template base.
#define XQT_WIDGET_COMMON(ClassName)                                                      \
public:                                                                                   \
    QStringList styleClasses() const { return xqt::styleClasses(this); }                  \
    void setStyleClasses(const QStringList& classes, bool apply = true) { xqt::setStyleClasses(this, classes, apply); } \
    void addStyleClass(const QString& styleClass, bool apply = true) { xqt::addStyleClass(this, styleClass, apply); }   \
    void removeStyleClass(const QString& styleClass, bool apply = true) { xqt::removeStyleClass(this, styleClass, apply); } \
    bool hasStyleClass(const QString& styleClass) const { return xqt::hasStyleClass(this, styleClass); } \
    void repolish() { xqt::repolish(this); }                                              \
private:
