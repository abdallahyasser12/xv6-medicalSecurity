#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

void secret_win() {
    printf("Success! You hijacked the control flow – 221010938\n");
    exit(0);
}

void vulnerable() {
    char buffer[16];
    char c;
    int i = 0;
    printf("Enter input:\n");
    while(read(0, &c, 1) > 0 && c != '\n') {
        buffer[i++] = c;
    }
    buffer[i] = '\0';
    printf("You entered: %s\n", buffer);
}

int main() {
    vulnerable();
    printf("Returned safely\n");
    exit(0);
}
