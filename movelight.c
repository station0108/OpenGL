/*
 * movelight.c
 * This program demonstrates when to issue lighting and
 * transformation commands to render a model with a light
 * which is moved by a modeling transformation (rotate or
 * translate).  The light position is reset after the modeling
 * transformation is called.  The eye position does not change.
 *
 * A sphere is drawn using a grey material characteristic.
 * A single light source illuminates the object.
 *
 * Interaction:  pressing the left mouse button alters
 * the modeling transformation (x rotation) by 30 degrees.
 * The scene is then redrawn with the light in a new position.
 */
// 替换为 macOS 框架包含
#include <GLUT/glut.h>
#include <stdlib.h>
#include <stdio.h> // 添加标准输入输出库，以便在 main 中输出调试信息

static int spin = 0;

/* 初始化材质、光源、光照模型和深度缓冲区。 */
void init(void)
{
   // 设置背景颜色为黑色
   glClearColor(0.0, 0.0, 0.0, 0.0);
   // 启用平滑着色
   glShadeModel(GL_SMOOTH);
   // 启用光照
   glEnable(GL_LIGHTING);
   // 启用光源 0
   glEnable(GL_LIGHT0);
   // 启用深度测试
   glEnable(GL_DEPTH_TEST);
}

/* 核心绘制函数：光源位置在调用 glRotated 建模变换后被重置。 */
void display(void)
{
   // 光源的局部坐标位置，它位于 Z 轴正方向 2.0 处（原来为1.5，光源更远）
   // w = 1.0 表示这是一个位置光源 (positional light)
   GLfloat position[] = {0.0, 0.0, 2.0, 1.0};

   // 清空颜色缓冲区和深度缓冲区
   glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

   glPushMatrix(); // 保存单位矩阵

   // 设置视点（Eye Position）：摄像机在 (6, 6, 6) 处看向原点 (0, 0, 0)（原来为5,5,5，视角更远）
   gluLookAt(6.0, 6.0, 6.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);

   ///////////////// 光源变换和可视化部分 /////////////////
   glPushMatrix(); // 保存当前的（观察）矩阵

   // 1. **旋转**：应用围绕 X 轴的旋转变换
   glRotated((GLdouble)spin, 1.0, 0.0, 0.0);

   // 2. **设置光源位置**：
   // glRotated 的变换作用于 GL_POSITION，使得光源在世界坐标系中旋转。
   glLightfv(GL_LIGHT0, GL_POSITION, position);

   // 3. **绘制光源可视化立方体**

   // 平移到光源的局部坐标位置 (0.0, 0.0, 1.5)
   // 注意：这个平移同样受到上方的 glRotated 影响
   glTranslated(position[0], position[1], position[2]);

   glDisable(GL_LIGHTING);   // 禁用光照，用纯色绘制光源立方体
   glColor3f(0.0, 1.0, 1.0); // 青色（原来为红色）
   glutWireCube(0.3);        // 绘制线框立方体（原来为0.2，更大）

   glEnable(GL_LIGHTING); // 恢复光照，为绘制圆环体做准备

   glPopMatrix(); // 恢复到观察矩阵，结束光源变换的作用域
                  ////////////////////////////////////////////////////////

   // 绘制被照亮的物体：圆环体。它位于原点，不受光源变换的影响。（参数调整：更精细）
   glutSolidTorus(0.3, 1.0, 12, 20); // 内半径0.3（原来0.275），外半径1.0（原来0.85），细分度更高

   glPopMatrix(); // 恢复到单位矩阵，结束观察变换的作用域

   // 交换缓冲区，显示渲染结果
   glutSwapBuffers();
}

void reshape(int w, int h)
{
   glViewport(0, 0, (GLsizei)w, (GLsizei)h);
   glMatrixMode(GL_PROJECTION);
   glLoadIdentity();
   // 设置透视投影（视野角度改为50度，原来为40度，视野更广）
   gluPerspective(50.0, (GLfloat)w / (GLfloat)h, 1.0, 20.0);
   glMatrixMode(GL_MODELVIEW);
   glLoadIdentity();
}

void mouse(int button, int state, int x, int y)
{
   switch (button)
   {
   case GLUT_LEFT_BUTTON:
      if (state == GLUT_DOWN)
      {
         // 每点击一次，旋转角度增加 45 度（原来为30度，旋转更快）
         spin = (spin + 45) % 360;
         glutPostRedisplay(); // 请求重绘
      }
      break;
   default:
      break;
   }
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
   printf("OpenGL Light Movement Demo (macOS)\n");

   glutInit(&argc, argv);
   // 最佳实践：使用 GLUT_DOUBLE 实现双缓冲，防止画面闪烁
   glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
   glutInitWindowSize(500, 500);
   glutInitWindowPosition(100, 100);
   glutCreateWindow(argv[0]);
   init();
   glutDisplayFunc(display);
   glutReshapeFunc(reshape);
   glutMouseFunc(mouse);
   glutKeyboardFunc(keyboard);
   glutMainLoop();
   return 0;
}