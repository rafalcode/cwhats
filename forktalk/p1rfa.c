// @system: fork() with parent and child both reporting their PIDs
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
    int parpid = (int) getpid(); // cast from pid_t to int.
    printf("Hello from parent before call to fork() - my PID is %d\n", (int) getpid());
    int rc = fork();
    if (rc < 0) {
        // fork failed
        fprintf(stderr, "fork failed\n");
        exit(1);
    } else if (rc == 0) {
        // child (new process)
        printf("Hello from the child process (pid:%d). I am a child near-copy of %d, except my \"rc\" variable has value 0. That, and my different PID are the only differences. Otherwise I am the same program.\n", (int) getpid(), parpid);
    } else {
        // parent goes down this path (main)
        printf("Hello again from Parent (pid %d) but this time, after the call to fork() - I'm aware of the PID of the child I created: %d\n", parpid, rc);
    }
    // note how we have two processes executing the same program so the single if statement is processed twice. and because it's
    // predicated on the value of rc, parent and child will go through it differently, highlighting the fact that both processes are nearly the same program:
    // they both have a variable called rc, but in tht ecase of the child it's value is zero and in the case of the parent it's value is the PID of the child.
    //
    printf("\nThe above child and parent output will probably come out in different order when you rerun the program.\n");
    printf("This highlights the \"indeterministic\" property of fork() - and has to do with scheduling which is a more complicated subject.\n");
   
    return 0;
}
