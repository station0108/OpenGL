/* A7     */
/* pick.c - 适配 Mac M1 版本 */

// 1. 屏蔽 macOS 的 OpenGL 废弃警告
#define GL_SILENCE_DEPRECATION

#include <stdlib.h>
#include <stdio.h>

// 2. 引入 macOS 正确的头文件
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

void init()
{
   glClearColor(0.0, 0.0, 0.0, 0.0);
}

void drawObjects(GLenum mode)
{
   // Render scene with user-defined identifiers
   if (mode == GL_SELECT)
      glLoadName(1);
   glColor3f(1.0, 0.0, 0.0); // 红色矩形 ID = 1
   glRectf(-0.5, -0.5, 1.0, 1.0);

   // Render scene with user-defined identifiers
   if (mode == GL_SELECT)
      glLoadName(2);
   glColor3f(0.0, 0.0, 1.0); // 蓝色矩形 ID = 2
   glRectf(-1.0, -1.0, 0.5, 0.5);
}

void display() // 正常绘制模式下，显示回调
{
   glClear(GL_COLOR_BUFFER_BIT);
   // 注释掉矩形显示，但保留选择功能
   // drawObjects(GL_RENDER); // GL_RENDER 参数下，正常绘制
   glFlush();
}

/* processHits prints out the contents of the
 * selection array
 */
void processHits(GLint hits, GLuint buffer[])
{
   unsigned int i, j;
   GLuint names, *ptr; // 指针变量ptr，用来存放一段内存的首地址

   printf("hits = %d\n", hits); // 击中的数量

   ptr = (GLuint *)buffer; // 指针变量ptr存放buffer的首地址

   for (i = 0; i < hits; i++)
   {                /* for each hit  */
      names = *ptr; // 取ptr地址中存放的值 (名字栈中名字的数量)

      printf("names = %d\n", names);
      // ptr[1] 是 zMin, ptr[2] 是 zMax (深度信息)，我们这里跳过它们
      // 所以 +3 跳过 (num_names, z1, z2) 指向第一个名字
      ptr += 3;

      for (j = 0; j < names; j++)
      { /* for each name */
         if (*ptr == 1)
         {
            printf("Selected: Red rectangle (ID 1)\n");
         }
         if (*ptr == 2)
         {
            printf("Selected: Blue rectangle (ID 2)\n");
         }

         ptr++; // 移动到下一个名字或下一个命中记录
      }
      printf("\n");
   }
}

#define SIZE 512

void mouse(int button, int state, int x, int y)
{
   GLuint selectBuf[SIZE];
   GLint hits;
   GLint viewport[4];

   if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
   {
      // 修正：使用纯 ASCII 字符以避免 Mac/Clang 上的字符编码警告
      printf("\n Mouse clicked, entering selection mode... \n");

      glGetIntegerv(GL_VIEWPORT, viewport);

      glSelectBuffer(SIZE, selectBuf); // 指定名称缓冲区

      glRenderMode(GL_SELECT); // 进入选择模式，此时不会要在屏幕上光栅化像素

      glInitNames(); // 初始化名称堆栈
      glPushName(0); // 压入一个初始的默认名字，防止栈为空

      glMatrixMode(GL_PROJECTION);
      glPushMatrix(); // 保存当前的投影矩阵
      glLoadIdentity();

      /* create 5x5 pixel picking region near cursor location */
      gluPickMatrix((GLdouble)x, (GLdouble)(viewport[3] - y),
                    5.0, 5.0, viewport);

      gluOrtho2D(-2.0, 2.0, -2.0, 2.0);

      drawObjects(GL_SELECT); // 绘制物体（在后台计算碰撞，不显示）

      glMatrixMode(GL_PROJECTION);
      glPopMatrix(); // 恢复之前的投影矩阵
      glFlush();

      glMatrixMode(GL_MODELVIEW);

      hits = glRenderMode(GL_RENDER); // 切换回正常渲染模式，并返回击中次数
      processHits(hits, selectBuf);   // 处理击中结果

      glutPostRedisplay(); // 重新绘制屏幕
   }
}

void reshape(int w, int h)
{
   glViewport(0, 0, w, h);
   glMatrixMode(GL_PROJECTION);
   glLoadIdentity();
   gluOrtho2D(-2.0, 2.0, -2.0, 2.0); // 定义裁剪窗口
   glMatrixMode(GL_MODELVIEW);
   glLoadIdentity();
}

void keyboard(unsigned char key, int x, int y)
{
   switch (key)
   {
   case 27: // ESC 键
      exit(0);
      break;
   }
}

int main(int argc, char **argv)
{
   glutInit(&argc, argv);
   glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
   glutInitWindowSize(500, 500);
   glutInitWindowPosition(300, 100);

   glutCreateWindow("Pick Test (Click Rectangles)");

   init();

   glutReshapeFunc(reshape);
   glutDisplayFunc(display);
   glutMouseFunc(mouse);
   glutKeyboardFunc(keyboard);

   glutMainLoop();
   return 0;
}