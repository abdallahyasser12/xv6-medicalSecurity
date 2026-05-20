#include "kernel/types.h"
#include "user/user.h"

int main()
{
  printf("Testing chmod...\n");

  chmod("patient/records", 1);

  printf("Testing chown...\n");

  chown("patient/records", 1, 0);

  exit(0);
}
