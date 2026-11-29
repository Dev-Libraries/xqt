#pragma once

#include <QtCore/qglobal.h>
#include <QString>

// ---------------------------------------------------------------------------
// Export macros
//
// Every xqt module has its own macro (XQT_CORE_EXPORT, XQT_WIDGETS_EXPORT, ...),
// defined in X<Module>Global.h:
//   static libraries (default): XQT_STATIC is defined for xqt and its users,
//                               the macro is empty
//   shared libraries:           XQT_<MODULE>_LIBRARY is defined while that
//                               module is built (export), not for its users
//                               (import)
// ---------------------------------------------------------------------------
#if defined(XQT_STATIC)
#  define XQT_CORE_EXPORT
#elif defined(XQT_CORE_LIBRARY)
#  define XQT_CORE_EXPORT Q_DECL_EXPORT
#else
#  define XQT_CORE_EXPORT Q_DECL_IMPORT
#endif

namespace xqt
{
    // Library version, e.g. "0.1.0".
    XQT_CORE_EXPORT QString version();
}
