#pragma once

#define MAX_ATTEMPT_COUNT 10

namespace HAL {
#if INCLUDE_WIFI
    void SetupWiFi();
    void SetupWebServer();
#else
    // Stub functions when WiFi is not included
    inline void SetupWiFi() {}
    inline void SetupWebServer() {}
#endif
}
