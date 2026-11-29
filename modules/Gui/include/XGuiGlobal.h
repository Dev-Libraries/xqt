#pragma once

#include "XCoreGlobal.h"

// Export macro of xqt::Gui, see XCoreGlobal.h.
#if defined(XQT_STATIC)
#  define XQT_GUI_EXPORT
#elif defined(XQT_GUI_LIBRARY)
#  define XQT_GUI_EXPORT Q_DECL_EXPORT
#else
#  define XQT_GUI_EXPORT Q_DECL_IMPORT
#endif
