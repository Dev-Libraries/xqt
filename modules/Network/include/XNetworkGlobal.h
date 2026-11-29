#pragma once

#include "XCoreGlobal.h"

// Export macro of xqt::Network, see XCoreGlobal.h.
#if defined(XQT_STATIC)
#  define XQT_NETWORK_EXPORT
#elif defined(XQT_NETWORK_LIBRARY)
#  define XQT_NETWORK_EXPORT Q_DECL_EXPORT
#else
#  define XQT_NETWORK_EXPORT Q_DECL_IMPORT
#endif
