#include <stdio.h>

int main(void) {
    float f;
    scanf("%f",&f);
    printf("%X",*(int*)&f);
  return 0;
}