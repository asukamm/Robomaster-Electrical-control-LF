#include <stdio.h>
#include <stdint.h>

/* ---------- 第 1 题：LED 结构体 ---------- */

typedef struct {
    uint8_t  id;       /* LED 编号 */
    uint8_t  on;       /* 1 = 亮, 0 = 灭 */
    uint32_t delay_ms; /* 闪烁周期（毫秒） */
} LED;

/* ---------- 第 2 题：模拟 GPIO 的三个类型 ---------- */
typedef enum {
    GPIO_MODE_INPUT     = 0,  /* 输入 */
    GPIO_MODE_OUTPUT_PP = 1,  /* 推挽输出 */
    GPIO_MODE_OUTPUT_OD = 2,  /* 开漏输出 */
} GPIOMode;

typedef enum {
    GPIO_SPEED_LOW  = 0,
    GPIO_SPEED_MED  = 1,
    GPIO_SPEED_HIGH = 2,
} GPIOSpeed;

typedef struct {
    uint16_t  Pin;    /* 引脚位掩码 */
    GPIOMode  Mode;
    GPIOSpeed Speed;
} GPIO_InitTypeDef;

/* ---------- 第 3 题：引脚位掩码宏（每一位代表一个引脚） ---------- */
#define GPIO_PIN_0   ((uint16_t)0x0001)
#define GPIO_PIN_1   ((uint16_t)0x0002)
#define GPIO_PIN_2   ((uint16_t)0x0004)
#define GPIO_PIN_3   ((uint16_t)0x0008)
#define GPIO_PIN_4   ((uint16_t)0x0010)
#define GPIO_PIN_5   ((uint16_t)0x0020)
#define GPIO_PIN_6   ((uint16_t)0x0040)
#define GPIO_PIN_7   ((uint16_t)0x0080)
#define GPIO_PIN_8   ((uint16_t)0x0100)
#define GPIO_PIN_9   ((uint16_t)0x0200)
#define GPIO_PIN_10  ((uint16_t)0x0400)
#define GPIO_PIN_11  ((uint16_t)0x0800)
#define GPIO_PIN_12  ((uint16_t)0x1000)
#define GPIO_PIN_13  ((uint16_t)0x2000)
#define GPIO_PIN_14  ((uint16_t)0x4000)
#define GPIO_PIN_15  ((uint16_t)0x8000)

/* ==========================================================================
 * 第 1 题 · LED 结构体
 * ========================================================================== */
static void q1_led(void)
{
    LED led = { .id = 1, .on = 1, .delay_ms = 500 }; /* 创建并初始化 */
    LED *p = &led;                                   /* 指向该变量的指针 */

    printf("========== 第 1 题 ==========\n");
    printf("初始:   id=%u on=%u delay_ms=%lu\n",
           (unsigned)led.id, (unsigned)led.on, (unsigned long)led.delay_ms);

    /* 用 -> 通过指针修改三个成员 */
    p->id       = 2;
    p->on       = 0;
    p->delay_ms = 1000;

    printf("修改后: id=%u on=%u delay_ms=%lu\n",
           (unsigned)led.id, (unsigned)led.on, (unsigned long)led.delay_ms);
    printf("等价验证: led.id=%u, (*p).id=%u, p->id=%u  （三者相同）\n",
           (unsigned)led.id, (unsigned)(*p).id, (unsigned)p->id);
}

/*
 * 第 1 题简答：
 *   led.id —— 用 . 运算符通过“结构体变量名”直接访问成员，叫直接成员访问。
 *   p->id  —— 用 -> 运算符通过“指向结构体的指针”访问成员，叫间接成员访问；
 *             编译器把 p->id 翻译成 (*p).id，即先解引用拿到结构体，再取成员。
 *   当 p = &led 时，两者访问的是同一块内存里的同一个成员，完全等价、结果相同。
 *   区别只在写法：. 用于变量，-> 用于指针；-> 更简洁，工程里更常用。
 */

/* ==========================================================================
 * 第 2 题 · 传值 vs 传址
 * ========================================================================== */

/* 传值：形参 g 是实参的一份拷贝 */
static void set_speed_by_value(GPIO_InitTypeDef g, GPIOSpeed s)
{
    g.Speed = s; /* 改的是副本，函数返回后副本销毁 */
    (void)g;     /* 副本改完就丢弃，这里读一下只为消除“未使用”警告 */
}

/* 传址：形参 p 保存实参的地址，*p 就是实参本身 */
static void set_speed_by_ptr(GPIO_InitTypeDef *p, GPIOSpeed s)
{
    p->Speed = s; /* 直接写回实参所在的内存 */
}

static void q2_value_vs_pointer(void)
{
    GPIO_InitTypeDef gpio = {
        .Pin   = GPIO_PIN_0,
        .Mode  = GPIO_MODE_OUTPUT_PP,
        .Speed = GPIO_SPEED_LOW, /* 初始 Speed = LOW(0) */
    };

    printf("========== 第 2 题 ==========\n");

    set_speed_by_value(gpio, GPIO_SPEED_HIGH); /* 传值调用 */
    printf("传值调用后: Speed=%d （期望 LOW=0，未被修改）\n", (int)gpio.Speed);

    set_speed_by_ptr(&gpio, GPIO_SPEED_HIGH);  /* 传址调用 */
    printf("传址调用后: Speed=%d （期望 HIGH=2，已修改）\n", (int)gpio.Speed);
}

/*
 * 第 2 题简答：
 *   两次结果不一样，是因为 C 语言的函数参数默认是“值传递”。
 *   1) 传值版：调用 set_speed_by_value(gpio, ...) 时，整个结构体被复制一份给形参 g，
 *      函数里 g.Speed = s 改的是栈上的副本；函数一返回副本就销毁，main 里的 gpio
 *      一个字节都没变，所以 Speed 仍然是 LOW(0)。
 *   2) 传址版：调用 set_speed_by_ptr(&gpio, ...) 时，传进去的是 gpio 的地址，
 *      形参 p 指向 main 里的 gpio 本身；p->Speed = s 就是往 gpio 的内存里写，
 *      函数返回后修改依然有效，所以 Speed 变成 HIGH(2)。
 *   结论：想在被调函数里修改调用者的变量，必须传地址（指针）；传值只能“读”，
 *         不能“改”。另外传值还要整体拷贝结构体，结构体越大，开销越大。
 */

/* ==========================================================================
 * 第 3 题 · GPIO 引脚位掩码
 * ========================================================================== */

/* 是否包含某引脚：pin 是掩码，对应位全为 1 才返回真 */
static int has_pin(const GPIO_InitTypeDef *p, uint16_t pin)
{
    return (p->Pin & pin) == pin;
}

/* 添加引脚：按位或，把 pin 对应的位置 1，不影响其他位 */
static void add_pin(GPIO_InitTypeDef *p, uint16_t pin)
{
    p->Pin |= pin;
}

/* 移除引脚：先取反得到“除了 pin 位全为 1”的掩码，再按位与清 0 */
static void remove_pin(GPIO_InitTypeDef *p, uint16_t pin)
{
    p->Pin &= (uint16_t)~pin;
}

static void q3_pin_mask(void)
{
    GPIO_InitTypeDef gpio = { 0 }; /* 全部清零，Pin 从 0x0000 开始 */

    printf("========== 第 3 题 ==========\n");

    add_pin(&gpio, GPIO_PIN_0);
    add_pin(&gpio, GPIO_PIN_2);
    printf("添加 PIN0、PIN2 后: Pin=0x%04X\n", (unsigned)gpio.Pin);

    printf("是否含 PIN0: %s\n", has_pin(&gpio, GPIO_PIN_0) ? "是" : "否");
    printf("是否含 PIN1: %s\n", has_pin(&gpio, GPIO_PIN_1) ? "是" : "否");

    remove_pin(&gpio, GPIO_PIN_0);
    printf("移除 PIN0 后:      Pin=0x%04X\n", (unsigned)gpio.Pin);
    printf("是否含 PIN0: %s\n", has_pin(&gpio, GPIO_PIN_0) ? "是" : "否");
}

/*
 * 第 3 题简答：
 *   置位用 |=  ：p->Pin |= pin;              把 pin 对应位设为 1，其他位不变。
 *   清位用 &= ~：p->Pin &= (uint16_t)~pin;   把 pin 对应位清 0，其他位不变。
 *   判断用 &  ：(p->Pin & pin) == pin       只有掩码里的位全为 1 才成立。
 *      · 括号不能省：== 的优先级比 & 高，写成 p->Pin & pin == pin 会变成
 *        p->Pin & (pin == pin)，逻辑完全错了。
 *      · 用 == pin 而不是 != 0：当 pin 是 GPIO_PIN_0|GPIO_PIN_1 这种多引脚掩码时，
 *        != 0 表示“含其中任意一个”，== pin 才表示“两个都含”。
 *   掩码的好处：一个 uint16_t 就能同时表示 16 个引脚，GPIO_PIN_0|GPIO_PIN_2 就是
 *   0x0005，HAL 库的 Pin 成员正是这样用的，一次配置多个引脚。
 */

/* ==========================================================================
 * 第 4 题 · 模拟 GPIO_Init
 * ========================================================================== */

/* 把枚举翻译成可读的名字，方便打印 */
static const char *mode_name(GPIOMode m)
{
    switch (m) {
    case GPIO_MODE_INPUT:     return "输入(INPUT)";
    case GPIO_MODE_OUTPUT_PP: return "推挽输出(OUTPUT_PP)";
    case GPIO_MODE_OUTPUT_OD: return "开漏输出(OUTPUT_OD)";
    default:                  return "未知";
    }
}

static const char *speed_name(GPIOSpeed s)
{
    switch (s) {
    case GPIO_SPEED_LOW:  return "低速(LOW)";
    case GPIO_SPEED_MED:  return "中速(MED)";
    case GPIO_SPEED_HIGH: return "高速(HIGH)";
    default:              return "未知";
    }
}

/* 模拟 HAL_GPIO_Init：不碰真寄存器，用 printf 表示“把配置写进寄存器” */
static void GPIO_Init(GPIO_InitTypeDef *init)
{
    printf("  [GPIO_Init] Pin=0x%04X, Mode=%s, Speed=%s\n",
           (unsigned)init->Pin, mode_name(init->Mode), speed_name(init->Speed));
}

static void q4_gpio_init(void)
{
    /* C99 指定成员初始化，只写关心的成员，顺序随意 */
    GPIO_InitTypeDef cfg = {
        .Pin   = GPIO_PIN_0 | GPIO_PIN_1, /* 0x0003 */
        .Mode  = GPIO_MODE_OUTPUT_PP,
        .Speed = GPIO_SPEED_HIGH,
    };
    GPIO_InitTypeDef *p = &cfg;

    printf("========== 第 4 题 ==========\n");

    printf("初始配置:\n");
    GPIO_Init(&cfg); /* 等价于 GPIO_Init(p) */

    /* 通过指针修改配置：Mode 改开漏，Pin 只留 PIN_3 */
    p->Mode = GPIO_MODE_OUTPUT_OD;
    p->Pin  = GPIO_PIN_3;

    printf("修改后配置:\n");
    GPIO_Init(p);
}

/*
 * 第 4 题简答：GPIO_Init 的参数为什么用指针而不是传值？
 *   1) 要能改实参：本例要通过指针把 Mode 改成 OUTPUT_OD、Pin 改成 PIN_3；
 *      若传值，函数改的只是副本，调用者的 cfg 不会变（同第 2 题）。
 *   2) 省时间省空间：传值要把整个结构体拷贝一份，真实 HAL 的结构体成员更多，
 *      而 GPIO 初始化调用频繁；传指针只拷贝一个地址（4/8 字节），开销小得多。
 *   3) 和 HAL 库保持一致：HAL_GPIO_Init(GPIO_TypeDef *GPIOx,
 *      GPIO_InitTypeDef *GPIO_Init) 两个参数都是指针，函数内部按指针读配置、
 *      写寄存器。如果函数只读配置，应写成 const GPIO_InitTypeDef *，
 *      既避免拷贝，又能让编译器阻止误改。
 */

/* ==========================================================================
 * 第 5 题 · 结构体数组 + 指针遍历
 * ========================================================================== */
static void q5_led_array(void)
{
    LED leds[4] = {
        { .id = 1, .on = 1, .delay_ms = 100 },
        { .id = 2, .on = 0, .delay_ms = 200 },
        { .id = 3, .on = 0, .delay_ms = 300 },
        { .id = 4, .on = 0, .delay_ms = 400 },
    };
    const LED *p;
    LED *q;

    printf("========== 第 5 题 ==========\n");

    /* 用指针遍历：p 从 leds 走到 leds + 4（尾后指针，不越界） */
    for (p = leds; p < leds + 4; p++) {
        printf("  LED%u: on=%u delay_ms=%lu\n",
               (unsigned)p->id, (unsigned)p->on, (unsigned long)p->delay_ms);
    }

    /* leds + 2 就是第 3 个元素（下标 2）的地址，等价于 &leds[2] */
    q = leds + 2;
    q->on = 1;
    printf("  打开 3 号灯后: LED%u on=%u\n", (unsigned)q->id, (unsigned)q->on);
}

/*
 * 第 5 题要点：
 *   p = leds 指向第 1 个元素；p++ 每次前进 sizeof(LED) 个字节，正好落到下一个元素；
 *   p < leds + 4 用“尾后指针”控制循环，不会越界；
 *   leds + 2 是第 3 个元素的地址，题目要求只用指针，所以不写 leds[2]。
 */


int main(void)
{
q1_led();
printf("\n");
q2_value_vs_pointer();
printf("\n");
q3_pin_mask();
printf("\n");
q4_gpio_init();
printf("\n");
q5_led_array();

    return 0;
}
