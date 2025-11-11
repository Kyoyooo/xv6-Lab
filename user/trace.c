#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/param.h" // Cần thiết cho MAXARG

int
main(int argc, char *argv[])
{
  char *nargv[MAXARG];
  int i;

  if(argc < 3){
    fprintf(2, "Usage: trace mask command [args...]\n");
    exit(1);
  }

  // Gọi lệnh gọi hệ thống trace với đối số đầu tiên (mask)
  if (trace(atoi(argv[1])) < 0) {
    fprintf(2, "trace: trace failed\n");
    exit(1);
  }
  
  // Chuẩn bị các đối số cho lệnh cần thực thi
  // argv[0] là "trace"
  // argv[1] là mask
  // argv[2] trở đi là lệnh và các đối số của nó
  for(i = 2; i < argc && (i - 2) < MAXARG; i++){
    nargv[i - 2] = argv[i];
  }
  nargv[i - 2] = 0; // Kết thúc mảng đối số bằng con trỏ NULL

  // Thực thi lệnh
  exec(nargv[0], nargv);

  // exec chỉ trả về nếu có lỗi
  fprintf(2, "trace: exec failed\n");
  exit(1);
}