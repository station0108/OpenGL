/* A1 Sierpinski Gasket Program - 适用于 macOS/M1 */

#define GL_SILENCE_DEPRECATION 1 // 消除 macOS 上的 OpenGL/GLUT 弃用警告

// 针对 macOS/Xcode 框架的头文件路径
#include <OpenGL/gl.h>
#include <GLUT/glut.h>
#include <stdlib.h> // 用于 rand() 函数

/* 定义三角形的三个顶点 */
GLfloat vertices[3][2] = {{0.0, 0.0}, {25.0, 50.0}, {50.0, 0.0}};

void display()
{
    GLfloat p[2] = {7.5, 5.0}; /* 初始点 (一个随机点) */
    int j, k;

    // 设置背景为白色
    glClear(GL_COLOR_BUFFER_BIT);

    // 设置绘制颜色为红色
    glColor3f(1.0, 0.0, 0.0);

    /* 使用立即模式，绘制 50000 个新的点 */
    glBegin(GL_POINTS);

    for (k = 0; k < 50000; k++)
    {
        j = rand() % 3; /* 随机选择一个顶点 (0, 1, 或 2) */

        /* 计算所选顶点和旧点之间的中点 */
        p[0] = (p[0] + vertices[j][0]) / 2.0;
        p[1] = (p[1] + vertices[j][1]) / 2.0;

        /* 绘制新的点 */
        glVertex2fv(p);
    }
    glEnd();

    glFlush(); /* 清空缓冲区 */
}

void myinit()
{
    /* 设置属性 */
    glClearColor(1.0, 1.0, 1.0, 1.0); /* 白色背景 */
    glColor3f(1.0, 0.0, 0.0);         /* 绘制红色 */

    /* 设置观察 */
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    // 设定 50x50 的 2D 投影平面空间
    glOrtho(0.0, 50.0, 0.0, 50.0, -1.0, 1.0);
}

// 更改 main 函数签名以适应标准 C 语言
int main3(int argc, char **argv)
{
    // GLUT 初始化
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(0, 0);

    glutCreateWindow("Sierpinski Gasket on Mac M1");

    myinit(); // 调用初始化函数

    glutDisplayFunc(display);

    glutMainLoop();

    return 0;
}