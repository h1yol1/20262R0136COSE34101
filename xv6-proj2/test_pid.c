#include "types.h"
#include "stat.h"
#include "user.h"

int
main(void)
{
  int fd[2], pid[3], order[3], i, p, ok = 1;

  if(pipe(fd) < 0){
    printf(1, "pipe failed\n");
    exit();
  }
  setnice(getpid(), 0);
  for(i = 0; i < 3; i++){
    p = fork();
    if(p < 0){
      printf(1, "fork failed\n");
      exit();
    }
    if(p == 0){
      close(fd[0]);
      p = getpid();
      write(fd[1], &p, sizeof(p));
      close(fd[1]);
      exit();
    }
    pid[i] = p;
    setnice(p, 10);
  }
  close(fd[1]);

  for(i = 0; i < 3; i++){
    if(read(fd[0], &order[i], sizeof(order[i])) != sizeof(order[i])){
      printf(1, "read failed\n");
      exit();
    }
    if(order[i] != pid[2-i])
      ok = 0;
  }
  close(fd[0]);
  for(i = 0; i < 3; i++)
    wait();

  printf(1, "nice = 10 (single CPU)\n");
  printf(1, "expected: %d %d %d\n", pid[2], pid[1], pid[0]);
  printf(1, "actual:   %d %d %d\n", order[0], order[1], order[2]);
  printf(1, ok ? "PASS\n" : "FAIL\n");
  exit();
}
