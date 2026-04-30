#pragma once


#if defined(LOCATION_M)
#define WIFI_SSID "REDACTED"
#define WIFI_PASS "REDACTED"
#elif defined(LOCATION_B)
#define WIFI_SSID "REDACTED"
#define WIFI_PASS "REDACTED"
#else
#error NO LOCATION DEFINED
#endif

#define MAX_ATTEMPT_COUNT 10

#if INCLUDE_WIFI
void HAL_SetupWiFi();
void HAL_SetupWebServer();
#else
// Stub functions when WiFi is not included
inline void HAL_SetupWiFi() {}
inline void HAL_SetupWebServer() {}
#endif