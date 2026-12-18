#pragma once

#if INCLUDE_BT

#include <string>

#include "hal/bluetooth/bluetooth_uuid.h"

namespace HAL {
    void    SetupBluetooth();

    int     BT_GetValueInt(Service_UUID_Index, Char_UUID_Index);
    float   BT_GetValueFloat(Service_UUID_Index, Char_UUID_Index);
    double  BT_GetValueDouble(Service_UUID_Index, Char_UUID_Index);

    void    BT_SetValueInt(Service_UUID_Index, Char_UUID_Index, int);
    void    BT_SetValueFloat(Service_UUID_Index, Char_UUID_Index, float);
    void    BT_SetValueDouble(Service_UUID_Index, Char_UUID_Index, double);

    std::string     getCharacteristicValue(Service_UUID_Index sI, Char_UUID_Index cI);
    void            setCharacteristicValue(Service_UUID_Index sI, Char_UUID_Index cI, const std::string &val);
}

#endif
