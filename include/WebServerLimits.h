#pragma once

// Arduino WebServer defaults allow one partial client to retain ownership for
// seconds. Load this header first for every C++ translation unit and keep the
// existing synchronous router within bounded cooperative windows.
#ifdef __cplusplus
#include <WebServer.h>

#undef HTTP_MAX_DATA_WAIT
#undef HTTP_MAX_POST_WAIT
#undef HTTP_MAX_SEND_WAIT
#undef HTTP_MAX_CLOSE_WAIT

#define HTTP_MAX_DATA_WAIT 250
#define HTTP_MAX_POST_WAIT 1000
#define HTTP_MAX_SEND_WAIT 1000
#define HTTP_MAX_CLOSE_WAIT 250
#endif
