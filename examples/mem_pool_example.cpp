#include <iostream>

#include "common/mem_pool.h"

struct MyStruct {
  int d_[3];
};

int main(int, char**) {
  using namespace Common;

  MemPool<double> prim_pool(50);
  MemPool<MyStruct> struct_pool(50);
  std::vector<double*> raw_ptrs;

  for (auto i = 0; i < 50; i++) {
    auto p_ret = prim_pool.allocate(i);

    auto s_ret = struct_pool.allocate(MyStruct{i, i + 1, i + 2});

    raw_ptrs.push_back(p_ret);

    std::cout << "prim elem:" << *p_ret << " allocated at:" << p_ret << std::endl;
    std::cout << "struct elem:" << s_ret->d_[0] << "," << s_ret->d_[1] << "," << s_ret->d_[2] << " allocated at:" << s_ret << std::endl;

    if (i % 5 == 0) {
      std::cout << "deallocating prim elem:" << *p_ret << " from:" << p_ret << std::endl;
      std::cout << "deallocating struct elem:" << s_ret->d_[0] << "," << s_ret->d_[1] << "," << s_ret->d_[2] << " from:" << s_ret << std::endl;

      prim_pool.deallocate(p_ret);
      struct_pool.deallocate(s_ret);
    }
  }

  std::cout << "MEMORY LAYOUT" << std::endl;
  auto i = raw_ptrs.rbegin();
  do {
    std::cout << *i << std::endl;
    i++;
  } while (i != raw_ptrs.rend());

  MemPool<double> fake_prim_pool(2);
  auto f_ret = fake_prim_pool.allocate(1234.);
  prim_pool.deallocate(f_ret);

  return 0;
}
