#pragma once

struct Shader{
  Shader(const char* vert_shader, const char* frag_shader);
  unsigned int program; 
  void useShader();
  void disableShader();
  void setInt(const char* name, unsigned int value);
  void setFloat(const char* name, float value);
  //void setMat4(const char* name, glm::mat4 matrix);
  //void setVec3(const char* name, glm::vec3);
  //void setVec2(const char* name, glm::vec2);
};
