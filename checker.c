/*
 * checker.c (macOS Optimized with Continuous Rotation)
 * This program texture maps a checkerboard image onto
 * two rectangles and makes the entire scene rotate continuously.
 */
#include <GLUT/glut.h> // macOS 框架路径
#include <stdlib.h>
#include <stdio.h>

/* --- 新增全局变量 --- */
static GLfloat rotationAngle = 0.0f; // 旋转角度
static GLint spinSpeed = 3;          // 旋转速度 (度/帧)（原来为1，现在更快）

/* Create checkerboard texture   */
#define checkImageWidth 128  // 纹理分辨率（原来为64，现在更精细）
#define checkImageHeight 128 // 纹理分辨率（原来为64，现在更精细）
static GLubyte checkImage[checkImageHeight][checkImageWidth][4];

#ifdef GL_VERSION_1_1
static GLuint texName;
#endif

void makeCheckImage(void)
{
   int i, j, c;

   for (i = 0; i < checkImageHeight; i++)
   {
      for (j = 0; j < checkImageWidth; j++)
      {
         c = ((((i & 0x8) == 0) ^ ((j & 0x8)) == 0)) * 255;
         checkImage[i][j][0] = (GLubyte)c;
         checkImage[i][j][1] = (GLubyte)c;
         checkImage[i][j][2] = (GLubyte)c;
         checkImage[i][j][3] = (GLubyte)255;
      }
   }
}

void init(void)
{
   glClearColor(0.0, 0.0, 0.0, 0.0);
   glShadeModel(GL_FLAT);
   glEnable(GL_DEPTH_TEST);

   makeCheckImage(); // 创建纹理图像
   glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

#ifdef GL_VERSION_1_1
   glGenTextures(1, &texName);
   glBindTexture(GL_TEXTURE_2D, texName);
#endif

   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR); // 改为线性过滤（原来为GL_NEAREST，更平滑）
   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR); // 改为线性过滤（原来为GL_NEAREST，更平滑）
#ifdef GL_VERSION_1_1
   glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, checkImageWidth, checkImageHeight,
                0, GL_RGBA, GL_UNSIGNED_BYTE, checkImage);
#else
   glTexImage2D(GL_TEXTURE_2D, 0, 4, checkImageWidth, checkImageHeight,
                0, GL_RGBA, GL_UNSIGNED_BYTE, checkImage);
#endif
}

void display(void)
{
   glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

   glPushMatrix(); // 保持摄像机位置不变，仅旋转物体

   // --- 应用旋转 ---
   glRotatef(rotationAngle, 0.0f, 1.0f, 0.0f); // 绕 Y 轴旋转

   glEnable(GL_TEXTURE_2D);
   glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_DECAL);
#ifdef GL_VERSION_1_1
   glBindTexture(GL_TEXTURE_2D, texName);
#endif

   // 绘制第一个四边形（纹理坐标改为2.0，让棋盘格重复2次，更密集）
   glBegin(GL_QUADS);
   glTexCoord2f(0.0, 0.0);
   glVertex3f(-2.0, -1.0, 0.0);
   glTexCoord2f(0.0, 2.0); // 改为2.0（原来为1.0）
   glVertex3f(-2.0, 1.0, 0.0);
   glTexCoord2f(2.0, 2.0); // 改为2.0（原来为1.0）
   glVertex3f(0.0, 1.0, 0.0);
   glTexCoord2f(2.0, 0.0); // 改为2.0（原来为1.0）
   glVertex3f(0.0, -1.0, 0.0);

   // 绘制第二个四边形（纹理坐标改为2.0，让棋盘格重复2次，更密集）
   glTexCoord2f(0.0, 0.0);
   glVertex3f(1.0, -1.0, 0.0);
   glTexCoord2f(0.0, 2.0); // 改为2.0（原来为1.0）
   glVertex3f(1.0, 1.0, 0.0);
   glTexCoord2f(2.0, 2.0); // 改为2.0（原来为1.0）
   glVertex3f(2.41421, 1.0, -1.41421);
   glTexCoord2f(2.0, 0.0); // 改为2.0（原来为1.0）
   glVertex3f(2.41421, -1.0, -1.41421);
   glEnd();

   glDisable(GL_TEXTURE_2D);

   glPopMatrix(); // 恢复到之前的模型视图矩阵

   // 使用双缓冲，交换缓冲区
   glutSwapBuffers();
}

/* --- 新增空闲回调函数 --- */
void spinDisplay(void)
{
   // 更新旋转角度
   rotationAngle += spinSpeed;
   if (rotationAngle > 360.0)
   {
      rotationAngle -= 360.0;
   }
   // 请求重绘
   glutPostRedisplay();
}

void reshape(int w, int h)
{
   glViewport(0, 0, (GLsizei)w, (GLsizei)h);
   glMatrixMode(GL_PROJECTION);
   glLoadIdentity();
   gluPerspective(75.0, (GLfloat)w / (GLfloat)h, 1.0, 30.0); // 视野角度改为75度（原来为60度，视野更广）
   glMatrixMode(GL_MODELVIEW);
   glLoadIdentity();
   glTranslatef(0.0, 0.0, -3.6);
}

void keyboard(unsigned char key, int x, int y)
{
   switch (key)
   {
   case 's': // 按 's' 停止旋转
   case 'S':
      glutIdleFunc(NULL);
      break;
   case 'r': // 按 'r' 恢复旋转
   case 'R':
      glutIdleFunc(spinDisplay);
      break;
   case 27:
      exit(0);
      break;
   default:
      break;
   }
}

int main(int argc, char **argv)
{
   glutInit(&argc, argv);
   // 优化：使用 GLUT_DOUBLE
   glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
   glutInitWindowSize(500, 500); // 增大窗口尺寸
   glutInitWindowPosition(100, 100);
   glutCreateWindow(argv[0]);
   init();
   glutDisplayFunc(display);
   glutReshapeFunc(reshape);
   glutKeyboardFunc(keyboard);

   // --- 注册空闲回调函数，开始自动旋转 ---
   glutIdleFunc(spinDisplay);

   glutMainLoop();
   return 0;
}