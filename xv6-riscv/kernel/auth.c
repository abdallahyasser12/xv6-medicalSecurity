#include "types.h"      // uint64, pagetable_t, pte_t, etc.
#include "param.h"      // NCPU, NOFILE, NPROC, etc.
#include "memlayout.h"
#include "riscv.h"
#include "spinlock.h"   // struct spinlock — must come before proc.h
#include "proc.h"
#include "defs.h"
// SIMPLE AUTH DB (Phase 1 demo version)
int
check_credentials(char *user, char *pass)
{
  if(strncmp(user, "admin", 32) == 0 && strncmp(pass, "1234", 32) == 0){
    struct proc *p = myproc();
    p->uid = 0;
    p->gid = 0;
    safestrcpy(p->username, "admin", sizeof(p->username));
    return 0;
  }

  if(strncmp(user, "patient", 32) == 0 && strncmp(pass, "1111", 32) == 0){
    struct proc *p = myproc();
    p->uid = 1;
    p->gid = 1;
    safestrcpy(p->username, "patient", sizeof(p->username));
    return 0;
  }

  if(strncmp(user, "doctor", 32) == 0 && strncmp(pass, "2222", 32) == 0){
    struct proc *p = myproc();
    p->uid = 2;
    p->gid = 2;
    safestrcpy(p->username, "doctor", sizeof(p->username));
    return 0;
  }

  return -1;
}
