#ifndef MGPIO_H
#define MGPIO_H

// BCM2835 GPIO base address
#define GPIO_BASE_ADDR 0x3F200000

// GPIO function select register offsets
#define GPIO_FSEL0_OFFSET 0x00
#define GPIO_FSEL1_OFFSET 0x04
#define GPIO_FSEL2_OFFSET 0x08

// GPIO set/clear register offsets  
#define GPSET0_OFFSET 0x1C  // GPSET0: 0x2020001C
#define GPCLR0_OFFSET 0x28  // GPCLR0: 0x20200028

// GPIO pin numbers
#define GPIO_NUMBER_27 27

#endif // MGPIO_H