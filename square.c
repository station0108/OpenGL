/* 适配 Mac M1/macOS 的版本
   主要修改：
   1. 添加 GL_SILENCE_DEPRECATION 以屏蔽 macOS 的弃用警告
   2. 修正了 glutDisplayFunc 的参数错误
   3. 清理了头文件引用逻辑
*/

// 在包含任何 OpenGL 头文件之前定义此宏，屏蔽 macOS 上的警告
#define GL_SILENCE_DEPRECATION

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <stdlib.h>
#include <stdio.h> // 引入 printf 需要的头文件

/* globals */

GLsizei wh = 500, ww = 500; /* initial window size */
GLfloat size = 30.0;		/* half side length of square（原来为 16.0，现在更大） */

/* 绘图函数
   注意：这个函数设计为响应鼠标事件，它需要 x,y 坐标
*/
void drawSquare(int x, int y)
{
	// 只有在鼠标点击时才打印，避免刷屏
	printf("drawSquare() x %d  y %d \n", x, y);

	y = wh - y; // 坐标转换：屏幕坐标(左上角为0,0) -> OpenGL坐标(左下角为0,0)

	// 随机产生更鲜艳的颜色（限制在较高亮度范围，避免过暗）
	glColor3ub((char)(128 + rand() % 128), (char)(128 + rand() % 128), (char)(128 + rand() % 128));

	glBegin(GL_POLYGON);
	glVertex2f(x + size, y + size);
	glVertex2f(x - size, y + size);
	glVertex2f(x - size, y - size);
	glVertex2f(x + size, y - size);
	glEnd();

	glFlush(); // 强制刷新缓冲，让方块立即显示
}

/* 窗口大小改变时的回调 */
void myReshape(GLsizei w, GLsizei h)
{
	/* adjust clipping box */
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	// 设置正交投影，坐标系范围即为窗口大小
	glOrtho(0.0, (GLdouble)w, 0.0, (GLdouble)h, -1.0, 1.0);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	/* adjust viewport and clear */
	glViewport(0, 0, w, h);

	// 注意：在单缓冲模式下，reshape 通常会清空屏幕。
	// 如果你想保留之前的画图痕迹，这里实际上会清除掉它们。
	// 但为了保持窗口调整逻辑正确，我们保留清屏操作。
	glClearColor(0.0, 0.0, 0.0, 1.0);
	glClear(GL_COLOR_BUFFER_BIT);
	glFlush();

	/* set global size for use by drawing routine */
	ww = w;
	wh = h;
}

/* 初始化设置 */
void myinit(void)
{
	glViewport(0, 0, ww, wh);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(0.0, (GLdouble)ww, 0.0, (GLdouble)wh, -1.0, 1.0);

	glClearColor(0.0, 0.0, 0.0, 1.0);
	glClear(GL_COLOR_BUFFER_BIT);
	glFlush();
}

/* 鼠标回调函数 */
void mouse(int btn, int state, int x, int y)
{
	if (btn == GLUT_RIGHT_BUTTON && state == GLUT_DOWN)
		exit(0);

	if (btn == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
		drawSquare(x, y);
}

void mouse1(int btn, int state, int x, int y)
{
	if (btn == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
		drawSquare(x, y);
}

/* 显示回调函数
   这是必须修复的地方：原代码把 drawSquare(int, int) 传给了 glutDisplayFunc。
   但 glutDisplayFunc 需要一个 void func(void) 类型的函数。
   传错参数会导致栈内存错误或崩溃。
*/
void display(void)
{
	// 因为我们是根据鼠标点击画图（类似画板），而不是每帧重绘场景，
	// 所以这里可以是空的，或者只做初始化清屏。
	// 如果在这里清屏，每次窗口被遮挡重绘时，之前的方块会消失。
	// glClear(GL_COLOR_BUFFER_BIT); // 暂时注释掉，以免重绘时清空画板
	// glFlush();
}

int main(int argc, char **argv)
{
	glutInit(&argc, argv);
	// 使用单缓冲 (GLUT_SINGLE) 和 RGB 颜色模式
	glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);

	// 显式设置窗口大小，避免默认值在不同系统上不一致
	glutInitWindowSize(500, 500);
	glutInitWindowPosition(200, 200); // 窗口位置调整（原来为 100, 100）

	glutCreateWindow("square");

	myinit();

	glutReshapeFunc(myReshape);

	// 注册鼠标点击回调
	glutMouseFunc(mouse1);

	// 如果想要拖拽画图，可以取消下面的注释：
	// glutMotionFunc(drawSquare); // 鼠标按下并移动
	// glutPassiveMotionFunc(drawSquare); // 鼠标不按只移动

	// 修正：使用签名为 void func(void) 的 display 函数
	glutDisplayFunc(display);

	glutMainLoop();

	return 0;
}