#pragma once

#include "XCoreGlobal.h"

// Export macro of xqt::SerialPort, see XCoreGlobal.h.
#if defined(XQT_STATIC)
#  define XQT_SERIALPORT_EXPORT
#elif defined(XQT_SERIALPORT_LIBRARY)
#  define XQT_SERIALPORT_EXPORT Q_DECL_EXPORT
#else
#  define XQT_SERIALPORT_EXPORT Q_DECL_IMPORT
#endif
