#include <GLFW/glfw3.h>
#include <stdlib.h>
#include <stdio.h>
int main (int argc, const char** argv)
{

  int width = 650;
  int height = 500;
	GLFWwindow* window;
	if(!glfwInit())
	{
		printf("rip");
		return 1;
	}
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
  window = glfwCreateWindow(width,height, "gm chat", NULL, NULL);
  if(!window)
  {
    glfwTerminate();

    printf("ggs chat\n");
    return 1;
  }

  
  unsigned char* data = new unsigned char [100 * 100 * 3];
  for (int y = 0; y < 100; ++y) {
    for (int x = 0; x < 100; ++x) {
      data[y * 100 * 3 + x * 3] = 0xff;
      data[y * 100 * 3 + x * 3 + 1] = 0xaa;
      data[y * 100 * 3 + x * 3 + 2] = 0xbb;

    }
  }
  glfwMakeContextCurrent(window);
  int t_width = 100;
  int t_height = 100;
  GLuint tex_id;
  glGenTextures(1, &tex_id);
  glBindTexture(GL_TEXTURE_2D, tex_id);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexEnvf(GL_TEXTURE_2D, GL_TEXTURE_ENV_MODE, GL_MODULATE);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, t_width, t_height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
  
  while(!glfwWindowShouldClose(window))
  {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glClearColor(1.0, 255.0, 0.0, 1.0);

    int w, h;
    glfwGetFramebufferSize(window, &w, &h);
    float ratio = float(w)/float(h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, w, 0, h, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, tex_id);
    glBegin(GL_QUADS);
      glTexCoord2d(0, 0); glVertex2i(200, 200);
      glTexCoord2d(1, 0); glVertex2i(200 + t_width * 2, 200);
      glTexCoord2d(1, 1); glVertex2i(200 + t_width * 2, 200 + t_height * 2);
      glTexCoord2d(0, 1); glVertex2i(200, 200 + t_height * 2);
    glEnd();
    glDisable(GL_TEXTURE_2D);
    
    //glViewport(0, 0, w, h);
    glfwSwapBuffers(window);
    glfwPollEvents();
  }
  
  glfwDestroyWindow(window);
  glfwTerminate();
	return 0;
}
