#ifndef ADDITIONAL_CMD_H
#define ADDITIONAL_CMD_H

#include <stdint.h>

const uint8_t additional_cmds[] = {
    0x4F, // soc as a ratio of fullchargecapacity/designcapacity
    0x4C, // dynamic power as a product of voltage and current
    0x00, // manufacturer access command
    0x44,  // manufacturer block access command

    /*
    ManufacturerAccess() commands
    */
    0x001E, // pre-chg fet control
    0x001F, // charge fet control
    0x0020, // discharge fet control
    0x0022, // overall fet control
    
};

#endif