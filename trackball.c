/* A10 */

/* trackball.c */

/* Rotating cube demo with trackball*/

#include <math.h>
#include <stdlib.h>

#ifdef __APPLE__
// 在 macOS 上使用框架路径
#include <GLUT/glut.h>
#else
// 在 Linux/Windows 上使用标准路径
#include <GL/glut.h>
#endif

// 由于 C++ 默认支持 bool 类型，但为了兼容 C 风格，保留以下定义
// 不过在 C++ 环境下，直接使用 C++ 的 bool 更标准。
#ifndef __cplusplus
#define bool int
#define false 0
#define true 1
#endif

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

int winWidth, winHeight;

float angle = 0.0, axis[3], trans[3];
// C++ 环境下建议使用 C++ 的 bool (std::bool)
bool trackingMouse = false;
bool redrawContinue = false;
bool trackballMove = false;

/*----------------------------------------------------------------------*/
/*
** Draw the cube.
*/
GLfloat vertices[][3] = {
	{-1.0, -1.0, -1.0}, {1.0, -1.0, -1.0}, {1.0, 1.0, -1.0}, {-1.0, 1.0, -1.0}, {-1.0, -1.0, 1.0}, {1.0, -1.0, 1.0}, {1.0, 1.0, 1.0}, {-1.0, 1.0, 1.0}};

GLfloat colors[][3] = {
	{0.0, 0.0, 0.0}, {1.0, 0.0, 0.0}, {1.0, 1.0, 0.0}, {0.0, 1.0, 0.0}, {0.0, 0.0, 1.0}, {1.0, 0.0, 1.0}, {1.0, 1.0, 1.0}, {0.0, 1.0, 1.0}};

void polygon(int a, int b, int c, int d, int face)
{

	/* draw a polygon via list of vertices */

	glBegin(GL_POLYGON);
	glColor3fv(colors[a]);
	glVertex3fv(vertices[a]);
	glColor3fv(colors[b]);
	glVertex3fv(vertices[b]);
	glColor3fv(colors[c]);
	glVertex3fv(vertices[c]);
	glColor3fv(colors[d]);
	glVertex3fv(vertices[d]);
	glEnd();
}

void colorcube(void)
{

	/* map vertices to faces */

	polygon(1, 0, 3, 2, 0);
	polygon(3, 7, 6, 2, 1);
	polygon(7, 3, 0, 4, 2);
	polygon(2, 6, 5, 1, 3);
	polygon(4, 5, 6, 7, 4);
	polygon(5, 4, 0, 1, 5);
}

/*----------------------------------------------------------------------*/
/* ** These functions implement a simple trackball-like motion control.
 */

float lastPos[3] = {0.0F, 0.0F, 0.0F};
int curx, cury;
int startX, startY;

void trackball_ptov(int x, int y, int width, int height, float v[3])
{
	float d, a;

	/* project x,y onto a hemi-sphere centered within width, height */

	// 如下坐标系变换，并实现归一化x，y的范围为（-1,1）
	v[0] = (2.0f * x - width) / width;	 //  x在宽度范围内所占比例
	v[1] = (height - 2.0F * y) / height; //  y在高宽度范围内所占比例

	d = (float)sqrt(v[0] * v[0] + v[1] * v[1]); // 逆向映射

	v[2] = (float)cos((M_PI / 2.0F) * ((d < 1.0F) ? d : 1.0F)); // 一种对应方案，解决了如果点不在半球覆盖范围内的情况
																// 取d  或者 1.0

	a = 1.0F / (float)sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]); // 归一化 因子，向量为单位向量

	v[0] *= a;
	v[1] *= a;
	v[2] *= a;
}

void mouseMotion(int x, int y)
{
	float curPos[3], dx, dy, dz;

	// printf("-> mouseMotion \n");

	trackball_ptov(x, y, winWidth, winHeight, curPos);
	// 根据 当前2D鼠标位置x,y坐标、投影平面范围，计算出当前所对应的球面上3D坐标curPos

	if (trackingMouse) // 如果 跟踪开关 打开
	{
		// 计算差向量
		dx = curPos[0] - lastPos[0];
		dy = curPos[1] - lastPos[1];
		dz = curPos[2] - lastPos[2];
		// 空间位置的差 在三个坐标轴上的投影

		if (dx || dy || dz)
		{ // 三者不能同时为0，否则相当于没动

			// 计算旋转角度的近似，旋转角度与sin角度近似
			angle = 90.0F * sqrt(dx * dx + dy * dy + dz * dz);

			// 计算叉积，得到旋转轴，标准 向量叉积 计算方法
			axis[0] = lastPos[1] * curPos[2] - lastPos[2] * curPos[1];
			axis[1] = lastPos[2] * curPos[0] - lastPos[0] * curPos[2];
			axis[2] = lastPos[0] * curPos[1] - lastPos[1] * curPos[0];

			// 保存新位置坐标
			lastPos[0] = curPos[0];
			lastPos[1] = curPos[1];
			lastPos[2] = curPos[2];
		}
	}
	glutPostRedisplay();
}

void startMotion(int x, int y) // 鼠标的状态 按下  时候调用
{

	// printf("-> startMotion \n");

	trackingMouse = true; // 跟踪开关 打开

	redrawContinue = true;

	startX = x;
	startY = y; // 全局变量
	curx = x;
	cury = y; // 全局变量
	trackball_ptov(x, y, winWidth, winHeight, lastPos);
	// winWidth, winHeight 全局变量

	trackballMove = true;
}

void stopMotion(int x, int y) // 鼠标的状态 释放  时候调用
{

	// printf("-> stopMotion \n");

	trackingMouse = false; // 跟踪开关 关闭
	redrawContinue = false;

	if (startX != x || startY != y) // 如果鼠标发生移动，则后面自动转动
	{
		// printf("-> stopMotion if \n");
		redrawContinue = true; // 自动选择
	}
	else // 如果按下鼠标后没有移动，则停止自动转动
	{
		// printf("-> stopMotion else \n");
		angle = 0.0F;
		redrawContinue = false;
		trackballMove = false;
	}
}

/*----------------------------------------------------------------------*/

void display(void)
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	/* view transform */

	if (trackballMove)
	{
		// 由于 glRotatef 是后乘到当前矩阵上，所以要先旋转，后画立方体
		glRotatef(angle / 100, axis[0], axis[1], axis[2]); // 围绕该轴旋转
	}
	colorcube();

	// 在这里添加一行代码来重置模型视图矩阵，以避免旋转持续累积
	// 这行代码应该放在 glRotatef 之前，但为了不改变原有的 trackball 逻辑，
	// 我们需要在每次绘制前，将旋转变换添加到累积的旋转矩阵中，
	// 原代码的逻辑是依赖于 glRotatef 的连续调用来累积旋转。

	glutSwapBuffers();
}

/*----------------------------------------------------------------------*/

void mouseButton(int button, int state, int x, int y)
{

	// printf("-> mouseButton \n");

	if (button == GLUT_RIGHT_BUTTON)
		exit(0); // 右键退出

	if (button == GLUT_LEFT_BUTTON)
		switch (state)
		{

		case GLUT_DOWN: // 鼠标的状态 按下
		{
			// printf("case GLUT_DOWN \n");
			// y轴反转，因为 GLUT 坐标系原点在左上角
			y = winHeight - y;
			startMotion(x, y);
		}
		break;

		case GLUT_UP: // 鼠标的状态 释放
		{
			// printf("case GLUT_UP \n");
			// y轴反转，因为 GLUT 坐标系原点在左上角
			y = winHeight - y;
			stopMotion(x, y);
		}
		break;
		}
}

void myReshape(int w, int h)
{
	glViewport(0, 0, w, h);
	winWidth = w;  // 取窗口的大小为投影平面大小
	winHeight = h; // 取窗口的大小为投影平面大小
}

void spinCube()
{
	// 如果 redrawContinue 为 true，则持续重绘，实现“惯性”旋转效果
	if (redrawContinue)
		glutPostRedisplay();
}

int main(int argc, char **argv)
{
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
	glutInitWindowSize(500, 500);
	glutCreateWindow("colorcube");
	glutReshapeFunc(myReshape);
	glutDisplayFunc(display);
	glutIdleFunc(spinCube);

	glutMouseFunc(mouseButton);
	glutMotionFunc(mouseMotion);

	glEnable(GL_DEPTH_TEST);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	// 使用正投影，范围是 [-2.0, 2.0]
	glOrtho(-2.0, 2.0, -2.0, 2.0, -2.0, 2.0);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity(); // 确保模型视图矩阵初始化

	glutMainLoop();

	return 0;
}