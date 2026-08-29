#include <file.h>
#include <glad/glad.h>
#include <stdlib.h>
#include <stdio.h>
#include <GLFW/glfw3.h>
#include <shader.h>
#include <Plane/Plane.h>
#include "video_reader.hpp"

bool load_frame(const char* filename, int* width, int* height, unsigned char** data);

int main (int argc, const char** argv)
{
  int width = 650;
  int height = 500;
  VideoReaderState vr_state;
  
  if(!video_reader_open(&vr_state, "/Users/plus/Downloads/transformers.mp4"))
  {
    printf("couldn't open video");
    return 1;
  }
  
	GLFWwindow* window;
	if(!glfwInit())
	{
		printf("rip");
		return 1;
	}

  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);

  window = glfwCreateWindow(vr_state.width,vr_state.height, "gm chat", NULL, NULL);

  if(!window)
  {
    glfwTerminate();
    return 1;
  }
  glfwMakeContextCurrent(window);

  glfwSwapInterval(0);
  if(!gladLoadGLLoader((GLADloadproc) glfwGetProcAddress)){
    std::cerr << "failedddd \n";
    glfwTerminate();
  }

  //ShaderGen
  const char * vertex_shader = "shaders/viz.vert";
  const char * fragment_shader = "shaders/viz.frag";
  Shader live_program = Shader(vertex_shader, fragment_shader);
  printf("we made the shader cuh \n");

  //PlaneGen
  Plane plane = Plane();

  //tex gen
  GLuint tex_id;
  glGenTextures(1, &tex_id);
  glBindTexture(GL_TEXTURE_2D, tex_id);
  //glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
  //glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
//  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);

  //alloc frame buffer
  const int frame_width = vr_state.width;
  const int frame_height = vr_state.height;
  uint8_t* frame_data = new uint8_t[frame_width * frame_height * 4];
  
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, frame_width, frame_height, 0, GL_RGBA, GL_UNSIGNED_BYTE, frame_data);
  
  double first_frame_time;
  
  while(!glfwWindowShouldClose(window))
  {
    int w, h;
    glfwGetFramebufferSize(window, &w, &h);

    float ratio = float(w)/float(h);
    glViewport(0,0, w, h);
    glEnable(GL_DEPTH_TEST);

    //read frame
    int64_t pts;
    if(!video_reader_read_frame(&vr_state, frame_data, &pts)){
      printf("no frame loaded");
      return 1;
    }
    static bool first_frame = true;
    if(first_frame){
      glfwSetTime(0.0);
      first_frame_time = glfwGetTime();
      first_frame = false;
    }
    
    double time = glfwGetTime();
    double pt_in_seconds = pts * (double)vr_state.time_base.num / (double)vr_state.time_base.den;
    
    while (pt_in_seconds > glfwGetTime()) {
      glfwWaitEventsTimeout(pt_in_seconds - glfwGetTime());
    }
    glBindTexture(GL_TEXTURE_2D, tex_id);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, frame_width, frame_height, 0, GL_RGBA, GL_UNSIGNED_BYTE, frame_data);

    //end read
    live_program.useShader(); 
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, tex_id);
    live_program.setInt("newTex", 0);
    plane.render();

    /*
    glBegin(GL_QUADS);
    int offset_x = (w - frame_width)/2;
    int offset_y = (h - frame_height)/2;
      glTexCoord2d(0, 0); glVertex2i(offset_x,offset_y);
      glTexCoord2d(1, 0); glVertex2i(offset_x + frame_width, offset_y);
      glTexCoord2d(1, 1); glVertex2i(offset_x +frame_width,frame_height + offset_y);
      glTexCoord2d(0, 1); glVertex2i(offset_x,frame_height + offset_y);
    glEnd();
    */
    glDisable(GL_TEXTURE_2D);
    glClearColor(0.0f,0.0f,0.0f,0.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glfwSwapBuffers(window);
    glfwPollEvents();
  }
  video_reader_close(&vr_state);
  glfwDestroyWindow(window);
  glfwTerminate();
	return 0;
}
