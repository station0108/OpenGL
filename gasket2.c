/* A2 recursive generation of Sierpinski gasket */
/* recursive subdivision of triangle to form Sierpinski gasket */
/* number of recursive steps given on command line */

/* gasket2.c */

#define GL_SILENCE_DEPRECATION 1 // ADDED: 消除 macOS 上的 OpenGL/GLUT 弃用警告

#include <stdio.h>
#include <stdlib.h>

// 保留 Mac 兼容的头文件路径
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif


/* initial triangle */

GLfloat v[3][2] = {{-1.0, -0.58}, {1.0, -0.58}, {0.0, 1.15}};

int n; // 全局变量  递归层次

void triangle(GLfloat *a, GLfloat *b, GLfloat *c)
{
    glVertex2fv(a);
    glVertex2fv(b);
    glVertex2fv(c);
}

void divide_triangle(GLfloat *a, GLfloat *b, GLfloat *c, int m)
{

    /* triangle subdivision using vertex numbers */

    GLfloat v0[2], v1[2], v2[2];

    int j;
    if (m > 0)
    {
        for (j = 0; j < 2; j++)
            v0[j] = (a[j] + b[j]) / 2;
        for (j = 0; j < 2; j++)
            v1[j] = (a[j] + c[j]) / 2;
        for (j = 0; j < 2; j++)
            v2[j] = (b[j] + c[j]) / 2;

        divide_triangle(a, v0, v1, m - 1);
        divide_triangle(c, v1, v2, m - 1);
        divide_triangle(b, v2, v0, m - 1);
    }
    else
        triangle(a, b, c); /* draw triangle at end of recursion */
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    glBegin(GL_TRIANGLES);

    divide_triangle(v[0], v[1], v[2], n);

    glEnd();
    glFlush();
}

void myinit()
{
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    // gluOrtho2D 已被弃用，但在 Mac 上仍能工作，保留它。
    // gluOrtho2D(left, right, bottom, top)
    gluOrtho2D(-2.0, 2.0, -2.0, 2.0);
    glMatrixMode(GL_MODELVIEW);
    glClearColor(1.0, 1.0, 1.0, 1.0); // 背景白色
    glColor3f(0.0, 0.0, 0.0);         // 前景黑色（注意：display 函数会覆盖此颜色）
}

int main4(int argc, char **argv)
{
    // C 标准代码，无需修改
    if (argc < 2)
    {
        printf("Please input number of subdivision steps(less than 16) \"n\" \n Or Re-run again and Type number \"n\" following after Program name:\n");
        scanf("%d", &n);
    }
    else
    {
        n = atoi(argv[1]);
    }

    if (n > 16)
    {
        printf("The number of dividing \"n\" less than 16 is preferred for illustrating! \n");
        exit(-1);
    }

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Sierpinski Gasket");
    glutDisplayFunc(display);
    myinit();
    glutMainLoop();

    return 0; // 确保 main 函数有返回值
}