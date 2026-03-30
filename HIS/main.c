/*
 * 主函数
 */
#include "menu.h"

int main(void)
{
    session_clear(); // 确保会话状态初始为未登录
    login_menu();
    return 0;
}

/*
 * 编译命令：gcc main.c menu.c sha256.c auth.c patient.c doctor.c department.c registration.c visit.c exam.c ward.c bed.c hospitalization.c drug.c prescription.c utils.c session.c config.c -o test
 */