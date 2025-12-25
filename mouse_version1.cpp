#include <stdio.h>

#include <GLUT/glut.h> // macOS M1 适配：直接引用系统框架路径

#include <stdlib.h>

#define RED 1
#define GREEN 2
#define BLUE 3
#define WHITE 4

float angleX = 0.0;
float angle = 0.0, deltaAngle = 0.01;
float red = 1.0, blue = 1.0, green = 1.0;
float width, height;
int specialKey;

// glutReshapeFunc(changeSize); 函数原型 glutReshapeFunc(void (*func)(int width, int height));
void changeSize(int w, int h)
{

	// Prevent a divide by zero, when window is too short
	// (you cant make a window of zero width).  //防止算法不稳定
	if (h == 0)
		h = 1;

	// we're storing these values for latter use in the
	// mouse motion functions   // 全局变量
	width = w;
	height = h;
	float ratio = 1.0 * w / h; // 注释看看
	// float ratio = 1.0;

	// Reset the coordinate system before modifying
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	// Set the viewport to be the entire window
	glViewport(0, 0, w, h);

	// Set the correct perspective.
	gluPerspective(45, ratio, 1, 1000);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	gluLookAt(0.0, 0.0, 5.0,
			  0.0, 0.0, -1.0,
			  0.0f, 1.0f, 0.0f);
}

//	glutIdleFunc(renderScene); 函数原型 glutIdleFunc(void(*func)(void));
//	glutDisplayFunc(renderScene);  函数原型 glutDisplayFunc(void (*func)(void))
void renderScene(void)
{

	printf("renderScene(void)\n");

	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glPushMatrix();

	glRotatef(angle, 0.0, 1.0, 0.0);
	glRotatef(angleX, 1.0, 0.0, 0.0);
	glColor3f(red, green, blue);

	glBegin(GL_TRIANGLES);
	glVertex3f(-0.5, -0.5, 0.0);
	glVertex3f(0.5, 0.0, 0.0);
	glVertex3f(0.0, 0.5, 0.0);
	glEnd();

	glPopMatrix();

	angle += deltaAngle / 4; // 1/2   1/3   1/4  1/5  改变选择速度

	glutSwapBuffers();

	glutPostRedisplay(); 
}

void processMouse(int button, int state, int x, int y)
{

	// ALT key + Left左(Middel中\Right右) button to change color
	// 改变颜色，第一种方式
	// 左  中  右 ， 键 分别 改变颜色， 红 绿 蓝

	printf("processMouse()\n");

	specialKey = glutGetModifiers();
	// if both a mouse button, and the ALT key, are pressed  then
	if ((state == GLUT_DOWN) && (specialKey == GLUT_ACTIVE_ALT))
	{

		printf("\n (state == GLUT_DOWN) && (specialKey == GLUT_ACTIVE_ALT) \n");

		// set the color to pure red for the left button
		if (button == GLUT_LEFT_BUTTON)
		{
			red = 1.0;
			green = 0.0;
			blue = 0.0; // 改为第一种颜色
		}
		// set the color to pure green for the middle button
		else if (button == GLUT_MIDDLE_BUTTON)
		{
			red = 0.0;
			green = 1.0;
			blue = 0.0; // 改为第二种颜色
		}
		// set the color to pure blue for the right button
		else
		{
			red = 0.0;
			green = 0.0;
			blue = 1.0; // 改为第三种颜色
		}
	}
}

void processMouseActiveMotion(int x, int y)
{

	// ALT key +  position inside the window , setting red , green to be relative to the mouse连续改变
	// 启动要按鼠标键，后面不用
	// 改变颜色，第二种方式  连续改变，颜色不同饱和度 	printf("processMouseActiveMotion\n");

	// the ALT key was used in the previous function
	if (specialKey == GLUT_ACTIVE_ALT)
	{

		printf("\n specialKey == GLUT_ACTIVE_ALT \n");

		// setting red to be relative to the mouse
		// position inside the window
		if (x < 0)
			red = 0.0;
		else if (x > width)
			red = 1.0;
		else
			red = ((float)x) / height; // 根据x参数调整red

		// setting green to be relative to the mouse
		// position inside the window
		if (y < 0)
			green = 0.0;
		else if (y > width)
			green = 1.0;
		else
			green = ((float)y) / height; // 根据y参数调整green

		// removing blue from the color.
		blue = 0.0;
	}
}

void processMousePassiveMotion(int x, int y)
{

	// SHIFT key + Left(Middel\Right) button to change rotation in the X axis  改变旋转角度
	// User must press the SHIFT key to change the
	// rotation in the X axis

	if (specialKey == GLUT_ACTIVE_SHIFT)
	{

		// setting the angle to be relative to the mouse
		// position inside the window

		printf("\n specialKey == GLUT_ACTIVE_SHIFT \n");

		if (x < 0)
			angleX = 0.0;
		else if (x > width)
			angleX = 180.0;
		else
			angleX = 180.0 * ((float)x) / height; // 根据x调整角度
												  // angleX = 180.0 * ((float) y)/height;    // 根据y调整角度
	}
}

void processMouseEntry(int state)
{

	printf("processMouseEntry\n");

	if (state == GLUT_LEFT) // 离开窗口
	{

		printf("state == GLUT_LEFT\n");
		deltaAngle = 0.0;
	}
	else // 进入窗口   GLUT_ENTERED 鼠标进入窗口
	{
		printf("state == GLUT_ENTERED \n");
		deltaAngle = 1.0;
	}
}

void processNormalKeys(unsigned char key, int x, int y)
{

	printf("processNormalKeys()\n");

	// if (key == 27) // 对应ESC键

	if (key == 'Q' | key == 'q')
		exit(0);
}

// 适配 M1/C++ 标准：将 void main 更改为 int main
int main(int argc, char **argv)
{
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DEPTH | GLUT_DOUBLE | GLUT_RGBA);
	glutInitWindowPosition(100, 100);
	glutInitWindowSize(320, 320);
	glutCreateWindow("SnowMen@Lighthouse3D");

	glutDisplayFunc(renderScene);
	glutIdleFunc(renderScene); // renderScene如果没有glutPostRedisplay   注释空闲回调之后，只能通过 缩放窗口 消息刷新
							   // renderScene原来没有glutPostRedisplay

	glutReshapeFunc(changeSize); // 窗口 高度 宽度

	glutKeyboardFunc(processNormalKeys); // key == 'Q' | key == 'q' exit(0) 退出

	// 以下按照次序调用 	specialKey = glutGetModifiers();
	// adding here the mouse processing callbacks
	glutMouseFunc(processMouse);
	// ALT key + Left左(Middel中\Right右) button to change color
	// 改变颜色，第一种方式
	// 左  中  右 ， 键 分别 改变颜色， 红 绿 蓝

	glutMotionFunc(processMouseActiveMotion);
	// ALT key +  position inside the window , setting red , green to be relative to the mouse连续改变
	// 改变颜色，第二种方式  连续改变，颜色不同饱和度

	glutPassiveMotionFunc(processMousePassiveMotion);
	// SHIFT key + Left(Middel\Right) button to change rotation in the X axis  改变旋转角度
	// 启动要按鼠标键，后面不用

	glutEntryFunc(processMouseEntry);

	glutMainLoop();
	return 0; // 适配 M1/C++ 标准：添加返回语句
}