#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
 
int main()
{
    int pid = fork();
 
    if(pid == 0)
    {
        printf("This is the child process. My pid is %d and my parent's %d\n", getpid(), getppid());
    }
    else
    {
        printf("This is the parent process. My pid is %d and my child's %d\n", getpid(), pid);
    }
 
    return 0;
}