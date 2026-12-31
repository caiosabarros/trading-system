#include <cstdint>
#include <cstdio>

__attribute__((noinline)) void flip_sign_bit(uint64_t* ui_ptr) {

  *ui_ptr |= 0x8000000000000000;
}

int main() {

  double x = 102398213810;

  const auto origin_x = x;

  auto x_as_ui = (uint64_t*)&x;

  flip_sign_bit(x_as_ui);

  printf("origin_x:%0.2f x:%0.2f\n", origin_x, x);
}
