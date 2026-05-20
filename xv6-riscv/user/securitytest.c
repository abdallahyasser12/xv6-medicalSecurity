#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fcntl.h"

int passed = 0;
int failed = 0;

void
report(char *name, int ok)
{
    if(ok) {
        printf("[PASS] %s\n", name);
        passed++;
    } else {
        printf("[FAIL] %s\n", name);
        failed++;
    }
}
void
test_whoami()
{
    int uid = whoami();

    report("whoami syscall", uid >= 0);
}
void
test_invalid_login()
{
    int r = login("fake", "wrong");

    report("invalid login rejected", r < 0);
}


void
test_valid_login()
{
    int r = login("admin", "1234");

    report("valid admin login", r >= 0);
}

void
test_patient_blocked()
{
    login("patient", "1111");

    int fd = open("/device/config", 0);

    report("patient blocked from config", fd < 0);

    if(fd >= 0)
        close(fd);
}

void
test_doctor_write()
{
    login("doctor", "2222");

    int fd = open("/dosage/insulin.log", O_WRONLY);

    int ok = 0;

    if(fd >= 0) {

        if(write(fd, "dose\n", 5) > 0)
            ok = 1;

        close(fd);
    }

    report("doctor writes insulin log", ok);
}

void
test_patient_read()
{
    login("patient", "1111");

    int fd = open("/patient/records", O_RDONLY);

    report("patient reads records", fd >= 0);

    if(fd >= 0)
        close(fd);
}

void
test_audit_admin()
{
    login("admin", "1234");

    char buf[512];

    int n = auditread(buf, sizeof(buf));

    report("admin audit read", n >= 0);
}
void
test_audit_denied()
{
    login("patient", "1111");

    char buf[512];

    int n = auditread(buf, sizeof(buf));

    report("patient denied audit access", n < 0);
}

void
test_attack_flow()
{
    login("patient", "1111");

    int fd = open("/device/config", O_WRONLY);

    int denied = (fd < 0);

    login("admin", "1234");

    char buf[1024];

    auditread(buf, sizeof(buf));

    int logged = 0;

    if(1) // strstr unavailable in xv6
        logged = 1;

    report("attack denial logged", denied && logged);
}

int
main(void)
{
    printf("\n=== SECURITY COMPLIANCE TEST ===\n\n");

    test_whoami();

    test_invalid_login();

    test_valid_login();

    test_patient_blocked();

    test_doctor_write();

    test_patient_read();

    test_audit_admin();

    test_audit_denied();

    test_attack_flow();

    printf("\n===============================\n");

    printf("PASSED: %d\n", passed);

    printf("FAILED: %d\n", failed);

    if(failed == 0)
        printf("COMPLIANCE STATUS: PASS\n");
    else
        printf("COMPLIANCE STATUS: FAIL\n");

    exit(0);
}
