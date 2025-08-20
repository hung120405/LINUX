#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/io.h>
#include "mgpio.h"

#define DRIVER_AUTHOR "raspberrypi"
#define DRIVER_DESC "điều khiên chân 27 GPIO"
#define DRIVER_VERS "0.1"

static void __iomem *gpio_base;

static int __init gpio_module_init(void)
{
    unsigned int fsel;  // Khai báo biến fsel
    
    pr_info("Turning ON GPIO27\n");

    // Map physical address to virtual address
    gpio_base = ioremap(GPIO_BASE_ADDR, 0x100);
    if (!gpio_base) {
        pr_err("Failed to map GPIO memory\n");
        return -ENOMEM;
    }

    // Set GPIO27 as output
    fsel = ioread32(gpio_base + GPIO_FSEL2_OFFSET);
    fsel &= ~(7 << ((GPIO_NUMBER_27 % 10) * 3));  // Clear 3 bit tương ứng
    fsel |=  (1 << ((GPIO_NUMBER_27 % 10) * 3));  // Set thành output (001)
    iowrite32(fsel, gpio_base + GPIO_FSEL2_OFFSET);
    
    // Set GPIO27 high
    iowrite32(1 << GPIO_NUMBER_27, gpio_base + GPSET0_OFFSET);

    return 0;
}

static void __exit gpio_module_exit(void)
{
    pr_info("Turning OFF GPIO27\n");

    // Set GPIO27 low
    iowrite32(1 << GPIO_NUMBER_27, gpio_base + GPCLR0_OFFSET);

    // Unmap memory
    if (gpio_base)
        iounmap(gpio_base);
}

module_init(gpio_module_init);
module_exit(gpio_module_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Hung");
MODULE_DESCRIPTION("điều khiển chân 27 GPIO");
MODULE_VERSION("1.0");