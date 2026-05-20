#ifndef AUDIT_H
#define AUDIT_H

#define AUDIT_SIZE 128

struct audit_entry {
    int pid;
    int uid;
    int syscall_num;
    int tick;
    char action[32];
};

extern struct audit_entry audit_buffer[AUDIT_SIZE];

void audit_log(int syscall_num, char *action);
int audit_read(char *buf, int max);

#endif
