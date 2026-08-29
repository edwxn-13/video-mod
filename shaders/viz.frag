#version 330 core 

uniform sampler2D newTex;

in vec2 uvs;
out vec4 FragColor; 

void main()
{
    vec4 frag_col = texture(newTex, -uvs);
    FragColor = frag_col;
    FragColor = vec4(1.0f,1.0f,1.0f,1.0f);
}


