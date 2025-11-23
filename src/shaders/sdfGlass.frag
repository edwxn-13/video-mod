varying vec2 uvs;

uniform float deltaTime;
uniform float clock;
uniform sampler2D newTex;
uniform int swidth;
uniform int sheight;
uniform float saspect;

uniform float amp0;
uniform float amp1;
uniform float amp2;
uniform float amp3;
uniform float amp4;
uniform float amp5;
uniform float volume;


float lerp(float a, float b, float t)
{
  return a + t * (b - a);
}

float rand (vec2 st) {
  return fract(sin(dot(st.xy, vec2(12.9898,78.233)))*43758.5453123);
}

mat2 rotate(float angle)
{
  return mat2(cos(angle), -sin(angle), sin(angle), cos(angle));
}


float QuadCurve(vec2 uv, float p, float a, float b, float c, float d, float e, float f){
  
  float x = uv.x,
  y = uv.y;
  
  return p/abs(a*x*x + 2.*b*x*y + c*y*y + d*x + e*y -f);
}

float noise(vec2 p){
  vec2 ip = floor(p);
  vec2 u = fract(p);
  u = u*u*(3.0-2.0*u);
  
  float res = mix(
                  mix(rand(ip),rand(ip+vec2(1.0,0.0)),u.x),
                  mix(rand(ip+vec2(0.0,1.0)),rand(ip+vec2(1.0,1.0)),u.x),u.y);
  return res*res;
}

float add_uv(float a, float b)
{
  float uv = a + b;
  
  if(uv > 1.0)
  {
    uv = uv - 1.0;
  }
  
  return uv;
  
}

float sdCircle(vec2 p, float r)
{
  return length(p) - r;
}


void main()
{
  float chrom_scale = 0.05;
  float r_offset = 0.02 * chrom_scale;
  float g_offset = 0.05 * chrom_scale;
  float b_offset = 0.09 * chrom_scale;
  
  vec3 high_end = vec3(amp0, amp1, amp2);
  vec3 low_end = vec3(amp3, amp4, amp5);
  
  vec2 audio_matrix = vec2(length(low_end), length(high_end));
  
  vec4 amp_matrix = vec4(amp2,amp3,amp4,amp5);
  
  vec2 uv = (uvs + 0.5);
  float offset = (0.01 * rand(uv)) + (0.03 * rand(uv) * length(audio_matrix));

  int clock_int = int(clock);
  
  //colour offset
  vec4 r_col = texture2D(newTex, -uv + r_offset);
  vec4 g_col = texture2D(newTex, -uv + g_offset);
  vec4 b_col = texture2D(newTex, -uv + b_offset);
  //end offset
  
  
  vec4 background = texture2D(newTex, (-uv));
  
  vec2 pos = vec2(0.5, 0.5);
  float d = sdCircle(pos, 0.3);
  if(length(pos - uv) < d)
  {
    float position = length(pos - uv);
    background = texture2D(newTex, (-uv);
  }
  
  
  background = vec4(background.x, background.y, background.z, 1.0);
  
  
  
  
  //end
  
  gl_FragColor = background;
}




