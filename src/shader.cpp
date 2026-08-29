#include <glad/glad.h>
#include <file.h>
#include <shader.h>

Shader::Shader(const char* vert_shader, const char* frag_shader){

  int success;
  char infolog[512];

  const char* vert = read_file(vert_shader);
  const char* frag = read_file(frag_shader);

  printf("%s \n\n %s \n\n", vert, frag);

  printf("test1\n\n");

  GLuint vertex_shader = glCreateShader(GL_VERTEX_SHADER);
  glShaderSource(vertex_shader, 1, &vert, NULL);
  glCompileShader(vertex_shader);

  printf("test2\n\n");
  
  glGetShaderiv(vertex_shader, GL_COMPILE_STATUS, &success);

	if (!success)
	{
		glGetShaderInfoLog(vertex_shader, 512, NULL, infolog);
		fprintf(stderr, "vert problems - %s", infolog);
	}

  GLuint fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);
  glShaderSource(fragment_shader, 1, &frag, NULL);
  glCompileShader(fragment_shader);

	glGetShaderiv(fragment_shader, GL_COMPILE_STATUS, &success);

	if (!success)
	{
		glGetShaderInfoLog(fragment_shader, 512, NULL, infolog);
		fprintf(stderr, "vert problems - %s", infolog);
	}
  
  //std::print("vert:{} \n\n frag:{} \n\n", vert, frag);

  const GLuint program = glCreateProgram();
  glAttachShader(program, vertex_shader);
  glAttachShader(program, fragment_shader);
  glLinkProgram(program);

  this->program = program;
}


void Shader::setInt(const char* name, unsigned int value){
  glUniform1i(glGetUniformLocation(program, name), value);
}

void Shader::setFloat(const char* name, float value){
  glUniform1f(glGetUniformLocation(program, name), value);
}

void Shader::useShader(){
  glUseProgram(program);
}

void Shader::disableShader(){
  glUseProgram(0);
}

