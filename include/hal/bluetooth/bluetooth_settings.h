#pragma once

#if INCLUDE_BT

/*
*   Bluetooth configuration file (safe version)
*/

#include "hal/bluetooth/bluetooth_uuid.h"
#include <cstdint>
#include <BLECharacteristic.h>

/*
*   UUID type
*/
enum UUID_TYPE {
    SIG,
    CUSTOM
};

/*
*   Characteristic settings
*/
struct characteristic_settings {
    const char *name;
    const char *uuid;
    Char_UUID_Index uuid_ind;
    UUID_TYPE uuid_type;
    uint32_t properties;
};

/*
*   Service settings
*/
struct service_settings {
    const char *name;
    const char *uuid;
    UUID_TYPE uuid_type;
    int characteristic_count;
    const characteristic_settings *characteristics;   // pointer to array
};

/*
*   Bluetooth settings
*/
struct bluetooth_settings {
    const char *device_name;
    int service_count;
    const service_settings *services;                 // pointer to array
};

/*
*   ---- Static configuration data ----
*/

/* Characteristics for service 1 */
static const characteristic_settings s_s_1_characteristics[] = {
    {
        "APP::Waveform Type",
        char_uuid_map[WAVEFORM],
        WAVEFORM,
        CUSTOM,
        BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE
    },
    {
        "Frequency [Hz]",
        char_uuid_map[FREQUENCY],
        FREQUENCY,
        CUSTOM,
        BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE
    },
    {
        "Pulse Width [%]",
        char_uuid_map[PULSEWIDTH],
        PULSEWIDTH,
        CUSTOM,
        BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE
    },
    {
        "Amplitude [mA]",
        char_uuid_map[AMPLITUDE],
        AMPLITUDE,
        CUSTOM,
        BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE
    }
        
};

/* Characteristics for service 2 */
static const characteristic_settings s_s_2_characteristics[] = {
    {
        "APP::Waveform Type",
        char_uuid_map[RECIPE_WAVEFORM],
        RECIPE_WAVEFORM,
        CUSTOM,
        BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE
    },
    {
        "Frequency [Hz]",
        char_uuid_map[RECIPE_FREQUENCY],
        RECIPE_FREQUENCY,
        CUSTOM,
        BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE
    },
    {
        "Pulse Width [%]",
        char_uuid_map[RECIPE_PULSEWIDTH],
        RECIPE_PULSEWIDTH,
        CUSTOM,
        BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE
    },
    {
        "Amplitude [mA]",
        char_uuid_map[RECIPE_AMPLITUDE],
        RECIPE_AMPLITUDE,
        CUSTOM,
        BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE
    },
    {
        "Length of step [ms]",
        char_uuid_map[RECIPE_TIME],
        RECIPE_TIME,
        CUSTOM,
        BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE
    }
};

static const characteristic_settings s_s_3_characteristics[] = {
    {
        "Func gen state [int]",
        char_uuid_map[FG_STATE],
        FG_STATE,
        CUSTOM,
        BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE
    },
    {
        "Recipe info [8;8]",
        char_uuid_map[RECIPE_INFO],
        RECIPE_INFO,
        CUSTOM,
        BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE
    },
    {
        "Recipe Actions [8;8]",
        char_uuid_map[RECIPE_ACTIONS],
        RECIPE_ACTIONS,
        CUSTOM,
        BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE
    }
};

/* Service definitions */
static const service_settings services[] = {
    {
        "Function generator values",
        service_uuid_map[FUNCTIONGEN],
        CUSTOM,
        4,
        s_s_1_characteristics
    },
    {
        "Recipe Values",
        service_uuid_map[RECIPE],
        CUSTOM,
        5,
        s_s_2_characteristics
    },
    {
        "Settings",
        service_uuid_map[SETTINGS],
        CUSTOM,
        3,
        s_s_3_characteristics
    }
};

/* Top-level Bluetooth settings */
static const bluetooth_settings b_s = {
    "EMS Control Device",
    3,
    services
};

/*
*   UUID helper functions
*/
static inline const char* bl_settings_getUUID(const service_settings *ss) {
    return ss->uuid;
}

static inline const char* bl_settings_getUUID(const characteristic_settings *cs) {
    return cs->uuid;
}

#endif