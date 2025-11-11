#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int p2c[2]; // Pipe: parent to child
  int c2p[2]; // Pipe: child to parent
  char buf[1] = {'a'}; // a single byte buffer

  pipe(p2c);
  pipe(c2p);

  int pid = fork();

  if(pid < 0){
    fprintf(2, "fork failed\n");
    exit(1);
  }

  if (pid == 0) {
    // Child process
    close(p2c[1]); // Close write end of parent-to-child pipe
    close(c2p[0]); // Close read end of child-to-parent pipe

    // Read from parent
    if(read(p2c[0], buf, 1) != 1){
      fprintf(2, "child: failed to read from parent\n");
      exit(1);
    }
    
    printf("%d: received ping\n", getpid());

    // Write back to parent
    if(write(c2p[1], buf, 1) != 1){
      fprintf(2, "child: failed to write to parent\n");
      exit(1);
    }

    close(p2c[0]);
    close(c2p[1]);
    exit(0);
  } else {
    // Parent process
    close(p2c[0]); // Close read end of parent-to-child pipe
    close(c2p[1]); // Close write end of child-to-parent pipe
    
    // Write to child
    if(write(p2c[1], buf, 1) != 1){
      fprintf(2, "parent: failed to write to child\n");
      exit(1);
    }
    
    // Wait for the child to finish and send the byte back
    wait(0);

    // Read from child
    if(read(c2p[0], buf, 1) != 1){
      fprintf(2, "parent: failed to read from child\n");
      exit(1);
    }

    printf("%d: received pong\n", getpid());
    
    close(p2c[1]);
    close(c2p[0]);
    exit(0);
  }
}