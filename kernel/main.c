#include "types.h"
#include "param.h"
#include "memlayout.h"
#include "riscv.h"
#include "defs.h"

volatile static int started = 0;

void 
main()
{
    if(cpuid() == 0) {
        uartinit();
        printfinit();
        printf("cpu %d is booting!\n", cpuid());
        kinit();         // physical page allocator
        kvminit();       // create kernel page table
        kvminithart();   // turn on paging
        trapinit();      // trap vectors
        trapinithart();  // install kernel trap vector
        plicinit();      // set up interrupt controller
        plicinithart();  // ask PLIC for device interrupts
        __sync_synchronize();
        intr_on();
        started = 1;
    } else {
        while(started == 0);
        __sync_synchronize();
        printf("cpu %d is booting!\n", cpuid());
        kvminithart();    // turn on paging
    }

    while(1);
}