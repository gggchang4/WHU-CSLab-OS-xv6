#include "types.h"
#include "param.h"
#include "memlayout.h"
#include "riscv.h"
#include "spinlock.h"
#include "defs.h"

struct spinlock tickslock;
uint ticks;

void kernelvec();

extern int devintr();

void
trapinit(void)
{
  initlock(&tickslock, "time");
}

void
trapinithart(void)
{
  w_stvec((uint64)kernelvec);
}

void 
kerneltrap()
{
  int which_dev = 0;
  uint64 sepc = r_sepc();
  uint64 sstatus = r_sstatus();
  uint64 scause = r_scause();
  
  if((sstatus & SSTATUS_SPP) == 0)
    panic("kerneltrap: not from supervisor mode");
  if(intr_get() != 0)
    panic("kerneltrap: interrupts enabled");

  if((which_dev = devintr()) == 0){
    printf("scause %p\n", scause);
    printf("sepc=%p stval=%p\n", r_sepc(), r_stval());
    panic("kerneltrap");
  }

  w_sepc(sepc);
  w_sstatus(sstatus);
}

void
clockintr()
{
  static int tick_count = 0;

  acquire(&tickslock);
  ticks++;
  tick_count++;
  release(&tickslock);

  if (tick_count % 30 == 0) {
    uartputc_sync('T');
  }
}

int
devintr()
{
  uint64 scause = r_scause();

  if((scause & 0x8000000000000000L) &&
     (scause & 0xff) == 9){
    int irq = plic_claim();

    if(irq == UART0_IRQ){
      uartintr();
    } else if(irq){
      printf("unexpected interrupt irq=%d\n", irq);
    }

    if(irq)
      plic_complete(irq);

    return 1;
  } else if(scause == 0x8000000000000001L){
    if(cpuid() == 0){
      clockintr();
    }
    
    w_sip(r_sip() & ~2);

    return 2;
  } else {
    return 0;
  }
}