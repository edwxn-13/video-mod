
attribute vec3 aPos;
attribute vec2 tPos;
varying vec2 uvs;

void main()
{
    uvs = tPos;
    gl_Position = vec4(aPos,1.0);
}
