#include "types.h"
#include "param.h"
#include "memlayout.h"
#include "riscv.h"
#include "defs.h"

volatile static int started = 0;

// start() jumps here in supervisor mode on all CPUs.
void main()
{
  if (cpuid() == 0)
  {
    printf("Hello there,my cpu %d is booting\n", cpuid());
    kinit();        // physical page allocator
    kvminit();      // create kernel page table
    kvminithart();  // turn on paging
    uartinit();    // initialize UART for console I/O
    printfinit();  // initialize printf
    trapinit();     // trap vectors
    trapinithart(); // install kernel trap vector
    plicinit();     // set up interrupt controller
    plicinithart(); // ask PLIC for device interrupts
    printf("Enabling interrupts...\n");
    intr_on(); // enable interrupts in supervisor mode
    printf("Interrupts enabled, waiting for timer...\n");
    __sync_synchronize();
    started = 1;
  }
  else
  {
    while (started == 0)
      ;
    printf("Enabling interrupts...\n");
    intr_on(); // enable interrupts in supervisor mode
    printf("Interrupts enabled, waiting for timer...\n");
    __sync_synchronize();
    printf("Hello there,my cpu %d is booting\n", cpuid());
  }
  while (1);
}
