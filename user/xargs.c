#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/param.h"

int
main(int argc, char *argv[])
{
  char *command_argv[MAXARG];
  char line_buf[512];
  int i;

  if (argc < 2) {
    fprintf(2, "Usage: xargs <command> [args...]\n");
    exit(1);
  }

  // Copy the command and its initial arguments
  for (i = 1; i < argc; i++) {
    command_argv[i-1] = argv[i];
  }
  
  while (1) {
    int line_index = 0;
    char ch;
    
    // Read one line from standard input
    while(read(0, &ch, 1) == 1) {
      if (ch == '\n' || ch == '\0') {
        break;
      }
      if (line_index < sizeof(line_buf) - 1) {
        line_buf[line_index++] = ch;
      }
    }
    
    if (line_index == 0) {
      // End of input
      break;
    }
    line_buf[line_index] = '\0';
    
    // The next argument is the line we just read
    command_argv[argc-1] = line_buf;
    command_argv[argc] = 0; // Null-terminate the argument list
    
    if (fork() == 0) {
      // Child process
      exec(command_argv[0], command_argv);
      fprintf(2, "exec failed\n");
      exit(1);
    } else {
      // Parent process
      wait(0);
    }
  }

  exit(0);
}