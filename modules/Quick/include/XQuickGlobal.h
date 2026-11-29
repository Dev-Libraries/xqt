#pragma once

#include "XCoreGlobal.h"

// Export macro of xqt::Quick, see XCoreGlobal.h.
#if defined(XQT_STATIC)
#  define XQT_QUICK_EXPORT
#elif defined(XQT_QUICK_LIBRARY)
#  define XQT_QUICK_EXPORT Q_DECL_EXPORT
#else
#  define XQT_QUICK_EXPORT Q_DECL_IMPORT
#endif
