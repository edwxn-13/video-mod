#include <GLFW/glfw3.h>
#include <stdlib.h>
#include <stdio.h>
#include "video_reader.hpp"
#include "linmath/linmath.h"
#include "file.h"
bool load_frame(const char* filename, int* width, int* height, unsigned char** data);

typedef struct Vertex
{
    vec2 pos;
    vec3 col;
} Vertex;
 
static const Vertex vertices[3] =
{
    { { -0.6f, -0.4f }, { 1.f, 0.f, 0.f } },
    { {  0.6f, -0.4f }, { 0.f, 1.f, 0.f } },
    { {   0.f,  0.6f }, { 0.f, 0.f, 1.f } }
};

int main (int argc, const char** argv)
{

  int width = 650;
  int height = 500;
  VideoReaderState vr_state;
  VideoReaderState audio_state;

  if(!video_reader_open(&vr_state, "/Users/edwxn/programming/video-mod/assets/clip.mp4"))
  {
    printf("couldn't open video");
    return 1;
  }
  
  if(decode_audio(&audio_state, "/Users/edwxn/programming/video-mod/assets/moview.mp4") == 1)
  {
    printf("couldn't decode audio");
    return 1;
  }
  
	GLFWwindow* window;
	if(!glfwInit())
	{
		printf("rip");
		return 1;
	}
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
  window = glfwCreateWindow(vr_state.width,vr_state.height, "gm chat", NULL, NULL);
  if(!window)
  {
    glfwTerminate();

    printf("ggs chat\n");
    return 1;
  }
  glfwMakeContextCurrent(window);
  
  //tex gen
  GLuint tex_id;
  glGenTextures(1, &tex_id);
  glBindTexture(GL_TEXTURE_2D, tex_id);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexEnvf(GL_TEXTURE_2D, GL_TEXTURE_ENV_MODE, GL_MODULATE);

  //alloc frame buffer
  const int frame_width = vr_state.width;
  const int frame_height = vr_state.height;
  uint8_t* frame_data = new uint8_t[frame_width * frame_height * 4];
  
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, frame_width, frame_height, 0, GL_RGBA, GL_UNSIGNED_BYTE, frame_data);
  
  double first_frame_time;
  
  while(!glfwWindowShouldClose(window))
  {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glClearColor(0, 0, 0, 1.0);

    int w, h;
    glfwGetFramebufferSize(window, &w, &h);
    float ratio = float(w)/float(h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, w, h, 0, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    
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
    
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, tex_id);
    glBegin(GL_QUADS);
    float aspect_ratio = (float)frame_height/(float)frame_width;
    float new_height = aspect_ratio * w;
    int offset_y = (h - new_height)/2;
      glTexCoord2d(0, 0); glVertex2i(0,offset_y);
      glTexCoord2d(1, 0); glVertex2i(w, offset_y);
      glTexCoord2d(1, 1); glVertex2i(w,new_height + offset_y);
      glTexCoord2d(0, 1); glVertex2i(0,new_height + offset_y);
    glEnd();
    glDisable(GL_TEXTURE_2D);
    
    //glViewport(0, 0, w, h);
    glfwSwapBuffers(window);
    glfwPollEvents();
  }
  video_reader_close(&vr_state);
  glfwDestroyWindow(window);
  glfwTerminate();
	return 0;
}
