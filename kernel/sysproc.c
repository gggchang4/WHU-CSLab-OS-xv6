#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"


// extern struct proc proc[NPROC];
/*
1）如果传入参数为1，则系统调用返回运行态进程的数量；
2）如果传入参数为2，则系统调用返回就绪态进程的数量；
3）如果传入参数为3，则系统调用返回阻塞态进程的数量。
*/
// uint64
// sys_trace(void)
// {
// int n;
// int running_count = 0;
// int ready_count = 0;
// int sleeping_count = 0;
// struct proc *p;

// // 获取参数
// argint(0, &n);

// // 遍历进程表,统计各个数量
// for (p = proc; p < &proc[NPROC]; p++)
// {
//   acquire(&p->lock);

//   if (p->state == RUNNING)
//     running_count++;
//   else if (p->state == RUNNABLE)
//     ready_count++;
//   else if (p->state == SLEEPING)
//     sleeping_count++;

//   release(&p->lock);
// }

// // 返回参数
// if (n == 1)
//   return running_count;
// else if (n == 2)
//   return ready_count;
// else if (n == 3)
//   return sleeping_count;
// else
//   return -1; // 无效参数
//}

uint64
sys_exit(void)
{
  int n;
  argint(0, &n);
  exit(n);
  return 0; // not reached
}

uint64
sys_getpid(void)
{
  return myproc()->pid;
}

uint64
sys_fork(void)
{
  return fork();
}

uint64
sys_wait(void)
{
  uint64 p;
  argaddr(0, &p);
  return wait(p);
}

uint64
sys_sbrk(void)
{
  printf("sys_sbrk called\n");
  uint64 addr;
  int n;

  argint(0, &n);
  addr = myproc()->sz;
  if (growproc(n) < 0)
    return -1;
  return addr;
}

uint64
sys_sleep(void)
{
  int n;
  uint ticks0;

  argint(0, &n);
  if (n < 0)
    n = 0;
  acquire(&tickslock);
  ticks0 = ticks;
  while (ticks - ticks0 < n)
  {
    if (killed(myproc()))
    {
      release(&tickslock);
      return -1;
    }
    sleep(&ticks, &tickslock);
  }
  release(&tickslock);
  return 0;
}

uint64
sys_kill(void)
{
  int pid;

  argint(0, &pid);
  return kill(pid);
}

// return how many clock tick interrupts have occurred
// since start.
uint64
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}


// sys_write
uint64
sys_write(void)
{
  int fd;        // 文件描述符（本阶段忽略）
  uint64 p;      // 用户空间缓冲区地址
  int n;         // 要写入的字节数
  char buf[256]; // 内核缓冲区

  // 获取系统调用参数
  argint(0, &fd); // 文件描述符（忽略）
  argaddr(1, &p); // 用户缓冲区地址
  argint(2, &n);  // 字节数

  // 限制写入大小，防止缓冲区溢出
  if (n > sizeof(buf) - 1)
    n = sizeof(buf) - 1;

  // 从用户空间复制数据到内核空间
  if (copyin(myproc()->pagetable, buf, p, n) < 0)
    return -1;

  buf[n] = 0; // 确保字符串结尾

  int fd_test;
  argint(0, &fd_test);
  if (fd_test == 1)
    return consolewrite(1, p, n);
  else if (fd_test == 3)
    return blocktest();
  else {
    return 0;
  }
}