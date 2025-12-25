#include <OpenGL/gl.h> // 替换 <GL/gl.h>
#include <GLUT/glut.h> // 替换 <GL/glut.h> (使用 macOS 内置的 GLUT 框架)
#include <iostream>
#include "CircleCylinder.h" 
using namespace std;

// this is a simple example of a 3D interactive program

float rx, ry, rw, rh;

int winWid, winHeight;

void redraw(void)
{
	int i;

	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	// here is the floor  画地板 包括 先要设置变换矩阵
	glColor3f(0.6f, 0.6f, 0.0f);

	glPushMatrix();						// 开始 设置变换矩阵
	glTranslatef(0.0f, -10.0f, -10.0f); // 交换次序看看  1   对应ppt上的效果
	glRotatef(90.0f, 1.0f, 0.0f, 0.0f); // 交换次序看看  2   对应ppt上的效果
										// 交互之后，地板位置变化不同

	// 给出地板的几何信息
	for (i = 0; i < 8; ++i)												 // i<8  i<2 i<5 试试 地板的几何形状不同  把这4行注释掉，看不到地板
	{																	 // 把这4行注释掉，看不到地板
		glRectf(-10.0f, float(i) * 2.0f, 10.0f, float(i) * 2.0f + 1.0f); // 把这4行注释掉，看不到地板
	} // 把这4行注释掉，看不到地板

	glEnable(GL_COLOR_MATERIAL);
	glEnable(GL_NORMALIZE);

	glPopMatrix(); // 设置变换矩阵 的  结束   恢复原来的变换矩阵 以上变换仅仅对本模块几何对象有作用域

	////////////////////////////////////////////////////////////////////////////
	// the ball  画球，包括先要设置变换矩阵
	glEnable(GL_LIGHTING); // 打开光照
	glEnable(GL_LIGHT0);   // 打开光源 0，这2行注释掉，就没有光源0的光照效果，注意看阴影

	////////////////////////////////////////////////////////////////////////////
	glPushMatrix();					 // 开始 设置变换矩阵
	glTranslatef(5.0, 5.0, -0.150f); // 1 调整次序  //5.0,5.0,-0.150f
	glScalef(3.0, 3.0, 3.0);		 // 2 调整次序  视点之外  看不到  // 3.0,3.0,3.0

	glutSolidSphere(1.0, 10, 10); // 注释掉 看不到球面

	glPopMatrix(); // 结束 设置变换矩阵     恢复原来的变换矩阵   以上变换仅仅对本模块几何对象有作用域

	//////////////////////////////////////////////////////////////////////////

	// 下面为 几何变换的 嵌套调用

	glColor3f(0.0, 0.5, 0.5);

	glPushMatrix(); // 整体开始 设置变换矩阵  为下面 torso  和   head  躯干   头  做准备

	glTranslatef(0.0, -3.0, -3.0); // 交换次序看看  1
	glRotatef(rx, 0.0, 1.0, 0.0);  // 交换次序看看  2     拖动参数，围绕y轴
	glRotatef(ry, 1.0, 0.0, 0.0);  // 交换次序看看  3       拖动参数，围绕x轴

	//  1 2 3  拖动鼠标效果, 围绕 脚/步 旋转
	//  2 3 1   拖动鼠标效果

	///////// the torso  躯干  躯干局部变形 开始
	glPushMatrix();
	glScalef(2.5, 5.0, 1.0);	 // 交换次序看看  1     躯干 头 分离效果
	glTranslatef(0.0, 0.5, 0.0); // 交换次序看看  2     躯干 头 分离效果

	glutSolidCube(1.0); // 注释看看  看不到 torso 躯干
						//  原始SolidCube几何体是立方体，所以需要在局部变形为长方体，成为躯干
						//  局部变形，为上面的 比例变换
						//  同时要平移变换，和头部结合在一起，为上面的移动变换
	glPopMatrix();
	//////// 躯干局部变形 结束  恢复

	// the head  头

	glTranslatef(0.0, 6.0, 0.0);  // 交换次序看看  1  反倒过来
	glutSolidSphere(1.0, 12, 12); // 交换次序看看  2  反倒过来  //注释看看  看不到 头 head

	glPopMatrix(); // 整体结束 设置变换矩阵 恢复原来的矩阵

	glDisable(GL_LIGHTING);
	glutSwapBuffers();
}

void mousebutton(int button, int state, int x, int y) // 离散 点击按下若干位置  更新若干位置转动量

// 仅仅 通过交互 改变 位置参数 ，还需要 空闲回调 来自动重新绘制

// 也可主动 关闭/打开 窗口 来 重新绘制

{

	cerr << " mousebutton --- glutMouseFunc( mousebutton) \n  // 离散 点击按下若干位置  更新若干位置转动量  \n";

	if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) // 完全靠 左button down时候的位置 转动
	{
		rx = float(x);
		ry = float(winHeight - y); // 注释之后 ，不影响，因为下面的 移动mouse包括任意位置
	}
}

void motion(int x, int y) // 连续 按下移动一系列位置  更新连续位置转动量
// called when a mouse is in motion with a button down
{
	cerr << "motion --- glutMotionFunc( motion) \n // 连续 按下移动一系列位置  更新连续位置转动量 \n";

	rx = float(x);
	ry = float(winHeight - y);
	// 全局变量，分别为围绕2个坐标轴选择的转动量
	// 注释之后 ，转动不连续，只能离散的转动
	// 按下任何一个button，连续 转动
}

void keyboard(unsigned char key, int x, int y) // x and y give the mouse pos
{

	cerr << " keyboard --- glutKeyboardFunc(keyboard)\n";

	cerr << "Key " << key << " int " << int(key);

	cerr << "    X " << x << "    Y " << y << "\n";
}

void initialize()
{
	winWid = 500;
	winHeight = 500;

	glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE | GLUT_DEPTH);
	glutCreateWindow("3D example");
	glutPositionWindow(200, 100);
	glutReshapeWindow(winWid, winHeight);

	float light_position[] = {-10.0, 20.0, 20.0, 1.0};
	glLightfv(GL_LIGHT0, GL_POSITION, light_position);

	glClearColor(0.5, 0.5, 0.5, 1.0);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glFrustum(-10.0, 10.0, -10.0, 10.0, 20.0, 2000.0);
	// now move the origin back behind the near clipping plane
	glTranslatef(0.0, 0.0, -25.0);
	glMatrixMode(GL_MODELVIEW);
	;
	glLoadIdentity();

	glEnable(GL_DEPTH_TEST);
}

void reshape(int w, int h)
{
	winWid = w, winHeight = h;
	glViewport(0, 0, winWid, winHeight);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glFrustum(-10.0, 10.0, -10.0, 10.0, 20.0, 2000.0); //  看地板的效果
	glTranslatef(0.0, 0.0, -25.0);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
}

int main(int argc, char *argv[])
{
	cerr << "hello world 20160405 \n";

	glutInit(&argc, argv);
	initialize();

	glutDisplayFunc(redraw); // 需要 窗口发送变化，例如移动、重新露出，时候，才更新内容

	glutReshapeFunc(reshape); // 需要 窗口大小变化时候，才更新内容

	glutIdleFunc(redraw); // 1 注释之后，没有运动效果 ，需要用户 主动 关闭/打开 窗口 来重重新绘制
						  // 2 解除注释一下，看看效果，空闲回调，不用更新窗口，也能更新对象动画
						  //   每一个消息循环，主动刷新一次流水线上数据，重新绘制一次

	glutMouseFunc(mousebutton); // 离散 点击按下若干位置  更新若干位置转动量
	// void glutMouseFunc(void(*func)(int button,int state,int x,int y));
	// 相比下一个mouse回调函数，，每个点击，需要判断，多了一个判断
	// 用来处理鼠标左右键和中键摁下的事件。

	glutKeyboardFunc(keyboard);
	// void glutKeyboardFunc(void(*func)(unsigned char key,int x,int y));
	// 这个函数可以用来处理键盘上可以用ascii码表示的键按下的事件，
	// key就是这个键ascii码，
	// x和y则是键摁下时鼠标相对于窗口左上角的位置。

	glutMotionFunc(motion); // 连续 按下移动一系列位置  更新连续位置转动量
	// void glutMotionFunc(void (*func)(int x, int y));  x,y:鼠标按下式,光标相对于窗口左上角的位置,以像素为单位
	// 当鼠标在窗口中按下并移动时，开始连续，call调用glutMotionFunc注册的回调函数motion

	glutMainLoop();
	return 0;
}