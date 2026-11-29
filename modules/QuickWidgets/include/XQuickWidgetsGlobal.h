#pragma once

#include "XCoreGlobal.h"

// Export macro of xqt::QuickWidgets, see XCoreGlobal.h.
#if defined(XQT_STATIC)
#  define XQT_QUICKWIDGETS_EXPORT
#elif defined(XQT_QUICKWIDGETS_LIBRARY)
#  define XQT_QUICKWIDGETS_EXPORT Q_DECL_EXPORT
#else
#  define XQT_QUICKWIDGETS_EXPORT Q_DECL_IMPORT
#endif
