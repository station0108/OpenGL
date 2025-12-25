/*
 * double.c (Mac M1 Adapted)
 */
#ifdef __APPLE__
#include <GLUT/glut.h> // macOS 使用 GLUT framework
#else
#endif

#include <stdlib.h>
#include <stdio.h> // 添加: 必须包含 stdio.h 才能使用 printf

static GLfloat spin = 0.0; // 全局参数

void display(void)
{
   glClear(GL_COLOR_BUFFER_BIT); // 清除颜色缓存

   glPushMatrix(); // 矩阵处理流程

   glRotatef(spin, 0.0, 0.0, 1.0); // void glRotatef(GLfloat angle, GLfloat x, GLfloat y, GLfloat z)

   glColor3f(0.0, 1.0, 1.0);          // 青色（原来为洋红色）
   glRectf(-35.0, -35.0, 35.0, 35.0); // 更大的矩形（原来为 25x25）

   glPopMatrix(); // 矩阵处理流程

   glutSwapBuffers(); // 双缓存交换
}

void spinDisplay(void) // 空闲回调函数
{
   spin = spin + 0.15; // 更快的旋转速度（原来为 0.05）
   if (spin > 360.0)
      spin = spin - 360.0;
   glutPostRedisplay();
}

void init(void)
{
   glClearColor(0.1, 0.1, 0.3, 0.0); // 深蓝色背景（原来为黑色）
   glShadeModel(GL_FLAT);
}

void reshape(int w, int h)
{
   glViewport(0, 0, (GLsizei)w, (GLsizei)h);

   glMatrixMode(GL_PROJECTION);
   glLoadIdentity();
   glOrtho(-50.0, 50.0, -50.0, 50.0, -1.0, 1.0);

   glMatrixMode(GL_MODELVIEW);
   glLoadIdentity();
}

void mouse(int button, int state, int x, int y)
{
   switch (button)
   {
   case GLUT_LEFT_BUTTON:
      if (state == GLUT_DOWN)
      { // 左键消息
         printf("->mouse-> LEFT_BUTTON \n");
         glutIdleFunc(spinDisplay); // 左键开始启动
      }
      break;
   case GLUT_MIDDLE_BUTTON:
      if (state == GLUT_DOWN)
      { // 中键键消息
         printf("->mouse-> MIDDLE_BUTTON \n");
         // 原代码这里写的是启动 spinDisplay，如果是想停止，应该传 NULL
         // 这里保留你原代码的逻辑：
         glutIdleFunc(spinDisplay);
      }
      break;

   case GLUT_RIGHT_BUTTON:
      if (state == GLUT_DOWN)
      { // 右键消息
         printf("->mouse-> RIGHT_BUTTON \n");
         glutIdleFunc(NULL); // 停止动画
      }
      break;

   default:
      break;
   }
}

int main(int argc, char **argv)
{
   glutInit(&argc, argv);
   glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
   glutInitWindowSize(400, 400); // 更大的窗口（原来为 250x250）
   glutInitWindowPosition(100, 100);
   glutCreateWindow(argv[0]);

   init();

   glutDisplayFunc(display);
   glutReshapeFunc(reshape);
   glutMouseFunc(mouse);

   glutMainLoop();

   return 0;
}