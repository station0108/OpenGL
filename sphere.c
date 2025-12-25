/* ?? Mac M1 ??? */

// 1. ?? OpenGL ????
#define GL_SILENCE_DEPRECATION

// 2. ?? macOS ???????
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <math.h>
#include <stdlib.h>

// 3. ?? Windows ??????? pragma
// #include <windows.h>  <- ??
// #include <GL/glaux.h> <- ?? (macOS ?????)
// #pragma comment...    <- ??

#ifndef M_PI
#define M_PI 3.1415926
#endif

float c = M_PI / 180.0;

/* ????????????? */
void MySphere()
{
	int phi;
	float phir;
	// float phir20; // ???????????
	int theta;
	float thetar;
	float x, y, z;

	// 纬线：步长改为 15（原来为 20，线条更密集）
	for (phi = -80; phi <= 80; phi += 15)
	{
		phir = c * phi;
		glBegin(GL_LINE_LOOP);
		for (theta = -180; theta <= 180; theta += 2)
		{
			thetar = c * theta;
			x = sin(thetar) * cos(phir);
			y = cos(thetar) * cos(phir);
			z = sin(phir);
			glVertex3d(x, y, z);
		}
		glEnd();
	}

	// 经线：步长改为 15（原来为 20，线条更密集）
	for (theta = 0; theta <= 180; theta += 15)
	{
		thetar = c * theta;
		glBegin(GL_LINE_LOOP);
		for (phi = -180; phi <= 180; phi += 2)
		{
			phir = c * phi;
			x = sin(thetar) * cos(phir);
			y = cos(thetar) * cos(phir);
			z = sin(phir);
			glVertex3d(x, y, z);
		}
		glEnd();
	}
}

void mydisplay(void)
{
	// ??????
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT);

	// 4. ????????
	// ?????????????????????
	glLoadIdentity();

	// 旋转角度改为 45 度（原来为 20 度）
	glRotatef(45, 0.0, 1.0, 0.0);

	// 自定义球体线条颜色改为青色（原来为白色）
	glColor3f(0.0, 1.0, 1.0);

	// ???????????
	MySphere();

	// 5. ?? auxWireSphere
	// ??? auxWireSphere(0.9) ? glaux ?????????
	// ?? GLUT ???? glutWireSphere ???
	// ??????? 0.9?????? 16?????? 16
	glColor3f(0.0, 1.0, 0.0);	 // 球体颜色改为绿色（原来为红色）
	glutWireSphere(0.9, 24, 24); // 球体更大(0.9→1.1)且更精细(16→24)

	glFlush();
}

int main(int argc, char **argv)
{
	// 6. ???? GLUT ???
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
	glutInitWindowSize(500, 500); // ??????????

	glutCreateWindow("simple");
	glutDisplayFunc(mydisplay);
	glutMainLoop();

	return 0;
}