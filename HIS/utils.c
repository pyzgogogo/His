/*
 * 工具函数模块
 */
#include "utils.h"

/*
 * 工具函数实现
 */

/* 安全读取一行输入 */
void safe_input(char *buf, int size)
{
    if (fgets(buf, size, stdin))
        buf[strcspn(buf, "\n")] = '\0';
    else
        buf[0] = '\0';
}

/* 清屏(多系统) */
void clear_screen(void)
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

/* 去掉字符串末尾换行(\r\n) */
void trim_newline(char *s)
{
    if (!s)
        return;
    s[strcspn(s, "\r\n")] = '\0';
}

/* 提示并等待回车 */
void wait_enter(void)
{
    printf("\n按回车键继续...");
    getchar();
}

/* 生成随机盐 */
void generate_salt(unsigned char *salt, int length)
{
    static int seeded = 0;
    if (!seeded)
    {
        srand((unsigned int)time(NULL)); // 仅初始化一次
        seeded = 1;
    }

    for (int i = 0; i < length; i++)
    {
        salt[i] = (unsigned char)(rand() & 0xFF);
    }
}

/* 校验姓名：仅允许汉字（UTF-8常用汉字区） */
int is_all_chinese_utf8(const char *s)
{
    if (!s || *s == '\0')
        return 0;

    const unsigned char *p = (const unsigned char *)s;
    while (*p)
    {
        /* 常见汉字UTF-8三字节：E4~E9 开头 */
        if (p[0] >= 0xE4 && p[0] <= 0xE9)
        {
            if (p[1] >= 0x80 && p[1] <= 0xBF && p[2] >= 0x80 && p[2] <= 0xBF)
            {
                p += 3;
                continue;
            }
        }
        return 0; // 只要出现非汉字就失败
    }
    return 1;
}

/* 校验有效输入 */
int validate_choice(const char *str, int max)
{
    if (!str)
        return 0;
    if (strlen(str) != 1)
        return 0;
    if (str[0] >= '0' && str[0] <= '9')
    {
        int val = str[0] - '0';
        if (val >= 0 && val <= max)
            return 1;
    }
    return 0;
}

/* 将字节数组转为十六进制字符串 */
void bytes_to_hex(const unsigned char *in, int len, char *out)
{
    for (int i = 0; i < len; i++)
        snprintf(out + i * 2, 3, "%02x", in[i]);
    out[len * 2] = '\0';
}

/* 计算字符串显示宽度 */
int str_width(const char *s)
{
    int width = 0;
    while (*s)
    {
        if ((unsigned char)*s < 128)
        {
            width += 1;
            s++;
        }
        else
        {
            width += 2;
            s += 3;
        }
    }
    return width;
}

/* 格式化时间戳为北京时间字符串 */
int format_beijing_time(time_t t, char *buf, size_t buf_size)
{
    if (!buf || buf_size < 20)
        return 0;

    time_t bj = t + 8 * 3600; // UTC+8
    struct tm *ptm = gmtime(&bj);
    if (!ptm)
        return 0;

    strftime(buf, buf_size, "%Y-%m-%d %H:%M:%S", ptm);
    return 1;
}

/* 打印对齐的字符串 */
void print_align(const char *s, int width)
{
    int w = str_width(s);
    printf("%s", s);

    for (int i = w; i < width; i++)
        printf(" ");
}