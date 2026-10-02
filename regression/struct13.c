/* Test struct definitions occurring in various places */

#include <stdio.h>

/* The test will pass if the definition of "struct s" currently in scope
   has a field "x" of integer type. */
#define TEST(n) \
  struct s my_s = { n }; printf("%d\n", my_s.x * 2)

int main()
{
  // Start with a "struct s" having a field "x" of non-numerical type...
  struct s { char * x; };
  // ... then, in an inner scope, define "struct s" with "x" of type "int"
  { struct s { int x; };
    TEST(1); }
  { int z = sizeof(struct s { int x; });
    TEST(2); }
  { int z = _Alignof(struct s { int x; });
    TEST(3); }
  { int z = __builtin_offsetof(struct s { int x; }, x);
    TEST(4); }
  { _Static_assert(sizeof(struct s { int x; }) == sizeof(int), "4");
    TEST(5); }
  { int z = sizeof(struct s { int x; } [10]);
    TEST(6); }
  { struct b { int x : sizeof(struct s { char x; }); };
    TEST(7); }
  { enum e { FOO = sizeof(struct s { char x; }) };
    TEST(8); }
  { int z[2] = { sizeof(struct s { int x; }), 4 };
    TEST(9); }
  { int x = ((struct s { int x; }) { 44 }).x;
    TEST(10); }
  return 0;
}
