/*
 * double.c
 * This program demonstrates double buffering for
 * flicker-free animation.  The left and middle mouse
 * buttons start and stop the spinning motion of the square.
 *
 * Adaptation for macOS (including M1/M2/M3 chips)
 */
#include <stdio.h>
#include <stdlib.h>
#include <GLUT/glut.h> // 直接使用macOS/Xcode标准的GLUT头文件路径
#include <math.h>

#define DEGREES_TO_RADIANS 3.14159 / 180.0

static GLfloat spin = 0.0;
GLfloat x, y;		  // global variables for callbacks 回调函数参数传递全局变量
int singleb, doubleb; //  窗口标识符不同  ASCII character string for use as window name

void square() // 几何图形，参数控制的变量，图形发生变化
{
	glBegin(GL_QUADS);
	glVertex2f(x, y);
	glVertex2f(-y, x);
	glVertex2f(-x, -y);
	glVertex2f(y, -x);
	glEnd();
}

void displayd()
{
	printf("->display d()\n");

	glClear(GL_COLOR_BUFFER_BIT); // 清空后端缓存

	square(); // 在后端缓存中绘制，不管多复杂多少时间

	glutSwapBuffers(); // 当完成绘制以后，再交换到前端 front and back buffers are swapped
					   // 注释之后，double窗口无显示
}

void displays()
{
	printf("->diplay s()\n");

	glClear(GL_COLOR_BUFFER_BIT);

	square(); // 在前端绘制，复杂图形显示，可能产生不一致问题

	glFlush(); // instant 将GL命令队列中的命令发送给显卡并清空命令队列，发送完立即返回
}

void spinDisplay(void) // 本身产生一套新旋转数据，
					   // 依靠glutPostRedisplay();或者直接显示调用displays(); displayd();  刷新画面
{
	printf("->spinDisplay()160323\n");

	// spin = spin + 0.0750;
	spin = spin + 0.50;
	if (spin > 360.0)
		spin = spin - 360.0;
	x = 25.0 * cos(DEGREES_TO_RADIANS * spin);
	y = 25.0 * sin(DEGREES_TO_RADIANS * spin);

	glutSetWindow(singleb); // 设置标记符为singleb的窗口为当前窗口  singleb窗口初始化标识符
							// 显示回调刷新设置效果
	glutPostRedisplay();	// 可以在一个循环结束时候自动调用，即使没有发生窗口相关消息
	// displays();  // 	可以直接调用  display single;  感觉不到区别

	glutSetWindow(doubleb); // 设置标记符为doubleb的窗口为当前窗口  doubleb窗口初始化标识符
							// 显示回调刷新设置效果
	glutPostRedisplay();	// 可以在一个循环结束时候自动调用，即使没有发生窗口相关消息
							// displayd();   //  	可以直接调用  display double; 感觉不到区别
}

void myinit()
{
	glClearColor(0.0, 0.0, 0.0, 0.0); //
	glColor3f(1.0, 1.0, 1.0);
	glShadeModel(GL_SMOOTH); // GL_SMOOTH  GL_FLAT
}

void mouse(int btn, int state, int x, int y)
{
	printf("->mouse()\n");

	if (btn == GLUT_LEFT_BUTTON && state == GLUT_DOWN) // 左键开始
	{
		printf("->glutIdleFunc(spinDisplay) //左键开始 \n");
		glutIdleFunc(spinDisplay); // 注释一下 看看？ 不会调用spinDisplay，形成动画  不会更新数据
	}

	if (btn == GLUT_MIDDLE_BUTTON && state == GLUT_DOWN) // 中键停止
	// if(btn==GLUT_RIGHT_BUTTON && state==GLUT_DOWN)    //右键停止
	{
		printf("->glutIdleFunc(NULL) //中键停止 \n"); // 向glutIdleFunc传递NULL可禁用其函数回调
		// printf("->glutIdleFunc(NULL) //右键停止 \n");   //向glutIdleFunc传递NULL可禁用其函数回调
		glutIdleFunc(NULL); // 注释一下 看看？不会调glutIdleFunc(NULL)，无法禁止其他函数，无法禁止spinDisplay
							// 向它传递NULL(0),就相当于禁用这个函数。
	}
}

void myReshape(int w, int h)
{
	printf("->myReshape->\n");

	glViewport(0, 0, w, h);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	if (w <= h) // 整个窗口 变窄 w <= h  处理 变窄时候的做法   要分别处理
		// 原型  glOrtho(left, right, bottom, top, near, far),

		glOrtho(-50.0, 50.0, -50.0 * (GLfloat)h / (GLfloat)w, 50.0 * (GLfloat)h / (GLfloat)w, -1.0, 1.0);
	//          左右不变          >1,上下投影变大                >1,上下投影变大
	// 投影时候反向比例，最终结果不变形，如何理解：？
	// 理解方式之一：投影时候，采用窄的视见体，h/w >= 1；然后，在规范化到标准视见体时候，压扁；最后，在屏幕窗口中拉长，最终结果不变形
	// 理解方式之二：投影时候，投影到窄的视见体，h/w >= 1，该   窄的视见体  直接与  窄的窗口对应，最终结果不变形

	// glOrtho (-50.0, 50.0, -50.0, 50.0, -1.0, 1.0);  //投影时候,没有反向比例,缺省 变形  试试看

	// glOrtho (-50.0*(GLfloat)w/(GLfloat)h, 50.0*(GLfloat)w/(GLfloat)h, -50.0,  //等效  看原型glOrtho(left, right, bottom, top, near, far),
	// 50.0, -1.0, 1.0);                                                     //等效

	else																								  // 整个窗口  变宽  w => h  处理 变宽时候的做法  要分别处理
		glOrtho(-50.0 * (GLfloat)w / (GLfloat)h, 50.0 * (GLfloat)w / (GLfloat)h, -50.0, 50.0, -1.0, 1.0); // 投影时候反向比例，最终结果不变形

	// glOrtho (-50.0, 50.0, -50.0, 50.0, -1.0, 1.0);  //投影时候,没有反向比例,缺省 变形  试试看

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
}

/* Main Loop
 * Open window with initial window size, title bar,
 * RGBA display mode, and handle input events.
 */
int main21(int argc, char **argv) // M1/macOS 兼容
{

	// 总的初始化
	glutInit(&argc, argv);

	// 第一个窗口初始化
	glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
	singleb = glutCreateWindow("single buffered"); // 窗口初始化不一样，返回的窗口标识符不同
	myinit();									   // 其余初始化一样
	glutDisplayFunc(displays);					   // 二个窗口的display函数不一样 displays - displayd
	glutReshapeFunc(myReshape);					   // 二个窗口的Reshape函数一样

	glutMouseFunc(mouse); // 鼠标回调一样， 控制是否旋转  有鼠标交互控制 左键启动 动画  //中键停止
						  // glutIdleFunc (spinDisplay);   // 空闲回调  放在 鼠标回调 中  也可以放在鼠标回调外  直接运行不经过鼠标控制

	// 二个窗口分别接受控制，而且可以不一样

	// 第二个窗口初始化
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
	glutInitWindowPosition(500, 0);
	doubleb = glutCreateWindow("double buffered"); // 窗口初始化不一样，返回的窗口标识符不同
	myinit();									   // 其余初始化一样
	glutDisplayFunc(displayd);					   // 二个窗口的display函数不一样  displays - displayd
	glutReshapeFunc(myReshape);					   // 二个窗口的Reshape函数一样

	glutMouseFunc(mouse); // 鼠标回调一样， 控制是否旋转  有鼠标交互控制 左键启动 动画   //中键停止
						  // glutIdleFunc (spinDisplay);   // 空闲回调  放在 鼠标回调 中   也可以放在鼠标回调外   直接运行不经过鼠标控制

	glutMainLoop();
	return 0; // 添加返回语句
}