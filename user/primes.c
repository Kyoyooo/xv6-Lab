#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

// Thêm __attribute__((noreturn)) để thông báo cho trình biên dịch
// rằng hàm này không bao giờ trả về, do đó tránh cảnh báo đệ quy vô hạn.
void sieve(int left_pipe_read_end) __attribute__((noreturn));

void
sieve(int left_pipe_read_end)
{
  int prime;
  int num;
  int p[2];

  // Đọc số nguyên tố đầu tiên từ đường ống bên trái
  if (read(left_pipe_read_end, &prime, sizeof(int)) == 0) {
    close(left_pipe_read_end);
    exit(0); // Trường hợp cơ sở: không còn số nào, thoát
  }
  printf("prime %d\n", prime);
  
  // Tạo một đường ống mới cho giai đoạn sàng lọc tiếp theo
  pipe(p);

  if (fork() == 0) {
    // Tiến trình con là giai đoạn tiếp theo của sàng lọc
    close(p[1]);
    close(left_pipe_read_end);
    sieve(p[0]);
  } else {
    // Tiến trình cha tiếp tục lọc
    close(p[0]);
    
    // Đọc các số từ đường ống bên trái và lọc
    while (read(left_pipe_read_end, &num, sizeof(int)) != 0) {
      if (num % prime != 0) {
        write(p[1], &num, sizeof(int));
      }
    }
    
    // Đóng các đường ống và đợi con kết thúc
    close(left_pipe_read_end);
    close(p[1]);
    wait(0);
  }
  exit(0);
}

int
main(int argc, char *argv[])
{
  int p[2];
  pipe(p);

  if (fork() == 0) {
    // Tiến trình con bắt đầu sàng lọc
    close(p[1]);
    sieve(p[0]);
  } else {
    // Tiến trình cha cung cấp các số từ 2 đến 280 vào đường ống
    close(p[0]);
    for (int i = 2; i <= 280; i++) {
      if (write(p[1], &i, sizeof(int)) != sizeof(int)) {
        fprintf(2, "primes: write error\n");
        exit(1);
      }
    }
    close(p[1]);
    // Đợi cho toàn bộ chuỗi các tiến trình kết thúc
    wait(0);
  }
  
  exit(0);
}