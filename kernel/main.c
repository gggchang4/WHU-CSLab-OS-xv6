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
    consoleinit();
    printfinit();
    printf("Hello there,my cpu %d is booting\n", cpuid());
    kinit();            // physical page allocator
    kvminit();          // create kernel page table
    kvminithart();      // turn on paging
    procinit();         // process table
    trapinit();         // trap vectors
    trapinithart();     // install kernel trap vector
    plicinit();         // set up interrupt controller
    plicinithart();     // ask PLIC for device interrupts
    intr_on();          // enable interrupts in supervisor mode
    binit();            // buffer cache
    iinit();            // inode table
    fileinit();         // file table
    virtio_disk_init(); // emulated hard disk
    __sync_synchronize();
    started = 1;
    printf("I'm going to start the first user process\n");
    userinit(); // first user process
    printf("First user process started\n");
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
  scheduler();
}
