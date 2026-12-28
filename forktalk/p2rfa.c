// @system: fork() with the parent calling wait() for the child
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[])
{
    int parpid = (int)getpid();
    printf("Parent (pid:%i) says hello before calling fork() ...\n", parpid);

    int rc = fork();

    if (rc < 0) {
        // fork failed; exit
        fprintf(stderr, "fork failed\n");
        exit(1);
    } else if (rc == 0) { // child (new process)
        printf("This is Child (pid:%d) reporting for duty ... \n", (int)getpid());
    } else {
        // parent goes down this path
        int rc_wait = wait(NULL);
        printf("Parent (pid: %i) of PID %d has now called wait() with rc:%d.\n", parpid, rc, rc_wait);
    }

    printf("The thing to note here in p2rfa.c is that wait() is called with NULL argument. The child is implicit.\n"); 
    printf("iHowever the return value of the wait call is the PID of the child.\n"); 
    return 0;
}
