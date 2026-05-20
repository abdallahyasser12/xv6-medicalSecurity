// init: The initial user-level program

#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "user/user.h"

char *argv[] = { "sh", 0 };

int
main(void)
{
  int pid, wpid;

  // setup console
  if(open("console", O_RDWR) < 0){
    mknod("console", 1, 0);
    open("console", O_RDWR);
  }

  dup(0);  // stdout
  dup(0);  // stderr
  // ================= SECURITY FILESYSTEM SETUP =================

mkdir("patient");
mkdir("dosage");
mkdir("device");
mkdir("audit");

// patient records
int fd = open("patient/records", O_CREATE | O_RDWR);
close(fd);

// insulin log
fd = open("dosage/insulin.log", O_CREATE | O_RDWR);
close(fd);

// device config
fd = open("device/config", O_CREATE | O_RDWR);
close(fd);

// audit log
fd = open("audit/syscall.log", O_CREATE | O_RDWR);
close(fd);

  for(;;){
    printf("init: starting login\n");

    pid = fork();
    if(pid < 0){
      printf("init: fork failed\n");
      exit(1);
    }

    if(pid == 0){
      // launch login program
      exec("login", argv);
      printf("init: exec login failed\n");
      exit(1);
    }

    // wait for login program to finish
    for(;;){
      wpid = wait((int *)0);

      if(wpid == pid){
        break; // login process ended → restart loop or proceed
      }

      if(wpid < 0){
        printf("init: wait error\n");
        exit(1);
      }
    }
  }
}
