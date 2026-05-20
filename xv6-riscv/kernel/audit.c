#include "types.h"
#include "riscv.h"
#include "spinlock.h"
#include "param.h"
#include "proc.h"
#include "defs.h"
#include "audit.h"

struct audit_entry audit_buffer[AUDIT_SIZE];

static int audit_index = 0;

struct spinlock audit_lock;

void
auditinit(void)
{
    initlock(&audit_lock, "audit");
}
extern uint ticks;

void
audit_log(int syscall_num, char *action)
{
    struct proc *p = myproc();

    if(p == 0)
        return;

    if(holding(&audit_lock))
        return;
    acquire(&audit_lock);

    struct audit_entry *e = &audit_buffer[audit_index];

    e->pid = p->pid;
    e->uid = p->uid;
    e->syscall_num = syscall_num;
    e->tick = ticks;

    safestrcpy(e->action, action, sizeof(e->action));

    audit_index = (audit_index + 1) % AUDIT_SIZE;

    release(&audit_lock);
}

uint64
sys_auditread(void)
{
  struct proc *p = myproc();
  if(p->uid != 0)
    return -1;
  uint64 addr;
  int n;
  argaddr(0, &addr);
  argint(1, &n);
  acquire(&audit_lock);
  int max_entries = n / sizeof(struct audit_entry);
  int count = audit_index < max_entries ? audit_index : max_entries;
  copyout(p->pagetable, addr, (char*)audit_buffer, count * sizeof(struct audit_entry));
  release(&audit_lock);
  return count;
}
