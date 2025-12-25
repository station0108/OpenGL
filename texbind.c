/*
 * texbind.c (macOS Optimized)
 * This program demonstrates using glBindTexture() by
 * creating and managing two textures.
 */
#include <GLUT/glut.h> // macOS 框架路径
#include <stdlib.h>
#include <stdio.h>

#ifdef GL_VERSION_1_1
/* Create checkerboard texture   */
#define checkImageWidth 128  // 纹理分辨率提高（原来为64，现在更精细）
#define checkImageHeight 128 // 纹理分辨率提高（原来为64，现在更精细）

static GLubyte checkImage[checkImageHeight][checkImageWidth][4];
static GLubyte otherImage[checkImageHeight][checkImageWidth][4];

static GLuint texName[2]; /// 存储两个纹理的 ID/名称

void makeCheckImages(void)
{
   int i, j, c;

   for (i = 0; i < checkImageHeight; i++)
   {
      for (j = 0; j < checkImageWidth; j++)
      {
         // 生成第一个纹理: 黑白棋盘格 (8x8 大小)
         c = ((((i & 0x8) == 0) ^ ((j & 0x8)) == 0)) * 255;
         checkImage[i][j][0] = (GLubyte)c;   // R
         checkImage[i][j][1] = (GLubyte)c;   // G
         checkImage[i][j][2] = (GLubyte)c;   // B
         checkImage[i][j][3] = (GLubyte)255; // Alpha

         // 生成第二个纹理: 红色/黑色棋盘格 (16x16 大小)
         c = ((((i & 0x10) == 0) ^ ((j & 0x10)) == 0)) * 255;
         otherImage[i][j][0] = (GLubyte)c;   // R: 棋盘格效果
         otherImage[i][j][1] = (GLubyte)0;   // G: 总是 0
         otherImage[i][j][2] = (GLubyte)0;   // B: 总是 0
         otherImage[i][j][3] = (GLubyte)255; // Alpha
      }
   }
}

void init(void)
{
   glClearColor(0.0, 0.0, 0.0, 0.0);
   glShadeModel(GL_FLAT);
   glEnable(GL_DEPTH_TEST);

   makeCheckImages();
   // 设置像素数据的解包对齐方式，通常设为 1
   glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

   // 生成 2 个纹理名称/ID，存储在 texName 数组中
   glGenTextures(2, texName);

   // ================== 配置纹理 1 (texName[1]) - 黑白 ==================
   // 绑定纹理 ID 1
   glBindTexture(GL_TEXTURE_2D, texName[1]);

   // 纹理参数设置
   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT); // 改为重复模式（原来为GL_CLAMP）
   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT); // 改为重复模式（原来为GL_CLAMP）
   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER,
                   GL_LINEAR); // 改为线性过滤（原来为GL_NEAREST，更平滑）
   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
                   GL_LINEAR); // 改为线性过滤（原来为GL_NEAREST，更平滑）
   // 加载纹理数据 (checkImage - 黑白)
   glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, checkImageWidth,
                checkImageHeight, 0, GL_RGBA, GL_UNSIGNED_BYTE,
                checkImage);

   // ================== 配置纹理 0 (texName[0]) - 红黑 ==================
   // 绑定纹理 ID 0
   glBindTexture(GL_TEXTURE_2D, texName[0]);

   // 纹理参数设置
   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);     // 改为重复模式（原来为GL_CLAMP）
   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);     // 改为重复模式（原来为GL_CLAMP）
   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR); // 改为线性过滤（原来为GL_NEAREST，更平滑）
   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR); // 改为线性过滤（原来为GL_NEAREST，更平滑）
   // 设置纹理环境模式为 GL_DECAL (用于将纹理直接粘贴到表面上)
   glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_DECAL);
   // 加载纹理数据 (otherImage - 红黑)
   glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, checkImageWidth,
                checkImageHeight, 0, GL_RGBA, GL_UNSIGNED_BYTE,
                otherImage);

   // 启用 2D 纹理映射
   glEnable(GL_TEXTURE_2D);
}

void display(void)
{
   glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

   // 1. 绘制左侧的四边形
   // 绑定纹理 ID 0 (红黑棋盘格)
   glBindTexture(GL_TEXTURE_2D, texName[0]);

   glBegin(GL_QUADS);
   // 设定纹理坐标和顶点坐标（纹理坐标改为2.0，让棋盘格重复2次）
   glTexCoord2f(0.0, 0.0);
   glVertex3f(-2.0, -1.0, 0.0);
   glTexCoord2f(0.0, 2.0); // 改为2.0（原来为1.0）
   glVertex3f(-2.0, 1.0, 0.0);
   glTexCoord2f(2.0, 2.0); // 改为2.0（原来为1.0）
   glVertex3f(0.0, 1.0, 0.0);
   glTexCoord2f(2.0, 0.0); // 改为2.0（原来为1.0）
   glVertex3f(0.0, -1.0, 0.0);
   glEnd();

   // 2. 绘制右侧的四边形
   // 绑定纹理 ID 1 (黑白棋盘格)
   glBindTexture(GL_TEXTURE_2D, texName[1]);

   glBegin(GL_QUADS);
   // 设定纹理坐标和顶点坐标。注意右侧四边形的 Z 坐标有变化，使其向后倾斜（纹理坐标改为2.0，让棋盘格重复2次）
   glTexCoord2f(0.0, 0.0);
   glVertex3f(1.0, -1.0, 0.0);
   glTexCoord2f(0.0, 2.0); // 改为2.0（原来为1.0）
   glVertex3f(1.0, 1.0, 0.0);
   glTexCoord2f(2.0, 2.0); // 改为2.0（原来为1.0）
   glVertex3f(2.41421, 1.0, -1.41421);
   glTexCoord2f(2.0, 0.0); // 改为2.0（原来为1.0）
   glVertex3f(2.41421, -1.0, -1.41421);

   glEnd();

   // 交换缓冲区，显示渲染结果 (使用双缓冲时替换 glFlush)
   glutSwapBuffers();
}

void reshape(int w, int h)
{
   glViewport(0, 0, (GLsizei)w, (GLsizei)h);
   glMatrixMode(GL_PROJECTION);
   glLoadIdentity();
   // 设置透视投影
   gluPerspective(60.0, (GLfloat)w / (GLfloat)h, 1.0, 30.0); 
   glMatrixMode(GL_MODELVIEW);
   glLoadIdentity();
   // 将物体向后移动，使其位于视野内
   glTranslatef(0.0, 0.0, -3.6);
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
   // 优化：使用 GLUT_DOUBLE 启用双缓冲
   glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
   glutInitWindowSize(250, 250);
   glutInitWindowPosition(100, 100);
   glutCreateWindow(argv[0]);
   init();
   glutReshapeFunc(reshape);
   glutDisplayFunc(display);
   glutKeyboardFunc(keyboard);
   glutMainLoop();
   return 0;
}
#else
int main(int argc, char **argv)
{
   fprintf(stderr, "This program demonstrates a feature which is not in OpenGL Version 1.0.\n");
   fprintf(stderr, "If your implementation of OpenGL Version 1.0 has the right extensions,\n");
   fprintf(stderr, "you may be able to modify this program to make it run.\n");
   return 0;
}
#endif