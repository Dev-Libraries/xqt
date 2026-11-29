#pragma once

#include "XCoreGlobal.h"

// Export macro of xqt::Qml, see XCoreGlobal.h.
#if defined(XQT_STATIC)
#  define XQT_QML_EXPORT
#elif defined(XQT_QML_LIBRARY)
#  define XQT_QML_EXPORT Q_DECL_EXPORT
#else
#  define XQT_QML_EXPORT Q_DECL_IMPORT
#endif
