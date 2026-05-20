#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

char username[16];
char password[32];

int
main(void)
{
    while(1){
        printf("\n=== LOGIN SYSTEM ===\n");

        printf("Username: ");
        gets(username, sizeof(username));

        if(strlen(username) > 0)
            username[strlen(username)-1] = 0;

        printf("Password: ");
        gets(password, sizeof(password));

        if(strlen(password) > 0)
            password[strlen(password)-1] = 0;

        if(login(username, password) == 0){
            printf("\nLogin successful!\n");

            char *argv[] = {"sh", 0};
            exec("sh", argv);
        }

        printf("\nLogin failed!\n");
    }

    exit(0);
}
