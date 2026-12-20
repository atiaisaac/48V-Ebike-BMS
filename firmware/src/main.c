#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include "bms_snapshot.h"


int main(void)
{
    bms_snapshot_t s;
    while (1) {
        printk("Freestanding Zephyr App Started!\n");
        k_msleep(2000);
        bms_snapshot_get(&s);

        if (s.pack_valid){
            // log pack info
        }

        if (s.cell_valid){
            // log cell info
        }
    }
    return 0;
}
