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
  glfwMakeContextCurrent(window);

  
  unsigned char* data = new unsigned char [100 * 100 * 3];
  for (int y = 0; y < 100; ++y) {
    for (int x = 0; x < 100; ++x) {
      data[y * 100 * 3 + x * 3] = 0xff;
      data[y * 100 * 3 + x * 3 + 1] = 0xaa;
      data[y * 100 * 3 + x * 3 + 2] = 0xbb;

    }
  }
  while(!glfwWindowShouldClose(window))
  {
    int w, h;
    glfwGetFramebufferSize(window, &w, &h);
    //glViewport(0, 0, w, h);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    //glClearColor(1.0, 255.0, 0.0, 1.0);
    glDrawPixels(100, 100, GL_RGB, GL_UNSIGNED_BYTE, data);
    glfwSwapBuffers(window);
    glfwPollEvents();
  }
  
  glfwDestroyWindow(window);
  glfwTerminate();
	return 0;
}
