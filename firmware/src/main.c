#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>


int main(void)
{
    // printk("Hello World! Running on %s\\n", CONFIG_BOARD_TARGET);
    
    // printk("System uptime: %lld ms\\n", k_uptime_get());
    while (1) {
        printk("Freestanding Zephyr App Started!\n");
        k_msleep(2000);
    }
    return 0;
}
