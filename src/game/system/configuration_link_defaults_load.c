/* @unit 0c02d0b4-0c02d0cc @fill 00 */
#include "ps2_types.h"
extern void *memcpy(void *dst, const void *src, unsigned int n);
extern u8 configuration_defaults[28];
extern const u8 net_received_link_config[28];

void configuration_load_link_defaults(void)
{
    memcpy(configuration_defaults, net_received_link_config, 0x1c);
}
