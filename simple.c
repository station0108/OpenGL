// simple.c - 适用于 macOS
#define GL_SILENCE_DEPRECATION 1 // 静音 OpenGL 弃用警告

#include <OpenGL/gl.h> // macOS OpenGL 核心头文件
#include <GLUT/glut.h> // macOS GLUT 头文件

void mydisplay()
{
	glClear(GL_COLOR_BUFFER_BIT);

	// 设置绘制颜色为红色
	glColor3f(0.0f, 1.0f, 1.0f);

	glBegin(GL_POLYGON);
	glVertex2f(-0.5, -0.5);
	glVertex2f(-0.5, 0.5);
	glVertex2f(0.5, 0.5);
	glVertex2f(0.5, -0.5);
	glEnd();           

	glFlush();
}

int main1(int argc, char **argv)
{
	// 初始化 GLUT，这是必须的第一步
	glutInit(&argc, argv);
	// 设置显示模式：单缓冲和 RGB 颜色
	glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
	// 设置窗口初始大小
	glutInitWindowSize(400, 400);

	glutCreateWindow("simple");

	glutDisplayFunc(mydisplay);

	glutMainLoop();

	return 0;
}