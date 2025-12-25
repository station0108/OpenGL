/* A3 ??  tetra.c  */

/* Recursive subdivision of tetrahedron to form  3D Sierpinski gasket */

// ADDED: 消除 macOS 上的 OpenGL/GLUT 弃用警告
#define GL_SILENCE_DEPRECATION 1

#include <stdlib.h>

// RETAINED: 使用 macOS 兼容的头文件路径
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#endif

typedef float point[3];

/* initial tetrahedron */

point v[] = {{0.0, 0.0, 1.0}, {0.0, 0.942809, -0.33333}, {-0.816497, -0.471405, -0.333333}, {0.816497, -0.471405, -0.333333}};

static GLfloat theta[] = {0.0, 0.0, 0.0};
int n; // 递归层次

void triangle(point a, point b, point c)
{
    glBegin(GL_POLYGON);
    glNormal3fv(a); // 3D 绘制时需要法线

    glVertex3fv(a);
    glVertex3fv(b);
    glVertex3fv(c);

    glEnd();
}

void divide_triangle(point a, point b, point c, int m)
{
    point v1, v2, v3;
    int j;
    if (m > 0)
    {
        for (j = 0; j < 3; j++)
            v1[j] = (a[j] + b[j]) / 2;
        for (j = 0; j < 3; j++)
            v2[j] = (a[j] + c[j]) / 2;
        for (j = 0; j < 3; j++)
            v3[j] = (b[j] + c[j]) / 2;

        // 3D 分形递归：只绘制外侧的三个子三角形（即镂空中间的四面体）
        divide_triangle(a, v1, v2, m - 1);
        divide_triangle(c, v2, v3, m - 1);
        divide_triangle(b, v3, v1, m - 1);
    }
    else
        (triangle(a, b, c));
}

void tetrahedron(int m)
{
    /* 对四面体的四个面应用三角形细分 */

    glColor3f(1.0, 0.0, 0.0); // 红
    divide_triangle(v[0], v[1], v[2], m);

    glColor3f(0.0, 1.0, 0.0); // 绿
    divide_triangle(v[3], v[2], v[1], m);

    glColor3f(0.0, 0.0, 1.0); // 蓝
    divide_triangle(v[0], v[3], v[1], m);

    glColor3f(1.0, 1.0, 0.0); // 黄
    divide_triangle(v[0], v[2], v[3], m);
}

void display(void)
{
    glMatrixMode(GL_MODELVIEW);
    // 清理颜色缓冲区和深度缓冲区 (GL_DEPTH_BUFFER_BIT)
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glLoadIdentity();
    tetrahedron(n);
    glFlush();
}

void myReshape(int w, int h)
{
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    if (w <= h)
        glOrtho(-2.0, 2.0, -2.0 * (GLfloat)h / (GLfloat)w,
                2.0 * (GLfloat)h / (GLfloat)w, -10.0, 10.0);
    else
        glOrtho(-2.0 * (GLfloat)w / (GLfloat)h,
                2.0 * (GLfloat)w / (GLfloat)h, -2.0, 2.0, -10.0, 10.0);

    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char **argv)
{
    n = 5; // 默认递归的次数（建议范围：3-6，数值越大细节越多但性能越慢）
    glutInit(&argc, argv);

    // 关键：启用 GLUT_DEPTH 深度缓冲
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB | GLUT_DEPTH);

    glutInitWindowSize(500, 500);
    glutCreateWindow("3D Gasket");
    glutReshapeFunc(myReshape);
    glutDisplayFunc(display);

    // 关键：启用深度测试 (解决 3D 遮挡问题)
    glEnable(GL_DEPTH_TEST);

    glClearColor(1.0, 1.0, 1.0, 1.0); // 背景色，白色

    glutMainLoop();

    return 0;
}