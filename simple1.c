#define GL_SILENCE_DEPRECATION 1 // 消除 macOS 上的 OpenGL/GLUT 弃用警告

// 针对 macOS/Xcode 框架的头文件路径
#include <OpenGL/gl.h>
#include <GLUT/glut.h>

void mydisplay()
{
	// 设置清理窗口的背景色
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT); // 执行清理

	// 使用 GL_QUADS 绘制一个四边形 
	glBegin(GL_QUADS);

	// 1. 左下角: 过渡色 (偏青的蓝色)
	glColor3f(0.0, 0.5, 1.0);
	glVertex3f(-0.5, -0.5, 0.0);

	// 2. 左上角: 亮青色 (截图左上角颜色)
	glColor3f(0.0, 1.0, 1.0);
	glVertex3f(-0.5, 0.5, 0.0);

	// 3. 右上角: 过渡色 (偏洋红的蓝色/紫色)
	glColor3f(0.5, 0.0, 1.0);
	glVertex3f(0.5, 0.5, 0.0);

	// 4. 右下角: 洋红色 (截图右下角颜色)
	glColor3f(1.0, 0.0, 1.0);
	glVertex3f(0.5, -0.5, 0.0);

	glEnd();

	glFlush();
}

// init() 和 main() 函数保持不变。
void init()
{
	// 确保平滑着色模型已设置
	glShadeModel(GL_SMOOTH); // 设置着色模式：平滑着色

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	// 设定正交投影视景体 (left, right, bottom, top, near, far)
	glOrtho(-1.0, 1.0, -1.0, 1.0, -1, 1);

	glClearColor(0.0, 0.0, 0.0, 1.0); // 设置黑色背景
	glColor3f(1.0, 1.0, 1.0);		  // 默认颜色
}

int main2(int argc, char **argv)
{
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
	glutInitWindowSize(500, 500);

	glutCreateWindow("simple1 - Diagonal Gradient");

	init(); // 调用初始化函数

	glutDisplayFunc(mydisplay);

	glutMainLoop();

	return 0;
}