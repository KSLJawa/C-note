// 1.c - 综合示例：覆盖 C 语言基础语法与常用特性（大概
// 编译：gcc -std=c99 1.c -o 1

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdarg.h>
#include <assert.h>
#include <time.h>

// 宏与简单常量
#define MIN(a,b) ((a) < (b) ? (a) : (b))
#define STR(x) #x
const double PI = 3.141592653589793;
enum Color { RED = 1, GREEN, BLUE };
typedef unsigned long ulong;

// 结构体、联合、typedef、位域
typedef struct {
    int id;
    char name[32];
    double scores[3];
} Student;

typedef union {
    int i;
    float f;
    char bytes[4];
} U4;

struct Bits {
    unsigned a:3;
    unsigned b:5;
    unsigned c:8;
};

// 全局、静态、易变变量
static int s_counter = 0;
volatile int v_flag = 0;

// 函数原型
int sum_ints(int a, int b);
double avg_array(const double *arr, size_t n);
void swap_int(int *a, int *b);
char *concat_alloc(const char *a, const char *b); // 返回需 free 的指针
int variadic_sum(int count, ...);
unsigned factorial(unsigned n);
void modify_student(Student *s);
void file_io_demo(void);
void pointers_demo(void);
void arrays_strings_demo(void);
void control_flow_demo(void);
void structs_unions_demo(void);
void memory_demo(void);
void macros_typedefs_demo(void);
void bitwise_demo(void);
void function_pointer_demo(void);
void misc_demo(void);

// 简单函数
int sum_ints(int a, int b) { return a + b; }
double avg_array(const double *arr, size_t n) {
    if (n == 0) return 0.0;
    double s = 0;
    for (size_t i = 0; i < n; ++i) s += arr[i];
    return s / n;
}
void swap_int(int *a, int *b) { int t = *a; *a = *b; *b = t; }
char *concat_alloc(const char *a, const char *b) {
    size_t la = strlen(a), lb = strlen(b);
    char *p = malloc(la + lb + 1);
    if (!p) return NULL;
    memcpy(p, a, la);
    memcpy(p + la, b, lb + 1);
    return p;
}
int variadic_sum(int count, ...) {
    va_list ap;
    va_start(ap, count);
    int s = 0;
    for (int i = 0; i < count; ++i) s += va_arg(ap, int);
    va_end(ap);
    return s;
}
unsigned factorial(unsigned n) {
    return (n <= 1) ? 1u : n * factorial(n - 1);
}
void modify_student(Student *s) {
    s->id += 1;
    s->scores[0] += 1.0;
}

// 主程序：依次调用展示各特性
int main(int argc, char **argv) {
    printf("C 语言综合示例\n\n");

    // 基本类型与运算符
    int a = 10, b = 3;
    printf("a=%d, b=%d, a+b=%d, a/b=%d, a%%b=%d\n", a, b, sum_ints(a, b), a / b, a % b);
    double arrd[] = {1.0, 2.5, 3.5};
    printf("avg=%.2f\n", avg_array(arrd, 3));

    // 控制流
    control_flow_demo();

    // 数组与字符串
    arrays_strings_demo();

    // 指针相关
    pointers_demo();

    // 结构体、联合
    structs_unions_demo();

    // 动态内存与文件 I/O
    memory_demo();
    file_io_demo();

    // 宏、枚举、typedef
    macros_typedefs_demo();

    // 位操作
    bitwise_demo();

    // 函数指针、回调
    function_pointer_demo();

    // 变参与递归
    printf("variadic_sum(1,2,3,4)= %d\n", variadic_sum(4, 1, 2, 3, 4));
    printf("factorial(6)=%u\n", factorial(6));

    // 其他：断言、sizeof、类型转换、volatile/static
    misc_demo();

    // 命令行参数示例
    printf("argc=%d\n", argc);
    for (int i = 0; i < argc; ++i) printf("arg[%d]=%s\n", i, argv[i]);

    return 0;
}

/* 控制流示例 */
void control_flow_demo(void) {
    int x = 5;
    if (x > 0) printf("if: x>0\n");
    else if (x == 0) printf("x==0\n");
    else printf("x<0\n");

    switch (x) {
        case 1: puts("case 1"); break;
        case 5: puts("case 5"); break;
        default: puts("default"); break;
    }

    for (int i = 0; i < 3; ++i) printf("for i=%d\n", i);
    int j = 0;
    while (j < 2) { printf("while j=%d\n", j); ++j; }
    j = 0;
    do { printf("do-while j=%d\n", j); ++j; } while (j < 1);
}

/* 数组与字符串 */
void arrays_strings_demo(void) {
    char s1[64] = "Hello";
    char s2[] = " World";
    char *s3 = concat_alloc(s1, s2);
    if (s3) {
        printf("concat: %s\n", s3);
        free(s3);
    }
    char buf[16];
    snprintf(buf, sizeof(buf), "%s %d", "num", 42);
    printf("snprintf -> %s\n", buf);

    int iarr[5] = {0,1,2,3,4};
    for (size_t i = 0; i < sizeof(iarr)/sizeof(iarr[0]); ++i) printf("iarr[%zu]=%d\n", i, iarr[i]);
}

/* 指针示例 */
void pointers_demo(void) {
    int v = 7;
    int *pv = &v;
    printf("v=%d, *pv=%d\n", v, *pv);
    *pv = 9;
    printf("v changed -> %d\n", v);

    int x = 1, y = 2;
    swap_int(&x, &y);
    printf("swap -> x=%d y=%d\n", x, y);

    // 二级指针
    int *pp = &pv;
    printf("double pointer -> %d\n", **pp);
}

/* 结构体与联合 */
void structs_unions_demo(void) {
    Student s = { .id = 100, .name = "Alice", .scores = {90.0, 85.5, 92.0} };
    modify_student(&s);
    printf("Student id=%d name=%s avg=%.2f\n", s.id, s.name, avg_array(s.scores, 3));

    U4 u; u.f = 1.5f;
    printf("union f=%f i=%d bytes=%02x%02x%02x%02x\n", u.f, u.i,
           (unsigned char)u.bytes[0], (unsigned char)u.bytes[1],
           (unsigned char)u.bytes[2], (unsigned char)u.bytes[3]);

    struct Bits bs = { .a = 3, .b = 17, .c = 255 };
    printf("bits a=%u b=%u c=%u\n", bs.a, bs.b, bs.c);
}

/* 动态内存与文件 I/O */
void memory_demo(void) {
    size_t n = 5;
    int *p = malloc(n * sizeof *p);
    if (!p) { perror("malloc"); return; }
    for (size_t i = 0; i < n; ++i) p[i] = (int)i * 10;
    for (size_t i = 0; i < n; ++i) printf("heap[%zu]=%d\n", i, p[i]);
    free(p);
}

void file_io_demo(void) {
    const char *fname = "demo.txt";
    FILE *f = fopen(fname, "w");
    if (!f) { perror("fopen"); return; }
    fprintf(f, "Hello file %d\n", 123);
    fclose(f);

    char line[128];
    f = fopen(fname, "r");
    if (!f) { perror("fopen r"); return; }
    if (fgets(line, sizeof(line), f)) printf("read: %s", line);
    fclose(f);
}

/* 宏、typedef、枚举 */
void macros_typedefs_demo(void) {
    int m = MIN(5, 9);
    printf("MIN(5,9)=%d PI=%.6f STR(MIN)=%s\n", m, PI, STR(MIN));
    enum Color c = GREEN;
    printf("color=%d typedef ulong=%zu bytes\n", c, sizeof(ulong));
}

/* 位运算 */
void bitwise_demo(void) {
    unsigned x = 0x0F;
    printf("x=0x%X x<<2=0x%X x&0x03=0x%X ~x=0x%X\n", x, x<<2, x & 0x03u, ~x);
    printf("popcount approximation: %d\n", (int)__builtin_popcount(x));
}

/* 函数指针 */
int add_cb(int a, int b) { return a + b; }
void function_pointer_demo(void) {
    int (*cb)(int,int) = add_cb;
    printf("cb(3,4)=%d\n", cb(3,4));

    // qsort 示例
    int arr[] = {4,1,3,2};
    qsort(arr, 4, sizeof(int), (int(*)(const void*,const void*)) (int(*)(const int*,const int*)) [](const int *p,const int *q)->int {
        return (*p) - (*q);
    });
    // 上面用 lambda 风格 cast 为简单示例（在 C 标准中直接使用比较函数指针）
    for (int i = 0; i < 4; ++i) printf("sorted[%d]=%d\n", i, arr[i]);
}

/* 其他示例：断言、sizeof、转换、volatile/static */
void misc_demo(void) {
    assert(sizeof(int) >= 2);
    int i = 65;
    char ch = (char)i;
    printf("cast int->char: %c\n", ch);

    static int calls = 0;
    calls++;
    printf("static calls=%d volatile flag=%d\n", calls, v_flag);
/*
 * Examples:
 *
 * 1) 程序入口示例
 *    int main(void) {
 *        return 0;
 *    }
 *    // 说明：这是程序的入口函数；用于启动程序并返回退出状态；用法：编译并运行该文件作为独立程序。
 *
 * 2) 简单函数示例
 *    int add(int a, int b) { return a + b; }
 *    // 说明：这是一个加法函数；用于计算两个整数的和并返回结果；用法：在代码中调用 add(x, y) 获取和。
 *
 * 3) 结构体示例
 *    typedef struct { int x; int y; } Point;
 *    // 说明：这是一个表示二维坐标点的结构体类型；用于封装 x,y 坐标；用法：Point p = {1,2}; 访问 p.x 或 p.y。
 *
 * 4) 头文件分离示例
 *    /* 在 1.h 中 */
 *    /* #ifndef ONE_H
 *       #define ONE_H
 *       int add(int a, int b);
 *       #endif
 *    */
 *    // 说明：将函数原型放入头文件以便在多个源文件中复用；用法：在 1.c 中包含 "1.h" 并实现 add，在其它文件包含该头文件并调用。
 * 5) 宏定义示例
 *    #define SQUARE(x) ((x)*(x))  
 */
}